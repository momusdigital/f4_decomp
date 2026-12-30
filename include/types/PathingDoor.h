// PathingDoor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "types/BSPathingDoor.h"

class BSPathingLocation;

class PathingDoor : public BSPathingDoor
{
public:
    virtual ~PathingDoor();
    static unsigned int GetClassType();
    virtual unsigned int GetType() const;
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;
    virtual bool GetThisSideDoorLoc(BSPathingLocation &) const;
    virtual bool GetOtherSideDoorLoc(BSPathingLocation &) const;
    virtual float GetApproachDistance() const;
    virtual void PrintDebugText(char *, int) const;

    unsigned int DoorID;   // 0x10
    __declspec(align(4)) uint8_t hDoor[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x14
    BSPathingLocation ThisSideDoorLoc;   // 0x18
    BSPathingLocation OtherSideDoorLoc;   // 0x48
};   // 0x78
