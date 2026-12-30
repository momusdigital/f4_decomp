// CombatPathDestinationLocations: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatPathDestination.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatPath;
class CombatPathDestinationLocations : public CombatPathDestination
{
public:
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    __declspec(align(8)) uint8_t DestinationArray[0x18];   // BSTArray<BSTTuple<BGSWorldLocation,float>,BSTArrayHeapAllocator>, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetupRequest(CombatPath *) const;
    static unsigned int GetClassType();
};   // 0x18
