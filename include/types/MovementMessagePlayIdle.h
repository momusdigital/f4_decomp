// MovementMessagePlayIdle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/MovementCorrection.h"
#include "types/MovementMessage.h"

class MovementMessagePlayIdle : public MovementMessage
{
public:
    virtual ~MovementMessagePlayIdle();

    MovementCorrection Correction;   // 0x10
    BSFixedString DynamicAnimationFilename;   // 0xa0
    __declspec(align(8)) uint8_t spRequester[0x8];   // BSTSmartPointer<IMovementPlayIdleResult,BSTSmartPointerIntrusiveRefCount>, 0xa8
    unsigned int IdleFormID;   // 0xb0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0xb8
