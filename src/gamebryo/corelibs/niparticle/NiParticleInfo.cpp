// Functions of gamebryo/corelibs/niparticle/NiParticleInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141c7fc70  gamebryo/corelibs/niparticle/NiParticleInfo.cpp:24
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

struct Point {
    float x;
    float y;
    float z;
};

extern Point NiPoint3_ZERO;

struct Value {
    Point point;  // 00
    int a;                  // 0c
    int b;                  // 10
    int c;                  // 14
    int d;                  // 18
};

// src: reasoned; fills *result with the global point and four zeros and returns result. Name unknown.
Value* NiParticleInfo_ctor(Value* result)
{
    result->point.x = NiPoint3_ZERO.x;
    result->point.y = NiPoint3_ZERO.y;
    result->point.z = NiPoint3_ZERO.z;
    memset(&result->a, 0, 16);
    return result;
}

// @f4 0x141c7fcb0  gamebryo/corelibs/niparticle/NiParticleInfo.cpp:28
extern "C" void NiPoint3_LoadBinary(void* self, void* arg);

struct NiParticleInfo {
    uint8_t unk00[0xc];
    uint32_t m_fAge;
    uint32_t m_fLifeSpan;
    uint32_t m_fLastUpdate;
    uint16_t m_usGeneration;
    uint16_t m_usCode;
};

struct Writer {
    uint8_t unk00[8];
    uint64_t unk08;
};

struct NiStream {
    uint8_t unk00[0x200];
    uint32_t m_uiNifFileVersion;
    uint8_t unk204[0x194];
    Writer* m_pkIstr;
};

extern "C" void NiParticleInfo_LoadBinary(NiParticleInfo* self, NiStream& kStream)
{
    NiPoint3_LoadBinary(self, &kStream);
    if (kStream.m_uiNifFileVersion < 0xa030005U) {
        uint8_t kRotationAxis[0x10];
        NiPoint3_LoadBinary(kRotationAxis, &kStream);
    }

    Writer* w = kStream.m_pkIstr;
    void** vtbl = *reinterpret_cast<void***>(w);
    uint64_t r = reinterpret_cast<uint64_t(*)(Writer*, uint32_t*, uint32_t)>(vtbl[5])(w, &self->m_fAge, 4);
    w->unk08 += r;

    w = kStream.m_pkIstr;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer*, uint32_t*, uint32_t)>(vtbl[5])(w, &self->m_fLifeSpan, 4);
    w->unk08 += r;

    w = kStream.m_pkIstr;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer*, uint32_t*, uint32_t)>(vtbl[5])(w, &self->m_fLastUpdate, 4);
    w->unk08 += r;

    w = kStream.m_pkIstr;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer*, uint16_t*, uint32_t)>(vtbl[5])(w, &self->m_usGeneration, 2);
    w->unk08 += r;

    w = kStream.m_pkIstr;
    vtbl = *reinterpret_cast<void***>(w);
    r = reinterpret_cast<uint64_t(*)(Writer*, uint16_t*, uint32_t)>(vtbl[5])(w, &self->m_usCode, 2);
    w->unk08 += r;
}

// @f4 0x141c7fd90  gamebryo/corelibs/niparticle/NiParticleInfo.cpp:48
// Byte sink the stream writes to: slot 6 writes a block, position at 0x08.
class NiBinaryStream {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

class Stream {
public:
    uint64_t unk000, unk008, unk010, unk018;
    uint64_t unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058;
    uint64_t unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098;
    uint64_t unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8;
    uint64_t unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    uint64_t unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218;
    uint64_t unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258;
    uint64_t unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8;
    uint64_t unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318;
    uint64_t unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358;
    uint64_t unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398;
    NiBinaryStream* writer;
};

static inline void WriteBytes(Stream* stream, const void* buffer, uint32_t size)
{
    NiBinaryStream* writer = stream->writer;
    writer->m_uiAbsoluteCurrentPos += writer->Write(buffer, size);
}

struct Record {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint16_t fourth;
    uint16_t fifth;
};

void NiPoint3_SaveBinary(Record* record, Stream* stream);

void NiParticleInfo_SaveBinary(Record* record, Stream* kStream)
{
    NiPoint3_SaveBinary(record, kStream);
    WriteBytes(kStream, &record->first, 4);
    WriteBytes(kStream, &record->second, 4);
    WriteBytes(kStream, &record->third, 4);
    WriteBytes(kStream, &record->fourth, 2);
    WriteBytes(kStream, &record->fifth, 2);
}
