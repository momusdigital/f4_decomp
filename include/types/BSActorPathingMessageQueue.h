// BSActorPathingMessageQueue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"

class BSActorPathingMessage;

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    bool Push(const BSActorPathingMessage &);
    bool TryPop(BSActorPathingMessage &);

    __declspec(align(8)) uint8_t MessagesA[0x28];   // BSTSmallArray<BSActorPathingMessage,1>, 0x8
    BSSpinLock MessagesALock;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool TryPush(const BSActorPathingMessage &);
};   // 0x38
