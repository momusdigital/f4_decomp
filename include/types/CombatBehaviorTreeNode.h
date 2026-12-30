// CombatBehaviorTreeNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class CombatBehaviorThread;

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual const BSFixedString &GetName() const;
    virtual void Enter(CombatBehaviorThread *) const;
    virtual void Exit(CombatBehaviorThread *) const;
    virtual void Update(CombatBehaviorThread *) const;
    virtual void Abort(CombatBehaviorThread *) const;
    virtual void SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
    virtual void LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
    virtual bool Validate(const CombatBehaviorTreeNode *) const;
    virtual const BSFixedString &GetType() const;
    void AddChild(CombatBehaviorTreeNode *);
    void AddChildren(const BSTArray<CombatBehaviorTreeNode *,BSTArrayHeapAllocator> &);
    CombatBehaviorTreeNode *FindChild(const BSFixedString &) const;

    BSFixedString Name;   // 0x8
    CombatBehaviorTreeNode *pParent;   // 0x10
    CombatBehaviorTreeNode **pChildArray;   // 0x18
    unsigned int uiChildCount;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const char *GetDisplayName() const;
    void SetName(const char *);
    unsigned int QChildCount() const;
    unsigned int FindChildIndex(const BSFixedString &) const;
    void SetParent(CombatBehaviorTreeNode *);
};   // 0x28
