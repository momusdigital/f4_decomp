// Functions of game/misc/AppDebugContexts in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "havok_base.h"
#include <intrin.h>
#include "enums/DEBUG_CONTEXT.h"

// @f4 0x140d0b100  game/misc/AppDebugContexts.cpp:20
struct ProfilerCategory
{
    const char* name;
    uint32_t id;
    uint32_t unk0c;
};

ProfilerCategory* DebugContextTracker_GetUserContextInfo(ProfilerCategory* category, uint32_t aeUserContext)
{
    category->id = aeUserContext;

    switch (aeUserContext)
    {
    case DEBUG_CONTEXT_USER_0:
        category->name = "Artificial Intelligence";
        category->unk0c = 0;
        break;
    case 13:
        category->name = "Pathfinding";
        category->unk0c = 12;
        break;
    case 14:
        category->name = "Combat AI";
        category->unk0c = 12;
        break;
    default:
        category->name = 0;
        category->unk0c = 0;
        break;
    }

    return category;
}
