// SandboxFurnitureInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSSaveFormBuffer;
class SandboxFurnitureInfo
{
public:
    unsigned int uiCurrentPathToEntryIndex;   // 0x0
    __declspec(align(8)) uint8_t spPathToRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x8
    __declspec(align(8)) uint8_t CurrentPathToEntry[0x30];   // InteractionUtils::EntryPoint, 0x10
    unsigned int uiCurrentPathToMarkerID;   // 0x40
    unsigned int uiCurrentProcedureTargetIndex;   // 0x44
    bool bHasWalkingEnter;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool HasWalkingEnter();
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x50
