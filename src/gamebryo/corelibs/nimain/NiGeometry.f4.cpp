// Functions of gamebryo/corelibs/nimain/NiGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141bc8730  gamebryo/corelibs/nimain/NiGeometry.cpp:51
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount; // placeholder at 8 after vptr
};

template <class T> struct Ptr
{
    T* p;
    Ptr() : p(0) {}
    void Reset()
    {
        T* old = p;
        if (old)
        {
            p = 0;
            if (AtomicDecrement(&old->refCount) == 0) old->DeleteThis();
        }
    }
    explicit Ptr(T* o) : p(o) { if (p) _InterlockedIncrement((long*)&p->refCount); }
    Ptr& operator=(T* o)
    {
        T* old = p;
        p = o;
        if (o) _InterlockedIncrement((long*)&o->refCount);
        if (old && AtomicDecrement(&old->refCount) == 0) old->DeleteThis();
        return *this;
    }
};

struct NiAVObject_ctor_
{
    virtual ~NiAVObject_ctor_();
    char pad[0x118];
    NiAVObject_ctor_();
};

class NiSkinInstance;
struct NiGeometry : NiAVObject_ctor_
{
    Ptr<NiRefObject> spA;   // 0x120
    Ptr<NiRefObject> spB;   // 0x128
    Ptr<NiRefObject> spData; // 0x130
    NiSkinInstance* m_spSkinInstance_m_pObject;
    void* pRendererData;
    NiGeometry(NiRefObject* data);
};

NiGeometry::NiGeometry(NiRefObject* pkModelData) : spData(pkModelData), m_spSkinInstance_m_pObject(0), pRendererData(0)
{
    spB.Reset();
    spA.Reset();
}
