#include "linux/module.h"
#include "linux/kernel.h"
#include "linux/selinux.h"

#define SS_INITED 0xc1269324
#define SELINUX_ENABLED 0xc11582d8

int init_module(void)
{
	unsigned int *read_ptr=(void *)SS_INITED;
      	read_ptr[0]=0;
	read_ptr=(void *)SELINUX_ENABLED;
	read_ptr[0]=0;

	return 0;
}

void cleanup_module(void)
{
	printk(KERN_INFO "policydb_grab: Removing...\n");
	
}

MODULE_LICENSE("GPL");//Weird license crap?
