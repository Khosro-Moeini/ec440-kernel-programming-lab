#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/tracepoint.h>
#include <linux/sched.h>
#include <linux/string.h>
#include <asm/unistd.h>

static struct tracepoint *tp_sys_enter;

static void probe(void *data, struct pt_regs *regs, long id)
{
	pr_info("sys_enter_probe: hello from probe\n");
    return;
}

static void find_tp(struct tracepoint *tp, void *priv)
{
	if (!strcmp(tp->name, "sys_enter"))
		*(struct tracepoint **)priv = tp;
}

static int __init sys_enter_probe_init(void)
{
	int ret;

	for_each_kernel_tracepoint(find_tp, &tp_sys_enter);
	if (!tp_sys_enter) {
		pr_err("sys_enter_probe: sys_enter tracepoint not found\n");
		return -ENOENT;
	}

	ret = tracepoint_probe_register(tp_sys_enter, probe, NULL);
	if (ret) {
		pr_err("sys_enter_probe: tracepoint_probe_register failed: %d\n", ret);
		return ret;
	}

	pr_info("sys_enter_probe: module loaded\n");
	return 0;
}

static void __exit sys_enter_probe_exit(void)
{
	tracepoint_probe_unregister(tp_sys_enter, probe, NULL);
	tracepoint_synchronize_unregister();
	pr_info("sys_enter_probe: module unloaded\n");
}

module_init(sys_enter_probe_init);
module_exit(sys_enter_probe_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("syscall enter probe");
