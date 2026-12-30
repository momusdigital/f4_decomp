// Functions of Havok/physics/physics/dynamics/body/hknpBodyQualityLibrary in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "hknpCollisionTypes.h"

// @f4 0x14176f440  Havok/physics/physics/dynamics/body/hknpBodyQualityLibrary.cpp:14
namespace ns_hknpBodyQualityLibraryCinfo_ctor {
// src: PC_PDB_2019 0x14176f440 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_05
{
    hkBool_05() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkBool_06
{
    hkBool_06() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x1];
};

class hknpBodyQualityLibraryCinfo
{
public:
    hknpBodyQualityLibraryCinfo();

    float m_unitScale;   // 00
    hkBool m_enableWeldingForDefaultObjects;   // 04 hkBool
    hkBool_05 m_enableWeldingForCriticalObjects;   // 05 hkBool
    hkBool_06 m_enableContactCaching;   // 06 hkBool
};

hknpBodyQualityLibraryCinfo::hknpBodyQualityLibraryCinfo()
    : m_unitScale(1.0f), m_enableWeldingForDefaultObjects(), m_enableWeldingForCriticalObjects(), m_enableContactCaching()
{
}
}   // namespace ns_hknpBodyQualityLibraryCinfo_ctor

// @f4 0x14176f460  Havok/physics/physics/dynamics/body/hknpBodyQualityLibrary.cpp:22
namespace ns_hknpBodyQualityLibrary_ctor {
struct hknpBodyQualityLibrary;

struct hknpBodyQualityLibrary
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_qualityModifiedSignal; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

extern unsigned char hknpBodyQualityLibrary_vftable[];
void hknpBodyQuality_ctor(void*);

hknpBodyQualityLibrary* hknpBodyQualityLibrary_ctor(hknpBodyQualityLibrary* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    (&apArg1->m0)[0] = hknpBodyQualityLibrary_vftable;
    apArg1->m_qualityModifiedSignal = 0;
    void* cur = &apArg1->m20;
    int cur2 = 0x1f;
    do
    {
        hknpBodyQuality_ctor(cur);
        cur = (uint8_t*)cur + 0x10;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    return apArg1;
}
}   // namespace ns_hknpBodyQualityLibrary_ctor

// @f4 0x14176f520  Havok/physics/physics/dynamics/body/hknpBodyQualityLibrary.cpp:32
namespace ns_hknpBodyQualityLibrary_initialize {

struct hknpBodyQualityLibraryCinfo;

class hknpBodyQualityLibrary : public hkReferencedObject
{
public:
    void initialize(const hknpBodyQualityLibraryCinfo& cinfo);
    hknpBodyQuality& getQuality(int idx) { return m_qualities[idx]; }

    struct QualityModifiedSignal
    {
        hkUlong slotAndFlags;
    };
    QualityModifiedSignal m_qualityModifiedSignal;
    __declspec(align(16)) hknpBodyQuality m_qualities[32];
};

struct hknpBodyQualityLibraryCinfo
{
    float m_unitScale;
    hkBool m_enableWeldingForDefaultObjects;
    hkBool m_enableWeldingForCriticalObjects;
    hkBool m_enableContactCaching;
};


// src: PC_PDB_2019 0x14176f520
// Fills the 32 body quality presets: every quality gets the unit scale, its priority (index * 10) and the
// contact-caching bit of the cinfo, then the individual presets get their requested/supported flags and their
// contact caching thresholds.
void hknpBodyQualityLibrary::initialize(const hknpBodyQualityLibraryCinfo& cinfo)
{
    typedef hknpBodyQuality Q;
    const hkUint32 caching = cinfo.m_enableContactCaching ? Q::ENABLE_CONTACT_CACHING : 0u;
    for (int i = 0; i < 32; ++i)
    {
        hknpBodyQuality& quality = m_qualities[i];
        quality.initialize(cinfo.m_unitScale);
        quality.m_priority = i * 10;
        quality.m_supportedFlags.setWithMask(caching, Q::ENABLE_CONTACT_CACHING);
    }

    {
        Q& q = m_qualities[0];
        q.m_supportedFlags.clear(Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD);
    }
    const unsigned int linearFlags = Q::ALLOW_INTERIOR_TRIANGLE_COLLISIONS | Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::FORCE_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::USE_DISCRETE_AABB_EXPANSION | Q::MERGE_FRICTION_JACOBIANS;
    // Q14: presets 1 and 2 address the quality directly (no reference local): with a local the compiler seats
    // `this` in rbx and the loop pointer in rdi; the game has them the other way round.
    m_qualities[1].m_supportedFlags.clear(Q::ENABLE_SILHOUETTE_MANIFOLDS | Q::USE_HIGHER_QUALITY_CONTACT_SOLVING | Q::CLIP_ANGULAR_VELOCITY);
    m_qualities[1].m_requestedFlags.orWith(caching | linearFlags);
    m_qualities[1].m_contactCachingRelativeMovementThreshold = 0.2f;
    m_qualities[2].m_supportedFlags.clear(Q::ENABLE_SILHOUETTE_MANIFOLDS | Q::USE_HIGHER_QUALITY_CONTACT_SOLVING | Q::CLIP_ANGULAR_VELOCITY);
    m_qualities[2].m_requestedFlags.orWith(caching | linearFlags | Q::ENABLE_TRIANGLE_WELDING);
    m_qualities[2].m_contactCachingRelativeMovementThreshold = 0.2f;
    {
        Q& q = m_qualities[3];
        q.m_requestedFlags.orWith(caching | Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::USE_DISCRETE_AABB_EXPANSION);
        if (cinfo.m_enableWeldingForDefaultObjects)
            q.m_requestedFlags.orWith(Q::ENABLE_NEIGHBOR_WELDING);
        else
            q.m_requestedFlags.orWith(Q::ALLOW_INTERIOR_TRIANGLE_COLLISIONS | Q::USE_DISCRETE_AABB_EXPANSION);
    }
    {
        Q& q = m_qualities[4];
        q.m_requestedFlags.orWith(caching | Q::ENABLE_NEIGHBOR_WELDING | Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::USE_DISCRETE_AABB_EXPANSION);
    }
    {
        Q& q = m_qualities[6];
        q.m_requestedFlags.orWith(caching | Q::ALLOW_INTERIOR_TRIANGLE_COLLISIONS | Q::ENABLE_TRIANGLE_WELDING | Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::USE_DISCRETE_AABB_EXPANSION);
    }
    {
        Q& q = m_qualities[5];
        q.m_requestedFlags.orWith(Q::FORCE_GSK_EXECUTION | Q::ENABLE_MOTION_WELDING | Q::REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD | Q::USE_DISCRETE_AABB_EXPANSION);
        q.m_requestedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_supportedFlags.clear(Q::ENABLE_CONTACT_CACHING);
    }
    {
        Q& q = m_qualities[7];
        q.m_requestedFlags.orWith(caching | Q::USE_HIGHER_QUALITY_CONTACT_SOLVING | Q::CLIP_ANGULAR_VELOCITY);
        q.m_contactCachingRelativeMovementThreshold = 0.01f;
        if (cinfo.m_enableWeldingForCriticalObjects)
            q.m_requestedFlags.orWith(Q::FORCE_GSK_EXECUTION | Q::ENABLE_NEIGHBOR_WELDING);
    }
    {
        Q& q = m_qualities[8];
        q.m_requestedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_supportedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_requestedFlags.orWith(Q::ENABLE_MOTION_WELDING);
    }
    {
        Q& q = m_qualities[9];
        q.m_requestedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_supportedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_requestedFlags.orWith(Q::ENABLE_NEIGHBOR_WELDING);
    }
    {
        Q& q = m_qualities[10];
        q.m_requestedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_supportedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_requestedFlags.orWith(Q::ENABLE_NEIGHBOR_WELDING | Q::ENABLE_MOTION_WELDING | Q::CLIP_ANGULAR_VELOCITY);
    }
    {
        Q& q = m_qualities[11];
        q.m_requestedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_supportedFlags.clear(Q::ENABLE_CONTACT_CACHING);
        q.m_requestedFlags.orWith(Q::FORCE_GSK_EXECUTION | Q::ENABLE_MOTION_WELDING | Q::CLIP_ANGULAR_VELOCITY);
    }
}
}   // namespace ns_hknpBodyQualityLibrary_initialize

// @f4 0x14176f710
namespace ns_hknpBodyQualityLibrary_dtor {
struct hknpBodyQualityLibrary;

struct hknpBodyQualityLibrary
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkSignal_destroy(void*);

void* hknpBodyQualityLibrary_dtor(hknpBodyQualityLibrary* apArg1)
{
    hkSignal_destroy(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpBodyQualityLibrary_dtor

// @f4 0x14176f740  Havok/physics/physics/dynamics/body/hknpBodyQualityLibrary.h:36
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpBodyQualityLibrary_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14176f790
namespace ns_hknpBodyQualityLibrary_scalar_deleting_dtor {
void hkSignal_destroy(void* self);

extern char hkBaseObject_vftable;
extern DWORD hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct TlsBlock
{
    char pad00[0x58];
    hkMemoryAllocator* allocator;
};

struct hknpBodyQualityLibrary
{
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

hknpBodyQualityLibrary* hknpBodyQualityLibrary_scalar_deleting_dtor(hknpBodyQualityLibrary* self, int flags)
{
    hkSignal_destroy((char*)self + 0x10);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x220;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator->blockFree(self, size);
    }

    return self;
}
}   // namespace ns_hknpBodyQualityLibrary_scalar_deleting_dtor
