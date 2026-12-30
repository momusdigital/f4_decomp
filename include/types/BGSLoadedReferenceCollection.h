// BGSLoadedReferenceCollection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "ENUM_FORM_ID.h"
#include "types/LoadedReferenceMap.h"

class FindObjectIterator;
class LoadedReferenceMap;
class NiPoint3;
class TESObjectREFR;

class BGSLoadedReferenceCollection
{
public:
    static void Create();
    void AddReference(TESObjectREFR *);
    void RemoveReference(TESObjectREFR *);
    LoadedReferenceMap *GetFormTypeMap(ENUM_FORM_ID);
    void GatherObjects(FindObjectIterator &, unsigned int);
    void EnumTeleportDoorsCloseToPoint(const NiPoint3 &, float, const NiPoint3 &, float, void *, __int64) const;

    LoadedReferenceMap ItemsMap;   // 0x0
    LoadedReferenceMap WeaponsMap;   // 0x38
    LoadedReferenceMap AmmoMap;   // 0x70
    LoadedReferenceMap ContainersMap;   // 0xa8
    LoadedReferenceMap ActorsMap;   // 0xe0
    LoadedReferenceMap AttractionMap;   // 0x118
    LoadedReferenceMap TeleportDoorMap;   // 0x150
    LoadedReferenceMap FurnitureMap;   // 0x188
    LoadedReferenceMap IdleMarkerMap;   // 0x1c0
    LoadedReferenceMap MovableStaticsMap;   // 0x1f8
    LoadedReferenceMap HeadtrackTargetsMap;   // 0x230
    LoadedReferenceMap PoweredItemsMap;   // 0x268
    LoadedReferenceMap DestructibleObjectsMap;   // 0x2a0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void Destroy();
    LoadedReferenceMap *GetFurnitureMap();
    void EnumIdleMarkersCloseToPoint(const NiPoint3 &, float, void *, __int64) const;
    void EnumFurnitureCloseToPoint(const NiPoint3 &, float, void *, __int64) const;
};   // 0x2d8
