#include "MWCPlusLib.h"
#include "msl/stdexcept"
#include "msl/typeinfo"

static int strequal(const char* left, const char* right)
{
    for (;;) {
        if (*left != *right++) {
            return 0;
        }
        if (*left++ == 0) {
            return 1;
        }
    }
}

typedef struct type_info_struct type_info_struct;

typedef struct type_info_base_list {
    type_info_struct* baseti;
    s32 offset;
} type_info_base_list;

typedef struct type_info_ambighead {
    type_info_struct* baseti;
    s32 offset;
    s32 bases;
} type_info_ambighead;

struct type_info_struct {
    const char* tname;
    type_info_base_list* baselist;
};

typedef struct RTTIVTableHeader {
    type_info_struct* type_info_ptr;
    s32 complete_offset;
} RTTIVTableHeader;

extern "C" {
void* __get_typeid(void*, slong);
void* __dynamic_cast(void*, slong, type_info_struct*, type_info_struct*, short);
}

static type_info_struct unknown_type = { "???", 0 };

void* __get_typeid(void* object, slong offset)
{
    if (!object) {
        throw std::bad_typeid();
    }

    object = (*reinterpret_cast<RTTIVTableHeader**>(reinterpret_cast<char*>(object) + offset))->type_info_ptr;
    if (!object) {
        return &unknown_type;
    }
    return object;
}

void* __dynamic_cast(void* object, slong offset, type_info_struct* target, type_info_struct* source, short reference)
{
    if (!object) {
        return 0;
    }

    RTTIVTableHeader* header = *reinterpret_cast<RTTIVTableHeader**>(reinterpret_cast<char*>(object) + offset);
    if (header->type_info_ptr) {
        char* complete_object = reinterpret_cast<char*>(object) + header->complete_offset;
        if (!target || strequal(header->type_info_ptr->tname, target->tname)) {
            return complete_object;
        }

        type_info_base_list* entry = header->type_info_ptr->baselist;
        if (entry) {
            for (; entry->baseti; entry++) {
                if (entry->offset & 0x80000000) {
                    type_info_ambighead* group = reinterpret_cast<type_info_ambighead*>(entry);
                    s32 count = group->bases;
                    slong base_offset = entry->offset & 0x7FFFFFFF;
                    if (header->complete_offset + base_offset == 0 && strequal(entry->baseti->tname, target->tname)) {
                        entry = reinterpret_cast<type_info_base_list*>(group + 1);
                        for (s32 index = 0; index < count; index++, entry++) {
                            if (header->complete_offset + entry->offset == 0 && strequal(entry->baseti->tname, source->tname)) {
                                return complete_object + entry->offset;
                            }
                        }
                        break;
                    }
                    else {
                        entry = reinterpret_cast<type_info_base_list*>(group + 1);
                        entry += count - 1;
                    }
                }
                else {
                    if (strequal(entry->baseti->tname, target->tname)) {
                        return complete_object + entry->offset;
                    }
                }
            }
        }
    }

    if (reference) {
        throw std::bad_cast();
    }
    return 0;
}
