// src/f4staging/f4blk_141600000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141607860
namespace f4m_141607860 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline Element* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void FUN_1416073e0(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void FUN_141607860(void* object, void* argument)
{
    LocalArray array(64);
    FUN_1416073e0(object, &array, argument);
}
}   // namespace f4m_141607860

// @f4 0x141607f80
namespace f4m_141607f80 {
class NiAVObject;
class ScrapHeap;
class BSAnimationGraphChannel;
class BSAnimationGraphEvent;
class BSAnimationGraphManager;

// src: PC_PDB_2019 0x141621bb0, 0x141622180
class BShkbAnimationGraph
{
    friend class BSAnimationGraphManager;

    void SetTargetImpl(NiAVObject& target, bool mapBones);
    NiAVObject* GetTargetImpl() const;
};

// src: PC_PDB_2019 0x141607f80
template <class T>
class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const { return Data()[index]; }
    const T* Data() const { return static_cast<const T*>(data); }
    uint32_t GetSize() const { return size; }
};

// src: PC_PDB_2019 0x141607f80
template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase
{
};

// src: PC_PDB_2019 0x141607f80
template <class T>
class BSTSmartPointer
{
    T* pointer;

public:
    operator bool() const { return pointer != nullptr; }
    T* operator->() const { return pointer; }
};

// src: PC_PDB_2019 0x141607f80 and the inline storage selection
template <class T, unsigned InlineCount>
class BSTSmallArray
{
    uint32_t capacity;
    union
    {
        T inlineElements[InlineCount];
        T* heapElements;
    } storage;
    uint32_t size;

    const T* Data() const
    {
        if ((capacity >> 31) != 0)
            return storage.inlineElements;
        return storage.heapElements;
    }

public:
    const T& operator[](uint32_t index) const { return Data()[index]; }
    uint32_t GetSize() const { return size; }
};

// src: PC_PDB_2019 0x141607f80
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PC_PDB_2019 0x141607f80 and the reference count
class BSIntrusiveRefCounted
{
    uint32_t referenceCount;
};

template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: The manager's cache span and the graph, variable, and lock interfaces.
class BSAnimationGraphVariableCache
{
    BSTArray<BSFixedString> variableNames;
    BSTArray<void*> variableValues;
    BSTSmartPointer<BShkbAnimationGraph> graph;
    BSSpinLock* updateLock;
};

// src: PC_PDB_2019 0x141607f80
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
    struct DependentManagerSmartPtr;

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>> spBoundChannelA;
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>> spBumpedChannelA;
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> spGraphA;
    BSTArray<DependentManagerSmartPtr> spSubManagersA;
    BSTArray<BSTTuple<BSFixedString, BSFixedString>> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;

public:
    bool SetTargets(const BSScrapArray<NiAVObject*>& arNodeToAnimateA, bool abMapBonesC);
};

// src: PC_PDB_2019 0x141607f80
bool BSAnimationGraphManager::SetTargets(const BSScrapArray<NiAVObject*>& arNodeToAnimateA, bool abMapBonesC)
{
    BSAutoLock<BSSpinLock> lock(slUpdateLock);
    bool success = false;
    if (spGraphA.GetSize() == arNodeToAnimateA.GetSize())
    {
        success = true;
        uint32_t index = 0;
        if (arNodeToAnimateA.GetSize() != 0)
        {
            do
            {
                if (arNodeToAnimateA[index] && spGraphA[index])
                {
                    NiAVObject* currentTarget = spGraphA[index]->GetTargetImpl();
                    if (currentTarget && currentTarget != arNodeToAnimateA[index])
                    {
                        success = false;
                    }
                    else
                    {
                        NiAVObject* const* nodes = arNodeToAnimateA.Data();
                        spGraphA[index]->SetTargetImpl(*nodes[index], abMapBonesC);
                    }
                }
                else
                {
                    success = false;
                }
                ++index;
            } while (index < arNodeToAnimateA.GetSize());
        }
    }
    return success;
}
}   // namespace f4m_141607f80
