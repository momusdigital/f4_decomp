// hkbComputeDirectionModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkReferencedObject;
class hkbContext;

class hkClass;
class hkbComputeDirectionModifier : public hkbModifier
{
public:
    virtual ~hkbComputeDirectionModifier();
    virtual void activate(const hkbContext &);
    virtual hkReferencedObject *createInternalState();

    hkVector4f m_pointIn;   // 0x60
    hkVector4f m_pointOut;   // 0x70
    float m_groundAngleOut;   // 0x80
    float m_upAngleOut;   // 0x84
    float m_verticalOffset;   // 0x88
    hkBool m_reverseGroundAngle;   // 0x8c
    hkBool m_reverseUpAngle;   // 0x8d
    hkBool m_projectPoint;   // 0x8e
    hkBool m_normalizePoint;   // 0x8f
    hkBool m_computeOnlyOnce;   // 0x90
    hkBool m_computedOutput;   // 0x91

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0xa0
