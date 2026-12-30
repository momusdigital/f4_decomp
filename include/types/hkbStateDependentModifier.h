// hkbStateDependentModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkbContext;
class hkbGeneratorOutput;
class hkbModifier;
class hkbStateMachine;

class hkbStateDependentModifier : public hkbModifier
{
public:
    virtual ~hkbStateDependentModifier();
    virtual int getMaxNumChildren(int);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    void setModifier(hkbModifier *);

    hkBool m_applyModifierDuringTransition;   // 0x58
    __declspec(align(8)) uint8_t m_stateIds[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x60
    __declspec(align(8)) uint8_t m_modifier[0x8];   // hkRefPtr<hkbModifier>, 0x70
    hkBool m_isActive;   // 0x78
    hkbStateMachine *m_stateMachine;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addStateId(int);
};   // 0x88
