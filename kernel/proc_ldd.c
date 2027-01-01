#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>

#define MAX_SIZE        1024

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Loadable Kernel Module with a procfs entry");
MODULE_AUTHOR("Shashudon");

static char kBuff[MAX_SIZE] = "Hello from Kernel!!\n";


static int proc_ldd_open(struct inode *pInode, struct file *fPtr)
{
        printk("proc_ldd_open\n");
        return 0;
}

static ssize_t  proc_ldd_read(struct file *fPtr, char *uBuff, size_t iSize, loff_t *pOffset)
{
        size_t iKSize = strlen(kBuff);
        unsigned long iValue = 0;

        printk("proc_ldd_read\n");

        if(*pOffset >= iKSize)
        {
                return 0;
        }

        iValue = copy_to_user(uBuff, kBuff, iKSize);

        *pOffset += iKSize;

        memset(kBuff, '\0', sizeof(kBuff));

        return iKSize;
}

static ssize_t  proc_ldd_write(struct file *fPtr, const char *uBuff, size_t iSize, loff_t *pOffset)
{
        unsigned long iRet = 0;

        printk("proc_ldd_write\n");

        if(*pOffset >= iSize)
                return 0;

        if(iSize < MAX_SIZE - 1)
        {
                iRet = copy_from_user(kBuff, uBuff, iSize);
                *pOffset += iSize;
        }

        printk("write Successful\n");

        return iSize;
}

static struct proc_dir_entry *proc_entry = NULL;

static struct proc_ops proc_ops_obj = {
        .proc_open = proc_ldd_open,
        .proc_read = proc_ldd_read,
        .proc_write = proc_ldd_write,
        };


static int shashudon_module_init(void)
{
        proc_entry = proc_create("Shashudon_in_Linux", 0666, NULL, &proc_ops_obj);

        if(proc_entry == NULL)
        {
                printk("shashudon_module_init : error\n");
                return -1;
        }

        printk("[init]: shashudon module loaded successfully\n");
        return 0;
}

static void shashudon_module_deinit(void)
{
        proc_remove(proc_entry);
        printk("[exit]: shashudon module removed successfully\n");
}

module_init(shashudon_module_init);
module_exit(shashudon_module_deinit);
