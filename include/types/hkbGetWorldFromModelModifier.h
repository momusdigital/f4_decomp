// hkbGetWorldFromModelModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"
#include "types/hkbModifier.h"

class hkReferencedObject;
class hkbContext;
class hkbGeneratorOutput;

class hkbGetWorldFromModelModifier : public hkbModifier
{
public:
    virtual ~hkbGetWorldFromModelModifier();
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void setInternalState(const hkReferencedObject &);

    hkVector4f m_translationOut;   // 0x60
    hkQuaternionf m_rotationOut;   // 0x70
};   // 0x80
