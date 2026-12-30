// hkbMoveCharacterModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkReferencedObject;
class hkbContext;
class hkbGeneratorOutput;

class hkbMoveCharacterModifier : public hkbModifier
{
public:
    virtual ~hkbMoveCharacterModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    virtual void setInternalState(const hkReferencedObject &);

    hkVector4f m_offsetPerSecondMS;   // 0x60
    float m_timeSinceLastModify;   // 0x70
};   // 0x80
