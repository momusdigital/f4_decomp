// Functions of gamebryo/corelibs/nicollision/NiCapsuleBV in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include "shared/NiBoundingVolume.h"
#include "types/NiCapsule.h"

// @f4 0x141beca40  gamebryo/corelibs/nicollision/NiCapsuleBV.cpp:549
namespace ns_NiCapsuleBV_CreateFromStream {
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

// A heap-allocated 64-byte object built from two scalars and two points, then initialised with its owner.
class NiBoundingVolume
{
public:
    virtual void Init(void* owner);
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned);
NiBoundingVolume* NiCapsuleBV_ctor_float(void* memory, float scaleA, float scaleB, const NiPoint3& offset, const NiPoint3& direction);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern NiPoint3 NiPoint3_UNIT_X;
extern NiPoint3 NiPoint3_ZERO;

// src: reasoned name (allocates and constructs the object with unit scales, then initialises it with the owner)
NiBoundingVolume* NiCapsuleBV_CreateFromStream(void* stream)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false);
    NiBoundingVolume* object;
    if (memory) {
        NiPoint3 direction = NiPoint3_UNIT_X;
        NiPoint3 offset = NiPoint3_ZERO;
        object = NiCapsuleBV_ctor_float(memory, 1.0f, 1.0f, offset, direction);
    } else {
        object = nullptr;
    }
    object->Init(stream);
    return object;
}
}   // namespace ns_NiCapsuleBV_CreateFromStream

// @f4 0x141becb20  gamebryo/corelibs/nicollision/NiCapsuleBV.cpp:557
namespace ns_NiCapsuleBV_LoadBinary {
uint64_t NiBoundingVolume_LoadBinary();
uint64_t NiPoint3_LoadBinary(uint64_t, uint64_t);
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
uint64_t NiCapsuleBV_CalculateCapsule(uint64_t);

uint64_t NiCapsuleBV_LoadBinary(uint64_t self, uint64_t stream)
{
    NiBoundingVolume_LoadBinary();
    NiPoint3_LoadBinary(self + 0x8, stream);
    NiPoint3_LoadBinary(self + 0x14, stream);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(stream + 0x398);
    const uint64_t callResult4 = reinterpret_cast<NiBinaryStream*>(value4)->DoRead(self + 0x20, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult4);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(stream + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_67*>(value8)->DoRead(self + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value8 + 0x8) = (*reinterpret_cast<const uint64_t*>(value8 + 0x8) + callResult5);
    return NiCapsuleBV_CalculateCapsule(self);
}
}   // namespace ns_NiCapsuleBV_LoadBinary

// @f4 0x141becbb0  gamebryo/corelibs/nicollision/NiCapsuleBV.cpp:568
namespace ns_NiCapsuleBV_SaveBinary {
// The binary stream a save writes through.  src: reasoned name
struct SaveStream;

struct SaveStreamVtbl {
    void* pUnk00[6];  // 0x00
    size_t (*Write)(SaveStream* apStream, const void* apData, uint32_t aSize);  // 0x30
};

struct SaveStream {
    SaveStreamVtbl* vtbl;  // 0x00
    size_t position;       // 0x08
};

// The writer handed to a save.  src: reasoned name
struct SaveWriter {
    unsigned char unknown00[0x3a0];
    SaveStream* stream;  // +0x3a0
};

// A capsule bounding volume and its base class.  src: RTTI (NiCapsuleBV)
struct NiCapsuleBV {
    unsigned char unknown00[0x08];
    float vector1[3];    // +0x08
    float vector2[3];    // +0x14
    uint32_t value20;    // +0x20
    unsigned char pad24[0x18];
    uint32_t value3c;    // +0x3c
};

extern "C" void NiBoundingVolume_SaveBinary(NiCapsuleBV* apSelf, SaveWriter* apWriter);
extern "C" void NiPoint3_SaveBinary(float* apVector, SaveWriter* apWriter);

inline void SaveWriter_Write(SaveWriter* apWriter, const void* apData, uint32_t aSize)
{
    SaveStream* stream = apWriter->stream;
    stream->position += stream->vtbl->Write(stream, apData, aSize);
}

// Saves the capsule: the base record, the two capsule vectors and two scalars.
// src: reasoned name
void NiCapsuleBV_Save(NiCapsuleBV* self, SaveWriter* stream)
{
    NiBoundingVolume_SaveBinary(self, stream);
    NiPoint3_SaveBinary(self->vector1, stream);
    NiPoint3_SaveBinary(self->vector2, stream);
    SaveWriter_Write(stream, &self->value20, 4);
    SaveWriter_Write(stream, &self->value3c, 4);
}
}   // namespace ns_NiCapsuleBV_SaveBinary

// @f4 0x141becd00  gamebryo/corelibs/nicollision/NiCapsuleBV.cpp:79
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiCapsuleBV_UpdateWorldData {
#define NIPOINT3_SPECIAL_MEMBERS

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

static inline NiPoint3 operator*(const NiPoint3& kPt, const NiMatrix3& kMat) {
    return NiPoint3(
        kMat.m_pEntry[0][0] * kPt.x + kMat.m_pEntry[1][0] * kPt.y + kMat.m_pEntry[2][0] * kPt.z,
        kMat.m_pEntry[0][1] * kPt.x + kMat.m_pEntry[1][1] * kPt.y + kMat.m_pEntry[2][1] * kPt.z,
        kMat.m_pEntry[0][2] * kPt.x + kMat.m_pEntry[1][2] * kPt.y + kMat.m_pEntry[2][2] * kPt.z);
}

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


class NiCapsuleBV : public NiBoundingVolume {
public:
    // src: PC_PDB_2019 0x141becd00
    virtual void UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld);

protected:
    void CalculateCapsule();

public:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;
};

// src: PC_PDB_2019 0x141becd00
void NiCapsuleBV::UpdateWorldData(const NiBoundingVolume& kModelABV, const NiTransform& kWorld) {
    const NiCapsuleBV* pkModel = static_cast<const NiCapsuleBV*>(&kModelABV);

    const NiPoint3& kModelAxis = pkModel->m_kAxis;

    NiPoint3 kCenter = pkModel->m_kCenter * kWorld.m_Rotate;
    m_kCenter.x = kCenter.x;
    m_kCenter.y = kCenter.y;
    m_kCenter.z = kCenter.z;
    float fScale = kWorld.m_fScale;
    kCenter.x *= fScale;
    kCenter.y *= fScale;
    kCenter.z *= fScale;
    m_kCenter.x = kCenter.x;
    m_kCenter.y = kCenter.y;
    m_kCenter.z = kCenter.z;
    m_kCenter.x = kCenter.x + kWorld.m_Translate.x;
    m_kCenter.y = kCenter.y + kWorld.m_Translate.y;
    m_kCenter.z = kCenter.z + kWorld.m_Translate.z;

    m_kAxis = kModelAxis * kWorld.m_Rotate;

    m_fExtent = pkModel->m_fExtent * kWorld.m_fScale;
    m_kCapsule.m_fRadius = pkModel->m_kCapsule.m_fRadius * kWorld.m_fScale;

    CalculateCapsule();
}
}   // namespace ns_NiCapsuleBV_UpdateWorldData
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141bece80  gamebryo/corelibs/nicollision/NiCapsuleBV.cpp:55
namespace ns_NiCapsuleBV_Copy {
struct Arg1;
struct NiCapsuleBV;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	char pad24[0x18];
	unsigned int u3c;
};

struct NiCapsuleBV
{
	char pad00[0x8];
	unsigned int m_kCenter_x;
	unsigned int m_kCenter_y;
	unsigned int m_kCenter_z;
	unsigned int m_kAxis_x;
	unsigned int m_kAxis_y;
	unsigned int m_kAxis_z;
	unsigned int m_fExtent;
	char pad24[0x18];
	unsigned int m_kCapsule_m_fRadius;
};

void NiCapsuleBV_CalculateCapsule();

void NiCapsuleBV_Copy(NiCapsuleBV* apThis, Arg1* kABV)
{
	apThis->m_kCenter_x = kABV->u8;
	apThis->m_kCenter_y = kABV->uc;
	apThis->m_kCenter_z = kABV->u10;
	apThis->m_kAxis_x = kABV->u14;
	apThis->m_kAxis_y = kABV->u18;
	apThis->m_kAxis_z = kABV->u1c;
	apThis->m_fExtent = kABV->u20;
	apThis->m_kCapsule_m_fRadius = kABV->u3c;
	NiCapsuleBV_CalculateCapsule();
}
}   // namespace ns_NiCapsuleBV_Copy

// @f4 0x141becec0  gamebryo/corelibs/nicollision/NiCapsuleBV.cpp:538
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiCapsuleBV_ctor(void*, void*);

void NiCapsuleBV_Clone(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 64, 0, 0);
    if (result != 0) {
        NiCapsuleBV_ctor(result, object);
    }
}

// @f4 0x141becf20  gamebryo/corelibs/nicollision/NiCapsuleBV.cpp:67
namespace ns_NiCapsuleBV_operator_eq {
// Two bounding volumes are the same when the other is also a capsule volume and its capsule equals this one's.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; the volume types and fields as the NIF format names them
// (NifTools nif.xml: BoundVolumeType, BoundingVolume), virtual slots no allowed source names by their offset.
class NiCapsule
{
public:
    bool NiCapsule_operator_eq(const NiCapsule& other) const;   // compares the two capsulees
};

// src: RTTI (NiBoundingVolume)
class NiBoundingVolume
{
public:
    enum
    {
        kBoxBV = 1,
        kCapsuleBV = 2
    };

    virtual ~NiBoundingVolume();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual int unknownVirtual018() const;   // the volume's type
};

// src: RTTI (NiCapsuleBV)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    bool NiCapsuleBV_operator_eq(const NiBoundingVolume& volume) const;

    unsigned char unknown008[0x1C];
    NiCapsule capsule;
};

bool NiCapsuleBV::NiCapsuleBV_operator_eq(const NiBoundingVolume& kABV) const
{
    return kABV.unknownVirtual018() == kCapsuleBV && static_cast<const NiCapsuleBV&>(kABV).capsule.NiCapsule_operator_eq(capsule);
}
}   // namespace ns_NiCapsuleBV_operator_eq

// @f4 0x141becf70  gamebryo/corelibs/nicollision/NiCapsuleBV.cpp:73
class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual bool Slot09();
};

// src: reasoned; the negation of vtable slot 9. Name unknown.
bool NiCapsuleBV_operator_ne(Object* object)
{
    return !object->Slot09();
}

// @f4 0x141bedfa0  gamebryo/corelibs/nicollision/NiCapsuleBV.inl:23
namespace ns_NiCapsuleBV_ctor {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct LocalPt
{
    LocalPt() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
    float x, y, z;
};

class NiCapsuleBV
{
public:
    NiCapsuleBV(const NiCapsuleBV& other);
    virtual ~NiCapsuleBV();
    void CalculateCapsule();

    uint32_t f08, f0c, f10, f14, f18, f1c, f20;
    LocalPt a;
    LocalPt b;
    uint32_t m_kCapsule_m_fRadius;
};


NiCapsuleBV::NiCapsuleBV(const NiCapsuleBV& kABV)
{
    m_kCapsule_m_fRadius = 0;
    f08 = kABV.f08;
    f0c = kABV.f0c;
    f10 = kABV.f10;
    f14 = kABV.f14;
    f18 = kABV.f18;
    f1c = kABV.f1c;
    f20 = kABV.f20;
    m_kCapsule_m_fRadius = kABV.m_kCapsule_m_fRadius;
    this->CalculateCapsule();
}
}   // namespace ns_NiCapsuleBV_ctor

// @f4 0x141bee290
namespace ns_NiCapsuleBV_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (NiBoundingVolume, vtable slot 0 is its scalar deleting destructor)
class NiBoundingVolume
{
public:
	virtual ~NiBoundingVolume() {}

	void* NiCapsuleBV_scalar_deleting_dtor(unsigned int flags);
};

void* NiBoundingVolume::NiCapsuleBV_scalar_deleting_dtor(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiCapsuleBV_scalar_deleting_dtor

// @f4 0x141bee2e0  gamebryo/corelibs/nicollision/NiCapsuleBV.inl:97
namespace ns_NiCapsuleBV_CalculateCapsule {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator+=(const NiPoint3& arPt)
    {
        x += arPt.x;
        y += arPt.y;
        z += arPt.z;
        return *this;
    }

    NiPoint3& operator*=(float afScalar)
    {
        x *= afScalar;
        y *= afScalar;
        z *= afScalar;
        return *this;
    }
};

struct NiSegment {
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};

struct NiCapsule {
    NiSegment m_kSegment;
    float m_fRadius;
};

class NiCapsuleBV : public NiBoundingVolume {
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;

protected:
    void CalculateCapsule();
};

// src: PC_PDB_2019 0x141bee2e0
void NiCapsuleBV::CalculateCapsule()
{
    NiPoint3* pOrigin = &m_kCapsule.m_kSegment.m_kOrigin;
    *pOrigin = m_kAxis;
    *pOrigin *= (m_kCapsule.m_fRadius - m_fExtent);
    *pOrigin += m_kCenter;

    NiPoint3* pDir = &m_kCapsule.m_kSegment.m_kDirection;
    *pDir = m_kAxis;
    *pDir *= (m_fExtent - m_kCapsule.m_fRadius) * 2.0f;
}
}   // namespace ns_NiCapsuleBV_CalculateCapsule

// @f4 0x141bee390  gamebryo/corelibs/nicollision/NiCapsuleBV.inl:28
namespace ns_NiCapsuleBV_Create {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: Gamebryo (NiPoint3, copied float by float)
struct CapsulePoint3 {
    float x;
    float y;
    float z;

    CapsulePoint3(const CapsulePoint3& other) throw() : x(other.x), y(other.y), z(other.z) {}
};

class NiCapsuleBV;
class NiCapsuleBVView;
extern CapsulePoint3 NiPoint3_ZERO;   // NiPoint3::ZERO
extern CapsulePoint3 NiPoint3_UNIT_X;   // the default axis
extern float real_3f800000;           // 1.0
NiCapsuleBV* NiCapsuleBV_ctor_float(void* memory, float radius, float extent, CapsulePoint3 center, CapsulePoint3 axis);  // the constructor; returns it

// src: RTTI (slot 6 of NiCapsuleBV's vtable) and Gamebryo (Create): a new unit capsule on the engine heap (radius
// and extent 1, centered at the origin on the default axis).
NiCapsuleBV* Create(NiCapsuleBVView* volume)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (memory) {
        return NiCapsuleBV_ctor_float(memory, real_3f800000, real_3f800000, NiPoint3_ZERO, NiPoint3_UNIT_X);
    }
    return 0;
}
}   // namespace ns_NiCapsuleBV_Create

// @f4 0x141bee4b0  gamebryo/corelibs/nicollision/NiCapsuleBV.inl:17
class NiCapsuleBV;

unsigned int NiCapsuleBV_Type(const NiCapsuleBV*)
{
    return 2u;
}
