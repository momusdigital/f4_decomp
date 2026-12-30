// MessageMenuManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

class IMessageBoxCallback;
class MessageBoxData;

class MessageMenuManager : public BSTSingletonSDM<MessageMenuManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void Create(const char *, const char *, IMessageBoxCallback *, int, const char *, const char *, const char *, const char *, bool);
    void CreateOKMessage(const char *, const char *, IMessageBoxCallback *, int, bool);
    void CreateYesNoMessage(const char *, const char *, IMessageBoxCallback *, int, bool, bool);
    void ShowMessages();
    MessageBoxData *GetNextMessage();
    bool QMessagesArrayEmpty() const;

    BSReadWriteLock MessageRWLock;   // 0x4
    BSTArray<MessageBoxData *,BSTArrayHeapAllocator> MessagesA;   // 0x10
    int CurrentWarningContext;   // 0x28
    bool DisabledWarningsA[34];   // 0x2c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CanShowMessage(int);
    void DisableCurrentWarningContext();
};   // 0x50
