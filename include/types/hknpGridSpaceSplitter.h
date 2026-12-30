// hknpGridSpaceSplitter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSimdFloat32.h"
#include "types/hkVector4f.h"
#include "types/hknpSpaceSplitter.h"

class hkVector4f;

class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    virtual ~hknpGridSpaceSplitter();
    void getCellIdxImpl(const hkVector4f &, int *) const;
    virtual void onShiftWorld(const hkVector4f &);

    hkVector4f m_origin;   // 0x30
    hkSimdFloat32 m_shiftAxis0;   // 0x40
    hkSimdFloat32 m_shiftAxis1;   // 0x50
    hkVector4f m_axis0;   // 0x60
    hkVector4f m_axis1;   // 0x70
    __declspec(align(4)) uint8_t m_numSplits[0x4];   // hkPadSpu<int>, 0x80
    __declspec(align(4)) uint8_t m_splitMask[0x4];   // hkPadSpu<int>, 0x84
};   // 0x90
