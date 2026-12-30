// BGSLocAlias: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSBaseAlias.h"

class BGSKeyword;
class BGSLocation;
class TESCondition;
class TESForm;
class TESQuest;

class BGSBaseAlias;
class BGSLocAlias : public BGSBaseAlias
{
public:
    virtual ~BGSLocAlias();
    virtual void InitItem(TESForm *);
    unsigned int QForcedEventData() const;

    BGSLocation *pForcedLoc;   // 0x28
    BGSKeyword *pForcedFromAliasFilter;   // 0x30
    TESQuest *pExternalQuest;   // 0x38
    TESCondition *pConditions;   // 0x40
    unsigned int uiForcedFromAlias;   // 0x48
    unsigned int uiForcedFromEvent;   // 0x4c
    unsigned int uiForcedEventData;   // 0x50
    unsigned int uiExternalAlias;   // 0x54
    unsigned int uiClosestToAlias;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BGSLocAlias *IsLocAlias(const BGSBaseAlias *);
    static BGSLocAlias *IsLocAlias(BGSBaseAlias *);
    TESCondition *QConditions() const;
    unsigned int QClosestToAlias() const;
};   // 0x60
