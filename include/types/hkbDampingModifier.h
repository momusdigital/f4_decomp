// hkbDampingModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;

class hkbDampingModifier : public hkbModifier
{
public:
    virtual ~hkbDampingModifier();
    virtual void activate(const hkbContext &);
    virtual hkbNode *cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject *createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);

    float m_kP;   // 0x58
    float m_kI;   // 0x5c
    float m_kD;   // 0x60
    hkBool m_enableScalarDamping;   // 0x64
    hkBool m_enableVectorDamping;   // 0x65
    float m_rawValue;   // 0x68
    float m_dampedValue;   // 0x6c
    hkVector4f m_rawVector;   // 0x70
    hkVector4f m_dampedVector;   // 0x80
    hkVector4f m_vecErrorSum;   // 0x90
    hkVector4f m_vecPreviousError;   // 0xa0
    float m_errorSum;   // 0xb0
    float m_previousError;   // 0xb4
};   // 0xc0
