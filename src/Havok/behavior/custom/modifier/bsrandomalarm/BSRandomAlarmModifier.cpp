// Functions of Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "havok_base.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkbBehaviorGraphData.h"
#include "types/hkbCharacterSetup.h"
#include "shared/hkPseudoRandomGenerator.h"

// @f4 0x141f72670  Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier.cpp:27
namespace ns_BSRandomAlarmModifier_ctor {
struct BSRandomAlarmModifier;

class hkbEventPayload;
struct BSRandomAlarmModifier
{
    void* m0;
    uint8_t pad8[0x28];
    __int64 m_userData;
    uint8_t pad38[0x18];
    unsigned char m_enable;
    uint8_t pad51[0x7];
    int m_alarmTimeSecondsMin;
    int m_alarmTimeSecondsMax;
    unsigned int m_alarmEvent_m_id;
    uint8_t pad64[0x4];
    hkbEventPayload* m_alarmEvent_m_payload;
    unsigned char m_resetAlarm;
    uint8_t pad71[0x3];
    int m_secondsRemaining;
};

extern unsigned char BSRandomAlarmModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* BSRandomAlarmModifier_ctor(BSRandomAlarmModifier* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x7b);
    apArg1->m_enable = 1;
    (&apArg1->m_alarmTimeSecondsMax)[0] = 0x3f800000;
    apArg1->m0 = BSRandomAlarmModifier_vftable;
    (&apArg1->m_alarmTimeSecondsMin)[0] = 0;
    apArg1->m_alarmEvent_m_payload = 0;
    apArg1->m_alarmEvent_m_id = 0xffffffff;
    (&apArg1->m_resetAlarm)[0] = 0;
    apArg1->m_userData |= 2;
    apArg1->m_secondsRemaining = 0;
    return apArg1;
}
}   // namespace ns_BSRandomAlarmModifier_ctor

// @f4 0x141f726d0  Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier.cpp:37
namespace ns_BSRandomAlarmModifier_ctor_hkFinishLoadedObjectFlag {
// BSRandomAlarmModifier vtable.  src: RTTI (??_7BSRandomAlarmModifier@@6B@)
extern "C" char BSRandomAlarmModifier_vftable[];

// The base node constructor.  src: traced callee
extern "C" void hkbNode_ctor_hkFinishLoadedObjectFlag(void* self, int nArg);

// The constructor argument record.  src: reasoned name
struct hkFinishLoadedObjectFlag {
    int m_finishing;   // +0x00
};

// The random alarm modifier.  src: RTTI (BSRandomAlarmModifier)
struct BSRandomAlarmModifier {
    void* m_pVTable;          // +0x00
    uint8_t m_pad08[0x28];
    uint64_t m_uFlags30;      // +0x30
    uint8_t m_pad38[0x0b];
    uint8_t m_ucField43;      // +0x43
    uint8_t m_pad44[0x30];
    uint32_t m_uField74;      // +0x74
};

// Initialises the random alarm modifier.  src: RTTI (BSRandomAlarmModifier)
BSRandomAlarmModifier* BSRandomAlarmModifier_ctor_hkFinishLoadedObjectFlag(BSRandomAlarmModifier* self,
                                     hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, flag.m_finishing);

    self->m_uFlags30 |= 2;
    self->m_pVTable = BSRandomAlarmModifier_vftable;
    self->m_uField74 = 0;

    if (flag.m_finishing)
        self->m_ucField43 = 0x82;

    return self;
}
}   // namespace ns_BSRandomAlarmModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f72720  Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier.cpp:63
namespace ns_BSRandomAlarmModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSRandomAlarmModifier_ctor_2(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x78);
    return mem ? BSRandomAlarmModifier_ctor_2(mem, arg) : 0;
}
}   // namespace ns_BSRandomAlarmModifier_cloneNode

// @f4 0x141f72770  Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier.cpp:70
class BSRandomAlarmModifier;

float BSRandomAlarmModifier_ChooseNewRandomNumber(BSRandomAlarmModifier* object);

// src: RTTI (slot 7 of BSRandomAlarmModifier's vtable); the function's name is not known. Picks the next alarm time
// with BSRandomAlarmModifier_ChooseNewRandomNumber and stores it at +0x74.
void BSRandomAlarmModifier_activate(BSRandomAlarmModifier* object)
{
    *reinterpret_cast<float*>(reinterpret_cast<char*>(object) + 0x74) = BSRandomAlarmModifier_ChooseNewRandomNumber(object);
}

// @f4 0x141f72910  Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier.cpp:55
namespace ns_BSRandomAlarmModifier_ctor_2 {
// Compares and exchanges when equal.  src: reasoned name
extern "C" long _InterlockedCompareExchange(volatile long*, long, long);

// The hkbModifier vtable.  src: RTTI
extern "C" char hkbModifier_vftable[];
// The BSRandomAlarmModifier vtable.  src: RTTI
extern "C" char BSRandomAlarmModifier_vftable[];

// The base copy constructor.  src: reasoned name
extern "C" void hkbNode_ctor(void* aSelf, const void* aOther);

// The two 16-bit halves of the reference count.  src: reasoned name
struct RefParts
{
    unsigned short m_usRefs;     // +0x00
    unsigned short m_usHandles;  // +0x02
};

// The reference-count dword.  src: reasoned name
union RefCount
{
    volatile long m_iValue;
    RefParts m_parts;
};

// A reference-counted object.  src: reasoned name
struct hkbEventPayload
{
    void** m_pVtable;  // +0x00
    RefCount m_count;  // +0x08
};

// Adds one smart reference.  src: reasoned name
static __forceinline void AddRef(hkbEventPayload* aObject)
{
    if (aObject->m_count.m_parts.m_usHandles != 0)
    {
        for (;;)
        {
            unsigned int old = (unsigned int)aObject->m_count.m_iValue;
            unsigned int next = (old & 0xFFFF0000u) | ((old + 1) & 0xFFFFu);
            if (_InterlockedCompareExchange(&aObject->m_count.m_iValue, (long)next, (long)old) == (long)old)
                break;
        }
    }
}

// Drops one smart reference.  src: reasoned name
static __forceinline void ReleaseRef(hkbEventPayload* aObject)
{
    if (aObject->m_count.m_parts.m_usHandles != 0)
    {
        unsigned int next;
        for (;;)
        {
            unsigned int old = (unsigned int)aObject->m_count.m_iValue;
            next = (old & 0xFFFF0000u) | ((old - 1) & 0xFFFFu);
            if (_InterlockedCompareExchange(&aObject->m_count.m_iValue, (long)next, (long)old) == (long)old)
                break;
        }
        if ((next & 0xFFFFu) == 0)
            ((void (__fastcall**)(hkbEventPayload*))aObject->m_pVtable)[3](aObject);
    }
}

// Assigns the smart pointer.  src: reasoned name
static __forceinline void AssignPtr(hkbEventPayload** aSlot, hkbEventPayload* aValue)
{
    if (aValue != NULL)
        AddRef(aValue);
    hkbEventPayload* old = *aSlot;
    if (old != NULL)
        ReleaseRef(old);
    *aSlot = aValue;
}

// The modifier being copied.  src: reasoned name
struct BSRandomAlarmModifier
{
    void* m_pVtable;                 // +0x00
    char pad08[0x30 - 0x08];
    unsigned long long m_uiFlags30;  // +0x30
    char pad38[0x50 - 0x38];
    unsigned char m_uc50;            // +0x50
    char pad51[0x58 - 0x51];
    int m_i58;                       // +0x58
    int m_i5C;                       // +0x5C
    int m_i60;                       // +0x60
    hkbEventPayload* m_p68;                // +0x68
    unsigned char m_uc70;            // +0x70
    char pad71[0x74 - 0x71];
    int m_i74;                       // +0x74
};

// Copies the modifier.
// src: reasoned name
BSRandomAlarmModifier* BSRandomAlarmModifier_ctor_2(BSRandomAlarmModifier* self, const BSRandomAlarmModifier* mod, void* aUnused)
{
    hkbNode_ctor(self, mod);
    self->m_pVtable = hkbModifier_vftable;
    self->m_uc50 = mod->m_uc50;
    self->m_pVtable = BSRandomAlarmModifier_vftable;
    self->m_i58 = mod->m_i58;
    self->m_i5C = mod->m_i5C;
    self->m_i60 = mod->m_i60;
    self->m_p68 = NULL;
    AssignPtr(&self->m_p68, mod->m_p68);
    self->m_uc70 = mod->m_uc70;
    self->m_i74 = mod->m_i74;
    self->m_uiFlags30 |= 2;
    return self;
}
}   // namespace ns_BSRandomAlarmModifier_ctor_2

// @f4 0x141f72a00  Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier.cpp:124
namespace ns_BSRandomAlarmModifier_ChooseNewRandomNumber {
extern const float real_3f800000;

class hkbGeneratorSyncInfo;
struct hkbNodeInfo;


class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
    hkBool m_enable;
    hkBool m_padModifier[3];
};


class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkPseudoRandomGenerator* getPseudoRandomGenerator() const { return m_pseudoRandomGenerator; }

private:
    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const { return m_behaviorGraph; }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    class hkbRagdollDriver* m_ragdollDriver;
    class hkbRagdollInterface* m_ragdollInterface;
    class hkbCharacterControllerDriver* m_characterControllerDriver;
    class hkbFootIkDriver* m_footIkDriver;
    class hkbHandIkDriver* m_handIkDriver;
    class hkbDockingDriver* m_dockingDriver;
    class hkbAiControlDriver* m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior ? m_rootBehavior : m_character->getBehaviorGraph(); }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

class BSRandomAlarmModifier : public hkbModifier
{
protected:
    float ChooseNewRandomNumber(const hkbContext& context);

private:
    float m_minTime;
    float m_maxTime;
};

// src: PC_PDB_2019 0x141f72a00
float BSRandomAlarmModifier::ChooseNewRandomNumber(const hkbContext& arContext)
{
    float alarmTime = real_3f800000;
    const hkbBehaviorGraph* behavior = arContext.getRootBehavior();
    hkPseudoRandomGenerator* random = behavior ? behavior->getPseudoRandomGenerator() : nullptr;
    if (random && m_minTime >= 0.0f && m_maxTime >= 0.0f && !(m_minTime > m_maxTime))
        alarmTime = random->getRandRange(m_minTime, m_maxTime);
    return alarmTime;
}
}   // namespace ns_BSRandomAlarmModifier_ChooseNewRandomNumber

// @f4 0x141f72a60
namespace ns_BSRandomAlarmModifier_dtor {
// A reference-counted object: a virtual table, then one 32-bit word that packs the
// reference count in its low half and the allocation flags in its high half.
// src: reasoned name (Havok-style reference count word)
class hkbEventPayload {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void getClassType();   // +0x10
    virtual void Destroy();     // +0x18 releases the object when the last reference goes

    union RefCountWord {
        uint32_t value;                 // +0x08 the whole word the atomics compare and swap
        struct {
            uint16_t referenceCount;    // +0x08 number of owning references
            uint16_t memSizeAndFlags;   // +0x0A allocation size and flags, zero for static objects
        };
    };
    RefCountWord refCount;   // +0x08
};

// The owner keeps its reference-counted child at offset 0x68.
class BSRandomAlarmModifier {
public:
    uint8_t unk00[0x68];
    hkbEventPayload* m_alarmEvent_m_payload;   // +0x68
};

// Releases the owner after the child reference is dropped.  src: reasoned name
void hkbNode_dtor(BSRandomAlarmModifier* owner);

extern "C" long _InterlockedCompareExchange(long volatile* value, long exchange, long comparand);

void BSRandomAlarmModifier_dtor(BSRandomAlarmModifier* owner)
{
    hkbEventPayload* child = owner->m_alarmEvent_m_payload;
    if (child != 0) {
        if (child->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = child->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&child->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                child->Destroy();
        }
    }
    owner->m_alarmEvent_m_payload = nullptr;
    hkbNode_dtor(owner);
}
}   // namespace ns_BSRandomAlarmModifier_dtor

// @f4 0x141f72ac0  Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier.h:25
namespace ns_BSRandomAlarmModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSRandomAlarmModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSRandomAlarmModifier_operator_new

// @f4 0x141f72af0  Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier.h:25
namespace ns_BSRandomAlarmModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSRandomAlarmModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSRandomAlarmModifier_operator_delete

// @f4 0x141f72b40
namespace ns_BSRandomAlarmModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



class hkbEventPayload
{
public:
	virtual void v0();
	virtual void v1();
	virtual void getClassType();
	virtual void Destroy();

	union
	{
		volatile long state;        // 0x08
		struct
		{
			uint16_t count;
			uint16_t extra;
		};
	};

	void Release() throw()
	{
		if (extra)
		{
			long old, desired;
			do
			{
				old = state;
				desired = old ^ (((old - 1) ^ old) & 0xffff);
			} while (_InterlockedCompareExchange(&state, desired, old) != old);
			if ((desired & 0xffff) == 0)
				Destroy();
		}
	}
};


class BSRandomAlarmModifier : public hkReferencedObject
{
public:
	void* BSRandomAlarmModifier_scalar_deleting_dtor(uint32_t flags);

	char pad10[0x58];
	hkbEventPayload* shared;       // 0x68
	char pad70[8];
};

void hkbNode_dtor(BSRandomAlarmModifier* self) throw();

void* BSRandomAlarmModifier::BSRandomAlarmModifier_scalar_deleting_dtor(uint32_t flags)
{
	hkbEventPayload* s = shared;
	if (s)
		s->Release();
	shared = 0;
	hkbNode_dtor(this);
	if (flags & 1)
		operator delete(this, sizeof(*this));
	return this;
}
}   // namespace ns_BSRandomAlarmModifier_scalar_deleting_dtor
