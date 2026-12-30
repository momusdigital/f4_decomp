// Functions of gamebryo/corelibs/niparticle/NiPSysSpawnModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>

// @f4 0x141c78df0  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:253
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned short u30;
	char pad32[0x2];
	unsigned int u34;
	unsigned short u38;
	unsigned short u3a;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct Arg1
{
	char pad00[0x30];
	unsigned short u30;
	char pad32[0x2];
	unsigned int u34;
	unsigned short u38;
	unsigned short u3a;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

void NiPSysModifier_CopyMembers();

void NiPSysSpawnModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	apArg1->u30 = (unsigned short)apThis->u30;
	apArg1->u34 = apThis->u34;
	apArg1->u38 = (unsigned short)apThis->u38;
	apArg1->u3a = (unsigned short)apThis->u3a;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	unsigned int u482 = apThis->u48;
	apArg1->u48 = u482;
}

// @f4 0x141c78e50  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:273
namespace ns_NiPSysSpawnModifier_LoadBinary {
// NiPSysSpawnModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, then the spawn generations, percentage, counts, speed and life values.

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
struct NiPSysSpawnModifier
{
	char pad00[0x30];
	uint16_t numSpawnGenerations;  // +0x30
	char pad32[2];
	float percentageSpawned;       // +0x34
	uint16_t minNumToSpawn;        // +0x38
	uint16_t maxNumToSpawn;        // +0x3A
	float spawnSpeedChaos;         // +0x3C
	float spawnDirChaos;           // +0x40
	float lifeSpan;                // +0x44
	float lifeSpanVar;             // +0x48
};

void NiPSysModifier_LoadBinary(NiPSysSpawnModifier* self, NiStream* stream);

void NiPSysSpawnModifier_LoadBinary(NiPSysSpawnModifier* self, NiStream& kStream)
{
	NiPSysModifier_LoadBinary(self, &kStream);
	StreamRead(&kStream, &self->numSpawnGenerations, 2);
	StreamRead(&kStream, &self->percentageSpawned, 4);
	StreamRead(&kStream, &self->minNumToSpawn, 2);
	StreamRead(&kStream, &self->maxNumToSpawn, 2);
	StreamRead(&kStream, &self->spawnSpeedChaos, 4);
	StreamRead(&kStream, &self->spawnDirChaos, 4);
	StreamRead(&kStream, &self->lifeSpan, 4);
	StreamRead(&kStream, &self->lifeSpanVar, 4);
}
}   // namespace ns_NiPSysSpawnModifier_LoadBinary

// @f4 0x141c78f70  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:287
void NiPSysModifier_LinkObject();

void NiPSysSpawnModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}

// @f4 0x141c78f80  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:292
void NiPSysModifier_RegisterStreamables();

void NiPSysSpawnModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141c78f90  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:297
uint64_t NiPSysModifier_SaveBinary();
class DispatchInterface_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_8b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_a9 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_c7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_e5 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_103 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPSysSpawnModifier_SaveBinary(uint64_t self, uint64_t kStream)
{
    NiPSysModifier_SaveBinary();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_31*>(value2)->Invoke(self + 0x30, 2);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_4f*>(value6)->Invoke(self + 0x34, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_6d*>(value10)->Invoke(self + 0x38, 2);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_8b*>(value14)->Invoke(self + 0x3a, 2);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult5);
    const uint64_t value18 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_a9*>(value18)->Invoke(self + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value18 + 0x8) = (*reinterpret_cast<const uint64_t*>(value18 + 0x8) + callResult6);
    const uint64_t value22 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult7 = reinterpret_cast<DispatchInterface_c7*>(value22)->Invoke(self + 0x40, 4);
    *reinterpret_cast<uint64_t*>(value22 + 0x8) = (*reinterpret_cast<const uint64_t*>(value22 + 0x8) + callResult7);
    const uint64_t value26 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult8 = reinterpret_cast<DispatchInterface_e5*>(value26)->Invoke(self + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value26 + 0x8) = (*reinterpret_cast<const uint64_t*>(value26 + 0x8) + callResult8);
    const uint64_t value30 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult9 = reinterpret_cast<DispatchInterface_103*>(value30)->Invoke(self + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value30 + 0x8) = (*reinterpret_cast<const uint64_t*>(value30 + 0x8) + callResult9);
    return callResult9;
}

// @f4 0x141c79140  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:270
namespace ns_NiPSysSpawnModifier_CreateObject {
// The shared scrap heap and its one-time setup state.
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
// Vtable stamped on a freshly created object.  src: RTTI (??_7NiPSysSpawnModifier@@6B@)
extern "C" char NiPSysSpawnModifier_vftable;
// Thread-local allocation-context marker at offset 0x9c0.  src: engine TLS slot
extern __declspec(thread) uint32_t etMemContextS;

// Saves and restores the thread-local allocation context around an allocation.
struct AllocationContext {
    uint32_t previous;

    void Enter(uint32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { etMemContextS = previous; }
};

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void NiPSysModifier_ctor(void* object);

// NiPSysSpawnModifier stand-in: named fields at their offsets.
struct NiPSysSpawnModifier {
    void* vtable;      // 0x00
    uint64_t unk08;    // 0x08
    uint64_t m_kName_pData;    // 0x10
    uint64_t unk18;    // 0x18
    uint64_t m_pkTarget;    // 0x20
    uint64_t unk28;    // 0x28
    uint16_t m_usNumSpawnGenerations;    // 0x30
    float m_fPercentageSpawned;       // 0x34
    uint64_t unk38;    // 0x38
    uint64_t unk40;    // 0x40
    uint32_t m_fLifeSpanVar;    // 0x48
    uint32_t unk4C;    // 0x4C
};

void* NiPSysSpawnModifier_CreateObject()
{
    AllocationContext context;
    context.Enter(0x3e);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (memory) {
        NiPSysModifier_ctor(memory);
        NiPSysSpawnModifier* object = (NiPSysSpawnModifier*)memory;
        object->m_fPercentageSpawned = 1.0f;
        object->vtable = &NiPSysSpawnModifier_vftable;
        object->unk38 = 0x10001;
        object->m_usNumSpawnGenerations = 1;
        object->unk40 = 0;
        object->m_fLifeSpanVar = 0;
    }
    context.Leave();
    return memory;
}
}   // namespace ns_NiPSysSpawnModifier_CreateObject

// @f4 0x141c79210  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:33
namespace ns_NiPSysSpawnModifier_ctor_char {
// src: PC_PDB_2019 0x141c79210
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    void* pData;
};

class NiPSysModifier
{
public:
    virtual ~NiPSysModifier();
    char pad08[0x28];
protected:
    NiPSysModifier(const BSFixedString& kName, unsigned int uiOrder) throw();
};

class NiPSysSpawnModifier : public NiPSysModifier
{
public:
    NiPSysSpawnModifier(const char* pcName, unsigned short usNumSpawnGenerations, float fPercentageSpawned,
        unsigned short usMinNumToSpawn, unsigned short usMaxNumToSpawn, float fSpawnSpeedChaos, float fSpawnDirChaos,
        float fLifeSpan, float fLifeSpanVar);
    virtual ~NiPSysSpawnModifier();

    unsigned short m_usNumSpawnGenerations; // +0x30
    float m_fPercentageSpawned;             // +0x34
    unsigned short m_usMinNumToSpawn;       // +0x38
    unsigned short m_usMaxNumToSpawn;       // +0x3a
    float m_fSpawnSpeedChaos;               // +0x3c
    float m_fSpawnDirChaos;                 // +0x40
    float m_fLifeSpan;                      // +0x44
    float m_fLifeSpanVar;                   // +0x48
};

NiPSysSpawnModifier::NiPSysSpawnModifier(const char* pcName, unsigned short usNumSpawnGenerations, float fPercentageSpawned,
    unsigned short usMinNumToSpawn, unsigned short usMaxNumToSpawn, float fSpawnSpeedChaos, float fSpawnDirChaos,
    float fLifeSpan, float fLifeSpanVar)
    : NiPSysModifier(BSFixedString(pcName), 1000), m_usNumSpawnGenerations(usNumSpawnGenerations), m_fPercentageSpawned(fPercentageSpawned),
      m_usMinNumToSpawn(usMinNumToSpawn), m_usMaxNumToSpawn(usMaxNumToSpawn), m_fSpawnSpeedChaos(fSpawnSpeedChaos),
      m_fSpawnDirChaos(fSpawnDirChaos), m_fLifeSpan(fLifeSpan), m_fLifeSpanVar(fLifeSpanVar)
{
}
}   // namespace ns_NiPSysSpawnModifier_ctor_char

// @f4 0x141c792c0  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:50
class NiPSysSpawnModifier;

bool NiPSysSpawnModifier_Update(const NiPSysSpawnModifier*)
{
    return true;
}

// @f4 0x141c79330  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:40
namespace ns_NiPSysSpawnModifier_ctor {
extern "C" void NiPSysModifier_ctor(void* self);
extern "C" void* NiPSysSpawnModifier_vftable;

struct NiPSysSpawnModifier {
    void* vtable;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t unk18;
    uint64_t m_pkTarget;
    uint64_t unk28;
    uint16_t m_usNumSpawnGenerations;
    uint16_t unk32;
    float m_fPercentageSpawned;
    uint32_t unk38;
    uint32_t m_fSpawnSpeedChaos;
    uint64_t unk40;
    uint32_t m_fLifeSpanVar;
};

extern "C" NiPSysSpawnModifier* NiPSysSpawnModifier_ctor(NiPSysSpawnModifier* self)
{
    NiPSysModifier_ctor(self);
    self->vtable = &NiPSysSpawnModifier_vftable;
    self->m_usNumSpawnGenerations = 1;
    self->m_fPercentageSpawned = 1.0f;
    self->unk38 = 0x00010001;
    self->m_fSpawnSpeedChaos = 0;
    self->unk40 = 0;
    self->m_fLifeSpanVar = 0;
    return self;
}
}   // namespace ns_NiPSysSpawnModifier_ctor

// @f4 0x141c79380  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:270
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysSpawnModifier_CreateObject();

void CreateNS_NiPSysSpawnModifier_Create(void)
{
    NiPSysSpawnModifier_CreateObject();
    return;
}

// @f4 0x141c793a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysSpawnModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c79400  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.h:23
namespace ns_NiPSysSpawnModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysSpawnModifier_ms_RTTI;

class NiPSysSpawnModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysSpawnModifier::GetRTTI() const
{
    return &NiPSysSpawnModifier_ms_RTTI;
}
}   // namespace ns_NiPSysSpawnModifier_GetRTTI

// @f4 0x142af3cc0  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysSpawnModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysSpawnModifier type by name.  src: STRING "NiPSysSpawnModifier"
void init_NiPSysSpawnModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysSpawnModifier_ms_RTTI, "NiPSysSpawnModifier", &NiPSysModifier_ms_RTTI);
}
