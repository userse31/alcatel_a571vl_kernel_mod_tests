#include "linux/module.h"
#include "linux/kernel.h"
#include "linux/selinux.h"

#define POLICY_DB 0xC126921C
//Read length
#define READ_LEN 512

int init_module(void)
{
	int i;
	unsigned int *read_ptr=(void *)POLICY_DB;
        for(i=0;i<READ_LEN;i+=4){
                printk("policydb_grab: $%p: %08x%08x%08x%08x",(void*)POLICY_DB+i, read_ptr[i],read_ptr[i+1],read_ptr[i+2],read_ptr[i+3]);
        }

	return 0;
}

void cleanup_module(void)
{
	printk(KERN_INFO "policydb_grab: Removing...\n");
	
}

MODULE_LICENSE("GPL");//Weird license crap?
