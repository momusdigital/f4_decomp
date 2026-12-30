// Functions of gamebryo/corelibs/nimain/NiPlane in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "shared/Vector3.h"

// @f4 0x141baac60  gamebryo/corelibs/nimain/NiPlane.cpp:21
// src: PC_PDB_2019 0x141baac60
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct Point
{
    float x;          // 0x00
    float y;          // 0x04
    float z;          // 0x08
    volatile int w;   // 0x0c

    Point* init();
};

Point* Point::init()
{
    x = NiPoint3_ZERO;
    y = NiPoint3_ZERO_y;
    z = NiPoint3_ZERO_z;
    w = 0;
    return this;
}

// @f4 0x141baaca0  gamebryo/corelibs/nimain/NiPlane.cpp:27
struct Plane { Vector3 normal; float constant; Plane(const Vector3& n,float c); };
Plane::Plane(const Vector3& n,float c):normal(n),constant(c) {}

// @f4 0x141baacc0  gamebryo/corelibs/nimain/NiPlane.cpp:33
struct Vec4
{
    float x;
    float y;
    float z;
    float w;
};

Vec4* NiPlane_ctor_NiPoint3(Vec4* result, const Vec4* a, const Vec4* b)
{
    result->x = a->x;
    result->y = a->y;
    result->z = a->z;
    result->w = a->x * b->x + a->y * b->y + a->z * b->z;
    return result;
}

// @f4 0x141baae50  gamebryo/corelibs/nimain/NiPlane.cpp:53
namespace ns_NiPlane_LoadBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

// A record with a 4-byte field at +0xc.  src: reasoned name
struct NiPlane {
    char unknown000[0xc];
    uint32_t m_fConstant;

    void NiPlane_LoadBinary(NiStream& file);
};

void NiPoint3_LoadBinary(NiPlane* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiPlane::NiPlane_LoadBinary(NiStream& stream)
{
    NiPoint3_LoadBinary(this, &stream);
    NiBinaryStream* s = stream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_fConstant, 4);
}
}   // namespace ns_NiPlane_LoadBinary

// @f4 0x141baaea0  gamebryo/corelibs/nimain/NiPlane.cpp:59
namespace ns_NiPlane_SaveBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;
};

// A record with a 4-byte field at +0xc.  src: reasoned name
struct NiPlane {
    char unknown000[0xc];
    uint32_t m_fConstant;

    void NiPlane_SaveBinary(NiStream& file);
};

void NiPoint3_SaveBinary(NiPlane* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiPlane::NiPlane_SaveBinary(NiStream& stream)
{
    NiPoint3_SaveBinary(this, &stream);
    NiBinaryStream* s = stream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_fConstant, 4);
}
}   // namespace ns_NiPlane_SaveBinary
