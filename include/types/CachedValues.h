// CachedValues: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class ActorValueInfo;
class BGSSaveFormBuffer;
class CachedValueData;

class BGSLoadFormBuffer;
class CachedValues
{
public:
    void Revert();
    void SaveGame(BGSSaveFormBuffer *);
    bool IsDirty(int) const;
    bool GetCachedActorValue(const ActorValueInfo &, float &);
    float GetCachedActorValue(const ActorValueInfo &);
    void SetCachedActorValue(const ActorValueInfo &, float);
    bool GetCachedPermanentActorValue(const ActorValueInfo &, float &);
    float GetCachedPermanentActorValue(const ActorValueInfo &);
    void SetCachedPermanentActorValue(const ActorValueInfo &, float);

    float fCachedRadius;   // 0x0
    float fCachedWidth;   // 0x4
    float fCachedLength;   // 0x8
    float fCachedForwardLength;   // 0xc
    float fCachedDPS;   // 0x10
    float fCachedEyeLevel;   // 0x14
    float fCachedWalkSpeed;   // 0x18
    float fCachedRunSpeed;   // 0x1c
    float fCachedJogSpeed;   // 0x20
    float fCachedFastWalkSpeed;   // 0x24
    unsigned int uiBooleanValues;   // 0x28
    unsigned int iFlags;   // 0x2c
    BSTArray<CachedValueData,BSTArrayHeapAllocator> pActorValueCache;   // 0x30
    BSTArray<CachedValueData,BSTArrayHeapAllocator> pPermanentActorValueCache;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadFormBuffer *);
    void SetDirty(int);
    void SetActorValueDirty(const ActorValueInfo &);
    bool IsPermanentActorValueDirty(const ActorValueInfo &) const;
    void SetPermanentActorValueDirty(const ActorValueInfo &);
    void ClearCachedActorValues();
    void SetFlag(int, bool);
};   // 0x60
