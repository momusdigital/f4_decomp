// hkbDockingDriver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkQsTransformf.h"

class hkQsTransformf;
class hkbContext;
class hkbGeneratorOutput;

class hkbDockingDriver : public hkReferencedObject
{
public:
    virtual ~hkbDockingDriver();
    void dock(const hkbContext &, hkbGeneratorOutput &);
    void getError(const hkQsTransformf &, const hkQsTransformf &, float, float, hkQsTransformf &);

    __declspec(align(8)) uint8_t m_dockingTarget[0x8];   // hkRefPtr<hkbDockingTarget>, 0x10
    hkQsTransformf m_worldFromNewReference;   // 0x20
    hkQsTransformf m_worldFromOldReference;   // 0x50
    hkQsTransformf m_lastTarget;   // 0x80
    hkQsTransformf m_firstTarget;   // 0xb0
    hkQsTransformf m_lastDesiredTarget;   // 0xe0
    float m_lastBlend;   // 0x110
};   // 0x120
