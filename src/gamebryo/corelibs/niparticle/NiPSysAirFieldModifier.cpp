// Functions of gamebryo/corelibs/niparticle/NiPSysAirFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <new>
#include "fields/NiPSysAirFieldModifier.h"
#include "types/NiRTTI.h"
#include "types/NiCloningProcess.h"

// @f4 0x141c68230  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:310
namespace ns_NiPSysAirFieldModifier_CreateClone {
// NiPSysAirFieldModifier::CreateClone (vtable slot 26): makes a new modifier
// on the game heap (memory context 0x3E), copies the base field-modifier
// members, then sets the clone's direction from the original's.

extern __declspec(thread) uint32_t etMemContextS;



struct NiPSysAirFieldModifier
{
	void* vtbl;
	char pad08[0x58];
	NiPoint3 direction;  // +0x60
	char pad6C[0x1C];
};

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysAirFieldModifier* NiPSysAirFieldModifier_ctor(void* memory);
void NiPSysFieldModifier_CopyMembers(void* self, void* clone, void* cloning);
void NiPSysAirFieldModifier_SetDirection(NiPSysAirFieldModifier* self, const NiPoint3* direction);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_NiPSysAirFieldModifier_CreateClone
{
	explicit ContextSave_NiPSysAirFieldModifier_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysAirFieldModifier_CreateClone(NiPSysAirFieldModifier* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysAirFieldModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysAirFieldModifier), 0, false);
	NiPSysAirFieldModifier* clone;
	if (memory)
		clone = NiPSysAirFieldModifier_ctor(memory);
	else
		clone = 0;
	NiPSysFieldModifier_CopyMembers(self, clone, &kCloning);
	NiPSysAirFieldModifier_SetDirection(clone, &self->direction);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysAirFieldModifier_CreateClone

// @f4 0x141c68300  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:314
struct NiPSysAirFieldModifier;


struct NiPSysAirFieldModifier
{
	char pad00[0x60];
	NiPoint3 m_kDirection;
    void CopyMembers(unsigned __int64 auiArg1);
};

void NiPSysFieldModifier_CopyMembers();
void NiPSysAirFieldModifier_SetDirection(unsigned __int64, void*);

void NiPSysAirFieldModifier::CopyMembers(unsigned __int64 auiArg1)
{
	NiPSysFieldModifier_CopyMembers();
	NiPSysAirFieldModifier_SetDirection(auiArg1, &m_kDirection);
}

// @f4 0x141c68340  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:351
namespace ns_NiPSysAirFieldModifier_LoadBinary {
// NiPSysAirFieldModifier::LoadBinary (vtable slot 27): loads the base field
// modifier data and the direction (then sets it), air friction, inherit
// velocity, three flags and the spread.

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
struct NiPSysAirFieldModifier
{
	char pad00[0x60];
	NiPoint3 direction;          // +0x60
	char pad6C[0x78 - 0x6C];
	float airFriction;           // +0x78
	float inheritVelocity;       // +0x7C
	bool inheritRotation;        // +0x80
	bool componentOnly;          // +0x81
	bool enableSpread;           // +0x82
	char pad83;
	float spread;                // +0x84
};

void NiPSysFieldModifier_LoadBinary(NiPSysAirFieldModifier* self, NiStream* stream);
void NiPSysAirFieldModifier_SetDirection(NiPSysAirFieldModifier* self, const NiPoint3* direction);

void NiPSysAirFieldModifier_LoadBinary(NiPSysAirFieldModifier* self, NiStream& kStream)
{
	NiPSysFieldModifier_LoadBinary(self, &kStream);
	NiPoint3_LoadBinary(&self->direction, &kStream);
	NiPSysAirFieldModifier_SetDirection(self, &self->direction);
	StreamRead(&kStream, &self->airFriction, 4);
	StreamRead(&kStream, &self->inheritVelocity, 4);
	char value;
	StreamRead(&kStream, &value, 1);
	self->inheritRotation = value != 0;
	StreamRead(&kStream, &value, 1);
	self->componentOnly = value != 0;
	StreamRead(&kStream, &value, 1);
	self->enableSpread = value != 0;
	StreamRead(&kStream, &self->spread, 4);
}
}   // namespace ns_NiPSysAirFieldModifier_LoadBinary

// @f4 0x141c68470  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:378
void NiPSysFieldModifier_LinkObject();

void NiPSysAirFieldModifier_LinkObject(void)
{
    NiPSysFieldModifier_LinkObject();
    return;
}

// @f4 0x141c68480  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:383
void NiPSysFieldModifier_RegisterStreamables();

void NiPSysAirFieldModifier_RegisterStreamables(void)
{
    NiPSysFieldModifier_RegisterStreamables();
    return;
}

// @f4 0x141c68490  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:388
namespace ns_NiPSysAirFieldModifier_SaveBinary {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback5)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback6)(uint64_t, uint64_t, uint64_t);
void NiPSysFieldModifier_SaveBinary();
void NiPoint3_SaveBinary(uint64_t, uint64_t);

void NiPSysAirFieldModifier_SaveBinary(int64_t self,int64_t kStream)

{

  int64_t *value1;

  int64_t value2;

  uint8_t auStackX_8 [8];

  NiPSysFieldModifier_SaveBinary();

  NiPoint3_SaveBinary((uint64_t)(self + 0x60),(uint64_t)(kStream));

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x78), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x7c), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  auStackX_8[0] = *(uint8_t *)&((fields::NiPSysAirFieldModifier *)self)->m_bInheritRotation;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  auStackX_8[0] = *(uint8_t *)&((fields::NiPSysAirFieldModifier *)self)->m_bComponentOnly;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback4*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  auStackX_8[0] = *(uint8_t *)&((fields::NiPSysAirFieldModifier *)self)->m_bEnableSpread;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback6*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(self + 0x84), (uint64_t)(4));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace ns_NiPSysAirFieldModifier_SaveBinary

// @f4 0x141c68610  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:348
namespace ns_NiPSysAirFieldModifier_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* NiPSysAirFieldModifier_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag {
    uint32_t prev;

    AutoTag(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and constructs a 0x88-byte object under TLS tag 0x3e.
// src: reasoned name
void* AllocWithTag()
{
    AutoTag guard(0x3e);
    void* obj = MemoryManager_Allocate(GetMemMgr(), 0x88, 0, false);
    if (obj) {
        return NiPSysAirFieldModifier_ctor(obj);
    }
    return 0;
}
}   // namespace ns_NiPSysAirFieldModifier_CreateObject

// @f4 0x141c68f80  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:321
namespace ns_NiPSysAirFieldModifier_ProcessClone {
// NiPSysAirFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.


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

struct NiPSysAirFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysAirFieldModifier_ProcessClone(NiPSysAirFieldModifier* self, NiCloningProcess& kCloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, &kCloning);
    NiObject* clone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, clone);
    NiPSysAirFieldModifier* dest = (NiPSysAirFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = kCloning.cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysAirFieldModifier_ProcessClone

// @f4 0x141c699a0  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:348
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysAirFieldModifier_CreateObject();

void CreateNS_NiPSysAirFieldModifier_Create(void)
{
    NiPSysAirFieldModifier_CreateObject();
    return;
}

// @f4 0x141c699d0
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void NiPSysModifier_dtor(void* obj);
void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, bool deallocate);

// NiPSysAirFieldModifier::`scalar deleting destructor'  // src: PDB 1.10.155
void* NiPSysAirFieldModifier_scalar_deleting_dtor(void* obj, int flags)
{
    NiPSysModifier_dtor(obj);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, false);
    }
    return obj;
}

// @f4 0x141c69a30  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.h:28
namespace ns_NiPSysAirFieldModifier_GetRTTI {
extern const NiRTTI NiPSysAirFieldModifier_ms_RTTI;

class NiPSysAirFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAirFieldModifier::GetRTTI() const
{
    return &NiPSysAirFieldModifier_ms_RTTI;
}
}   // namespace ns_NiPSysAirFieldModifier_GetRTTI

// @f4 0x142af2e30  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysAirFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAirFieldModifier type by name.  src: STRING "NiPSysAirFieldModifier"
void init_NiPSysAirFieldModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysAirFieldModifier_ms_RTTI, "NiPSysAirFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
