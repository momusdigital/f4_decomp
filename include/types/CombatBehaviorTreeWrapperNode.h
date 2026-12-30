// CombatBehaviorTreeWrapperNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatBehaviorTreeNode.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;

class CombatBehaviorTreeWrapperNode : public CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeWrapperNode();
    virtual const BSFixedString &GetName() const;
    virtual void Enter(CombatBehaviorThread *) const;
    virtual void Exit(CombatBehaviorThread *) const;
    virtual void Update(CombatBehaviorThread *) const;
    virtual void Abort(CombatBehaviorThread *) const;
    virtual void SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
    virtual void LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
    virtual bool Validate(const CombatBehaviorTreeNode *) const;

    CombatBehaviorTreeNode *pNode;   // 0x28
};   // 0x30
