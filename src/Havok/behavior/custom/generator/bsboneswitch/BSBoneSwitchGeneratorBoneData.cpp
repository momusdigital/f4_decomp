// Functions of Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGeneratorBoneData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f62160  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGeneratorBoneData.cpp:56
struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

extern "C" void BSBoneSwitchGeneratorBoneData_collectBindables(Target* self, void** obj)
{
    void** vtable = reinterpret_cast<void**>(*obj);
    typedef void (*Func0)(void*, void*);
    reinterpret_cast<Func0>(vtable[0])(obj, self);

    void* sub = self->unk38;
    if (sub != nullptr) {
        void** subVtable = reinterpret_cast<void**>(*reinterpret_cast<void**>(sub));
        typedef void (*Func20)(void*, void*);
        reinterpret_cast<Func20>(subVtable[4])(sub, obj);
    }
}

// @f4 0x141f621a0  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGeneratorBoneData.cpp:28
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
};
extern void* BSBoneSwitchGeneratorBoneData_vftable[];

Object* BSBoneSwitchGeneratorBoneData_ctor(Object* apThis)
{
	apThis->u24 = 0x80000000;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->pVtable = BSBoneSwitchGeneratorBoneData_vftable;
	return apThis;
}

// @f4 0x141f623b0
namespace ns_BSBoneSwitchGeneratorBoneData_dtor {
// Compiler intrinsic used for the atomic reference-count update.
extern "C" long _InterlockedCompareExchange(volatile long*, long, long);

// The 32-bit reference word: the low half is the count, the high half is the
// lock word that has to be set for the release to be recorded.
union RefWord {
    volatile long packed;   // 0x00
    uint16_t halves[2];     // 0x00: count, 0x02: lock
};

// The reference-counted object the slot points at.  src: reasoned name
// (vtable at +0, reference word at +8)
struct hkbBoneWeightArray {
    virtual void v0();        // 0x00
    virtual void v1();        // 0x08
    virtual void getClassType();        // 0x10
    virtual void Destroy();   // 0x18
    RefWord refs;             // 0x08
};

// The owning object: the released slot lives at +0x38.  src: reasoned name
struct BSBoneSwitchGeneratorBoneData {
    uint8_t pad000[0x38];  // 0x00
    hkbBoneWeightArray* m_spBoneWeight;       // 0x38
};

// The base destructor the function chains to.  src: traced callee
extern "C" void hkbBindable_dtor(BSBoneSwitchGeneratorBoneData* self);

// Drops the reference held in the slot, clears the slot and continues with the
// base destructor.  src: reasoned name (destructor body)
void BSBoneSwitchGeneratorBoneData_dtor(BSBoneSwitchGeneratorBoneData* self)
{
    hkbBoneWeightArray* object = self->m_spBoneWeight;
    if (object != 0 && object->refs.halves[1] != 0) {
        uint32_t oldCount;
        uint32_t newCount;
        do {
            oldCount = static_cast<uint32_t>(object->refs.packed);
            newCount = (oldCount & 0xffff0000u) | ((oldCount - 1) & 0xffffu);
        } while (static_cast<uint32_t>(_InterlockedCompareExchange(
                     &object->refs.packed, static_cast<long>(newCount),
                     static_cast<long>(oldCount))) != oldCount);

        if ((newCount & 0xffff) == 0)
            object->Destroy();
    }

    self->m_spBoneWeight = 0;
    hkbBindable_dtor(self);
}
}   // namespace ns_BSBoneSwitchGeneratorBoneData_dtor

// @f4 0x141f62410  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGeneratorBoneData.h:31
namespace ns_BSBoneSwitchGeneratorBoneData_operator_delete {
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




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSBoneSwitchGeneratorBoneData_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSBoneSwitchGeneratorBoneData_operator_delete

// @f4 0x141f62460
namespace ns_BSBoneSwitchGeneratorBoneData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



struct hkbBoneWeightArray {
    void** methods;
    union {
        volatile long count;
        struct { uint16_t refs, allocationFlags; };
    };

    void Release() {
        if (!allocationFlags)
            return;
        long expected;
        long updated;
        do {
            expected = count;
            updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
        } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
        if ((updated & 0xffff) == 0) {
            typedef void (*Destroy)(hkbBoneWeightArray*);
            reinterpret_cast<Destroy>(methods[3])(this);
        }
    }
};

class Base_hkbBindable_dtor
{
public:
    virtual ~Base_hkbBindable_dtor() throw();
    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

class BSBoneSwitchGeneratorBoneData : public Base_hkbBindable_dtor
{
public:
    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        BSBoneSwitchGeneratorBoneData* object = static_cast<BSBoneSwitchGeneratorBoneData*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* BSBoneSwitchGeneratorBoneData_scalar_deleting_dtor(uint32_t flags);

    char pad10[0x38 - 0x10];
    hkbBoneWeightArray* member;     // 0x38
};

void* BSBoneSwitchGeneratorBoneData::BSBoneSwitchGeneratorBoneData_scalar_deleting_dtor(uint32_t flags)
{
    if (member)
        member->Release();
    member = 0;
    this->Base_hkbBindable_dtor::~Base_hkbBindable_dtor();
    if (flags & 1)
        operator delete(this, 0x40);
    return this;
}
}   // namespace ns_BSBoneSwitchGeneratorBoneData_scalar_deleting_dtor
