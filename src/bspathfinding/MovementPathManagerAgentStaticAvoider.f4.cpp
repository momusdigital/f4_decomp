// Functions of bspathfinding/MovementPathManagerAgentStaticAvoider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"
#include <new>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/BSPathingAvoidNode.h"
#include "types/MovementAgent.h"

// @f4 0x14252ea00  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:315
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(size_t a_size, unsigned int a_alignment, bool a_aligned);
    void Deallocate(void* a_memory, bool a_aligned);

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* a_storage, unsigned int* a_state);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_array);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* a_array, const BSTArrayBase::IAllocatorFunctor& a_allocator, unsigned int a_capacity, unsigned int a_count, unsigned int a_itemSize);


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    unsigned int Add(const T& a_item);

    void SetAllocSize(unsigned int a_count)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, a_count, sizeof(T));
    }

    void ReserveAdditional(unsigned int a_count)
    {
        const unsigned int capacity = allocator.capacity;
        const unsigned int required = a_count + base.size;
        const unsigned int reserve = capacity > required ? capacity : required;
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&base, functor, capacity, reserve, sizeof(T));
    }

private:
    Allocator allocator;
    BSTArrayBase base;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
    BSTArrayRefCounted() : refCount(0) {}
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();

private:
    long refCount;
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode> {
public:
    static void* operator new(size_t a_size) { return MemoryManager::GetSingleton().Allocate(a_size, 0, false); }
    static void operator delete(void* a_memory) { MemoryManager::GetSingleton().Deallocate(a_memory, false); }
};

class BSPathingAvoidNodeArraySmall36 {
public:
    const BSPathingAvoidNode* Data() const { return (capacity & 0x80000000) ? local : heap; }
    const BSPathingAvoidNode& operator[](unsigned int a_index) const { return Data()[a_index]; }
    unsigned int Size() const { return size; }

    void Clear()
    {
        if (Data()) {
            size = 0;
        }
    }

private:
    unsigned int capacity;
    union {
        BSPathingAvoidNode local[1];
        BSPathingAvoidNode* heap;
    };
    unsigned int size;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* a_pointer) { a_pointer->IncRefCount(); }
    template <class T>
    static void Release(T* a_pointer) { a_pointer->DecRefCount(); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* a_pointer) : ptr(a_pointer)
    {
        if (ptr) {
            RefCount::Acquire(ptr);
        }
    }

    ~BSTSmartPointer()
    {
        if (ptr) {
            RefCount::Release(ptr);
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
    {
        T* old = ptr;
        if (old != a_rhs.ptr) {
            if (a_rhs.ptr) {
                RefCount::Acquire(a_rhs.ptr);
            }
            ptr = a_rhs.ptr;
            if (old) {
                RefCount::Release(old);
            }
        }
        return *this;
    }

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class BSPathingRequest {
public:
    char pathData[0x98];
    BSTSmartPointer<BSPathingAvoidNodeArray> avoidNodes;
};

class MovementPathManagerAgentStaticAvoider {
public:
    virtual void AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest>& a_request);

private:
    char agentData[0x58];
    BSPathingAvoidNodeArraySmall36 restrictions;
};

// src: PC_PDB_2019 0x14252ea00
void MovementPathManagerAgentStaticAvoider::AddRestrictionsForRepath(const BSTSmartPointer<BSPathingRequest>& aspRequest)
{
    const unsigned int restrictionCount = restrictions.Size();
    if (restrictionCount) {
        BSPathingAvoidNodeArray* nodes = aspRequest->avoidNodes.get();
        if (!nodes) {
            nodes = new BSPathingAvoidNodeArray;
            nodes->SetAllocSize(restrictions.Size());
            const BSTSmartPointer<BSPathingAvoidNodeArray> newNodes(nodes);
            aspRequest->avoidNodes = newNodes;
        } else {
            nodes->ReserveAdditional(restrictionCount);
        }
        for (unsigned int index = 0; index < restrictions.Size(); ++index) {
            nodes->Add(restrictions[index]);
        }
        restrictions.Clear();
    }
}

// @f4 0x142b3bcb0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:51
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S4_MovementPathManagerAgentStaticAvoider;
extern BSFixedString typeString_MovementPathManagerAgentStaticAvoider;
extern void* autoRegisterMovementPathManagerAgentStaticAvoider;
extern const void* AutoRegisterFactory_vftable_MovementPathManagerAgentStaticAvoider;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementPathManagerAgentStaticAvoider;
void atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString();
void atexit_autoRegisterMovementPathManagerAgentStaticAvoider();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementAgent();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementAgent(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementAgent(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPathManagerAgentStaticAvoider>.
// src: PC_PDB_2019 0x142b3bcb0
int InitMovementPathManagerAgentStaticAvoiderCreator() {
    {
        if ((S4_MovementPathManagerAgentStaticAvoider & 1) == 0) {
            S4_MovementPathManagerAgentStaticAvoider |= 1;
            new (&typeString_MovementPathManagerAgentStaticAvoider) BSFixedString("Static Avoider");
            atexit(atexit_MovementPathManagerAgentStaticAvoider_QClassAgentType_typeString);
        }
        autoRegisterMovementPathManagerAgentStaticAvoider = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementPathManagerAgentStaticAvoider));
        void* creator = &autoRegisterMovementPathManagerAgentStaticAvoider;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementPathManagerAgentStaticAvoider, creator);
        autoRegisterMovementPathManagerAgentStaticAvoider = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementPathManagerAgentStaticAvoider));
        MovementAgent::RegisterSaveType(18, typeString_MovementPathManagerAgentStaticAvoider);
    }
    return atexit(atexit_autoRegisterMovementPathManagerAgentStaticAvoider);
}
