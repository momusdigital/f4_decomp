// Functions of gamebryo/corelibs/niparticle/NiPSysData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <atomic>
#include <intrin.h>
#include "NiRefObject.h"
#include <stddef.h>
#include <new>
#include "fields/NiPSysData.h"
#include "shared/NiQuaternion.h"
#include "shared/NiColorA.h"
#include "types/NiParticleInfo.h"

// @f4 0x141c637d0  gamebryo/corelibs/niparticle/NiPSysData.cpp:133
namespace ns_NiPSysData_CreateClone {
// NiPSysData::CreateClone (vtable slot 26): makes a new particle-system data
// object on the game heap (memory context 0x3E) and copies the members into it.

extern __declspec(thread) uint32_t etMemContextS;

struct NiObject;
struct NiCloningProcess;

class NiParticleInfo;
struct NiPSysData
{
	void* vtbl;
	char pad08[0x88];
	NiParticleInfo* particleInfo;     // +0x90
	void* rotationSpeeds;   // +0x98
	uint32_t addedCount;    // +0xA0
	char padA4[0xC];
};

extern void* NiPSysData_vftable;  // NiPSysData vtable

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiParticlesData_ctor(void* memory);
void NiPSysData_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_NiPSysData_CreateClone
{
	explicit ContextSave_NiPSysData_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

NiObject* NiPSysData_CreateClone(NiPSysData* self, NiCloningProcess& kCloning)
{
	ContextSave_NiPSysData_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysData), 0, false);
	NiPSysData* clone;
	if (memory) {
		NiParticlesData_ctor(memory);
		clone = (NiPSysData*)memory;
		clone->vtbl = &NiPSysData_vftable;
		clone->particleInfo = 0;
		clone->rotationSpeeds = 0;
		clone->addedCount = 0;
	} else
		clone = 0;
	NiPSysData_CopyMembers(self, clone, &kCloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysData_CreateClone

// @f4 0x141c63f40  gamebryo/corelibs/niparticle/NiPSysData.cpp:319
void NiParticlesData_LinkObject();

void NiPSysData_LinkObject(void)
{
    NiParticlesData_LinkObject();
    return;
}

// @f4 0x141c63f50  gamebryo/corelibs/niparticle/NiPSysData.cpp:324
void NiParticlesData_RegisterStreamables();

void NiPSysData_RegisterStreamables(void)
{
    NiParticlesData_RegisterStreamables();
    return;
}

// @f4 0x141c63f60  gamebryo/corelibs/niparticle/NiPSysData.cpp:329
namespace ns_NiPSysData_SaveBinary {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
void NiParticlesData_SaveBinary();

void NiPSysData_SaveBinary(int64_t self,int64_t kStream)

{

  int64_t *value1;

  int64_t value2;

  uint8_t auStackX_8 [8];

  NiParticlesData_SaveBinary();

  auStackX_8[0] = *(int64_t *)&((fields::NiPSysData *)self)->m_pfRotationSpeeds != 0;

  value1 = *(int64_t **)(kStream + 0x3a0);

  value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(auStackX_8), (uint64_t)(1));

  value1[1] = value1[1] + value2;

  return;

}
}   // namespace ns_NiPSysData_SaveBinary

// @f4 0x141c640b0  gamebryo/corelibs/niparticle/NiPSysData.cpp:266
namespace ns_NiPSysData_CreateObject {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

class NiObject_NiParticlesData_ctor {
public:
    NiObject_NiParticlesData_ctor() throw();
    virtual void Unk00();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
};

struct DataTail {
    void* first;
    void* second;
    uint32_t count;
    DataTail() : first(0), second(0), count(0) {}
};

class NiPSysData : public NiObject_NiParticlesData_ctor {
public:
    static void* operator new(size_t size) { return HeapAllocate(size); }
    static void operator delete(void*) {}
    NiPSysData() {}
    virtual ~NiPSysData() {}
    DataTail tail; // +0x90
    uint32_t pad;
};

NiPSysData* NiPSysData_CreateObject()
{
    ContextSave context(0x3e);
    NiPSysData* data = new NiPSysData();
    context.Restore();
    return data;
}
}   // namespace ns_NiPSysData_CreateObject

// @f4 0x141c642b0  gamebryo/corelibs/niparticle/NiPSysData.cpp:49
namespace ns_NiPSysData_dtor {
extern uint8_t NiPSysData_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void NiFree_NiMemoryDefines(uint64_t);
extern void NiParticlesData_dtor(uint64_t);

void NiPSysData_dtor(uint64_t *self)
{
  uint64_t value1;

  value1 = self[0x12];
  *self = reinterpret_cast<uint64_t>(NiPSysData_vftable);
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
  NiFree_NiMemoryDefines((uint64_t)(self[0x13]));
  NiParticlesData_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_NiPSysData_dtor

// @f4 0x141c64320  gamebryo/corelibs/niparticle/NiPSysData.cpp:59
namespace ns_NiPSysData_Replace {
struct NiPSysData;

struct NiPSysData
{
	char pad00[0x90];
	unsigned __int64 m_pkParticleInfo;
    void Replace(unsigned __int64 auiArg1);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void NiPSysData::Replace(unsigned __int64 pkParticleInfo)
{
	unsigned __int64 u902 = m_pkParticleInfo;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u902, false);
	m_pkParticleInfo = pkParticleInfo;
}
}   // namespace ns_NiPSysData_Replace

// @f4 0x141c64390  gamebryo/corelibs/niparticle/NiPSysData.cpp:69
uint64_t NiFree_NiMemoryDefines(uint64_t);

uint64_t NiPSysData_ReplaceRotationSpeeds(uint64_t self, uint64_t pfRotationSpeeds)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x98);
    const uint64_t callResult1 = NiFree_NiMemoryDefines(value1);
    *reinterpret_cast<uint64_t*>(self + 0x98) = pfRotationSpeeds;
    return callResult1;
}

// @f4 0x141c643d0  gamebryo/corelibs/niparticle/NiPSysData.cpp:75
namespace ns_NiPSysData_RemoveParticle {
// src: modding community (Gamebryo NiParticleInfo: velocity, age, life span, last update, generation, code; 32 bytes)
struct NiParticleInfo {
    NiParticleInfo& operator=(const NiParticleInfo& other)
    {
        velocity[0] = other.velocity[0];
        velocity[1] = other.velocity[1];
        velocity[2] = other.velocity[2];
        age = other.age;
        lifeSpan = other.lifeSpan;
        lastUpdate = other.lastUpdate;
        generation = other.generation;
        code = other.code;
        unk1C = other.unk1C;
        unk1E = other.unk1E;
        return *this;
    }

    float velocity[3];    // 00
    float age;            // 0C
    float lifeSpan;       // 10
    float lastUpdate;     // 14
    uint16_t generation;  // 18
    uint16_t code;        // 1A
    uint16_t unk1C;
    uint16_t unk1E;
};

// src: RTTI (.?AVNiPSysData@@); fields from this function, names from the modding community (Gamebryo)
class NiPSysData {
public:
    virtual ~NiPSysData();

    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;              // 14
    uint16_t unk16;
    void* unk18;
    void* unk20;
    void* unk28;
    NiQuaternion* m_pkRotations;
    NiPoint3* pPositions;
    NiColorA* pColors;
    void* m_pfRadii;
    void* m_pfSizes;
    void* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    NiColorA* m_pkSubTextureOffsets;
    void* m_pucTextureIndices;
    void* unk78;
    void* unk80;
    void* unk88;
    NiParticleInfo* particleInfo;      // 90
    float* rotationSpeeds;             // 98
};

void NiParticlesData_RemoveParticle(NiPSysData* data, uint16_t index);  // NiParticlesData::RemoveParticle

// src: modding community (NiParticlesData::RemoveParticle, slot 42, overridden by NiPSysData) and RTTI. Removes the
// particle at index by moving the last particle's data into its place.
void RemoveParticle(NiPSysData* data, uint16_t usParticle)
{
    uint16_t last = data->activeCount - 1;
    NiParticlesData_RemoveParticle(data, usParticle);
    if (usParticle != last) {
        data->particleInfo[usParticle] = data->particleInfo[last];
        if (data->rotationSpeeds) {
            data->rotationSpeeds[usParticle] = data->rotationSpeeds[last];
        }
    }
}
}   // namespace ns_NiPSysData_RemoveParticle

// @f4 0x141c644a0  gamebryo/corelibs/niparticle/NiPSysData.cpp:93
namespace ns_NiPSysData_ResolveAddedParticles {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern "C" const NiPoint3 NiPoint3_ZERO;  // Zero position.

class NiParticlesData {
public:
    virtual ~NiParticlesData();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetActiveVertexCount();
    virtual void GetActiveVertexCount();
    virtual void RemoveParticle(unsigned short index);

private:
    char m_objectAndVertexCounts[0xC];

protected:
    unsigned short m_usActive;

private:
    char m_geometryState[0x22];

protected:
    NiPoint3* m_pkVertex;

private:
    char m_vertexAndParticleArrays[0x50];
};

class NiPSysData : public NiParticlesData {
public:
    virtual void ResolveAddedParticles();

private:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

// src: PC_PDB_2019 0x141c644a0
void NiPSysData::ResolveAddedParticles() {
    if (m_usActive < m_usAddedParticlesBase) {
        unsigned short index = m_usActive;
        m_usActive = m_usAddedParticlesBase + m_usNumAddedParticles;
        for (; index < m_usAddedParticlesBase; ++index) {
            if (m_usActive <= m_usAddedParticlesBase)
                break;
            RemoveParticle(index);
        }
        if (index < m_usAddedParticlesBase)
            m_usActive = index;

        for (unsigned int position = m_usAddedParticlesBase; position < m_usActive; ++position)
            m_pkVertex[position] = NiPoint3_ZERO;
    } else {
        m_usActive += m_usNumAddedParticles;
    }
    m_usNumAddedParticles = 0;
    m_usAddedParticlesBase = m_usActive;
}
}   // namespace ns_NiPSysData_ResolveAddedParticles

// @f4 0x141c645a0  gamebryo/corelibs/niparticle/NiPSysData.cpp:45
namespace ns_NiPSysData_ctor {
struct NiPSysData
{
	void** pVtable;
	char pad08[0x88];
	unsigned __int64 m_pkParticleInfo;
	unsigned __int64 m_pfRotationSpeeds;
	unsigned int ua0;
};
extern void* NiPSysData_vftable[];
void NiParticlesData_ctor(NiPSysData* apThis);

NiPSysData* NiPSysData_ctor(NiPSysData* apThis)
{
	NiParticlesData_ctor(apThis);
	apThis->pVtable = NiPSysData_vftable;
	apThis->m_pkParticleInfo = 0;
	apThis->m_pfRotationSpeeds = 0;
	apThis->ua0 = 0;
	return apThis;
}
}   // namespace ns_NiPSysData_ctor

// @f4 0x141c645e0  gamebryo/corelibs/niparticle/NiPSysData.cpp:266
namespace ns_CreateNS_NiPSysData_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysData_CreateObject();

void CreateNS_NiPSysData_Create(void)
{
    NiPSysData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysData_Create

// @f4 0x141c64640
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct NiPSysData;  // src: PDB 1.10.155

void NiPSysData_dtor(NiPSysData* obj);                    // NiPSysData::~NiPSysData
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool shouldFree);  // MemoryManager::Deallocate
void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);     // MemoryManager::UpdateInitState

// NiPSysData::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
NiPSysData* NiPSysData_scalar_deleting_dtor(NiPSysData* self, int flags)
{
    NiPSysData_dtor(self);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}

// @f4 0x141c646a0  gamebryo/corelibs/niparticle/NiPSysData.inl:38
namespace ns_NiPSysData_AddParticle {
class NiParticlesData {
public:
    virtual ~NiParticlesData();

    uint8_t pad08[0x0A];
    unsigned short m_usVertices;
    unsigned short m_usActiveVertices;
    uint8_t pad16[0x7A];
};

class NiParticleInfo;
class NiPSysData : public NiParticlesData {
public:
    virtual unsigned short AddParticle();

    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

// src: PC_PDB_2019 0x141c646a0
unsigned short NiPSysData::AddParticle() {
    if (m_usNumAddedParticles == 0) {
        m_usAddedParticlesBase = m_usActiveVertices;
        if (m_usAddedParticlesBase < m_usVertices) {
            m_usNumAddedParticles = 1;
            return m_usAddedParticlesBase;
        }
    } else if (m_usAddedParticlesBase + m_usNumAddedParticles < m_usVertices) {
        return static_cast<unsigned short>(m_usAddedParticlesBase + m_usNumAddedParticles++);
    }

    return 0xFFFF;
}
}   // namespace ns_NiPSysData_AddParticle

// @f4 0x141c64700  gamebryo/corelibs/niparticle/NiPSysData.h:29
namespace ns_NiPSysData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysData_ms_RTTI;

class NiPSysData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysData::GetRTTI() const
{
    return &NiPSysData_ms_RTTI;
}
}   // namespace ns_NiPSysData_GetRTTI

// @f4 0x141c64710  gamebryo/corelibs/nimain/NiParticlesData.h:110
namespace ns_NiParticlesData_QInitialRotationFromVelocity {
struct NiParticlesData;

struct NiParticlesData
{
	char pad00[0x8c];
	unsigned short usFlags;
    unsigned int QInitialRotationFromVelocity();
};

unsigned int NiParticlesData::QInitialRotationFromVelocity()
{

	return (usFlags >> 1) & 1;
}
}   // namespace ns_NiParticlesData_QInitialRotationFromVelocity

// @f4 0x141c64720  gamebryo/corelibs/nimain/NiParticlesData.h:121
namespace ns_NiParticlesData_QSpeedToAspectEnabled {
struct NiParticlesData;

struct NiParticlesData
{
	char pad00[0x8c];
	unsigned short usFlags;
    unsigned int QSpeedToAspectEnabled();
};

unsigned int NiParticlesData::QSpeedToAspectEnabled()
{

	return (usFlags >> 8) & 1;
}
}   // namespace ns_NiParticlesData_QSpeedToAspectEnabled

// @f4 0x141c64730  gamebryo/corelibs/nimain/NiParticlesData.h:99
namespace ns_NiParticlesData_QVelocityOrientation {
struct NiParticlesData;

struct NiParticlesData
{
	char pad00[0x8c];
	unsigned short usFlags;
    unsigned int QVelocityOrientation();
};

unsigned int NiParticlesData::QVelocityOrientation()
{

	return usFlags & 1;
}
}   // namespace ns_NiParticlesData_QVelocityOrientation

// @f4 0x141c64740  gamebryo/corelibs/nimain/NiParticlesData.h:95
struct Self141c64740 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; int f078;
    float value;
};

// src: reasoned - float accessor at offset 0x7c
void NiParticlesData_SetAspectRatio(Self141c64740* self, float value)
{
    self->value = value;
}

// @f4 0x141c64750  gamebryo/corelibs/nimain/NiParticlesData.h:114
// NiParticlesData_SetInitialRotationFromVelocity: sets or clears flag 0x2 of the 16-bit flags at +0x8C.
// src: reasoned (name unknown)
struct Object_141c64750 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint32_t unk88;  // 88
    uint16_t flags;  // 8C

    void NiParticlesData_SetInitialRotationFromVelocity(bool a_set);
};

void Object_141c64750::NiParticlesData_SetInitialRotationFromVelocity(bool a_set)
{
    if (a_set) {
        flags |= 0x2;
    } else {
        flags &= ~0x2;
    }
}

// @f4 0x141c64770  gamebryo/corelibs/nimain/NiParticlesData.h:136
// NiParticlesData_SetSpeedToAspectAspect2: sets the float at +0x80.
// src: reasoned (name unknown)
struct Object_141c64770 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    float    value;  // 80

    void NiParticlesData_SetSpeedToAspectAspect2(float a_value);
};

void Object_141c64770::NiParticlesData_SetSpeedToAspectAspect2(float a_value)
{
    value = a_value;
}

// @f4 0x141c64780  gamebryo/corelibs/nimain/NiParticlesData.h:125
// NiParticlesData_SetSpeedToAspectEnabled: sets or clears flag 0x100 of the 16-bit flags at +0x8C.
// src: reasoned (name unknown)
struct Object_141c64780 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint32_t unk88;  // 88
    uint16_t flags;  // 8C

    void NiParticlesData_SetSpeedToAspectEnabled(bool a_set);
};

void Object_141c64780::NiParticlesData_SetSpeedToAspectEnabled(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}

// @f4 0x141c647a0  gamebryo/corelibs/nimain/NiParticlesData.h:144
// NiParticlesData_SetSpeedToAspectSpeed1: sets the float at +0x84.
// src: reasoned (name unknown)
struct Object_141c647a0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t unk80;  // 80
    float    value;  // 84

    void NiParticlesData_SetSpeedToAspectSpeed1(float a_value);
};

void Object_141c647a0::NiParticlesData_SetSpeedToAspectSpeed1(float a_value)
{
    value = a_value;
}

// @f4 0x141c647b0  gamebryo/corelibs/nimain/NiParticlesData.h:152
// NiParticlesData_SetSpeedToAspectSpeed2: sets the float at +0x88.
// src: reasoned (name unknown)
struct Object_141c647b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    float    value;  // 88

    void NiParticlesData_SetSpeedToAspectSpeed2(float a_value);
};

void Object_141c647b0::NiParticlesData_SetSpeedToAspectSpeed2(float a_value)
{
    value = a_value;
}

// @f4 0x141c647c0  gamebryo/corelibs/nimain/NiParticlesData.h:103
// NiParticlesData_SetVelocityOrientation: sets or clears flag bit 0 of the 16-bit flags at +0x8c.

struct FlaggedNode
{
    void NiParticlesData_SetVelocityOrientation(bool a_set);

    unsigned char pad00[0x8c];
    uint16_t flags;
};

void FlaggedNode::NiParticlesData_SetVelocityOrientation(bool a_set)
{
    if (a_set) {
        flags |= 1;
    } else {
        flags &= 0xfffe;
    }
}

// @f4 0x142af2ab0  gamebryo/corelibs/niparticle/NiPSysData.cpp:20
namespace ns_init_NiPSysData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysData_ms_RTTI;
extern TypeInfo NiParticlesData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysData type by name.  src: STRING "NiPSysData"
void init_NiPSysData_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysData_ms_RTTI, "NiPSysData", &NiParticlesData_ms_RTTI);
}
}   // namespace ns_init_NiPSysData_ms_RTTI
