// Functions of gamebryo/corelibs/nimain/NiPoint3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/NiBinaryStream.h"
#include "NiPoint4.h"
#include "shared/Writer.h"
#include "types/NiStream.h"

// @f4 0x141b8f880  gamebryo/corelibs/nimain/NiPoint3.cpp:140
namespace ns_NiPoint3_TransformPoint {
// src: PC_PDB_2019 0x141b8f880 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts; NiPoint3A and NiTransform::operator* as brief
//      023's proven forms have them)


// Private stand-ins until include/ has the types.

class NiTransform;

// src: PDB 1.10.155 (members, constructors, assignment, TransformPoint)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    void TransformPoint(const NiTransform& aTran, NiPoint3& aTransformedPoint) const;

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator*, operator+); a point held in one SSE
// register, 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};


// src: PDB 1.10.155 (member, operator*); column i is entry i
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, operator*)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const { return m_Rotate * pt * m_fScale + NiPoint3A(m_Translate); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The point taken through the transform: rotated, scaled, then moved.
void NiPoint3::TransformPoint(const NiTransform& aTran, NiPoint3& aTransformedPoint) const
{
    aTransformedPoint = aTran * *this;
}
}   // namespace ns_NiPoint3_TransformPoint

// @f4 0x141b8f960  gamebryo/corelibs/nimain/NiPoint3.cpp:31
namespace ns_NiPoint3_LoadBinary {
struct NiBinaryStream {
    void** vtable;
    uint64_t m_uiAbsoluteCurrentPos;
};


struct NiStream {
    uint8_t unk00[0x398];
    NiBinaryStream* m_pkIstr;
};

extern "C" uint64_t NiPoint3_LoadBinary(Writer* self, NiStream& ctx)
{
    NiBinaryStream* stream = ctx.m_pkIstr;
    uint64_t n = reinterpret_cast<uint64_t(*)(NiBinaryStream*, void*, uint32_t)>(stream->vtable[5])(stream, self, 4);
    stream->m_uiAbsoluteCurrentPos += n;

    stream = ctx.m_pkIstr;
    n = reinterpret_cast<uint64_t(*)(NiBinaryStream*, void*, uint32_t)>(stream->vtable[5])(stream, reinterpret_cast<uint8_t*>(self) + 4, 4);
    stream->m_uiAbsoluteCurrentPos += n;

    stream = ctx.m_pkIstr;
    n = reinterpret_cast<uint64_t(*)(NiBinaryStream*, void*, uint32_t)>(stream->vtable[5])(stream, reinterpret_cast<uint8_t*>(self) + 8, 4);
    stream->m_uiAbsoluteCurrentPos += n;
    return n;
}
}   // namespace ns_NiPoint3_LoadBinary

// @f4 0x141b8f9f0  gamebryo/corelibs/nimain/NiPoint3.cpp:38
class DispatchInterface_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPoint3_SaveBinary(uint64_t self, uint64_t stream)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(stream + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_2b*>(value1)->Invoke(self, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(stream + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_49*>(value5)->Invoke(self + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(stream + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_67*>(value9)->Invoke(self + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    return callResult3;
}

// @f4 0x141b8fd30  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<float>(NiBinaryStream& stream, float* values, uint32_t count)
{
    uint32_t elementSize = sizeof(float);
    stream.Write(values, count * elementSize);
}

// @f4 0x141b8fd60  gamebryo/corelibs/nimain/NiStream.inl:22
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void NiStreamLoadBinary_float_NiStream(Object* object, uint64_t value)
{
    SubObject* subObject = object->unknown398;
    uint64_t result = subObject->unknown028(value, 4);
    subObject->total += result;
}

// @f4 0x141b8fd90  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_float_NiPoint3 {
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

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    NiBinaryStream* stream;

    void NiStreamSaveBinary_float(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_float(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 4);
}
}   // namespace ns_NiStreamSaveBinary_float_NiPoint3

// @f4 0x142aee890  bscore/bscoremath.h:44
extern float DEG_TO_RAD_NiPoint3;
extern float DEG_1_NiPoint3;

void init_DEG_1_NiPoint3()
{
    DEG_1_NiPoint3 = DEG_TO_RAD_NiPoint3;
}

// @f4 0x142aee8b0  bscore/bscoremath.h:58
extern float DEG_1_NiPoint3;
extern float DEG_360_NiPoint3;

// Derives one global setting from another at startup.
void init_DEG_360_NiPoint3()
{
    DEG_360_NiPoint3 = DEG_1_NiPoint3 * 360.0f;
}

// @f4 0x142aee8d0  bscore/bscoremath.h:52
extern float DEG_1_NiPoint3;
extern float DEG_90_NiPoint3;

// Derives one global setting from another at startup.
void init_DEG_90_NiPoint3()
{
    DEG_90_NiPoint3 = DEG_1_NiPoint3 * 90.0f;
}
