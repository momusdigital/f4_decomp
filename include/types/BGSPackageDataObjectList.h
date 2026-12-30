// BGSPackageDataObjectList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BGSNamedPackageData.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/IAITarget.h"
#include "types/ObjectListItem.h"
#include "types/ObjectListIterInterface.h"

class AITargetContext;
class AIWorldLocationContext;
class BGSLoadFormBuffer;
class BGSPackageDataValidationContext;
class BGSSaveFormBuffer;
class BSFixedString;
class IAIWorldLocation;
class IPackageData;
class ObjectListItem;
class ObjectListIterInterface;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectREFR;

class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget>
{
public:
    virtual ~BGSPackageDataObjectList();
    virtual void Copy(const IPackageData *);
    virtual bool Compare(const IPackageData *) const;
    virtual void Load(TESFile *);
    static const BSFixedString &QTypeS();
    virtual void InitItem(TESForm *);
    virtual void GetDescription(BSStringT<char,-1,DynamicMemoryManagementPol> &, TESForm *) const;
    virtual bool Validate(BGSPackageDataValidationContext &) const;
    virtual const IAIWorldLocation *AllocateLocation(AIWorldLocationContext &) const;
    virtual bool IsRefAtLocation(AIWorldLocationContext &, TESObjectREFR *) const;
    virtual TESBoundObject *GetObjectA(AITargetContext &) const;
    virtual unsigned int GetAcquireType() const;
    virtual bool IsValidTarget(AITargetContext &, const TESObjectREFR &) const;
    virtual bool GetHasFurtherTargets() const;
    virtual void AdvanceToNextTarget();
    virtual ObjectListIterInterface *GetIterInterface();
    bool IsEmpty() const;
    void SortedInsert(ObjectListItem &);
    void Clear();
    void Randomize();
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);

    ObjectListIterInterface IterInterface;   // 0x18
    BSTArray<ObjectListItem,BSTArrayHeapAllocator> Array;   // 0x20
    float fRadius;   // 0x38
};   // 0x40
