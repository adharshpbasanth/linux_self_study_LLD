/************************************************************************************************
This the global data which will be getting to the keranal when we include this informations in 
our device tree
*************************************************************************************************/



//platform specific data structure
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