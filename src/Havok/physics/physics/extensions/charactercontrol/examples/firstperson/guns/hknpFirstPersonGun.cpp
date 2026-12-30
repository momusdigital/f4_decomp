// Functions of Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"

// @f4 0x141f8ba60  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.cpp:20
namespace ns_hknpFirstPersonGun_ctor {
extern const char str_empty[];

struct hkStringPtr {
    const char* string;
};
void hkStringPtr_ctor_char(hkStringPtr* self, const char* text) throw();

struct Flag { uint8_t v; Flag() throw() : v(0) {} };

struct hkCounts {
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    int size;
    int capacityAndFlags;
    hkCounts() throw() {}
};
struct hkArrayEmpty {
    void* data;
    hkCounts counts;
    hkArrayEmpty() throw() {}
    void Init() throw()
    {
        data = 0;
        counts.size = 0;
        counts.capacityAndFlags = DONT_DEALLOCATE;
    }
    enum { DONT_DEALLOCATE = 0x80000000 };
};

struct Header {
    uint16_t memSize;           // 0x08
    uint16_t refCount;          // 0x0a
    Header() throw() : memSize(1), refCount(0xffff) {}
};

// src: RTTI.
class hknpFirstPersonGun : public Header {
public:
    hknpFirstPersonGun() throw();
    virtual void v0();
private:
    char pad0c[4];
    Flag flag10;      // 0x10
    char pad11[7];
    hkStringPtr name; // 0x18
    uint8_t type;               // 0x20
    char pad21[7];
    hkArrayEmpty array; // 0x28
    int extra;                  // 0x38
};

hknpFirstPersonGun::hknpFirstPersonGun() throw()
{
    hkStringPtr_ctor_char(&name, str_empty);
    type = 0x71;
    array.Init();
    extra = 0;
}
}   // namespace ns_hknpFirstPersonGun_ctor

// @f4 0x141f8bac0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.cpp:26
namespace ns_hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag {

struct hknpGunMember {
    __forceinline hknpGunMember() {
        hkStringPtr_ctor_hkFinishLoadedObjectFlag();
    }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();

    uint8_t unk00[0x10];
};

class hknpFirstPersonGun {
public:
    __forceinline hknpFirstPersonGun(hkFinishLoadedObjectFlag flag) : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {
        if (flag.m_finishing) {
            m_enabled = false;
        }
    }
    virtual ~hknpFirstPersonGun();

    hknpFirstPersonGun* hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag);

    uint64_t unk08;
    bool m_enabled;
    uint8_t unk11[7];
    hknpGunMember m_member;
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

// Constructs the gun in place (finish-loading constructor).
hknpFirstPersonGun* hknpFirstPersonGun::hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag) {
    this->hknpFirstPersonGun::hknpFirstPersonGun(flag);
    return this;
}
}   // namespace ns_hknpFirstPersonGun_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f8bb10  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.cpp:34
namespace ns_hknpFirstPersonGun_dtor {
struct hkReferencedObject
{
    virtual void Destroy();
    virtual void GetClass();
    virtual void GetStatistics();
    virtual void DeleteThis();

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t references;
            uint16_t allocationSize;
        } counts;
        struct
        {
            unsigned long references : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void Release()
    {
        if (state.counts.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.references;
                next = updated.word;
            } while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (static_cast<uint16_t>(next) == 0)
            {
                DeleteThis();
            }
        }
    }
};

struct HeapAllocator
{
    const void* const* dispatch;

    void Free(void* allocation, int32_t bytes)
    {
        typedef void (*FreeAllocation)(HeapAllocator*, void*, int32_t);
        reinterpret_cast<FreeAllocation>(dispatch[4])(this, allocation, bytes);
    }
};

struct GunName
{
    const char* text;
};

struct GunResourceArray
{
    hkReferencedObject** entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct hknpFirstPersonGun
{
    const void* dispatch;
    uint32_t referenceState;
    void* userData;
    GunName name;
    uint32_t gunType;
    GunResourceArray resources;
};

extern const char hknpFirstPersonGun_vftable;
extern const char hkBaseObject_vftable;
extern HeapAllocator hkContainerHeapAllocator_s_alloc;
void hkStringPtr_dtor(GunName* name);

void hknpFirstPersonGun_dtor(hknpFirstPersonGun* gun)
{
    gun->dispatch = &hknpFirstPersonGun_vftable;
    for (int32_t index = 0; index < gun->resources.count; ++index)
    {
        gun->resources.entries[index]->Release();
    }
    const int32_t capacity = gun->resources.capacityAndFlags;
    gun->resources.count = 0;
    if (capacity >= 0)
    {
        hkContainerHeapAllocator_s_alloc.Free(gun->resources.entries, (capacity & 0x3fffffff) * sizeof(*gun->resources.entries));
    }
    gun->resources.entries = 0;
    gun->resources.capacityAndFlags = static_cast<int32_t>(0x80000000);
    hkStringPtr_dtor(&gun->name);
    gun->dispatch = &hkBaseObject_vftable;
}
}   // namespace ns_hknpFirstPersonGun_dtor

// @f4 0x141f8bc00  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.cpp:47
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void hknpFirstPersonGun_quitGun(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s9();
    return;
}

// @f4 0x141f8bc10  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.cpp:42
namespace ns_hknpFirstPersonGun_getName {


class hknpFirstPersonGunBulletListener;



class hknpFirstPersonGun : public hkReferencedObject
{
public:
    enum Type {};
    enum KeyboardKey {};

    virtual const char* getName() const;

    hkEnum<Type, uint8_t>                                                   m_type;
    hkStringPtr                                                             m_name;
    hkEnum<KeyboardKey, uint8_t>                                            m_keyboardKey;
    hkArray<hknpFirstPersonGunBulletListener*, hkContainerHeapAllocator>    m_listeners;
    unsigned int                                                            m_collisionFilterInfo;
};

// src: PC_PDB_2019 0x141f8bc10
const char* hknpFirstPersonGun::getName() const
{
    return m_name.cString();
}
}   // namespace ns_hknpFirstPersonGun_getName

// @f4 0x141f8bf90  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.cpp:94
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
// src: PC_PDB_2019 0x141f8bf90
// hknpFirstPersonGun::calcVelocityToTarget

// Havok's global constant tables are not in the symbol map; bind them by address for the shared prelude.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hknpFirstPersonGun
{
public:
    static void calcVelocityToTarget(const hkVector4f& position, const hkVector4f& target, const hkVector4f& gravity,
                                     float speed, hkVector4f& velocity);
};

// Velocity that carries a projectile at the given speed from position to target, with the drop under gravity
// compensated by an extra upward component that is never faster than the speed itself.
void hknpFirstPersonGun::calcVelocityToTarget(const hkVector4f& position, const hkVector4f& target,
                                              const hkVector4f& gravity, float speed, hkVector4f& velocity)
{
    hkVector4f delta;
    delta.setSub(target, position);
    const hkSimdFloat32 distance = delta.length<3>();
    if (distance.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        hkSimdFloat32 sspeed;
        sspeed.setFromFloat(speed);

        hkSimdFloat32 time;
        time.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(distance, sspeed);

        hkVector4f compensation;
        compensation.setMul(-time * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), gravity);

        const hkSimdFloat32 compensationSpeed = compensation.length<3>();
        if (compensationSpeed.isGreater(sspeed)) {
            hkSimdFloat32 scale;
            scale.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(sspeed, compensationSpeed);
            compensation.mul(scale);
        }

        hkSimdFloat32 directScale;
        directScale.setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>(sspeed, distance);
        velocity.setAddMul(compensation, delta, directScale);
    } else {
        velocity = delta;
    }
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f8c160  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpFirstPersonGunBulletListener_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f8c160)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpFirstPersonGunBulletListener_hkContainerHeapAllocator_dtor

// @f4 0x141f8c1d0  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.h:51
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpFirstPersonGun_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f8c220
namespace ns_hknpFirstPersonGun_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpFirstPersonGun_dtor(void* self);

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
    hknpFirstPersonGun_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpFirstPersonGun_scalar_deleting_dtor

// @f4 0x141f8c280  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpFirstPersonGunBulletListener_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hknpFirstPersonGunBulletListener_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hknpFirstPersonGunBulletListener_clearAndDeallocate

// @f4 0x141f8c2f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpFirstPersonGunBulletListener {
// src: PC_PDB_2019 0x140060630 (twin 0x141f8c2f0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpFirstPersonGunBulletListener

// @f4 0x141f8c350  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.h:97
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_fireGun() {
}

// @f4 0x141f8c360  Havok/common/base/container/array/hkarray.inl:47
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_hknpFirstPersonGunBulletListener_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}

// @f4 0x141f8c370  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.h:108
// Empty stub: returns immediately without touching any state.
void hknpFirstPersonGun_reset() {
}
