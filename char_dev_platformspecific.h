/************************************************************************************************
This the global data which will be getting to the keranal when we include this informations in 
our device tree
*************************************************************************************************/



//platform specific data structure
/*consider this as a device specification and informations.
cdev -> used to link the file operations, owner etc
struct cdev {
    struct kobject kobj;          // Embedded object in sysfs
    struct module *owner;         // Pointer to module that owns this device
    const struct file_operations *ops; // Function table (open, read, write, etc.)
    struct list_head list;        // For linking in kernel
    dev_t dev;                    // Device number (major + minor)
    unsigned int count;           // Number of minors this cdev covers
};
in init we link this things

*/
struct my_device_data {
    struct cdev cdev;    //for linking the VFS -> provides door to the kernal *buffer.
    int counter;
    char *buffer;       //kernal storage.
    int size;
};

struct my_device_data platform_char_drive_data[2] =
    {
        [0] = {
            .size = 512
        },
        [1] = {
            .size = 512
        }
    };