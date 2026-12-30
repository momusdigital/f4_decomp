// Functions of Havok/physics/constraint/data/stiffspring/hkpStiffSpringConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/AllocatorVtable.h"

// @f4 0x14192d150  Havok/physics/constraint/data/stiffspring/hkpStiffSpringConstraintData.cpp:14
namespace ns_hkpStiffSpringConstraintData_ctor {
// addr: 0x14192d150
// src: RTTI hkpStiffSpringConstraintData, constructor; atom layout reasoned from the stored atom type ids

extern void* hkpStiffSpringConstraintData_vftable[];


struct hkEnum
{
    hkEnum(int e) : m_storage((uint16_t)e) {}

    uint16_t m_storage;
};

struct hkVector4f
{
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

struct hkpConstraintAtom
{
    hkpConstraintAtom(int type) : m_type(type) {}

    hkEnum m_type;   // 00
};

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
    hkpSetLocalTranslationsConstraintAtom() : hkpConstraintAtom(3) {}

    uint8_t pad02[0xe];
    hkVector4f m_translationA;     // 10
    hkVector4f m_translationB;     // 20
};

struct hkpSetupStabilizationAtom : public hkpConstraintAtom
{
    hkpSetupStabilizationAtom() : hkpConstraintAtom(0x17), m_enabled(false), m_maxLinImpulse(3.40282e38f), m_maxAngImpulse(3.40282e38f), m_maxAngle(1.8446726e19f) {}

    hkBool m_enabled;  // 02
    uint8_t pad03[0x1];
    float m_maxLinImpulse;     // 04
    float m_maxAngImpulse;     // 08
    float m_maxAngle;          // 0C
};

struct hkpStiffSpringConstraintAtom : public hkpConstraintAtom
{
    hkpStiffSpringConstraintAtom() : hkpConstraintAtom(6) {}

    uint8_t pad02[0x2];
    float m_length;            // 04
    float m_maxLength;         // 08
};

struct Atoms
{
    hkpSetLocalTranslationsConstraintAtom m_pivots;      // 00
    hkpSetupStabilizationAtom m_setupStabilization;      // 30
    hkpStiffSpringConstraintAtom m_spring;               // 40
    uint8_t pad4C[0x4];
};

struct hkpConstraintData
{
    hkpConstraintData() : m_memSizeAndRefCount(0xffff0001), m_userData(0) {}

    void* vftable;                 // 00
    uint32_t m_memSizeAndRefCount; // 08
    uint8_t pad0C[0x4];
    uint64_t m_userData;           // 10
    uint8_t pad18[0x8];
};

struct hkpStiffSpringConstraintBase : public hkpConstraintData
{
    hkpStiffSpringConstraintBase() { vftable = hkpStiffSpringConstraintData_vftable; }
};

struct LocalHkpStiffSpringConstraintData : public hkpStiffSpringConstraintBase
{
    LocalHkpStiffSpringConstraintData()
    {
        m_atoms.m_pivots.m_translationA.setZero();
        m_atoms.m_pivots.m_translationB.setZero();
        m_atoms.m_setupStabilization.m_enabled = true;
        m_atoms.m_spring.m_length = 0.0f;
        m_atoms.m_spring.m_maxLength = 0.0f;
    }

    LocalHkpStiffSpringConstraintData* hkpStiffSpringConstraintData_ctor();

    Atoms m_atoms;       // 20
};

LocalHkpStiffSpringConstraintData* LocalHkpStiffSpringConstraintData::hkpStiffSpringConstraintData_ctor()
{
    this->LocalHkpStiffSpringConstraintData::LocalHkpStiffSpringConstraintData();
    return this;
}
}   // namespace ns_hkpStiffSpringConstraintData_ctor

// @f4 0x14192d1f0  Havok/physics/constraint/data/stiffspring/hkpStiffSpringConstraintData.cpp:50
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hkpStiffSpringConstraintData_getType()
{
    return 8;
}

// @f4 0x14192d200  Havok/physics/constraint/data/stiffspring/hkpStiffSpringConstraintData.cpp:23
namespace ns_hkpStiffSpringConstraintData_getConstraintInfo {
struct hkpStiffSpringConstraintData;

struct hkpStiffSpringConstraintData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkpConstraintData_getConstraintInfoUtil(void*, int, void*);

void hkpStiffSpringConstraintData_getConstraintInfo(hkpStiffSpringConstraintData* apArg1, void* infoOut)
{
    hkpConstraintData_getConstraintInfoUtil(&apArg1->m20, 0x4c, infoOut);
}
}   // namespace ns_hkpStiffSpringConstraintData_getConstraintInfo

// @f4 0x14192d220  Havok/physics/constraint/data/stiffspring/hkpStiffSpringConstraintData.cpp:29
namespace ns_hkpStiffSpringConstraintData_getRuntimeInfo {
struct hkBool
{
    char m_bool;
};

struct RuntimeInfo
{
    int m_sizeOfExternalRuntime;
    int m_numSolverResults;
};

class hkpStiffSpringConstraintData
{
public:
    void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;
};

// src: PC_PDB_2019 0x14192d220
void hkpStiffSpringConstraintData::getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const
{
    if (wantRuntime.m_bool)
    {
        infoOut.m_numSolverResults = 1;
        infoOut.m_sizeOfExternalRuntime = 8;
    }
    else
    {
        infoOut.m_sizeOfExternalRuntime = 0;
        infoOut.m_numSolverResults = 0;
    }
}
}   // namespace ns_hkpStiffSpringConstraintData_getRuntimeInfo

// @f4 0x14192d240  Havok/physics/constraint/data/stiffspring/hkpStiffSpringConstraintData.h:43
namespace ns_hkpStiffSpringConstraintData_Atoms_ctor {
struct Atoms;

struct Atoms
{
    unsigned short m_pivots_m_type; // +0x0
    uint8_t pad2[0x2e];
    unsigned short m_setupStabilization_m_type; // +0x30
    unsigned char m_setupStabilization_m_enabled; // +0x32
    uint8_t pad33[0x1];
    int m_setupStabilization_m_maxLinImpulse; // +0x34
    int m_setupStabilization_m_maxAngImpulse; // +0x38
    int m_setupStabilization_m_maxAngle; // +0x3c
    unsigned short m_spring_m_type; // +0x40
};


Atoms* hkpStiffSpringConstraintData_Atoms_ctor(Atoms* apArg1)
{
    apArg1->m_pivots_m_type = 3;
    apArg1->m_setupStabilization_m_type = 0x17;
    (&apArg1->m_setupStabilization_m_enabled)[0] = 0;
    apArg1->m_setupStabilization_m_maxLinImpulse = 0x7f7fffee;
    apArg1->m_setupStabilization_m_maxAngImpulse = 0x7f7fffee;
    apArg1->m_setupStabilization_m_maxAngle = 0x5f7ffff0;
    (&apArg1->m_spring_m_type)[0] = 6;
    return apArg1;
}
}   // namespace ns_hkpStiffSpringConstraintData_Atoms_ctor

// @f4 0x14192d280  Havok/physics/constraint/atom/hkpConstraintAtom.h:538
namespace ns_hkpSetLocalTranslationsConstraintAtom_ctor {
struct hkpSetLocalTranslationsConstraintAtom;

struct hkpSetLocalTranslationsConstraintAtom
{
    unsigned short m_type; // +0x0
};


hkpSetLocalTranslationsConstraintAtom* hkpSetLocalTranslationsConstraintAtom_ctor(hkpSetLocalTranslationsConstraintAtom* apArg1)
{
    apArg1->m_type = 3;
    return apArg1;
}
}   // namespace ns_hkpSetLocalTranslationsConstraintAtom_ctor

// @f4 0x14192d290  Havok/physics/constraint/atom/hkpConstraintAtom.h:486
namespace ns_hkpStiffSpringConstraintAtom_ctor {
struct hkpStiffSpringConstraintAtom;

struct hkpStiffSpringConstraintAtom
{
    unsigned short m_type; // +0x0
};


hkpStiffSpringConstraintAtom* hkpStiffSpringConstraintAtom_ctor(hkpStiffSpringConstraintAtom* apArg1)
{
    apArg1->m_type = 6;
    return apArg1;
}
}   // namespace ns_hkpStiffSpringConstraintAtom_ctor

// @f4 0x14192d2a0
namespace ns_hkpStiffSpringConstraintData_dtor {
struct hkpStiffSpringConstraintData;

struct hkpStiffSpringConstraintData
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpStiffSpringConstraintData_dtor(hkpStiffSpringConstraintData* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpStiffSpringConstraintData_dtor

// @f4 0x14192d2b0  Havok/physics/constraint/data/stiffspring/hkpStiffSpringConstraintData.h:60
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpStiffSpringConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14192d300
namespace ns_hkpStiffSpringConstraintData_scalar_deleting_dtor {
// hkpStiffSpringConstraintData::`scalar deleting destructor'  // src: PC_PDB_2019 0x14192d300

extern const unsigned char hkBaseObject_vftable[];  // hkBaseObject::`vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);


// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

// hkpStiffSpringConstraintData base layout  // src: PDB 1.10.155
struct hkpStiffSpringConstraintData
{
    const unsigned char* vftable;           // +0x00
    char pad[2];                            // +0x08
    unsigned short m_memSizeAndFlags;       // +0x0a (high word of the dword at 0x8)
};

// Restores the base vtable, then frees the object's storage when the flags ask for it.
hkpStiffSpringConstraintData* hkpStiffSpringConstraintData_scalar_deleting_dtor(hkpStiffSpringConstraintData* self, char flags)
{
    self->vftable = hkBaseObject_vftable;
    if ((flags & 1) != 0)
    {
        unsigned int size = 0x70;
        if (self->m_memSizeAndFlags != (unsigned short)0xffff)
            size = self->m_memSizeAndFlags;

        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace ns_hkpStiffSpringConstraintData_scalar_deleting_dtor
