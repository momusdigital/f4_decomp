// Functions of Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "havok_base.h"
#include "types/hkbBehaviorGraph.h"

// @f4 0x141ecf410  Havok/behavior/behavior/modifier/detectclosetoground/hkbDetectCloseToGroundModifier.cpp:165
namespace ns_hkbDetectCloseToGroundModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;


class hkMemoryRouter {
public:
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};


class hkbNode {
public:
    virtual ~hkbNode();
};

class hkbDetectCloseToGroundModifier : public hkbNode {
public:
    static void* operator new(size_t nbytes) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->m_heap->blockAlloc(static_cast<int>(nbytes));
    }

    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;

protected:
    hkbDetectCloseToGroundModifier(const hkbDetectCloseToGroundModifier& mod);

    uint8_t pad[0x78];
};

// src: PC_PDB_2019 0x141ecf410
hkbNode* hkbDetectCloseToGroundModifier::cloneNode(hkbBehaviorGraph&) const {
    return new hkbDetectCloseToGroundModifier(*this);
}
}   // namespace ns_hkbDetectCloseToGroundModifier_cloneNode

// @f4 0x141ecf770
namespace ns_hkbDetectCloseToGroundModifier_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



class hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct SharedRef
{
    ~SharedRef() throw()
    {
        hkReferencedObject* s = shared;
        if (s)
            s->Release();
        shared = 0;
    }
    hkReferencedObject* shared;
};

// Stand-in for the base class (destructor hkbNode_dtor).
class Base_hkbNode_dtor
{
public:
    virtual ~Base_hkbNode_dtor();

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[0x60 - 0xC];
};

// src: RTTI (class name)
class hkbDetectCloseToGroundModifier : public Base_hkbNode_dtor
{
public:
    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        hkbDetectCloseToGroundModifier* object = static_cast<hkbDetectCloseToGroundModifier*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkbDetectCloseToGroundModifier_scalar_deleting_dtor(uint32_t flags);

    SharedRef shared;         // 0x60
    char pad68[0x80 - 0x68];
};

void* hkbDetectCloseToGroundModifier::hkbDetectCloseToGroundModifier_scalar_deleting_dtor(uint32_t flags)
{
    this->hkbDetectCloseToGroundModifier::~hkbDetectCloseToGroundModifier();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkbDetectCloseToGroundModifier_scalar_deleting_dtor
