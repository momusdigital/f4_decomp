// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "shared/BSTListHeapAllocator.h"
#include "shared/BSIAudioEffectChain.h"
#include "types/BSAudioInit.h"

// @f4 0x141ad2190  bsaudio/BSAudioManager.cpp:1318
struct AudioThread {
    uint8_t unk00[0x40];
    uint32_t threadID;
    uint8_t unk44[0xc];
    HANDLE semaphore;
    uint8_t unk58[9];
    bool signal;
};
void BSThread_Initialize(AudioThread* thread, uint32_t stackSize, const char* name);
void BSThread_SetThreadProcessor(AudioThread* thread, uint32_t affinity);
void BSThread_SetName(AudioThread* thread, const char* name);
void BSThread_SetThreadPriority(AudioThread* thread, uint32_t priority);

struct AudioSystem {
    void BSAudioManager_StartAudioThread();

    uint8_t unk00[0x19c];
    uint32_t threadID;
    AudioThread* thread;
    uint32_t unk1a8;
    uint32_t affinity;
};

// Starts the audio update thread on first use and signals it.
void AudioSystem::BSAudioManager_StartAudioThread() {
    if (!thread) {
        return;
    }
    if (thread->threadID == 0) {
        BSThread_Initialize(thread, 0x8000, "LibAudioUpdate");
        threadID = thread->threadID;
        BSThread_SetThreadProcessor(thread, affinity);
        BSThread_SetName(thread, "LibAudioUpdate");
        BSThread_SetThreadPriority(thread, 2);
    }
    if (thread->signal) {
        ReleaseSemaphore(thread->semaphore, 1, 0);
    }
}

// @f4 0x141ad23b0  bsaudio/BSAudioManager.cpp:1300
namespace ns_BSAudioManager_ClearMaps {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *instance, unsigned *fence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *mem, bool aligned);
extern void BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor(void *array);
extern void BSTScatterTableKernel_NoOpFunctor_SndCallbackEntry(unsigned const &key, void const *value);
extern void BSTScatterTableKernel_NoOpFunctor_NiPointer_NiAVObject(unsigned const &key, void const *value);
extern void BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSISoundOutputModel(void const *const &key, void const *const &value);
extern void BSTScatterTableKernel_NoOpFunctor_BSISoundOutputModel_float(void const *const &key, float const &value);
extern void BSTScatterTableKernel_NoOpFunctor_NiAVObject_NiPoint3(void const *const &key, void const *value);

static __forceinline void FreeMemory(void *mem) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, mem, false);
}

class BSAudio {
public:
  virtual void v0();
  virtual void Init();
  virtual void Shutdown();
  virtual void GetGameSound();
  virtual void Release(void *sound);
};
extern BSAudio *tPlatformInstanceS;

class NiAVObject {
public:
  virtual void v0();
  virtual void DeleteThis();
  long refCount;
};

struct BSMultisound {
  void *components[3];
  ~BSMultisound() { BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_dtor(this); }
  static void operator delete(void *mem) { FreeMemory(mem); }
};

struct SoundEntry {
  unsigned key;
  void *value;
  SoundEntry *next;
  __forceinline void Visit() { tPlatformInstanceS->Release(value);
    next = 0;
  }
};
struct StateEntry {
  unsigned key;
  void *value;
  StateEntry *next;
  __forceinline void Visit() {
    FreeMemory(value);
    next = 0;
  }
};
struct MultisoundEntry {
  unsigned key;
  BSMultisound *value;
  MultisoundEntry *next;
  __forceinline void Visit() {
    if (value)
      delete value;
    next = 0;
  }
};
struct CallbackEntry {
  unsigned key;
  void *value[2];
  CallbackEntry *next;
  __forceinline void Visit() { BSTScatterTableKernel_NoOpFunctor_SndCallbackEntry(key, &value);
    next = 0;
  }
};
struct MovingEntry {
  unsigned key;
  NiAVObject *value;
  MovingEntry *next;
  __forceinline void Visit() {
    BSTScatterTableKernel_NoOpFunctor_NiPointer_NiAVObject(key, &value);
    NiAVObject *old = value;
    next = 0;
    if (old) {
      unsigned count = _InterlockedDecrement(&old->refCount);
      if (count == 0)
        old->DeleteThis();
    }
  }
};
struct OutputEntry {
  const void *key;
  const void *value;
  OutputEntry *next;
  __forceinline void Visit() { BSTScatterTableKernel_NoOpFunctor_NiAVObject_BSISoundOutputModel(key, value);
    next = 0;
  }
};
struct FrequencyEntry {
  const void *key;
  float value;
  FrequencyEntry *next;
  __forceinline void Visit() { BSTScatterTableKernel_NoOpFunctor_BSISoundOutputModel_float(key, value);
    next = 0;
  }
};
struct LocationEntry {
  const void *key;
  float value[3];
  LocationEntry *next;
  __forceinline void Visit() { BSTScatterTableKernel_NoOpFunctor_NiAVObject_NiPoint3(key, &value);
    next = 0;
  }
};

template <class E> struct ScatterBase {
  unsigned pad08, capacity, freeList, freeCount;
  void *sentinel, *allocator;
  E *entries;
  __forceinline void Clear() {
    if (entries) {
      E *entry = entries;
      unsigned n = capacity;
      if (n)
        do {
          --n;
          if (entry->next)
            entry->Visit();
          ++entry;
        } while (n);
    } else {
      capacity = 0;
    }
    freeList = capacity;
    freeCount = capacity;
  }
};
template <class E> struct ScatterTable {
  void *pad00;
  ScatterBase<E> table;
};

struct CallbackTable {
  void *pad00;
  unsigned pad08, capacity;
  unsigned long long freeSlots;
  void *sentinel, *allocator;
  CallbackEntry *entries;
};
extern CallbackTable CallBackMap;

class BSAudioManager {
  char pad00[0x28];
  ScatterTable<SoundEntry> SoundMap;
  ScatterTable<StateEntry> SoundStateMap;
  ScatterTable<MovingEntry> MovingRefrMap;
  ScatterTable<OutputEntry> OutputOverrideMap;
  ScatterTable<FrequencyEntry> OPMFrequencyOverrideMap;
  ScatterTable<MultisoundEntry> MultisoundMap;
  ScatterTable<LocationEntry> LocationOverrideMap;

protected:
  void ClearMaps();
};

// src: PC_PDB_2019 0x141ad23b0
void BSAudioManager::ClearMaps() {
  SoundMap.table.Clear();
  SoundStateMap.table.Clear();
  MultisoundMap.table.Clear();
  CallbackTable &global = CallBackMap;
  if (global.entries) {
    CallbackEntry *entry = global.entries;
    unsigned n = global.capacity;
    if (n)
      do {
        --n;
        if (entry->next)
          entry->Visit();
        ++entry;
      } while (n);
    FreeMemory(global.entries);
    global.entries = 0;
  }
  global.capacity = 0;
  global.freeSlots = 0;
  MovingRefrMap.table.Clear();
  OutputOverrideMap.table.Clear();
  OPMFrequencyOverrideMap.table.Clear();
  LocationOverrideMap.table.Clear();
}
}   // namespace ns_BSAudioManager_ClearMaps

// @f4 0x141ad2700  bsaudio/BSAudioManager.cpp:1854
namespace ns_BSAudioManager_AddToCache {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apInstance, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}


template <class T, class Allocator>
class BSTList
{
public:
    struct Node
    {
        Node* pNext;
        Node* pPrev;
        T Item;
    };

    __declspec(noalias) bool AddFront(const T& arItem);

    bool IsEmpty() const { return !pSentinel || pSentinel->pNext == pSentinel; }

    void RemoveNode(Node* apNode)
    {
        apNode->pPrev->pNext = apNode->pNext;
        apNode->pNext->pPrev = apNode->pPrev;
        apNode->pPrev = 0;
        apNode->pNext = 0;
        GetMemoryManager().Deallocate(apNode, false);
    }

    Node* pSentinel;
};

class BSAudioDataSrcBase
{
public:
    virtual ~BSAudioDataSrcBase();
    virtual unsigned int GetDataSize() const;

    unsigned int uiRefCount;
    unsigned int uiStateFlags;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

namespace BSResource
{
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };
}


class BSSoundMessage;
class BSISoundCategory;
class BSISoundOutputModel;
class BSGameSound
{
public:
    virtual ~BSGameSound();
    virtual void ReservedSlot01();
    virtual void ReservedSlot02();
    virtual void ReservedSlot03();
    virtual void ReservedSlot04();
    virtual void ReservedSlot05();
    virtual void ReservedSlot06();
    virtual void ReservedSlot07();
    virtual void ReservedSlot08();
    virtual void ReservedSlot09();
    virtual void ReservedSlot10();
    virtual void CopyFrom(BSGameSound* apSource, bool abFull);

    unsigned int GetCachedSize() const
    {
        if (spSource && (spSource->uiStateFlags & 0x3000000))
            return spSource->GetDataSize();
        return 0;
    }

    void* pMonitors;
    unsigned int uiMonitorCapacity;
    unsigned int uiMonitorSize;
    void* pMonitorBuffer[3];
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    BSResource::ID File;
    BSSoundMessage* pQueuedMessagesHead;
    BSSoundMessage* pQueuedMessagesTail;
    BSTSmartPointer<BSAudioDataSrcBase> spSource;
    const BSISoundCategory* pCategory;
    const BSISoundOutputModel* pOutputModel;
    const BSIAudioEffectChain* pEffectChain;
    unsigned __int64 uiLastPositionSetTime;
    unsigned int uiSoundID;
    unsigned int uiSoundTypeFlags;
    unsigned int uiStateFlags;
    unsigned int uiSourceID;
    unsigned int uiAlternateID;
    float fCurrentVolume;
    float fDistanceToListener;
    float fInitialFrequencyMult;
    float fCurrentFreqModifier;
    unsigned short usStaticAttenuation;
    unsigned short usSystemAttenuation;
    unsigned short usDistanceAttenuation;
    unsigned short usFaderAttenuation;
    unsigned char ucFreqBase;
    unsigned char ucFreqVariance;
    unsigned char ucPriority;
    unsigned char ucMaxDistCoeff;
    unsigned char ucReverbIndex;
};

class BSAudio
{
public:
    virtual ~BSAudio();
    virtual void ReservedSlot01();
    virtual void ReservedSlot02();
    virtual BSGameSound* Create(const void* apType);
    virtual void Destroy(BSGameSound* apSound);
};

extern BSAudio* tPlatformInstanceS;
extern volatile long uiNextID;
extern const char NullID;
extern BSSpinLock CacheSpinLock;

struct ScatterTableStorage
{
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiCapacity;
    unsigned int uiReserved0c;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    void* pReserved28;
};


class SoundMessageStack;
class BSAudioManagerThread;
class BSAudioManager
{
public:
    bool IsInCache(unsigned __int64 auiFileKey) const;
    void AddToCache(BSGameSound* apToCache);

    void AddCachedSound(BSGameSound* apSound) { CachedSoundList.AddFront(apSound); }

    bool QStateFlag(unsigned int auiBit) const { return ((uiStateFlags >> auiBit) & 1) != 0; }

    int iMessageListIndex;
    int iMessageProcessingListIndex;
    void* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    ScatterTableStorage SoundMap;
    ScatterTableStorage SoundStateMap;
    ScatterTableStorage MovingRefrMap;
    ScatterTableStorage OutputOverrideMap;
    ScatterTableStorage OPMFrequencyOverrideMap;
    ScatterTableStorage MultisoundMap;
    ScatterTableStorage LocationOverrideMap;
    void* SyncManager[3];
    BSTList<BSGameSound*, BSTListHeapAllocator> CachedSoundList;
    unsigned int uiCurrentCacheSize;
    unsigned int uiAudioThreadID;
    BSAudioManagerThread* pUpdateThread;
    unsigned int uiAudioThreadSleepTime;
    unsigned int uiAudioHWThread;
    BSAudioInit InitSettings;
    unsigned int uiAudioCacheSize;
    unsigned int uiMaxAudioCacheSize;
    unsigned int uiMaxSizeForCachedSound;
    unsigned int uiStateFlags;
};

void BSAudioManager::AddToCache(BSGameSound* apToCache)
{
    if (QStateFlag(3))
    {
        const unsigned int uiMaxSize = uiMaxSizeForCachedSound;
        if (apToCache && apToCache->GetCachedSize() <= uiMaxSize &&
            !(apToCache->uiSoundTypeFlags & 0x80) && apToCache->ucPriority <= 0x80)
        {
            CacheSpinLock.Lock();
            if (!IsInCache((static_cast<unsigned __int64>(apToCache->File.uiDir) << 32) | apToCache->File.uiFile))
            {
                BSGameSound* pnewCopy = tPlatformInstanceS->Create(&NullID);
                pnewCopy->uiSoundTypeFlags = apToCache->uiSoundTypeFlags;
                pnewCopy->CopyFrom(apToCache, false);
                pnewCopy->uiSoundID = _InterlockedIncrement(&uiNextID);
                BSGameSound* pCopy = pnewCopy;
                pnewCopy->uiSoundTypeFlags = apToCache->uiSoundTypeFlags | 0x40;
                CachedSoundList.AddFront(pnewCopy);
                uiCurrentCacheSize += pCopy->GetCachedSize();
                while (uiCurrentCacheSize > uiAudioCacheSize && !CachedSoundList.IsEmpty())
                {
                    BSTList<BSGameSound*, BSTListHeapAllocator>::Node* pNode = CachedSoundList.pSentinel->pPrev;
                    if (pCopy == pNode->Item)
                        break;
                    BSGameSound* poldCachedSound = pNode->Item;
                    pNode->pPrev->pNext = pNode->pNext;
                    pNode->pNext->pPrev = pNode->pPrev;
                    pNode->pPrev = 0;
                    pNode->pNext = 0;
                    GetMemoryManager().Deallocate(pNode, false);
                    if (poldCachedSound->uiSoundTypeFlags & 0x200)
                    {
                        CachedSoundList.AddFront(poldCachedSound);
                    }
                    else
                    {
                        uiCurrentCacheSize -= poldCachedSound->GetCachedSize();
                        tPlatformInstanceS->Destroy(poldCachedSound);
                    }
                }
            }
            CacheSpinLock.Unlock();
        }
    }
}
}   // namespace ns_BSAudioManager_AddToCache

// @f4 0x141ad2eb0  bsaudio/BSAudioManager.cpp:2048
namespace ns_BSAudioManager_Precache_BSGameSound {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSGameSound
{
    char pad00[0x48];
    uint32_t File_uiFile;         // 0x48
    uint32_t File_uiExt;        // 0x4c? placeholder
    uint32_t File_uiDir;       // 0x50
    char pad54[0x94 - 0x54];
    uint32_t uiSoundTypeFlags;       // 0x94
    uint32_t uiStateFlags;       // 0x98
};

struct BSAudioManager
{
    char pad00[0x208];
    uint32_t uiMaxSizeForCachedSound;           // 0x208
    bool BSAudioManager_Precache_BSGameSound(BSGameSound* node);
};

struct Queue;
extern Queue* pIOManager_2;

bool BSSystemFileStreamer_QEnabled() throw();
bool ShouldCache(BSGameSound* node, uint32_t key) throw();
bool BSAudioManager_IsInCache(BSAudioManager* owner, uint64_t id) throw();
void* AllocateDefaultAlignedBytes(size_t size) throw();
void* AudioLoadToCacheTask_ctor(void* memory, BSGameSound* node) throw();
void IOManager_AddTask(Queue* queue, void* item) throw();

bool BSAudioManager::BSAudioManager_Precache_BSGameSound(BSGameSound* apToCache)
{
    ScopedMemoryContext context(0x2f);
    bool result = false;
    if (!BSSystemFileStreamer_QEnabled() && pIOManager_2 && ShouldCache(apToCache, uiMaxSizeForCachedSound)
        && !BSAudioManager_IsInCache(this, ((uint64_t)apToCache->File_uiDir << 32) | apToCache->File_uiFile))
    {
        apToCache->uiSoundTypeFlags |= 0x40;
        void* memory = AllocateDefaultAlignedBytes(0x68);
        void* item = memory ? AudioLoadToCacheTask_ctor(memory, apToCache) : 0;
        apToCache->uiStateFlags |= 1;
        IOManager_AddTask(pIOManager_2, item);
        result = true;
    }
    return result;
}
}   // namespace ns_BSAudioManager_Precache_BSGameSound
