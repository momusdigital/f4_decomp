// Functions of gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include <new>
#include "types/NiCloningProcess.h"
#include "types/NiPSysSpawnModifier.h"
#include "types/NiRTTI.h"

// @f4 0x141c69ee0  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:104
namespace ns_NiPSysAgeDeathModifier_CreateClone {
// NiPSysAgeDeathModifier::CreateClone (vtable slot 26): makes a new modifier on
// the game heap (memory context 0x3E), copies the base modifier members, then
// copies the spawn-on-death flag.

extern __declspec(thread) uint32_t etMemContextS;


struct NiPSysAgeDeathModifier
{
	void* vtbl;
	char pad08[0x28];
	bool spawnOnDeath;      // +0x30
	char pad31[7];
	NiPSysSpawnModifier* spawnModifier;    // +0x38
};

extern void* NiPSysAgeDeathModifier_vftable;  // NiPSysAgeDeathModifier vtable

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifier_ctor(void* memory);
void NiPSysModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_NiPSysAgeDeathModifier_CreateClone
{
	explicit ContextSave_NiPSysAgeDeathModifier_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysAgeDeathModifier_CreateClone(NiPSysAgeDeathModifier* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysAgeDeathModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysAgeDeathModifier), 0, false);
	NiPSysAgeDeathModifier* clone;
	if (memory) {
		NiPSysModifier_ctor(memory);
		clone = (NiPSysAgeDeathModifier*)memory;
		clone->spawnOnDeath = false;
		clone->vtbl = &NiPSysAgeDeathModifier_vftable;
		clone->spawnModifier = 0;
	} else
		clone = 0;
	NiPSysModifier_CopyMembers(self, clone, &kCloning);
	clone->spawnOnDeath = self->spawnOnDeath;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysAgeDeathModifier_CreateClone

// @f4 0x141c69fc0  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:108
namespace ns_NiPSysAgeDeathModifier_CopyMembers {
struct NiPSysAgeDeathModifier;
struct Arg1;

struct NiPSysAgeDeathModifier
{
	char pad00[0x30];
	unsigned char m_bSpawnOnDeath;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x30];
	unsigned char u30;
};

void NiPSysModifier_CopyMembers();

void NiPSysAgeDeathModifier::CopyMembers(Arg1* pkDest)
{
	NiPSysModifier_CopyMembers();
	unsigned char u302 = m_bSpawnOnDeath;
	pkDest->u30 = (unsigned char)u302;
}
}   // namespace ns_NiPSysAgeDeathModifier_CopyMembers

// @f4 0x141c69ff0  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:144
namespace ns_NiPSysAgeDeathModifier_LoadBinary {
// NiPSysAgeDeathModifier::LoadBinary (vtable slot 27): loads the base
// modifier data, the spawn-on-death flag and the spawn modifier link.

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
struct NiPSysAgeDeathModifier
{
	char pad00[0x18];
	uint32_t order;           // +0x18
	char pad1C[0x30 - 0x1C];
	bool spawnOnDeath;        // +0x30
};

void NiPSysModifier_LoadBinary(NiPSysAgeDeathModifier* self, NiStream* stream);

void NiPSysAgeDeathModifier_LoadBinary(NiPSysAgeDeathModifier* self, NiStream& kStream)
{
	NiPSysModifier_LoadBinary(self, &kStream);
	char value;
	StreamRead(&kStream, &value, 1);
	self->spawnOnDeath = value != 0;
	NiStream_ReadLinkID(&kStream);
	self->order = 0;
}
}   // namespace ns_NiPSysAgeDeathModifier_LoadBinary

// @f4 0x141c6a060  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:155
namespace ns_NiPSysAgeDeathModifier_LinkObject {
struct ObjectStream;
struct ParticleSystem;

struct ParticleModifier
{
    void* dispatch;
    uint32_t references;
    const char* name;
    uint32_t order;
    ParticleSystem* target;
    bool active;
};

struct NiPSysAgeDeathModifier : ParticleModifier
{
    bool m_bSpawnOnDeath;
    NiPSysSpawnModifier* m_pkSpawnModifier;
};

void NiPSysModifier_LinkObject(ParticleModifier* modifier, ObjectStream* stream);
NiPSysSpawnModifier* NiStream_GetObjectFromLinkID(ObjectStream* stream);

void NiPSysAgeDeathModifier_LinkObject(NiPSysAgeDeathModifier* modifier, ObjectStream* kStream)
{
    NiPSysModifier_LinkObject(modifier, kStream);
    modifier->m_pkSpawnModifier = NiStream_GetObjectFromLinkID(kStream);
}
}   // namespace ns_NiPSysAgeDeathModifier_LinkObject

// @f4 0x141c6a0a0  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:162
void NiPSysModifier_RegisterStreamables();

void NiPSysAgeDeathModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141c6a0b0  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:167
class OutputStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t Write(const void* data, uint64_t size);

    uint64_t position;
};

class SaveContext {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void WriteObject(void* object);

    uint8_t unk008[0x398];
    OutputStream* stream;
};

struct SavedNode;
void NiPSysModifier_SaveBinary(SavedNode* node, SaveContext* context);

struct SavedNode {
    void NiPSysAgeDeathModifier_SaveBinary(SaveContext* context);

    uint8_t unk00[0x30];
    uint8_t mode;
    uint8_t unk31[7];
    void* child;
};

// Saves the node: base data, the mode byte, then the child link.
void SavedNode::NiPSysAgeDeathModifier_SaveBinary(SaveContext* context) {
    NiPSysModifier_SaveBinary(this, context);
    {
        uint8_t value = mode;
        OutputStream* stream = context->stream;
        stream->position += stream->Write(&value, 1);
    }
    context->WriteObject(child);
}

// @f4 0x141c6a120  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:175
namespace ns_NiPSysAgeDeathModifier_IsEqual {
// NiPSysAgeDeathModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches, the spawn-on-death flag is the same and both spawn
// modifiers are equal (or both missing).
struct NiPSysAgeDeathModifier
{
	char pad00[0x30];
	bool spawnOnDeath;        // +0x30
	char pad31[7];
	NiObject* spawnModifier;  // +0x38
};

bool NiPSysModifier_IsEqual(NiPSysAgeDeathModifier* self, NiPSysAgeDeathModifier* other);

bool NiPSysAgeDeathModifier_IsEqual(NiPSysAgeDeathModifier* self, NiPSysAgeDeathModifier* pkObject)
{
	if (!NiPSysModifier_IsEqual(self, pkObject))
		return false;
	if (pkObject->spawnOnDeath != self->spawnOnDeath)
		return false;
	if (pkObject->spawnModifier && !self->spawnModifier || !pkObject->spawnModifier && self->spawnModifier)
		return false;
	if (pkObject->spawnModifier && self->spawnModifier && !pkObject->spawnModifier->IsEqual(self->spawnModifier))
		return false;
	return true;
}
}   // namespace ns_NiPSysAgeDeathModifier_IsEqual

// @f4 0x141c6a1a0  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:141
namespace ns_NiPSysAgeDeathModifier_CreateObject {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

// Stand-in for NiPSysCollider base (src: RTTI); its constructor is NiPSysModifier_ctor.
class NiPSysModifier_ctor_
{
public:
    NiPSysModifier_ctor_() throw();
    virtual ~NiPSysModifier_ctor_();

    char pad08[0x30 - 0x8];
};

struct Ptr { Ptr() throw() : p(0) {} void* p; };

// src: RTTI (class name)
class NiPSysAgeDeathModifier : public NiPSysModifier_ctor_
{
public:
    NiPSysAgeDeathModifier() throw() : spawnOnDeath(false), spawnModifier(0) {}
    virtual ~NiPSysAgeDeathModifier();

    bool spawnOnDeath;      // 0x30
    NiPSysSpawnModifier* spawnModifier; // 0x38
};

NiPSysAgeDeathModifier* NiPSysAgeDeathModifier_CreateObject()
{
    ScopedMemoryContext scope(0x3e);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x40, 0, false);
    return memory ? new (memory) NiPSysAgeDeathModifier() : 0;
}
}   // namespace ns_NiPSysAgeDeathModifier_CreateObject

// @f4 0x141c6a260  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:29
extern uint8_t NiPSysAgeDeathModifier_vftable[];
uint64_t BSFixedString_ctor_char(uint64_t);
void NiPSysModifier_ctor_BSFixedString(uint64_t, uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

uint64_t *
NiPSysAgeDeathModifier_ctor_char(uint64_t *self,uint64_t pcName,uint8_t bSpawnOnDeath,uint64_t pkSpawnModifier)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];

  value1 = BSFixedString_ctor_char((uint64_t)(auStackX_8));
  NiPSysModifier_ctor_BSFixedString((uint64_t)(self),(uint64_t)(value1),(uint64_t)(0));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  *(uint8_t *)(self + 6) = bSpawnOnDeath;
  *self = (uint64_t)NiPSysAgeDeathModifier_vftable;
  self[7] = pkSpawnModifier;
  return self;
}

// @f4 0x141c6a460  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:115
namespace ns_NiPSysAgeDeathModifier_ProcessClone {
// ProcessClone (vtable slot 32): the clone takes the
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

struct NiPSysAgeDeathModifier {
    char pad00[0x38];
    NiObject* m_pkSpawnModifier;   // +0x38
};

void NiPSysAgeDeathModifier_ProcessClone(NiPSysAgeDeathModifier* self, NiCloningProcess& kCloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, &kCloning);
    NiObject* clone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, clone);
    NiPSysAgeDeathModifier* dest = (NiPSysAgeDeathModifier*)clone;
    if (self->m_pkSpawnModifier) {
        NiObject* fieldClone;
        bool cloned = kCloning.cloneMap.Lookup(self->m_pkSpawnModifier, fieldClone);
        dest->m_pkSpawnModifier = cloned ? fieldClone : self->m_pkSpawnModifier;
    }
}
}   // namespace ns_NiPSysAgeDeathModifier_ProcessClone

// @f4 0x141c6a570  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:34
namespace ns_NiPSysAgeDeathModifier_ctor {
struct NiPSysAgeDeathModifier
{
	void** pVtable;
	char pad08[0x28];
	unsigned char m_bSpawnOnDeath;
	char pad31[0x7];
	unsigned __int64 m_pkSpawnModifier;
};
extern void* NiPSysAgeDeathModifier_vftable[];
void NiPSysModifier_ctor(NiPSysAgeDeathModifier* apThis);

NiPSysAgeDeathModifier* NiPSysAgeDeathModifier_ctor(NiPSysAgeDeathModifier* apThis)
{
	NiPSysModifier_ctor(apThis);
	apThis->pVtable = NiPSysAgeDeathModifier_vftable;
	apThis->m_bSpawnOnDeath = 0;
	apThis->m_pkSpawnModifier = 0;
	return apThis;
}
}   // namespace ns_NiPSysAgeDeathModifier_ctor

// @f4 0x141c6a5b0  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:141
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysAgeDeathModifier_CreateObject();

void CreateNS_NiPSysAgeDeathModifier_Create(void)
{
    NiPSysAgeDeathModifier_CreateObject();
    return;
}

// @f4 0x141c6a5d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysAgeDeathModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c6a640  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.h:25
namespace ns_NiPSysAgeDeathModifier_GetRTTI {
extern const NiRTTI NiPSysAgeDeathModifier_ms_RTTI;

class NiPSysAgeDeathModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysAgeDeathModifier::GetRTTI() const
{
    return &NiPSysAgeDeathModifier_ms_RTTI;
}
}   // namespace ns_NiPSysAgeDeathModifier_GetRTTI

// @f4 0x141c6a650  gamebryo/corelibs/niparticle/NiParticleInfo.h:66
struct Self {
    void* f000; void* f008;
    float value;
};

// src: reasoned - float accessor at offset 0x10
float NiParticleInfo_QLifeSpan(Self* self)
{
    return self->value;
}

// @f4 0x142af2f10  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysAgeDeathModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysAgeDeathModifier type by name.  src: STRING "NiPSysAgeDeathModifier"
void init_NiPSysAgeDeathModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysAgeDeathModifier_ms_RTTI, "NiPSysAgeDeathModifier", &NiPSysModifier_ms_RTTI);
}
