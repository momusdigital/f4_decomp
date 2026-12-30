// hclShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkSimdFloat32;
class hkVector4f;

class hclShape : public hkReferencedObject
{
public:
    virtual ~hclShape();
    virtual void createTransformedShapeVirtual();
    virtual void getClosestPointVirtual(const hkVector4f &, const hkSimdFloat32 &, const unsigned short, hkVector4f &, hkVector4f &, hkSimdFloat32 &) const;
    virtual void getClosestPoint4Virtual(const hkVector4f *, const hkVector4f &, const unsigned short *, hkVector4f *, hkVector4f *, hkVector4f &) const;
    static void _batchNormalizeWithLength3(hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &, hkVector4f &);

    __declspec(align(4)) uint8_t m_type[0x4];   // hkEnum<enum hclShapeType,int>, 0x10
};   // 0x18
