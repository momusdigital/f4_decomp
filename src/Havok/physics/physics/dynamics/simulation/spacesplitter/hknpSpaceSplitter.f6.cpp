// Functions of Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141777730  Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter.cpp:191
class hknpSpaceSplitter : public hkBaseObject {
public:
    enum SpaceSplitterType { TYPE_GRID=2 };
    hknpSpaceSplitter(SpaceSplitterType);
    void setNumCells(int);
    void initSortedLinks(int);
    struct Link {unsigned char m_cellA,m_cellB;};
    hkArray<Link,hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;
    hkPadSpu<unsigned int> m_type;
    hkPadSpu<int> m_numGridCells,m_numLinks;
};
extern const hkVector4f xmm_000000003f8000003f80000000000000,xmm_0000000000000000000000003f800000;
extern const float real_3f000000;
class hknpGridSpaceSplitter : public hknpSpaceSplitter {
public:
    hknpGridSpaceSplitter(float cellSize,int numCells);
    virtual void onShiftWorld(const hkVector4f& origin);
    hkVector4f m_origin;
    hkSimdFloat32 m_shiftAxis0,m_shiftAxis1;
    hkVector4f m_axis0,m_axis1;
    int m_numSplits,m_splitMask;
};
// src: PC_PDB_2019 0x141777730
hknpGridSpaceSplitter::hknpGridSpaceSplitter(float cellSize,int numCells):hknpSpaceSplitter(TYPE_GRID) {
    hkSimdFloat32 cell,reciprocal;
    cell.setFromFloat(cellSize);
    reciprocal.setReciprocal<HK_ACC_23_BIT,HK_DIV_IGNORE>(cell);
    reciprocal.mul(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    hkVector4f axis0,axis1;
    axis0.setMul(reciprocal,xmm_0000000000000000000000003f800000);
    axis1.setMul(reciprocal,xmm_000000003f8000003f80000000000000);
    m_axis1=axis1;
    m_axis0=axis0;
    m_numSplits=static_cast<int>(hkMath::sqrt(static_cast<float>(numCells))+real_3f000000);
    m_splitMask=m_numSplits-1;
    setNumCells(numCells);
    initSortedLinks(numCells);
    m_origin=hkVector4f::getConstant<HK_QUADREAL_0>();
    hknpGridSpaceSplitter::onShiftWorld(hkVector4f::getConstant<HK_QUADREAL_0>());
}

