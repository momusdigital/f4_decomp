// Functions of Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbCustomIdSelector.h"

// @f4 0x141eee490  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffect.cpp:26
namespace ns_hkbManualSelectorTransitionEffect_dtor {
// src: PC_PDB_2019 0x141eee490

extern "C" void* hkContainerHeapAllocator_s_alloc[];


class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void v1() {}
    virtual void getClassType() {}
    virtual void destroy() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;

    void removeReference() const {
        if (m_referenceCount != 0) {
            long* p = (long*)&m_memSizeAndFlags;
            long cur, next;
            do {
                cur = *p;
                next = (cur & ~0xffffL) | ((cur - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(p, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                ((hkReferencedObject*)this)->destroy();
            }
        }
    }
};

class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    unsigned long long m_genFields[16];
};

class hkbManualGenSub : public hkReferencedObject {
public:
    int m_dummy;
};


template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hkbManualSelectorTransitionEffect : public hkbGenerator {
public:
    hkRefPtr<hkbManualGenSub> m_generator;
    unsigned long long m_field98[2];
    hkArray<hkbManualGenSub*> m_generators;
    unsigned long long m_fieldb8;
    hkRefPtr<hkbManualGenSub> m_currentGenerator;

    virtual ~hkbManualSelectorTransitionEffect();
};

hkbManualSelectorTransitionEffect::~hkbManualSelectorTransitionEffect() {
    for (int i = 0; i < m_generators.m_size; ++i) {
        if (m_generators.m_data[i]) {
            m_generators.m_data[i]->removeReference();
        }
    }
}
}   // namespace ns_hkbManualSelectorTransitionEffect_dtor

// @f4 0x141eee610  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffect.cpp:43
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbManualSelectorTransitionEffect_ctor_2 {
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
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }
    HK_FORCE_INLINE hkArray& operator=(const hkArray& a)
    {
        if (getCapacity() < a.m_size) {
            if (m_capacityAndFlags >= 0)
                Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
            int n = a.m_size * (int)sizeof(T);
            m_data = static_cast<T*>(Allocator::get().bufAlloc(n));
            m_capacityAndFlags = n / (int)sizeof(T);
        }
        m_size = a.m_size;
        copy(m_data, a.m_data, m_size);
        return *this;
    }
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbStateMachine;
class hkbBehaviorGraph;
// A node that blends between two generators during a transition.  src: modding community (Buffout 4 PDB)
class hkbTransitionEffect : public hkReferencedObject {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbTransitionEffect(const hkbTransitionEffect& other);
public:
    uint8_t pad10[0x98];
};

// Chooses one of several transition effects.  src: PC_PDB_2019 (class name, field names and types)
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect {
public:
    // src: PC_PDB_2019 0x141eee610
    hkbManualSelectorTransitionEffect(const hkbManualSelectorTransitionEffect& te);

    hkArray<hkbTransitionEffect*, hkContainerHeapAllocator> m_transitionEffects;  // +A8
    unsigned char m_selectedIndex;                                                // +B8
    hkRefPtr<hkbCustomIdSelector> m_indexSelector;                                // +C0
    unsigned char m_currentTransitionEffectIndex;                                 // +C8
    hkbTransitionEffect* m_currentTransitionEffect;                               // +D0
    const hkbStateMachine* m_parentStateMachine;                                  // +D8
    const hkbBehaviorGraph* m_referenceBehavior;                                  // +E0
};

// Copies the effect and takes a reference to each of its transition effects.  src: PC_PDB_2019 0x141eee610
hkbManualSelectorTransitionEffect::hkbManualSelectorTransitionEffect(const hkbManualSelectorTransitionEffect& te) :
    hkbTransitionEffect(te), m_selectedIndex(te.m_selectedIndex), m_indexSelector(te.m_indexSelector),
    m_currentTransitionEffect(0), m_parentStateMachine(0), m_referenceBehavior(0)
{
    m_transitionEffects = te.m_transitionEffects;
    for (int i = 0; i < m_transitionEffects.getSize(); ++i) {
        if (m_transitionEffects[i])
            m_transitionEffects[i]->addReference();
    }
}
}   // namespace ns_hkbManualSelectorTransitionEffect_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141eeeca0  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffect.cpp:240
namespace ns_hkbManualSelectorTransitionEffect_selectCurrentTransitionEffect {
class hkbCharacter;
class hkbBehaviorGraph;



// src: Havok (class name)
class hkbCharacter {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_nearbyCharacters_m_data;
    uint64_t unk18;
    uint64_t m_userData;
    uint64_t unk28;
    uint64_t m_generatorOutput;
    uint64_t m_name_m_stringAndFlag;
    uint64_t m_ragdollDriver_m_pntr;
    uint64_t m_ragdollInterface_m_pntr;
    uint64_t m_characterControllerDriver_m_pntr;
    uint64_t m_footIkDriver_m_pntr;
    uint64_t m_handIkDriver_m_pntr;
    uint64_t m_dockingDriver_m_pntr;
    uint64_t m_aiControlDriver_m_pntr;
    uint64_t m_setup_m_pntr;
    hkbBehaviorGraph* m_behaviorGraph;  // src: Havok

    // src: reasoned name
    hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph; }
};

// src: Havok (class name)
class hkbContext {
public:
    // src: reasoned name
    hkbBehaviorGraph* getRootBehavior() const
    {
        if (m_rootBehavior != 0) {
            return m_rootBehavior;
        }
        return m_character->getBehavior();
    }

    hkbCharacter* m_character;        // src: Havok
    hkbBehaviorGraph* m_rootBehavior; // src: Havok
};

// src: Havok (class name)
class hkbNode {
public:
    virtual ~hkbNode();
    virtual void vfunc08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    // src: PC_PDB_2019 0x1418bb680
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    virtual void precompute();
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;

    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    short m_id;  // src: Havok
};

// src: Havok (class name)
class hkbTransitionEffect : public hkbNode {
public:
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t m_patchedBindingInfo_m_pntr;
    uint64_t m_fromGenerator;
    uint64_t m_toGenerator;
};

// src: Havok (class name)
class hkbCustomIdSelector {
public:
    // src: PC_PDB_2019 0x141eeee80
    template <class T>
    static T computeId(hkbCustomIdSelector* selector, const hkbContext& context, const hkbNode& node, int fallbackId, T defaultId, int maxId);
};

// src: Havok (class name)
class hkbBehaviorGraph {
public:
    // src: PC_PDB_2019 0x14173dfa0
    unsigned short getUniqueIdForTransitionEffect();

    uint64_t unk000;
    uint64_t unk008;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_syncInfo;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t m_uniqueIdPool_m_data;
    uint64_t unk098;
    uint64_t m_idToStateMachineTemplateMap;
    uint64_t m_mirroredExternalIdMap_m_data;
    uint64_t unk0b0;
    uint64_t m_pseudoRandomGenerator;
    uint64_t m_rootGenerator_m_pntr;
    uint64_t m_data_m_pntr;
    uint64_t m_template_m_pntr;
    uint64_t m_rootGeneratorClone;
    uint64_t m_activeNodes;
    uint64_t m_globalTransitionData_m_pntr;
    uint64_t m_eventIdMap_m_pntr;
    uint64_t m_attributeIdMap_m_pntr;
    uint64_t m_variableIdMap_m_pntr;
    uint64_t m_characterPropertyIdMap_m_pntr;
    uint64_t m_variableValueSet;
    uint64_t m_nodeTemplateToCloneMap;
    uint64_t m_stateListenerTemplateToCloneMap;
    uint64_t m_recentlyCreatedClones_m_data;
    uint64_t unk130;
    uint64_t m_nodePartitionInfo;
    uint64_t unk140;
    uint64_t m_intermediateOutputSizes_m_data;
    uint64_t unk150;
    uint64_t m_jobs_m_data;
    uint64_t unk160;
    uint64_t m_allPartitionMemory_m_data;
    uint64_t unk170;
    uint64_t m_internalToRootVariableIdMap_m_data;
    uint64_t unk180;
    uint64_t m_internalToCharacterCharacterPropertyIdMap_m_data;
    uint64_t unk190;
    uint64_t m_internalToRootAttributeIdMap_m_data;
    uint64_t unk1a0;
    uint32_t unk1a8;
    bool m_isActive;  // src: reasoned name
    uint8_t m_updateActiveNodesForEnable_m_bool;
    bool m_isLinked;  // src: reasoned name
};

// src: Havok (class name)
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect {
protected:
    void selectCurrentTransitionEffect(const hkbContext& context);

public:
    hkArray<hkbTransitionEffect*> m_transitionEffects;  // src: Havok
    unsigned char m_selectedIndex;                      // src: Havok
    hkbCustomIdSelector* m_indexSelector;               // src: Havok
    unsigned char m_currentTransitionEffectIndex;       // src: reasoned name
    hkbTransitionEffect* m_currentTransitionEffect;     // src: reasoned name
};

// src: PC_PDB_2019 0x141eeeca0
void hkbManualSelectorTransitionEffect::selectCurrentTransitionEffect(const hkbContext& context)
{
    hkStringPtr error;
    if (!context.getRootBehavior()->m_isLinked || isValid(0, error)) {
        if (m_currentTransitionEffect == 0) {
            m_currentTransitionEffectIndex = hkbCustomIdSelector::computeId<unsigned char>(m_indexSelector, context, *this, -1, m_selectedIndex, m_transitionEffects.getSize() - 1);
            m_currentTransitionEffect = static_cast<hkbTransitionEffect*>(m_transitionEffects[m_currentTransitionEffectIndex]->cloneNode(*context.getRootBehavior()));
            m_currentTransitionEffect->m_id = context.getRootBehavior()->getUniqueIdForTransitionEffect();
        }
    }
}
}   // namespace ns_hkbManualSelectorTransitionEffect_selectCurrentTransitionEffect

// @f4 0x141eeeda0  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffect.cpp:62
namespace ns_hkbManualSelectorTransitionEffect_ctor_hkFinishLoadedObjectFlag {

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    unsigned char m_storage[0x38];
};

struct NulledPointer
{
    void* m_ptr;
    NulledPointer() : m_ptr(nullptr) {}
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
    unsigned char m_padding88_90[0x90 - 0x88];
    NulledPointer m_field90;
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    hkbTransitionEffect(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding98_A8[0xa8 - 0x98];
};

class hkbStateMachine;
class hkbBehaviorGraph;

class hkbManualSelectorTransitionEffect : public hkbTransitionEffect
{
public:
    hkbManualSelectorTransitionEffect(hkFinishLoadedObjectFlag flag);

    hkArray<hkbTransitionEffect*> m_transitionEffects;
    unsigned char m_selectedIndex;
    unsigned char m_paddingB9_C0[0xc0 - 0xb9];
    hkbCustomIdSelector* m_indexSelector;
    unsigned char m_currentTransitionEffectIndex;
    unsigned char m_paddingC9_D0[0xd0 - 0xc9];
    hkbTransitionEffect* m_currentTransitionEffect;
    const hkbStateMachine* m_parentStateMachine;
    const hkbBehaviorGraph* m_referenceBehavior;
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

inline hkbTransitionEffect::hkbTransitionEffect(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag)
{
}

// src: PC_PDB_2019 0x141eeeda0
hkbManualSelectorTransitionEffect::hkbManualSelectorTransitionEffect(hkFinishLoadedObjectFlag flag)
    : hkbTransitionEffect(flag)
{
    m_currentTransitionEffect = nullptr;
    m_parentStateMachine = nullptr;
    m_referenceBehavior = nullptr;
    if (flag.m_finishing)
    {
        m_flagsByte = 0x32;
    }
}
}   // namespace ns_hkbManualSelectorTransitionEffect_ctor_hkFinishLoadedObjectFlag
