// BGSAIWorldLocationInteriorCell: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/BGSAIWorldLocation.h"
#include "shared/BGSTypedItem.h"

class BGSLoadFormBuffer;
class BGSWorldLocation;
class IAIWorldLocation;
class TESObjectCELL;

class BGSAIWorldLocationInteriorCell : public BGSTypedItem<BGSAIWorldLocationInteriorCell,BGSAIWorldLocation>
{
public:
    virtual ~BGSAIWorldLocationInteriorCell();
    virtual IAIWorldLocation *Clone() const;
    virtual bool IsMobile() const;
    virtual bool GetWorldLocation(BGSWorldLocation &) const;
    virtual void LoadGame(BGSLoadFormBuffer *);

    TESObjectCELL *pCell;   // 0x8
    NiPoint3 Point;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static BGSAIWorldLocationInteriorCell *Allocate(TESObjectCELL *);
};   // 0x20
