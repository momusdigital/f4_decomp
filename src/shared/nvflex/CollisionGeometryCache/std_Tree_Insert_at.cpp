#include <map>

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
void MemoryManager_Deallocate(MemoryManager *, void *, bool);

template <class T> class ProfileAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef ProfileAllocator<U> other; };
    ProfileAllocator() {}
    template <class U> ProfileAllocator(const ProfileAllocator<U> &) {}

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

// src: profiling scope names map to accumulated double-precision times.
typedef const char *ProfileName;
typedef std::pair<const ProfileName, double> ProfileTime;
typedef std::map<ProfileName, double, std::less<ProfileName>, ProfileAllocator<ProfileTime> >::_Mybase ProfileTree;
template ProfileTree::iterator ProfileTree::_Insert_at<ProfileTime &, ProfileTree::_Nodeptr>(
    bool, ProfileTree::_Nodeptr, ProfileTime &, ProfileTree::_Nodeptr);
