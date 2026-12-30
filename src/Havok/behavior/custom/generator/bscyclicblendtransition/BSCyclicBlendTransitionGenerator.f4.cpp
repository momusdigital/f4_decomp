// Functions of Havok/behavior/custom/generator/bscyclicblendtransition/BSCyclicBlendTransitionGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/hkbGeneratorPartitionInfo.h"
#include "hkbGeneratorOutput.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"

// @f4 0x141f63c80  Havok/behavior/custom/generator/bscyclicblendtransition/BSCyclicBlendTransitionGenerator.cpp:54
namespace ns_BSCyclicBlendTransitionGenerator_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f63c80 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag);
    virtual ~hkbNode();
    uint8_t pad08[0x48];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    ~hkbGeneratorPartitionInfo();

    uint8_t data[0x40];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag c0) : hkbNode(c0), m50() {}

    hkbGeneratorPartitionInfo m50;   // 50
};

struct hkArray_hkbBlenderGenerator_hkContainerHeapAlloc_a858
{
    hkArray_hkbBlenderGenerator_hkContainerHeapAlloc_a858() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkEnum_enum_BSCyclicBlendTransitionGenerator_Cur_7faa
{
    hkEnum_enum_BSCyclicBlendTransitionGenerator_Cur_7faa() : unk00((uint8_t)0xff) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0xf];
};

class BSCyclicBlendTransitionGenerator : public hkbGenerator
{
public:
    BSCyclicBlendTransitionGenerator(hkFinishLoadedObjectFlag);

    hkbGenerator* m_pBlenderGenerator;   // 90
    uint8_t m_EventToFreezeBlendValue[0x10];   // 98 hkbEventProperty
    uint8_t m_EventToCrossBlend[0x10];   // A8 hkbEventProperty
    uint8_t m_TransitionOutEvent[0x10];   // B8 hkbEventProperty
    uint8_t m_TransitionInEvent[0x10];   // C8 hkbEventProperty
    float m_fBlendParameter;   // D8
    float m_fTransitionDuration;   // DC
    uint8_t m_eBlendCurve[0x8];   // E0 hkEnum<enum hkbBlendCurveUtils::BlendCurve,signed char>
    hkArray_hkbBlenderGenerator_hkContainerHeapAlloc_a858 m_pTransitionBlenderGeneratorsA;   // E8 hkArray<hkbBlenderGenerator *,hkContainerHeapAllocator>
    hkArray_short_hkContainerHeapAllocator m_sortedChildren;   // F8 hkArray<short,hkContainerHeapAllocator>
    hkbGeneratorOutput* m_pTempOutput;   // 108
    hkEnum_enum_BSCyclicBlendTransitionGenerator_Cur_7faa m_currentMode;   // 110 hkEnum<enum BSCyclicBlendTransitionGenerator::CurrentBlendMode,signed char>
};

BSCyclicBlendTransitionGenerator::BSCyclicBlendTransitionGenerator(hkFinishLoadedObjectFlag aFlag)
    : hkbGenerator(aFlag), m_pTransitionBlenderGeneratorsA(), m_sortedChildren(), m_pTempOutput(0), m_currentMode()
{
    if (aFlag.unk00) {
        *(uint8_t*)((uint8_t*)this + 0x43) = (uint8_t)0x10;
    }
}
}   // namespace ns_BSCyclicBlendTransitionGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f647f0  Havok/behavior/custom/generator/bscyclicblendtransition/BSCyclicBlendTransitionGenerator.cpp:76
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_BSCyclicBlendTransitionGenerator_ctor_2 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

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
// An event with its payload.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventBase(int id) { m_id = id; }
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
class hkbEventProperty : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventProperty(const hkbEventProperty& other) : hkbEventBase(other.m_id) { m_payload = other.m_payload.val(); }
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80[2];
};
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
// Havok's blend curves.  src: PC_PDB_2019 (namespace and enum names); values src: reasoned
namespace hkbBlendCurveUtils {
    enum BlendCurve { BLEND_CURVE_SMOOTH = 0 };
}
class hkbBlenderGenerator;

// Blends a cyclic animation into the next one at the right phase.  src: PC_PDB_2019 (class name, field names and types)
class BSCyclicBlendTransitionGenerator : public hkbGenerator {
public:
    // src: PC_PDB_2019 (enum name); values src: reasoned
    enum CurrentBlendMode { MODE_INACTIVE = -1 };

    // src: PC_PDB_2019 0x141f647f0
    BSCyclicBlendTransitionGenerator(const BSCyclicBlendTransitionGenerator& arToCopy);

    hkbGenerator* m_pBlenderGenerator;                                                    // +90
    hkbEventProperty m_EventToFreezeBlendValue;                                           // +98
    hkbEventProperty m_EventToCrossBlend;                                                 // +A8
    hkbEventProperty m_TransitionOutEvent;                                                // +B8
    hkbEventProperty m_TransitionInEvent;                                                 // +C8
    float m_fBlendParameter;                                                              // +D8
    float m_fTransitionDuration;                                                          // +DC
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_eBlendCurve;                    // +E0
    hkArray<hkbBlenderGenerator*, hkContainerHeapAllocator> m_pTransitionBlenderGeneratorsA;  // +E8
    hkArray<short, hkContainerHeapAllocator> m_sortedChildren;                           // +F8
    hkbGeneratorOutput* m_pTempOutput;                                                    // +108
    hkEnum<CurrentBlendMode, signed char> m_currentMode;                                  // +110
};

// Copies the generator; the blend state starts empty.  src: PC_PDB_2019 0x141f647f0
BSCyclicBlendTransitionGenerator::BSCyclicBlendTransitionGenerator(const BSCyclicBlendTransitionGenerator& arToCopy) :
    hkbGenerator(arToCopy), m_pBlenderGenerator(arToCopy.m_pBlenderGenerator),
    m_EventToFreezeBlendValue(arToCopy.m_EventToFreezeBlendValue), m_EventToCrossBlend(arToCopy.m_EventToCrossBlend),
    m_TransitionOutEvent(arToCopy.m_TransitionOutEvent), m_TransitionInEvent(arToCopy.m_TransitionInEvent),
    m_fBlendParameter(arToCopy.m_fBlendParameter), m_fTransitionDuration(arToCopy.m_fTransitionDuration),
    m_eBlendCurve(arToCopy.m_eBlendCurve), m_pTempOutput(0), m_currentMode(MODE_INACTIVE)
{
}
}   // namespace ns_BSCyclicBlendTransitionGenerator_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")
