// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include "BSSoundHandle.h"

// @f4 0x141aca5d0  bsaudio/BSAudioManager.cpp:3704
namespace ns_BSAudioManager_GetSoundHandle {
struct BSAudioManager;


struct BSISoundDescriptor
{
    struct ExtraResolutionData
    {
        uint32_t uiTypeID;
        unsigned char pad04[4];
        void* pPayload;
    };

    struct Resolution;

    virtual ~BSISoundDescriptor();
    virtual bool Resolve(Resolution& resolution, float distance, ExtraResolutionData* data) const = 0;
    virtual void FUN_10() const = 0;
    virtual void FUN_18() const = 0;
    virtual bool IsMultisound() const = 0;
};

struct ID
{
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct SmallArrayStorage
{
    uint32_t capacity : 31;
    uint32_t localStorage : 1;
    uint32_t allocationSize;
    void* allocation;
    uint64_t inlineItems[2];
};

void BSResource_ID_ctor_char_BSResourceID(ID* id, const char* path);
void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayStorage* allocator);

struct BSISoundDescriptor::Resolution
{
    ID resource;
    uint32_t playbackFlags;
    uint32_t volume;
    uint32_t frequency;
    uint64_t distanceRange;
    __m128i outputCharacteristics;
    SmallArrayStorage storage;
    BSTArrayBase array;

    void Init(const char* path)
    {
        BSResource_ID_ctor_char_BSResourceID(&resource, path);
        storage.capacity = 0;
        playbackFlags = 0;
        volume = 0;
        frequency = 0;
        distanceRange = 0;
        outputCharacteristics = _mm_setzero_si128();
        storage.localStorage = 1;
        BSTArrayBase_ctor(&array);
    }

    void Clear()
    {
        if (storage.localStorage || storage.allocation)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
            array.size = 0;
        }
        BSTArrayBase_dtor(&array);
    }
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern __declspec(thread) unsigned int etMemContextS;
struct AutoCtx { unsigned int prev; AutoCtx() : prev(etMemContextS) { etMemContextS = 0x2f; } ~AutoCtx() { etMemContextS = prev; } };
void atexit_BSFixedString_QEmptyString_empty();
extern "C" int atexit_atonexit(void (*func)());
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
const char* BSFixedString_QString(const BSFixedString* string);
bool BSAudioManager_GetMultisoundHandle(BSAudioManager* manager, BSSoundHandle& handle, const BSISoundDescriptor& descriptor,
                   float distance, uint32_t flags, BSISoundDescriptor::ExtraResolutionData* data);
bool BSAudioManager_GetSoundHandleFromResolution(BSAudioManager* manager, BSSoundHandle& handle, const BSISoundDescriptor::Resolution& resolution, uint32_t flags);

struct BSAudioManager
{
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
                        unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};

// src: PC_PDB_2019 0x141aca5d0
bool BSAudioManager::GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
                                    unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData)
{
    AutoCtx ctx;
    bool res = false;

    unsigned int initFlags = BSFixedString_QEmptyString_local_static_guard;
    if ((initFlags & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = initFlags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    BSISoundDescriptor::Resolution resolution;
    resolution.Init(BSFixedString_QString(&BSFixedString_QEmptyString_empty));

    arHandle.iSoundID = static_cast<uint32_t>(-1);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(&arHandle) + 4) = 0;

    if (arDescriptor.IsMultisound())
    {
        res = BSAudioManager_GetMultisoundHandle(this, arHandle, arDescriptor, afDistance, auiUsageFlags, apData);
    }
    else if (arDescriptor.Resolve(resolution, afDistance, apData))
    {
        res = BSAudioManager_GetSoundHandleFromResolution(this, arHandle, resolution, auiUsageFlags);
    }

    resolution.Clear();
    return res;
}
}   // namespace ns_BSAudioManager_GetSoundHandle

// @f4 0x141ad37a0  bsaudio/BSAudioManager.cpp:780
namespace ns_TrackPendingIO {
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  void *GetData() { return ExtendedBuffer.allocator.GetBuffer(); }
  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  __forceinline T *beginN(unsigned n) {
    if (!n)
      return 0;
    return this->GetData();
  }
  __forceinline T *endN(unsigned n) {
    if (!n)
      return 0;
    return this->GetData() + n;
  }
  ~BSTArray() {
    if (this->GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

class BSGameSound {
public:
  unsigned char prefix[0x48];
  struct FileID {
    unsigned uiFile, uiExt, uiDir;
  } File;
  unsigned char playback[0x48];
  unsigned uiSourceID;
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, const void *, unsigned,
                          unsigned) throw();
extern void BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor(void *, const void *) throw();
extern char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[], BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
struct AllocatorRef {
  const void *table;
  void *allocator;
  BSTArrayBase::IAllocatorFunctor &get() {
    return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor *>(this);
  }
};
namespace {
struct PendingAudioIO {
  unsigned long long key;
  unsigned handle;
  unsigned pad;
  PendingAudioIO(unsigned long long id, unsigned source)
      : key(id), handle(source) {}
  BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>> sounds;
};
} // namespace

class PendingIterBase {
public:
  ~PendingIterBase() {}
};

struct PendingIter : PendingIterBase {
  PendingAudioIO *ptr;
  PendingIter(PendingAudioIO *p) : ptr(p) {}
  PendingAudioIO *operator->() const { return ptr; }
  PendingIter &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const PendingIter &o) const { return ptr != o.ptr; }
};

struct PendingList : public BSTArrayHeapAllocator, public BSTArrayBase {
  __forceinline PendingIter begin() {
    if (!size)
      return PendingIter(0);
    return PendingIter(static_cast<PendingAudioIO *>(data));
  }
  __forceinline PendingIter end() {
    return PendingIter(!size ? 0 : static_cast<PendingAudioIO *>(data) + size);
  }
};

extern PendingList PendingIOA;

// src: PC_PDB_2019 0x141ad37a0
bool TrackPendingIO(BSGameSound *apSound) {
  PendingList &list = PendingIOA;
  unsigned handle = apSound->uiSourceID;
  unsigned idHigh = apSound->File.uiDir;
  unsigned idLow = apSound->File.uiFile;
  bool found = false;
  PendingIter it = list.begin();
  while (!found && it != list.end()) {
    if ((((unsigned long long)idHigh << 32) | idLow) == it->key ||
        (handle && it->handle == handle))
      found = true;
    else
      ++it;
  }
  if (found) {
    BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>> &sounds =
        it->sounds;
    const unsigned capacity = it->sounds.ExtendedBuffer.allocator.uiAllocSize;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> functor(&sounds);
    unsigned index =
        sounds.AddUninitialized(functor, capacity, sizeof(apSound));
    if (index != ~0u)
      new (static_cast<BSGameSound **>(sounds.GetData()) + index)
          BSGameSound *(apSound);
  } else {
    PendingAudioIO entry(
        (static_cast<unsigned long long>(idHigh) << 32) | idLow, handle);

    BSTArrayBase_ctor(&entry.sounds);
    AllocatorRef initial = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable, &entry.sounds};
    BSTArrayBase_InitialReserve(&entry.sounds, &initial, 4, sizeof(apSound));
    initial.table = BSTArrayBase_IAllocatorFunctor_vftable;
    unsigned index;
    {
      AllocatorRef outer = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &list};
      index = list.AddUninitialized(outer.get(), list.capacity, sizeof(entry));
      outer.table = BSTArrayBase_IAllocatorFunctor_vftable;
    }
    PendingAudioIO *dest = static_cast<PendingAudioIO *>(list.data) + index;
    if (dest) {
      dest->key = entry.key;
      dest->handle = entry.handle;
      BSTArray_BSGameSound_BSTSmallArrayHeapAllocator_32_ctor(&dest->sounds, &entry.sounds);
    }
  }
  return found;
}
}   // namespace ns_TrackPendingIO

// @f4 0x141ad39d0  bsaudio/BSAudioManager.cpp:799
namespace ns_PendingIOComplete {
// The small-buffer block of a BSTSmallArray; bit 31 of the capacity marks the local buffer.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacity;  // 00
};

template <uint32_t BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }

    union {
        void* heap;
        char local[BUFFER_SIZE];
    };  // 08
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : item(item) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *item; }
    T* operator->() const { return item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

void BSTArrayBase_dtor(BSTArrayBase* base);

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    typedef BSTArrayIterator<T> iterator;

    T* GetItems() { return static_cast<T*>(this->GetData()); }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetItems() const { return static_cast<T*>(data); }
    iterator begin() { return iterator(!size ? nullptr : GetItems()); }
    iterator end() { return iterator(!size ? nullptr : GetItems() + size); }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moveCount = tail < count ? tail : count;
        T* items = GetItems();
        for (uint32_t i = 0; i < count; ++i) {
            items[index + i].~T();
        }
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }
};

class SoundParams
{
public:
    virtual void OutputModelChangedImpl();
    virtual void Unk01();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual void SyncOpen();
    virtual void StartAsyncOpen();
    virtual void TestAsyncOpenReady();
    virtual void FinishAsyncOpen();
    virtual void HandleExternalOpen();
    virtual void Prepare();
    virtual void Apply(void* source, bool immediate);  // 58
};

struct SoundRequest;

class BSGameSound
{
public:
    virtual void OutputModelChangedImpl();
    virtual void Unk01();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual void SyncOpen();
    virtual void StartAsyncOpen();
    virtual void TestAsyncOpenReady();
    virtual void FinishAsyncOpen();
    virtual void HandleExternalOpen();
    virtual void Prepare();
    virtual void Apply(SoundParams* params, bool immediate);  // 58

protected:
    bool OpenResult(bool success);

    friend void PendingIOComplete(SoundRequest* request, bool apply);
};

struct SoundPoolKey;

class BSAudio
{
public:
    virtual void Unk00();
    virtual void Init();
    virtual void Shutdown();
    virtual SoundParams* Acquire(SoundPoolKey* key);  // 18
    virtual void Release(SoundParams* params);        // 20
};

struct SoundEntry
{
    uint64_t key;                           // 00
    uint32_t id;                            // 08
    BSTSmallArray<BSGameSound*, 4> sounds;  // 10
};

struct SoundRequest
{
    char pad00[0x48];
    uint32_t keyLow;  // 48
    uint32_t pad4C;
    uint32_t keyHigh;  // 50
    char pad54[0x9C - 0x54];
    uint32_t id;  // 9C
};

extern BSAudio* tPlatformInstanceS;
extern SoundPoolKey NullID;
extern BSTArray<SoundEntry> PendingIOA;

void OverrideCacheValues(BSGameSound* sound, SoundParams* params);

void PendingIOComplete(SoundRequest* apSound, bool abSucceeded)
{
    BSTArray<SoundEntry>& entries = PendingIOA;
    uint32_t id = apSound->id;
    uint32_t keyHigh = apSound->keyHigh;
    uint32_t keyLow = apSound->keyLow;
    bool found = false;
    BSTArray<SoundEntry>::iterator it = entries.begin();
    while (!found && it != entries.end()) {
        if (((static_cast<uint64_t>(keyHigh) << 32) | keyLow) == it->key || (id && it->id == id)) {
            found = true;
        } else {
            ++it;
        }
    }
    if (found) {
        SoundEntry& entry = *it;
        if (abSucceeded) {
            for (BSGameSound* sound : entry.sounds) {
                SoundParams* params = tPlatformInstanceS->Acquire(&NullID);
                params->Apply(apSound, false);
                OverrideCacheValues(sound, params);
                sound->Apply(params, false);
                tPlatformInstanceS->Release(params);
            }
        } else {
            for (BSGameSound* sound : entry.sounds) {
                sound->OpenResult(false);
            }
        }
        entries.RemoveFast(static_cast<uint32_t>(it.item - entries.GetItems()), 1);
    }
}
}   // namespace ns_PendingIOComplete
