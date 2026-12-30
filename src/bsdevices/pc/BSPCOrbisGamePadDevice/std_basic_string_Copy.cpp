#include <string>
#include <stdlib.h>

extern void* (*libpadDisconnect_data_3)(size_t);
extern void (*std_Alloc_destroy_Fn_data)(void*);

static inline void* AllocateBytes(size_t bytes) {
    if (libpadDisconnect_data_3)
        return libpadDisconnect_data_3(bytes);
    return malloc(bytes);
}

template<class T>
class myallocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef myallocator<U> other; };

    T* allocate(size_t count) {
        return static_cast<T*>(AllocateBytes(count * sizeof(T)));
    }

    void deallocate(T* items, size_t) {
        if (std_Alloc_destroy_Fn_data)
            std_Alloc_destroy_Fn_data(items);
        else
            free(items);
    }
};

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, myallocator<wchar_t> > WideString;
template void WideString::_Copy(size_t, size_t);
