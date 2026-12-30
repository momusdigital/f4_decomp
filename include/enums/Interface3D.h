// Interface3D
// src: PC_PDB_2019
#pragma once

namespace Interface3D
{
    enum ScreenMode
    {
        SM_NONE,
        SM_WORLD_ATTACHED,
        SM_SCREEN_ATTACHED,
    };

    enum PostEffect
    {
        PE_NONE,
        PE_PIPBOY,
        PE_HUD_GLASS,
        PE_HUD_GLASS_WITH_MOD,
        PE_MOD_MENU,
        PE_MOD_MENU_HIGHLIGHT_ALL,
        PE_MOD_MENU_HIGHLIGHT_ALL_NO_PULSE_OR_SCANLINES,
    };

    enum OffscreenMenuSize
    {
        OM_PIPBOY,
        OM_FULL_FRAME,
        OM_FULL_FRAME_TEXT,
    };

    enum BackgroundMode
    {
        BG_LIVE,
        BG_STATIC,
        BG_SOLID_COLOR,
    };
}
