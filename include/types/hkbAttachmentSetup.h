// hkbAttachmentSetup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbAttachmentSetup : public hkReferencedObject
{
public:
    virtual ~hkbAttachmentSetup();

    float m_blendInTime;   // 0x10
    float m_moveAttacherFraction;   // 0x14
    float m_gain;   // 0x18
    float m_extrapolationTimeStep;   // 0x1c
    float m_fixUpGain;   // 0x20
    float m_maxLinearDistance;   // 0x24
    float m_maxAngularDistance;   // 0x28
    uint8_t m_attachmentType[0x1];   // hkEnum<enum hkbAttachmentSetup::AttachmentType,signed char>, 0x2c
};   // 0x30
