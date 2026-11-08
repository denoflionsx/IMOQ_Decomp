#ifndef EE_STDARG_H
#define EE_STDARG_H

typedef char* va_list;

// EE's single-float EABI saves eight-byte argument registers before stack arguments.
#define va_start(ap, last) \
    ((ap) = (char*)__builtin_next_arg(last) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8))
#define va_end(ap) ((void)0)

#endif
