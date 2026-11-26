#line 2 "D:\\usr\\RpgUS\\prog\\system\\sysdebug.cpp"
#include "system/font.h"
#include "system/sprite.h"
#include "system/system.h"
#include "system/thread.h"
#include "stdio.h"

class ccChunkIndex;

// Unused
unsigned int ccSysMenuItem::activeCol;
unsigned int ccSysMenuItem::normalCol;
unsigned int ccSysMenuItem::resetEvent;

void ccPrtChunkName(ccChunkIndex*)
{
}

// Sets the font color for the item's status
static inline void SetItemColor(ccSysMenuItem* item)
{
    switch (item->status) {
    case 0:
        font->SetColor(7);
        break;
    case 1:
        font->SetColor(2);
        break;
    case 2:
        font->SetColor(2);
        break;
    }
}

// Draws the item's name at its position in its status color
static inline void DrawItemName(ccSysMenuItem* item)
{
    SetItemColor(item);
    font->SetPos(item->x, item->y);
    font->MakePacketStr(item->name, 0);
}

int ccSysMenuItem::MenuFunc()
{
    DrawItemName(this);

    return 0;
}

int ccSysMenuItemOnOff::MenuFunc()
{
    SetItemColor(this);
    font->SetPos(x, y);
    font->MakePacketStr(name, 0);
    font->MakePacketStr((char*)(sw ? ":ON" : ":OFF"), 0);

    if (event & 0x2020) {
        sw = (sw + 1) & 1;
    }
    return 0;
}

int ccSysMenuItemPush::MenuFunc()
{
    SetItemColor(this);
    font->SetPos(x, y);
    font->MakePacketStr(name, 0);

    if (event & 0x20) {
        if (func) {
            ((void (*)(ccSysMenuItemPush*))func)(this);
        }
        resetEvent = 0x800;
    }
    return 0;
}

int ccSysMenuItemSel::MenuFunc()
{
    SetItemColor(this);
    font->SetPos(x, y);
    font->MakePacketStr(name, 0);
    if (swmes) {
        font->MakePacketStr(swmes[sw], 0);

        if (event & 0x2020) {
            sw = (sw + 1) % swnum;
        }
        if (event & 0x800) {
            if (func) {
                ((void (*)(ccSysMenuItemSel*))func)(this);
            }
        }
    }
    return 0;
}

inline int ccSysMenu::ItemFunc(short x, short y)
{
    int ret;
    int i;
    ccSysMenuItem* item;

    item = root;
    ret = 0;
    for (i = 0; item; i++) {
        item->x = x;
        item->y = y;
        if (i == activeItem) {
            item->event = event & (slong)0xFFFFFFFF;
            item->status = 1;
        }
        else {
            item->event = 0;
            item->status = 0;
        }

        ret |= item->MenuFunc();
        item = item->next;
        y += 12;
    }

    return ret;
}

#line 1128
INCLUDE_ASM("asm/main/nonmatchings/system/system", MenuFunc__9ccSysMenuFv);

#line 1230
INCLUDE_ASM("asm/main/nonmatchings/system/system", MenuFunc__12ccSysSubMenuFv);
