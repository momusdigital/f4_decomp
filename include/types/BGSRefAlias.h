// BGSRefAlias: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BGSBaseAlias.h"

class BGSBaseAlias;
class BGSKeyword;
class BGSLocationRefType;
class BGSVoiceType;
class BSFixedString;
class TESBoundObject;
class TESCondition;
class TESFile;
class TESForm;
class TESLevItem;
class TESNPC;
class TESPackage;
class TESQuest;

class BGSMessage;
class BGSOverridePackCollection;
class SpellItem;
class BGSRefAlias : public BGSBaseAlias
{
public:
    virtual ~BGSRefAlias();
    static const BGSRefAlias *IsRefAlias(const BGSBaseAlias *);
    static BGSRefAlias *IsRefAlias(BGSBaseAlias *);
    virtual bool Load(TESFile *);
    virtual void InitItem(TESForm *);
    BGSLocationRefType *QForcedRefType() const;
    unsigned int QForcedFromEvent() const;
    unsigned int QForcedEventData() const;
    bool QRunOnAllEventRefs() const;
    TESBoundObject *QCreateObject() const;
    virtual TESQuest *QExternalQuest() const;
    TESNPC *QUniqueActor() const;
    virtual const BSFixedString &QType() const;
    bool HasKeyword(const BGSKeyword *) const;
    const BSTArray<TESPackage *,BSTArrayHeapAllocator> *QAliasPackageArray() const;
    virtual void UpdateFromExternalAlias() const;
    void SetDeathItem(TESLevItem *);
    void SetForcedVoiceType(BGSVoiceType *);
    void *QFromAliasFillData() const;
    void *QFromAliasFillData();
    void *QNearAliasFillData() const;
    void *QNearAliasFillData();
    void *QFromEventFillData() const;
    void *QFromEventFillData();
    void *QCreatedFillData() const;
    void *QCreatedFillData();
    void *QUniqueActorFillData() const;
    void *QUniqueActorFillData();

    __declspec(align(8)) uint8_t FillData[0x18];   // BGSRefAlias::GenericFillData, 0x28
    TESCondition *pConditions;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void KillSDM();
    unsigned int QCreateAtAliasRaw() const;
    unsigned int QCreateAtAlias() const;
    bool QCreateInFlag() const;
    unsigned int QCreateLevelMod() const;
    unsigned int QClosestToAlias() const;
    TESCondition *QAliasConditions() const;
    const BSTArray<SpellItem *,BSTArrayHeapAllocator> *QAliasSpellArray() const;
    BGSMessage *QDisplayName() const;
    const BGSOverridePackCollection *QAliasOverridePackageData() const;
    void *QLinkedAliasArray() const;
    TESLevItem *GetDeathItem() const;
    BGSVoiceType *GetForcedVoiceType() const;
};   // 0x48
