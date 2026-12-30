// Functions of gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>
#include <new>
#include "types/NiParticleSystem.h"
#include "NiAVObject.h"
#include "types/NiRTTI.h"

// @f4 0x141c5c770  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:102
namespace ns_BSPSysInheritVelocityModifier_CopyMembers {
struct BSPSysInheritVelocityModifier;
struct Arg1;

struct BSPSysInheritVelocityModifier
{
	char pad00[0x54];
	unsigned int u54;
	unsigned int u58;
	unsigned int fVelocityVariation;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x54];
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

void NiPSysModifier_CopyMembers();

void BSPSysInheritVelocityModifier::CopyMembers(Arg1* apDest)
{
	NiPSysModifier_CopyMembers();
	apDest->u54 = u54;
	apDest->u58 = u58;
	unsigned int u5c2 = fVelocityVariation;
	apDest->u5c = u5c2;
}
}   // namespace ns_BSPSysInheritVelocityModifier_CopyMembers

// @f4 0x141c5c7b0  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:145
uint64_t NiPSysModifier_LoadBinary();
uint64_t NiStream_ReadLinkID(uint64_t);
class DispatchInterface_39 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_57 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_75 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSPSysInheritVelocityModifier_LoadBinary(uint64_t self, uint64_t arStream)
{
    NiPSysModifier_LoadBinary();
    NiStream_ReadLinkID(arStream);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arStream + 0x398);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_39*>(value3)->Invoke(self + 0x54, 4);
    *reinterpret_cast<uint64_t*>(value3 + 0x8) = (*reinterpret_cast<const uint64_t*>(value3 + 0x8) + callResult3);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arStream + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_57*>(value7)->Invoke(self + 0x58, 4);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult4);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arStream + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_75*>(value11)->Invoke(self + 0x5c, 4);
    *reinterpret_cast<uint64_t*>(value11 + 0x8) = (*reinterpret_cast<const uint64_t*>(value11 + 0x8) + callResult5);
    return callResult5;
}

// @f4 0x141c5c850  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:157
namespace ns_BSPSysInheritVelocityModifier_LinkObject {
struct BSPSysInheritVelocityModifier;

struct BSPSysInheritVelocityModifier
{
	char pad00[0x30];
	unsigned __int64 pEmitter;
};

unsigned __int64 NiPSysModifier_LinkObject();
unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

void BSPSysInheritVelocityModifier_LinkObject(BSPSysInheritVelocityModifier* apThis, unsigned __int64 arStream)
{
	unsigned __int64 linkObject = NiPSysModifier_LinkObject();
	unsigned __int64 v0 = linkObject;
	unsigned __int64 objectFromLinkID = NiStream_GetObjectFromLinkID(arStream);
	unsigned __int64 v1 = objectFromLinkID;
	apThis->pEmitter = v1;
}
}   // namespace ns_BSPSysInheritVelocityModifier_LinkObject

// @f4 0x141c5c890  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:167
void NiPSysModifier_RegisterStreamables();

void BSPSysInheritVelocityModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}

// @f4 0x141c5c8a0  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:133
uint64_t NiPSysModifier_SaveBinary();
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSPSysInheritVelocityModifier_SaveBinary(uint64_t self, uint64_t arStream)
{
    NiPSysModifier_SaveBinary();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    reinterpret_cast<DispatchInterface_24*>(arStream)->Invoke(value3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_3e*>(value5)->Invoke(self + 0x54, 4);
    *reinterpret_cast<uint64_t*>(value5 + 0x8) = (*reinterpret_cast<const uint64_t*>(value5 + 0x8) + callResult3);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_5c*>(value9)->Invoke(self + 0x58, 4);
    *reinterpret_cast<uint64_t*>(value9 + 0x8) = (*reinterpret_cast<const uint64_t*>(value9 + 0x8) + callResult4);
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arStream + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_7a*>(value13)->Invoke(self + 0x5c, 4);
    *reinterpret_cast<uint64_t*>(value13 + 0x8) = (*reinterpret_cast<const uint64_t*>(value13 + 0x8) + callResult5);
    return callResult5;
}

// @f4 0x141c5caa0  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:24
struct BSFixedString;
struct InheritVelocityModifier;

extern "C" {
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char atexit_BSFixedString_QEmptyString_empty;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern const char BSPSysInheritVelocityModifier_vftable;
extern BSFixedString BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(BSFixedString* str, const char* value);
void atexit_atonexit(void* arg);
void NiPSysModifier_ctor_BSFixedString(InheritVelocityModifier* self, const BSFixedString* name, int count);
}

struct Vector {
    float x;
    float y;
    float z;

    inline Vector() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
};

struct InheritVelocityModifier {
    const void* dispatch;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Vector unk38;
    Vector unk44;
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
};

InheritVelocityModifier* BSPSysInheritVelocityModifier_ctor(InheritVelocityModifier* self)
{
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }
    NiPSysModifier_ctor_BSFixedString(self, &BSFixedString_QEmptyString_empty, 1000);
    self->dispatch = &BSPSysInheritVelocityModifier_vftable;
    self->unk30 = 0;
    self->unk38.Vector::Vector();
    self->unk44.Vector::Vector();
    self->unk50 = 3.4028234663852886e38f;
    self->unk54 = 1.0f;
    self->unk58 = 1.0f;
    self->unk5c = 0.0f;
    return self;
}

// @f4 0x141c5cba0  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:33
struct C {
    long long unk00, unk08, unk10, unk18, unk20, unk28;
    long long value;                 // 0x30
};

// src: reasoned - trivial 8-byte field setter at offset 0x30
void BSPSysInheritVelocityModifier_SetEmitter(C* self, long long value)
{
    self->value = value;
}

// @f4 0x141c5cc70  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:62
namespace ns_BSPSysInheritVelocityModifier_Initialize {
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSPSysInheritVelocityModifier@@); compared fields from this function
class BSPSysInheritVelocityModifier {
public:
    virtual ~BSPSysInheritVelocityModifier();

    void* unk08;
    void* m_kName_pData;
    void* unk18;
    NiParticleSystem* m_pkTarget;
    void* unk28;
    NiAVObject* pEmitter;
    NiPoint3 value38;   // 38
    NiPoint3 value44;   // 44
    float value50;      // 50
    float value54;      // 54
    float value58;      // 58
    float value5C;      // 5C
};

// src: modding community (NiParticleInfo: velocity first, 0x20 bytes each)
struct NiParticleInfo {
    NiPoint3 velocity;  // 00
    uint8_t unk0C[0x14];
};

// src: modding community (NiPSysData: its particle infos at +0x90)
struct NiPSysData {
    uint8_t unk00[0x90];
    NiParticleInfo* m_pkParticleInfo;  // 90
};

// src: modding community (NiClamp, inlined)
inline float Clamp(float value, float low, float high)
{
    if (value > high) {
        return high;
    }
    if (!(value >= low)) {
        return low;
    }
    return value;
}

// src: modding community (NiPoint3 arithmetic, inlined)
inline NiPoint3 operator*(const NiPoint3& point, float scale)
{
    NiPoint3 result = { point.x * scale, point.y * scale, point.z * scale };
    return result;
}

inline NiPoint3 operator+(const NiPoint3& point, const NiPoint3& other)
{
    NiPoint3 result = { point.x + other.x, point.y + other.y, point.z + other.z };
    return result;
}

float BSRandom_Float(float low, float high);  // a random number in [low, high] (NiRandom-style)

// src: modding community (NiPSysModifier::Initialize(data, index), slot 41, overridden by BSPSysInheritVelocityModifier)
// and RTTI. With the chance at +0x54 (percent), adds the velocity at +0x44 times a random factor around +0x58 (varied by
// the fraction at +0x5C, the low end clamped to [0, FLT_MAX]) to the new particle's velocity.
void Initialize(BSPSysInheritVelocityModifier* modifier, NiPSysData* apData, unsigned short ausNewParticle)
{
    NiPoint3& velocity = apData->m_pkParticleInfo[ausNewParticle].velocity;
    if (!(BSRandom_Float(0.0f, 100.0f) >= modifier->value54)) {
        float variation = modifier->value58 * modifier->value5C;
        float low = modifier->value58 - variation;
        float clamped = Clamp(low, 0.0f, FLT_MAX);
        float factor = BSRandom_Float(clamped, modifier->value58 + variation);
        velocity = velocity + modifier->value44 * factor;
    }
}
}   // namespace ns_BSPSysInheritVelocityModifier_Initialize

// @f4 0x141c5cd30  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:77
namespace ns_BSPSysInheritVelocityModifier_HandleReset {
struct BSPSysInheritVelocityModifier;

struct BSPSysInheritVelocityModifier
{
	char pad00[0x44];
	float CurrentVelocity_x;
	float CurrentVelocity_y;
	float CurrentVelocity_z;
	unsigned int fPreviousUpdateTime;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void BSPSysInheritVelocityModifier_HandleReset(BSPSysInheritVelocityModifier* apThis)
{
	apThis->fPreviousUpdateTime = 0x7f7fffff;
	apThis->CurrentVelocity_x = NiPoint3_ZERO;
	apThis->CurrentVelocity_y = NiPoint3_ZERO_y;
	float v0 = NiPoint3_ZERO_z;
	apThis->CurrentVelocity_z = v0;
}
}   // namespace ns_BSPSysInheritVelocityModifier_HandleReset

// @f4 0x141c5cd70  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:113
namespace ns_BSPSysInheritVelocityModifier_ProcessClone {
class NiObject;
class NiAVObject;
class NiCloningProcess;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name)
class NiPSysModifier {
public:
    virtual ~NiPSysModifier();
    virtual void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk08[0x30 - 0x08];
};

// src: PC_PDB_2019 (class and member names)
class BSPSysInheritVelocityModifier : public NiPSysModifier {
public:
    virtual void ProcessClone(NiCloningProcess& arCloning);

    NiAVObject* pEmitter;   // +0x30
    float afRest[10];
};

// src: PC_PDB_2019 0x141c5cd70
void BSPSysInheritVelocityModifier::ProcessClone(NiCloningProcess& arCloning)
{
    NiPSysModifier::ProcessClone(arCloning);
    NiObject* pkClone = nullptr;
    arCloning.m_kCloneMap.GetAt(reinterpret_cast<NiObject*>(this), pkClone);
    BSPSysInheritVelocityModifier* pkDest = reinterpret_cast<BSPSysInheritVelocityModifier*>(pkClone);
    NiObject* pkClonedEmitter = nullptr;
    arCloning.m_kCloneMap.GetAt(reinterpret_cast<NiObject*>(pEmitter), pkClonedEmitter);
    pkDest->pEmitter = reinterpret_cast<NiAVObject*>(pkClonedEmitter);
}
}   // namespace ns_BSPSysInheritVelocityModifier_ProcessClone

// @f4 0x141c5ce80  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:128
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysInheritVelocityModifier_CreateObject();

void CreateNS_BSPSysInheritVelocityModifier_Create(void)
{
    BSPSysInheritVelocityModifier_CreateObject();
    return;
}

// @f4 0x141c5ce90
namespace ns_BSPSysInheritVelocityModifier_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiPSysModifier_dtor(void* object);

// src: RTTI (BSPSysInheritVelocityModifier, vtable slot 0 is its scalar deleting destructor)
class BSPSysInheritVelocityModifier
{
public:
	virtual ~BSPSysInheritVelocityModifier() { NiPSysModifier_dtor(this); }

	void* BSPSysInheritVelocityModifier_scalar_deleting_dtor(unsigned int flags);
};

void* BSPSysInheritVelocityModifier::BSPSysInheritVelocityModifier_scalar_deleting_dtor(unsigned int flags)
{
	this->BSPSysInheritVelocityModifier::~BSPSysInheritVelocityModifier();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSPSysInheritVelocityModifier_scalar_deleting_dtor

// @f4 0x141c5cf30  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.h:26
namespace ns_BSPSysInheritVelocityModifier_GetRTTI {
extern const NiRTTI BSPSysInheritVelocityModifier_ms_RTTI;

class BSPSysInheritVelocityModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysInheritVelocityModifier::GetRTTI() const
{
    return &BSPSysInheritVelocityModifier_ms_RTTI;
}
}   // namespace ns_BSPSysInheritVelocityModifier_GetRTTI

// @f4 0x141c5cf40  gamebryo/corelibs/niparticle/NiParticleInfo.h:44
struct Value
{
    uint32_t elements[3];
};

void NiParticleInfo_SetVelocity(Value* destination, const Value* source)
{
    *destination = *source;
}

// @f4 0x142af2470  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:17
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysInheritVelocityModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysInheritVelocityModifier type by name.  src: STRING "BSPSysInheritVelocityModifier"
void init_BSPSysInheritVelocityModifier_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysInheritVelocityModifier_ms_RTTI, "BSPSysInheritVelocityModifier", &NiPSysModifier_ms_RTTI);
}
