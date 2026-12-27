#include "linux/module.h"
#include "linux/kernel.h"
#include "linux/selinux.h"

//This..... Actually seems to work?
//Problem is while it seems to become possible to muck around via that temp root shell over ADB, everything else on the phone breaks. Can't opens apps and stuff.

#define SS_INITED 0xc1269324
#define SELINUX_ENABLED 0xc11582d8
#define RESET_SECURITY_OPS 0xc0314fa4
#define AVC_DISABLE 0xc03184e4

int init_module(void)
{
	void (*reset_security_ops)(void);
	void (*avc_disable)(void);
	unsigned int *read_ptr=(void *)SS_INITED;
      	reset_security_ops=(void*)RESET_SECURITY_OPS;
	avc_disable=(void*)AVC_DISABLE;
	read_ptr[0]=0;
	read_ptr=(void *)SELINUX_ENABLED;
	read_ptr[0]=0;	
	(*reset_security_ops)();
	(*avc_disable)();
	return 0;
}

void cleanup_module(void)
{
	printk(KERN_INFO "policydb_grab: Removing...\n");
	
}

MODULE_LICENSE("GPL");//Weird license crap?
