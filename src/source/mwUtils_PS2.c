/* D:\usr\RpgUS\prog\source\mwUtils_PS2.c
   Startup helpers: start the C++ runtime, read whole files from the disc and
   load overlays (DATA/*.PRG). mwLoadOverlay is still its original assembly. */

#include "include_asm.h"
#include "mwUtils_PS2.h"
#include "sifdev.h"
#include "eekernel.h"
#include "string.h"

void mwInit(void)
{
    __initialize_cpp_rts(__static_init, __static_init_end,
                         __exception_table_start__, __exception_table_end__);
}

/* Read a whole file to pAddress. Returns its size, or -1 (or 0) on failure. */
int mwBload(char* pFilePath, void* pAddress)
{
    int rfd;
    void* pBuffer;
    int size;
    int size2;
    unsigned char argp[16];

    size = 0;
    rfd = sceOpen(pFilePath, SCE_RDONLY);
    if (rfd >= 0) {
        size = sceLseek(rfd, 0, SCE_SEEK_END);
        sceLseek(rfd, 0, SCE_SEEK_SET);
    }
    if (size > 0) {
        size2 = size;
        *(unsigned char*)argp = 0x10;
        sceDevctl("cdrom0:", 0x4382, argp, 1, 0, 0);
        pBuffer = pAddress;
        size = sceRead(rfd, pBuffer, size);
        if (size >= 0 && size != size2) {
            size = -1;
        }
    }
    if (rfd >= 0) {
        sceClose(rfd);
    }
    return size;
}

/* Load an overlay: read it, clear its .bss (size at header+0x14) and run its
   static initializers (table at header+0x18..0x1C). Returns 1 on success. */
#ifdef NON_MATCHING
/* NONMATCHING: $s2 and $s3 are swapped. The game keeps the header pointer in a
   compiler copy ($s2, created after pAddress) and advances pAddress ($s3) for
   memset; reusing pFilePath for the copy gives the right code with the two
   registers the other way round. Other spellings of the header reads and the
   memset target let the compiler drop the copy. */
int mwLoadOverlay(char* pFilePath, void* pAddress)
{
    int size;
    int result;

    result = 0;
    size = mwBload(pFilePath, pAddress);
    if (size > 0) {
        pFilePath = (char*)pAddress;
        result = ((int*)pAddress)[5];
        FlushCache(2);
        if (result) {
            pAddress = (char*)pAddress + size;
            memset(pAddress, 0, result);
        }
        __initialize_cpp_rts((void (**)(void))((int*)pFilePath)[6],
                             (void (**)(void))((int*)pFilePath)[7], 0, 0);
        result = 1;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/source/mwUtils_PS2/mwLoadOverlay.s")
#endif
