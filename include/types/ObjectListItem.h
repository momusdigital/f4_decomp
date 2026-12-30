// ObjectListItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IAITarget.h"

class AIWorldLocationContext;
class BGSPackageDataValidationContext;
class BGSSaveFormBuffer;
class IAIWorldLocation;
class TESBoundObject;
class TESObjectREFR;

class ObjectListItem : public IAITarget
{
public:
    virtual ~ObjectListItem();
    virtual void Save();
    virtual const IAIWorldLocation *AllocateLocation(AIWorldLocationContext &) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext &, TESObjectREFR *) const;
    virtual bool Validate(BGSPackageDataValidationContext &) const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;

    __declspec(align(4)) uint8_t hRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x10
    TESBoundObject *pObject;   // 0x18
    int iAmount;   // 0x20
    unsigned int uiAcquireType;   // 0x24
    float fSortDist;   // 0x28
    float fRadius;   // 0x2c
};   // 0x30
