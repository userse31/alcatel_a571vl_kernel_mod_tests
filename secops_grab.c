#include "linux/module.h"
#include "linux/kernel.h"
#include "linux/selinux.h"

#define SECURITY_OPS 0xC12667AC
//Read length
#define READ_LEN 0x2c4

int init_module(void)
{
	int i;
	unsigned char *read_ptr=(void *)SECURITY_OPS;
        for(i=0;i<READ_LEN;i+=2){
                printk("secops_grab: %02x%02x%02x%02x\n", read_ptr[i], read_ptr[i+1], read_ptr[i+2], read_ptr[i+3]);
        }

	return 0;
}

void cleanup_module(void)
{
	printk(KERN_INFO "secops_grab: Removing...\n");
	
}

MODULE_LICENSE("GPL");//Weird license crap?
