// Functions of Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedIntReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ab87f0  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedIntReflection.cpp:68
namespace ns_finishLoadedObjecthkxSparselyAnimatedInt {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkxSparselyAnimatedInt_vftable;

void finishLoadedObjecthkxSparselyAnimatedInt(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxSparselyAnimatedInt_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxSparselyAnimatedInt

// @f4 0x141ab8810  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedIntReflection.cpp:74
namespace ns_cleanupLoadedObjecthkxSparselyAnimatedInt {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkxSparselyAnimatedInt;

struct hkxSparselyAnimatedInt
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxSparselyAnimatedInt(hkxSparselyAnimatedInt* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxSparselyAnimatedInt

// @f4 0x141ab8820  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedIntReflection.cpp:78
extern unsigned char hkxSparselyAnimatedInt_vftable[];

void* getVtablehkxSparselyAnimatedInt()
{
    return hkxSparselyAnimatedInt_vftable;
}

// @f4 0x141ab8830  Havok/common/scenedata/attributes/hkxSparselyAnimatedInt.h:26
namespace ns_hkxSparselyAnimatedInt_ctor {
struct hkxSparselyAnimatedInt;

struct hkxSparselyAnimatedInt
{
    void* m0; // +0x0
};

extern unsigned char hkxSparselyAnimatedInt_vftable[];

hkxSparselyAnimatedInt* hkxSparselyAnimatedInt_ctor(hkxSparselyAnimatedInt* apArg1)
{
    apArg1->m0 = hkxSparselyAnimatedInt_vftable;
    return apArg1;
}
}   // namespace ns_hkxSparselyAnimatedInt_ctor

// @f4 0x141ab8840
namespace ns_hkxSparselyAnimatedInt_dtor {

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class __declspec(novtable) hkxSparselyAnimatedInt : public hkReferencedObject
{
public:
    virtual ~hkxSparselyAnimatedInt() throw();

    hkArray<int> m_ints;                // 0x10
    hkArray<float> m_times;             // 0x20
};

// src: PC_PDB_2019 0x141ab8840
hkxSparselyAnimatedInt::~hkxSparselyAnimatedInt() throw()
{
}
}   // namespace ns_hkxSparselyAnimatedInt_dtor

// @f4 0x141ab88f0  Havok/common/scenedata/attributes/hkxSparselyAnimatedInt.h:22
namespace ns_hkxSparselyAnimatedInt_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxSparselyAnimatedInt_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkxSparselyAnimatedInt_operator_delete

// @f4 0x141ab8940
namespace ns_hkxSparselyAnimatedInt_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxSparselyAnimatedInt_dtor(void* self);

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
    hkxSparselyAnimatedInt_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkxSparselyAnimatedInt_scalar_deleting_dtor

// @f4 0x142aea750  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedIntReflection.cpp:58
// Registers the Havok "hkxSparselyAnimatedInt" type descriptor (src: the type-name
// string in the executable) by building the descriptor through the shared ctor.
extern "C" void hkClass_ctor(void* dest, const char* name, const void* data,
                              uint32_t size, uint64_t a5, uint32_t a6,
                              uint64_t a7, uint32_t a8, uint64_t a9,
                              uint32_t a10, uint64_t a11, uint64_t a12,
                              uint32_t a13, uint32_t a14);

extern char hkxSparselyAnimatedIntClass;
extern char hkReferencedObjectClass_2;
extern char hkxSparselyAnimatedIntClass_Members;

void RegisterHKXSparselyAnimatedInt()
{
    hkClass_ctor(&hkxSparselyAnimatedIntClass, "hkxSparselyAnimatedInt", &hkReferencedObjectClass_2,
                  0x30, 0, 0, 0, 0, (uint64_t)&hkxSparselyAnimatedIntClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142aea7c0  Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedIntReflection.cpp:100
namespace ns_init_hkxSparselyAnimatedIntTypeInfo {
struct hkClass;

// Registration record of a Havok type.
struct hkTypeInfo
{
    const char* typeName;          // 0x00
    const char* scopedName;        // 0x08
    void (*finishLoadedObject)();  // 0x10
    void (*cleanupLoadedObject)(); // 0x18
    const hkClass* vtableClass;    // 0x20
    uint64_t size;                 // 0x28

    void Set(const char* name, const char* scoped, void (*finish)(), void (*cleanup)(), const hkClass* klass,
             uint64_t objectSize)
    {
        typeName = name;
        scopedName = scoped;
        finishLoadedObject = finish;
        cleanupLoadedObject = cleanup;
        vtableClass = klass;
        size = objectSize;
    }
};

extern hkTypeInfo hkxSparselyAnimatedIntTypeInfo;

const hkClass* getVtablehkxSparselyAnimatedInt();
void finishLoadedObjecthkxSparselyAnimatedInt();
void cleanupLoadedObjecthkxSparselyAnimatedInt();

// Registers hkxSparselyAnimatedInt at startup.
void init_hkxSparselyAnimatedIntTypeInfo()
{
    hkxSparselyAnimatedIntTypeInfo.Set("hkxSparselyAnimatedInt", "!hkxSparselyAnimatedInt", finishLoadedObjecthkxSparselyAnimatedInt, cleanupLoadedObjecthkxSparselyAnimatedInt, getVtablehkxSparselyAnimatedInt(),
                      0x30);
}
}   // namespace ns_init_hkxSparselyAnimatedIntTypeInfo
