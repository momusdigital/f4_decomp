// Functions of Havok/behavior/behavior/project/hkbProjectData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "havok_base.h"

// @f4 0x1418e2760  Havok/behavior/behavior/project/hkbProjectData.cpp:22
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbProjectStringData : public hkReferencedObject
{
};

class hkbProjectData : public hkReferencedObject
{
public:
    void setStringData(hkbProjectStringData* stringData);

    uint64_t unk010;
    uint64_t unk018;
    hkRefPtr<hkbProjectStringData> m_stringData;
};

// src: PC_PDB_2019 0x1418e2760
void hkbProjectData::setStringData(hkbProjectStringData* stringData)
{
    m_stringData = stringData;
}

// @f4 0x1418e27f0  Havok/behavior/behavior/project/hkbProjectData.cpp:29
namespace ns_hkbProjectData_ctor {
struct hkbProjectData;

struct hkbProjectData
{
    void* m0; // +0x0
};

extern unsigned char hkbProjectData_vftable[];

hkbProjectData* hkbProjectData_ctor(hkbProjectData* apArg1)
{
    apArg1->m0 = hkbProjectData_vftable;
    return apArg1;
}
}   // namespace ns_hkbProjectData_ctor

// @f4 0x1418e2800  Havok/common/base/types/hkBaseTypes.h:753
namespace ns_hkEnum_hkbTransitionEffect_EventMode_signed_char_ctor {
struct Obj { unsigned char f; Obj(int e); };
Obj::Obj(int e) { f = (unsigned char)e; }
}   // namespace ns_hkEnum_hkbTransitionEffect_EventMode_signed_char_ctor

// @f4 0x1418e2810  Havok/common/base/types/hkrefptr.inl:15
// src: PC_PDB_2019 0x1418e2810  hkRefPtr<hkbProjectStringData>::hkRefPtr<hkbProjectStringData>(hkFinishLoadedObjectFlag)
struct hkRefPtr_hkbProjectStringData_ctor_hkFinishLoadedObjectFlag
{
    hkRefPtr_hkbProjectStringData_ctor_hkFinishLoadedObjectFlag();
};

hkRefPtr_hkbProjectStringData_ctor_hkFinishLoadedObjectFlag::hkRefPtr_hkbProjectStringData_ctor_hkFinishLoadedObjectFlag()
{
}

// @f4 0x1418e2820  Havok/common/base/types/hkrefptr.inl:11
struct Object;

struct Object
{
    void* m0; // +0x0
};


Object* hkRefPtr_hkbProjectStringData_ctor_hkbProjectData(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}

// @f4 0x1418e2830  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbProjectStringData_dtor {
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
}   // namespace ns_hkRefPtr_hkbProjectStringData_dtor

// @f4 0x1418e2890
namespace ns_hkbProjectData_dtor {
struct hkbProjectData;

struct hkbProjectData
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    hkbProjectStringData* m_stringData; // +0x20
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

void* hkbProjectData_dtor(hkbProjectData* apArg1)
{
    if (apArg1->m_stringData != 0)
    {
        HkRemoveReference(apArg1->m_stringData);
    }
    apArg1->m_stringData = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbProjectData_dtor

// @f4 0x1418e28f0  Havok/behavior/behavior/project/hkbProjectData.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbProjectData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418e2940  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbProjectStringData_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418e2940
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbProjectStringData_operator_assign

// @f4 0x1418e29d0
namespace ns_hkbProjectData_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x1418e29d0)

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
    uint64_t f_pre0;
    uint64_t f_pre1;
    const hkRefObj* m_nameReg;

    void* hkbProjectData_scalar_deleting_dtor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &hkBaseObject_vftable;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 48 : m_memSizeAndFlags;
            Router* r = reinterpret_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call(Wrapper* w, uint32_t flags) {
    return w->hkbProjectData_scalar_deleting_dtor(flags);
}
}   // namespace ns_hkbProjectData_scalar_deleting_dtor
