// Functions of game/ai/combat/CombatManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "shared/HandleManager.h"
#include "shared/BGSSaveLoadScrapBuffer.h"
#include "types/CombatBlackboard.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatThreatMap.h"
#include "types/CombatPositionMap.h"
#include "types/BSIMusicType.h"
#include "types/BGSMusicType.h"

// @f4 0x1410866a0  game/ai/combat/CombatManager.cpp:1341
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS



extern TESForm *TESForm_GetFormByNumericID(unsigned aiSearchID);
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *);
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T>
__forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > MakeHandle(T *p) {
  if (p && !(p->m_uiRefCount & 0x3ff)) {
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > invalid;
    invalid.iBits = BSUntypedPointerHandle_21_5_hNull;
    return invalid;
  }
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}

template <class T>
__forceinline void LoadHandle(BGSLoadGameBuffer *buf, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &out) {
  unsigned formID = 0;
  buf->LoadFormID(formID);
  T *form = dynamic_cast<T *>(TESForm_GetFormByNumericID(formID));
  out = MakeHandle<T>(form);
}

class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  volatile long refCount;
};
class Container {
public:
  ~Container();
  void operator delete(void *mem) {
    MemoryManager::Instance().Deallocate(mem, false);
  }
  volatile long refCount;
};
class IMovementPlayIdleResult {
public:
  virtual ~IMovementPlayIdleResult();
  virtual void OnPlayIdleResult();
  virtual void IncRef();
  virtual int DecRef();
};
template <class T> class PathingPointer {
public:
  static void Release(T *object) {
    if (_InterlockedDecrement(&object->refCount) == 0)
      delete object;
  }
  ~PathingPointer() {
    T *object = ptr;
    if (object)
      Release(object);
  }
  T *ptr;
};
class PathingVirtualPointer {
public:
  static void Release(IMovementPlayIdleResult *object) {
    if (object->DecRef() == 0)
      delete object;
  }
  ~PathingVirtualPointer() {
    if (ptr)
      Release(ptr);
  }
  IMovementPlayIdleResult *ptr;
};
template <class P> struct PathingMapEntry {
  unsigned __int64 key;
  P value;
};

template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  __forceinline ~BSScrapArray() {
    if (data) {
      DestructItems(static_cast<T *>(data), size);
      Deallocate();
      size = 0;
    }
  }
  static __forceinline void DestructItems(T *items, unsigned count) {
    for (unsigned i = 0; i < count; ++i) items[i].~T();
  }
};

class PathingSmartPointerMaps;
class CombatObjectLoadManager;
extern __declspec(thread) PathingSmartPointerMaps *PathingStreamScrapMaps_pInstance;
extern __declspec(thread) CombatObjectLoadManager *CombatObjectSaveLoadManager_pInstance;

class PathingSmartPointerMaps {
public:
  PathingSmartPointerMaps() { PathingStreamScrapMaps_pInstance = this; }
  __forceinline ~PathingSmartPointerMaps() { PathingStreamScrapMaps_pInstance = 0; }
  BSScrapArray<PathingMapEntry<PathingPointer<BSPathingRequest> > > objects;
  BSScrapArray<PathingMapEntry<PathingPointer<Container> > > containers;
  BSScrapArray<PathingMapEntry<PathingVirtualPointer> > requests;
};

extern const char BSTScatterTableKernel_deadbeef_uint64_CombatObjectBase;
struct CombatObjectTable {
  CombatObjectTable()
      : capacity(0), freeCount(0), lastFree(0), sentinel(&BSTScatterTableKernel_deadbeef_uint64_CombatObjectBase),
        entries(0) {}
  unsigned flags, capacity, freeCount, lastFree;
  const void *sentinel;
  void *allocator;
  void *entries;
};
// The table destructor receives the kernel after the map policy.
extern void BSTScatterTableBase_dtor_uint64_CombatObjectBase(CombatObjectTable *self);
struct CombatObjectMap {
  ~CombatObjectMap() { BSTScatterTableBase_dtor_uint64_CombatObjectBase(&table); }
  void *state;
  CombatObjectTable table;
};
class CombatObjectLoadManager {
public:
  CombatObjectLoadManager() { CombatObjectSaveLoadManager_pInstance = this; }
  __forceinline ~CombatObjectLoadManager() { CombatObjectSaveLoadManager_pInstance = 0; }
  CombatObjectMap objects;
};

class CombatGroup {
public:
  unsigned uiGroupID, uiGroupNum;
  char groupData[0x120];
  CombatGroup(unsigned);
  void LoadGame(BGSLoadGameBuffer *);
  void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
};
class CombatGroupArray {
public:
  virtual ~CombatGroupArray();
  CombatGroup **entries;
  unsigned short capacity, size, count, growBy;
  // SetSize receives the array as its first argument and the new capacity as its second.
  void NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetSize(unsigned);
  void SetAt(unsigned index, CombatGroup *group) {
    if (index >= capacity) NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_SetSize(index + growBy);
    if (index >= size) {
      size = static_cast<unsigned short>(index + 1);
      ++count;
    } else if (!entries[index]) ++count;
    entries[index] = group;
  }
};
// Rehash receives the actor map kernel at the start of its storage policy.
extern void BSTScatterTableBase_Rehash_int64(void *);
namespace BSCRC32 {
void GenerateCRC(unsigned &crc, unsigned data, unsigned initial);
}
__forceinline unsigned HashKey(const ActorHandle &key) {
  unsigned crc;
  BSCRC32::GenerateCRC(crc, key.iBits, 0);
  return crc;
}

struct ActorTargetTable {
  struct Entry {
    ActorHandle key;
    __int64 value;
    Entry *next;
    Entry(const ActorHandle &k, __int64 v, Entry *n) {
      key = k;
      value = v;
      next = n;
    }
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline bool Insert(Entry *cells, unsigned h, const ActorHandle &key, const __int64 &value) {
    if (!cells)
      return false;
    unsigned mask = capacity - 1;
    Entry *home = cells + (h & mask);
    if (!home->next) {
      new (home) Entry(key, value, sentinel);
      --freeCount;
      return true;
    }
    Entry *p = home;
    do {
      if (p->key.iBits == key.iBits) {
        p->value = value;
        return true;
      }
      p = p->next;
    } while (p != sentinel);
    Entry *slot = 0;
    unsigned freeEntries = freeCount;
    if (!freeEntries)
      return false;
    do {
      freeIndex = (freeIndex - 1) & mask;
      Entry *entry = cells + freeIndex;
      if (!entry->next)
        slot = entry;
    } while (!slot);
    freeCount = freeEntries - 1;
    Entry *prev = cells + (size_t(HashKey(home->key)) & (capacity - 1));
    if (home == prev) {
      new (slot) Entry(key, value, home->next);
      home->next = slot;
    } else {
      while (prev->next != home)
        prev = prev->next;
      memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
      prev->next = slot;
      new (home) Entry(key, value, sentinel);
    }
    return true;
  }
  __forceinline void SetAt(const ActorHandle &key, const __int64 &value) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, key.iBits, 0);
    unsigned h = crc;
    while (!Insert(entries, h, key, value))
      BSTScatterTableBase_Rehash_int64(this);
  }
};

struct TargetMap {
  void *policy;
  ActorTargetTable table;
};
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern CombatPositionMap *BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
extern const float real_ff7fffff;
extern const char str_empty[];
extern void AITimeStamp_LoadGame(AITimeStamp*, BGSLoadGameBuffer*);
extern void AITimer_LoadGame(AITimer*, BGSLoadGameBuffer*);
struct BSMusicEvent {
  BSIMusicType *type; unsigned event; const char *name;
  BSMusicEvent(BSIMusicType *music, unsigned kind, const char *label) : type(music), event(kind), name(label) {}
};

class CombatManager : public BSTSingletonSDM<CombatManager, BSTSingletonSDMOpStaticBuffer> {
  CombatGroupArray CombatGroups;
  TargetMap *pLocalActorTargetingMap;
  CombatBlackboard *pCombatBlackboard;
  BSReadWriteLock CombatGroupLock, LocalActorLock;
  AITimeStamp fCombatMusicStartedTimeStamp;
  AITimer CombatMusicStopTimer, CombatMusicUpdateTimer;
  unsigned uiCombatantCount, uiNextGroupID;
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
};
extern void CombatThreatMap_LoadGame(CombatThreatMap *self, class BGSLoadGameBuffer * apLoadGameBuffer);
extern void CombatPositionMap_LoadGame(CombatPositionMap *self, class BGSLoadGameBuffer * apLoadGameBuffer);
extern void CombatBlackboard_LoadGame(CombatBlackboard *self, class BGSLoadGameBuffer * apLoadGameBuffer);
extern class BGSMusicType * BGSAudio_QBattleMusic();
extern void BSMusicEvent_ProcessEvent(struct BSMusicEvent const & arEvt);

// src: PC_PDB_2019 0x1410866a0
void CombatManager::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  PathingSmartPointerMaps pathingSmartPointerMaps;
  CombatObjectLoadManager combatObjectLoadManager;
  apLoadGameBuffer->LoadDataEndian(&uiNextGroupID, 4, 4);
  if (unsigned count = apLoadGameBuffer->LoadVariableSizedValue()) {
    CombatGroupArray *groups = &CombatGroups;
    size_t left = count;
    do {
      unsigned igroupNum = 0;
      apLoadGameBuffer->LoadDataEndian(&igroupNum, 4, 4);
      unsigned igroupID = 0;
      apLoadGameBuffer->LoadDataEndian(&igroupID, 4, 4);
      CombatGroup *group = new CombatGroup(0);
      group->uiGroupNum = igroupNum;
      group->uiGroupID = igroupID;
      group->LoadGame(apLoadGameBuffer);
      groups->SetAt(igroupNum, group);
    } while (--left);
  }
  CombatThreatMap_LoadGame(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, apLoadGameBuffer);
  CombatPositionMap_LoadGame(BSTSingletonSDMBase_pinstanceS_CombatPositionMap, apLoadGameBuffer);
  unsigned skip = apLoadGameBuffer->LoadVariableSizedValue();
  unsigned end = apLoadGameBuffer->iBufferPosition + skip;
  if (apLoadGameBuffer->iBufferPosition < end) apLoadGameBuffer->iBufferPosition = end;
  if (unsigned count = apLoadGameBuffer->LoadVariableSizedValue()) {
    size_t left = count;
    do {
      ActorHandle handle;
      LoadHandle(apLoadGameBuffer, handle);
      pLocalActorTargetingMap->table.SetAt(handle, 0);
    } while (--left);
  }
  if (apLoadGameBuffer->GetVersion() >= 24)
    CombatBlackboard_LoadGame(pCombatBlackboard, apLoadGameBuffer);
  AITimeStamp_LoadGame(&fCombatMusicStartedTimeStamp, apLoadGameBuffer);
  AITimer_LoadGame(&CombatMusicStopTimer, apLoadGameBuffer);
  AITimer_LoadGame(&CombatMusicUpdateTimer, apLoadGameBuffer);
  if (fCombatMusicStartedTimeStamp.fTimeStamp != real_ff7fffff) {
    BGSMusicType *music = BGSAudio_QBattleMusic();
    BSIMusicType *type = music;
    BSMusicEvent_ProcessEvent(BSMusicEvent(type, 0, str_empty));
  }
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
