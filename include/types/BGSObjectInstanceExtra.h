// BGSObjectInstanceExtra: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "shared/BSDataBufferHeapAllocator.h"
#include "shared/BSStringT.h"
#include "shared/BSTDataBuffer.h"
#include "shared/DynamicMemoryManagementPol.h"

class Actor;
class ActorValueInfo;
class BGSAttachParentArray;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSExtraData;
struct QueueData;
class TBO_InstanceData;
class TESBoundObject;
class TESObjectREFR;

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    virtual ~BGSObjectInstanceExtra();
    void *GetItem(const TESBoundObject &) const;
    unsigned int GetNumMods(bool) const;
    unsigned int Queue(const QueueData &) const;
    unsigned int Attach3D(QueueData &) const;
    unsigned int RemoveMod(void *, unsigned char);
    unsigned int RemoveInvalidMods(const BGSAttachParentArray *);
    static BGSObjectInstanceExtra *MakeCopy(const BSExtraData &);
    static void *GetModFromID(unsigned int);
    bool GenerateName(const TESBoundObject &, TBO_InstanceData *, BSStringT<char,-1,DynamicMemoryManagementPol> &);
    bool RemoveModsOnLimb(Actor &, const ActorValueInfo &, unsigned int &, void *);
    bool UpdateLimbSubsegmentDamage(Actor &, const ActorValueInfo &, float, float);
    void RecreateSubsegmentDamage(const TESObjectREFR &, bool) const;
    void LoadGame(BGSLoadFormBuffer *);
    void InitLoadGame(BGSLoadFormBuffer *);
    void SaveGame(BGSSaveFormBuffer *) const;
    virtual bool CompareImpl(const BSExtraData &) const;

    const BSTDataBuffer<1,BSDataBufferHeapAllocator> *pValues;   // 0x18
    unsigned short usItemIndex;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int TryQueue(const QueueData &);
};   // 0x28
