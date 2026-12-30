// UIMessageQueue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

class BSFixedString;

class UIMessageQueue : public BSTSingletonSDM<UIMessageQueue,BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddMessage(const BSFixedString &, int);
    bool HasMessage(const BSTArray<BSFixedString,BSTArrayHeapAllocator> &, int) const;
    bool HasMessage(const BSFixedString &, int) const;

    __declspec(align(8)) uint8_t MessagesA[0x210];   // BSTSmallArray<std::unique_ptr<UIMessage,std::default_delete<UIMessage> >,64>, 0x8
    BSSpinLock UIMessagesLock;   // 0x218
};   // 0x220
