#define CONFIG_KEXEC 1
#include <linux/kexec.h>
#undef  VMCOREINFO_SYMBOL
#define VMCOREINFO_SYMBOL(_) do {} while (0)

extern void (*setup_mm_for_reboot_ptr)(char);
extern void (*cpu_proc_fin_ptr)(void);
extern void (*cpu_reset_ptr)(unsigned long);
extern void (*kmsg_dump_ptr)(enum kmsg_dump_reason);

