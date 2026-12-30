#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSource.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class BSStorage {
  public:
    virtual ~BSStorage();
    // The stream places consecutive four-byte fields in eight-byte aligned buffers.
    typedef __declspec(align(8)) unsigned StoredUInt;
    __forceinline int Read(unsigned &out) const {
        StoredUInt raw;
        int err = read(sizeof(raw), &raw);
        if (!err)
            out = raw;
        return err;
    }
    virtual size_t getSize() const = 0;
    virtual size_t getPosition() const = 0;
    virtual int seek(size_t, int) const = 0;
    virtual int read(size_t, void *) const = 0;
    virtual int write(size_t, const unsigned char *) = 0;
};

class BSFixedStringCS {
  public:
    BSFixedStringCS();
    BSFixedStringCS &operator<<(const char *);
    ~BSFixedStringCS();
    BSFixedStringCS &operator=(const BSFixedStringCS &);
    static const BSFixedStringCS &QEmptyString();
    void *data;
};
extern __declspec(thread) unsigned etMemContextS;

struct BSInputEnableLayer {
    unsigned id;
    unsigned refCount;
    explicit BSInputEnableLayer(unsigned n) : id(n), refCount(0) {}
};
extern void BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(BSInputEnableLayer *);
struct LayerHandle {
    BSInputEnableLayer *layer;
    void set(BSInputEnableLayer *p) {
        BSInputEnableLayer *old = layer;
        if (p != old) {
            if (p)
                _InterlockedIncrement(reinterpret_cast<long *>(&p->refCount));
            layer = p;
            BSTSmartPointerIntrusiveRefCount_BSInputEnableLayer_Release(old);
        }
    }
};
// Each resize takes the corresponding array as its first argument.
extern bool BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_SetSize(void *, unsigned);
extern bool BSTArray_SetSize_BSInputEnableLayer(void *, unsigned);
extern bool BSTArray_BSFixedString_BSTArrayHeapAllocator_SetSize(void *, unsigned);

// Only the cache lock inlines the recursive acquisition and spin loop.
static __forceinline void LockCache(BSSpinLock &lock) {
    unsigned thread = GetCurrentThreadId();
    // Both interlocked operations take the counter as a signed long.
    long *count = reinterpret_cast<long *>(const_cast<unsigned *>(&lock.lockCount));
    if (lock.owningThread == thread) {
        _InterlockedIncrement(count);
    } else {
        unsigned spins = 0;
        while (_InterlockedCompareExchange(count, 1, 0)) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else
                Sleep(1);
        }
        lock.owningThread = thread;
        _mm_mfence();
    }
}

static __forceinline int ReadU16(const BSStorage &s, unsigned short &out) {
    unsigned short raw;
    int err = s.read(2, &raw);
    out = 0;
    if (!err)
        out = raw;
    return err;
}

static __forceinline int ReadString(const BSStorage &storage, BSFixedString &out) {
    int err;
    {
        BSFixedStringCS cs;
        unsigned short rawLength;
        err = ReadU16(storage, rawLength);
        unsigned length = rawLength;
        if (!err) {
            if (length) {
                MemoryManager::AutoScrapBuffer buffer(length + 1, 8);
                char *bytes = static_cast<char *>(buffer.pPtr);
                err = storage.read(length, bytes);
                bytes[length] = 0;
                cs << bytes;
            } else {
                cs = BSFixedStringCS::QEmptyString();
            }
        }
        out = BSFixedString(cs);
    }
    return err;
}

struct LayerRange {
    unsigned count;
    explicit LayerRange(unsigned size) : count(size) {}
    bool Contains(unsigned index) const { return index < count; }
};
struct MemoryContextScope {
    unsigned previous;
    MemoryContextScope() : previous(etMemContextS) { etMemContextS = 0x56; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
struct InputEnableLayerDestroyedEvent;
class BSInputEnableManager : public BSTSingletonSDM<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer>,
                             public BSTEventSource<UserEventEnabledEvent>,
                             public BSTEventSource<OtherEventEnabledEvent>,
                             public BSTEventSource<InputEnableLayerDestroyedEvent> {
  public:
    struct EnableLayer {
        unsigned userFlags, otherFlags;
        __forceinline bool Load(const BSStorage &akLoadBuffer) {
            unsigned uiUser, uiOther;
            if (!akLoadBuffer.Read(uiUser)) {
                userFlags = uiUser;
                if (!akLoadBuffer.Read(uiOther)) {
                    otherFlags = uiOther;
                    return true;
                }
            }
            return false;
        }
    };
    typedef BSTArray<EnableLayer, BSTArrayHeapAllocator> LayerArray;
    typedef BSTArray<LayerHandle, BSTArrayHeapAllocator> WrapperArray;
    typedef BSTArray<BSFixedString, BSTArrayHeapAllocator> NameArray;
    BSSpinLock kCacheLock;
    unsigned uiCachedInputUserEventsFlags;
    unsigned uiCachedOtherInputEventsFlags;
    unsigned uiForceEnableInputUserEventsFlags;
    unsigned uiForceOtherInputEventsFlags;
    BSSpinLock kLayerLock;
    LayerArray kLayers;
    WrapperArray kLayerWrappers;
    NameArray kDebugNames;
    bool IsCurrentlyInSaveLoad;
    bool LoadGame(const BSStorage &akLoadBuffer);
};
static_assert(sizeof(BSInputEnableManager) == 384, "Input manager layout");

// src: PC_PDB_2019 0x141b212f0
bool BSInputEnableManager::LoadGame(const BSStorage &akLoadBuffer) {
    MemoryContextScope scope;
    unsigned short version;
    if (akLoadBuffer.read(sizeof(version), &version) || version > 1)
        return false;
    BSAutoLock<BSSpinLock> layerLock(kLayerLock);
    BSStorage::StoredUInt uimaxLayerID;
    BSStorage::StoredUInt uinumUsedLayers;
    bool success = !akLoadBuffer.read(sizeof(uimaxLayerID), &uimaxLayerID) &&
                   !akLoadBuffer.read(sizeof(uinumUsedLayers), &uinumUsedLayers);
    if (success) {
        unsigned oldSize = kLayers.size;
        if (uimaxLayerID >= oldSize) {
            unsigned newSize = uimaxLayerID + 1;
            BSTArray_BSInputEnableManager_EnableLayer_BSTArrayHeapAllocator_SetSize(&kLayers, newSize);
            BSTArray_SetSize_BSInputEnableLayer(&kLayerWrappers, newSize);
            for (unsigned i = oldSize; i < newSize; ++i) {
                void *memory = MemoryManager::Instance().Allocate(sizeof(BSInputEnableLayer), 0, false);
                BSInputEnableLayer *layer = new (memory) BSInputEnableLayer(i);
                static_cast<LayerHandle *>(kLayerWrappers.data)[i].set(layer);
            }
            if (kDebugNames.size > 0)
                BSTArray_BSFixedString_BSTArrayHeapAllocator_SetSize(&kDebugNames, newSize);
        }
        const LayerRange savedLayers(uinumUsedLayers);
        for (unsigned i = 0; success && savedLayers.Contains(i); ++i) {
            unsigned uiLayerID;
            if (!akLoadBuffer.Read(uiLayerID) && uiLayerID < kLayers.size) {
                success = static_cast<EnableLayer *>(kLayers.data)[uiLayerID].Load(akLoadBuffer);
                BSFixedString sdebugString;
                if (success && !ReadString(akLoadBuffer, sdebugString)) {
                    success = true;
                    if (uiLayerID < kDebugNames.size)
                        static_cast<BSFixedString *>(kDebugNames.data)[uiLayerID] = sdebugString;
                } else
                    success = false;
            } else
                success = false;
        }

        if (success) {
            LockCache(kCacheLock);
            uiCachedInputUserEventsFlags = ~0u;
            uiCachedOtherInputEventsFlags = ~0u;
            unsigned &userCache = uiCachedInputUserEventsFlags;
            unsigned &otherCache = uiCachedOtherInputEventsFlags;
            for (unsigned i = 0; i < kLayers.size; ++i) {
                if (static_cast<LayerHandle *>(kLayerWrappers.data)[i].layer->refCount > 1) {
                    const EnableLayer &layer = static_cast<EnableLayer *>(kLayers.data)[i];
                    userCache &= layer.userFlags;
                    otherCache &= layer.otherFlags;
                }
            }
            kCacheLock.Unlock();
        }
    }
    return success;
}
