// Inline constructors for the system object's debug menus, kept apart from
// system.h (see syslayer_ctor.h). Each constructor clears its base's fields
// again: the game's code stores them once per level.
#ifndef SYSTEM_CTOR_H
#define SYSTEM_CTOR_H

#include "system/system.h"

inline ccSysMenuItem::ccSysMenuItem()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
    name = "----";
}

inline ccSysMenu::ccSysMenu()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
    name = "----";
    root = 0;
    activeItem = 0;
    itemMax = 0;
}

inline ccSysSubMenu::ccSysSubMenu()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
    name = "----";
    root = 0;
    activeItem = 0;
    itemMax = 0;
    flag = 0;
}

inline ccSysMenuItemPush::ccSysMenuItemPush()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
    name = "----";
}

inline ccSysMenuItemOnOff::ccSysMenuItemOnOff()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
    name = "----";
    sw = 0;
}

inline ccSysMenuItemSel::ccSysMenuItemSel()
{
    x = 0;
    y = 0;
    event = 0;
    status = 0;
    next = 0;
    name = "----";
    sw = 0;
    swnum = 0;
    swmes = 0;
    func = 0;
}

#endif
