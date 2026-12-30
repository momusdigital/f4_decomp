// BGSDeferredPathHelper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;

class BGSDeferredPathHelper
{
public:
    bool CheckAndSetDeferredPath(Actor &);

    __declspec(align(8)) uint8_t spMessageQueue[0x8];   // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>, 0x0
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x8
    bool bWaitingForPathResult;   // 0x10
};   // 0x18
