// Functions of Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/SharedObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/HkReferencedObject.h"

// @f4 0x141df0b40  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:75
// Does nothing (an empty override or callback).
void finishLoadedObjecthkMultipleVertexBufferVertexBufferInfo()
{
}

// @f4 0x141df0b50  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:81
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void cleanupLoadedObjecthkMultipleVertexBufferVertexBufferInfo(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x141df0bc0  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:127
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkMultipleVertexBufferElementInfo()
{
}

// @f4 0x141df0bd0  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:178
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkMultipleVertexBufferLockedElement()
{
}

// @f4 0x141df0be0  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:235
void hkMultipleVertexBuffer_ctor(void* apThis);

void finishLoadedObjecthkMultipleVertexBuffer(void* apThis)
{
	if (apThis)
		hkMultipleVertexBuffer_ctor(apThis);
}

// @f4 0x141df0c00  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:241
namespace ns_cleanupLoadedObjecthkMultipleVertexBuffer {
struct hkMultipleVertexBuffer
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthkMultipleVertexBuffer();
};

// Calls virtual function 0 with 0.
void hkMultipleVertexBuffer::cleanupLoadedObjecthkMultipleVertexBuffer()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthkMultipleVertexBuffer

// @f4 0x141df0c10  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:245
namespace ns_getVtablehkMultipleVertexBuffer {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x158];
};

void hkMultipleVertexBuffer_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkMultipleVertexBuffer()
{
    Result u;
    hkMultipleVertexBuffer_ctor(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehkMultipleVertexBuffer

// @f4 0x141df0c40
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkMultipleVertexBuffer_VertexBufferInfo_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x141df0cc0  Havok/common/geometryutilities/mesh/multiplevertexbuffer/hkMultipleVertexBuffer.h:128
namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkMultipleVertexBuffer_VertexBufferInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_operator_delete

// @f4 0x141df0d00
namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct VertexBufferInfo;
struct hkMemoryRouter;

struct VertexBufferInfo
{
    void* m_vertexBuffer_m_pntr; // +0x0
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};



extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);


static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x141df0d00 (hkMultipleVertexBuffer::VertexBufferInfo scalar deleting destructor)
VertexBufferInfo* VertexBufferInfo_ScalarDeletingDestructor(VertexBufferInfo* self, int flags)
{
    if (self->m_vertexBuffer_m_pntr != 0)
    {
        HkRemoveReference(self->m_vertexBuffer_m_pntr);
    }
    self->m_vertexBuffer_m_pntr = 0;
    if ((flags & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m_heap->blockFree(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_scalar_deleting_dtor

// @f4 0x142b06490  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:225
extern const char hkMultipleVertexBuffer_Members[];
extern unsigned char hkMeshVertexBufferClass[];
extern unsigned char hkMultipleVertexBufferClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferClass()
{
    hkClass_ctor(hkMultipleVertexBufferClass, "hkMultipleVertexBuffer", hkMeshVertexBufferClass, 352, 0, 0, 0, 0, hkMultipleVertexBuffer_Members, 11, 0, 0, 0, 0);
}

// @f4 0x142b06500  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:117
extern unsigned char hkMultipleVertexBuffer_ElementInfoClass_Members[];
extern unsigned char hkMultipleVertexBufferElementInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferElementInfoClass()
{
    hkClass_ctor(hkMultipleVertexBufferElementInfoClass, "hkMultipleVertexBufferElementInfo", 0, 2, 0, 0, 0, 0, hkMultipleVertexBuffer_ElementInfoClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b06560  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:168
extern unsigned char hkMultipleVertexBuffer_LockedElementClass_Members[];
extern unsigned char hkMultipleVertexBufferLockedElementClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferLockedElementClass()
{
    hkClass_ctor(hkMultipleVertexBufferLockedElementClass, "hkMultipleVertexBufferLockedElement", 0, 7, 0, 0, 0, 0, hkMultipleVertexBuffer_LockedElementClass_Members, 7, 0, 0, 0, 0);
}

// @f4 0x142b065c0  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:267
extern const void* hkMultipleVertexBufferTypeInfo;
extern const void* hkMultipleVertexBufferTypeInfo_m_scopedName;
extern void (*hkMultipleVertexBufferTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkMultipleVertexBufferTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkMultipleVertexBufferTypeInfo_m_vtable;
extern unsigned __int64 hkMultipleVertexBufferTypeInfo_m_size;
extern char str_hkMultipleVertexBuffer[];
extern char str_hkMultipleVertexBuffer_2[];
void* getVtablehkMultipleVertexBuffer();
void finishLoadedObjecthkMultipleVertexBuffer();
void cleanupLoadedObjecthkMultipleVertexBuffer();

void init_hkMultipleVertexBufferTypeInfo()
{
	void* pResult = getVtablehkMultipleVertexBuffer();
	hkMultipleVertexBufferTypeInfo = str_hkMultipleVertexBuffer;
	hkMultipleVertexBufferTypeInfo_m_scopedName = str_hkMultipleVertexBuffer_2;
	hkMultipleVertexBufferTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkMultipleVertexBuffer;
	hkMultipleVertexBufferTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMultipleVertexBuffer;
	hkMultipleVertexBufferTypeInfo_m_vtable = pResult;
	hkMultipleVertexBufferTypeInfo_m_size = 0x160;
}

// @f4 0x142b06620  Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection.cpp:65
extern unsigned char hkMultipleVertexBuffer_VertexBufferInfoClass_Members[];
extern unsigned char hkMultipleVertexBufferVertexBufferInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferVertexBufferInfoClass()
{
    hkClass_ctor(hkMultipleVertexBufferVertexBufferInfoClass, "hkMultipleVertexBufferVertexBufferInfo", 0, 24, 0, 0, 0, 0, hkMultipleVertexBuffer_VertexBufferInfoClass_Members, 3, 0, 0, 0, 0);
}
