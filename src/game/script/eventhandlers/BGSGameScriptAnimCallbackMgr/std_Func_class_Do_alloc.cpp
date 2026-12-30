#include "f4_common.h"
#include "MemoryManager.h"

#include <functional>
#include <new>
#include "types/ScrapHeap.h"


// src: PC_PDB_2019 0x141b41d70
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw(); // Q14: The copy constructor does not unwind.
    ~BSFixedString();

private:
    const char* data;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* buffer, unsigned* fence);

template <class T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() {}

    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}

private:
    static ScrapHeap* GetScrapHeap() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager* manager = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
        return manager->GetThreadScrapHeap();
    }

public:
    pointer allocate(size_type count) {
        return static_cast<pointer>(GetScrapHeap()->Allocate(count * sizeof(T), __alignof(T)));
    }

    void deallocate(pointer memory, size_type) {
        GetScrapHeap()->Deallocate(memory);
    }

    void destroy(pointer value) {
        value->~T();
    }

    template <class U, class V>
    void construct(U* location, V&& value) {
        ::new (location) U(std::forward<V>(value));
    }
};

// src: PC_PDB_2019 0x1412cf0f0
template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    ~BSTThreadScrapSTLAllocator() {}

    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    template <class U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace BSScript {
class Variable;
}

template <class T>
class BSScrapArray;

namespace GameScript {
namespace {
    // src: RTTI
    class AnimationEventArguments {
    public:
        bool operator()(BSScrapArray<BSScript::Variable>& arguments) const;

    private:
        void* source;
        BSFixedString eventName;
        const char* payload;
    };
}
}

typedef BSScrapArray<BSScript::Variable>& ScriptArguments;
typedef GameScript::AnimationEventArguments AnimationEventArguments;
typedef BSTThreadScrapSTLAllocator<void> ScriptAllocator;
typedef std::_Func_impl<std::_Callable_obj<AnimationEventArguments, false>, ScriptAllocator, bool,
    ScriptArguments, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil> AnimationEventFunction;

// src: PC_PDB_2019 0x1412cf0f0
template <>
template <>
void std::_Func_class<bool, ScriptArguments, std::_Nil, std::_Nil, std::_Nil,
    std::_Nil, std::_Nil, std::_Nil>::_Do_alloc<AnimationEventFunction, AnimationEventArguments&,
    ScriptAllocator>(AnimationEventArguments& value, ScriptAllocator allocator) {
    BSTThreadScrapSTLAllocator<AnimationEventFunction> storageAllocator(allocator);
    AnimationEventFunction* implementation;
    _Set((implementation = storageAllocator.allocate(1)) != nullptr
        ? ::new (implementation) AnimationEventFunction(value, ScriptAllocator(allocator))
        : nullptr);
}
