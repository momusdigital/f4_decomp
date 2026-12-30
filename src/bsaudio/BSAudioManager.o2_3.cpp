// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiAVObject.h"
#include "shared/BSISoundOutputModel.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BSGameSound.h"
#include "types/BSSoundInfo.h"
#include "types/BSMultisound.h"
#include "types/BSAudioManagerThread.h"
#include "types/SoundMessageList.h"

// @f4 0x141acdbd0  bsaudio/BSAudioManager.cpp:1173
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

struct AudioAllocation {
  static void operator delete(void *memory) {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};
class SoundMessageStack : public AudioAllocation {
public:
  ~SoundMessageStack();
};
struct SoundInfoPool : AudioAllocation {};
extern void SoundMessageList_dtor(SoundMessageList *);
extern void FreeSoundInfoStack_dtor(SoundInfoPool *);
extern SoundInfoPool *pFreeSoundInfos;
extern void BSFixedString_dtor(BSFixedString *);

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  unsigned capacity;
  union {
    void *data;
    char localData[8];
  };
};
struct PlaybackGroup : AudioAllocation,
                       BSTSmallArrayHeapAllocatorCore,
                       BSTArrayBase {
  ~PlaybackGroup() {
    if ((capacity & 0x80000000) ? localData : data) {
      Deallocate();
      size = 0;
    }
  }
};
struct PlaybackGroups : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  struct IteratorBase {};
  struct Iterator : IteratorBase {
    PlaybackGroup **cursor;
    explicit Iterator(PlaybackGroup **p) : cursor(p) {}
    PlaybackGroup *&operator*() const { return *cursor; }
    bool operator!=(const Iterator &other) const {
      return cursor != other.cursor;
    }
    void operator++() { ++cursor; }
  };
  Iterator begin() {
    return Iterator(empty() ? 0 : static_cast<PlaybackGroup **>(data));
  }
  Iterator end() {
    return Iterator(empty() ? 0 : static_cast<PlaybackGroup **>(data) + size);
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  ~PlaybackGroups() { Clear(); }
};
struct SyncedPlaybackManager {
  PlaybackGroups groups;
};
struct CachedSoundNode {
  CachedSoundNode *next, *prev;
  void *sound;
};
struct CachedSoundListType {
  CachedSoundNode *head;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class Storage, class Hash, class Allocator,
          unsigned Minimum>
struct BSTScatterTableTraits {};
template <class Traits> class BSTScatterTableBase {
protected:
  ~BSTScatterTableBase();
  char tableState[40];
};
template <class K, class V> struct AudioMap {
  typedef BSTScatterTableDefaultKVStorage Storage;
  typedef BSTScatterTableEntry<K, V, Storage> Entry;
  typedef BSTScatterTableTraits<K, V, Storage,
                                BSTScatterTableDefaultHashPolicy<K>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  void *allocatorState;
  struct Table : BSTScatterTableBase<Traits> {
  } table;
};
class BSAudioManager {
protected:
  ~BSAudioManager() throw();
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;
  AudioMap<unsigned, BSGameSound *> SoundMap;
  AudioMap<unsigned, BSSoundInfo *> SoundStateMap;
  AudioMap<unsigned, NiPointer<NiAVObject>> MovingRefrMap;
  AudioMap<const NiAVObject *, const BSISoundOutputModel *> OutputOverrideMap;
  AudioMap<const BSISoundOutputModel *, float> OPMFrequencyOverrideMap;
  AudioMap<unsigned, BSMultisound *> MultisoundMap;
  AudioMap<const NiAVObject *, NiPoint3> LocationOverrideMap;
  SyncedPlaybackManager SyncManager;
  CachedSoundListType CachedSoundList;
  unsigned uiCurrentCacheSize, uiAudioThreadID;
  BSAudioManagerThread* pUpdateThread;
  unsigned uiAudioThreadSleepTime, uiAudioHWThread;
  struct {
    char settings[24];
    BSFixedString device, output;
  } InitSettings;
};

// src: PC_PDB_2019 0x141acdbd0
BSAudioManager::~BSAudioManager() throw() {
  if (SoundInfoPool *owner = pFreeSoundInfos) {
    FreeSoundInfoStack_dtor(owner);
    AudioAllocation::operator delete(owner);
  }
  for (unsigned i = 0; i < 2; ++i) {
    if (SoundMessageList *messages = pMessages[i]) {
      SoundMessageList_dtor(messages);
      AudioAllocation::operator delete(messages);
    }
  }
  delete pFreeMessages;
  delete pGarbageMessages;
  BSFixedString_dtor(&InitSettings.output);
  BSFixedString_dtor(&InitSettings.device);

  if (CachedSoundList.head) {
    CachedSoundNode *node = CachedSoundList.head->next;
    while (node != CachedSoundList.head) {
      CachedSoundNode *next = node->next;
      MemoryManager::Instance().Deallocate(node, false);
      node = next;
    }
    CachedSoundList.head->prev = CachedSoundList.head;
    CachedSoundList.head->next = CachedSoundList.head;
    if (CachedSoundNode *sentinel = CachedSoundList.head) {
      MemoryManager::Instance().Deallocate(sentinel, false);
      CachedSoundList.head = 0;
    }
  }

  PlaybackGroups &groups = SyncManager.groups;
  for (PlaybackGroup *group : groups)
    delete group;
  groups.Clear();
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
