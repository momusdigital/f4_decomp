// Functions of Havok/behavior/custom/modifier/bspassbytargettrigger/BSPassByTargetTriggerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f71c10
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



class Shared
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
        Shared* s = shared;
        if (s)
            s->Release();
        shared = 0;
    }
    Shared* shared;
};

// Stand-in for the base class (destructor hkbNode_dtor).
class Base_hkbNode_dtor
{
public:
    virtual ~Base_hkbNode_dtor();

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[0x98 - 0xC];
};

// src: RTTI (class name)
class BSPassByTargetTriggerModifier : public Base_hkbNode_dtor
{
public:
    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        BSPassByTargetTriggerModifier* object = static_cast<BSPassByTargetTriggerModifier*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* BSPassByTargetTriggerModifier_scalar_deleting_dtor(uint32_t flags);

    SharedRef shared;         // 0x98
    char pad0a0[0xb0 - 0xa0];
};

void* BSPassByTargetTriggerModifier::BSPassByTargetTriggerModifier_scalar_deleting_dtor(uint32_t flags)
{
    this->BSPassByTargetTriggerModifier::~BSPassByTargetTriggerModifier();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
