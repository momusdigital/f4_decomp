// Functions of bsaudio/BSNullImplAudioListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>
#include "shared/ConstructedObject.h"

// @f4 0x141af5010  bsaudio/BSNullImplAudioListener.cpp:17
// Base constructor of the object.
void BSAudioListener_ctor(ConstructedObject* object);

extern const char BSNullImplAudioListener_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSNullImplAudioListener_ctor(ConstructedObject* object)
{
    BSAudioListener_ctor(object);
    object->vtable = &BSNullImplAudioListener_vftable;
    return object;
}

// @f4 0x141af5040  bsaudio/BSNullImplAudioListener.cpp:21
// src: REASONED copies the observed fields in order.
void CopyDword0To8And4ToCAnd8To10(uint32_t* dest, const uint32_t* src) {
    dest[2] = src[0];
    dest[3] = src[1];
    dest[4] = src[2];
}

// @f4 0x141af5060  bsaudio/BSNullImplAudioListener.cpp:27
// A three-component audio vector, stored as 32-bit components.
struct AudioVec3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

// The state a null audio listener keeps for one emitter.
struct NullListenerState {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t posX;
    uint32_t posY;
    uint32_t posZ;
    uint32_t dirX;
    uint32_t dirY;
    uint32_t dirZ;
};

void BSNullImplAudioListener_SetOrientation(NullListenerState* self, const AudioVec3* position, const AudioVec3* direction)
{
    self->dirX = direction->x;
    self->dirY = direction->y;
    self->dirZ = direction->z;
    self->posX = position->x;
    self->posY = position->y;
    self->posZ = position->z;
}

// @f4 0x141af5090  bsaudio/BSAudioListener.h:48
namespace ns_BSAudioListener_ctor {
extern float NiPoint3_UNIT_X;
extern float NiPoint3_UNIT_X_y;
extern float NiPoint3_UNIT_X_z;
extern float NiPoint3_UNIT_Z;
extern float NiPoint3_UNIT_Z_y;
extern float NiPoint3_UNIT_Z_z;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener();
    virtual ~BSAudioListener();

    Field<float> unk08;   // 08
    Field<float> unk0c;   // 0c
    Field<float> unk10;   // 10
    Field<float> unk14;   // 14
    Field<float> unk18;   // 18
    Field<float> unk1c;   // 1c
    Field<float> unk20;   // 20
    Field<float> unk24;   // 24
    Field<float> unk28;   // 28
    Field<float> unk2c;   // 2c
    Field<float> unk30;   // 30
    Field<float> unk34;   // 34
    Field<uint64_t> unk38;   // 38
    Field<uint32_t> unk40;   // 40
};

BSAudioListener::BSAudioListener() : unk08(NiPoint3_ZERO), unk0c(NiPoint3_ZERO_y), unk10(NiPoint3_ZERO_z), unk14(NiPoint3_UNIT_X), unk18(NiPoint3_UNIT_X_y), unk1c(NiPoint3_UNIT_X_z), unk20(NiPoint3_UNIT_Z), unk24(NiPoint3_UNIT_Z_y), unk28(NiPoint3_UNIT_Z_z), unk2c(NiPoint3_ZERO), unk30(NiPoint3_ZERO_y), unk34(NiPoint3_ZERO_z), unk38(0), unk40(0)
{
}
}   // namespace ns_BSAudioListener_ctor

// @f4 0x141af5150  bsaudio/BSAudioListener.h:51
namespace ns_BSAudioListener_dtor {
// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener() {}
    virtual ~BSAudioListener();

    void BSAudioListener_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSAudioListener::BSAudioListener_dtor()
{
    this->BSAudioListener::BSAudioListener();
}
}   // namespace ns_BSAudioListener_dtor

// @f4 0x141af5160
namespace ns_BSNullImplAudioListener_dtor {
// src: RTTI
class BSAudioListener
{
public:
    BSAudioListener() {}
    virtual ~BSAudioListener();

    void BSNullImplAudioListener_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSAudioListener::BSNullImplAudioListener_dtor()
{
    this->BSAudioListener::BSAudioListener();
}
}   // namespace ns_BSNullImplAudioListener_dtor

// @f4 0x141af5170
namespace ns_BSAudioListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (slot 0 of BSAudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAudioListener* object, unsigned int flags)
{
    object->BSAudioListener::~BSAudioListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSAudioListener_scalar_deleting_dtor

// @f4 0x141af51c0
namespace ns_BSNullImplAudioListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSAudioListener@@)
class BSAudioListener {
public:
    virtual ~BSAudioListener() {}
};

// src: RTTI (.?AVBSNullImplAudioListener@@)
class BSNullImplAudioListener : public BSAudioListener {
public:
    virtual ~BSNullImplAudioListener() {}
};

// src: RTTI (slot 0 of BSNullImplAudioListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSNullImplAudioListener* object, unsigned int flags)
{
    object->BSNullImplAudioListener::~BSNullImplAudioListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSNullImplAudioListener_scalar_deleting_dtor
