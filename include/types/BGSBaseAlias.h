// BGSBaseAlias: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class BSFixedString;
class TESFile;
class TESForm;
class TESQuest;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile *);
    virtual void InitItem(TESForm *);
    virtual const BSFixedString &QType() const;
    virtual TESQuest *QExternalQuest() const;
    virtual void ClearExternalQuest();
    virtual void UpdateFromExternalAlias() const;
    virtual BGSBaseAlias *GetLinkedAlias() const;
    unsigned int QFillType() const;
    unsigned int QID() const;
    const BSFixedString &QName() const;
    bool QAllowReuse() const;
    bool QAllowDead() const;
    bool QAllowDisabled() const;
    bool QLoadedOnly() const;
    bool QAllowReserved() const;
    bool QAllowDestroyed() const;
    bool QAllowCleared() const;
    bool QActorsOnly() const;
    unsigned int QForceToAlias() const;
    void RemoveFromLinkedExternalMap();
    void UpdateLinkedAliases() const;
    void LinkToAlias(BGSBaseAlias *);
    void DetachFromAlias(BGSBaseAlias *);

    BSFixedString AliasName;   // 0x8
    TESQuest *pOwningQuest;   // 0x10
    unsigned int uiAliasID;   // 0x18
    unsigned int uiFlags;   // 0x1c
    unsigned short eFillType;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetName(const BSFixedString &);
    bool QUsesNames() const;
    bool QFindClosestToPlayer() const;
    bool QExternallyLinked() const;
};   // 0x28
