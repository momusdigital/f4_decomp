#pragma once
#include "f4_common.h"

class BGSSaveLoadManager {
public:
    // src: PC_PDB_2019
    enum QUEUED_TASK
    {
        QUEUED_AUTO_SAVE = 1,
        QUEUED_FORCE_SAVE,
        QUEUED_LOAD_MOST_RECENT_SAVE = 4,
        QUEUED_QUICK_SAVE = 8,
        QUEUED_QUICK_LOAD = 0x10,
        QUEUED_QUICK_NEW_SAVE = 0x20,
        QUEUED_LOAD_GAME = 0x40,
        QUEUED_SYS_UTIL_LOAD_GAME = 0x80,
        QUEUED_MISSING_CONTENT_LOAD = 0x100,
        QUEUED_AUTO_SAVE_COMMIT = 0x200,
        QUEUED_QUICK_SAVE_COMMIT = 0x400,
        QUEUED_CAPTURE_FACE_GEN = 0x800,
        QUEUED_BUILD_SAVE_GAME_LIST = 0x1000,
        QUEUED_REFRESH_SCREENSHOT = 0x2000,
        QUEUED_SAVE_AND_QUIT = 0x4000,
        QUEUED_CONFIRM_MODS_LOAD = 0x8000,
        QUEUED_SAVE_AND_QUIT_TO_DESKTOP = 0x10000,
    };

    // src: PC_PDB_2019
    enum SAVEFILE_TYPE
    {
        SAVEFILE_SCREENSHOT,
        SAVEFILE_LOAD,
        SAVEFILE_SAVE,
    };

    // src: PC_PDB_2019
    enum SAVEFILE_CATEGORY
    {
        SAVEFILE_USER,
        SAVEFILE_AUTO,
        SAVEFILE_QUICK,
        SAVEFILE_EXIT,
    };

	uint8_t _pad[0x3c];
	bool bSkipWrites;
};
