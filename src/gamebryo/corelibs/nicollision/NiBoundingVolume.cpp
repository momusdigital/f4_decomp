// Functions of gamebryo/corelibs/nicollision/NiBoundingVolume in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <algorithm>
#include <array>
#include <string.h>
#include "NiObject.h"
#include "shared/NiBinaryStream.h"
#include "BSFixedString.h"
#include "NiBound.h"

// @f4 0x141bf3500  gamebryo/corelibs/nicollision/NiBoundingVolume.cpp:145
namespace ns_NiBoundingVolume_CreateFromStream {
// The binary input of a stream.
struct NiBinaryStream
{
    virtual void unk00();
    virtual void unk01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size); // slot 5

    uint64_t m_uiAbsoluteCurrentPos; // 0x08
};

class NiObject;

// src: RTTI
class NiStream
{
public:
    NiObject* NiBoundingVolume_CreateFromStream();

    uint8_t                unk000[0x398];
    NiBinaryStream* input; // 0x398
};

typedef NiObject* (*LoadFunction)(NiStream* stream);

extern LoadFunction NiBoundingVolume_ms_apfnLoaders[6]; // one loader per stored kind

// Reads the kind and calls its loader; unknown kinds give NULL.
NiObject* NiStream::NiBoundingVolume_CreateFromStream()
{
    NiBinaryStream* in = input;
    int32_t kind;
    in->m_uiAbsoluteCurrentPos += in->Read(&kind, 4);
    if (static_cast<uint32_t>(kind) <= 5)
    {
        LoadFunction load = NiBoundingVolume_ms_apfnLoaders[kind];
        return load(this);
    }
    return NULL;
}
}   // namespace ns_NiBoundingVolume_CreateFromStream

// @f4 0x141bf3570  gamebryo/corelibs/nicollision/NiBoundingVolume.cpp:158
class NiBoundingVolume;

void NiBoundingVolume_LoadBinary(NiBoundingVolume*)
{
}

// @f4 0x141bf3580  gamebryo/corelibs/nicollision/NiBoundingVolume.cpp:163
namespace ns_NiBoundingVolume_SaveBinary {
// Saves the base data: the volume type, written as four bytes.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.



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

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiBoundingVolume); slots no allowed source names by their offset.
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual uint32_t unknownVirtual018() const;   // the volume's type

    void SaveBinary(NiStream& stream);
};

void NiBoundingVolume::SaveBinary(NiStream& kStream)
{
    uint32_t type = unknownVirtual018();
    kStream.ostr->Write(&type, sizeof(type));
}
}   // namespace ns_NiBoundingVolume_SaveBinary

// @f4 0x141bf35c0  gamebryo/corelibs/nicollision/NiBoundingVolume.cpp:41
namespace ns_NiBoundingVolume_TestIntersect {
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
    virtual void SaveBinary();
    virtual void vf02();
    virtual int Type() const; // slot 3
    static bool TestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiBoundingVolume& kBV1, const NiPoint3& kVel1);
};

typedef bool (*TestIntersectFunction)(float, const NiBoundingVolume&, const NiPoint3&, const NiBoundingVolume&, const NiPoint3&);
extern TestIntersectFunction* NiBoundingVolume_ms_pfnTestFuncTable; // test-intersect dispatch table [6][6]

bool NiBoundingVolume::TestIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiBoundingVolume& kBV1, const NiPoint3& kVel1)
{
    TestIntersectFunction pfnTest = NiBoundingVolume_ms_pfnTestFuncTable[kBV0.Type() * 6 + kBV1.Type()];
    if (pfnTest)
        return pfnTest(fTime, kBV0, kVel0, kBV1, kVel1);
    pfnTest = NiBoundingVolume_ms_pfnTestFuncTable[kBV1.Type() * 6 + kBV0.Type()];
    return pfnTest(fTime, kBV1, kVel1, kBV0, kVel0);
}
}   // namespace ns_NiBoundingVolume_TestIntersect

// @f4 0x141bf3690  gamebryo/corelibs/nicollision/NiBoundingVolume.cpp:62
struct Operand
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual int unk18();
};

typedef void (*Handler)(float value, Operand* first, void* mid, Operand* second, void* data1, void* data2, void* data3, uint8_t flags, void* data4, void* data5);

extern Handler* NiBoundingVolume_ms_pfnFindFuncTable;

void NiBoundingVolume_FindIntersect(float value, Operand* first, void* mid, Operand* second, void* data1, void* data2, void* data3, uint8_t flags, void* data4, void* data5)
{
    intptr_t firstRow = (intptr_t)first->unk18() * 6;
    Handler handler = NiBoundingVolume_ms_pfnFindFuncTable[firstRow + second->unk18()];

    if (handler != 0)
    {
        handler(value, first, mid, second, data1, data2, data3, flags, data4, data5);
    }
    else
    {
        intptr_t secondRow = (intptr_t)second->unk18() * 6;
        handler = NiBoundingVolume_ms_pfnFindFuncTable[secondRow + first->unk18()];
        handler(value, second, data1, first, mid, data2, data3, flags, data5, data4);
    }
}

// @f4 0x141bf37f0  gamebryo/corelibs/nicollision/NiBoundingVolume.cpp:85
namespace ns_NiBoundingVolume_TestTriIntersect {

class NiBoundingVolume
{
public:
    virtual void LoadBinary(); virtual void SaveBinary(); virtual void v02();
    virtual int Type() const;

    static bool TestTriIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kVel1);
};

typedef bool (*TriTestFunction)(float, const NiBoundingVolume&, const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&);
extern TriTestFunction* NiBoundingVolume_ms_pfnTriTestFuncTable;

// src: PC_PDB_2019 0x141bf37f0
bool NiBoundingVolume::TestTriIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kVel1)
{
    TriTestFunction pfnTest = NiBoundingVolume_ms_pfnTriTestFuncTable[kBV0.Type()];
    return pfnTest(fTime, kBV0, kVel0, kVert0, kVert1, kVert2, kVel1);
}
}   // namespace ns_NiBoundingVolume_TestTriIntersect

// @f4 0x141bf3850  gamebryo/corelibs/nicollision/NiBoundingVolume.cpp:96
namespace ns_NiBoundingVolume_FindTriIntersect {
// src: PC_PDB_2019 0x141bf3850
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
    virtual void SaveBinary() = 0;
    virtual void Slot2() = 0;
    virtual int GetType() const = 0;
    static bool FindTriIntersect(float time, const NiBoundingVolume& volume, const NiPoint3& velocity, const NiPoint3& first, const NiPoint3& second, const NiPoint3& third, const NiPoint3& triangleVelocity, float& hitTime, NiPoint3& point, bool calcNormals, NiPoint3& normal, NiPoint3& triangleNormal);
};

typedef bool (*TriIntersection)(float time, const NiBoundingVolume& volume, const NiPoint3& velocity, const NiPoint3& first, const NiPoint3& second, const NiPoint3& third, const NiPoint3& triangleVelocity, float& hitTime, NiPoint3& point, bool calcNormals, NiPoint3& normal, NiPoint3& triangleNormal);
extern TriIntersection* NiBoundingVolume_ms_pfnTriFindFuncTable;

bool NiBoundingVolume::FindTriIntersect(float fTime, const NiBoundingVolume& kBV0, const NiPoint3& kVel0, const NiPoint3& kVert0, const NiPoint3& kVert1, const NiPoint3& kVert2, const NiPoint3& kVel1, float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals, NiPoint3& kNormal0, NiPoint3& kNormal1) {
    TriIntersection intersect = NiBoundingVolume_ms_pfnTriFindFuncTable[kBV0.GetType()];
    return intersect(fTime, kBV0, kVel0, kVert0, kVert1, kVert2, kVel1, fIntrTime, kIntrPt, bCalcNormals, kNormal0, kNormal1);
}
}   // namespace ns_NiBoundingVolume_FindTriIntersect

// @f4 0x141bf38d0  gamebryo/corelibs/nicollision/NiBoundingVolume.cpp:105

extern void (*NiBoundingVolume_ms_pfnConvertToSphereBV_Fast)(float value, NiBound* event);

// src: reasoned; passes the event value and the event to the global hook when one is installed. Name unknown.
void NiBoundingVolume_ConvertToSphereBV_Fast(NiBound* event)
{
    void (*hook)(float value, NiBound* event) = NiBoundingVolume_ms_pfnConvertToSphereBV_Fast;
    if (hook) {
        hook(event->m_fRadius, event);
    }
}

// @f4 0x141bf38f0  gamebryo/corelibs/nicollision/NiBoundingVolume.cpp:119

extern void (*NiBoundingVolume_ms_pfnConvertToSphereBV_Safe)(float value, NiBound* event);

// src: reasoned; passes the event value and the event to the second global hook when one is installed. Name unknown.
void NiBoundingVolume_ConvertToSphereBV_Safe(NiBound* event)
{
    void (*hook)(float value, NiBound* event) = NiBoundingVolume_ms_pfnConvertToSphereBV_Safe;
    if (hook) {
        hook(event->m_fRadius, event);
    }
}

// @f4 0x141bf3910  gamebryo/corelibs/nicollision/NiBoundingVolume.cpp:133
extern "C" {
    extern void* NiBoundingVolume_ms_pfnConvertToBoxBV;
}

extern "C" void NiBoundingVolume_ConvertToBoxBV()
{
    void* func_ptr = NiBoundingVolume_ms_pfnConvertToBoxBV;

    if (func_ptr != nullptr)
    {
        void (*target_func)() = (void (*)())func_ptr;
        target_func();
    }
}

// @f4 0x141bf3930  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
namespace ns_NiBinaryStreamLoadEnum_int {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoadEnum_int(NiBinaryStream* is, void* pValue)
{
	is->m_uiAbsoluteCurrentPos += is->Read(pValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_int

// @f4 0x141bf3950  gamebryo/corelibs/nimain/NiStream.inl:42
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    Stream* stream;

    void NiStreamLoadEnum_int(void* buffer);
};

// Reads 4 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadEnum_int(void* buffer)
{
    Stream* s = stream;
    s->position += s->Read(buffer, 4);
}
