// Functions of Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedStringReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141ab9150  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedStringReflection.cpp:71
namespace ns_finishLoadedObjecthkxSparselyAnimatedString {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkxSparselyAnimatedString_vftable;

void finishLoadedObjecthkxSparselyAnimatedString(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxSparselyAnimatedString_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxSparselyAnimatedString

// @f4 0x141ab9170  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedStringReflection.cpp:77
namespace ns_cleanupLoadedObjecthkxSparselyAnimatedString {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkxSparselyAnimatedString;

struct hkxSparselyAnimatedString
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxSparselyAnimatedString(hkxSparselyAnimatedString* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxSparselyAnimatedString

// @f4 0x141ab9180  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedStringReflection.cpp:81
extern unsigned char hkxSparselyAnimatedString_vftable[];

void* getVtablehkxSparselyAnimatedString()
{
    return hkxSparselyAnimatedString_vftable;
}

// @f4 0x141ab9190  Havok/common/scenedata/attributes/hkxSparselyAnimatedString.h:26
namespace ns_hkxSparselyAnimatedString_ctor {
struct hkxSparselyAnimatedString;

struct hkxSparselyAnimatedString
{
    void* m0; // +0x0
};

extern unsigned char hkxSparselyAnimatedString_vftable[];

hkxSparselyAnimatedString* hkxSparselyAnimatedString_ctor(hkxSparselyAnimatedString* apArg1)
{
    apArg1->m0 = hkxSparselyAnimatedString_vftable;
    return apArg1;
}
}   // namespace ns_hkxSparselyAnimatedString_ctor

// @f4 0x141ab9280  Havok/common/scenedata/attributes/hkxSparselyAnimatedString.h:22
namespace ns_hkxSparselyAnimatedString_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxSparselyAnimatedString_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkxSparselyAnimatedString_operator_delete

// @f4 0x141ab92d0
namespace ns_hkxSparselyAnimatedString_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxSparselyAnimatedString_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkxSparselyAnimatedString_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkxSparselyAnimatedString_scalar_deleting_dtor

// @f4 0x142aeaa20  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedStringReflection.cpp:61
extern unsigned char hkxSparselyAnimatedStringClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxSparselyAnimatedStringClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedStringClass()
{
    hkClass_ctor(hkxSparselyAnimatedStringClass, "hkxSparselyAnimatedString", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkxSparselyAnimatedStringClass_Members, 2, 0, 0, 0, 2);
}

// @f4 0x142aeaa90  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedStringReflection.cpp:103
namespace ns_init_hkxSparselyAnimatedStringTypeInfo {
extern const char* hkxSparselyAnimatedStringTypeInfo;
extern const char* hkxSparselyAnimatedStringTypeInfo_m_scopedName;
extern void* hkxSparselyAnimatedStringTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxSparselyAnimatedStringTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxSparselyAnimatedStringTypeInfo_m_vtable;
extern unsigned __int64 hkxSparselyAnimatedStringTypeInfo_m_size;
void* getVtablehkxSparselyAnimatedString();
void finishLoadedObjecthkxSparselyAnimatedString(void* apObject);
void cleanupLoadedObjecthkxSparselyAnimatedString(void* apObject);

void init_hkxSparselyAnimatedStringTypeInfo()
{
	void* pType = getVtablehkxSparselyAnimatedString();
	hkxSparselyAnimatedStringTypeInfo = "hkxSparselyAnimatedString";
	hkxSparselyAnimatedStringTypeInfo_m_scopedName = "!hkxSparselyAnimatedString";
	hkxSparselyAnimatedStringTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxSparselyAnimatedString;
	hkxSparselyAnimatedStringTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxSparselyAnimatedString;
	hkxSparselyAnimatedStringTypeInfo_m_vtable = pType;
	hkxSparselyAnimatedStringTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkxSparselyAnimatedStringTypeInfo
