// hkGeometry: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkBool;
class hkMatrix4f;
struct hkResult;
class hkTransformf;

struct hkGeometry : public hkReferencedObject
{
public:
    virtual ~hkGeometry();
    void clear();
    hkBool isValid() const;
    hkResult appendGeometry(const hkGeometry &, const hkMatrix4f *);
    hkResult appendGeometry(const hkGeometry &, const hkTransformf &);

    __declspec(align(8)) uint8_t m_vertices[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_triangles[0x10];   // hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>, 0x20
};   // 0x30
