/* Metrowerks PS2 startup helpers (source/mwUtils_PS2.c) and the C++
   runtime pieces they use. Types from the game's DWARF info. */
#ifndef MWUTILS_PS2_H
#define MWUTILS_PS2_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ExceptionTableIndex {  /* size 0xc */
    /* 0x0 */ char* function_address;
    /* 0x4 */ unsigned int function_size;
    /* 0x8 */ char* exception_table;
} ExceptionTableIndex;

/* Linker symbols: the main program's static initializers and exception table. */
extern void (*__static_init[])(void);
extern void (*__static_init_end[])(void);
extern ExceptionTableIndex __exception_table_start__[];
extern ExceptionTableIndex __exception_table_end__[];

void __initialize_cpp_rts(void (**si_start)(void), void (**si_end)(void),
                          ExceptionTableIndex* et_start, ExceptionTableIndex* et_end);

void mwInit(void);
int mwBload(char* pFilePath, void* pAddress);
int mwLoadOverlay(char* pFilePath, void* pAddress);

#ifdef __cplusplus
}
#endif

#endif
