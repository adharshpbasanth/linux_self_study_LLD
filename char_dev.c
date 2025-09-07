#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/kernel.h>
#include <linux/fs.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("A simple Hello World kernel module");

// max Minor devices
#define MAX_DEV 2
int mychardev_open(struct inode *, struct file *);
int mychardev_release(struct inode *, struct file *);
long mychardev_ioctl(struct file *, unsigned int, unsigned long);
ssize_t mychardev_read(struct file *, char __user *, size_t, loff_t *);
ssize_t mychardev_write(struct file *, const char __user *, size_t, loff_t *);
void mychardev_init(void);

char dev_static_buffer[256];

int mychardev_open(struct inode *, struct file *){
	return 0;
}
int mychardev_release(struct inode *, struct file *)
{
	return 0;
}
long mychardev_ioctl(struct file *, unsigned int, unsigned long)
{
	return 0;
}
ssize_t mychardev_read(struct file *, char __user *, size_t, loff_t *){
	return 0;
}
ssize_t mychardev_write(struct file *, const char __user *, size_t, loff_t *)
{
	return 0;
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

// device data holder, this structure may be extended to hold additional data
struct mychar_device_data {
    struct cdev cdev;
};

// global storage for device Major number
static int dev_major = 0;

// sysfs class structure
static struct class *mychardev_class = NULL;

// array of mychar_device_data for
static struct mychar_device_data mychardev_data[MAX_DEV];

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
        cdev_init(&mychardev_data[i].cdev, &mychardev_fops);
        mychardev_data[i].cdev.owner = THIS_MODULE;

        // add device to the system where "i" is a Minor number of the new device
        cdev_add(&mychardev_data[i].cdev, MKDEV(dev_major, i), 1);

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
        cdev_del(&mychardev_data[i].cdev);
    }
    class_destroy(mychardev_class);
    unregister_chrdev_region(MKDEV(dev_major, 0), MAX_DEV);
    printk("exit completed\n");
}

module_init(hello_init);
module_exit(hello_exit);
