// Functions of Havok/behavior/behavior/transitioneffect/hkbTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "shared/hkbGeneratorPartitionInfo.h"
#include "havok_base.h"

// @f4 0x1419bdb10  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.cpp:60
namespace ns_hkbTransitionEffect_ctor_hkbNodeType {
enum hkbNodeType
{
    HKB_NODE_TYPE_INVALID = 0
};

class hkbNode
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();

    char m_nodeState[0x48];
};


class hkbGeneratorSyncInfo;

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkbNodeType nodeType) : hkbNode(nodeType), m_syncInfo(0) {}
    virtual ~hkbGenerator();

    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[8];
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    enum SelfTransitionMode
    {
        SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0,
        SELF_TRANSITION_MODE_CONTINUE,
        SELF_TRANSITION_MODE_RESET,
        SELF_TRANSITION_MODE_BLEND
    };

    enum EventMode
    {
        EVENT_MODE_DEFAULT = 0,
        EVENT_MODE_PROCESS_ALL,
        EVENT_MODE_IGNORE_FROM_GENERATOR,
        EVENT_MODE_IGNORE_TO_GENERATOR
    };

    hkbTransitionEffect(hkbNodeType nodeType);
    virtual ~hkbTransitionEffect();

    hkEnum<SelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkEnum<EventMode, hkInt8> m_eventMode;
    hkEnum<EventMode, hkInt8> m_defaultEventMode;
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

// src: PC_PDB_2019 0x1419bdb10
hkbTransitionEffect::hkbTransitionEffect(hkbNodeType nodeType)
    : hkbGenerator(nodeType),
      m_selfTransitionMode(SELF_TRANSITION_MODE_BLEND),
      m_eventMode(EVENT_MODE_DEFAULT),
      m_defaultEventMode(EVENT_MODE_IGNORE_FROM_GENERATOR),
      m_fromGenerator(0),
      m_toGenerator(0)
{
}
}   // namespace ns_hkbTransitionEffect_ctor_hkbNodeType

// @f4 0x1419bdb80  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.cpp:71
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbTransitionEffect_ctor {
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
class hkbNode : public hkbBindable {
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
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};

// A generator that blends between two others during a transition.  src: PC_PDB_2019 (class name, field names and types of 0x1419bdb80)
class hkbTransitionEffect : public hkbGenerator {
public:
    enum SelfTransitionMode { SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0, SELF_TRANSITION_MODE_CONTINUE = 1, SELF_TRANSITION_MODE_RESET = 2, SELF_TRANSITION_MODE_BLEND = 3 };
    enum EventMode { EVENT_MODE_DEFAULT = 0, EVENT_MODE_PROCESS_ALL = 1, EVENT_MODE_IGNORE_FROM_GENERATOR = 2, EVENT_MODE_IGNORE_TO_GENERATOR = 3 };
protected:
    // src: PC_PDB_2019 0x1419bdb80
    hkbTransitionEffect(const hkbTransitionEffect& te);
public:
    hkEnum<SelfTransitionMode, signed char> m_selfTransitionMode;  // +88
    hkEnum<EventMode, signed char> m_eventMode;                    // +89
    hkEnum<EventMode, signed char> m_defaultEventMode;             // +8A
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;             // +90
    hkbGenerator* m_fromGenerator;                                 // +98
    hkbGenerator* m_toGenerator;                                   // +A0
};

// src: PC_PDB_2019 0x1419bdb80
hkbTransitionEffect::hkbTransitionEffect(const hkbTransitionEffect& te) :
    hkbGenerator(te), m_selfTransitionMode(te.m_selfTransitionMode), m_eventMode(te.m_eventMode), m_defaultEventMode(EVENT_MODE_IGNORE_FROM_GENERATOR),
    m_fromGenerator(0), m_toGenerator(0)
{
}
}   // namespace ns_hkbTransitionEffect_ctor
#pragma pop_macro("HK_FORCE_INLINE")
