// Functions of bscompanion/BSByteBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <functional>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "shared/RefStub.h"

// @f4 0x141b0a550  bscompanion/BSByteBuffer.cpp:31
namespace ns_BSByteBuffer_ctor {
extern "C" void* BSByteBuffer_vftable;
extern "C" void BSFixedString_ctor_2(void* self, const void* other);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSByteBuffer {
    void* vftable;
    uint8_t unk08[8];
    float ExpansionFactor;
    uint8_t unk14[4];
    void* pData;
    uint64_t Capacity;
    uint64_t Offset;
};

extern "C" BSByteBuffer* BSByteBuffer_ctor(BSByteBuffer* self, uint64_t aCapacity, float aExpansionFactor, const void* arName)
{
    self->vftable = &BSByteBuffer_vftable;
    BSFixedString_ctor_2(&self->unk08, arName);
    self->ExpansionFactor = aExpansionFactor;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aCapacity, false, false);
    self->Capacity = aCapacity;
    self->Offset = 0;
    self->pData = mem;
    return self;
}
}   // namespace ns_BSByteBuffer_ctor

// @f4 0x141b0a5e0  bscompanion/BSByteBuffer.cpp:37
// A byte buffer: a vtable word, an inline subobject at +0x08 and the heap block
// that backs the bytes at +0x18.  src: RTTI (class key ??_7BSByteBuffer@@6B@)
struct BSByteBuffer
{
    void* vtable;                     // 0x00
    unsigned char subobject08[0x10];  // 0x08
    void* block;                      // 0x18

    ~BSByteBuffer();
};

extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" unsigned char BSByteBuffer_vftable[];  // src: RTTI - BSByteBuffer's vtable
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* block, int32_t mode);
extern "C" void BSFixedString_dtor(void* object);

// Restores the buffer's vtable, returns the heap block and destroys the inline
// subobject.
// src: RTTI (class key ??_7BSByteBuffer@@6B@)
BSByteBuffer::~BSByteBuffer()
{
    void* block = this->block;
    this->vtable = BSByteBuffer_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
    BSFixedString_dtor(this->subobject08);
}

// @f4 0x141b0a730  bscompanion/BSByteBuffer.cpp:74
uint64_t BSByteBuffer_HandleExpansion(uint64_t, uint64_t);

uint32_t BSByteBuffer_Write(uint64_t self, uint64_t apSource, uint64_t aSize)
{
    BSByteBuffer_HandleExpansion(self, aSize);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    const uint32_t callResult2 = static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>((value3 + value5)), static_cast<size_t>((value2 - value4)), reinterpret_cast<const void*>(apSource), static_cast<size_t>(aSize)));
    *reinterpret_cast<uint64_t*>(self + 0x28) = (*reinterpret_cast<const uint64_t*>(self + 0x28) + aSize);
    return callResult2;
}

// @f4 0x141b0a790  bscompanion/BSByteBuffer.cpp:85
void BSByteBuffer_Clear(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0x28) = 0;
}

// @f4 0x141b0a7a0  bscompanion/BSByteBuffer.cpp:93
uint32_t BSByteBuffer_CopyDataTo(uint64_t self, uint64_t aBuffer, uint64_t aSize)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    return static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(aBuffer), static_cast<size_t>(aSize), reinterpret_cast<const void*>(value2), static_cast<size_t>((aSize < value1) ? aSize : value1)));
}

// @f4 0x141b0a880  bscompanion/BSByteBuffer.cpp:117
namespace ns_BSByteBuffer_ExpandBy {
struct BSByteBuffer;

struct BSFixedString
{
	char data[0x10];
};

struct BSByteBuffer
{
	char pad00[0x8];
	BSFixedString Name;
	unsigned __int64 pData;
	unsigned __int64 Capacity;
    void ExpandBy(unsigned __int64 auiArg1);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char str_ByteBuffer_s_was_expanded_consider_incre[];
void MemoryManager_UpdateInitState(void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);
unsigned __int64 BSFixedString_QString(void*);
void BSCoreMessage_Warning(void*, unsigned __int64);

void BSByteBuffer::ExpandBy(unsigned __int64 aAmount)
{
	unsigned __int64 v0 = Capacity + aAmount;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(v0, 0, false);
	memcpy_s((void*)r1, v0, (const void*)pData, Capacity);
	unsigned __int64 u182 = pData;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u182, false);
	pData = r1;
	Capacity = v0;
	unsigned __int64 r5 = BSFixedString_QString(&Name);
	BSCoreMessage_Warning(str_ByteBuffer_s_was_expanded_consider_incre, r5);
}
}   // namespace ns_BSByteBuffer_ExpandBy

// @f4 0x141b0a970  VC/functional:516
namespace ns_std_Func_class_dtor_uchar_uint64 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_uchar_uint64(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_uchar_uint64

// @f4 0x141b0a9a0  VC/functional:637
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_unsigned_char_unsigned_int64_unsigned_int64_dtor();
};

void ObjectStub::std_function_void_cdecl_unsigned_char_unsigned_int64_unsigned_int64_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}

// @f4 0x141b0a9f0  VC/functional:516
// Invokes the stored callable with the two values.
// src: reasoned name
void std_Func_class_operator_call_uchar_uint64(std::function<void(void* const&, void* const&)>* handler,
                   void* aFirst, void* aSecond)
{
    (*handler)(aFirst, aSecond);
}

// @f4 0x141b0aa30
namespace ns_BSByteBuffer_scalar_deleting_dtor {
struct BSByteBuffer;

struct BSByteBuffer
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* pData; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSByteBuffer_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

BSByteBuffer* BSByteBuffer_scalar_deleting_dtor(BSByteBuffer* apArg1, int apArg2)
{
    void* value = apArg1->pData;
    apArg1->m0 = BSByteBuffer_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    BSFixedString_dtor(&apArg1->m8);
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
}   // namespace ns_BSByteBuffer_scalar_deleting_dtor

// @f4 0x141b0ab00  VC/functional:516
namespace ns_std_Func_class_Tidy_uchar_uint64 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_uchar_uint64(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_uchar_uint64

// @f4 0x142aec7d0  bscompanion/BSByteBuffer.cpp:19
namespace ns_init_BSByteBuffer_DEFAULT_NAME {
class BSFixedString;

extern BSFixedString BSByteBuffer_DEFAULT_NAME;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSByteBuffer_DEFAULT_NAME();
extern int atexit_atonexit(void (*cleanup)());

void init_BSByteBuffer_DEFAULT_NAME()
{
    BSFixedString_ctor_char(&BSByteBuffer_DEFAULT_NAME, "unnamed");
    atexit_atonexit(atexit_BSByteBuffer_DEFAULT_NAME);
}
}   // namespace ns_init_BSByteBuffer_DEFAULT_NAME

// @f4 0x142bfd150
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSByteBuffer_DEFAULT_NAME;
void BSFixedString_dtor(void *object);

void atexit_BSByteBuffer_DEFAULT_NAME() { BSFixedString_dtor(&BSByteBuffer_DEFAULT_NAME); }
