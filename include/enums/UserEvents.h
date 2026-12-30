// UserEvents
// src: PC_PDB_2019
#pragma once

namespace UserEvents
{
    enum SENDER_ID
    {
        SENDER_NONE,
        SENDER_GAMEPLAY,
        SENDER_MENU,
        SENDER_SCRIPT,
    };

    enum USER_EVENT_FLAG
    {
        UEF_MOVEMENT = 1,
        UEF_LOOKING,
        UEF_ACTIVATE = 4,
        UEF_MENU = 8,
        UEF_CONSOLE = 0x10,
        UEF_POV_SWITCH = 0x20,
        UEF_FIGHTING = 0x40,
        UEF_SNEAKING = 0x80,
        UEF_MAIN_FOUR = 0x100,
        UEF_WHEEL_ZOOM = 0x200,
        UEF_JUMPING = 0x400,
        UEF_VATS = 0x800,
        UEF_ALL = -1,
    };

    enum INPUT_CONTEXT_ID
    {
        ICI_MAIN_GAMEPLAY,
        ICI_BASIC_MENU_NAV,
        ICI_THUMB_NAV,
        ICI_VIRT_CONTROLLER,
        ICI_CURSOR,
        ICI_LTHUMB_CURSOR,
        ICI_CONSOLE,
        ICI_DEBUG_TEXT,
        ICI_BOOK,
        ICI_DEBUG_OVERLAY,
        ICI_TFC,
        ICI_DEBUG_MAP,
        ICI_LOCKPICK,
        ICI_VATS,
        ICI_VATS_PLAYBACK,
        ICI_MULTI_ACTIVATE,
        ICI_WORKSHOP,
        ICI_SCOPE,
        ICI_SITWAIT,
        ICI_LOOKSMENU,
        ICI_WORKSHOP_ADDENDUM,
        ICI_PAUSEMENU,
        ICI_LEVELUPMENU,
        ICI_LEVELUPMENU_PREVNEXT,
        ICI_MAINMENU,
        ICI_QUICKCONTAINERMENU,
        ICI_SPECIALACTIVATEROLLOVER,
        ICI_TWOBUTTONROLLOVER,
        ICI_QUICKCONTAINERMENU_PERK,
        ICI_VERTIBIRD,
        ICI_PLAYBINKMENU,
        ICI_ROBOT_MOD_ADDENDUM,
        ICI_CREATION_CLUB,
        ICI_COUNT,
        ICI_NONE,
    };
}
