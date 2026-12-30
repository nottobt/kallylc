// KallyLC KO #6 (Triple fault)
// Copyright (c) NotToBT, 2026.

#include <linux/module.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/umh.h>

struct __attribute__((packed)) nullptr {
    unsigned short size;
    unsigned long addr;
};

static int __init kallylc_init(void) {
    struct nullptr nullidt = {0, 0};
    pr_emerg("Triggering CPU triple fault! All unsaved data will be lost.\n");
    pr_info("Syncing filesystems...\n");
    asm volatile (
        "cli\n\t"
        "lidt %0\n\t"
        "int $3\n\t"
        :
        : "m" (nullidt)
        : "memory"
    );
    pr_info("Triple fault finished.\n");
    return 0;
}

static void __exit kallylc_exit(void) {
    pr_info("Exiting!!\n");
}

module_init(kallylc_init);
module_exit(kallylc_exit);

MODULE_LICENSE("GPL");
