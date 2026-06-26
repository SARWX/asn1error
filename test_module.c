#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/proc_fs.h>
#include "test_seqvsof.asn1.h"

MODULE_LICENSE("GPL");

extern int test_asn1_ber_decoder(const struct asn1_decoder *decoder,
                     void *context,
                     const unsigned char *data,
                     size_t datalen);

int test_note_int(void *ctx, size_t hdrlen, unsigned char tag,
                  const void *value, size_t vlen)
{
    pr_info("  INT: %zu bytes\n", vlen);
    return 0;
}

int test_note_time(void *ctx, size_t hdrlen, unsigned char tag,
                    const void *value, size_t vlen)
{
    pr_info("  TIME: %zu bytes\n", vlen);
    return 0;
}

int test_note_oid(void *ctx, size_t hdrlen, unsigned char tag,
                   const void *value, size_t vlen)
{
    pr_info("  OID: %zu bytes\n", vlen);
    return 0;
}

static ssize_t test_store(struct file *file, const char __user *buf,
                           size_t count, loff_t *pos)
{
    void *data;
    int ret;

    data = kmalloc(count, GFP_KERNEL);
    if (!data) return -ENOMEM;
    if (copy_from_user(data, buf, count)) { kfree(data); return -EFAULT; }

    pr_info("=== Testing %zu bytes ===\n", count);
    ret = test_asn1_ber_decoder(&test_seqvsof_decoder, NULL, data, count);
    pr_info("=== Result: %d ===\n", ret);

    kfree(data);
    return ret ? ret : count;
}

static const struct proc_ops test_proc_ops = {
    .proc_write = test_store,
};

static int __init test_init(void)
{
    proc_create("asn1_test", 0200, NULL, &test_proc_ops);
    return 0;
}

static void __exit test_exit(void)
{
    remove_proc_entry("asn1_test", NULL);
}

module_init(test_init);
module_exit(test_exit);
