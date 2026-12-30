// DoorTeleportData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BGSLoadGameBuffer;
class BGSLocalizedString;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class NiPoint3;
class TESFile;
class TESForm;
class TESObjectCELL;
class TESWorldSpace;

class DoorTeleportData
{
public:
    const NiPoint3 &GetTeleportPosition();
    const NiPoint3 &GetTeleportRotation();
    TESObjectCELL *GetTeleportCell();
    const BGSLocalizedString &GetTeleportCellMapName() const;
    TESWorldSpace *GetTeleportWorldSpace();
    void GetTeleportWorldLocation(BGSWorldLocation &);
    TESForm *GetTeleportSpace();
    void SetTeleportPosition(const NiPoint3 &);
    void SetTeleportRotation(const NiPoint3 &);
    void Load(TESFile *);
    bool InitItem(TESForm *);
    void Copy(DoorTeleportData *);
    bool Compare(DoorTeleportData *);
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);

    TESObjectCELL *pTransitionCell;   // 0x0
    __declspec(align(4)) uint8_t hLinkedDoor[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
    NiPoint3 position;   // 0xc
    NiPoint3 rotation;   // 0x18
    unsigned char cFlags;   // 0x24
};   // 0x28
