// Functions of gamebryo/corelibs/niparticle/NiPSysDragFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "fields/NiPSysDragFieldModifier.h"
#include "types/NiStream.h"
#include "types/NiRTTI.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"

// @f4 0x141c6e0a0  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:219
namespace ns_NiPSysDragFieldModifier_CreateClone {
// NiPSysDragFieldModifier::CreateClone (vtable slot 26): makes a new
// modifier on the game heap (memory context 0x3E), copies the base members,
// then copies the use-direction flag and the direction.

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysFieldModifier_ctor(void* self);
void NiPSysFieldModifier_CopyMembers(void* self, void* clone, void* cloning);


extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern const NiPoint3 NiPoint3_ZERO;  // default direction
extern void* NiPSysDragFieldModifier_vftable;  // NiPSysDragFieldModifier vtable


struct ContextSave_NiPSysDragFieldModifier_CreateClone
{
	explicit ContextSave_NiPSysDragFieldModifier_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct NiPSysDragFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	bool useDirection;                // +0x50
	NiPoint3 direction;   // +0x54
};

NiObject* NiPSysDragFieldModifier_CreateClone(NiPSysDragFieldModifier* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysDragFieldModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysDragFieldModifier), 0, false);
	NiPSysDragFieldModifier* clone;
	if (memory) {
		NiPSysFieldModifier_ctor(memory);
		clone = (NiPSysDragFieldModifier*)memory;
		clone->useDirection = false;
		clone->vtbl = &NiPSysDragFieldModifier_vftable;
		clone->direction.x = NiPoint3_ZERO.x;
		clone->direction.y = NiPoint3_ZERO.y;
		clone->direction.z = NiPoint3_ZERO.z;
	} else
		clone = 0;
	NiPSysFieldModifier_CopyMembers(self, clone, &kCloning);
	clone->useDirection = self->useDirection;
	clone->direction = self->direction;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysDragFieldModifier_CreateClone

// @f4 0x141c6e1b0  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:223
namespace ns_NiPSysDragFieldModifier_CopyMembers {
struct NiPSysDragFieldModifier;
struct Arg1;

struct NiPSysDragFieldModifier
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x3];
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x3];
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

void NiPSysFieldModifier_CopyMembers();

void NiPSysDragFieldModifier::CopyMembers(Arg1* pkDest)
{
	NiPSysFieldModifier_CopyMembers();
	pkDest->u50 = (unsigned char)u50;
	pkDest->u54 = u54;
	pkDest->u58 = u58;
	unsigned int u5c2 = u5c;
	pkDest->u5c = u5c2;
}
}   // namespace ns_NiPSysDragFieldModifier_CopyMembers

// @f4 0x141c6e1f0  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:261
namespace ns_NiPSysDragFieldModifier_LoadBinary {
// NiPSysDragFieldModifier::LoadBinary (vtable slot 27): loads the base
// field-modifier data, the use-direction flag and the direction.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);
struct NiPSysDragFieldModifier
{
	char pad00[0x50];
	bool useDirection;   // +0x50
	char pad51[3];
	NiPoint3 direction;  // +0x54
};

void NiPSysFieldModifier_LoadBinary(NiPSysDragFieldModifier* self, NiStream* stream);

void NiPSysDragFieldModifier_LoadBinary(NiPSysDragFieldModifier* self, NiStream& kStream)
{
	NiPSysFieldModifier_LoadBinary(self, &kStream);
	char value;
	StreamRead(&kStream, &value, 1);
	self->useDirection = value != 0;
	NiPoint3_LoadBinary(&self->direction, &kStream);
}
}   // namespace ns_NiPSysDragFieldModifier_LoadBinary

// @f4 0x141c6e260  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:274
// src: PC_PDB_2019 0x141c6e260

// src: PC_PDB_2019 0x141c80410
class NiPSysFieldModifier
{
public:
    virtual void LinkObject(NiStream& kStream);
};

class NiPSysDragFieldModifier : public NiPSysFieldModifier
{
public:
    virtual void LinkObject(NiStream& kStream) override;
};

// src: PC_PDB_2019 0x141c6e260
void NiPSysDragFieldModifier::LinkObject(NiStream& kStream)
{
    NiPSysFieldModifier::LinkObject(kStream);
}

// @f4 0x141c6e270  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:279
void NiPSysFieldModifier_RegisterStreamables();

void NiPSysDragFieldModifier_RegisterStreamables(void)
{
    NiPSysFieldModifier_RegisterStreamables();
    return;
}

// @f4 0x141c6e280  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:284
namespace ns_NiPSysDragFieldModifier_SaveBinary {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
void NiPSysFieldModifier_SaveBinary();
void NiPoint3_SaveBinary(uint64_t, uint64_t);

void NiPSysDragFieldModifier_SaveBinary(int64_t self,int64_t kStream)

{

  int64_t *value1;

  int64_t value2;

  uint8_t auStackX_8 [8];

  NiPSysFieldModifier_SaveBinary();

  auStackX_8[0] = *(uint8_t *)&((fields::NiPSysDragFieldModifier *)self)->m_bUseDirection;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  NiPoint3_SaveBinary((uint64_t)(self + 0x54),(uint64_t)(kStream));

  return;

}
}   // namespace ns_NiPSysDragFieldModifier_SaveBinary

// @f4 0x141c6e360  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:258
namespace ns_NiPSysDragFieldModifier_CreateObject {
struct SavedState
{
    unsigned int value;
};

struct Object
{
    const void* vtable;      // 0x00
    uint8_t unk08[0x48];
    uint8_t unk50;
    uint8_t unk51[3];
    float unk54;
    float unk58;
    float unk5c;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern const char NiPSysDragFieldModifier_vftable;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern __declspec(thread) unsigned int etMemContextS;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
void NiPSysFieldModifier_ctor(Object* object);

Object* NiPSysDragFieldModifier_CreateObject()
{
    SavedState saved;
    saved.value = etMemContextS;
    etMemContextS = 0x3e;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Object* object = (Object*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
    if (object)
    {
        NiPSysFieldModifier_ctor(object);
        object->unk50 = 0;
        object->vtable = &NiPSysDragFieldModifier_vftable;
        object->unk54 = NiPoint3_ZERO;
        object->unk58 = NiPoint3_ZERO_y;
        object->unk5c = NiPoint3_ZERO_z;
    }
    etMemContextS = saved.value;
    return object;
}
}   // namespace ns_NiPSysDragFieldModifier_CreateObject

// @f4 0x141c6e430  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:30
uint64_t NiPSysFieldModifier_ctor_char(float, uint64_t, uint64_t, uint64_t, float, uint8_t, float);

extern unsigned char NiPSysDragFieldModifier_vftable[];

uint64_t NiPSysDragFieldModifier_ctor_char(uint64_t self, uint64_t pcName, uint64_t pkFieldObj, uint64_t fMagnitude, float fAttenuation, uint64_t bUseMaxDistance, float fMaxDistance, uint64_t bUseDirection, uint64_t kDirection)
{
    NiPSysFieldModifier_ctor_char(fAttenuation, pcName, pkFieldObj, fMagnitude, fAttenuation, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(bUseMaxDistance))), fMaxDistance);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiPSysDragFieldModifier_vftable);
    *reinterpret_cast<uint8_t*>(self + 0x50) = static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(bUseDirection)));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(kDirection);
    *reinterpret_cast<uint32_t*>(self + 0x54) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(kDirection + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0x58) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(kDirection + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x5c) = value8;
    return self;
}

// @f4 0x141c6e960  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:231
namespace ns_NiPSysDragFieldModifier_ProcessClone {
// NiPSysDragFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysDragFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysDragFieldModifier_ProcessClone(NiPSysDragFieldModifier* self, NiCloningProcess& kCloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, &kCloning);
    NiObject* clone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, clone);
    NiPSysDragFieldModifier* dest = (NiPSysDragFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = kCloning.cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysDragFieldModifier_ProcessClone

// @f4 0x141c6ea70  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:35
namespace ns_NiPSysDragFieldModifier_ctor {
extern const void* const NiPSysDragFieldModifier_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct FieldModifier
{
    const void* dispatch;
    uint8_t modifierState[0x28];
    void* fieldName;
    void* fieldObject;
    bool useMaximumDistance;
    float magnitude;
    float attenuation;
    float maximumDistance;
};

void NiPSysFieldModifier_ctor(FieldModifier* modifier);

struct NiPSysDragFieldModifier : FieldModifier
{
    bool m_bUseDirection;
    float m_kDirection_x;
    float m_kDirection_y;
    float m_kDirection_z;

    NiPSysDragFieldModifier* NiPSysDragFieldModifier_ctor();
};

NiPSysDragFieldModifier* NiPSysDragFieldModifier::NiPSysDragFieldModifier_ctor()
{
    NiPSysFieldModifier_ctor(this);
    m_bUseDirection = false;
    dispatch = NiPSysDragFieldModifier_vftable;
    m_kDirection_x = NiPoint3_ZERO;
    m_kDirection_y = NiPoint3_ZERO_y;
    m_kDirection_z = NiPoint3_ZERO_z;
    return this;
}
}   // namespace ns_NiPSysDragFieldModifier_ctor

// @f4 0x141c6ead0  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:141
namespace ns_NiPSysDragFieldModifier_UpdateNoAttenuationNoDirNoDist {
// The unit scalar used by the clamp.  src: reasoned name
extern "C" const float real_3f800000;

// The fill vector used when the weight reaches one.  src: reasoned name
extern "C" const float NiPoint3_ZERO;
extern "C" const float NiPoint3_ZERO_y;
extern "C" const float NiPoint3_ZERO_z;

// A three-component vector.  src: reasoned name
struct Vec3 {
    float x;
    float y;
    float z;
};

// Scales the vector.  src: reasoned name
inline Vec3 operator*(const Vec3& value, float scale)
{
    Vec3 result;
    result.x = value.x * scale;
    result.y = value.y * scale;
    result.z = value.z * scale;
    return result;
}

// One particle: its position at 0, and the time offset at 0x14.
// src: reasoned name
struct Particle {
    Vec3 position;  // 0x00
    float pad0c;    // 0x0c
    float pad10;    // 0x10
    float offset;   // 0x14
    float pad18;    // 0x18
    float pad1c;    // 0x1c
};

// The particle array: a 16-bit count at 0x14 and the data pointer at 0x90.
// src: reasoned name
struct ParticleArray {
    uint8_t pad00[0x14];
    uint16_t count;        // 0x14
    uint8_t pad16[0x90 - 0x16];
    Particle* particles;   // 0x90
};

// The effect that scales the particle positions.  src: reasoned name
struct Effect {
    uint8_t pad00[0x38];
    float scale;   // 0x38
};

// Fades the particle positions towards the array origin.
// src: reasoned name
void Effect_FadeParticles(Effect* self, float fTime, ParticleArray* pkData)
{
    uint16_t i = 0;
    if (i >= pkData->count)
        return;

    const float limit = real_3f800000;

    do {
        Particle* particle = &pkData->particles[i];

        float weight = fTime - particle->offset;
        if (!(weight >= 0.0f))
            weight = 0.0f;
        weight = weight * self->scale;

        if (!(weight >= limit)) {
            float scale = limit - weight;
            particle->position = particle->position * scale;
        } else {
            particle->position.x = NiPoint3_ZERO;
            particle->position.y = NiPoint3_ZERO_y;
            particle->position.z = NiPoint3_ZERO_z;
        }

        ++i;
    } while (i < pkData->count);
}
}   // namespace ns_NiPSysDragFieldModifier_UpdateNoAttenuationNoDirNoDist

// @f4 0x141c6eec0  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:258
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysDragFieldModifier_CreateObject();

void CreateNS_NiPSysDragFieldModifier_Create(void)
{
    NiPSysDragFieldModifier_CreateObject();
    return;
}

// @f4 0x141c6eee0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysDragFieldModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141c6ef40  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.h:28
namespace ns_NiPSysDragFieldModifier_GetRTTI {
extern const NiRTTI NiPSysDragFieldModifier_ms_RTTI;

class NiPSysDragFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysDragFieldModifier::GetRTTI() const
{
    return &NiPSysDragFieldModifier_ms_RTTI;
}
}   // namespace ns_NiPSysDragFieldModifier_GetRTTI

// @f4 0x142af31b0  gamebryo/corelibs/niparticle/NiPSysDragFieldModifier.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysDragFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysDragFieldModifier type by name.  src: STRING "NiPSysDragFieldModifier"
void init_NiPSysDragFieldModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysDragFieldModifier_ms_RTTI, "NiPSysDragFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
