// Functions of Havok/behavior/behavior/utils/hkbGenerateUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>
#include <windows.h>
#include <Windows.h>
#include "shared/hkFixedArray.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbSceneModifier.h"

// @f4 0x1419b76a0  Havok/behavior/behavior/utils/hkbGenerateUtils.cpp:19
namespace ns_hkbSceneCharacters_ctor {
// src: PC_PDB_2019 0x1419b76a0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkPointerMap_hkbCharacter_hkbGeneratorOutput_hkC_e742
{
    hkPointerMap_hkbCharacter_hkbGeneratorOutput_hkC_e742() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkbSceneCharacters_SceneCharacterInfo_hk_7391
{
    hkArray_hkbSceneCharacters_SceneCharacterInfo_hk_7391() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkbSceneCharacters
{
public:
    hkbSceneCharacters();

    hkPointerMap_hkbCharacter_hkbGeneratorOutput_hkC_e742 m_characterOutputs;   // 00 hkPointerMap<hkbCharacter *,hkbGeneratorOutput *,hkContainerHeapAllocator>
    hkArray_hkbSceneCharacters_SceneCharacterInfo_hk_7391 m_characterInfos;   // 10 hkArray<hkbSceneCharacters::SceneCharacterInfo *,hkContainerHeapAllocator>
    bool m_isPhysicsUpdated;   // 20
};

hkbSceneCharacters::hkbSceneCharacters()
    : m_characterOutputs(), m_characterInfos(), m_isPhysicsUpdated(false)
{
}
}   // namespace ns_hkbSceneCharacters_ctor

// @f4 0x1419b7a90  Havok/behavior/behavior/utils/hkbGenerateUtils.cpp:129
namespace ns_hkbGenerateUtils_generateWithSceneModifiers {
// src: PC_PDB_2019 0x1419b7a90
// hkbGenerateUtils::generateWithSceneModifiers (Havok/Behavior/Behavior/Utils/hkbGenerateUtils.cpp): generates every
// scene character's behavior graph, then applies the scene modifiers, inside a Havok timer list.

class hkbCharacter;

// src: Havok (hkMonitorStream, reduced: the timer list commands)
class hkMonitorStream;
// hkMonitorStream::m_instance
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_BEGIN_LIST
    void timerBeginList(const char* commandAndName, const char* nameOfFirstSplit)
    {
        if (memoryAvailable())
        {
            TimerBeginListCommand* h = reinterpret_cast<TimerBeginListCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->m_nameOfFirstSplit = nameOfFirstSplit;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    // HK_TIMER_SPLIT_LIST / HK_TIMER_END_LIST
    void timerCommand(const char* commandAndName)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// src: PC_PDB_2019 (hkbBehaviorGraph, reduced)
class hkbBehaviorGraph
{
public:
    void generate(const hkbContext& context, hkbGeneratorOutput& output, bool setCharacterPose = false,
                  float timeOffset = 0.0f, bool doUpdateActiveNodesForEnable = false);
};

// src: PC_PDB_2019 (hkbSceneCharacters)
struct hkbSceneCharacters
{
    struct SceneCharacterInfo
    {
        hkbCharacter* m_character;          // 00
        hkbGeneratorOutput* m_output;       // 08
        hkbContext* m_context;              // 10
    };

    hkPointerMap<hkbCharacter*, hkbGeneratorOutput*, hkContainerHeapAllocator> m_characterOutputs;   // 00
    hkArray<SceneCharacterInfo*, hkContainerHeapAllocator> m_characterInfos;                         // 10
    hkBool m_isPhysicsUpdated;                                                                       // 20
};

class hkbSceneModifierUtils
{
public:
    static void applySceneModifiers(hkbSceneCharacters& sceneCharacters, hkbSceneModifier** sceneModifiers,
                                    int numSceneModifiers, float timestep);
};

class hkbGenerateUtils
{
public:
    static void generateWithSceneModifiers(hkbSceneCharacters& sceneCharacters, hkbSceneModifier** sceneModifiers,
                                           int numSceneModifier, float timestep);
};

void hkbGenerateUtils::generateWithSceneModifiers(hkbSceneCharacters& sceneCharacters, hkbSceneModifier** sceneModifiers,
                                                  int numSceneModifier, float timestep)
{
    hkMonitorStream::getInstance().timerBeginList("LtgenerateWithSceneModifiers", "Stgenerate");

    for (int i = 0; i < sceneCharacters.m_characterInfos.getSize(); i++)
    {
        hkbSceneCharacters::SceneCharacterInfo* info = sceneCharacters.m_characterInfos[i];
        // hkbCharacter::m_behaviorGraph
        hkbBehaviorGraph* behaviorGraph = *reinterpret_cast<hkbBehaviorGraph**>(reinterpret_cast<char*>(info->m_character) + 0x80);
        behaviorGraph->generate(*info->m_context, *info->m_output);
    }

    hkMonitorStream::getInstance().timerCommand("StapplySceneModifiers");

    hkbSceneModifierUtils::applySceneModifiers(sceneCharacters, sceneModifiers, numSceneModifier, timestep);

    hkMonitorStream::getInstance().timerCommand("lt");
}
}   // namespace ns_hkbGenerateUtils_generateWithSceneModifiers

// @f4 0x1419b7c00  Havok/behavior/behavior/utils/hkbGenerateUtils.cpp:157
namespace ns_hkbGenerateUtils_generateMultiThreadedWithSceneModifiers {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    const char* m10; // +0x10
    unsigned char m18; // +0x18
};


extern int hkMonitorStream_m_instance;
void* hkbGenerateUtils_generateMultiThreaded(void*, void*, void*, int);
void* hkbSceneModifierUtils_applySceneModifiers(void*, void*, int, float);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkbGenerateUtils_generateMultiThreadedWithSceneModifiers(void* sceneCharacters, void* jobQueue, void* threadPool, void* sceneModifiers, int numSceneModifier, float timestep)
{
    Object* result = TlsGetValue(hkMonitorStream_m_instance);
    if (result->m8 < result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "LtgenerateMultiThreadedWithSceneModifiers ";
        value2->m10 = "StgenerateMultiThreading";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m18;
    }
    hkbGenerateUtils_generateMultiThreaded(sceneCharacters, jobQueue, threadPool, 0);
    Object* result3 = TlsGetValue(hkMonitorStream_m_instance);
    if (result3->m8 < result3->m18)
    {
        Object2* value5 = result3->m8;
        result3->m8->m0 = "StapplySceneModifiers";
        value5->m8 = (int)__rdtsc();
        result3->m8 = (Object2*)&value5->m10;
    }
    hkbSceneModifierUtils_applySceneModifiers(sceneCharacters, sceneModifiers, numSceneModifier, timestep);
    Object* result5 = TlsGetValue(hkMonitorStream_m_instance);
    if (result5->m8 < result5->m18)
    {
        Object2* value8 = result5->m8;
        result5->m8->m0 = "lt";
        value8->m8 = (int)__rdtsc();
        result5->m8 = (Object2*)&value8->m10;
    }
}
}   // namespace ns_hkbGenerateUtils_generateMultiThreadedWithSceneModifiers

// @f4 0x1419b7d10  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbBehaviorGraph_GenerateWorkingData {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkbBehaviorGraph_GenerateWorkingData(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n * 96);
}
}   // namespace ns_hkAllocateStack_hkbBehaviorGraph_GenerateWorkingData

// @f4 0x1419b7d60  Havok/common/base/memory/router/hkMemoryRouter.h:385
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);


void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned


// src: PC_PDB_2019 0x1419b7d60
void hkDeallocateStack_hkbBehaviorGraph_GenerateWorkingData(hkbGeneratorOutput* ptr, int n) {
    int bytes = (n * 96 + 127) & ~127;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree(ptr, bytes);
}

// @f4 0x1419b7e20  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkbBehaviorGraph_GenerateWorkingData_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

namespace hkbBehaviorGraph
{
    class GenerateWorkingData
    {
        char data[96];
    };
}

// src: PC_PDB_2019 0x1419b7e20
template <>
hkLocalBuffer<hkbBehaviorGraph::GenerateWorkingData>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbBehaviorGraph::GenerateWorkingData)) + 127) & ~127;
    m_data = reinterpret_cast<hkbBehaviorGraph::GenerateWorkingData*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkbBehaviorGraph_GenerateWorkingData_ctor

// @f4 0x1419b7ea0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkbBehaviorGraph_GenerateWorkingData_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};

namespace hkbBehaviorGraph
{
    class GenerateWorkingData
    {
        char data[96];
    };
}

// src: PC_PDB_2019 0x1419b7ea0
template <>
hkLocalBuffer<hkbBehaviorGraph::GenerateWorkingData>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkbBehaviorGraph::GenerateWorkingData)) + 127) & ~127;
    hkbBehaviorGraph::GenerateWorkingData* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace ns_hkLocalBuffer_hkbBehaviorGraph_GenerateWorkingData_dtor
