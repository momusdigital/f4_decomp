#include <string>

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
void MemoryManager_Deallocate(MemoryManager *, void *, bool);

template <class T> class EngineAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef EngineAllocator<U> other; };
    EngineAllocator() {}
    template <class U> EngineAllocator(const EngineAllocator<U> &) {}

    T *allocate(size_t count) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        T *block = (MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(T), 0, false));
        if (!block)
            std::_Xbad_alloc();
        return block;
    }
    void deallocate(T *block, size_t) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};


// src: REASONED from the short-string storage and the engine heap used for growth.
typedef std::basic_string<char, std::char_traits<char>, EngineAllocator<char> > EngineString;
void std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(EngineString *, size_t, size_t);

namespace std {
template <> inline void EngineString::_Copy(size_t capacity, size_t oldLength) {
    std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(this, capacity, oldLength);
}
}

EngineString &std_basic_string_char_std_char_traits_char_std_allocator_char_replace_basic_string(EngineString *, size_t, size_t, const EngineString &, size_t, size_t);

namespace std {
template <> inline EngineString &EngineString::replace(size_t pos, size_t count, const EngineString &source, size_t start, size_t length) {
    return std_basic_string_char_std_char_traits_char_std_allocator_char_replace_basic_string(this, pos, count, source, start, length);
}
}

template EngineString &EngineString::replace(size_t, size_t, const char *, size_t);
