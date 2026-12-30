// Functions of gamebryo/corelibs/nisystem/NiMemStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "shared/NiBinaryStream.h"

// @f4 0x141b40260  gamebryo/corelibs/nisystem/NiMemStream.cpp:22
namespace ns_NiMemStream_ctor_uint64 {
// NiMemStream constructor. src: RTTI (vtable ??_7NiMemStream@@6B@ and base ??_7NiBinaryStream@@6B@)

void NiBinaryStream_ctor(void* p);

class NiBinaryStream {
public:
    NiBinaryStream(void* p) { NiBinaryStream_ctor(p); }
};

class NiMemStream : public NiBinaryStream {
public:
    NiMemStream(void* buffer, uint64_t size);
    virtual ~NiMemStream() = 0;

    uint64_t m_uiAbsoluteCurrentPos;
    void* m_pBuffer;
    uint64_t m_uiPos;
    uint64_t m_uiEnd;
    uint64_t m_uiAllocSize;
    bool m_bUserMemory;
    bool m_bFreeze;
};

NiMemStream::NiMemStream(void* pBuffer, uint64_t auiSize) : NiBinaryStream(this) {
    this->m_pBuffer = pBuffer;
    this->m_uiPos = 0;
    this->m_uiAllocSize = auiSize;
    this->m_uiEnd = auiSize;
    this->m_bUserMemory = true;
    this->m_bFreeze = false;
}
}   // namespace ns_NiMemStream_ctor_uint64

// @f4 0x141b402c0  gamebryo/corelibs/nisystem/NiMemStream.cpp:36
namespace ns_NiMemStream_ctor {
uint64_t NiBinaryStream_ctor();
uint64_t NiMalloc_uint64(uint32_t);

extern unsigned char NiMemStream_vftable[];

uint64_t NiMemStream_ctor(uint64_t self)
{
    NiBinaryStream_ctor();
    *reinterpret_cast<uint64_t*>(self + 0x28) = 0x400;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiMemStream_vftable);
    const uint64_t callResult2 = NiMalloc_uint64(0x400);
    *reinterpret_cast<uint64_t*>(self + 0x10) = callResult2;
    *reinterpret_cast<uint64_t*>(self + 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x20) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(self + 0x30) = static_cast<uint16_t>(0);
    return self;
}
}   // namespace ns_NiMemStream_ctor

// @f4 0x141b40310  gamebryo/corelibs/nisystem/NiMemStream.cpp:51
namespace ns_NiMemStream_dtor {
extern "C" void* NiMemStream_vftable;
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void NiBinaryStream_dtor(void* self);

struct NiMemStream {
    void* vtable;
    uint64_t m_uiAbsoluteCurrentPos;
    void* buffer;
    uint64_t m_uiPos;
    uint64_t m_uiEnd;
    uint64_t m_uiAllocSize;
    uint8_t m_bUserMemory;
    uint8_t m_bFreeze;
};

extern "C" void NiMemStream_dtor(NiMemStream* self)
{
    self->vtable = &NiMemStream_vftable;
    if (self->m_bUserMemory == 0 && self->m_bFreeze == 0) {
        NiFree_NiMemoryDefines(self->buffer);
    }
    NiBinaryStream_dtor(self);
}
}   // namespace ns_NiMemStream_dtor

// @f4 0x141b40350  gamebryo/corelibs/nisystem/NiMemStream.cpp:60
class NiMemStream;

bool NiMemStream_operator_cast_bool(const NiMemStream*)
{
    return true;
}

// @f4 0x141b40360  gamebryo/corelibs/nisystem/NiMemStream.cpp:140
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
};

void NiMemStream_GetBufferInfo(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u10;
	apArg1->u8 = apThis->u20;
	apArg1->u10 = apThis->u20;
	apArg1->u18 = apThis->u20;
	apArg1->u20 = apThis->u18;
	unsigned __int64 u182 = apThis->u18;
	apArg1->u28 = u182;
}

// @f4 0x141b403a0  gamebryo/corelibs/nisystem/NiMemStream.cpp:129
namespace ns_NiMemStream_Seek {
// Moves a memory stream's position by an offset, when the new position stays inside the buffer; the stream's
// absolute position follows it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; absoluteCurrentPos after CommonLibF4 NiBinaryStream.h.
// src: RTTI (NiBinaryStream)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();

    size_t absoluteCurrentPos;
};

// src: RTTI (NiMemStream)
class NiMemStream : public NiBinaryStream
{
public:
    void Seek(int64_t offset);

    unsigned char unknown010[0x8];
    size_t position;   // the read/write position in the buffer
    unsigned char unknown020[0x8];
    size_t size;       // the end of the buffer's data
};

void NiMemStream::Seek(int64_t iNumBytes)
{
    int64_t target = static_cast<int64_t>(position) + iNumBytes;
    if (target >= 0 && static_cast<size_t>(target) < size)
    {
        position = target;
        absoluteCurrentPos = target;
    }
}
}   // namespace ns_NiMemStream_Seek

// @f4 0x141b403c0  gamebryo/corelibs/nisystem/NiMemStream.cpp:117
struct Record
{
    unsigned __int64 field00, field08;
    void* object;
    unsigned __int64 field18, field20, field28;
    unsigned char field30;
    unsigned char accessed;
};

// src: reasoned - returns the object pointer and marks the record as accessed.
void* GetObjectAndMarkAccessed(Record* record)
{
    void* object = record->object;
    record->accessed = 1;
    return object;
}

// @f4 0x141b403d0  gamebryo/corelibs/nisystem/NiMemStream.cpp:124
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    unsigned char unk30;
    unsigned char unk31;
};
void NiMemStream_Freeze(UnknownRecord* record, unsigned char value)
{
    record->unk31 = value;
}

// @f4 0x141b403e0  gamebryo/corelibs/nisystem/NiMemStream.cpp:65
namespace ns_NiMemStream_DoRead {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct NiMemStream {
    uint8_t unk00[0x10];
    uint64_t m_pBuffer;
    uint64_t m_uiPos;
    uint64_t m_uiEnd;
};

extern "C" uint64_t NiMemStream_DoRead(NiMemStream* self, void* pBuffer, uint64_t uiBytes)
{
    uint64_t avail = self->m_uiEnd - self->m_uiPos;
    if (uiBytes > avail) {
        uiBytes = avail;
    }
    void* src = reinterpret_cast<void*>(self->m_pBuffer + self->m_uiPos);
    memcpy_s(pBuffer, uiBytes, src, uiBytes);
    self->m_uiPos += uiBytes;
    return uiBytes;
}
}   // namespace ns_NiMemStream_DoRead

// @f4 0x141b40440  gamebryo/corelibs/nisystem/NiMemStream.cpp:81
namespace ns_NiMemStream_DoWrite {
void* NiMalloc(size_t size);
void NiFree(void* p);


class NiMemStream : public NiBinaryStream
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual size_t DoWrite(const void* pBuffer, size_t uiBytes);

    char* m_pBuffer;
    size_t m_uiPos;
    size_t m_uiEnd;
    size_t m_uiAllocSize;
    bool m_bUserMemory;
    bool m_bFreeze;
};

// src: PC_PDB_2019 0x141b40440
size_t NiMemStream::DoWrite(const void* pBuffer, size_t uiBytes)
{
    if (m_bUserMemory)
        return 0;

    size_t uiRemaining = m_uiAllocSize - m_uiPos;
    if (uiBytes > uiRemaining)
    {
        size_t uiNewSize;
        if (uiBytes <= m_uiAllocSize + uiRemaining)
            uiNewSize = m_uiAllocSize * 2;
        else
            uiNewSize = m_uiAllocSize - uiRemaining + uiBytes;

        char* pNewBuffer = (char*)NiMalloc(uiNewSize);
        memcpy_s(pNewBuffer, m_uiEnd, m_pBuffer, m_uiEnd);
        NiFree(m_pBuffer);
        m_pBuffer = pNewBuffer;
        m_uiAllocSize = uiNewSize;
    }

    memcpy_s(m_pBuffer + m_uiPos, uiBytes, pBuffer, uiBytes);
    m_uiPos += uiBytes;
    if (m_uiPos > m_uiEnd)
        m_uiEnd = m_uiPos;
    return uiBytes;
}
}   // namespace ns_NiMemStream_DoWrite

// @f4 0x141b40520
namespace ns_NiMemStream_scalar_deleting_dtor {
extern const void* const NiMemStream_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void NiFree_NiMemoryDefines(void* buffer);
void NiBinaryStream_dtor(void* stream);
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiMemStream; REASONED deleting destructor that releases the stream's owned buffer.
void* DeleteNiMemStream(unsigned char* stream, uint32_t flags) {
    const bool releaseBuffer = stream[0x30] == 0;
    *reinterpret_cast<const void* const**>(stream) = NiMemStream_vftable;
    if (releaseBuffer && !stream[0x31]) {
        NiFree_NiMemoryDefines(*reinterpret_cast<void**>(stream + 0x10));
    }
    NiBinaryStream_dtor(stream);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, stream, false);
    }
    return stream;
}
}   // namespace ns_NiMemStream_scalar_deleting_dtor
