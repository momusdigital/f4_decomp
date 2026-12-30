// HUDInventoryChangeMessageEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFixedStringCS.h"

class ExtraDataList;
class TESBoundObject;

struct HUDInventoryChangeMessageEvent
{
public:
    // src: PC_PDB_2019
    enum ItemChangeType
    {
        ICT_ADDED,
        ICT_REMOVED,
    };

    static void HandlePlayerItemAdded(TESBoundObject *, const ExtraDataList &, unsigned int);
    static bool MatchesDisplayName(const HUDInventoryChangeMessageEvent &, const HUDInventoryChangeMessageEvent &);

    TESBoundObject *pBoundObject;   // 0x0
    BSFixedStringCS FullDisplayName;   // 0x8
    unsigned int Count;   // 0x10
    int eChangeType;   // 0x14
};   // 0x18
