#include <linux/module.h>
#include <linux/export-internal.h>
#include <linux/compiler.h>

MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0xd272d446, "__x86_return_thunk" },
	{ 0xe8213e80, "_printk" },
	{ 0x43a349ca, "strlen" },
	{ 0xa61fd7aa, "__check_object_size" },
	{ 0x092a35a2, "_copy_to_user" },
	{ 0xc68d7731, "device_destroy" },
	{ 0xd2a864c6, "cdev_del" },
	{ 0xfbc10eaa, "class_destroy" },
	{ 0x0bc5fb0d, "unregister_chrdev_region" },
	{ 0x092a35a2, "_copy_from_user" },
	{ 0x9f222e1e, "alloc_chrdev_region" },
	{ 0x3d568d84, "class_create" },
	{ 0xeb9d7920, "cdev_init" },
	{ 0xd710adbf, "__kmalloc_noprof" },
	{ 0xf212d1ce, "cdev_add" },
	{ 0x0cf2b0e8, "device_create" },
	{ 0xd272d446, "__stack_chk_fail" },
	{ 0xd272d446, "__fentry__" },
	{ 0x70eca2ca, "module_layout" },
};

static const u32 ____version_ext_crcs[]
__used __section("__version_ext_crcs") = {
	0xd272d446,
	0xe8213e80,
	0x43a349ca,
	0xa61fd7aa,
	0x092a35a2,
	0xc68d7731,
	0xd2a864c6,
	0xfbc10eaa,
	0x0bc5fb0d,
	0x092a35a2,
	0x9f222e1e,
	0x3d568d84,
	0xeb9d7920,
	0xd710adbf,
	0xf212d1ce,
	0x0cf2b0e8,
	0xd272d446,
	0xd272d446,
	0x70eca2ca,
};
static const char ____version_ext_names[]
__used __section("__version_ext_names") =
	"__x86_return_thunk\0"
	"_printk\0"
	"strlen\0"
	"__check_object_size\0"
	"_copy_to_user\0"
	"device_destroy\0"
	"cdev_del\0"
	"class_destroy\0"
	"unregister_chrdev_region\0"
	"_copy_from_user\0"
	"alloc_chrdev_region\0"
	"class_create\0"
	"cdev_init\0"
	"__kmalloc_noprof\0"
	"cdev_add\0"
	"device_create\0"
	"__stack_chk_fail\0"
	"__fentry__\0"
	"module_layout\0"
;

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "01DD130F93F3F28F9B3A921");
