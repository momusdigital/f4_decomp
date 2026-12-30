#include "f4_common.h"
#include "AITimer.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>
#include "shared/CombatMember.h"

class BSTSmartPointerIntrusiveRefCount;
class CombatCluster;
class CombatController;
class CombatObject;
class CombatBlackboard;
class HandleManager;

inline void *operator new(size_t, void *where) throw() { return where; }

class BGSLoadGameBuffer {
public:
  char pad0[0x28];
  void LoadDataEndian(void *apData, unsigned auiSize, unsigned auiElementSize);
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &aiFormID);
};

class TESForm {
public:
  virtual ~TESForm();
  char pad[0x18];
  static TESForm *GetFormByNumericID(unsigned aiSearchID);
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  BSPointerHandle(unsigned v) : value(v) {}
  BSPointerHandle(const BSPointerHandle &v) : value(v.value) {}
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *);
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T>
__forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > MakeHandle(T *p) {
  if (p && !(p->refCount & 0x3ff))
    return BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >(BSUntypedPointerHandle_21_5_hNull);
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}

template <class T>
__forceinline void LoadHandle(BGSLoadGameBuffer *buf, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &out) {
  unsigned formID = 0;
  buf->LoadFormID(formID);
  T *form = dynamic_cast<T *>(TESForm::GetFormByNumericID(formID));
  out = MakeHandle<T>(form);
}

extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
class MemoryManager {
public:
  void *Allocate(size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
  static MemoryManager &GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
};

class PathingStreamLoadGame {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *buf);
  virtual ~PathingStreamLoadGame();
  BGSLoadGameBuffer* pad;
};

class BSPathingLOSGridMap {
public:
  BSPathingLOSGridMap();
  virtual ~BSPathingLOSGridMap();
  virtual void LoadGame(PathingStreamLoadGame &stream);
  char pad[0x80 - 8];
  volatile long refCount;
  static void *operator new(size_t size) {
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
  }
};

struct AITimeStamp {
  float t;
  AITimeStamp() throw() : t(-FLT_MAX) {}
};
struct CombatFlags {
  int flags;
  CombatFlags() throw() : flags(0) {}
};
struct BGSWorldLocation {
  float x, y, z;
  unsigned pad;
  TESForm* pCell;
  BGSWorldLocation() throw() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z), pCell(0) {}
};
struct CombatSearchLocation {
  BGSWorldLocation Location;
  ActorHandle hActor;
  float eType;
  AITimeStamp ts;
  float fRadius;
  CombatFlags flags;
  unsigned pad2c;
  CombatSearchLocation() throw() {}
};
struct CombatSearchDoor {
  RefHandle hDoor;
  RefHandle hLinked;
  bool b0;
  bool b1;
  bool b2;
  CombatSearchDoor() throw() : b0(false), b1(false), b2(false) {}
};
class CombatTarget {
public:
  char pad[0xd0];
};
class CombatGroup;

extern bool BSTArray_CombatTarget_BSTArrayHeapAllocator_SetSize(void *self, unsigned aiNewSize);
extern void CombatTarget_LoadGame(CombatTarget *self, BGSLoadGameBuffer *apLoadGameBuffer, CombatGroup *apGroup);
extern bool BSTArray_CombatMember_BSTArrayHeapAllocator_SetSize(void *self, unsigned aiNewSize);
extern void CombatMember_LoadGame(CombatMember *self, BGSLoadGameBuffer *apLoadGameBuffer, CombatGroup *apGroup);
extern bool BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_SetSize(void *self, unsigned aiNewSize);
extern CombatObject *CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer *apLoadGameBuffer);
extern void AITimer_LoadGame(AITimer *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern void AITimeStamp_LoadGame(AITimeStamp *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern void BGSWorldLocation_LoadGame(BGSWorldLocation *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *self, unsigned aiMinNewSize, unsigned aiElemSize);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *self, unsigned aiMinNewSizeInItems, unsigned aiFrontCopyCount, unsigned aiShiftCount, unsigned aiBackCopyCount, unsigned aiElemSize);
extern void CombatFlagsT_int_LoadGame(CombatFlags *self, BGSLoadGameBuffer *apLoadGameBuffer);
extern void CombatBlackboard_LoadGame(CombatBlackboard *self, BGSLoadGameBuffer *apLoadGameBuffer);

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};
class CombatCluster : public CombatObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned count = _InterlockedDecrement(&old->refCount);
        if (count == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

template <class T> __forceinline void ConstructCells(T *p, unsigned n) {
  if (n) {
    unsigned __int64 k = n;
    do {
      new (p) T();
      ++p;
    } while (--k);
  }
}
template <class T> struct Arr : public BSTArrayHeapAllocator, public BSTArrayBase {
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  __forceinline void SetSize(unsigned newSize) {
    if (!newSize) {
      if (data)
        size = 0;
    } else {
      if (newSize != size) {
      if (newSize > capacity) {
        bool ok = !capacity ? BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T))
                            : BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        if (!ok)
          return;
        ConstructCells(&static_cast<T *>(data)[size], newSize - size);
      } else if (newSize >= size) {
        ConstructCells(&static_cast<T *>(data)[size], newSize - size);
      }
      }
    }
    size = newSize;
  }
};

class CombatGroupDetectionListener;
class CombatGroup {
public:
  void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

  unsigned uiGroupID;
  unsigned uiGroupNum;
  Arr<CombatTarget> TargetArray;
  Arr<CombatMember> MemberArray;
  CombatGroupDetectionListener* spDetectionListener;
  Arr<NiPointer<CombatCluster> > ClusterArray;
  AITimer CombatStrengthTimer;
  AITimer UpdateTimer;
  AITimer CombatMusicUpdateTimer;
  AITimer StealthPointUpdateTimer;
  CombatBlackboard *pCombatBlackboard;
  float fMemberTotalHealth;
  float fMemberWeightedDPS;
  float fMemberCombatStrength;
  float fTargetTotalHealth;
  float fTargetWeightedDPS;
  float fTargetCombatStrength;
  unsigned uiSearchCount;
  unsigned pad9c;
  BSPathingLOSGridMap *spPathingLOSGridMap;
  AITimer SearchUpdateTimer;
  AITimer SearchAreaUpdateTimer;
  AITimeStamp fSearchStartedTimeStamp;
  ActorHandle hSearchingMember;
  BGSWorldLocation SearchCenter;
  float fSearchRadius;
  unsigned pad_dc;
  Arr<CombatSearchLocation> SearchLocations;
  Arr<CombatSearchDoor> SearchTeleportDoors;
  unsigned uiInitializedMemberCount;
  unsigned uiFleeingMemberCount;
  unsigned uiNonFleeingMemberCount;
  char cCombatMusicState;
};

// src: PC_PDB_2019 0x14102f4a0
void CombatGroup::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  unsigned uiTargetCount = apLoadGameBuffer->LoadVariableSizedValue();
  BSTArray_CombatTarget_BSTArrayHeapAllocator_SetSize(&TargetArray, uiTargetCount);
  for (unsigned i = 0; i < uiTargetCount; ++i)
    CombatTarget_LoadGame(&TargetArray[i], apLoadGameBuffer, this);

  unsigned uiMemberCount = apLoadGameBuffer->LoadVariableSizedValue();
  BSTArray_CombatMember_BSTArrayHeapAllocator_SetSize(&MemberArray, uiMemberCount);
  for (unsigned i = 0; i < uiMemberCount; ++i)
    CombatMember_LoadGame(&MemberArray[i], apLoadGameBuffer, this);

  unsigned uiClusterCount = apLoadGameBuffer->LoadVariableSizedValue();
  BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_SetSize(&ClusterArray, uiClusterCount);
  for (unsigned i = 0; i < uiClusterCount; ++i)
    ClusterArray[i] = static_cast<CombatCluster *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));

  AITimer_LoadGame(&UpdateTimer, apLoadGameBuffer);
  AITimer_LoadGame(&StealthPointUpdateTimer, apLoadGameBuffer);
  apLoadGameBuffer->LoadDataEndian(&uiSearchCount, 4, 4);
  if (uiSearchCount > 0) {
    LoadHandle<Actor>(apLoadGameBuffer, hSearchingMember);
    AITimer_LoadGame(&SearchUpdateTimer, apLoadGameBuffer);
    AITimer_LoadGame(&SearchAreaUpdateTimer, apLoadGameBuffer);
    AITimeStamp_LoadGame(&fSearchStartedTimeStamp, apLoadGameBuffer);
    BGSWorldLocation_LoadGame(&SearchCenter, apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fSearchRadius, 4, 4);

    unsigned uiLocationCount = apLoadGameBuffer->LoadVariableSizedValue();
    SearchLocations.SetSize(uiLocationCount);
    for (unsigned i = 0; i < uiLocationCount; ++i) {
      CombatSearchLocation &loc = SearchLocations[i];
      LoadHandle<Actor>(apLoadGameBuffer, loc.hActor);
      BGSWorldLocation_LoadGame(&loc.Location, apLoadGameBuffer);
      AITimeStamp_LoadGame(&loc.ts, apLoadGameBuffer);
      apLoadGameBuffer->LoadDataEndian(&loc.eType, 4, 4);
      apLoadGameBuffer->LoadDataEndian(&loc.fRadius, 4, 4);
      CombatFlagsT_int_LoadGame(&loc.flags, apLoadGameBuffer);
    }

    unsigned uiDoorCount = apLoadGameBuffer->LoadVariableSizedValue();
    SearchTeleportDoors.SetSize(uiDoorCount);
    for (unsigned i = 0; i < uiDoorCount; ++i) {
      CombatSearchDoor &door = SearchTeleportDoors[i];
      LoadHandle<TESObjectREFR>(apLoadGameBuffer, door.hDoor);
      LoadHandle<TESObjectREFR>(apLoadGameBuffer, door.hLinked);
      apLoadGameBuffer->LoadDataEndian(&door.b0, 1, 1);
      apLoadGameBuffer->LoadDataEndian(&door.b1, 1, 1);
      apLoadGameBuffer->LoadDataEndian(&door.b2, 1, 1);
    }

    bool bhasPathingLOSGridMap = false;
    apLoadGameBuffer->LoadDataEndian(&bhasPathingLOSGridMap, 1, 1);
    if (bhasPathingLOSGridMap) {
      BSPathingLOSGridMap *map = new BSPathingLOSGridMap;
      BSPathingLOSGridMap *old = spPathingLOSGridMap;
      if (map != old) {
        if (map)
          _InterlockedIncrement(&map->refCount);
        spPathingLOSGridMap = map;
        if (old) {
          unsigned count = _InterlockedDecrement(&old->refCount);
          if (count == 0)
            delete old;
        }
      }
      PathingStreamLoadGame loadGameStream(apLoadGameBuffer);
      spPathingLOSGridMap->LoadGame(loadGameStream);
    }
  }

  AITimer_LoadGame(&CombatStrengthTimer, apLoadGameBuffer);
  apLoadGameBuffer->LoadDataEndian(&fMemberTotalHealth, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&fMemberWeightedDPS, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&fMemberCombatStrength, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&fTargetTotalHealth, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&fTargetWeightedDPS, 4, 4);
  apLoadGameBuffer->LoadDataEndian(&fTargetCombatStrength, 4, 4);
  AITimer_LoadGame(&CombatMusicUpdateTimer, apLoadGameBuffer);
  apLoadGameBuffer->LoadDataEndian(&cCombatMusicState, 1, 1);
  CombatBlackboard_LoadGame(pCombatBlackboard, apLoadGameBuffer);
}
