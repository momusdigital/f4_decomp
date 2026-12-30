// Functions of gamebryo/corelibs/nimain/NiBinaryExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"

// @f4 0x141bcfea0  gamebryo/corelibs/nimain/NiBinaryExtraData.cpp:29
namespace ns_NiBinaryExtraData_CopyMembers {
struct Arg1;
struct NiBinaryExtraData;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

struct NiBinaryExtraData
{
	char pad00[0x18];
	unsigned __int64 m_pcBinaryData;
	unsigned int m_uiSize;
    void CopyMembers(Arg1* apArg1);
};

void NiExtraData_CopyMembers();
unsigned __int64 NiMalloc_uint64(unsigned __int64);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void NiBinaryExtraData::CopyMembers(Arg1* pDest)
{
	NiExtraData_CopyMembers();
	unsigned int u202 = m_uiSize;
	if (u202)
	{
	unsigned __int64 uint = NiMalloc_uint64(u202);
	pDest->u18 = uint;
	memcpy_s((void*)uint, m_uiSize, (const void*)m_pcBinaryData, m_uiSize);
	unsigned int u203 = m_uiSize;
	pDest->u20 = u203;
	return;
	}
	pDest->u18 = 0;
	pDest->u20 = 0;
}
}   // namespace ns_NiBinaryExtraData_CopyMembers

// @f4 0x141bcff10  gamebryo/corelibs/nimain/NiBinaryExtraData.cpp:53
struct NiBinaryStream;
struct NiBinaryExtraData;


struct NiBinaryStream
{
    virtual void unknown000();
    virtual void unknownVirtual008();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual int64_t DoRead(void*, int);

    int64_t m_uiAbsoluteCurrentPos;
};

struct NiBinaryExtraData
{
    void LoadBinary(NiStream&);

    uint8_t unknown000[0x18];
    void* m_pcBinaryData;
    uint32_t m_uiSize;
};

void* NiMalloc_uint64(uint64_t);  // _NiMalloc (src: PDB 1.10.155)
void NiExtraData_LoadBinary(NiBinaryExtraData*, NiStream*);  // NiExtraData::LoadBinary (src: f4decomp symbol map)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void NiBinaryExtraData::LoadBinary(NiStream& stream)
{
    NiBinaryStream* entry;
    int64_t value;
    void* object;

    NiExtraData_LoadBinary(this, &stream);
    entry = stream.m_pkIstr;
    value = entry->DoRead(&this->m_uiSize, 4);
    entry->m_uiAbsoluteCurrentPos = entry->m_uiAbsoluteCurrentPos + value;
    if (this->m_uiSize != 0)
    {
        object = NiMalloc_uint64((uint64_t)this->m_uiSize);
        this->m_pcBinaryData = object;
        entry = stream.m_pkIstr;
        value = entry->DoRead(object, this->m_uiSize);
        entry->m_uiAbsoluteCurrentPos = entry->m_uiAbsoluteCurrentPos + value;
    }
}

// @f4 0x141bcffa0  gamebryo/corelibs/nimain/NiBinaryExtraData.cpp:65
void NiExtraData_LinkObject();

void NiBinaryExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141bcffb0  gamebryo/corelibs/nimain/NiBinaryExtraData.cpp:70
void NiExtraData_RegisterStreamables();

void NiBinaryExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141bcffc0  gamebryo/corelibs/nimain/NiBinaryExtraData.cpp:75
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class PairBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    PairBinaryStream* input;   // 398
    PairBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    PairBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    PairBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}

// src: RTTI (.?AVNiBinaryExtraData@@, a NiExtraData); fields from this function, names from the modding community
struct BinaryExtraDataStreamView {
    void* vtable;
    void* unk08;
    void* unk10;
    char* binaryData;   // 18
    uint32_t size;      // 20
};

void NiExtraData_SaveBinary(BinaryExtraDataStreamView* data, PairStream& stream);  // NiExtraData::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiBinaryExtraData) and RTTI. Saves the base
// part, the size, and then the bytes themselves when there are any.
void SaveBinary(BinaryExtraDataStreamView* data, PairStream& stream)
{
    NiExtraData_SaveBinary(data, stream);
    PairSaveBinary(stream, data->size);
    if (data->size) {
        PairBinaryStream* output = stream.output;
        output->bytesDone += output->Write(data->binaryData, data->size);
    }
}

// @f4 0x141bd0040  gamebryo/corelibs/nimain/NiBinaryExtraData.cpp:85
extern "C" int memcmp_2(const void* lhs, const void* rhs, size_t count);

struct NiBinaryExtraData_IsEqual_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    const void* data;
    uint32_t size;
};

extern "C" bool NiBinaryExtraData_IsEqual(NiBinaryExtraData_IsEqual_Struct* self, NiBinaryExtraData_IsEqual_Struct* other)
{
    if (other == nullptr) {
        return false;
    }
    uint32_t size = self->size;
    if (size != other->size) {
        return false;
    }
    return memcmp_2(self->data, other->data, size) == 0;
}

// @f4 0x141bd0150  gamebryo/corelibs/nimain/NiBinaryExtraData.inl:18
namespace ns_NiBinaryExtraData_ctor {
struct NiBinaryExtraData
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 m_pcBinaryData;
	unsigned int m_uiSize;
};
extern void* NiBinaryExtraData_vftable[];
void NiExtraData_ctor(NiBinaryExtraData* apThis);

NiBinaryExtraData* NiBinaryExtraData_ctor(NiBinaryExtraData* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->pVtable = NiBinaryExtraData_vftable;
	apThis->m_uiSize = 0;
	apThis->m_pcBinaryData = 0;
	return apThis;
}
}   // namespace ns_NiBinaryExtraData_ctor

// @f4 0x141bd0180  gamebryo/corelibs/nimain/NiBinaryExtraData.inl:30
namespace ns_NiBinaryExtraData_dtor {
extern "C" void* NiBinaryExtraData_vftable;
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void NiExtraData_dtor(void* self);

struct NiBinaryExtraData {
    void* vtable;
    uint64_t unk08;
    uint64_t m_kName;
    void* m_pcBinaryData;
};

extern "C" void NiBinaryExtraData_dtor(NiBinaryExtraData* self)
{
    self->vtable = &NiBinaryExtraData_vftable;
    NiFree_NiMemoryDefines(self->m_pcBinaryData);
    self->m_pcBinaryData = nullptr;
    NiExtraData_dtor(self);
}
}   // namespace ns_NiBinaryExtraData_dtor

// @f4 0x141bd01c0
namespace ns_NiBinaryExtraData_scalar_deleting_dtor {
extern "C" void* NiBinaryExtraData_vftable;
extern "C" void NiFree_NiMemoryDefines(void* self);
extern "C" void NiExtraData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct NiBinaryExtraData {
    void* vtable;
    uint64_t unk08;
    uint64_t m_kName;
    void* m_pcBinaryData;
};

extern "C" NiBinaryExtraData* NiBinaryExtraData_scalar_deleting_dtor(NiBinaryExtraData* self, uint32_t flags)
{
    self->vtable = &NiBinaryExtraData_vftable;
    NiFree_NiMemoryDefines(self->m_pcBinaryData);
    self->m_pcBinaryData = nullptr;
    NiExtraData_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_NiBinaryExtraData_scalar_deleting_dtor

// @f4 0x141bd0240  gamebryo/corelibs/nimain/NiBinaryExtraData.h:23
namespace ns_NiBinaryExtraData_GetRTTI {
extern const NiRTTI NiBinaryExtraData_ms_RTTI;

class NiBinaryExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBinaryExtraData::GetRTTI() const
{
    return &NiBinaryExtraData_ms_RTTI;
}
}   // namespace ns_NiBinaryExtraData_GetRTTI

// @f4 0x142aefe30  gamebryo/corelibs/nimain/NiBinaryExtraData.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBinaryExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBinaryExtraData type by name.  src: STRING "NiBinaryExtraData"
void init_NiBinaryExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiBinaryExtraData_ms_RTTI, "NiBinaryExtraData", &NiExtraData_ms_RTTI);
}
