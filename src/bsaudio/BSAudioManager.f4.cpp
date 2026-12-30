// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "BSReadWriteLock.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include <windows.h>
#include "Setting.h"
#include "BSScrapArray.h"
#include <string.h>
#include "shared/BSIntToType.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/BSISoundCategory.h"
#include "NiPointer.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSIAudioEffectChain.h"
#include "shared/BSTListHeapAllocator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/Sound.h"
#include "types/BSGameSound.h"
#include "types/BSMultisound.h"
#include "types/BSSoundInfo.h"
#include "types/SoundMessageList.h"
#include "types/SoundMessageStack.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSAudioDataSrcBase.h"
#include "types/NiObjectGarbage.h"
#include "types/BSAudio.h"
#include "types/BSNullImplAudio.h"
#include "enums/SOUND_MSG.h"

// @f4 0x141ac96b0  bsaudio/BSAudioManager.cpp:4425
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_SyncedPlaybackManager_HandleSeek {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class BSGameSound;

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

struct SyncedSeekInfo : BSIntrusiveRefCounted {
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
  BSTArray<unsigned, BSTArrayHeapAllocator> soundIDs;
  ~SyncedSeekInfo() {
    if (soundIDs.data) {
      soundIDs.Deallocate();
      soundIDs.size = 0;
    }
  }
};

struct SyncedSeekPtr {
  SyncedSeekInfo *ptr;
};

template <class T> struct SoundIndex {
  struct Entry {
    unsigned key;
    T *value;
    Entry *next;
  };
  unsigned allocatorState, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;
  Entry *find(const unsigned &key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *e = 0;
    if (entries) {
      Entry *p = entries + ((capacity - 1) & hash);
      if (p && p->next) {
        do {
          if (p->key == key) {
            e = p;
            break;
          }
          p = p->next;
        } while (p && p != sentinel);
      }
    }
    return e;
  }
  bool get(const unsigned &key, T *&out) const {
    Entry *e = find(key);
    bool found = e != 0;
    if (!found)
      return false;
    out = e->value;
    return found;
  }
};
extern SoundIndex<SyncedSeekInfo> SyncedSeeksM_at_8;
struct SoundGroup;
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  void *pMessages[2], *pFreeMessages, *pGarbageMessages;
  struct {
    void *tableTraits;
    SoundIndex<BSGameSound> table;
  } SoundMap;
  class SyncedPlaybackManager {
    BSTArray<SoundGroup *, BSTArrayHeapAllocator> SyncFamilies;
    BSGameSound *GetSoundForID(unsigned auiSoundID);
  public:
    bool HandleSeek(BSGameSound &arSound, unsigned auiSeekMS);
  };
};
class BSGameSound {
public:
  struct Methods {
    void *soundOperations[15];
    void (*seek)(BSGameSound *, unsigned);
    void (*pause)(BSGameSound *);
  } *methods;
  char properties[0x88];
  unsigned soundID;
};
struct SoundGroup {
  unsigned capacity;
  union Buffer {
    unsigned inlineIDs[2];
    unsigned *heapIDs;
  } data;
  unsigned count;
};
struct FindGroup {
  SoundGroup *&result;
  unsigned id;
};
extern void BSTArray_ForEach_lambda_5c0da078(void *, FindGroup *);
extern SyncedSeekInfo *SyncedSeekInfo_ctor(void *, unsigned);
// The insertion call passes the table and the empty previous-value handler by address.
extern bool BSTScatterTableKernel_SetAt_BSAudioManager_2(void *, void *, unsigned, const unsigned &, const SyncedSeekPtr &,
                          void *);
extern void BSTScatterTableBase_Rehash_SyncedSeekInfo(void *);
extern BSAudioManager *tManagerInstanceS;

// src: PC_PDB_2019 0x141ac96b0
bool BSAudioManager::SyncedPlaybackManager::HandleSeek(BSGameSound &arSound,
                                                       unsigned auiSeekMS) {
  SoundGroup *group = 0;
  FindGroup find = {group, arSound.soundID};
  BSTArray_ForEach_lambda_5c0da078(&SyncFamilies, &find);
  SoundGroup *active = group;
  if (active) {
    const SoundGroup::Buffer &buffer = active->data;
    unsigned uibossID = (active->capacity & 0x80000000 ? buffer.inlineIDs : buffer.heapIDs)[0];
    unsigned bossKey = uibossID;
    BSGameSound *boss = GetSoundForID(bossKey);
    SyncedSeekPtr info;
    SyncedSeekPtr held;
    info.ptr = held.ptr = 0;
    const unsigned &count = active->count;
    if (count > 1) {
      SyncedSeekInfo *value = 0;
      if (SyncedSeeksM_at_8.get(bossKey, value)) {
        if (value) {
          held.ptr = value;
          held.ptr->IncRef();
          active = group;
          info.ptr = held.ptr;
        }
      } else {
        void *storage = MemoryManager::Instance().Allocate(sizeof(SyncedSeekInfo), 0, false);
        if (storage)
          value = SyncedSeekInfo_ctor(storage, count - 1);
        if (value) {
          value->IncRef();
          held.ptr = value;
          bossKey = uibossID;
          active = group;
          info.ptr = value;
        }
        unsigned crc;
        BSCRC32::GenerateCRC(crc, bossKey, 0);
        unsigned hash = crc;
        struct NoOpPreviousValueFunctor {} previous;
        while (!BSTScatterTableKernel_SetAt_BSAudioManager_2(&SyncedSeeksM_at_8, SyncedSeeksM_at_8.entries, hash,
                              uibossID, info, &previous))
          BSTScatterTableBase_Rehash_SyncedSeekInfo(&SyncedSeeksM_at_8);
      }
    }

    for (unsigned i = 1; i < count; ++i) {
      unsigned id = (active->capacity & 0x80000000 ? buffer.inlineIDs : buffer.heapIDs)[i];
      BSGameSound *sound = 0;
      SoundIndex<BSGameSound>::Entry *entry = tManagerInstanceS->SoundMap.table.find(id);
      if (entry)
        sound = entry->value;
      sound->methods->pause(sound);
      auto &ids = held.ptr->soundIDs;
      unsigned capacity = ids.capacity;
      unsigned index = ids.AddUninitialized(
          BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&ids), capacity, sizeof(unsigned));
      if (index != ~0u) {
        unsigned *dest = static_cast<unsigned *>(ids.data) + index;
        if (dest)
          *dest = id;
      }
    }
    boss->methods->seek(boss, auiSeekMS);
    if (held.ptr && !held.ptr->DecRef()) {
      held.ptr = info.ptr;
      held.ptr->~SyncedSeekInfo();
      MemoryManager::Instance().Deallocate(held.ptr, false);
    }
    return true;
  }
  return false;
}
}   // namespace ns_BSAudioManager_SyncedPlaybackManager_HandleSeek
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141ac9ab0  bsaudio/BSAudioManager.cpp:1117
namespace ns_BSAudioManager_InitSDM {
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
public:
    friend class BSAudioManager;
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
void BSAudioAPIInitializer_InitSDM();

extern BSNullImplAudio NullAudioPlatform;

class BSAudioManager {
public:
    BSAudioManager() throw();
    static void InitSDM();
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    char pad[568];
};
extern BSAudioManager* tManagerInstanceS;
extern BSAudio* tPlatformInstanceS;

// src: PC_PDB_2019 0x141ac9ab0
void BSAudioManager::InitSDM()
{
    MemoryContextScope scope(0x2e);
    BSAudioAPIInitializer_InitSDM();
    tManagerInstanceS = new BSAudioManager();
    tPlatformInstanceS = &NullAudioPlatform;
}
}   // namespace ns_BSAudioManager_InitSDM

// @f4 0x141ac9b60  bsaudio/BSAudioManager.cpp:1126
namespace ns_BSAudioManager_KillSDM {
extern __declspec(thread) uint32_t etMemContextS;

struct ScopedMemContext {
    explicit ScopedMemContext(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemContext() { etMemContextS = uiSaved; }
    uint32_t uiSaved;
};

class BSFixedString;

class BSAudio {
public:
    virtual void vf00();
    virtual void Init();
    virtual void Shutdown();
    virtual void GetGameSound();
    virtual void ReleaseGameSound();
    virtual const BSFixedString& GetSystemName();
};

template <class T>
struct IBSTCreator {
    virtual void vf00();
    virtual void Init();
    virtual void Destroy(T* apObject) const = 0;
};


template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager {
public:
    const Creator* GetFactory(const Key& arKey);
};

namespace BSAudioAPIInitializer {
void KillSDM();
}

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
    friend class BSAudioManager;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSAudio* tPlatformInstanceS;
extern BSAudio NullAudioPlatform;

class BSAudioManager {
public:
    static void KillSDM();
protected:
    ~BSAudioManager();
};

extern BSAudioManager* tManagerInstanceS;

// src: PC_PDB_2019 0x141ac9b60
void BSAudioManager::KillSDM()
{
    ScopedMemContext kContext(0x2e);

    BSAudio* pPlatform = tPlatformInstanceS;
    if (pPlatform && pPlatform != &NullAudioPlatform) {
        const BSFixedString& rName = pPlatform->GetSystemName();
        typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> FactoryMgr;
        const IBSTCreator<BSAudio>* pFactory = BSTSingletonImplicit<FactoryMgr>::QInstance().GetFactory(rName);
        if (pFactory) {
            pFactory->Destroy(pPlatform);
        }
    }

    tPlatformInstanceS = 0;
    BSAudioAPIInitializer::KillSDM();

    BSAudioManager* pManager = tManagerInstanceS;
    if (pManager) {
        pManager->~BSAudioManager();
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(pManager, false);
    }
    tManagerInstanceS = 0;
}
}   // namespace ns_BSAudioManager_KillSDM

// @f4 0x141aca190  bsaudio/BSAudioManager.cpp:1271
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_Shutdown {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// The block of a small array: the items live inside the object until they outgrow it.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        void* heapItems;
        void* localItems[4];
    };
};

template <class T>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray() { Clear(); }

    T* Items() { return static_cast<T*>(isLocal ? static_cast<void*>(localItems) : heapItems); }

    void Clear()
    {
        if (Items()) {
            Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void DestructItems(uint32_t first, uint32_t count)
    {
        T* items = static_cast<T*>(data) + first;
        for (uint32_t index = 0; index < count; ++index) {
            items[index].~T();
        }
    }

    void Clear()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};


// The sounds waiting on one loading request.
struct PendingSoundRequest {
    uint64_t requestKey;
    uint64_t requestData;
    BSTSmallArray<BSGameSound*> sounds;
};

extern int32_t AudioLoadTask_uiTaskCount;                         // audio requests still being served
extern BSTArray<PendingSoundRequest> PendingIOA;   // requests waiting for their sounds



class BSAudioManagerThread {
public:
    virtual ~BSAudioManagerThread();
};

// A hash map's table header.
struct SoundHashMap {
    uint64_t hashPolicy;
    uint32_t reserved;
    uint32_t tableSize;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    uint64_t allocatorPad;
    void* entries;
};

struct SyncedPlaybackManager {
    void* families;
    uint32_t familyCapacity;
    uint32_t familyCount;
    uint64_t lock;
};

class BSAudioManager {
public:
    void Shutdown();

    int32_t iMessageListIndex;
    int32_t iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    SoundHashMap SoundMap;
    SoundHashMap SoundStateMap;
    SoundHashMap MovingRefrMap;
    SoundHashMap OutputOverrideMap;
    SoundHashMap OPMFrequencyOverrideMap;
    SoundHashMap MultisoundMap;
    SoundHashMap LocationOverrideMap;
    SyncedPlaybackManager SyncManager;
    void* CachedSoundList;
    uint32_t uiCurrentCacheSize;
    uint32_t uiAudioThreadID;
    BSAudioManagerThread* pUpdateThread;
    uint32_t uiAudioThreadSleepTime;
    uint32_t uiAudioHWThread;
    uint64_t InitSettings[10];
    uint32_t uiAudioCacheSize;
    uint32_t uiMaxAudioCacheSize;
    uint32_t uiMaxSizeForCachedSound;
    uint32_t uiStateFlags;

protected:
    void StopAudioThread();
};

// Stops the audio system: waits for requests in flight, drops the pending ones, stops and frees the update
// thread and empties the message queues.
// src: PC_PDB_2019 0x141aca190
void BSAudioManager::Shutdown()
{
    AllocationContextScope scope;
    scope.Enter(0x2e);

    uiStateFlags &= ~1u;
    while (AudioLoadTask_uiTaskCount != 0) {
        Sleep(1);
    }
    PendingIOA.Clear();

    StopAudioThread();
    delete pUpdateThread;
    pUpdateThread = 0;

    for (uint32_t index = 0; index < 2; ++index) {
        pMessages[index]->Clear();
    }
    pFreeMessages->Clear();
    pGarbageMessages->Clear();

    scope.Leave();
}
}   // namespace ns_BSAudioManager_Shutdown
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141aca3d0  bsaudio/BSAudioManager.cpp:3627
namespace ns_BSAudioManager_GetSoundHandleByFile {
struct BSSoundHandle {
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t uiState;
};

namespace BSResource {
struct ID;
}

class BSSoundMessage;
struct RenderCommand;

enum SOUND_MSG {
    SOUND_MSG_PLAY_FILE = 0x16
};

class BSGameSound {
public:
    uint8_t unk00[0x90];
    uint32_t uiID;
    uint32_t uiUsageFlags;
    uint8_t unk98[0x26];
    uint8_t ucPriority;
};

class BSAudio {
public:
    virtual void V0();
    virtual void Init();
    virtual void Shutdown();
    virtual BSGameSound* Create(const BSResource::ID& arFile);
};

class SoundMessageList {
public:
    void PushBack(RenderCommand* msg);
};

class BSAudioManager {
public:
    int32_t iMessageListIndex;
    int32_t iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    uint8_t unk18[0x40];
    uint8_t SoundStateMap[0x30];
    uint8_t unk88[0x184];
    uint32_t uiStateFlags;

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, uint32_t auiID, int64_t alData, void* apData, NiAVObject* apObj, const NiPoint3& arPos);
public:
    void GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arFile, uint32_t auiUsageFlags, uint8_t aucPriority, const char* apDebugString);
};

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" volatile long uiNextID;
extern "C" BSAudio* tPlatformInstanceS;
extern "C" uint8_t StateMapRWLock[];
extern "C" BSSpinLock MessageSpinLock;
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" void SetInitialMapEntry(uint32_t id, uint32_t flags, void* a, void* b);

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

// src: PC_PDB_2019 0x141aca3d0
void BSAudioManager::GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arFile, uint32_t auiUsageFlags, uint8_t aucPriority, const char* apDebugString) {
    AutoMemContext ctx(0x2f);
    arHandle.uiSoundID = 0xffffffffu;
    arHandle.bAssumeSuccess = false;
    arHandle.uiState = 0;
    uint32_t id = static_cast<uint32_t>(_InterlockedExchangeAdd(&uiNextID, 1) + 1);
    BSGameSound* sound = tPlatformInstanceS->Create(arFile);
    sound->ucPriority = aucPriority;
    sound->uiUsageFlags = auiUsageFlags;
    sound->uiID = id;
    BSSoundHandle tmp;
    tmp.uiSoundID = id;
    tmp.bAssumeSuccess = false;
    tmp.uiState = 0;
    arHandle = tmp;
    SetInitialMapEntry(id, auiUsageFlags, StateMapRWLock, SoundStateMap);
    uint32_t soundID = sound->uiID;
    if (uiStateFlags & 1) {
        MessageSpinLock.Lock();
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_PLAY_FILE, soundID, 0, sound, 0, NiPoint3_ZERO);
        pMessages[iMessageListIndex]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        MessageSpinLock.Unlock();
    }
}
}   // namespace ns_BSAudioManager_GetSoundHandleByFile

// @f4 0x141aca860  bsaudio/BSAudioManager.cpp:3732
namespace ns_BSAudioManager_GetSyncedPlaybackSoundHandle {
struct BSSoundHandle {
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t uiState;
};

namespace BSResource {
struct ID;
}

class BSSoundMessage;
struct RenderCommand;

enum SOUND_MSG {
    SOUND_MSG_SYNCED = 0x17
};

class BSGameSound {
public:
    uint8_t unk00[0x90];
    uint32_t uiID;
    uint32_t uiUsageFlags;
};

class BSAudio {
public:
    virtual void V0();
    virtual void Init();
    virtual void Shutdown();
    virtual BSGameSound* Create(const BSResource::ID& arFile);
};

class SoundMessageList {
public:
    void PushBack(RenderCommand* msg);
};

class BSAudioManager {
public:
    int32_t iMessageListIndex;
    int32_t iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    uint8_t unk18[0x40];
    uint8_t SoundStateMap[0x30];
    uint8_t unk88[0x184];
    uint32_t uiStateFlags;

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, uint32_t auiID, int64_t alData, void* apData, NiAVObject* apObj, const NiPoint3& arPos);
public:
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& arOutHandle, const BSSoundHandle& arSourceHandle, uint32_t auiUsageFlags);
};

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" volatile long uiNextID;
extern "C" BSAudio* tPlatformInstanceS;
extern "C" BSResource::ID NullID;
extern "C" uint8_t StateMapRWLock[];
extern "C" BSSpinLock MessageSpinLock;
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" void SetInitialMapEntry(uint32_t id, uint32_t flags, void* a, void* b);

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

// src: PC_PDB_2019 0x141aca860
void BSAudioManager::GetSyncedPlaybackSoundHandle(BSSoundHandle& arOutHandle, const BSSoundHandle& arSourceHandle, uint32_t auiUsageFlags) {
    AutoMemContext ctx(0x2f);
    arOutHandle.uiSoundID = 0xffffffffu;
    arOutHandle.bAssumeSuccess = false;
    arOutHandle.uiState = 0;
    uint32_t id = static_cast<uint32_t>(_InterlockedExchangeAdd(&uiNextID, 1) + 1);
    BSGameSound* sound = tPlatformInstanceS->Create(NullID);
    sound->uiUsageFlags = auiUsageFlags;
    sound->uiID = id;
    BSSoundHandle tmp;
    tmp.uiSoundID = id;
    tmp.bAssumeSuccess = false;
    tmp.uiState = 0;
    arOutHandle = tmp;
    SetInitialMapEntry(id, auiUsageFlags, StateMapRWLock, SoundStateMap);
    uint32_t srcID = arSourceHandle.uiSoundID;
    if (uiStateFlags & 1) {
        MessageSpinLock.Lock();
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_SYNCED, srcID, 0, sound, 0, NiPoint3_ZERO);
        pMessages[iMessageListIndex]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        MessageSpinLock.Unlock();
    }
}
}   // namespace ns_BSAudioManager_GetSyncedPlaybackSoundHandle

// @f4 0x141aca9c0  bsaudio/BSAudioManager.cpp:1804
namespace ns_BSAudioManager_KillAll {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSSoundMessage {
public:
  NiPoint3 position;
  unsigned reserved;
  void *payload[5];
  unsigned id, type;
};
class SoundMessageStack {
public:
  BSSoundMessage *Pop();
};
class SoundMessageList {
public:
  BSSoundMessage* head;
  BSSoundMessage* tail;
  void AddTail(BSSoundMessage *apMsg);
  bool IsEmpty() const { return !head && !tail; }
};
struct SoundMapKernel {
  void *allocator;
  unsigned state, capacity, freeCount, freeIndex;
  void *sentinel;
  void *storage;
  void *entries;
  bool empty() const { return capacity - freeCount == 0; }
};
extern SoundMapKernel CategoryFadeMap;
extern BSSpinLock MessageSpinLock;
extern __declspec(thread) unsigned etMemContextS;
extern NiPoint3 NiPoint3_ZERO;

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x2e; }
  ~MemoryContext() { etMemContextS = previous; }
};
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;
  SoundMapKernel SoundMap;
  char rest[0x20c - 0x58];
  unsigned uiStateFlags;
  void KillAll(bool abWait, unsigned __int64 auiTimeout);
};

// src: PC_PDB_2019 0x141aca9c0
void BSAudioManager::KillAll(bool abWait, unsigned __int64 auiTimeout) {
  unsigned uiSpin = 0;
  if (uiStateFlags & 1) {
    BSAutoLock<BSSpinLock> locker(MessageSpinLock);
    BSSoundMessage *msg;
    {
      MemoryContext context;
      BSAutoLock<BSSpinLock> innerLocker(MessageSpinLock);
      msg = pFreeMessages->Pop();
    }
    if (msg) {
      for (unsigned i = 0; i < 5; ++i)
        msg->payload[i] = 0;
      msg->id = 0;
      msg->type = 26;
      msg->position = NiPoint3_ZERO;
    }
    pMessages[iMessageListIndex]->AddTail(msg);
  }
  unsigned __int64 uiStart = GetTickCount64();
  if (abWait) {
    while (!SoundMap.empty() || !CategoryFadeMap.empty() ||
           (pMessages[0] && !pMessages[0]->IsEmpty()) ||
           (pMessages[1] && !pMessages[1]->IsEmpty())) {
      if (uiSpin < 10000) {
        ++uiSpin;
        Sleep(0);
      } else {
        Sleep(1);
      }
      if (GetTickCount64() - uiStart >= auiTimeout)
        break;
    }
  }
}
}   // namespace ns_BSAudioManager_KillAll

// @f4 0x141acad90  bsaudio/BSAudioManager.cpp:4522
namespace ns_BSAudioManager_SetOPMFrequencyOverride {

enum MEM_CONTEXT { kAudioMemory = 0x2E };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

enum SOUND_MSG { kOutputModelFrequency = 0x31 };

class BSSoundMessage {
public:
    void SetFrequencyOverride(const BSISoundOutputModel* model) {
        iData = 0;
        pData = model;
        spData = nullptr;
        pNext = nullptr;
        pPrev = nullptr;
        uiID = 0;
        message = kOutputModelFrequency;
        vector[1] = vector[2] = 0.0f;
    }

    void SetFrequency(float frequency) {
        vector[0] = frequency;
    }

private:
    float vector[3];
    __int64 iData;
    const void* pData;
    NiAVObject* spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    uint32_t uiID;
    SOUND_MSG message;
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

extern BSSpinLock MessageSpinLock;

class BSAudioManager {
public:
    void SetOPMFrequencyOverride(const BSISoundOutputModel* model, float frequency);

private:

    int32_t writeQueue;
    SoundMessageList* queues[2];
    SoundMessageStack* freeMessages;
    char audioState[0x20C - 0x20];
    uint32_t flags;
};

// src: PC_PDB_2019 0x141acad90
void BSAudioManager::SetOPMFrequencyOverride(const BSISoundOutputModel* apOPM, float afMultiplier) {
    if (apOPM && (flags & 1)) {
        BSAutoLock<BSSpinLock> lock(MessageSpinLock);
        BSSoundMessage* message;
        {
            AutoMemContext context(kAudioMemory);
            BSAutoLock<BSSpinLock> freeListLock(MessageSpinLock);
            message = freeMessages->Pop();
        }
        if (message) {
            message->SetFrequencyOverride(apOPM);
            message->SetFrequency(afMultiplier);
        }
        queues[writeQueue]->AddTail(message);
    }
}
}   // namespace ns_BSAudioManager_SetOPMFrequencyOverride

// @f4 0x141acb3e0  bsaudio/BSAudioManager.cpp:1657
namespace ns_BSAudioManager_FadeTo {
class BSSoundMessage {
public:
  NiPoint3 position;
  unsigned reserved;
  unsigned __int64 payload[5];
  unsigned id, type;
};
class SoundMessageStack {
public:
  BSSoundMessage *Pop();
};
class SoundMessageList {
public:
  BSSoundMessage* head;
  BSSoundMessage* tail;
  void AddTail(BSSoundMessage *apMsg);
};
extern BSSpinLock MessageSpinLock;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x2e; }
  ~MemoryContext() { etMemContextS = previous; }
};
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;
  char rest[0x20c - 0x28];
  unsigned uiStateFlags;
  void FadeTo(unsigned auiID, unsigned short ausTargetAttenuation, unsigned short ausMilliseconds,
              unsigned auiFollowUpAction);
};

// src: PC_PDB_2019 0x141acb3e0
void BSAudioManager::FadeTo(unsigned auiID, unsigned short ausTargetAttenuation, unsigned short ausMilliseconds,
                            unsigned auiFollowUpAction) {
  unsigned uiPacked = (ausTargetAttenuation << 16) | ausMilliseconds;
  float fFollowUp = static_cast<float>(auiFollowUpAction);
  if (uiStateFlags & 1) {
    BSAutoLock<BSSpinLock> locker(MessageSpinLock);
    BSSoundMessage *msg;
    {
      MemoryContext context;
      BSAutoLock<BSSpinLock> innerLocker(MessageSpinLock);
      msg = pFreeMessages->Pop();
    }
    if (msg) {
      msg->payload[1] = 0;
      msg->payload[0] = uiPacked;
      for (unsigned i = 2; i < 5; ++i)
        msg->payload[i] = 0;
      msg->id = auiID;
      msg->type = 0x12;
      msg->position.x = fFollowUp;
      msg->position.y = 0.0f;
      msg->position.z = 0.0f;
    }
    pMessages[iMessageListIndex]->AddTail(msg);
  }
}
}   // namespace ns_BSAudioManager_FadeTo

// @f4 0x141acb730  bsaudio/BSAudioManager.cpp:1722
namespace ns_BSAudioManager_IsPaused {
template<class T> struct ReadLockPolicy {
 static void Lock(T& lock) { lock.LockForRead(); }
 static void Unlock(T& lock) { lock.UnlockRead(); }
};
extern BSReadWriteLock StateMapRWLock;
namespace BSCRC32 { void GenerateCRC(unsigned int&,unsigned int,unsigned int); }
template<class Key,class Value> class BSTDefaultScatterTable {};
template<class Key,class Value,template<class,class>class Table=BSTDefaultScatterTable> class BSTHashMap {
 unsigned char policyState[12];
 unsigned int uiSize,uiFree,uiLastFree;
public:
 struct Entry { Key key;Value value;Entry* next; };
 struct Iterator { const Entry* pEntry; explicit Iterator(const Entry* entry):pEntry(entry) {} };
 Entry* pTerminator;
 void* allocatorState;
 Entry* pTable;
 Iterator Find(const Key& key) const {
  unsigned int hash;
  BSCRC32::GenerateCRC(hash,key,0);
  if(pTable) {
   Entry* entry=pTable+(hash&(uiSize-1));
   if(entry && entry->next) {
    do {
     if(entry->key==key) return Iterator(entry);
     entry=entry->next;
    } while(entry && entry!=pTerminator);
   }
  }
  return Iterator(0);
 }
};
class BSAudioManager {
 unsigned char audioState[88];
 BSTHashMap<unsigned int,BSSoundInfo*> SoundStateMap;
protected: unsigned int GetMultisoundMasterID(unsigned int) const;
public: bool IsPaused(unsigned int) const;
};
// src: PC_PDB_2019 0x141acb730
bool BSAudioManager::IsPaused(unsigned int auiSoundID) const {
 unsigned int masterID=GetMultisoundMasterID(auiSoundID);
 BSAutoLock<BSReadWriteLock,ReadLockPolicy> lock(StateMapRWLock);
 BSTHashMap<unsigned int,BSSoundInfo*>::Iterator iterator=SoundStateMap.Find(masterID);
 const BSTHashMap<unsigned int,BSSoundInfo*>::Entry* entry=iterator.pEntry;
 if(!entry || !entry->value || !entry->value->bIsPaused) return false;
 return true;
}
}   // namespace ns_BSAudioManager_IsPaused

// @f4 0x141acb890  bsaudio/BSAudioManager.cpp:1758
namespace ns_BSAudioManager_CategoryFade {

namespace BSISoundCategoryUtils {
enum FadeType : unsigned int;
}

extern BSSpinLock MessageSpinLock;
extern __declspec(thread) unsigned int etMemContextS;

namespace {
const unsigned int kAudioMessageMemoryCategory = 0x2e;
const unsigned int kCategoryFadeMessage = 0x2f;
const unsigned int kAudioReady = 1;

class AudioMessageMemoryContext {
public:
    explicit AudioMessageMemoryContext(unsigned int category) : previousCategory(etMemContextS)
    {
        etMemContextS = category;
    }

    ~AudioMessageMemoryContext() { etMemContextS = previousCategory; }

private:
    unsigned int previousCategory;
};
}

class BSSoundMessage {
public:
    void SetCategoryFade(const BSISoundCategory* fadeCategory, unsigned short fadeDuration,
                         unsigned short fadeDelay, float fadeType)
    {
        payload.Set(fadeDuration, fadeCategory);
        target = 0;
        callback = 0;
        callbackData = 0;
        type = kCategoryFadeMessage;
        delay = fadeDelay;
        position[1] = 0.0f;
        position[2] = 0.0f;
        position[0] = fadeType;
    }

private:
    struct CategoryPayload {
        uint64_t duration;
        const BSISoundCategory* category;

        void Set(uint64_t fadeDuration, const BSISoundCategory* fadeCategory)
        {
            category = fadeCategory;
            duration = fadeDuration;
        }
    };

    float position[3];
    CategoryPayload payload;
    NiAVObject* target;
    BSSoundMessage* callback;
    BSSoundMessage* callbackData;
    unsigned int delay;
    unsigned int type;
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

class BSAudioManager {
public:
    void CategoryFade(const BSISoundCategory* category, BSISoundCategoryUtils::FadeType fadeType,
                      unsigned short delay, unsigned short duration);

private:
    int commandListIndex;
    SoundMessageList* commandLists[2];
    SoundMessageStack* freeMessages;
    char unused[0x1ec];
    unsigned int flags;
};

// src: PC_PDB_2019 0x141acb890
void BSAudioManager::CategoryFade(const BSISoundCategory* apCategory, BSISoundCategoryUtils::FadeType aeFadeType,
                                 unsigned short ausAttenuation, unsigned short ausMilliseconds)
{
    if (!apCategory) {
        return;
    }

    const float messageFadeType = static_cast<float>(aeFadeType);
    if (flags & kAudioReady) {
        MessageSpinLock.Lock();
        BSSoundMessage* message;
        {
            AudioMessageMemoryContext memoryContext(kAudioMessageMemoryCategory);
            BSAutoLock<BSSpinLock> freeMessagesLock(MessageSpinLock);
            message = freeMessages->Pop();
        }

        if (message) {
            message->SetCategoryFade(apCategory, ausMilliseconds, ausAttenuation, messageFadeType);
        }
        commandLists[commandListIndex]->AddTail(message);
        MessageSpinLock.Unlock();
    }
}
}   // namespace ns_BSAudioManager_CategoryFade

// @f4 0x141acbda0  bsaudio/BSAudioManager.cpp:1574
namespace ns_BSAudioManager_FadeVolume {
extern BSSpinLock MessageSpinLock;
enum MEM_CONTEXT { kAudio = 0x2e };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previousContext(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

enum SOUND_MSG { kFadeVolume = 0xe };

class BSSoundMessage {
public:
    NiPoint3 position;
    int64_t value;
    void* data;
    NiAVObject* object;
    BSSoundMessage* next;
    BSSoundMessage* previous;
    unsigned int soundID;
    SOUND_MSG type;
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class BSAudioManager {
public:
    void FadeVolume(unsigned int soundID, float volume, unsigned short delay, unsigned short fadeIn,
                    unsigned short fadeOut);

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG type, unsigned int soundID, int64_t value, void* data,
                                   NiAVObject* object, const NiPoint3& position) {
        BSSoundMessage* message;
        {
            AutoMemContext context(kAudio, false, 0, 0);
            BSAutoLock<BSSpinLock> lock(MessageSpinLock);
            message = freeMessages->Pop();
        }
        if (message) {
            message->data = data;
            int64_t& messageValue = message->value;
            messageValue = value;
            message->object = object;
            if (object) {
                object->IncRefCount();
            }
            message->next = 0;
            message->previous = 0;
            message->soundID = soundID;
            message->type = static_cast<SOUND_MSG>(type & 0x7fffffff);
            float& x = message->position.x;
            float& y = message->position.y;
            float& z = message->position.z;
            x = position.x;
            y = position.y;
            z = position.z;
        }
        return message;
    }

private:
    int activeQueue;
    SoundMessageList* queues[2];
    SoundMessageStack* freeMessages;
    unsigned char reserved[0x1ec];
    unsigned char state;
};

// src: PC_PDB_2019 0x141acbda0
void BSAudioManager::FadeVolume(unsigned int auiSoundID, float afTargetVolume, unsigned short ausFadeDurMS, unsigned short ausDuckDurMS,
                                unsigned short ausReturnDurMS) {
    afTargetVolume = afTargetVolume > 1.0f ? 1.0f : (afTargetVolume >= 0.0f ? afTargetVolume : 0.0f);
    NiPoint3 position;
    position.x = afTargetVolume;
    position.y = static_cast<float>(ausDuckDurMS);
    position.z = static_cast<float>(ausReturnDurMS);
    if (state & 1) {
        BSAutoLock<BSSpinLock> lock(MessageSpinLock);
        queues[activeQueue]->AddTail(AcquireMessage(kFadeVolume, auiSoundID, ausFadeDurMS, 0, 0, position));
    }
}
}   // namespace ns_BSAudioManager_FadeVolume

// @f4 0x141acbf50  bsaudio/BSAudioManager.cpp:1581
namespace ns_BSAudioManager_VolumeChanged {
struct BSSoundMessage {
    float x;
    float y;
    float z;
    uint32_t pad0c;
    uint64_t iData;
    uint64_t pData;
    uint64_t spData;
    uint64_t pNext;
    uint64_t pPrev;
    uint32_t uiID;
    uint32_t type;
};

struct RenderCommandList {
    void PushBack(BSSoundMessage* cmd);
};

struct Target {
    int32_t index;
    uint32_t pad04;
    RenderCommandList* lists[2];
    void* unk18;
    uint8_t unk20[0x1ec];
    uint32_t flags;

    void Fn();
};

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" BSSpinLock MessageSpinLock;
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;
extern "C" BSSoundMessage* SoundMessageStack_Pop(void* a);

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

void Target::Fn() {
    if (flags & 1) {
        MessageSpinLock.Lock();
        BSSoundMessage* cmd;
        {
            AutoMemContext ctx(0x2e);
            MessageSpinLock.Lock();
            cmd = SoundMessageStack_Pop(unk18);
            MessageSpinLock.Unlock();
        }
        if (cmd) {
            cmd->iData = 0;
            cmd->pData = 0;
            cmd->spData = 0;
            cmd->pNext = 0;
            cmd->pPrev = 0;
            cmd->uiID = 0;
            cmd->type = 0x11;
            cmd->x = NiPoint3_ZERO;
            cmd->y = NiPoint3_ZERO_y;
            cmd->z = NiPoint3_ZERO_z;
        }
        lists[index]->PushBack(cmd);
        MessageSpinLock.Unlock();
    }
}
}   // namespace ns_BSAudioManager_VolumeChanged

// @f4 0x141acc0a0  bsaudio/BSAudioManager.cpp:1505
namespace ns_BSAudioManager_SetFrequency {
class BSSoundMessage;
enum SOUND_MSG { SOUND_MSG_DUMMY };

extern NiPoint3 NiPoint3_ZERO;      // NiPoint3::ZERO
extern float real_447a0000;     // 1000.0f
extern BSSpinLock MessageSpinLock;    // MessageSpinLock

class SoundMessageList
{
public:
    void AddTail(BSSoundMessage* apMessage);
};

class BSAudioManager
{
public:
    void SetFrequency(unsigned int auiSoundID, float afNewFrequency);
protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeType, unsigned int auiSoundID, __int64 aiData, void* apData, NiAVObject* apObject, const NiPoint3& arLocation);

public:
    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[16];
    char pad88[0x20c - 0x88];
    unsigned int uiStateFlags;
};

// src: PC_PDB_2019 0x141acc0a0
void BSAudioManager::SetFrequency(unsigned int auiSoundID, float afNewFrequency)
{
    if (uiStateFlags & 1)
    {
        BSAutoLock<BSSpinLock> lock(MessageSpinLock);
        afNewFrequency *= real_447a0000;
        BSSoundMessage* msg = AcquireMessage((SOUND_MSG)15, auiSoundID, (int)afNewFrequency, 0, 0, NiPoint3_ZERO);
        pMessages[iMessageListIndex]->AddTail(msg);
    }
}
}   // namespace ns_BSAudioManager_SetFrequency

// @f4 0x141acca00  bsaudio/BSAudioManager.cpp:1634
namespace ns_BSAudioManager_SetAtListener {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}


struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock MessageSpinLock;
extern uint8_t NiPoint3_ZERO[];

struct MessageQueue;
void SoundMessageList_AddTail(MessageQueue* queue, void* message);

struct BSAudioManager {
    void* BSAudioManager_AcquireMessage(uint32_t type, uint32_t id, uint32_t flag, void* a, void* b, void* context);
    void BSAudioManager_SetAtListener(uint32_t id, bool flag);

    int32_t iMessageListIndex;
    uint32_t iMessageProcessingListIndex;
    MessageQueue* queues[0x40];
    uint32_t uiMaxSizeForCachedSound;
    uint32_t uiStateFlags;
};

// Posts message 0x26 for the id when the system is running.
void BSAudioManager::BSAudioManager_SetAtListener(uint32_t auiSoundID, bool abSetAtListener) {
    if (uiStateFlags & 1) {
        LockGuard guard(&MessageSpinLock);
        void* message = BSAudioManager_AcquireMessage(MSET_AT_LISTENER, auiSoundID, abSetAtListener, 0, 0, NiPoint3_ZERO);
        SoundMessageList_AddTail(queues[iMessageListIndex], message);
    }
}
}   // namespace ns_BSAudioManager_SetAtListener

// @f4 0x141accc40  bsaudio/BSAudioManager.cpp:1821
namespace ns_BSAudioManager_CloneSound {
enum SOUND_MSG {};
struct RenderCommand {};
class BSSoundMessage : public RenderCommand {};

class SoundMessageList {
public:
    void PushBack(RenderCommand* a_command);
};

extern BSSpinLock MessageSpinLock;
extern NiPoint3 NiPoint3_ZERO;

class BSAudioManager {
public:
    void CloneSound(unsigned int auiSourceID, unsigned int auiDestID);

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG a_type, uint32_t a_id, int64_t a_value, void* a_data, NiAVObject* a_object, const NiPoint3& a_position);

public:
    int32_t current;                    // +0x00
    uint32_t iMessageProcessingListIndex;
    SoundMessageList* lists[0x40];     // +0x08
    uint32_t uiMaxSizeForCachedSound;
    uint32_t flags;                     // +0x20c
};

// src: PC_PDB_2019 0x141accc40
// When the manager is running: queues a clone message (type 0x30) from the source sound to the destination.
void BSAudioManager::CloneSound(unsigned int auiSourceID, unsigned int auiDestID)
{
    if (flags & 1) {
        BSAutoLock<BSSpinLock> guard(MessageSpinLock);
        BSSoundMessage* message = AcquireMessage(static_cast<SOUND_MSG>(0x30), auiSourceID, auiDestID, 0, 0, NiPoint3_ZERO);
        lists[current]->PushBack(message);
    }
}
}   // namespace ns_BSAudioManager_CloneSound

// @f4 0x141acd1e0  bsaudio/BSAudioManager.cpp:2015
namespace ns_BSAudioManager_Precache_char {
extern __declspec(thread) uint32_t etMemContextS;

// Switches the thread's memory context for the lifetime of the scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;
};

struct BSAudioCallbacks
{
    void* pCallback00;
    bool (*pGetSoundDescriptor)(const char* apName, BSISoundDescriptor** appDescriptor);
    void* pCallback10;
};

class BSAudioManager
{
public:
    void Precache(const char* apToCache, float afDistance, unsigned int auiFlags);
    void PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtraData);

    uint8_t unk000[0x220];
    BSAudioCallbacks AudioCallbacks;
};

// src: PC_PDB_2019 0x141acd1e0
void BSAudioManager::Precache(const char* apToCache, float afDistance, unsigned int auiFlags)
{
    MemoryContextScope scope(0x2f);
    BSISoundDescriptor* pdescriptor = 0;
    if (AudioCallbacks.pGetSoundDescriptor && AudioCallbacks.pGetSoundDescriptor(apToCache, &pdescriptor) && pdescriptor)
    {
        PrecacheDescriptor(*pdescriptor, afDistance, auiFlags, 0);
    }
}
}   // namespace ns_BSAudioManager_Precache_char

// @f4 0x141acd290  bsaudio/BSAudioManager.cpp:2032
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_PrecacheDescriptor {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string and its out-of-line members)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;

    void* pData;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;      // guard of the shared empty string
extern BSFixedString BSFixedString_QEmptyString_empty;     // the shared empty string
extern const char str_empty[];      // ""
void atexit_BSFixedString_QEmptyString_empty();                   // destroys the shared empty string at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ID: the hashed file, extension and directory)
    struct ID
    {
        ID(const char* apPath);

        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore: the allocated size and whether the local buffer is in use)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        bLocal = 1;
    }

    void* QBuffer() { return bLocal ? cLocal : pHeap; }

    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

namespace BSAudioMonitor
{
    class Request;
}

class BSGameSound;

// src: PC_PDB_2019 (BSISoundDescriptor)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    // The sound a descriptor resolves to.  src: PC_PDB_2019 (BSISoundDescriptor::Resolution, 88 bytes)
    struct Resolution
    {
        Resolution() : kID(QEmptyString().QString()), uiValue0C(0), uiValue10(0), uiFlags(0), pData18(0), pData20(0), pData28(0) {}

        BSResource::ID kID;                                                                   // 0x00
        unsigned int uiValue0C;                                                               // 0x0c
        unsigned int uiValue10;                                                               // 0x10
        unsigned int uiFlags;                                                                 // 0x14
        void* pData18;                                                                        // 0x18
        void* pData20;                                                                        // 0x20
        void* pData28;                                                                        // 0x28
        BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> > kRequests;          // 0x30
    };

    virtual ~BSISoundDescriptor();

    bool Resolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const { return DoResolve(arResolution, afDistance, apData); }

protected:
    virtual bool DoResolve(Resolution& arResolution, float afDistance, ExtraResolutionData* apData) const;   // slot 1
};

// src: PC_PDB_2019 (BSGameSound: its handle ID at 0x90 and flags at 0x94)
class BSGameSound
{
public:
    char cData00[0x90];
    unsigned int uiID;      // 0x90
    unsigned int uiFlags;   // 0x94
};

// src: PC_PDB_2019 (BSAudio: the platform audio; slots 3 and 4 make and free a game sound)
class BSAudio
{
public:
    virtual ~BSAudio();
    virtual void Init();
    virtual void Shutdown();
    virtual BSGameSound* CreateSound(const BSISoundDescriptor::Resolution& arResolution);   // slot 3
    virtual void DestroySound(BSGameSound* apSound);                                       // slot 4
};

extern BSAudio* tPlatformInstanceS;   // BSAudio::_tPlatformInstanceS, the platform audio
extern long uiNextID;       // uiNextID, the last sound ID handed out

void ApplyResolutionToGameSound_BSGameSound_BSISoundDescriptor(BSGameSound* apSound, const BSISoundDescriptor::Resolution& arResolution);   // (anon)::ApplyResolutionToGameSound

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    void PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData);

protected:
    bool Precache(BSGameSound* apSound);
};

// Resolves the descriptor at the distance and precaches the sound it resolves to.
// src: PC_PDB_2019 0x141acd290
void BSAudioManager::PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData)
{
    BSISoundDescriptor::Resolution res;
    if (arDescriptor.Resolve(res, afDistance, apData))
    {
        const unsigned int uiID = _InterlockedIncrement(&uiNextID);
        BSGameSound* pSound = tPlatformInstanceS->CreateSound(res);
        if (pSound)
        {
            unsigned int uiFlags = res.uiFlags;
            if (auiUsageFlags & 7)
                uiFlags &= ~7u;
            if (auiUsageFlags & 0x3800)
                uiFlags &= ~0x3800u;
            pSound->uiID = uiID;
            pSound->uiFlags = uiFlags | auiUsageFlags;
            ApplyResolutionToGameSound_BSGameSound_BSISoundDescriptor(pSound, res);
            if (!Precache(pSound))
                tPlatformInstanceS->DestroySound(pSound);
        }
    }
}
}   // namespace ns_BSAudioManager_PrecacheDescriptor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141ad0b20  bsaudio/BSAudioManager.cpp:2234
namespace ns_BSAudioManager_ProcessSoundUpdates {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope() : previous(etMemContextS) { etMemContextS = 0x2f; }
  ~MemoryContextScope() { etMemContextS = previous; }
};

template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
public:
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head, **next, *tail, *free;
  T *endValue, *firstValue;
  unsigned size;
  BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
  ~BSTObjectArena() throw();
  void Add(const T &value) {
    T *entry = static_cast<T *>(Reserve());
    if (entry)
      *entry = value;
  }

private:
  void *Reserve() throw();

public:
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *v, Page *p) : value(v), page(p) {}
    void advance() {
      ++value;
      if (value >= page->values + N) {
        page = page->next;
        if (page)
          value = page->values;
      }
    }
  };
  Iterator end() const {
    T *v = endValue;
    if (tail && v >= tail->values + N && tail->next)
      v = tail->next->values;
    return Iterator(v, 0);
  }
  Iterator begin() const {
    return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head);
  }
};

class BSAudioDataSrcBase {
public:
  virtual ~BSAudioDataSrcBase();
  virtual unsigned GetStorageSize() const;
  virtual unsigned GetDurationMS() const;
  unsigned state, flags;
};
class BSGameSound {
public:
  virtual void OutputModelChangedImpl();
  virtual ~BSGameSound();
  virtual bool IsSeeking() const;
  virtual unsigned GetCurrentPlaybackPosition() const;
  virtual bool PriorityTest(BSGameSound *) const;
  virtual bool SyncOpen();
  virtual bool StartAsyncOpen();
  virtual bool TestAsyncOpenReady();
  virtual bool FinishAsyncOpen();
  char playbackState[0x60];
  BSAudioDataSrcBase *spSource;
  char categoryAndOutput[0x20];
  unsigned uiSoundID, uiSoundTypeFlags, uiStateFlags;
  char fadeState[8];
  float fCurrentVolume;
  char attenuationState[0x14];
  unsigned char ucFreqBase;
  unsigned GetDurationMS() const {
    return spSource && (spSource->flags & 0x3000000) ? spSource->GetDurationMS() : 0;
  }
  bool flagClear(unsigned n) const { return ((~(uiStateFlags >> n)) & 1) != 0; }
  bool HasFlag(unsigned bit) const { return (uiStateFlags >> bit) & 1; }
};
struct BSSoundInfo {
  BSSoundInfo *next;
  unsigned __int64 durationMS;
  float baseFrequency, currentVolume;
  unsigned soundKey, typeFlags, playbackPosition;
  bool looping, paused;
  void update(unsigned position, unsigned soundID, float pitch, float level, unsigned type,
              unsigned duration, bool loopValue, bool pauseValue) {
    typeFlags = type;
    soundKey = soundID;
    baseFrequency = pitch;
    currentVolume = level;
    durationMS = duration;
    playbackPosition = position;
    looping = loopValue;
    paused = pauseValue;
  }
};
struct BSAudio {
  virtual void Slot0();
  virtual void Init();
  virtual void Shutdown();
  virtual void GetGameSound();
  virtual void ReleaseGameSound();
  virtual void GetSystemName();
  virtual void ApplyReverbType();
  virtual void SetSpeedOfSound();
  virtual void Update();
  void *pListener;
};
extern BSAudio *tPlatformInstanceS;
struct SoundInfoPool {
  BSSoundInfo *head;
  void put(BSSoundInfo *p) {
    p->soundKey = 0;
    p->next = head;
    head = p;
  }
};
extern SoundInfoPool *pFreeSoundInfos;
extern BSReadWriteLock StateMapRWLock;
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned) throw();
template <class T> struct SoundTable {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocation;
  Entry *entries;
  Entry *end() const { return entries ? entries + capacity : 0; }
  struct Iterator {
    Entry *current;
    Entry *limit;
    ~Iterator() {}
    bool operator!=(const Iterator &other) const { return current != other.current; }
    static bool empty(Entry *p, Entry *lim) { return p < lim && !p->next; }
    void operator++() {
      do {
        ++current;
      } while (empty(current, limit));
    }
  };
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      while (Iterator::empty(it.current, it.limit))
        ++it.current;
    }
    return it;
  }
  Iterator finish() const {
    Entry *last = end();
    Iterator it = {last, last};
    return it;
  }
  __forceinline bool find(unsigned key, Entry *&found) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool get(unsigned key, T &value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline T remove(unsigned key) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    if (!entries)
      return 0;
    Entry *e = &entries[hash & (capacity - 1)];
    if (!e->next)
      return 0;
    Entry *previous = 0;
    do {
      if (e->key == key) {
        T value = e->value;
        Entry *next = e->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          e->next = 0;
        } else {
          e->next = 0;
          memcpy_s(e, sizeof(*e), next, sizeof(*next));
          next->next = 0;
        }
        ++freeCount;
        return value;
      }
      previous = e;
      e = e->next;
    } while (e != sentinel);
    return 0;
  }
};
class BSAudioManager {
public:
  char messageLists[0x28];
  SoundTable<BSGameSound *> SoundMap;
  SoundTable<BSSoundInfo *> SoundStateMap;
  struct {
    void *allocator;
    char buckets[40];
  } MovingRefrMap;

protected:
  bool UpdateSound(BSGameSound &) throw();
  void DeleteSound(unsigned) throw();
  void UpdateMultisounds() throw();
  void ProcessSoundUpdates();
};
extern void BSTScatterTableBase_ConditionalRemoveImpl_NiAVObject(void *, BSAudioManager **) throw();
typedef BSTObjectArena<unsigned, BSTObjectArenaScrapAlloc, 32> KeyArena;
typedef BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32> UpdateArena;

// src: PC_PDB_2019 0x141ad0b20
void BSAudioManager::ProcessSoundUpdates() {
  MemoryContextScope context;
  KeyArena forDeletionA;
  UpdateArena forStateUpdateA;
  typedef SoundTable<BSGameSound *>::Iterator SoundIter;
  for (SoundIter cur = SoundMap.begin(), end = SoundMap.finish(); cur != end; ++cur) {
    SoundTable<BSGameSound *>::Entry *it = cur.current;
    BSGameSound *sound = it->value;
    unsigned key = it->key;
    bool update = sound->flagClear(0);
    if (!update && sound->HasFlag(1) && sound->TestAsyncOpenReady() && sound->FinishAsyncOpen()) {
      if (sound->spSource && (sound->spSource->flags & 0x3000000))
        sound->spSource->GetStorageSize();
      update = true;
    }
    if (!update)
      continue;
    if (UpdateSound(*sound)) {
      forStateUpdateA.Add(sound);
    } else {
      forDeletionA.Add(key);
    }
  }
  StateMapRWLock.LockForWrite();
  for (UpdateArena::Iterator i = forStateUpdateA.begin(), e = forStateUpdateA.end();
       i.value != e.value; i.advance()) {
    BSSoundInfo *info;
    if (SoundStateMap.get((*i.value)->uiSoundID, info)) {
      BSGameSound *&sound = *i.value;
      info->update(sound->GetCurrentPlaybackPosition(), sound->uiSoundID, sound->ucFreqBase * 0.01f,
                   sound->fCurrentVolume, sound->uiSoundTypeFlags, sound->GetDurationMS(),
                   sound->HasFlag(7), sound->HasFlag(9));
    }
  }
  StateMapRWLock.UnlockWrite();
  tPlatformInstanceS->Update();
  if (forDeletionA.size) {
    for (KeyArena::Iterator i = forDeletionA.begin(), e = forDeletionA.end(); i.value != e.value;
         i.advance())
      DeleteSound(*i.value);
    StateMapRWLock.LockForWrite();
    for (KeyArena::Iterator i = forDeletionA.begin(), e = forDeletionA.end(); i.value != e.value;
         i.advance()) {
      BSSoundInfo *removed = SoundStateMap.remove(*i.value);
      if (removed) {
        pFreeSoundInfos->put(removed);
      }
    }
    StateMapRWLock.UnlockWrite();
  }
  {
    MemoryContextScope nested;
    if (tPlatformInstanceS->pListener) {
      BSAudioManager *manager = this;
      BSTScatterTableBase_ConditionalRemoveImpl_NiAVObject(MovingRefrMap.buckets, &manager);
    }
  }
  UpdateMultisounds();
}
}   // namespace ns_BSAudioManager_ProcessSoundUpdates

// @f4 0x141ad1380  bsaudio/BSAudioManager.cpp:4108
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_DeleteSound {
#define BSTARRAY_SPECIAL_MEMBERS

class BSSoundMessage;
class SoundMessageList {
public:
    BSSoundMessage *head;
    BSSoundMessage *tail;
    bool IsEmpty() const;
    BSSoundMessage *RemoveHead();
};
class BSGameSound {
public:
    char state[0x58];
    SoundMessageList QueuedMessages;
    char outputState[0x30];
    unsigned uiStateFlags;
};
class BSAudio {
public:
    virtual ~BSAudio();
    virtual void Init();
    virtual void Update();
    virtual void Shutdown();
    virtual void Release(BSGameSound *);
};
extern BSAudio *tPlatformInstanceS;
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(T *p) : ptr(p) {
        if (p)
            p->IncRefCount();
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        T *old = ptr;
        if (old) {
            ptr = 0;
            old->DecRefCount();
        }
    }
};
class NiObjectGarbage {
public:
    static bool Add(const NiPointer<NiRefObject> &);
};
extern __declspec(thread) unsigned etMemContextS;
struct AudioContext {
    unsigned previous;
    AudioContext() : previous(etMemContextS) { etMemContextS = 46; }
    ~AudioContext() { etMemContextS = previous; }
};
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
static __forceinline unsigned Hash(unsigned key) {
    unsigned crc;
    BSCRC32_GenerateCRC_2(crc, key, 0);
    return crc;
}
template <class T> struct Entry {
    unsigned key;
    T value;
    Entry *next;
};
template <class T> struct TableKernel {
    unsigned state, capacity, freeCount, freeIndex;
    Entry<T> *sentinel;
    void *allocator;
    Entry<T> *entries;
    __forceinline bool Remove(const unsigned &key, T *value) {
        unsigned crc = Hash(key);
        if (!entries)
            return false;
        Entry<T> *p = &entries[size_t(capacity - 1) & crc];
        if (!p->next)
            return false;
        Entry<T> *previous = 0;
        do {
            if (p->key == key) {
                if (value)
                    *value = p->value;
                Entry<T> *next = p->next;
                if (next == sentinel) {
                    if (previous)
                        previous->next = sentinel;
                    p->next = 0;
                } else {
                    p->next = 0;
                    memcpy_s(p, sizeof(*p), next, sizeof(*p));
                    next->next = 0;
                }
                ++freeCount;
                return true;
            }
            previous = p;
            p = p->next;
        } while (p != sentinel);
        return false;
    }
    __forceinline bool Find(unsigned key, Entry<T> *&result) {
        unsigned crc = Hash(key);
        result = 0;
        if (entries) {
            Entry<T> *p = &entries[size_t(capacity - 1) & crc];
            if (p && p->next) {
                do {
                    if (p->key == key) {
                        result = p;
                        return true;
                    }
                    p = p->next;
                } while (p && p != sentinel);
            }
        }
        return false;
    }
    bool Get(unsigned key, T &out) {
        Entry<T> *item;
        Find(key, item);
        bool found = item != 0;
        if (found)
            out = item->value;
        return found;
    }
};
template <class T> struct SoundMapTable {
    void *allocator;
    TableKernel<T> kernel;
};
struct Callback {
    void (*function)(void *, bool);
    void *context;
};
extern SoundMapTable<Callback> CallBackMap;
struct KeyIterator : BSTArrayIteratorBase {
    unsigned *current;
    KeyIterator(unsigned *p) : current(p) {}
    KeyIterator(const KeyIterator &r) : current(r.current) {}
    unsigned &operator*() const { return *current; }
    KeyIterator &operator++() {
        ++current;
        return *this;
    }
};
struct SoundKeys : BSTArray<unsigned, BSTArrayHeapAllocator> {
    ~SoundKeys() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct SyncedSeekInfo {
    long refCount;
    SoundKeys keys;
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
template <class T> struct ExtractValue {
    T &value;
    ExtractValue(T &v) : value(v) {}
};
struct SeekPtr {
    SyncedSeekInfo *ptr;
    SeekPtr() : ptr(0) {}
    ~SeekPtr() {
        SyncedSeekInfo *old = ptr;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
};
extern TableKernel<SeekPtr> SyncedSeeksM_at_8;
// Both removals pass the table, entries and extraction functor by address.
extern bool BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager(void *, void *, unsigned, const unsigned &, void *);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchExtractValueFunctor(void *, void *, unsigned, const unsigned &, void *);
// The receiver is the embedded playback manager at the start of SyncManager.
extern void BSAudioManager_SyncedPlaybackManager_Remove(void *, BSGameSound &);
class BSAudioManager {
    char messageState[0x28];
    SoundMapTable<BSGameSound *> SoundMap;
    char SoundStateMap[48];
    SoundMapTable<NiPointer<NiAVObject>> MovingRefrMap;
    char outputMaps[192];
    char SyncManager[24];

public:
    void Release(unsigned, bool);

protected:
    void FreeMessage(BSSoundMessage *);
    void DeleteSound(unsigned);
};
// src: PC_PDB_2019 0x141ad1380
void BSAudioManager::DeleteSound(unsigned auiSoundKey) {
    AudioContext context;
    const size_t lookupKey = auiSoundKey;
    BSGameSound *plookup;
    if (!SoundMap.kernel.Remove(static_cast<unsigned>(lookupKey), &plookup))
        return;
    const unsigned soundID = static_cast<unsigned>(lookupKey);
    Callback finished;
    if (CallBackMap.kernel.Get(soundID, finished)) {
        if (finished.function)
            finished.function(finished.context, (plookup->uiStateFlags & 8) != 0);
        CallBackMap.kernel.Remove(soundID, 0);
    }
    BSAudioManager_SyncedPlaybackManager_Remove(SyncManager, *plookup);
    SeekPtr info;
    unsigned hash = Hash(soundID);
    ExtractValue<SeekPtr> extract(info);
    if (BSTScatterTableKernel_ConditionalRemoveAt_BSAudioManager(&SyncedSeeksM_at_8, SyncedSeeksM_at_8.entries, hash, auiSoundKey, &extract)) {
        const SoundKeys &keys = info.ptr->keys;
        unsigned n = keys.size;
        unsigned *start = 0;
        if (n)
            start = static_cast<unsigned *>(keys.data);
        KeyIterator it(start);
        unsigned *end;
        if (!n)
            end = 0;
        else
            end = static_cast<unsigned *>(keys.data) + n;
        for (; it.current != end; ++it)
            Release(*it, true);
    }
    NiPointer<NiAVObject> spobj;
    TableKernel<NiPointer<NiAVObject>> &moving = MovingRefrMap.kernel;
    unsigned movingHash = Hash(soundID);
    ExtractValue<NiPointer<NiAVObject>> extractObject(spobj);
    if (BSTScatterTableKernel_ConditionalRemoveAt_NiPointer_NiAVObject_AlwaysMatchExtractValueFunctor(&moving, moving.entries, movingHash, auiSoundKey, &extractObject)) {
        NiObjectGarbage::Add(NiPointer<NiRefObject>(spobj.ptr));
        spobj.reset();
    }
    SoundMessageList &list = plookup->QueuedMessages;
    if (list.head || list.tail)
        while (!list.IsEmpty())
            FreeMessage(list.RemoveHead());
    tPlatformInstanceS->Release(plookup);
}
}   // namespace ns_BSAudioManager_DeleteSound
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141ad17c0  bsaudio/BSAudioManager.cpp:3449
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_HandleRegisterMovingSound {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAVObject {
public:
  char sceneState[160];
  NiPoint3 worldTranslate;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
class BSSoundMessage {
public:
  NiPoint3 position;
  unsigned reserved;
  void *payload[5];
  unsigned id, type;
};
class SoundMessageStack {
public:
  BSSoundMessage *Pop();
};
class BSGameSound {
public:
  struct Output {
    struct Methods {
      void *otherMethods[14];
      bool (*hasOverride)(Output *);
    } *methods;
  };
  char soundState[112];
  Output *output;
  char emitterState[32];
  unsigned uiStateFlags;
  bool IsSynchronous() const { return (static_cast<unsigned char>(uiStateFlags >> 4) & 1) != 0; }
  void SetEmitterPosition(const NiPoint3 &);
  void QueueMessage(BSSoundMessage *);
  void SetOutputModel(const BSISoundOutputModel *);
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
} // namespace BSCRC32

static inline unsigned SoundKeyHash(unsigned key) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, key, 0);
  return hash;
}
static inline unsigned SoundKeyHash(const NiAVObject *key) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
  return hash;
}
template <class K, class T> struct SoundMapTable {
  struct Entry {
    K key;
    T value;
    Entry *next;
  };
  void *allocator;
  struct Kernel {
    unsigned state, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *storage;
    Entry *entries;
  } kernel;
  void find(K key, Entry *&out) const {
    unsigned hash = SoundKeyHash(key);
    out = 0;
    if (!kernel.entries)
      return;
    Entry *e = &kernel.entries[(kernel.capacity - 1) & hash];
    if (e && e->next) {
      do {
        if (e->key == key) {
          out = e;
          break;
        }
        e = e->next;
      } while (e && e != kernel.sentinel);
    }
  }
  __forceinline void GetOverride(K key, T &value) const {
    Entry *found;
    find(key, found);
    Entry *entry = 0;
    if (found)
      entry = found;
    if (entry)
      value = entry->value;
  }
  bool get(K key, T &value) const {
    Entry *entry;
    find(key, entry);
    bool found = entry != 0;
    if (found) {
      value = entry->value;
    }
    return found;
  }
};
typedef SoundMapTable<unsigned, NiPointer<NiAVObject>> MovingSoundTable;
// SetAt takes the embedded kernel first, followed by its entry array and the key and value references.
extern bool BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_NoOpPreviousValueFunctor(MovingSoundTable::Kernel *, MovingSoundTable::Entry *, unsigned,
                          const unsigned &, const NiPointer<NiAVObject> &,
                          NoOpPreviousValueFunctor &);
// Rehash receives the same kernel address on every failed insert.
extern void BSTScatterTableBase_Rehash_NiPointer_NiAVObject(MovingSoundTable::Kernel *);
extern BSSpinLock MessageSpinLock, OutputOverrideLock;
extern __declspec(thread) unsigned etMemContextS;
struct SoundMemoryScope {
  unsigned previous;
  SoundMemoryScope() : previous(etMemContextS) { etMemContextS = 46; }
  ~SoundMemoryScope() { etMemContextS = previous; }
};
enum SOUND_MSG { SetPosition = 19, SetOutput = 43 };
class BSAudioManager {
  int iMessageListIndex, iMessageProcessingListIndex;
  void *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;
  SoundMapTable<unsigned, BSGameSound *> SoundMap;
  SoundMapTable<unsigned, void *> SoundStateMap;
  SoundMapTable<unsigned, NiPointer<NiAVObject>> MovingRefrMap;
  SoundMapTable<const NiAVObject *, const BSISoundOutputModel *> OutputOverrideMap;
  char OPMFrequencyOverrideMap[48], MultisoundMap[48];
  SoundMapTable<const NiAVObject *, NiPoint3> LocationOverrideMap;

protected:
  BSSoundMessage *AcquireMessage(SOUND_MSG, unsigned, __int64, void *, NiAVObject *,
                                 const NiPoint3 &);
  void HandleUnRegisterMovingSound(unsigned);
  void HandleRegisterMovingSound(unsigned, const NiPointer<NiAVObject> &);
};

// src: PC_PDB_2019 0x141ad17c0
void BSAudioManager::HandleRegisterMovingSound(unsigned auiSoundID,
                                               const NiPointer<NiAVObject> &arspObj) {
  unsigned soundID = auiSoundID;
  HandleUnRegisterMovingSound(soundID);
  BSGameSound *sound;
  if (SoundMap.get(soundID, sound)) {
    NiPoint3 loc;
    if (!LocationOverrideMap.get(arspObj.ptr, loc))
      loc = arspObj.ptr->worldTranslate;
    if (sound->IsSynchronous()) {
      sound->SetEmitterPosition(loc);
    } else {
      BSSoundMessage *msg;
      {
        SoundMemoryScope scope;
        BSAutoLock<BSSpinLock> guard(MessageSpinLock);
        msg = pFreeMessages->Pop();
      }
      soundID = auiSoundID;
      if (msg) {
        for (unsigned i = 0; i < 5; ++i)
          msg->payload[i] = 0;
        msg->id = soundID;
        msg->type = SetPosition;
        msg->position = loc;
      }
      sound->QueueMessage(msg);
    }
    const BSISoundOutputModel *model = 0;
    BSGameSound::Output *out = sound->output;
    if (!out || !out->methods->hasOverride(out)) {
      {
        BSAutoLock<BSSpinLock> guard(OutputOverrideLock);
        OutputOverrideMap.GetOverride(arspObj.ptr, model);
      }
      if (model) {
        if (sound->IsSynchronous()) {
          sound->SetOutputModel(model);
          soundID = auiSoundID;
        } else {
          soundID = auiSoundID;
          BSSoundMessage *msg = AcquireMessage(
              SetOutput, soundID, 0, const_cast<BSISoundOutputModel *>(model), 0, NiPoint3::ZERO);
          sound->QueueMessage(msg);
        }
      } else
        soundID = auiSoundID;
    }
  }
  auto &table = MovingRefrMap.kernel;
  unsigned hash = SoundKeyHash(soundID);
  NoOpPreviousValueFunctor previous;
  while (!BSTScatterTableKernel_SetAt_NiPointer_NiAVObject_NoOpPreviousValueFunctor(&table, table.entries, hash, auiSoundID, arspObj, previous))
    BSTScatterTableBase_Rehash_NiPointer_NiAVObject(&table);
}
}   // namespace ns_BSAudioManager_HandleRegisterMovingSound
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141ad1eb0  bsaudio/BSAudioManager.cpp:1397
namespace ns_BSAudioManager_GetFreeMessage {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSSoundMessage {
public:
    const BSSoundMessage& operator=(const BSSoundMessage& a_other);
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class BSAudioManager {
protected:
    BSSoundMessage* GetFreeMessage(BSSoundMessage* apInitializer);

public:
    uint8_t unk00[0x18];
    SoundMessageStack* stack;   // +0x18
};

extern BSSpinLock MessageSpinLock;

// src: PC_PDB_2019 0x141ad1eb0
// Takes a free message off the stack under the global lock (memory context 0x2e) and copies the initializer into it.
BSSoundMessage* BSAudioManager::GetFreeMessage(BSSoundMessage* apInitializer)
{
    MemoryContextScope context(0x2e);
    BSAutoLock<BSSpinLock> guard(MessageSpinLock);
    BSSoundMessage* message = stack->Pop();
    if (apInitializer) {
        *message = *apInitializer;
    }
    return message;
}
}   // namespace ns_BSAudioManager_GetFreeMessage

// @f4 0x141ad2080  bsaudio/BSAudioManager.cpp:1444
namespace ns_BSAudioManager_AcquireMessage {
enum SOUND_MSG
{
    SOUND_MSG_NONE = 0
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};


class BSSoundMessage
{
public:
    union
    {
        float vector3[3];
        unsigned short curve[5];
    };
    int64_t iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};


class SoundMessageStack
{
public:
    BSSoundMessage* Pop();
};

class BSAudioManager
{
protected:
    BSSoundMessage* AcquireMessage(
        SOUND_MSG aMsg,
        unsigned int aID,
        __int64 aIntData,
        void* apPointerData,
        NiAVObject* apAVObjData,
        const NiPoint3& arVector);

    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
};

extern BSSpinLock MessageSpinLock;
extern __declspec(thread) unsigned int etMemContextS;

struct AutoMemContext
{
    unsigned int uiPrev;

    explicit AutoMemContext(unsigned int auiContext) : uiPrev(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = uiPrev;
    }
};

// src: PC_PDB_2019 0x141ad2080
BSSoundMessage* BSAudioManager::AcquireMessage(
    SOUND_MSG aMsg,
    unsigned int aID,
    __int64 aIntData,
    void* apPointerData,
    NiAVObject* apAVObjData,
    const NiPoint3& arVector)
{
    BSSoundMessage* pMsg;
    {
        AutoMemContext ctx(0x2e);
        BSAutoLock<BSSpinLock> lock(MessageSpinLock);
        pMsg = pFreeMessages->Pop();
    }

    if (pMsg)
    {
        pMsg->iData = aIntData;
        pMsg->pData = apPointerData;
        pMsg->spData.m_pObject = apAVObjData;
        if (apAVObjData)
        {
            apAVObjData->IncRefCount();
        }
        pMsg->pNext = 0;
        pMsg->pPrev = 0;
        pMsg->uiID = aID;
        pMsg->uiMessage = static_cast<unsigned int>(aMsg);
        pMsg->bitForwarded = 0;
        pMsg->vector3[0] = arVector.x;
        pMsg->vector3[1] = arVector.y;
        pMsg->vector3[2] = arVector.z;
    }

    return pMsg;
}
}   // namespace ns_BSAudioManager_AcquireMessage

// @f4 0x141ad2230  bsaudio/BSAudioManager.cpp:1359
namespace ns_BSAudioManager_StopAudioThread {

extern const NiPoint3 NiPoint3_ZERO;
extern BSSpinLock MessageSpinLock;
extern __declspec(thread) unsigned int etMemContextS;

class MemoryContext {
public:
    explicit MemoryContext(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }

private:
    unsigned int previous;
};


enum SOUND_MSG { kStopAudioThread = 2 };

class BSSoundMessage {
public:
    BSSoundMessage(SOUND_MSG type, const NiPoint3& position)
        : iData(0), pData(nullptr), spData(), pNext(nullptr), pPrev(nullptr), uiID(0), uiMessage(type), bitForwarded(0)
    {
        vector3 = position;
    }

private:
    NiPoint3 vector3;
    __int64 iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

class SoundMessageList {
public:
    void AddTail(BSSoundMessage* message);
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();
};

class BSThread {
public:
    virtual ~BSThread();
    virtual unsigned int ThreadProc();
    void Close();

private:
    CRITICAL_SECTION criticalSection;
    HANDLE thread;
    HANDLE creatorThread;
    DWORD threadID;
    DWORD creatorThreadID;
    bool initialized;
};

class BSAudioManagerThread : public BSThread {
public:
    void Signal()
    {
        if (hasSemaphore)
            ReleaseSemaphore(semaphore, 1, nullptr);
    }

    HANDLE semaphore;
    HANDLE handle;
    bool threadStateFlag;
    bool hasSemaphore;
};

class BSAudioManager {
protected:
    void StopAudioThread();

    int writeQueue;
    SoundMessageList* messages[2];
    SoundMessageStack* freeMessages;
    unsigned char managerState[0x180];
    BSAudioManagerThread* audioThread;
};

// src: PC_PDB_2019 0x141ad2230
void BSAudioManager::StopAudioThread()
{
    if (!audioThread)
        return;

    audioThread->Signal();
    {
        BSAutoLock<BSSpinLock> queueLock(MessageSpinLock);
        BSSoundMessage* message;
        {
            MemoryContext memoryContext(0x2e);
            BSAutoLock<BSSpinLock> messageLock(MessageSpinLock);
            message = freeMessages->Pop();
        }
        if (message)
            new (message) BSSoundMessage(kStopAudioThread, NiPoint3_ZERO);
        messages[writeQueue]->AddTail(message);
    }
    WaitForSingleObject(audioThread->handle, INFINITE);
    audioThread->Close();
}
}   // namespace ns_BSAudioManager_StopAudioThread

// @f4 0x141ad2990  bsaudio/BSAudioManager.cpp:1904
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_GetFromCache {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSResource
{
    struct FileID
    {
        unsigned int uiUnknown00;  // meaning unknown
        unsigned int uiUnknown04;  // meaning unknown
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };
}

class BSAudioMonitor
{
public:
    class Request;
};

template<class T, unsigned int N> class BSTSmallArray;

template<>
class BSTSmallArray<BSAudioMonitor::Request, 3>
    : public BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24> >
{
};

class BSSoundMessage;

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager>
class BSTSmartPointer
{
    T* pPtr;
};


class BSGameSound
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void Copy(BSGameSound* apSource, bool abCopyState);

    BSTSmallArray<BSAudioMonitor::Request, 3> MonitorsA;
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    BSResource::ID File;
    SoundMessageList QueuedMessages;
    BSTSmartPointer<BSAudioDataSrcBase, BSTSmartPointerIntrusiveRefCount> spSource;
    const BSISoundCategory* pCategory;
    const BSISoundOutputModel* pOutputModel;
    const BSIAudioEffectChain* pEffectChain;
    unsigned __int64 uiLastPositionSetTime;
    unsigned int uiSoundID;
    unsigned int uiSoundTypeFlags;
    unsigned int uiStateFlags;
    unsigned int uiSourceID;
};

class BSAudio
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual BSGameSound* GetGameSound(const BSResource::ID& arFile);
};

template <class T>
struct BSTListNode
{
    BSTListNode* uiUnknown00;  // meaning unknown
    BSTListNode* uiUnknown08;  // meaning unknown
    T uiUnknown10;            // meaning unknown
};

template <class T>
struct BSTListIterator
{
    explicit BSTListIterator(BSTListNode<T>* apNode) : uiUnknown00(apNode) {}
    BSTListIterator(const BSTListIterator& arOther) : uiUnknown00(arOther.uiUnknown00) {}
    BSTListIterator& operator=(const BSTListIterator& arOther)
    {
        if (this != &arOther)
            uiUnknown00 = arOther.uiUnknown00;
        return *this;
    }
    bool operator!=(BSTListIterator arOther) const { return uiUnknown00 != arOther.uiUnknown00; }
    T& operator*() const { return uiUnknown00->uiUnknown10; }
    BSTListIterator& operator++() { uiUnknown00 = uiUnknown00->uiUnknown00; return *this; }
    BSTListNode<T>* uiUnknown00;  // meaning unknown
};


template <class T, class A>
class BSTList : public A
{
public:
    typedef BSTListIterator<T> iterator;
    bool AddFront(const T& arItem);

    iterator begin() const { return iterator(uiUnknown00 ? uiUnknown00->uiUnknown00 : 0); }
    iterator end() const { return iterator(uiUnknown00); }
    BSTListNode<T>* uiUnknown00;  // meaning unknown
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage;
template <class K, class V, template <class, class> class S> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template <class, class> class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef H hash_policy_type;
    typedef A allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<K,V,BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K,V,BSTScatterTableDefaultKVStorage> >,8> > {};
template <class K, class V, class T> struct BSTHashMapTraits {};
template <class K, class V, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<K,V,Table<K,V> >, public Table<K,V> {};


class BSAudioManager
{
protected:
    BSGameSound* GetFromCache(unsigned __int64 auiSoundHash, unsigned int auiSourceID,
                              unsigned int auiAlternate, unsigned int auiFlagsToApply);

    class SyncedPlaybackManager
    {
        BSTArray<BSTSmallArray<unsigned int, 2>*, BSTArrayHeapAllocator> SyncFamilies;
    };

    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    BSTHashMap<unsigned int, BSGameSound*, BSTDefaultScatterTable> SoundMap;
    BSTHashMap<unsigned int, BSSoundInfo*, BSTDefaultScatterTable> SoundStateMap;
    BSTHashMap<unsigned int, NiPointer<NiAVObject>, BSTDefaultScatterTable> MovingRefrMap;
    BSTHashMap<const NiAVObject*, const BSISoundOutputModel*, BSTDefaultScatterTable> OutputOverrideMap;
    BSTHashMap<const BSISoundOutputModel*, float, BSTDefaultScatterTable> OPMFrequencyOverrideMap;
    BSTHashMap<unsigned int, BSMultisound*, BSTDefaultScatterTable> MultisoundMap;
    BSTHashMap<const NiAVObject*, NiPoint3, BSTDefaultScatterTable> LocationOverrideMap;
    SyncedPlaybackManager SyncManager;
    BSTList<BSGameSound*, BSTListHeapAllocator> CachedSoundList;
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(unsigned int auiCount)
    {
        this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BSSystemFileStreamer
{
    bool QEnabled();
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

extern __declspec(thread) unsigned int etMemContextS;
extern BSSpinLock CacheSpinLock;
extern BSAudio* tPlatformInstanceS;
extern volatile long uiNextID;
extern BSResource::ID NullID;

enum MEM_CONTEXT {};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool, const char*, int)
        : uiUnknown00(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = aeContext;
    }

    ~AutoMemContext() { etMemContextS = uiUnknown00; }

    MEM_CONTEXT uiUnknown00;  // meaning unknown
};

// src: PC_PDB_2019 0x141ad2990
BSGameSound* BSAudioManager::GetFromCache(unsigned __int64 auiSoundHash, unsigned int auiSourceID,
                                          unsigned int auiAlternate, unsigned int auiFlagsToApply)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(47), false, 0, 0);
    BSGameSound* result = 0;
    BSGameSound* selectedSound = 0;
    BSAutoLock<BSSpinLock> lock(CacheSpinLock);

    BSTListIterator<BSGameSound*> iter = CachedSoundList.begin();
    BSScrapArray<BSGameSound*> FromSameSourceA(8);
    BSScrapArray<BSGameSound*> Alternates(4);

    while (iter != CachedSoundList.end())
    {
        BSGameSound* pcachedSound = *iter;
        // Q14: a separate const copy keeps the element in its own register for AddFront.
        BSGameSound* const soundToPromote = pcachedSound;
        if (auiSoundHash == ((static_cast<unsigned __int64>(pcachedSound->File.uiDir) << 32) | pcachedSound->File.uiUnknown00))
        {
            BSTListNode<BSGameSound*>* node = iter.uiUnknown00;
            node->uiUnknown08->uiUnknown00 = node->uiUnknown00;
            node->uiUnknown00->uiUnknown08 = node->uiUnknown08;
            node->uiUnknown08 = 0;
            node->uiUnknown00 = 0;
            MemoryManager::Instance().Deallocate(node, false);
            CachedSoundList.AddFront(soundToPromote);
            selectedSound = pcachedSound;
            iter = CachedSoundList.end();
        }
        else
        {
            if (!BSSystemFileStreamer::QEnabled())
            {
                if (auiSourceID && pcachedSound->uiSourceID == auiSourceID)
                {
                    const unsigned int index = FromSameSourceA.AddUninitialized(
                        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&FromSameSourceA), FromSameSourceA.capacity, sizeof(BSGameSound*));
                    if (index != unsigned(-1))
                        new (static_cast<BSGameSound**>(FromSameSourceA.QBuffer()) + index) BSGameSound*(pcachedSound);
                }
                if (auiAlternate && pcachedSound->uiSourceID == auiAlternate)
                {
                    const unsigned int index = Alternates.AddUninitialized(
                        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&Alternates), Alternates.capacity, sizeof(BSGameSound*));
                    if (index != unsigned(-1))
                        new (static_cast<BSGameSound**>(Alternates.QBuffer()) + index) BSGameSound*(pcachedSound);
                }
            }
            ++iter;
        }
    }

    if (!selectedSound)
    {
        if (FromSameSourceA.size)
        {
            const unsigned int index = BSRandom::UnsignedInt(FromSameSourceA.size);
            selectedSound = static_cast<BSGameSound**>(FromSameSourceA.QBuffer())[index];
        }
        else if (Alternates.size)
        {
            const unsigned int index = BSRandom::UnsignedInt(Alternates.size);
            selectedSound = static_cast<BSGameSound**>(Alternates.QBuffer())[index];
        }
    }
    if (selectedSound)
    {
        result = tPlatformInstanceS->GetGameSound(NullID);
        result->uiSoundTypeFlags = auiFlagsToApply;
        result->Copy(selectedSound, false);
        const unsigned int soundID = _InterlockedIncrement(&uiNextID);
        result->uiStateFlags &= ~0x10u;
        result->uiSoundTypeFlags = auiFlagsToApply;
        result->uiSoundID = soundID;
    }
    return result;
}
}   // namespace ns_BSAudioManager_GetFromCache
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141ad2d50  bsaudio/BSAudioManager.cpp:1975
namespace ns_BSAudioManager_ClearCache {
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* pBlock, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

namespace BSResource { struct ID; }

class BSAudio
{
public:
    virtual ~BSAudio();
    virtual bool UnknownVirtual08() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual BSGameSound* UnknownVirtual18(const BSResource::ID& arID) = 0;
    virtual void UnknownVirtual20(BSGameSound* apSound) = 0;
};

extern BSAudio* tPlatformInstanceS;  // _tPlatformInstanceS
extern BSSpinLock CacheSpinLock;  // CacheSpinLock

template <class K, class V> struct BSTScatterTableDefaultKVStorage;
template <class K, class V, template <class, class> class S> struct BSTScatterTableEntry;
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template <class, class> class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef H hash_policy_type;
    typedef A allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<K,V,BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K,V,BSTScatterTableDefaultKVStorage> >,8> > {};
template <class K, class V, class T> struct BSTHashMapTraits {};
template <class K, class V, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapTraits<K,V,Table<K,V> >, public Table<K,V> {};

template <class T, unsigned int N> class BSTSmallArray;

template <class T>
struct BSTListNode
{
    BSTListNode* pNext;
    BSTListNode* pPrev;
    T value;
};

template <class T>
struct BSTListIterator
{
    explicit BSTListIterator(BSTListNode<T>* apNode) : pNode(apNode) {}
    BSTListIterator(const BSTListIterator& arOther) : pNode(arOther.pNode) {}
    BSTListIterator& operator=(const BSTListIterator& arOther)
    {
        if (this != &arOther)
            pNode = arOther.pNode;
        return *this;
    }
    bool operator!=(BSTListIterator arOther) const { return pNode != arOther.pNode; }
    T& operator*() const { return pNode->value; }
    BSTListNode<T>* pNode;
};


template <class T, class A>
class BSTList : public A
{
public:
    typedef BSTListIterator<T> iterator;
    iterator begin() const { return iterator(pSentinel ? pSentinel->pNext : 0); }
    iterator end() const { return iterator(pSentinel); }
    BSTListNode<T>* pSentinel;
};

class BSAudioManager
{
protected:
    void ClearCache();
    int iMessageListIndex;
    int iMessageProcessingListIndex;
    SoundMessageList* pMessages[2];
    SoundMessageStack* pFreeMessages;
    SoundMessageStack* pGarbageMessages;
    BSTHashMap<unsigned int, BSGameSound*> SoundMap;
    BSTHashMap<unsigned int, BSSoundInfo*> SoundStateMap;
    BSTHashMap<unsigned int, NiPointer<NiAVObject> > MovingRefrMap;
    BSTHashMap<const NiAVObject*, const BSISoundOutputModel*> OutputOverrideMap;
    BSTHashMap<const BSISoundOutputModel*, float> OPMFrequencyOverrideMap;
    BSTHashMap<unsigned int, BSMultisound*> MultisoundMap;
    BSTHashMap<const NiAVObject*, NiPoint3> LocationOverrideMap;
    class SyncedPlaybackManager
    {
        BSTArray<BSTSmallArray<unsigned int, 2>*, BSTArrayHeapAllocator> families;
    } SyncManager;
    BSTList<BSGameSound*, BSTListHeapAllocator> CachedSoundList;
    unsigned int uiCurrentCacheSize;
};

// src: PC_PDB_2019 0x141ad2d50
void BSAudioManager::ClearCache()
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(47), false, 0, 0);
    BSAutoLock<BSSpinLock> lock(CacheSpinLock);
    BSTListIterator<BSGameSound*> iter = CachedSoundList.begin();
    while (iter != CachedSoundList.end()) {
        BSGameSound* sound = *iter;
        BSTListNode<BSGameSound*>* node = iter.pNode;
        BSTListNode<BSGameSound*>* next = node->pNext;
        node->pPrev->pNext = next;
        node->pNext->pPrev = node->pPrev;
        node->pPrev = 0;
        node->pNext = 0;
        MemoryManager::GetSingleton().Deallocate(node, false);
        iter = BSTListIterator<BSGameSound*>(next);
        tPlatformInstanceS->UnknownVirtual20(sound);
    }
    uiCurrentCacheSize = 0;
}
}   // namespace ns_BSAudioManager_ClearCache

// @f4 0x141ad2fa0  bsaudio/BSAudioManager.cpp:3661
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_GetMultisoundHandle {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


extern BSReadWriteLock MultisoundMapRWLock;

// src: PC_PDB_2019 (namespace and function name)
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class name)
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (class and member name; reasoned layout)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    void* QBuffer()
    {
        return (uiCapacityAndFlags & 0x80000000u) ? ucInlineBuf : pHeap;
    }

    unsigned int uiCapacityAndFlags;
    union {
        void* pHeap;
        char ucInlineBuf[0x18];
    };
};

// src: PC_PDB_2019 (template name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (data) {
            T* pItems = static_cast<T*>(data);
            unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (struct name; reasoned layout)
struct BSSoundHandle {
    explicit BSSoundHandle(unsigned int auiSoundID)
        : uiSoundID(auiSoundID)
        , bAssumeSuccess(false)
        , ucState(0)
    {}

    unsigned int uiSoundID;
    bool bAssumeSuccess;
    uint8_t ucState;
};

// Reasoned small-array member inside BSISoundDescriptor::Resolution.
class ResolutionSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~ResolutionSmallArray()
    {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 (class and nested struct names; reasoned layout)
class BSISoundDescriptor {
public:
    struct ExtraResolutionData;

    struct Resolution {
        char pad00[0x30];
        ResolutionSmallArray kSmallArray;
    };

    virtual ~BSISoundDescriptor();
    virtual void VirtualFunction01();
    virtual bool Resolve(BSScrapArray<Resolution>& arResolutions, ExtraResolutionData* apExtra) const;
};

// src: PC_PDB_2019 (class and member names; reasoned size)
class BSMultisound {
public:
    static void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    BSMultisound(const BSScrapArray<BSISoundDescriptor::Resolution>& arResolutions, float afUnk, unsigned int auiFlags);
    unsigned int QMasterID() const;

    char pad00[0x20];
};


template <class K>
struct BSTScatterTableDefaultHashPolicy {};



template <class K, class V, class KVStorage, class HashPolicy, class Allocator, unsigned int GrowSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, KVStorage> entry_type;
};

// src: PC_PDB_2019 (template and member names)
template <class Traits>
struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey,
               const typename Traits::mapped_type& arValue, F& arPrevFunctor);
};

// src: PC_PDB_2019 (template and member names; reasoned layout)
template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef typename Traits::entry_type Entry;
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;

    void SetAtLocked(Key aKey, const Value& arValue, BSReadWriteLock* apLock)
    {
        Key kKey = aKey;
        BSAutoWriteLock kLock(apLock);
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        unsigned int uiSavedHash = uiHash;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(pEntries, uiSavedHash, kKey, arValue, kNoOp)) {
            Rehash();
        }
    }

    char pad00[0x20];
    Entry* pEntries;

private:
    void Rehash();
};

typedef BSTScatterTableTraits<
    unsigned int,
    BSMultisound*,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSMultisound*, BSTScatterTableDefaultKVStorage>>,
    8> MultisoundTableTraits;

// src: PC_PDB_2019 (class and member names; reasoned layout)
class BSAudioManager {
public:
    bool GetMultisoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& apDescriptor, float afUnk,
                             unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);

    char pad00[0x120];
    BSTScatterTableBase<MultisoundTableTraits> MultisoundMap;
};

// src: PC_PDB_2019 0x141ad2fa0
bool BSAudioManager::GetMultisoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDesc, float afDistance,
                                         unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData)
{
    bool bResult = false;
    BSScrapArray<BSISoundDescriptor::Resolution> resolutionA;
    if (arDesc.Resolve(resolutionA, apData)) {
        BSMultisound* pnewSound = new BSMultisound(resolutionA, afDistance, auiUsageFlags);
        unsigned int uiMasterID = pnewSound->QMasterID();
        bResult = true;
        arHandle = BSSoundHandle(uiMasterID);

        MultisoundMap.SetAtLocked(uiMasterID, pnewSound, &MultisoundMapRWLock);
    }
    return bResult;
}
}   // namespace ns_BSAudioManager_GetMultisoundHandle
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141ad31a0  bsaudio/BSAudioManager.cpp:3760
namespace ns_BSAudioManager_GetForwardingList {

// src: PC_PDB_2019 (class name)
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (namespace and function names)
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (class name).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;       // 00
    void* pBuffer;          // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator {
public:
    void clear()
    {
        if (pBuffer) {
            Deallocate();
            uiSize = 0;
        }
    }

    unsigned int uiSize;    // 18
};

// src: PC_PDB_2019 (class and member names)
class BSMultisound {
public:
    void GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: capacity +0x0c, end sentinel +0x18, entries +0x28.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;          // 00
        V value;        // 08
        Entry* pNext;   // 10
    };

    Entry* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        Entry* pEntry = Find(akKey);
        const bool bFound = pEntry != nullptr;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    uint8_t pad00[0x0c];
    unsigned int uiCapacity;  // 0C
    uint8_t pad10[0x18 - 0x10];
    Entry* pSentinel;         // 18
    uint8_t pad20[0x28 - 0x20];
    Entry* pEntries;          // 28
};

extern BSReadWriteLock MultisoundMapRWLock;  // the multisound map lock

// src: PC_PDB_2019 (class and member names)
class BSAudioManager {
public:
    void GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const;

    uint8_t pad000[0x118];
    BSTHashMap<unsigned int, BSMultisound*> MultisoundMap;  // 118
};

// src: PC_PDB_2019 0x141ad31a0
void BSAudioManager::GetForwardingList(unsigned int auiSoundID, BSScrapArray<unsigned int>& arListToFill) const
{
    arListToFill.clear();
    BSAutoReadLock kLock(&MultisoundMapRWLock);
    BSMultisound* pMultisound;
    if (MultisoundMap.GetAt(auiSoundID, pMultisound) && pMultisound) {
        pMultisound->GetForwardingList(auiSoundID, arListToFill);
    }
}
}   // namespace ns_BSAudioManager_GetForwardingList

// @f4 0x141ad3330  bsaudio/BSAudioManager.cpp:2365
namespace ns_BSAudioManager_UpdateMultisounds {

template <class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~BSTObjectArena() throw();
};

extern BSReadWriteLock MultisoundMapRWLock;

class BSAudioManager;

struct MultisoundEntry {
  unsigned int key;
  BSMultisound *value;
  MultisoundEntry *next;
};

struct MultisoundMapType {
  unsigned int pad00, capacity, freeList, freeCount;
  void *sentinel;
  void *allocator;
  MultisoundEntry *entries;
};

struct MultisoundCollector {
  BSAudioManager *pManager;
  BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> *pDeadKeys;
};
struct MultisoundRemover {
  BSAudioManager *pManager;
};
extern int BSAudioManager_lambda_1be2ce7b_operator_call(MultisoundCollector *self, unsigned int key,
                         BSMultisound *value);
extern void BSTObjectArena_ForEach_lambda_67678690(
    BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> *self,
    MultisoundRemover *arFunctor);

static inline bool IsEmptySlot(const MultisoundEntry *cur, const MultisoundEntry *end) {
  return cur < end && cur->next == 0;
}

class BSAudioManager {
public:
  void UpdateMultisounds();

  char pad00[0x120];
  MultisoundMapType MultisoundMap;
};

// src: PC_PDB_2019 0x141ad3330
void BSAudioManager::UpdateMultisounds() {
  BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> deadKeys;
  MultisoundMapRWLock.LockForRead();
  MultisoundCollector collector = {this, &deadKeys};
  MultisoundEntry *pEnd = 0;
  MultisoundEntry *pEntry = 0;
  MultisoundEntry *pLast = 0;
  if (MultisoundMap.entries) {
    pEntry = MultisoundMap.entries;
    pLast = MultisoundMap.entries + MultisoundMap.capacity;
    while (IsEmptySlot(pEntry, pLast))
      ++pEntry;
  }
  if (MultisoundMap.entries)
    pEnd = MultisoundMap.entries + MultisoundMap.capacity;
  int eResult = 1;
  while (pEntry != pEnd && eResult == 1) {
    eResult = BSAudioManager_lambda_1be2ce7b_operator_call(&collector, pEntry->key, pEntry->value);
    do {
      ++pEntry;
    } while (pEntry < pLast && !pEntry->next);
  }
  MultisoundMapRWLock.UnlockRead();
  MultisoundMapRWLock.LockForWrite();
  MultisoundRemover remover = {this};
  BSTObjectArena_ForEach_lambda_67678690(&deadKeys, &remover);
  MultisoundMapRWLock.UnlockWrite();
}
}   // namespace ns_BSAudioManager_UpdateMultisounds

// @f4 0x141ad3ed0  bsaudio/BSAudioManager.cpp:3985
namespace ns_AudioLoadToCacheTask_Run {
// src: engine TLS memory-context slot (allocations made in this scope are tagged with the context)
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};


// src: PC_PDB_2019 (BSAudio stream the sound streams from; only what this function touches)
class BSAudioDataSrcBase
{
public:
    virtual ~BSAudioDataSrcBase();
    virtual void Open() throw();

    uint32_t uiRefCount;                    // 08
    uint32_t uiFlags;                       // 0C
};

// src: PC_PDB_2019 (BSGameSound)
class BSGameSound
{
public:
    virtual ~BSGameSound();
    virtual void Func1();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual bool CanCache() throw();

    uint8_t aBaseData[0x48 - 8];
    uint32_t uiFileID;                      // 48
    uint32_t uiPad4C;
    uint32_t uiDirID;                       // 50
    uint8_t aMiddleData[0x68 - 0x54];
    BSAudioDataSrcBase* pStream;           // 68
};

class BSSoundMessage;

enum SOUND_MSG
{
    SOUND_MSG_LOAD_TO_CACHE = 0x1b
};

// src: PC_PDB_2019 (SoundMessageList)
class SoundMessageList
{
public:
    void AddTail(BSSoundMessage* apMessage) throw();
};

// src: PC_PDB_2019 (BSAudioManager)
class BSAudioManager
{
public:
    bool IsInCache(unsigned __int64 auiID) const throw();

    int iCurrentList;                       // 000
    SoundMessageList* pMessageLists[2];     // 008
    uint8_t aData[0x20c - 0x18];
    uint8_t ucFlags;                        // 20C

protected:
    void AddToCache(BSGameSound* apSound) throw();
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, unsigned int auiID, __int64 aiParam, void* apData, NiAVObject* apObject, const NiPoint3& arPos) throw();

    friend class AudioLoadToCacheTask;
};

extern BSAudioManager* tManagerInstanceS;
extern BSSpinLock MessageSpinLock;
extern NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 (`anonymous-namespace'::AudioLoadTask, base of the audio loader tasks)
class AudioLoadTaskBase
{
public:
    virtual ~AudioLoadTaskBase();
    virtual void Func1();
    virtual void Run() = 0;

    uint8_t aTaskData[0x60 - 8];
};

// src: PC_PDB_2019 (AudioLoadToCacheTask)
class AudioLoadToCacheTask : public AudioLoadTaskBase
{
public:
    virtual void Run();

    BSGameSound* pSound;                    // 60
};

// src: PC_PDB_2019 0x141ad3ed0
void AudioLoadToCacheTask::Run()
{
    MemoryContextScope kScope(0x2f);
    if (tManagerInstanceS->ucFlags & 1)
    {
        if (!tManagerInstanceS->IsInCache(((unsigned __int64)pSound->uiDirID << 32) | pSound->uiFileID) && pSound->CanCache())
        {
            BSAudioDataSrcBase* pStream = pSound->pStream;
            if (pStream && (pStream->uiFlags & 0x3000000))
                pStream->Open();
            tManagerInstanceS->AddToCache(pSound);
        }
    }
    BSAudioManager* pManager = tManagerInstanceS;
    BSGameSound* pLoaded = pSound;
    if (pManager->ucFlags & 1)
    {
        MessageSpinLock.Lock();
        BSSoundMessage* pMessage = pManager->AcquireMessage(SOUND_MSG_LOAD_TO_CACHE, 0, 0, pLoaded, 0, NiPoint3_ZERO);
        pManager->pMessageLists[pManager->iCurrentList]->AddTail(pMessage);
        MessageSpinLock.Unlock();
    }
}
}   // namespace ns_AudioLoadToCacheTask_Run

// @f4 0x141ad4020  bsaudio/BSAudioManager.cpp:4009
namespace ns_AudioLoadToCacheTask_Cancel {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

extern NiPoint3 NiPoint3_ZERO;
extern BSSpinLock MessageSpinLock;

struct SoundList;
void BSGameSound_OpenResult(Sound* sound, uint64_t flags);
void* BSAudioManager_AcquireMessage(struct AudioManager* manager, uint32_t type, uint64_t a, uint64_t b, Sound* sound, uint64_t c, const NiPoint3* position);
void SoundMessageList_AddTail(SoundList* list, void* message);

struct AudioManager {
    int32_t current;
    uint32_t unk04;
    SoundList* lists[0x40];
    uint8_t unk208[4];
    uint8_t flags;
};

extern AudioManager* tManagerInstanceS;

struct AudioLoadToCacheTask {
    void Cancel();

    uint8_t unk00[0x60];
    Sound* sound;
};

// Loads the sound into the cache and queues a notification when the manager is running.
void AudioLoadToCacheTask::Cancel() {
    BSGameSound_OpenResult(sound, 0);
    Sound* current = sound;
    AudioManager* manager = tManagerInstanceS;
    if (manager->flags & 1) {
        BSAutoLock lock(&MessageSpinLock);
        void* message = BSAudioManager_AcquireMessage(manager, MRELEASE_GAMESOUND, 0, 0, current, 0, &NiPoint3_ZERO);
        SoundMessageList_AddTail(manager->lists[manager->current], message);
    }
}
}   // namespace ns_AudioLoadToCacheTask_Cancel

// @f4 0x141ad41e0  bsaudio/BSAudioManager.cpp:2134
namespace ns_BSAudioManager_lambda_1c3be51a_operator_call {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const K& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const K& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    bool GetAt(const K& key, V& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return GetAt(entries, hash, key, value);
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};


class BSSoundMessage;
class BSGameSound {
public:
    virtual ~BSGameSound();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiPoint3 vBeamEnd;
    NiPoint3 BackupPosition;
    uint32_t fileId0;
    uint32_t fileId1;
    uint32_t fileId2;
    uint32_t fileId3;
    BSSoundMessage* pQueuedMessagesHead;
    BSSoundMessage* pQueuedMessagesTail;
    BSAudioDataSrcBase* spSource;
    const BSISoundCategory* pCategory;
    const BSISoundOutputModel* pOutputModel;
    const BSIAudioEffectChain* pEffectChain;
    uint64_t uiLastPositionSetTime;
    uint32_t uiSoundID;
    uint32_t uiSoundTypeFlags;
    uint32_t uiStateFlags;

    void SetVolume(float afVolume);
    bool GetStateFlag(unsigned int auiBit) const { return ((uiStateFlags >> auiBit) & 1) != 0; }
};

namespace {
class VolumeFadeDesc : public BSIntrusiveRefCounted {
public:
    uint32_t uiPad04;
    uint64_t uiElapsed;
    float fStartVolume;
    float fTargetVolume;
    float fEndVolume;
    uint32_t uiFadeInTime;
    uint32_t uiHoldEndTime;
    uint32_t uiTotalEndTime;

    float CalcCurrentVolume();
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apObject)
    {
        if (apObject)
            _InterlockedIncrement(&apObject->uiRefCount);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            MemoryManager::Instance().Deallocate(apObject, false);
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSAudioManager {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pFreeMessages;
    uint64_t pGarbageMessages;
    BSTHashMap<unsigned int, BSGameSound*> soundMap;
};

// Functor representing BSAudioManager's volume-fade update lambda.
// src: PC_PDB_2019 0x141ad41e0
struct lambda_1c3be51a521af226b955b19dcd9141ec {
    BSAudioManager* pThis;
    uint64_t* pElapsed;

    BSContainer::ForEachResult operator()(unsigned int auiSoundID, BSTSmartPointer<VolumeFadeDesc> aspFadeDesc, bool& arbRemove) const;
};

// src: PC_PDB_2019 0x141ad41e0
BSContainer::ForEachResult lambda_1c3be51a521af226b955b19dcd9141ec::operator()(
    unsigned int auiSoundID, BSTSmartPointer<VolumeFadeDesc> aspFadeDesc, bool& arbRemove) const
{
    uint64_t bRemove = 0; // Q14: 64-bit flag with low-byte test keeps the zeroed register live in edi/dil across the volume calls
    BSGameSound* pSound = 0;
    if (pThis->soundMap.GetAt(auiSoundID, pSound)) {
        if (pSound->GetStateFlag(7)) {
            aspFadeDesc->uiElapsed += *pElapsed;
            pSound->SetVolume(aspFadeDesc->CalcCurrentVolume());
            if (aspFadeDesc->uiHoldEndTime > 0)
                bRemove = aspFadeDesc->uiElapsed > aspFadeDesc->uiTotalEndTime;
            else
                bRemove = aspFadeDesc->uiElapsed > aspFadeDesc->uiFadeInTime;
        }
    } else {
        bRemove = 1;
    }
    if (!static_cast<uint8_t>(bRemove)) // Q14: low-byte test matches test dil, dil and restores r8 for the table pointer
        return BSContainer::kContinue;
    arbRemove = true;
    return BSContainer::kContinue;
}
}   // namespace ns_BSAudioManager_lambda_1c3be51a_operator_call

// @f4 0x141ad4950  bsaudio/BSAudioManager.cpp:2321
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_lambda_037b8cc2_operator_call {
#define NIREFOBJECT_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameter and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class NiAVObject;

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion, the dereference and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 0x141ba5830; src: PDB 1.10.155 (class, Add with its parameter)
class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& apObject);
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0, 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the four-byte form, the eight-byte form and the one that picks by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class BSGameSound: the members at their offsets, the flag accessors the code uses and the size, 0xc8;
// untouched ranges are gaps named by their offset)
class BSGameSound
{
public:
    bool IsPlaying() const { return (uiStateFlags >> 7) & 1; }
    bool IsInaudible() const { return (uiStateFlags >> 13) & 1; }
    bool QPositionSet() const { return (uiStateFlags >> 5) & 1; }
    bool QOwnsStream() const { return (uiStateFlags >> 18) & 1; }
    void SetOwnsStream(bool abIn)
    {
        if (abIn)
            uiStateFlags |= (1u << 18);
        else
            uiStateFlags &= ~(1u << 18);
    }
    float GetLastDistanceToListener() const { return fDistanceToListener; }
    bool IsInCategory(const BSISoundCategory* apCategory, bool abExclusive) const;
    void SetVolume(float afNewVolume);

    // src: PC_PDB_2019 0x141aef6f0
    void SetEmitterPosition(const NiPoint3& arPosition);

    unsigned char unknown000[0x90];
    unsigned int uiSoundID;              // 90
    unsigned int uiSoundTypeFlags;       // 94
    unsigned int uiStateFlags;           // 98
    unsigned int uiSourceID;             // 9c
    unsigned int uiAlternateID;          // a0
    float fCurrentVolume;                // a4
    float fDistanceToListener;           // a8
    float fInitialFrequencyMult;         // ac
    float fCurrentFreqModifier;          // b0
    unsigned short usStaticAttenuation;  // b4
    unsigned short usSystemAttenuation;  // b6
    unsigned short usDistanceAttenuation;  // b8
    unsigned short usFaderAttenuation;   // ba
    unsigned char ucFreqBase;            // bc
    unsigned char ucFreqVariance;        // bd
    unsigned char ucPriority;            // be
    unsigned char ucMaxDistCoeff;        // bf
    unsigned char ucReverbIndex;         // c0
    unsigned char unknown0c1[0x7];
};


// src: PDB 1.10.155 (class NiAVObject: the base, the world transform member at its offset, GetWorldTranslate and the size, 0x120;
// untouched ranges are gaps named by their offset)
class NiAVObject : public NiRefObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }

    unsigned char unknown010[0x60];
    NiTransform m_kWorld;  // 70
    unsigned char unknown0b0[0x70];
};

// a .data global with no name in the shared map: the milliseconds per second (uiMillisecondsPerSecondC, src: PDB 1.10.155)
extern const unsigned int uiMillisecondsPerSecondC;

// src: PDB 1.10.155 (class BSAudioManager: the members SoundMap and LocationOverrideMap at their offsets and the size, 0x238;
// the other members are gaps named by their offset)
class BSAudioManager
{
public:
    // src: PC_PDB_2019 0x141acb3e0
    void FadeTo(unsigned int auiID, unsigned short ausTargetAttenuation, unsigned short ausMilliseconds, unsigned int auiFollowUpAction);

    unsigned char unknown000[0x28];
    BSTHashMap<unsigned int, BSGameSound*, BSTDefaultScatterTable> SoundMap;  // 28
    unsigned char unknown058[0xf0];
    BSTHashMap<const NiAVObject*, NiPoint3, BSTDefaultScatterTable> LocationOverrideMap;  // 148
    unsigned char unknown178[0xc0];
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is BSAudioManager::UpdateMovingSounds.
// src: PDB 1.10.155 (the lambda type lambda_037b8cc2a7e1f195f0308f289d35efbc: its capture __this)
class lambda_037b8cc2a7e1f195f0308f289d35efbc
{
public:
    BSContainer::ForEachResult operator()(unsigned int auiKey, const NiPointer<NiAVObject>& arspMapObj, bool& arbRemove) const;

    BSAudioManager* __this;
};

// src: PDB 1.10.155
BSContainer::ForEachResult lambda_037b8cc2a7e1f195f0308f289d35efbc::operator()(unsigned int auiKey, const NiPointer<NiAVObject>& arspMapObj, bool& arbRemove) const
{
    BSGameSound* pSound = 0;
    if (__this->SoundMap.GetAt(auiKey, pSound) && pSound)
    {
        if (arspMapObj.getPtr())
        {
            if (pSound->IsPlaying() || pSound->IsInaudible())
            {
                NiPoint3 loc;
                if (__this->LocationOverrideMap.GetAt(arspMapObj.getPtr(), loc))
                    pSound->SetEmitterPosition(loc);
                else
                    pSound->SetEmitterPosition(arspMapObj->GetWorldTranslate());
            }
        }
        else
        {
            __this->FadeTo(pSound->uiSoundID, 4000, uiMillisecondsPerSecondC, 24);
            arbRemove = true;
        }
    }
    else
        arbRemove = true;

    if (arbRemove && arspMapObj.getPtr())
        NiObjectGarbage::Add(arspMapObj.getPtr());

    return BSContainer::Continue;
}
}   // namespace ns_BSAudioManager_lambda_037b8cc2_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x141ad53c0  bsaudio/BSAudioManager.cpp:3610
namespace ns_SetInitialMapEntry {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class BSSoundInfo {
public:
    uint64_t pNext;
    uint64_t uiDuration;
    float fFrequency;
    float fVolume;
    unsigned int iID;
    unsigned int uiSoundType;
    unsigned int uiPlaybackPositionMS;
    uint16_t unk24;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t pNext;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t pNext;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x141ad9bc0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t pNext;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

extern "C" void* pFreeSoundInfos;
extern "C" BSSoundInfo* FreeSoundInfoStack_Pop(void* stack);

namespace {

// src: PC_PDB_2019 0x141ad53c0
void SetInitialMapEntry(unsigned int auiID, unsigned int auiFlags, BSReadWriteLock& arRWLock, BSTHashMap<unsigned int, BSSoundInfo*, BSTDefaultScatterTable>& arMap)
{
    BSAutoWriteLock lock(arRWLock);
    BSSoundInfo* psoundInfo = FreeSoundInfoStack_Pop(pFreeSoundInfos);
    psoundInfo->uiDuration = 0;
    psoundInfo->uiPlaybackPositionMS = 0;
    psoundInfo->unk24 = 0;
    BSSoundInfo* entry = psoundInfo;
    entry->iID = auiID;
    entry->fFrequency = 1.0f;
    entry->fVolume = 1.0f;
    entry->uiSoundType = auiFlags;
    arMap.SetAt(auiID, psoundInfo);
}

}
}   // namespace ns_SetInitialMapEntry

// @f4 0x141ad8dd0  bscore/BSTScatterTable.h:962
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_KillTable_SyncedSeekInfo {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};


struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};

namespace
{
    // Only the parts this function touches: the ref count and one array (element type unknown, guess).
    class SyncedSeekInfo : public BSIntrusiveRefCounted
    {
    public:
        static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

        BSTArray<uint32_t, BSTArrayHeapAllocator> SeekA;   // name guessed
    };
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* memory) const
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;                       // +04
    unsigned int uiFree;                       // +08
    unsigned int uiLastFree;                   // +0C
    typename Traits::entry_type* pTerminator;  // +10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;      // +20

    template <class Functor> void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x141ad8dd0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    typedef typename Traits::entry_type Entry;
    Entry* entry = pTable;
    if (entry)
    {
        unsigned remaining = this->uiSize;
        while (remaining--)
        {
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
                entry->~Entry();
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
        this->uiSize = 0;
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

typedef BSTSmartPointer<SyncedSeekInfo, BSTSmartPointerIntrusiveRefCount> SeekInfoPointer;
typedef BSTScatterTableEntry<unsigned int, SeekInfoPointer, BSTScatterTableDefaultKVStorage> SeekEntry;
typedef BSTScatterTableTraits<unsigned int, SeekInfoPointer, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SeekEntry>, 8> SeekTraits;
typedef void SeekFunction(const unsigned int&, const SeekInfoPointer&);
template void BSTScatterTableBase<SeekTraits>::KillTable<SeekFunction>(SeekFunction&, bool);
}   // namespace ns_BSTScatterTableBase_KillTable_SyncedSeekInfo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141adaaa0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_NiPoint3_NoOpPreviousValueFunctor {

struct ScatterEntry {
    const void* key;
    NiPoint3 value;
    uint32_t unk14;
    ScatterEntry* next;

    ScatterEntry(const void* newKey, const NiPoint3& newVal, ScatterEntry* nextEntry)
        : key(newKey), value(newVal), next(nextEntry) {}
};

struct ScatterTable;
extern "C" ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiAVObject_NiPoint3(ScatterTable* table, ScatterEntry* entries);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const void* const* key, const NiPoint3* val);
};

// src: PC_PDB_2019 0x141adaaa0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const void* const* aKey, const NiPoint3* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiAVObject_NiPoint3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, reinterpret_cast<uint64_t>(entry->key), 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_NiPoint3_NoOpPreviousValueFunctor

// @f4 0x141ae5ba0  bsaudio/BSAudioManager.cpp:281
namespace ns_FreeSoundInfoStack_Pop {
class MemoryManager {friend MemoryManager& GetMemoryManager();protected:static void UpdateInitState(char*,unsigned int*);public:void* Allocate(size_t,unsigned int,bool);};
extern char MemoryManager_Instance_cbuffer[];extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager& GetMemoryManager(){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);}
struct BSSoundInfo {
 BSSoundInfo* pNext;unsigned __int64 uiDuration;float fFrequency,fVolume;unsigned int iID,uiSoundType,uiPlaybackPositionMS;bool bIsPlaying,bIsPaused;
 BSSoundInfo():pNext(0),uiDuration(0),fFrequency(0),fVolume(0),iID(0),uiSoundType(0),uiPlaybackPositionMS(0),bIsPlaying(false),bIsPaused(false){}
 static void* operator new(size_t size){return GetMemoryManager().Allocate(size,0,false);}
};
namespace {
struct FreeSoundInfoStack {BSSoundInfo* pTop;BSSoundInfo* Pop();};
// src: PC_PDB_2019 0x141ae5ba0
BSSoundInfo* FreeSoundInfoStack::Pop(){
 BSSoundInfo* node=pTop;
 if(node){pTop=node->pNext;node->pNext=0;}else node=new BSSoundInfo;return node;
}
}

}   // namespace ns_FreeSoundInfoStack_Pop

// @f4 0x142bfcbf0


// A pointer whose object is handed to the garbage list when the pointer goes away.
class NiGarbagePointer : public NiPointer<NiRefObject>
{
public:
    ~NiGarbagePointer()
    {
        if (m_pObject)
        {
            NiObjectGarbage::Add(NiPointer<NiRefObject>(m_pObject));
            *static_cast<NiPointer<NiRefObject>*>(this) = 0;
        }
    }
};

// NullMessageC, a constant of the audio manager's file (anonymous namespace).
extern NiGarbagePointer NullMessageC_spData_m_pObject;

// src: PC_PDB_2019 0x142bfcbf0
// `anonymous namespace'::`dynamic atexit destructor for 'NullMessageC'': the exit-time destructor of the
// pointer above. The compiler writes this function for the definition of the object; it is spelled out
// here because the object is only declared.
void atexit_NullMessageC()
{
    NullMessageC_spData_m_pObject.~NiGarbagePointer();
}
