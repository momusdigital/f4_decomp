// hkaDirectionalReferenceFrame: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hkaParameterizedReferenceFrame.h"

class hkVector4f;

class hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    virtual ~hkaDirectionalReferenceFrame();
    virtual void getParameters(hkVector4f &) const;
    virtual float getDistanceCovered() const;

    hkVector4f m_movementDir;   // 0x60
};   // 0x70
