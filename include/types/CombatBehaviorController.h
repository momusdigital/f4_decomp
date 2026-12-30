// CombatBehaviorController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class CombatBehaviorResource;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;
class CombatController;

class AIProcess;
class CombatBlackboard;
class CombatGroup;
class CombatInventory;
class CombatState;
class TESCombatStyle;
class CombatBehaviorController
{
public:
    CombatController *QCombatController() const;
    void Update();
    void Abort();
    void AbortThreads(const CombatBehaviorTreeNode *);
    void AddThread(CombatBehaviorThread *);
    void AddThreads(const BSTArray<CombatBehaviorThread *,BSTArrayHeapAllocator> &);
    void QueueThread(CombatBehaviorThread *);
    void RemoveThread(CombatBehaviorThread *);
    CombatBehaviorThread *GetThread(unsigned int) const;
    unsigned int GetNextThreadID();
    bool GetResource(const BSFixedString &, NiPointer<CombatBehaviorResource> &);
    unsigned int GetResourcePriority(const BSFixedString &) const;
    void AddResource(CombatBehaviorResource *);
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    static CombatController *GetCurrentCombatController();
    static Actor *GetCurrentAttacker();

    __declspec(align(8)) uint8_t ResourceMap[0x30];   // BSTHashMap<BSFixedString,CombatBehaviorResource *,BSTDefaultScatterTable>, 0x0
    BSTArray<CombatBehaviorThread *,BSTArrayHeapAllocator> ThreadArray;   // 0x30
    BSTArray<CombatBehaviorThread *,BSTArrayHeapAllocator> CurrentThreadStack;   // 0x48
    CombatBehaviorThread *pDefaultThread;   // 0x60
    CombatController *pCombatController;   // 0x68
    unsigned int uiNextThreadID;   // 0x70

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Start(const CombatBehaviorTreeNode *);
    void UpdateThread(CombatBehaviorThread *);
    void RemoveResource(CombatBehaviorResource *);
    bool QUpdating() const;
    static CombatState *GetCurrentCombatState();
    static CombatInventory *GetCurrentCombatInventory();
    static CombatGroup *GetCurrentCombatGroup();
    static TESCombatStyle *GetCurrentCombatStyle();
    static CombatBlackboard *GetCurrentCombatBlackboard();
    static AIProcess *GetCurrentAttackerProcess();
};   // 0x78
