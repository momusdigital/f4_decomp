// hkaAngularReferenceFrame: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkaParameterizedReferenceFrame.h"

class hkVector4f;
class hkaDefaultAnimatedReferenceFrame;

class hkClass;
class hkaAngularReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    virtual ~hkaAngularReferenceFrame();
    virtual void getParameters(hkVector4f &) const;
    virtual float getDistanceCovered() const;
    void initialize(const hkaDefaultAnimatedReferenceFrame *);

    float m_topAngle;   // 0x60
    float m_radius;   // 0x64

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x70
