// Functions of Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a9e00  Havok/behavior/behavior/generator/behaviorreference/hkbBehaviorReferenceGenerator.cpp:50

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    unsigned char m_padding[0x38];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}


class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    hkbBehaviorReferenceGenerator(hkFinishLoadedObjectFlag flag);

    hkStringPtr m_behaviorName;
};

// src: PC_PDB_2019 0x1418a9e00
hkbBehaviorReferenceGenerator::hkbBehaviorReferenceGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag)
    , m_behaviorName(flag)
{
    if (flag.m_finishing)
        m_flagsByte = 2;
}
