// hknpCompoundShapeCinfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hknpShapeInstance;

struct hknpCompoundShapeCinfo
{
public:
    const hknpShapeInstance *m_instances;   // 0x0
    int m_numInstances;   // 0x8
    int m_capacity;   // 0xc
    bool m_isMutable;   // 0x10
    void *m_massConfig;   // const hknpShape::MassConfig *, 0x18
    void *m_instanceIdsOut;   // hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> *, 0x20
};   // 0x28
