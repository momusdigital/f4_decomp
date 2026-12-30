// BSEventOnFalseToTrueModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkStringPtr;
class hkbCharacter;

class BSEventOnFalseToTrueModifier : public hkbModifier
{
public:
    virtual ~BSEventOnFalseToTrueModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;

    hkBool m_bEnableEvent1;   // 0x58
    hkBool m_bVariableToTest1;   // 0x59
    hkbEventProperty m_EventToSend1;   // 0x60
    hkBool m_bEnableEvent2;   // 0x70
    hkBool m_bVariableToTest2;   // 0x71
    hkbEventProperty m_EventToSend2;   // 0x78
    hkBool m_bEnableEvent3;   // 0x88
    hkBool m_bVariableToTest3;   // 0x89
    hkbEventProperty m_EventToSend3;   // 0x90
    bool m_bSlot1ActivatedLastFrame;   // 0xa0
    bool m_bSlot2ActivatedLastFrame;   // 0xa1
    bool m_bSlot3ActivatedLastFrame;   // 0xa2
};   // 0xa8
