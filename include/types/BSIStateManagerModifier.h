// BSIStateManagerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkStringPtr;
class hkbCharacter;
class hkbContext;
class hkbStateMachine;

class BSIStateManagerModifier : public hkbModifier
{
public:
    virtual ~BSIStateManagerModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    void OnStateEntry(const hkbContext &, hkbStateMachine &);

    int m_iStateVar;   // 0x58
    __declspec(align(8)) uint8_t m_stateData[0x10];   // hkArray<BSIStateManagerModifier::BSiStateData,hkContainerHeapAllocator>, 0x60
    __declspec(align(8)) uint8_t m_myStateListener[0x18];   // BSIStateManagerModifier::BSIStateManagerStateListener, 0x70
};   // 0x88
