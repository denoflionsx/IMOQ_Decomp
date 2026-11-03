// INCLUDE_ASM: keep a function that doesn't match yet as its original
// assembly (CLAUDE.md, "Nonmatching"):
//
//     #ifdef NON_MATCHING
//     ...C body...
//     #else
//     INCLUDE_ASM("asm/nonmatchings/<unit>/<function>.s")
//     #endif
//
// The macro expands to nothing: configure.py reads the INCLUDE_ASM lines,
// tools/extract_func.py copies the function out of the file's split assembly,
// and the link puts it between the compiled functions in the original order.
// The build compiles the file twice: without NON_MATCHING for linking, and with
// it for objdiff and matchfunc, so the C attempt can still be compared.
#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

#define INCLUDE_ASM(path)

#endif
