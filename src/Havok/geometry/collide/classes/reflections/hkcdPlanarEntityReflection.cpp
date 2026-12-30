// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarEntityReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "types/hkcdPlanarEntityDebugger.h"

// @f4 0x141de9430  Havok/geometry/collide/classes/reflections/hkcdPlanarEntityReflection.cpp:70
namespace ns_finishLoadedObjecthkcdPlanarEntity {
class hkcdPlanarGeometryDebugger;
struct DebuggerPtr
{
    explicit DebuggerPtr(hkcdPlanarGeometryDebugger* debugger) : m_debugger(debugger) {}

    hkcdPlanarGeometryDebugger* m_debugger;
};
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    explicit hkcdPlanarEntity(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_debugger(0) {}
    virtual ~hkcdPlanarEntity();

    DebuggerPtr m_debugger;     // 0x10
};

// src: STRING "!hkcdPlanarEntity" (type registry entry: runs the constructor for an object that was loaded from a file)
void finishLoadedObjecthkcdPlanarEntity(void* p, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (p) hkcdPlanarEntity(flag);
}
}   // namespace ns_finishLoadedObjecthkcdPlanarEntity

// @f4 0x141de9450  Havok/geometry/collide/classes/reflections/hkcdPlanarEntityReflection.cpp:76
namespace ns_cleanupLoadedObjecthkcdPlanarEntity {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkcdPlanarEntity;

struct hkcdPlanarEntity
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdPlanarEntity(hkcdPlanarEntity* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarEntity

// @f4 0x141de9460  Havok/geometry/collide/classes/reflections/hkcdPlanarEntityReflection.cpp:80
namespace ns_getVtablehkcdPlanarEntity {
extern unsigned char hkcdPlanarEntity_vftable[];

void* getVtablehkcdPlanarEntity()
{
    return hkcdPlanarEntity_vftable;
}
}   // namespace ns_getVtablehkcdPlanarEntity

// @f4 0x141de9470  Havok/common/base/types/hkrefptr.inl:11
namespace ns_hkRefPtr_hkcdPlanarEntityDebugger_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_hkcdPlanarEntityDebugger_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_hkRefPtr_hkcdPlanarEntityDebugger_ctor

// @f4 0x141de9480  Havok/geometry/collide/datastructures/planar/hkcdPlanarEntity.h:80
namespace ns_hkcdPlanarEntity_ctor {
// src: PC_PDB_2019 0x141de9480 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

struct hkRefPtr_hkcdPlanarEntityDebugger
{
    hkRefPtr_hkcdPlanarEntityDebugger() : unk00(0) {}

    uint64_t unk00;   // 00
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntity(hkFinishLoadedObjectFlag);

    hkRefPtr_hkcdPlanarEntityDebugger m_debugger;   // 10 hkRefPtr<hkcdPlanarEntityDebugger>
};

hkcdPlanarEntity::hkcdPlanarEntity(hkFinishLoadedObjectFlag flag)
    : m_debugger()
{
}
}   // namespace ns_hkcdPlanarEntity_ctor

// @f4 0x141de94a0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdPlanarEntityDebugger_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkcdPlanarEntityDebugger_dtor

// @f4 0x141de9500
namespace ns_hkcdPlanarEntity_dtor {
struct hkcdPlanarEntity;

struct hkcdPlanarEntity
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkcdPlanarEntityDebugger* m_debugger; // +0x10
};

extern unsigned char hkBaseObject_vftable[];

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

void* hkcdPlanarEntity_dtor(hkcdPlanarEntity* apArg1)
{
    if (apArg1->m_debugger != 0)
    {
        HkRemoveReference(apArg1->m_debugger);
    }
    apArg1->m_debugger = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkcdPlanarEntity_dtor

// @f4 0x141de9570  Havok/geometry/collide/datastructures/planar/hkcdPlanarEntity.h:49
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdPlanarEntity_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141de95c0
namespace ns_hkcdPlanarEntity_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x141de95c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router {
    uint64_t f0[11];
    hkMemoryAllocator* m_heap;
};

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    const hkRefObj* m_nameReg;

    void* hkcdPlanarEntity_scalar_deleting_dtor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &hkBaseObject_vftable;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 24 : m_memSizeAndFlags;
            Router* r = reinterpret_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call(Wrapper* w, uint32_t flags) {
    return w->hkcdPlanarEntity_scalar_deleting_dtor(flags);
}
}   // namespace ns_hkcdPlanarEntity_scalar_deleting_dtor

// @f4 0x141de9670  Havok/geometry/collide/datastructures/planar/hkcdPlanarEntity.h:83
// Empty stub: returns immediately without touching any state.
void hkcdPlanarEntity_extractGeometry() {
}

// @f4 0x142b014e0  Havok/geometry/collide/classes/reflections/hkcdPlanarEntityReflection.cpp:60
extern unsigned char hkcdPlanarEntity_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkcdPlanarEntityClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarEntityClass()
{
    hkClass_ctor(hkcdPlanarEntityClass, "hkcdPlanarEntity", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkcdPlanarEntity_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b01550  Havok/geometry/collide/classes/reflections/hkcdPlanarEntityReflection.cpp:102
namespace ns_init_hkcdPlanarEntityTypeInfo {
extern const char* hkcdPlanarEntityTypeInfo;
extern const char* hkcdPlanarEntityTypeInfo_m_scopedName;
extern void* hkcdPlanarEntityTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarEntityTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarEntityTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarEntityTypeInfo_m_size;
void* getVtablehkcdPlanarEntity();
void finishLoadedObjecthkcdPlanarEntity(void* apObject);
void cleanupLoadedObjecthkcdPlanarEntity(void* apObject);

void init_hkcdPlanarEntityTypeInfo()
{
	void* pType = getVtablehkcdPlanarEntity();
	hkcdPlanarEntityTypeInfo = "hkcdPlanarEntity";
	hkcdPlanarEntityTypeInfo_m_scopedName = "!hkcdPlanarEntity";
	hkcdPlanarEntityTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarEntity;
	hkcdPlanarEntityTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarEntity;
	hkcdPlanarEntityTypeInfo_m_vtable = pType;
	hkcdPlanarEntityTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkcdPlanarEntityTypeInfo
