// patches copy from 9.00 ported to 12.02
// will change to relative offsets later

// This is an open source non-commercial project. Dear PVS-Studio, please check it.
// PVS-Studio Static Code Analyzer for C, C++, C#, and Java: http://www.viva64.com

#include <Boot/Patches.hpp>

/*
    Please, please, please!
    Keep patches consistent with the used patch style for readability.
*/
void Mira::Boot::Patches::install_prerunPatches_1202()
{
#if MIRA_PLATFORM == MIRA_PLATFORM_ORBIS_BSD_1202
    // You must assign the kernel base pointer before anything is done
    if (!gKernelBase)
        return;

    // Use "kmem" for all patches
    uint8_t *kmem;

    // base 0xFFFFFFFFDAF04000

    // Enable UART
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDC94BF40 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x00;
    kmem[1] = 0x00;
    kmem[2] = 0x00;
    kmem[3] = 0x00;

    // Patch sys_dynlib_dlsym: Allow from anywhere
    // patch jump below
    // patched by BDJB LAPSE
    // kmem = (uint8_t *)&gKernelBase[0xFFFFFFFF823B7718];
    // kmem[0] = 0xE9;
    // kmem[1] = 0x3A;
    // kmem[2] = 0x01;
    // kmem[3] = 0x00;
    // kmem[4] = 0x00;
    // kmem[5] = 0x90;

    // // return 0 smth idk
    // patched by BDJB LAPSE
    // kmem = (uint8_t *)&gKernelBase[0xFFFFFFFF825BD860];
    // kmem[0] = 0x31;
    // kmem[1] = 0xC0;
    // kmem[2] = 0xC3;

    // Patch sys_mmap: Allow RWX (read-write-execute) mapping
    // patched by BDJB LAPSE
    // kmem = (uint8_t *)&gKernelBase[0xFFFFFFFF823FA717];
    // kmem[0] = 0x37;
    // kmem[3] = 0x37;

    // Patch setuid: Don't run kernel exploit more than once/privilege escalation
    // force return 0 priv_check_cred
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB2954DF - 0xFFFFFFFFDAF04000];
    kmem[0] = 0xB8;
    kmem[1] = 0x00;
    kmem[2] = 0x00;
    kmem[3] = 0x00;
    kmem[4] = 0x00;

    // Enable RWX (kmem_alloc) mapping
    // patched by BDJB LAPSE
    // kmem = (uint8_t *)&gKernelBase[0x0037BF3C];
    // kmem[0] = 0x07;

    // [MAYBE] patched by BDJB LAPSE
    // kmem = (uint8_t *)&gKernelBase[0x0037BF44];
    // kmem[0] = 0x07;

    // Patch copyin/copyout: Allow userland + kernel addresses in both params
    // copyin
    // nop out  ja      short copyin_fault
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB1C16C7 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;

    // nop out and     rdi, rax
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB1C16D3 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;
    kmem[2] = 0x90;

    // copyout
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB1C15D2 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;

    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB1C15DE - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;
    kmem[2] = 0x90;

    // Patch copyinstr
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB1C1B73 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;

    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB1C1B7F - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;
    kmem[2] = 0x90;

    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB1C1BB0 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;

    // Patch memcpy stack
    // patched by BDJB LAPSE
    // kmem = (uint8_t *)&gKernelBase[0x002714BD];
    // kmem[0] = 0xEB;

    // ptrace patches
    /*kmem = (uint8_t *)&gKernelBase[0x0010F879];
    kmem[0] = 0xEB;*/
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB26A99D - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;
    kmem[2] = 0x90;
    kmem[3] = 0x90;
    kmem[4] = 0x90;
    kmem[5] = 0x90;

    // second ptrace patch
    // via DeathRGH
    // most likely not patched by BDJB LAPSE
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB26AE71 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0xE9;
    kmem[1] = 0x7C;
    kmem[2] = 0x02;
    kmem[3] = 0x00;
    kmem[4] = 0x00;

    // setlogin patch (for autolaunch check)
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB29819C - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x48;
    kmem[1] = 0x31;
    kmem[2] = 0xC0;
    kmem[3] = 0x90;
    kmem[4] = 0x90;

    // Patch to remove vm_fault: fault on nofault entry, addr %llx
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB0E60A6 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;
    kmem[2] = 0x90;
    kmem[3] = 0x90;
    kmem[4] = 0x90;
    kmem[5] = 0x90;

    // Patch mprotect: Allow RWX (mprotect) mapping
    // [NOT SURE] patched by BDJB LAPSE
    // kmem = (uint8_t *)&gKernelBase[0x00080B8B];
    // kmem[0] = 0x90;
    // kmem[1] = 0x90;
    // kmem[2] = 0x90;
    // kmem[3] = 0x90;
    // kmem[4] = 0x90;
    // kmem[5] = 0x90;

    // flatz disable pfs signature check
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB5A19A0 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x31;
    kmem[1] = 0xC0;
    kmem[2] = 0xC3;

    // flatz enable debug RIFs
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB552B30 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0xB0;
    kmem[1] = 0x01;
    kmem[2] = 0xC3;

    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB552B60 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0xB0;
    kmem[1] = 0x01;
    kmem[2] = 0xC3;

    // Enable *all* debugging logs (in vprintf)
    // Patch by: SiSTRo
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB1E44C7 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0xEB;
    kmem[1] = 0x3B;

    // flatz allow mangled symbol in dynlib_do_dlsym
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB2BEFC7 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;
    kmem[2] = 0x90;
    kmem[3] = 0x90;
    kmem[4] = 0x90;
    kmem[5] = 0x90;

    // Enable mount for unprivileged user
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB055267 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;
    kmem[2] = 0x90;
    kmem[3] = 0x90;
    kmem[4] = 0x90;
    kmem[5] = 0x90;

    // patch suword_lwpid
    // has a check to see if child_tid/parent_tid is in kernel memory, and it in so patch it
    // Patch by: JOGolden
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB1C1992 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;

    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB1C19A1 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x90;
    kmem[1] = 0x90;

    // Patch debug setting errors
    // maybe wont work !!!!
    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB3EC746 - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x00;
    kmem[1] = 0x00;
    kmem[2] = 0x00;
    kmem[3] = 0x00;

    kmem = (uint8_t *)&gKernelBase[0xFFFFFFFFDB3ED80C - 0xFFFFFFFFDAF04000];
    kmem[0] = 0x00;
    kmem[1] = 0x00;
    kmem[2] = 0x00;
    kmem[3] = 0x00;

#endif
}
