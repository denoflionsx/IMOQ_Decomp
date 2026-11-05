// D:\usr\RpgUS\prog\system\sysdebug.cpp
// Debug menus: items drawn with the debug font, and the menus that move the
// cursor between them.

#include "system/font.h"
#include "system/sprite.h"
#include "system/system.h"

class ccChunkIndex;


// Int parameters: the game converts both coordinates after loading them. The
// name is ours.
inline void SetFontPos(int x, int y)
{
    font->SetPos(x, y);
}

unsigned int ccSysMenuItem::resetEvent;

void ccPrtChunkName(ccChunkIndex*)
{
}

int ccSysMenuItem::MenuFunc()
{
    switch (status) {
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
    SetFontPos(x, y);
    font->MakePacketStr(name, 0);
    return 0;
}

int ccSysMenuItemOnOff::MenuFunc()
{
    switch (status) {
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
    SetFontPos(x, y);
    font->MakePacketStr(name, 0);
    font->MakePacketStr((char*)(sw ? ":ON" : ":OFF"), 0);
    if (event & 0x2020) {
        sw = (sw + 1) & 1;
    }
    return 0;
}

int ccSysMenuItemPush::MenuFunc()
{
    switch (status) {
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
    SetFontPos(x, y);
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
    switch (status) {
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
    SetFontPos(x, y);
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

// Runs the items, the active one with this menu's pad events. Inline: the
// game's debug info has the block but not its locals. The name is ours.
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
            item->event = event & 0xFFFFFFFFL;
            item->status = 1;
        } else {
            item->event = 0;
            item->status = 0;
        }
        ret |= item->MenuFunc();
        item = item->next;
        y += 12;
    }
    return ret;
}

int ccSysMenu::MenuFunc()
{
    int ret;

    if (event & 0x5000) {
        event &= ~0x2020;
    }
    ret = ItemFunc(this->x, this->y);
    if (!ret && !(event & 0xA860)) {
        if (event & 0x1000) {
            activeItem--;
            if (activeItem < 0) {
                activeItem = itemMax - 1;
            }
        }
        if (event & 0x4000) {
            activeItem++;
            if (activeItem > itemMax - 1) {
                activeItem = 0;
            }
        }
    }
    return 0;
}

int ccSysSubMenu::MenuFunc()
{
    int ret;

    switch (status) {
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
    SetFontPos(this->x, this->y);
    font->MakePacketStr(name, 0);
    SetFontPos(this->x + 72, this->y);
    font->MakePacketStr(">", 0);
    if (!flag) {
        if (event & 0x2020) {
            flag = 1;
            if (event & 0x800) {
                goto close;
            }
        }
        return 0;
    }
    ret = ItemFunc(this->x + 80, this->y);
    if (!ret) {
        if (event & 0x800) {
        close:
            flag = 0;
            activeItem = 0;
            return 0;
        } else if (event & 0x1000) {
            activeItem--;
            if (activeItem < 0) {
                activeItem = itemMax - 1;
            }
        } else if (event & 0x4000) {
            activeItem++;
            if (activeItem > itemMax - 1) {
                activeItem = 0;
            }
        } else if (event & 0x8000) {
            flag = 0;
        }
    }
    return 1;
}
