#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A pooled string.  src: f4decomp_symbols.json (BSFixedString copy constructor and destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    const char* pString;
};

// The allocator of a BSTSmallArray with room for 256 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator<256>)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[32];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSTSmallArray of items with room for 256 bytes in place.  src: PC_PDB_2019 MovementControllerActiveSetDescription
template <class T>
class Unknown_SmallArray {
public:
    T* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<T*>(items);
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (Data() + index) T(item);
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// The arbiters and agents of a movement controller.  src: PC_PDB_2019 MovementControllerActiveSetDescription
class MovementControllerActiveSetDescription {
public:
    // src: PC_PDB_2019 MovementControllerActiveSetDescription::Description
    class Description {
    public:
        Description(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char* apInitBuffer, uint32_t auiInitBufferSize) :
            Identifier(arIdentifier), MovementState(arMovementState), pInitBuffer(apInitBuffer), uiInitBufferSize(auiInitBufferSize)
        {
        }

        BSFixedString Identifier;
        BSFixedString MovementState;
        const char* pInitBuffer;
        uint32_t uiInitBufferSize;
    };

    template <uint32_t N>
    void AddArbiter(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[N])
    {
        Arbiters.Add(Description(arIdentifier, arMovementState, apInitBuffer, N));
    }

    Unknown_SmallArray<Description> Arbiters;
};

// src: PC_PDB_2019 0x140f360a0
template void MovementControllerActiveSetDescription::AddArbiter<256>(const BSFixedString& arIdentifier, const BSFixedString& arMovementState, const char (&apInitBuffer)[256]);
