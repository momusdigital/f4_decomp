// hclConvexHeightFieldShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclShape.h"
#include "types/hkTransformf.h"
#include "types/hkVector4f.h"

class hkSimdFloat32;
class hkVector4f;

class hkClass;
class hclConvexHeightFieldShape : public hclShape
{
public:
    virtual ~hclConvexHeightFieldShape();
    void setResolution(int);
    void getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    void getClosestPoint4(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    void _getClosestPointWithDist(const hkVector4f &, float, hkVector4f &, hkVector4f &) const;
    void _resolve(const hkVector4f &, unsigned int &, unsigned int &, unsigned int &, float &, float &) const;

    unsigned short m_res;   // 0x18
    unsigned short m_resIncBorder;   // 0x1a
    hkVector4f m_floatCorrectionOffset;   // 0x20
    __declspec(align(8)) uint8_t m_heights[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x30
    int m_faces[6];   // 0x40
    hkTransformf m_localToMapTransform;   // 0x60
    hkVector4f m_localToMapScale;   // 0xa0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0xb0
