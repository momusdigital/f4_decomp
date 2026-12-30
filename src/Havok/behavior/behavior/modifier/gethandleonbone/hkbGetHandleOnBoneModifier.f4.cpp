// Functions of Havok/behavior/behavior/modifier/gethandleonbone/hkbGetHandleOnBoneModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ede050  Havok/behavior/behavior/modifier/gethandleonbone/hkbGetHandleOnBoneModifier.cpp:37


class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag);
    unsigned char m_padding50_58[0x58 - 0x50];
};

inline hkbModifier::hkbModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkbGetHandleOnBoneModifier : public hkbModifier
{
public:
    hkbGetHandleOnBoneModifier(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding58_60[0x60 - 0x58];
    hkStringPtr m_localFrameName;
};

// src: PC_PDB_2019 0x141ede050
hkbGetHandleOnBoneModifier::hkbGetHandleOnBoneModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
    , m_localFrameName(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0x5e;
    }
}
