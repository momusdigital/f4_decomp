// src/f4staging/f4blk_141ba0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141ba9200
namespace f4m_141ba9200 {
void FUN_141ba8c10(void*, float, void*, void*);

void FUN_141ba9200(void* apArg1, float apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    unsigned char tmp[16];
    unsigned char tmp2[16];
    FUN_141ba8c10(tmp, apArg2, apArg3, apArg6);
    FUN_141ba8c10(tmp2, apArg2, apArg4, apArg5);
    FUN_141ba8c10(apArg1, (1.0f - apArg2) * (apArg2 * 2.0f), tmp, tmp2);
}
}   // namespace f4m_141ba9200

// @f4 0x141ba9370
namespace f4m_141ba9370 {
struct Quaternion{float x,y,z,w;void FUN_141ba9370(float,float,float);};void Quaternion::FUN_141ba9370(float a,float b,float c){a=a*-0.5f;float cx=cosf(a);b=b*0.5f;float cy=cosf(b);c=c*-0.5f;float cz=cosf(c);float sx=sinf(a);float sy=sinf(b);float sz=sinf(c);float cycz=cy*cz;float sysz=sy*sz;x=cx*cycz+sx*sysz;y=sx*cycz-cx*sysz;z=cx*sy*cz+sx*cy*sz;w=cx*cy*sz-sx*sy*cz;}
}   // namespace f4m_141ba9370

// @f4 0x141ba9660
namespace f4m_141ba9660 {
extern const float DAT_142e14260;
extern const float DAT_142c48f30;

struct Quaternion
{
    float real;
    float i;
    float j;
    float k;

    void FUN_141ba9660();
};

inline void ClearSmallComponent(float& component, __m128 mask, __m128 threshold, __m128 zero)
{
    const __m128 value = _mm_load_ss(&component);
    if (!_mm_comigt_ss(_mm_and_ps(value, mask), threshold) && _mm_ucomineq_ss(value, zero))
        component = 0.0f;
}

void Quaternion::FUN_141ba9660()
{
    const __m128 mask = _mm_load_ss(&DAT_142c48f30);
    const __m128 threshold = _mm_load_ss(&DAT_142e14260);
    const __m128 zero = _mm_setzero_ps();
    ClearSmallComponent(i, mask, threshold, zero);
    ClearSmallComponent(j, mask, threshold, zero);
    ClearSmallComponent(k, mask, threshold, zero);
    ClearSmallComponent(real, mask, threshold, zero);
}
}   // namespace f4m_141ba9660

// @f4 0x141ba96e0
namespace f4m_141ba96e0 {
class Stream_141ba96e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141ba96e0 {
    uint8_t unk00[0x398];
    Stream_141ba96e0* stream;
};

struct Values_141ba96e0 {
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

void FUN_141ba96e0(Values_141ba96e0* values, Loader_141ba96e0* loader)
{
    Stream_141ba96e0* stream = loader->stream;
    stream->position += stream->Read(&values->first, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->second, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->third, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->fourth, 4);
}
}   // namespace f4m_141ba96e0

// @f4 0x141ba9790
namespace f4m_141ba9790 {
// NiQuaternion // src: PDB 1.10.155
struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    char pad[0x3a0];
    NiBinaryStream *m_pkOstr; // offset 0x3a0
};

// NiQuaternion::Snap // src: PDB 1.10.155
void __fastcall FUN_141ba9660(NiQuaternion *quaternion);

// NiQuaternion::SaveBinary // src: PDB 1.10.155
void __fastcall FUN_141ba9790(NiQuaternion *quaternion, NiStream *stream)
{
    FUN_141ba9660(quaternion);
    NiBinaryStream *m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, quaternion, 4u);
    m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fX, 4u);
    m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fY, 4u);
    m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fZ, 4u);
}
}   // namespace f4m_141ba9790

// @f4 0x141ba9920
namespace f4m_141ba9920 {
extern float DAT_142c48d60;

struct Vector3
{
    float x;
    float y;
    float z;
};

void FUN_141ba9920(Vector3* vector)
{
    float maxComponent = vector->x;
    if (vector->y > maxComponent)
        maxComponent = vector->y;
    if (vector->z > maxComponent)
        maxComponent = vector->z;
    if (maxComponent > DAT_142c48d60)
    {
        float scale = DAT_142c48d60 / maxComponent;
        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
    }
}
}   // namespace f4m_141ba9920

// @f4 0x141ba9980
namespace f4m_141ba9980 {
struct Stream_141b8f960 {
    void** vtable;
    uint64_t unk08;
};

struct Writer_141b8f960 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Context_141b8f960 {
    uint8_t unk00[0x398];
    Stream_141b8f960* stream;
};

extern "C" uint64_t FUN_141ba9980(Writer_141b8f960* self, Context_141b8f960* ctx)
{
    Stream_141b8f960* stream = ctx->stream;
    uint64_t n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, self, 4);
    stream->unk08 += n;

    stream = ctx->stream;
    n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, reinterpret_cast<uint8_t*>(self) + 4, 4);
    stream->unk08 += n;

    stream = ctx->stream;
    n = reinterpret_cast<uint64_t(*)(Stream_141b8f960*, void*, uint32_t)>(stream->vtable[5])(stream, reinterpret_cast<uint8_t*>(self) + 8, 4);
    stream->unk08 += n;
    return n;
}
}   // namespace f4m_141ba9980

// @f4 0x141ba9a10
namespace f4m_141ba9a10 {
// A stream that reports how many bytes each write consumed.  src: reasoned name
struct Stream
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual int64_t Write(const void* data, uint32_t size);  // 0x30

    int64_t position;  // 0x08
};

// The owner's stream pointer sits at +0x3a0.  src: reasoned name
struct Owner
{
    unsigned char unknown000[0x3a0];
    Stream* stream;  // 0x3a0
};

// Writes three consecutive 32-bit words through the owner's stream.
// src: reasoned name
void FUN_141ba9a10(const uint32_t* values, Owner* owner)
{
    Stream* stream = owner->stream;
    stream->position += stream->Write(values, 4);
    stream = owner->stream;
    stream->position += stream->Write(values + 1, 4);
    stream = owner->stream;
    stream->position += stream->Write(values + 2, 4);
}
}   // namespace f4m_141ba9a10

// @f4 0x141ba9aa0
namespace f4m_141ba9aa0 {
// FUN_141ba9aa0
struct Stream_141ba9aa0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int64_t Write(const void* data, uint64_t size);
    int64_t position;
};

struct Writer_141ba9aa0 {
    char pad[0x398];
    Stream_141ba9aa0* stream;
};

void FUN_141ba9aa0(Writer_141ba9aa0* self, const void* data, uint32_t count)
{
    Stream_141ba9aa0* s = self->stream;
    s->position += s->Write(data, (uint64_t)(count * 3) << 2);
}
}   // namespace f4m_141ba9aa0

// @f4 0x141ba9ad0
namespace f4m_141ba9ad0 {
class NiBinaryStream;

typedef unsigned __int64 (__fastcall* DoWriteFn)(NiBinaryStream*, const void*, unsigned __int64);

class NiBinaryStreamVtbl
{
public:
    void* reserved[6];    // 0x00 .. 0x2f
    DoWriteFn DoWrite;    // 0x30
};

class NiBinaryStream
{
public:
    NiBinaryStreamVtbl* vtable;    // 0x00
    unsigned __int64 position;     // 0x08
};

class NiStream
{
public:
    unsigned char pad[0x3a0];
    NiBinaryStream* stream;        // 0x3a0
};

class NiColor
{
public:
    float r, g, b;

    // src: PC_PDB_2019 0x141ba9ad0
    static void SaveBinary(NiStream& stream, NiColor* values, unsigned int count);
};

void NiColor::SaveBinary(NiStream& stream, NiColor* values, unsigned int count)
{
    NiBinaryStream* out = stream.stream;
    out->position += out->vtable->DoWrite(out, values, count * 12u);
}
}   // namespace f4m_141ba9ad0

// @f4 0x141ba9bc0
namespace f4m_141ba9bc0 {
class Stream_141ba9bc0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141ba9bc0 {
    uint8_t unk00[0x398];
    Stream_141ba9bc0* stream;
};

struct Values_141ba9bc0 {
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

void FUN_141ba9bc0(Values_141ba9bc0* values, Loader_141ba9bc0* loader)
{
    Stream_141ba9bc0* stream = loader->stream;
    stream->position += stream->Read(&values->first, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->second, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->third, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->fourth, 4);
}
}   // namespace f4m_141ba9bc0

// @f4 0x141ba9c70
namespace f4m_141ba9c70 {
class DispatchInterface141ba9c70_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba9c70_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba9c70_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141ba9c70_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141ba9c70(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141ba9c70_2b*>(value1)->Invoke(arg1, 4);
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141ba9c70_49*>(value5)->Invoke(arg1 + 0x4, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult2);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141ba9c70_67*>(value9)->Invoke(arg1 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult3);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141ba9c70_85*>(value13)->Invoke(arg1 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141ba9c70

// @f4 0x141ba9d20
namespace f4m_141ba9d20 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t context, uint64_t byteCount);

    uint64_t totalSize;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void FUN_141ba9d20(Object* object, uint64_t context, uint32_t count)
{
    SubObject* child = object->unknown398;
    child->totalSize += child->unknown028(context, (uint64_t)(count * 4) * 4);
}
}   // namespace f4m_141ba9d20

// @f4 0x141ba9d60
namespace f4m_141ba9d60 {
class DispatchInterface141ba9d60_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141ba9d60(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface141ba9d60_17*>(value1)->Invoke(arg2, (static_cast<uint32_t>(arg3) << 4));
    *reinterpret_cast<uint64_t*>(value1 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1 + 0x8) + callResult1);
    return callResult1;
}
}   // namespace f4m_141ba9d60

// @f4 0x141ba9d90
namespace f4m_141ba9d90 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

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

// Reads count values from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<float>(NiStream& stream, float* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}
}   // namespace f4m_141ba9d90

// @f4 0x141ba9dc0
namespace f4m_141ba9dc0 {
// A Gamebryo byte stream.  src: RTTI
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    // src: reasoned (stream slots 1-4)
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual uint32_t GetPosition() const;
    virtual void GetBufferInfo(void* info);
    // src: reasoned (reads or writes raw bytes and returns the count)
    virtual uint64_t DoRead(void* buffer, uint64_t bytes);
    virtual uint64_t DoWrite(const void* buffer, uint64_t bytes);

    uint64_t Read(void* buffer, uint64_t bytes)
    {
        uint64_t read = DoRead(buffer, bytes);
        absolutePosition += read;
        return read;
    }

    uint64_t Write(const void* buffer, uint64_t bytes)
    {
        uint64_t written = DoWrite(buffer, bytes);
        absolutePosition += written;
        return written;
    }

    uint64_t absolutePosition;
};

// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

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

// Writes count values to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<float>(NiStream& stream, float* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}
}   // namespace f4m_141ba9dc0

// @f4 0x141ba9ed0
namespace f4m_141ba9ed0 {
struct Object;
struct Arg1;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

struct Member18_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x18];
	Member18_Arg1 k18;
};

void FUN_141b963c0();
void FUN_141b41ed0(void*, void*);

void FUN_141ba9ed0(Object* apThis, Arg1* apArg1)
{
	FUN_141b963c0();
	FUN_141b41ed0(&apArg1->k18, &apThis->k18);
}
}   // namespace f4m_141ba9ed0

// @f4 0x141ba9f10
namespace f4m_141ba9f10 {
// Reads string extra data: its base data, then its string.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class NiStream
{
public:
    void FUN_141bb9a50(BSFixedString& string);   // reads a string of the stream being loaded
};

// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiStringExtraData); the string field as the NIF format names it (NifTools nif.xml).
class NiStringExtraData : public NiExtraData
{
public:
    void FUN_141ba9f10(NiStream& stream);

    BSFixedString stringData;
};

void NiStringExtraData::FUN_141ba9f10(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    stream.FUN_141bb9a50(stringData);
}
}   // namespace f4m_141ba9f10

// @f4 0x141ba9f50
namespace f4m_141ba9f50 {
void FUN_141b96440();

void FUN_141ba9f50(void)
{
    FUN_141b96440();
    return;
}
}   // namespace f4m_141ba9f50

// @f4 0x141ba9f60
namespace f4m_141ba9f60 {
// Registers string extra data with the stream: its base data, then its string.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiExtraData)
class NiExtraData : public NiObject
{
public:
    bool FUN_141b96450(NiStream& stream);   // NiExtraData::RegisterStreamables, the base class's own
};

// src: RTTI (NiStringExtraData); the string field as the NIF format names it (NifTools nif.xml).
class NiStringExtraData : public NiExtraData
{
public:
    bool FUN_141ba9f60(NiStream& stream);

    unsigned char unknown010[0x8];
    BSFixedString stringData;
};

bool NiStringExtraData::FUN_141ba9f60(NiStream& stream)
{
    if (!NiExtraData::FUN_141b96450(stream))
        return false;
    stream.RegisterFixedString(stringData);
    return true;
}
}   // namespace f4m_141ba9f60

// @f4 0x141ba9fb0
namespace f4m_141ba9fb0 {
uint64_t FUN_141b964a0();
uint64_t FUN_141bb9af0(uint64_t, uint64_t);

uint64_t FUN_141ba9fb0(uint64_t arg1, uint64_t arg2)
{
    FUN_141b964a0();
    return FUN_141bb9af0(arg2, arg1 + 0x18);
}
}   // namespace f4m_141ba9fb0

// @f4 0x141ba9ff0
namespace f4m_141ba9ff0 {
// Whether another object holds the same value (no object: no).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiObject)
// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h
class NiExtraData : public NiObject
{
public:
    BSFixedString name;   // 010
};

// src: RTTI (NiStringExtraData); the field as the NIF format names it (src: nif.xml (NifTools), String Data).
class NiStringExtraData : public NiExtraData
{
public:
    bool FUN_141ba9ff0(NiObject* object);

    BSFixedString stringData;   // 018
};

bool NiStringExtraData::FUN_141ba9ff0(NiObject* object)
{
    if (!object)
        return false;
    if (stringData.pData != static_cast<NiStringExtraData*>(object)->stringData.pData)
        return false;
    return true;
}
}   // namespace f4m_141ba9ff0
