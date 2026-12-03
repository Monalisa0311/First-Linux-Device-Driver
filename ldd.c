#include <linux/init.h>
#include <linux/module.h>
#include <linux/proc_fs.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mona");
MODULE_DESCRIPTION("MY first line");

static struct proc_dir_entry *custom_proc_node;
static ssize_t driver_read(struct file* file_pointer, char *user_space_buffer, size_t count, loff_t* offset)
{
    char msg[]="my_driver_write_buffer\n";
    ssize_t len=strlen(msg);
    int result;
    printk("my driver read is reading\n");
    if(*offset >=len)
        return 0;
    result=copy_to_user(user_space_buffer, msg, len);
    *offset+=len;
    
    return len;
}
static const struct proc_ops my_proc_ops = {
    .proc_read = driver_read
};

static int __init ldd_init(void)
{
    // printk(KERN_INFO"Hello: Modeule loaded\n");
    printk("my_driver_init: entry\n");
    custom_proc_node = proc_create("my_ldd_driver",0444,NULL,&my_proc_ops);
    
     if (!custom_proc_node) {
        printk(KERN_ERR "Failed to create proc entry\n");
        return -1;
    }

    printk("my_driver_init: exit\n");
    return 0;
}
static void __exit ldd_exit(void)
{
    // printk(KERN_INFO"Hello: Modeule Unloaded\n");
    printk("my_driver_exit: entry\n");
    proc_remove(custom_proc_node);
    printk("my_driver_exit: exit\n");
}

module_init(ldd_init);
module_exit(ldd_exit);