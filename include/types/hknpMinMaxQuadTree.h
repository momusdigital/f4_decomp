// hknpMinMaxQuadTree: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;
class hkVector4f;

class hkClass;
struct hknpMinMaxQuadTree
{
public:
    void init(int, int, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setMinMax(int, int, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void getMinMax(int, int, int, hkVector4f *, hkVector4f *) const;
    void updateRegion(int, int, int, int, float *, float *);
    void buildTree(float *, float *);

    __declspec(align(8)) uint8_t m_coarseTreeData[0x10];   // hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator>, 0x0
    hkVector4f m_offset;   // 0x10
    float m_multiplier;   // 0x20
    float m_invMultiplier;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x30
