// Functions of shared/extradata/TeleportData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "types/TESObjectCELL.h"

// @f4 0x1400e0660  shared/extradata/TeleportData.cpp:521

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t iPtr;
};

template <class T, class H>
class BSPointerHandle {
public:
    H handle;
};

class DoorTeleportData {
public:
    TESObjectCELL* pTransitionCell;                                             // 0x00
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;  // 0x08
    NiPoint3 position;                                                          // 0x0C
    NiPoint3 rotation;                                                          // 0x18
    unsigned char cFlags;                                                       // 0x24

    bool Compare(DoorTeleportData* apCompare);
};

// src: PC_PDB_2019 0x1400e0660
bool DoorTeleportData::Compare(DoorTeleportData* apCompare)
{
    if (hLinkedDoor.handle.iPtr != apCompare->hLinkedDoor.handle.iPtr
        || pTransitionCell != apCompare->pTransitionCell
        || position.x != apCompare->position.x
        || position.y != apCompare->position.y
        || position.z != apCompare->position.z
        || rotation.x != apCompare->rotation.x
        || rotation.y != apCompare->rotation.y
        || rotation.z != apCompare->rotation.z)
        return true;

    if (cFlags != apCompare->cFlags)
        return true;

    return false;
}
