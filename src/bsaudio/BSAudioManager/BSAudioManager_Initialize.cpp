#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <new>
#include "NiRefObject.h"
#include "NiPointer_NiTexture.h"
#include "BSTSingletonImplicit.h"
#include "NiPoint3.h"
#include "NiAVObject.h"
#include "types/BSAudioCallbacks.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) void *__stdcall
CreateSemaphoreA(void *, long, long, const char *);
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObject(void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *);

class BSSafeSleep {
  unsigned uiCounter;

public:
  BSSafeSleep() : uiCounter(0) {}
  void Sleep() {
    if (uiCounter < 10000) {
      ++uiCounter;
      ::Sleep(0);
    } else {
      ::Sleep(1);
    }
  }
};

inline void BSSpinLock::Lock(const char *) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long *)&lockCount;
  if (owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    BSSafeSleep waiter;
    while (_InterlockedCompareExchange(count, 1, 0))
      waiter.Sleep();
    owningThread = thread;
    _mm_mfence();
  }
}

enum MEM_CONTEXT { MC_AUDIO_INIT = 46 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern BSSpinLock MessageSpinLock;

class BSAudio {
public:
  virtual ~BSAudio();
  virtual void Init();
  virtual void Shutdown();
  virtual void GetGameSound();
  virtual void ReleaseGameSound();
  virtual const BSFixedString &GetName() const;
};
template <class T> struct IBSTCreator {
  virtual ~IBSTCreator();
  virtual T *Create() const;
  virtual void Destroy(T *) const;
};
template <class Key, class Factory, int Capacity, template <class> class Singleton>
class BSTFactoryManager {
public:
  const Factory *GetFactory(const Key &arName);
};
typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, BSTSingletonImplicit> BSAudioFactoryManager;
typedef BSTSingletonImplicit<BSAudioFactoryManager> AudioFactories;
extern BSAudio *tPlatformInstanceS;
extern int uiNextID;

// The null audio system supplies an interned name by reference.
extern const BSFixedString &BSNullImplAudio_GetNullImplSystemName();

template<> class NiPointer<NiAVObject> {
public:
  NiAVObject *m_pObject;
  NiPointer(NiAVObject *object = 0) : m_pObject(object) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
};
enum SOUND_MSG { InitializePlatform = 1 };
class BSSoundMessage {
public:
  float vector3[3];
  int64_t iData;
  void *pData;
  NiPointer<NiAVObject> spData;
  BSSoundMessage *pNext;
  BSSoundMessage *pPrev;
  unsigned uiID;
  unsigned uiMessage : 31;
  unsigned bitForwarded : 1;
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  BSSoundMessage(SOUND_MSG message, unsigned id, int64_t data, void *ptr,
                 NiAVObject *object, const NiPoint3 &pos)
      : iData(data), pData(ptr), spData(object), pNext(0), pPrev(0),
        uiID(id), uiMessage(message), bitForwarded(0) {
    vector3[0] = pos.x;
    vector3[1] = pos.y;
    vector3[2] = pos.z;
  }
  BSSoundMessage() : iData(0), pData(0), spData(0), pNext(0), pPrev(0),
                     uiID(-1), uiMessage(0), bitForwarded(0) {
    memset(vector3, 0, sizeof(vector3));
  }
};
class SoundMessageStack {
public:
  BSSoundMessage *pTop;
  uint64_t uiTimeLastAllocated;
  unsigned uiCount;
  bool bBottomless;
  void Push(BSSoundMessage *&apMsg);
  BSSoundMessage *Pop();
};
class SoundMessageList {
public:
  void AddTail(BSSoundMessage *apMsg);
};

struct BSAudioInit {
  BSAudioCallbacks Callbacks;
  BSFixedString SystemName;
  BSFixedString ConfigName;
  void *pUserData;
  unsigned uiAudioCacheSize;
  unsigned uiMaxAudioCacheSize;
  unsigned uiMaxSizeForCachedSound;
  unsigned uiAudioHWThread;
  unsigned uiReserved;
  float fMasterVolume;
  bool bUseNullImpl;
  bool bCacheSounds;
  bool bReserved;
};

struct BSSemaphore {
  void *handle;
  BSSemaphore() : handle(CreateSemaphoreA(0, 0, 1, 0)) {}
  ~BSSemaphore() { CloseHandle(handle); }
  void Wait() { WaitForSingleObject(handle, 0xffffffff); }
};

struct BSThread {
  BSThread();
  virtual ~BSThread();
  char CriticalSection[40];
  void *m_ThreadHandle;
  void *m_ParentHandle;
  unsigned m_ThreadID;
  unsigned m_ParentID;
  bool bThreadIsActive;
};

struct BSAudioManagerThread : BSThread {
  BSSemaphore SuspendSema;
  BSSemaphore SuspendedSema;
  bool bExit;
  bool bSuspended;
  unsigned iSleepTime;
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  BSAudioManagerThread() : bExit(false), bSuspended(true), iSleepTime(1) {}
  virtual ~BSAudioManagerThread();
};

class AutoMemContext {
public:
  MEM_CONTEXT iOldMemContext;
  AutoMemContext(MEM_CONTEXT memContext, bool overridable = true, const char *apFile = 0,
                 int aiLine = 0) {
    Enter(memContext, overridable, apFile, aiLine);
  }
  void Enter(MEM_CONTEXT memContext, bool, const char *, int) {
    iOldMemContext = etMemContextS;
    etMemContextS = memContext;
  }
  ~AutoMemContext() { Leave(); }
  void Leave() { etMemContextS = iOldMemContext; }
};
class BSAudioManager {
public:
  int iMessageListIndex;
  int iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages;
  SoundMessageStack *pGarbageMessages;
  char soundMaps[7][0x30];
  char SyncManager[0x18];
  void *CachedSoundList;
  unsigned uiCurrentCacheSize;
  unsigned uiAudioThreadID;
  BSAudioManagerThread *pUpdateThread;
  unsigned uiAudioThreadSleepTime;
  unsigned uiAudioHWThread;
  BSAudioInit InitSettings;
  unsigned uiAudioCacheSize;
  unsigned uiMaxAudioCacheSize;
  unsigned uiMaxSizeForCachedSound;
  unsigned uiStateFlags;
  float fMasterVolume;
  unsigned char ucAsyncPriorityThreshold;
  float fInvSpeedInUnitsPerMS;
  BSAudioCallbacks AudioCallbacks;

  bool TestFlag(unsigned bit) const { return (uiStateFlags >> bit) & 1; }
  void Initialize(BSAudioInit &arAudioInitializer);

protected:
  void StartAudioThread();
  void ClearCache();
  __forceinline BSSoundMessage *AcquireMessage(SOUND_MSG aMsg, unsigned aID, int64_t aIntData,
                                              void *apPointerData, NiAVObject *apAVObjData = 0,
                                              const NiPoint3 &arVector = NiPoint3::ZERO) {
    BSSoundMessage *msg;
    {
      AutoMemContext messageContext(MC_AUDIO_INIT);
      BSAutoLock<BSSpinLock> lock(MessageSpinLock);
      msg = pFreeMessages->Pop();
    }
    if (msg)
      ::new (msg) BSSoundMessage(aMsg, aID, aIntData, apPointerData, apAVObjData, arVector);
    return msg;
  }
};

// src: PC_PDB_2019 0x141ac9c60
void BSAudioManager::Initialize(BSAudioInit &arAudioInitializer) {
  AutoMemContext context(MC_AUDIO_INIT);
  bool bNullImpl = true;
  BSAudio *pAudio = 0;
  AudioCallbacks = arAudioInitializer.Callbacks;
  uiAudioCacheSize = arAudioInitializer.uiAudioCacheSize;
  uiMaxAudioCacheSize = arAudioInitializer.uiMaxAudioCacheSize;
  uiMaxSizeForCachedSound = arAudioInitializer.uiMaxSizeForCachedSound;
  if (!arAudioInitializer.bUseNullImpl &&
      arAudioInitializer.SystemName.pData != BSNullImplAudio_GetNullImplSystemName().pData) {
    const IBSTCreator<BSAudio> *creator =
        AudioFactories::QInstance().GetFactory(arAudioInitializer.SystemName);
    BSAudio *created = 0;
    if (creator)
      created = creator->Create();
    pAudio = created;
    if (pAudio) {
      tPlatformInstanceS = pAudio;
      bNullImpl = false;
    }
  }
  uiNextID = 0;
  BSSoundMessage *ptmpMsgPtr = 0;
  for (int i = 0; i < 256; ++i) {
    ptmpMsgPtr = new BSSoundMessage;
    pFreeMessages->Push(ptmpMsgPtr);
  }
  pFreeMessages->bBottomless = true;
  pGarbageMessages->bBottomless = false;
  pUpdateThread = new BSAudioManagerThread;
  fMasterVolume = arAudioInitializer.fMasterVolume;
  uiAudioHWThread = arAudioInitializer.uiAudioHWThread;
  InitSettings = arAudioInitializer;
  StartAudioThread();
  BSSemaphore platformInitSema;
  {
    BSAutoLock<BSSpinLock> lock(MessageSpinLock);
    BSSoundMessage *msg = AcquireMessage(InitializePlatform, 0, 0, &platformInitSema);
    pMessages[iMessageListIndex]->AddTail(msg);
  }
  platformInitSema.Wait();
  bool bSetFlag = true;
  if (TestFlag(2)) {
    if (pAudio) {
      const IBSTCreator<BSAudio> *creator =
          AudioFactories::QInstance().GetFactory(pAudio->GetName());
      if (creator)
        creator->Destroy(pAudio);
    }
  } else if (!bNullImpl)
    bSetFlag = false;
  if (bSetFlag)
    uiStateFlags |= 0x20;
  if (arAudioInitializer.bCacheSounds) {
    uiStateFlags |= 8;
  } else {
    uiStateFlags &= ~8u;
    ClearCache();
  }
  uiStateFlags |= 1;
}
