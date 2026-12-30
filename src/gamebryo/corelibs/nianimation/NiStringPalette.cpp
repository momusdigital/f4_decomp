// Functions of gamebryo/corelibs/nianimation/NiStringPalette in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"

// @f4 0x141c463f0  gamebryo/corelibs/nianimation/NiStringPalette.cpp:51
struct NiBinaryStream;
struct NiStringPalette;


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

struct NiStringPalette
{
    void LoadBinary(NiStream&);

    uint8_t unknown000[0x10];
    void* m_pcBuffer;
    uint32_t m_uiAllocatedSize;
    uint8_t unknown01c[0x8];
};

void* NiMalloc_uint64(uint64_t);  // _NiMalloc (src: PDB 1.10.155)
void NiObject_LoadBinary(NiStringPalette*, NiStream*);  // NiObject::LoadBinary (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void NiStringPalette::LoadBinary(NiStream& stream)
{
    NiBinaryStream* entry;
    int64_t value;
    void* object;

    NiObject_LoadBinary(this, &stream);
    entry = stream.m_pkIstr;
    value = entry->DoRead(&this->m_uiAllocatedSize, 4);
    entry->m_uiAbsoluteCurrentPos = entry->m_uiAbsoluteCurrentPos + value;
    if (this->m_uiAllocatedSize != 0)
    {
        object = NiMalloc_uint64((uint64_t)this->m_uiAllocatedSize);
        this->m_pcBuffer = object;
        entry = stream.m_pkIstr;
        value = entry->DoRead(object, this->m_uiAllocatedSize);
        entry->m_uiAbsoluteCurrentPos = entry->m_uiAbsoluteCurrentPos + value;
    }
    entry = stream.m_pkIstr;
    value = entry->DoRead(this->unknown01c, 4);
    entry->m_uiAbsoluteCurrentPos = entry->m_uiAbsoluteCurrentPos + value;
}

// @f4 0x141c464a0  gamebryo/corelibs/nianimation/NiStringPalette.cpp:64
void NiObject_LinkObject();

void NiStringPalette_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}

// @f4 0x141c464b0  gamebryo/corelibs/nianimation/NiStringPalette.cpp:30
void NiObject_RegisterStreamables();

void NiStringPalette_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}

// @f4 0x141c464c0  gamebryo/corelibs/nianimation/NiStringPalette.cpp:35
namespace ns_NiStringPalette_SaveBinary {
// src: PC_PDB_2019 0x141c464c0

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Write(const T& value) { absoluteCurrentPos += DoWrite(&value, sizeof(T)); }
    template<class T> void WriteArray(const T* values, unsigned int count) { absoluteCurrentPos += DoWrite(values, count * static_cast<unsigned int>(sizeof(T))); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& stream);
    unsigned int refCount;
};
class NiStringPalette : public NiObject
{
public:
    virtual void SaveBinary(NiStream& kStream);
    char* m_pcBuffer;
    unsigned int m_uiAllocatedSize, m_uiEndOfBuffer;
};
static_assert(sizeof(NiStringPalette) == 32, "packet layout");

void NiStringPalette::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    unsigned int uiStreamedSize = m_uiEndOfBuffer;
    kStream.m_pkOstr->Write(uiStreamedSize);
    if (uiStreamedSize)
        kStream.m_pkOstr->WriteArray(m_pcBuffer, uiStreamedSize);
    kStream.m_pkOstr->Write(m_uiEndOfBuffer);
}
}   // namespace ns_NiStringPalette_SaveBinary

// @f4 0x141c46570  gamebryo/corelibs/nianimation/NiStringPalette.cpp:69
namespace ns_NiStringPalette_IsEqual {
// src: PC_PDB_2019 0x141c46570
// NiStringPalette equality: the palette data matches when the object base state,
// the buffer capacity and the used length are the same and the buffers hold the
// same bytes.



// A string palette owns a character buffer of a fixed capacity and records how
// much of it is used.
class NiStringPalette : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    char* m_pcBuffer;                  // 0x10: buffer holding the palette text
    unsigned int m_uiAllocatedSize;    // 0x18: capacity of the buffer
    unsigned int m_uiEndOfBuffer;      // 0x1c: length of the text in the buffer
};

bool NiStringPalette::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiStringPalette* pkOther = (NiStringPalette*)pkObject;
    unsigned int uiSize = m_uiAllocatedSize;
    if (pkOther->m_uiAllocatedSize == uiSize
        && pkOther->m_uiEndOfBuffer == m_uiEndOfBuffer
        && (uiSize == 0 ||
            memcmp(pkOther->m_pcBuffer, m_pcBuffer, uiSize) == 0))
        return true;
    return false;
}
}   // namespace ns_NiStringPalette_IsEqual

// @f4 0x141c465e0  gamebryo/corelibs/nianimation/NiStringPalette.cpp:27
namespace ns_NiStringPalette_CreateObject {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct PalettePair {
    void* a;
    void* b;
    PalettePair() { memset(this, 0, sizeof(*this)); }
};

class NiObject_ctor_ {
public:
    NiObject_ctor_() throw();
    virtual void Unk00();
    void* unk08;
};

class NiStringPalette : public NiObject_ctor_ {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    NiStringPalette() {}
    virtual ~NiStringPalette() {}
    PalettePair pair;
};

NiStringPalette* NiStringPalette_CreateObject()
{
    ContextSave context(0x74);
    NiStringPalette* result = new NiStringPalette();
    context.Restore();
    return result;
}
}   // namespace ns_NiStringPalette_CreateObject

// @f4 0x141c466a0  gamebryo/corelibs/nianimation/NiStringPalette.cpp:27
// Same code as 0x14019c020 (matched). Original name unknown.
void NiStringPalette_CreateObject();

void CreateNS_NiStringPalette_Create(void)
{
    NiStringPalette_CreateObject();
    return;
}

// @f4 0x141c466b0  gamebryo/corelibs/nianimation/NiStringPalette.inl:18
namespace ns_NiStringPalette_ctor {
struct NiStringPalette
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 m_pcBuffer;
	unsigned __int64 u18;
};
extern void* NiStringPalette_vftable[];
void NiObject_ctor(NiStringPalette* apThis);

NiStringPalette* NiStringPalette_ctor(NiStringPalette* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiStringPalette_vftable;
	apThis->m_pcBuffer = 0;
	apThis->u18 = 0;
	return apThis;
}
}   // namespace ns_NiStringPalette_ctor

// @f4 0x141c466e0  gamebryo/corelibs/nianimation/NiStringPalette.inl:32
uint64_t NiFree_NiMemoryDefines(uint64_t);

extern unsigned char NiStringPalette_vftable[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t NiStringPalette_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiStringPalette_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    NiFree_NiMemoryDefines(value2);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
}

// @f4 0x141c46720
namespace ns_NiStringPalette_scalar_deleting_dtor {
struct NiStringPalette;

struct NiStringPalette
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m_pcBuffer; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char NiStringPalette_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*, int);

void* NiStringPalette_scalar_deleting_dtor(NiStringPalette* apArg1, int apArg2)
{
    apArg1->m0 = NiStringPalette_vftable;
    NiFree_NiMemoryDefines(apArg1->m_pcBuffer, apArg2);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiStringPalette_scalar_deleting_dtor

// @f4 0x141c467a0  gamebryo/corelibs/nianimation/NiStringPalette.h:27
namespace ns_NiStringPalette_GetRTTI {
extern const NiRTTI NiStringPalette_ms_RTTI;

class NiStringPalette {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiStringPalette::GetRTTI() const
{
    return &NiStringPalette_ms_RTTI;
}
}   // namespace ns_NiStringPalette_GetRTTI

// @f4 0x142af1cf0  gamebryo/corelibs/nianimation/NiStringPalette.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiStringPalette_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringPalette type by name.  src: STRING "NiStringPalette"
void init_NiStringPalette_ms_RTTI()
{
    NiRTTI_ctor(&NiStringPalette_ms_RTTI, "NiStringPalette", &NiObject_ms_RTTI);
}
