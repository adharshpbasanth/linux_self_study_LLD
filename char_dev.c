#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include "char_dev_platformspecific.h"


MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");

// max Minor devices
#define MAX_DEV 2

int mychardev_open(struct inode *, struct file *);
int mychardev_release(struct inode *, struct file *);
long mychardev_ioctl(struct file *, unsigned int, unsigned long);
ssize_t mychardev_read(struct file *, char __user *, size_t count, loff_t *);
ssize_t mychardev_write(struct file *, const char __user *, size_t count, loff_t *);
void mychardev_init(void);

char kernel_buffer[256]= "Hello from kernel world\n";


/***********************************************************************************
1. when we do cat /dev/device then The kernel looks up /dev/mychar0 in the VFS
2. It finds that this file corresponds to your character driver.
3. It calls your driver’s .open handler → mychardev_open().
*************************************************************************************/
int mychardev_open(struct inode *inode, struct file *filep){

    struct my_device_data *dev;

    /*This tells the kernel:
👉 “Find out which of my already existing global devices corresponds to this open request, and give me a pointer to it.”*/

    // Get back the device struct from inode->i_cdev
    dev = container_of(inode->i_cdev, struct my_device_data, cdev);

    // Save pointer for later read/write
    filep->private_data = dev;

    pr_info("mychar: device opened, size=%d\n", dev->size);

	return 0;
}


int mychardev_release(struct inode *inode, struct file *filep)
{
    struct my_device_data *dev = filep->private_data;

    pr_info("mychar: device closed, counter=%d\n", dev->counter);

	return 0;
}


long mychardev_ioctl(struct file *, unsigned int, unsigned long)
{
	return 0;
}


/*************************************************************************************
write function when we use cat /dev/dev_name this function is get call called.
kernal automatically fills the arguments. for every character device there will be 
cdev. this cdev is ionode (file operations done using this ids), cdev is the door to 
the *buffer of the kernal virtual file system VFS.
*****************************************************************************************/
ssize_t mychardev_read(struct file *cdev_pointer, char __user *user_buf, size_t count, loff_t *ppos){

    struct my_device_data *dev = cdev_pointer->private_data;

    int bytes_to_copy;

    if (*ppos >= strlen(dev->buffer))
        return 0; // EOF

    bytes_to_copy = min(count, strlen(dev->buffer) - (size_t)(*ppos));

    if (copy_to_user(user_buf, dev->buffer + *ppos, bytes_to_copy))
        return -EFAULT;

    *ppos += bytes_to_copy;

    printk(KERN_INFO "simple_char: copied %d bytes to user\n", bytes_to_copy);
    return bytes_to_copy;

}
ssize_t mychardev_write(struct file *cdev_pointer, const char __user *user_buf, size_t count, loff_t *ppos)  //ppos - file position pointer
{
    struct my_device_data *dev = cdev_pointer->private_data;

	int bytes_to_copy;

    bytes_to_copy = min(count, (size_t)(dev->size - *ppos));

    if (bytes_to_copy == 0)
        return -ENOMEM;

    if (copy_from_user(dev->buffer + *ppos, user_buf, bytes_to_copy))
        return -EFAULT;

    *ppos += bytes_to_copy;

    printk(KERN_INFO "simple_char: wrote %d bytes\n", bytes_to_copy);
    return bytes_to_copy;
}
// initialize file_operations
static const struct file_operations mychardev_fops = {
    .owner      = THIS_MODULE,
    .open       = mychardev_open,
    .release    = mychardev_release,
    .unlocked_ioctl = mychardev_ioctl,
    .read       = mychardev_read,
    .write       = mychardev_write
};

// global storage for device Major number
static int dev_major = 0;

// sysfs class structure
static struct class *mychardev_class = NULL;

/*******************************************************************************
Register the device as a node sysfs
    1. cdev_init
    2. cdev_add
    3. device_create
********************************************************************************/
void mychardev_init(void)
{
    int err, i;
    dev_t dev;

    // allocate chardev region and assign Major number
    err = alloc_chrdev_region(&dev, 0, MAX_DEV, "adharsh_char_dev");

    dev_major = MAJOR(dev);

    // create sysfs class
    mychardev_class = class_create("mychardev");

    // Create necessary number of the devices
    for (i = 0; i < MAX_DEV; i++) {
        // init new device
        cdev_init(&platform_char_drive_data[i].cdev, &mychardev_fops);
        platform_char_drive_data[i].cdev.owner = THIS_MODULE;

        //dynamic memory allocation to the device buffer
        platform_char_drive_data[i].buffer = kmalloc(platform_char_drive_data[i].size, GFP_KERNEL);

        // add device to the system where "i" is a Minor number of the new device
        cdev_add(&platform_char_drive_data[i].cdev, MKDEV(dev_major, i), 1);

        // create device node /dev/mychardev-x where "x" is "i", equal to the Minor number
        device_create(mychardev_class, NULL, MKDEV(dev_major, i), NULL, "adharsh_chardev-%d", i);
    }

}

static int __init hello_init(void) {
    printk(KERN_INFO "Hello, Kernel!\n");
    mychardev_init();
    printk("initialized\n");
    return 0;
}

static void __exit hello_exit(void) {
    printk(KERN_INFO "exit function running!\n");
    for (int i = 0; i < MAX_DEV; i++) {
        device_destroy(mychardev_class, MKDEV(dev_major, i));
        cdev_del(&platform_char_drive_data[i].cdev);
    }
    class_destroy(mychardev_class);
    unregister_chrdev_region(MKDEV(dev_major, 0), MAX_DEV);
    printk("exit completed\n");
}

module_init(hello_init);
module_exit(hello_exit);
