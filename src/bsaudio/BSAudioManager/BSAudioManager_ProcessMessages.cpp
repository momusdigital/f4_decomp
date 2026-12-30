#include "BSSpinLock.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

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

class BSSoundMessage;
enum PROCESS_AUDIO_MESSAGE_RESULT { RecycleMessage, KeepMessage, StopProcessing };
class SoundMessageList {
public:
  BSSoundMessage *pHead, *pTail;
  SoundMessageList() : pHead(0), pTail(0) {}
  ~SoundMessageList();
  bool IsEmpty() const;
  BSSoundMessage *RemoveHead();
  void SwapContents(SoundMessageList &);
};
class SoundMessageStack {
public:
  void Push(BSSoundMessage *&);
  BSSoundMessage *Pop();
};
class BSGameSound {
public:
  char playbackState[0xa4];
  float fCurrentVolume;
  void SetVolume(float);
};
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;

protected:
  void ProcessMessages();
  PROCESS_AUDIO_MESSAGE_RESULT ProcessMessage(BSSoundMessage *);
  void FreeMessage(BSSoundMessage *);
};
// The drained local list still has a cleanup call at scope exit.
extern void SoundMessageList_dtor(SoundMessageList *);
inline SoundMessageList::~SoundMessageList() { SoundMessageList_dtor(this); }
extern SoundMessageList DeferredMessages;
extern BSSpinLock MessageSpinLock;
enum MEM_CONTEXT { MC_AUDIO = 47 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern unsigned S11_BSAudioManager;
extern uint64_t uilastUpdateTime;

struct SoundNode {
  BSGameSound *entries[6];
  SoundNode *children[7];
  unsigned count;
};
class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *pScrapHeap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
struct SoundSet : BSTObjectArenaScrapAlloc {
  unsigned size, capacity;
  SoundNode *root;
  void *arena;
};
struct FadeTable;
struct UpdateFade {
  BSAudioManager *manager;
  uint64_t *elapsed;
};
struct UpdateCategory {
  uint64_t *elapsed;
  BSAudioManager *manager;
  SoundSet *sounds;
};
struct RefreshSoundVolume {};
struct RefreshEach {
  const RefreshSoundVolume *functor;
};
extern FadeTable VolumeFadeMap_at_8, CategoryFadeMap_at_8, CategoryChangeCrossfadeM_at_8;
// Each fade table receives a callback with references to its update state.
extern void BSTScatterTableBase_ConditionalRemoveImpl_VolumeFadeDesc(FadeTable *, const UpdateFade &);
// The arena initializes its heap before the root allocation.
extern void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase *);
extern void BSTScatterTableBase_ConditionalRemoveImpl_BSISoundCategory(FadeTable *, const UpdateCategory &);
extern void BSTScatterTableBase_ConditionalRemoveImpl_CategoryChangeCrossfade(FadeTable *, const UpdateCategory &);
// The child visitor returns one to continue.
extern int BSTBTreePolicy_IterateNode_BSGameSound(const SoundNode *, const RefreshEach &);
// Both traversal exits destroy the same set.
extern void BSTBTreePolicy_dtor_BSGameSound(SoundSet *);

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
// src: PC_PDB_2019 0x141acdf00
void BSAudioManager::ProcessMessages() {
  AutoMemContext context(MC_AUDIO);
  bool stop = false;
  BSSoundMessage *pmsg = 0;
  SoundMessageList *messages = pMessages[iMessageProcessingListIndex];
  if (DeferredMessages.pHead || DeferredMessages.pTail) {
    SoundMessageList localDeferredMessages;
    DeferredMessages.SwapContents(localDeferredMessages);
    while (localDeferredMessages.pHead || localDeferredMessages.pTail) {
      pmsg = localDeferredMessages.RemoveHead();
      if (ProcessMessage(pmsg) == RecycleMessage)
        pGarbageMessages->Push(pmsg);
    }
  }
  if (messages) {
    while (!messages->IsEmpty() && !stop) {
      pmsg = messages->RemoveHead();
      PROCESS_AUDIO_MESSAGE_RESULT result = ProcessMessage(pmsg);
      stop = result == StopProcessing;
      if (result == RecycleMessage)
        pGarbageMessages->Push(pmsg);
    }
    if (!stop) {
      unsigned thread = GetCurrentThreadId();
      if (MessageSpinLock.owningThread == thread) {
        _InterlockedIncrement((long *)&MessageSpinLock.lockCount);
      } else {
        BSSafeSleep waiter;
        while (_InterlockedCompareExchange((long *)&MessageSpinLock.lockCount, 1, 0)) {
          waiter.Sleep();
        }
        MessageSpinLock.owningThread = thread;
        _mm_mfence();
      }
      iMessageListIndex = (iMessageListIndex - 1) & 1;
      iMessageProcessingListIndex = (iMessageListIndex - 1) & 1;
      MessageSpinLock.Unlock();
      while ((pmsg = pGarbageMessages->Pop()) != 0)
        FreeMessage(pmsg);
    }
  }
  if (!(S11_BSAudioManager & 1)) {
    S11_BSAudioManager |= 1;
    uilastUpdateTime = GetTickCount64();
  }
  uint64_t now = GetTickCount64();
  uint64_t uideltaMS = now - uilastUpdateTime;
  uilastUpdateTime = now;
  UpdateFade fade = {this, &uideltaMS};
  BSTScatterTableBase_ConditionalRemoveImpl_VolumeFadeDesc(&VolumeFadeMap_at_8, fade);
  SoundSet soundsToTouch;
  BSTObjectArenaScrapAllocBase_ctor(&soundsToTouch);
  soundsToTouch.size = 0;
  soundsToTouch.capacity = 6;
  soundsToTouch.root = 0;
  soundsToTouch.arena = 0;
  SoundNode *node = static_cast<SoundNode *>(soundsToTouch.Allocate(128));
  node->count = 0;
  node->children[0] = 0;
  soundsToTouch.root = node;
  UpdateCategory category = {&uideltaMS, this, &soundsToTouch};
  BSTScatterTableBase_ConditionalRemoveImpl_BSISoundCategory(&CategoryFadeMap_at_8, category);
  UpdateCategory sound = {&uideltaMS, this, &soundsToTouch};
  BSTScatterTableBase_ConditionalRemoveImpl_CategoryChangeCrossfade(&CategoryChangeCrossfadeM_at_8, sound);
  const RefreshSoundVolume refresh = {};
  RefreshEach visitor = {&refresh};
  node = soundsToTouch.root;
  if (node && node->count) {
    unsigned remaining = node->count;
    BSGameSound **entry = node->entries;
    SoundNode **child = node->children;
    do {
      if (*child && BSTBTreePolicy_IterateNode_BSGameSound(*child, visitor) != 1)
        goto finishedRefresh; // A stopped visitor skips the last child but still releases the tree.
      (*entry)->SetVolume((*entry)->fCurrentVolume);
      ++entry;
      ++child;
    } while (--remaining);
    if (*child)
      BSTBTreePolicy_IterateNode_BSGameSound(*child, visitor);
  }
finishedRefresh:
  BSTBTreePolicy_dtor_BSGameSound(&soundsToTouch);
}
