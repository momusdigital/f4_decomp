// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x141ef1920  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier.cpp:16
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbPoweredRagdollControlsModifier_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
// The kinds of behavior nodes.  src: modding community (Havok headers)
enum hkbNodeType {
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_FIRST_GENERATOR = 1,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = HKB_NODE_TYPE_FIRST_GENERATOR,
    // src: reasoned (the value the constructor passes)
    HKB_NODE_TYPE_POWERED_RAGDOLL_CONTROLS_MODIFIER = 0x55
};
class hkbNode : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbNode(hkbNodeType nodeType);
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
    HK_FORCE_INLINE hkbModifier(hkbNodeType nodeType) : hkbNode(nodeType), m_enable(true) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
    HK_FORCE_INLINE hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};
class hkbBoneWeightArray : public hkReferencedObject {
};
// How hard the powered ragdoll drives toward the pose.  src: modding community (Havok headers)
struct __declspec(align(16)) hkbPoweredRagdollControlData {
    HK_FORCE_INLINE hkbPoweredRagdollControlData() :
        m_maxForce(50.0f), m_tau(0.8f), m_damping(1.0f), m_proportionalRecoveryVelocity(2.0f),
        m_constantRecoveryVelocity(1.0f)
    {
    }
    float m_maxForce;                         // +00
    float m_tau;                              // +04
    float m_damping;                          // +08
    float m_proportionalRecoveryVelocity;     // +0C
    float m_constantRecoveryVelocity;         // +10
};
// How the world-from-model transform is found for a ragdoll.  src: modding community (Havok headers)
struct hkbWorldFromModelModeData {
    // src: reasoned
    enum WorldFromModelMode {
        WORLD_FROM_MODEL_MODE_USE_OLD = 0,
        WORLD_FROM_MODEL_MODE_USE_INPUT = 1,
        WORLD_FROM_MODEL_MODE_COMPUTE = 2,
        WORLD_FROM_MODEL_MODE_NONE = 3,
        WORLD_FROM_MODEL_MODE_RAGDOLL = 4
    };
    HK_FORCE_INLINE hkbWorldFromModelModeData() {}
    short m_poseMatchingBone0;                            // +00
    short m_poseMatchingBone1;                            // +02
    short m_poseMatchingBone2;                            // +04
    hkEnum<WorldFromModelMode, signed char> m_mode;       // +06
};

// Drives the powered ragdoll toward the incoming pose.
// src: PC_PDB_2019 (class name, field names and types of 0x141ef1920)
class hkbPoweredRagdollControlsModifier : public hkbModifier {
public:
    hkbPoweredRagdollControlsModifier();

    hkbPoweredRagdollControlData m_controlData;                         // +60
    hkRefPtr<hkbBoneIndexArray> m_bones;                                // +80
    hkbWorldFromModelModeData m_worldFromModelModeData;                 // +88
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;                         // +90
    float m_animationBlendFraction;                                     // +98
};

// Sets the default drive; the modifier is marked as one that keeps internal state.
// src: PC_PDB_2019 0x141ef1920
hkbPoweredRagdollControlsModifier::hkbPoweredRagdollControlsModifier() :
    hkbModifier(HKB_NODE_TYPE_POWERED_RAGDOLL_CONTROLS_MODIFIER), m_bones(0), m_boneWeights(0),
    m_animationBlendFraction(0.0f)
{
    m_userData |= 1;
    m_worldFromModelModeData.m_mode = hkbWorldFromModelModeData::WORLD_FROM_MODEL_MODE_NONE;
    m_worldFromModelModeData.m_poseMatchingBone0 = -1;
    m_worldFromModelModeData.m_poseMatchingBone1 = -1;
    m_worldFromModelModeData.m_poseMatchingBone2 = -1;
}
}   // namespace ns_hkbPoweredRagdollControlsModifier_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ef1c90  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier.cpp:84
namespace ns_hkbPoweredRagdollControlsModifier_dtor {
struct hkbPoweredRagdollControlsModifier;

class hkbBoneIndexArray;
class hkbBoneWeightArray;
struct hkbPoweredRagdollControlsModifier
{
    void* m0;
    uint8_t pad8[0x78];
    hkbBoneIndexArray* m_bones;
    uint8_t pad88[0x8];
    hkbBoneWeightArray* m_boneWeights;
};

extern unsigned char hkbPoweredRagdollControlsModifier_vftable[];
void hkbNode_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbPoweredRagdollControlsModifier_dtor(hkbPoweredRagdollControlsModifier* apArg1)
{
    apArg1->m0 = hkbPoweredRagdollControlsModifier_vftable;
    void* p90 = (&apArg1->m_boneWeights)[0];
    if (p90 != 0)
    {
        HkRemoveReference(p90);
    }
    apArg1->m_boneWeights = 0;
    void* p80 = (&apArg1->m_bones)[0];
    if (p80 != 0)
    {
        HkRemoveReference(p80);
    }
    apArg1->m_bones = 0;
    hkbNode_dtor(apArg1);
}
}   // namespace ns_hkbPoweredRagdollControlsModifier_dtor

// @f4 0x141ef1d60  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier.cpp:88
namespace ns_hkbPoweredRagdollControlsModifier_collectBindables {
struct hkbBindableCollector;
struct hkbPoweredRagdollControlsModifier;
struct hkbBoneWeightArray;
struct hkbBoneIndexArray;

struct hkbBindableCollector
{
    virtual void collectBindable(void*);
};

struct hkbPoweredRagdollControlsModifier
{
    uint8_t pad0[0x80];
    hkbBoneIndexArray* m_bones; // +0x80
    uint8_t pad88[0x8];
    hkbBoneWeightArray* m_boneWeights; // +0x90
};

struct hkbBoneWeightArray
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables(hkbBindableCollector*);
};

struct hkbBoneIndexArray
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables(hkbBindableCollector*);
};


void hkbPoweredRagdollControlsModifier_collectBindables(hkbPoweredRagdollControlsModifier* apArg1, hkbBindableCollector& collector)
{
    collector.collectBindable(apArg1);
    if (apArg1->m_boneWeights != 0)
    {
        apArg1->m_boneWeights->collectBindables(&collector);
    }
    if (apArg1->m_bones != 0)
    {
        apArg1->m_bones->collectBindables(&collector);
    }
}
}   // namespace ns_hkbPoweredRagdollControlsModifier_collectBindables

// @f4 0x141ef1dc0  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier.cpp:105
namespace ns_hkbPoweredRagdollControlsModifier_isValid {
class hkbCharacter;
struct hkbPoweredRagdollControlsModifier;
struct hkbBoneIndexArray;
struct hkbBoneWeightArray;

class hkbVariableBindingSet;
struct hkbPoweredRagdollControlsModifier
{
    uint8_t pad0[0x10];
    hkbVariableBindingSet* m_variableBindingSet; // +0x10
    uint8_t pad18[0x68];
    hkbBoneIndexArray* m_bones; // +0x80
    short m_worldFromModelModeData_m_poseMatchingBone0; // +0x88
    short m_worldFromModelModeData_m_poseMatchingBone1; // +0x8a
    short m_worldFromModelModeData_m_poseMatchingBone2; // +0x8c
    unsigned char m_worldFromModelModeData_m_mode; // +0x8e
    uint8_t pad8f[0x1];
    hkbBoneWeightArray* m_boneWeights; // +0x90
};

struct hkbBoneIndexArray
{
    uint8_t pad0[0x38];
    int m_boneIndices_m_size; // +0x38
};

struct hkbBoneWeightArray
{
    uint8_t pad0[0x38];
    int m_boneWeights_m_size; // +0x38
};

void hkStringPtr_operator_assign_char(void*, const char*);
void* hkbVariableBindingSet_findBindingByMemberPath(void*, const char*);

unsigned char hkbPoweredRagdollControlsModifier_isValid(const hkbPoweredRagdollControlsModifier* apArg1, const hkbCharacter* character, void* errorString)
{
    void* value2;
    void* value7;
    unsigned char value8;
    unsigned char value9;
    void* value;
    unsigned char value11;
    if (apArg1->m_worldFromModelModeData_m_mode == 2)
    {
        unsigned char value3;
        void* value4;
        if (apArg1->m_worldFromModelModeData_m_poseMatchingBone0 < 0)
        {
            value = apArg1->m_variableBindingSet;
            if (!(apArg1->m_variableBindingSet == 0 || (hkbVariableBindingSet_findBindingByMemberPath(apArg1->m_variableBindingSet, "worldFromModelModeData/poseMatchingBone0")) == 0))
            {
                value2 = value;
                goto L_58;
            }
            value3 = 0;
            value4 = value;
        }
        else
        {
            value2 = apArg1->m_variableBindingSet;
            L_58: ;
            value3 = 1;
            value4 = value2;
        }
        unsigned char value5;
        if (apArg1->m_worldFromModelModeData_m_poseMatchingBone1 < 0)
        {
            if (!(value4 == 0 || (hkbVariableBindingSet_findBindingByMemberPath(value4, "worldFromModelModeData/poseMatchingBone1")) == 0))
            {
                goto L_83;
            }
            value5 = 0;
        }
        else
        {
            L_83: ;
            value5 = 1;
        }
        unsigned char value6;
        if (apArg1->m_worldFromModelModeData_m_poseMatchingBone2 < 0)
        {
            if (!(value4 == 0 || (hkbVariableBindingSet_findBindingByMemberPath(value4, "worldFromModelModeData/poseMatchingBone2")) == 0))
            {
                goto L_ad;
            }
            value6 = 0;
        }
        else
        {
            L_ad: ;
            value6 = 1;
        }
        if (((value6 + value5) + value3) < 3)
        {
            hkStringPtr_operator_assign_char(errorString, "You must specify all three pose matching bones.");
            return false;
        }
        if (apArg1->m_worldFromModelModeData_m_poseMatchingBone0 == -1 || apArg1->m_worldFromModelModeData_m_poseMatchingBone0 != apArg1->m_worldFromModelModeData_m_poseMatchingBone1)
        {
            if (apArg1->m_worldFromModelModeData_m_poseMatchingBone1 == -1 || apArg1->m_worldFromModelModeData_m_poseMatchingBone1 != apArg1->m_worldFromModelModeData_m_poseMatchingBone2)
            {
                if (!(apArg1->m_worldFromModelModeData_m_poseMatchingBone2 != -1 && apArg1->m_worldFromModelModeData_m_poseMatchingBone2 == apArg1->m_worldFromModelModeData_m_poseMatchingBone0))
                {
                    value7 = value4;
                    goto L_132;
                }
            }
        }
        hkStringPtr_operator_assign_char(errorString, "Each pose matching bone must be unique.");
        value11 = 0;
    }
    else
    {
        value7 = apArg1->m_variableBindingSet;
        L_132: ;
        if (apArg1->m_bones == 0 || apArg1->m_bones->m_boneIndices_m_size <= 0)
        {
            if (!(value7 != 0 && (hkbVariableBindingSet_findBindingByMemberPath(value7, "bones")) != 0))
            {
                goto L_162;
            }
        }
        value8 = 1;
        goto L_165;
        L_162: ;
        value8 = 0;
        L_165: ;
        if (apArg1->m_boneWeights == 0 || apArg1->m_boneWeights->m_boneWeights_m_size <= 0)
        {
            if (!(value7 != 0 && (hkbVariableBindingSet_findBindingByMemberPath(value7, "boneWeights")) != 0))
            {
                goto L_194;
            }
        }
        value9 = 1;
        goto L_196;
        L_194: ;
        value9 = 0;
        L_196: ;
        unsigned char value10;
        if (value8 != 0 && value9 != 0)
        {
            hkStringPtr_operator_assign_char(errorString, "You cannot specify both m_bones and m_boneWeights.  Note that m_boneWeights is deprecated.");
            value10 = 0;
        }
        else
        {
            value10 = 1;
        }
        value11 = value10;
    }
    return value11;
}
}   // namespace ns_hkbPoweredRagdollControlsModifier_isValid

// @f4 0x141ef1f90  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier.cpp:159
namespace ns_hkbPoweredRagdollControlsModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbPoweredRagdollControlsModifier_ctor(uint64_t, uint64_t);

void hkbPoweredRagdollControlsModifier_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xa0));
  if (value1 == 0) {
    return;
  }
  hkbPoweredRagdollControlsModifier_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbPoweredRagdollControlsModifier_cloneNode

// @f4 0x141ef1fe0  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier.cpp:164
void hkbRagdollModifierUtils_poweredRagdollControlsModifierModify(void*, void*, void*);

void hkbPoweredRagdollControlsModifier_modify(void* apArg1, void* apArg2, void* apArg3)
{
    hkbRagdollModifierUtils_poweredRagdollControlsModifierModify(apArg1, apArg3, apArg3);
}

// @f4 0x141ef1ff0  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier.cpp:71
namespace ns_hkbPoweredRagdollControlsModifier_ctor_hkFinishLoadedObjectFlag {

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_30[0x30 - 0x08];
    unsigned __int64 m_flags;
    unsigned char m_padding38_43[0x43 - 0x38];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag);
    unsigned char m_padding50_60[0x60 - 0x50];
};

inline hkbModifier::hkbModifier(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkbPoweredRagdollControlsModifier : public hkbModifier
{
public:
    hkbPoweredRagdollControlsModifier(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x141ef1ff0
hkbPoweredRagdollControlsModifier::hkbPoweredRagdollControlsModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0x55;
    }
    m_flags |= 1;
}
}   // namespace ns_hkbPoweredRagdollControlsModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef2060  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier.h:28
namespace ns_hkbPoweredRagdollControlsModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbPoweredRagdollControlsModifier_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbPoweredRagdollControlsModifier_operator_new

// @f4 0x141ef2090  Havok/behavior/behavior/modifier/ragdoll/hkbPoweredRagdollControlsModifier.h:28
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbPoweredRagdollControlsModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ef20e0
namespace ns_hkbPoweredRagdollControlsModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbPoweredRagdollControlsModifier_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbPoweredRagdollControlsModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbPoweredRagdollControlsModifier_scalar_deleting_dtor
