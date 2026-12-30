#include <map>

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
void MemoryManager_Deallocate(MemoryManager *, void *, bool);

template <class T> class RequestAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef RequestAllocator<U> other; };
    RequestAllocator() {}
    template <class U> RequestAllocator(const RequestAllocator<U> &) {}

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

// src: the platform request registry inserts a request ID and a polymorphic request object.
namespace BSPlatform { class BSAsyncRequestBase; }
typedef unsigned __int64 RequestID;
typedef BSPlatform::BSAsyncRequestBase *Request;
typedef std::pair<const RequestID, Request> RequestEntry;
typedef std::map<RequestID, Request, std::less<RequestID>, RequestAllocator<RequestEntry> >::_Mybase RequestTree;
template RequestTree::iterator RequestTree::_Insert_at<RequestEntry &, RequestTree::_Nodeptr>(
    bool, RequestTree::_Nodeptr, RequestEntry &, RequestTree::_Nodeptr);
