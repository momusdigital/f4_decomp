// CombatBehaviorThread: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatBehaviorStack.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorController;
class CombatBehaviorTreeNode;

class CombatBehaviorThread
{
public:
    // src: PC_PDB_2019
    enum STATUS
    {
        NORMAL,
        FAILED,
        ABORTED,
        STATUS_COUNT,
    };

    // src: PC_PDB_2019
    enum STATE
    {
        ASCENDING,
        UPDATING,
        DESCENDING,
        RESTARTING,
    };

    bool StartUpdate();
    bool Update();
    void Ascend(const CombatBehaviorTreeNode *);
    void Ascend();
    void Descend(const CombatBehaviorTreeNode *);
    void Descend(unsigned int);
    void Restart();
    CombatBehaviorController *QController() const;
    bool QFlag(int) const;
    int QStatus() const;
    bool GetInitialUpdate() const;
    bool GetAscendingUpdate() const;
    bool CheckParent(const CombatBehaviorThread *) const;
    bool CheckRelated(const CombatBehaviorThread *) const;
    void Resume();
    void Abort();
    void Suspend();
    void Unsuspend();
    void SetFailed(bool);
    void AddChildThread(CombatBehaviorThread *);
    unsigned int GetChildIndex() const;
    bool ContainsNode(const CombatBehaviorTreeNode *) const;
    static void Save(BGSSaveFormBuffer *, CombatBehaviorThread *);
    static void Load(BGSLoadFormBuffer *, CombatBehaviorThread *);
    void SetAborted();
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);

    CombatBehaviorStack Stack;   // 0x0
    __declspec(align(8)) uint8_t StackFrameArray[0x110];   // BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const *,unsigned int>,16>, 0x10
    unsigned int uiStackPosition;   // 0x120
    __declspec(align(8)) uint8_t ContextPtr[0x10];   // CombatBehaviorThread::ObjectPtr, 0x128
    const CombatBehaviorTreeNode *pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode *pPreviousNode;   // 0x140
    int eStatus;   // 0x148
    int eState;   // 0x14c
    __declspec(align(4)) uint8_t Flags[0x4];   // CombatFlagsT<int>, 0x150
    unsigned int uiThreadID;   // 0x154
    CombatBehaviorController *pController;   // 0x158
    CombatBehaviorThread *pParentThread;   // 0x160
    __declspec(align(8)) uint8_t ChildThreadArray[0x30];   // BSTSmallArray<CombatBehaviorThread *,4>, 0x168

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const CombatBehaviorTreeNode *QPreviousNode() const;
    bool QCompleted() const;
    bool QAborted() const;
    unsigned int QThreadID() const;
    void Pause();
    unsigned int QChildThreadCount() const;
    CombatBehaviorThread *QChildThread(unsigned int) const;
};   // 0x198
