// Functions of bnet/Network/ThreadContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <vector>

// @f4 0x1425f1980
template <class T, size_t Capacity>
struct InlineStorage {
    T* begin;
    T* end;
    T* capacityEnd;
    size_t localSize;
    T local[Capacity];  // Inline elements when the heap range is empty.
};

struct SmallVecPair;
void bnet_Network_ThreadContainer_ThreadOptions_ctor(SmallVecPair*, const SmallVecPair&);

struct SmallVecPair {
    InlineStorage<uint64_t, 4> affinity;  // Inferred thread affinity masks.
    InlineStorage<int, 4> priority;       // Inferred thread priorities.
    SmallVecPair(const SmallVecPair& rhs) { bnet_Network_ThreadContainer_ThreadOptions_ctor(this, rhs); }
    ~SmallVecPair();
};

// The accessor at 0x1426454E0 indexes one of twenty servers from ConnectionInfo.cpp.
struct ServerConnectionInfo
{
    InlineStorage<wchar_t, 128> firstString;
    InlineStorage<wchar_t, 128> secondString;
    uint16_t uiUnknown240;  // meaning unknown
    bool uiUnknown242;      // meaning unknown
    uint32_t uiUnknown244;  // meaning unknown
    InlineStorage<char, 2048> thirdString;
};

// src: reasoned name from the constructor bound at 0x1425f0590
class Object
{
public:
    ServerConnectionInfo servers[20];  // One configuration per BNetServer.
    uint64_t uiUnknownD020;  // meaning unknown
    uint32_t uiUnknownD028;  // meaning unknown
    uint32_t uiUnknownD02C;  // meaning unknown
    uint64_t uiUnknownD030;  // meaning unknown
    uint64_t uiUnknownD038;  // meaning unknown
    uint64_t uiUnknownD040;  // meaning unknown
    size_t count;
};

class Holder;
namespace bnet { class NetworkLoop; }
typedef void (*ThreadFunction)(bnet::NetworkLoop*);

struct ThreadRange {
    ThreadFunction function;
    Object* source;
    SmallVecPair options;
    size_t first;

    ThreadRange(ThreadFunction entry, Object* owner, const SmallVecPair& opts)
        : function(entry), source(owner), options(opts), first(0) {}
};

void bnet_impl_Array_ctor_Thread(Holder*, size_t, const ThreadRange&);

class Holder {
public:
    Holder(size_t count, const ThreadRange& range)
    {
        bnet_impl_Array_ctor_Thread(this, count, range);
    }
    ~Holder();
};

namespace bnet {
class Network {
public:
    class ThreadContainer : public Holder {
    public:
        ThreadContainer(ThreadFunction, Object*, const SmallVecPair&);
    };
};
}

// src: reasoned name from the Network constructor and ThreadOptions, 0x1425f1980
bnet::Network::ThreadContainer::ThreadContainer(ThreadFunction function, Object* source,
                                                const SmallVecPair& options)
    : Holder(source->count, ThreadRange(function, source, options))
{
}
