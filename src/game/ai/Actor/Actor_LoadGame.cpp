#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSTSmallArray_SpellItem_1.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "ActorState.h"
#include "MagicTarget.h"
#include "ActorValueStorage.h"
#include "Modifiers.h"
#include <intrin.h>
#include <new>
#include "AIProcess.h"
#include "shared/ProcessLists.h"
#include "types/TESObjectCELL.h"
#include "types/CombatGroup.h"
#include "types/BipedAnim.h"
#include "types/ActorMover.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSKeyword.h"
#include "types/TESPackage.h"
#include "types/TESFaction.h"
#include "types/CastPowerItem.h"
#include "enums/PROCESS_TYPE.h"

class TESNPC;
class MovementControllerNPC;
class BGSEncounterZone;
class BGSLoadGameBuffer;
class BGSLoadFormBuffer;
class Actor;

// Forms the load casts to (RTTI only).
class MagicItem : public TESForm {
public:
  virtual ~MagicItem();
};
class SpellItem : public MagicItem {
public:
  virtual ~SpellItem();
};

extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *self, void *apData, unsigned int auiSize,
                          unsigned int auiElementSize);
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *self, unsigned int &aiFormID);
extern TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);
class BGSLoadGameBuffer {
public:
  template <class T> void LoadForm(T *&rpForm) {
    unsigned int uiID = 0;
    BGSLoadGameBuffer_LoadFormID(this, uiID);
    rpForm = dynamic_cast<T *>(TESForm_GetFormByNumericID(uiID));
  }
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

// The three kinds of reference the pathing maps hold while a load runs.
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  volatile long refCount;
};
class BSPathingSolution {
public:
  ~BSPathingSolution();
  void operator delete(void *mem) { MemoryManager::Instance().Deallocate(mem, false); }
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

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  __forceinline ~BSScrapArray() {
    if (data) {
      DestructItems(static_cast<T *>(data), size);
      Deallocate();
      size = 0;
    }
  }
  static __forceinline void DestructItems(T *items, unsigned count) {
    for (unsigned i = 0; i < count; ++i)
      items[i].~T();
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
  BSScrapArray<PathingMapEntry<PathingPointer<BSPathingRequest>>> objects;
  BSScrapArray<PathingMapEntry<PathingPointer<BSPathingSolution>>> containers;
  BSScrapArray<PathingMapEntry<PathingVirtualPointer>> requests;
};

extern const char BSTScatterTableKernel_deadbeef_uint64_CombatObjectBase;
struct CombatObjectTable {
  CombatObjectTable()
      : capacity(0), freeCount(0), lastFree(0), sentinel(&BSTScatterTableKernel_deadbeef_uint64_CombatObjectBase), entries(0) {}
  unsigned flags, capacity, freeCount, lastFree;
  const void *sentinel;
  void *allocator;
  void *entries;
};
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

class SaveLoadMagicCasterVisitor {
public:
  SaveLoadMagicCasterVisitor(Actor *actor, unsigned char count)
      : pCastersOwner(actor), ucActiveCasters(count) {}
  virtual ~SaveLoadMagicCasterVisitor() {}
  virtual bool Visit(int index) = 0;
  Actor *pCastersOwner;
  unsigned char ucActiveCasters;
};
class LoadGameMagicCasterVisitor : public SaveLoadMagicCasterVisitor {
public:
  LoadGameMagicCasterVisitor(Actor *actor, BGSLoadFormBuffer *buffer, unsigned char count)
      : SaveLoadMagicCasterVisitor(actor, count), pBuffer(buffer) {}
  BGSLoadFormBuffer *pBuffer;
  virtual bool Visit(int index);
};

typedef BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> SmallArrayFunctor;
// The top capacity bit selects the inline spell slot in ExtendedBuffer.
struct SpellStorage {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    SpellItem **heap;
    SpellItem *stored[1];
  };
};
struct AddedSpellArray : BSTSmallArray<SpellItem *, 1> {
  SpellStorage &Storage() { return *reinterpret_cast<SpellStorage *>(ExtendedBuffer); }
  SpellItem **QBuffer() { return Storage().local ? Storage().stored : Storage().heap; }
  void ReserveAdditional(unsigned additional) {
    unsigned newSize = size + additional;
    if (newSize > Storage().capacity)
      SetAllocSize(SmallArrayFunctor(this), Storage().capacity, newSize, sizeof(SpellItem *));
  }
  void Add(SpellItem *const &item) {
    unsigned index =
        AddUninitialized(SmallArrayFunctor(this), Storage().capacity, sizeof(SpellItem *));
    if (index != 0xffffffff)
      new (&QBuffer()[index]) SpellItem *(item);
  }
};

class TESRace {
public:
  char pad[0x1a0];
  unsigned flags;
  bool Flies() const { return ((flags >> 7) & 1) != 0; }
};
class TESNPC {
public:
  char pad[0x1b8];
  TESRace *pFormRace;
};
class BGSEncounterZone {
public:
  char pad[0x38];
  unsigned detachTime;
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPointer;
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  volatile long refCount;
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;

// The process level travels as a four-byte integer. The handle call takes the address of its bits.
extern bool Actor_ChangeProcessLevel_PROCESS_TYPE(Actor *self, int aeProcessLevel);
extern void TESObjectREFR_LoadGame(TESObjectREFR *self, BGSLoadFormBuffer *apLoadGameBuffer);
extern void AIProcess_LoadGame(AIProcess *self, Actor &arActor, BGSLoadFormBuffer *apLoadGameBuffer);
extern float ProcessLists_GetSystemTimeClock(ProcessLists *self);
extern int Actor_GetDesiredProcessLevel(Actor const *self);
extern unsigned int TESObjectCELL_GetDetachTime(TESObjectCELL *self);
extern BGSEncounterZone *TESObjectREFR_GetEncounterZone(TESObjectREFR const *self);
extern void Actor_SetLastSeenTime(Actor *self, unsigned int auiForcedTime);
extern NiPoint3 const &TESNPC_QDefaultMorphWeight();
extern NiPoint3 const &TESNPC_GetWeight(TESNPC const *self, TESObjectREFR const &arRef,
                                     NiPoint3 &arkWeight);
extern void BipedAnim_RemoveAllParts(BipedAnim *self);
extern bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer *self, unsigned int *arhHandle);
extern void ActorState_LoadGame(ActorState *self, BGSLoadFormBuffer *apLoadGameBuffer);
extern void Modifiers_LoadGame(Modifiers *self, BGSLoadFormBuffer *apLoadGameBuffer);
extern void ActorValueStorage_LoadGame(ActorValueStorage *self, BGSLoadFormBuffer *apLoadGameBuffer);
extern void MovementControllerNPC_LoadGame(MovementControllerNPC *self, BGSLoadFormBuffer &arStream);
extern void MovementControllerNPC_SetFlying(MovementControllerNPC *self, bool abFlying);
extern void Actor_LoadCastPowers(Actor *self, BGSLoadFormBuffer *apLoadGameBuffer);

class CombatController {
public:
  CombatController(Actor *apActor, CombatGroup *apGroup);
  void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
  void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  char data[0x190];
};
class Perks {
public:
  Perks() : pPerkRankA(0), pPermanentPerksA(0), pTemporaryPerksA(0) {}
  void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
  void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  void *pPerkRankA;
  void *pPermanentPerksA;
  void *pTemporaryPerksA;
};

struct ActorLoadState : ActorState {
  unsigned GetLifeState() const { return nLifeState; }
  void SetLifeState(unsigned state) { nLifeState = state; }
  bool IsFlying() const { return nFlyState != 0 && nFlyState != 5; }
};
// The load override and its primary virtual calls require the extended actor table.
class Actor : public TESObjectREFR, public MagicTarget, public ActorLoadState {
public:
  virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
  // Slots 74 through 276 follow the inherited form methods.
  virtual void unresolved_vfunc_74();
  virtual void unresolved_vfunc_75();
  virtual void unresolved_vfunc_76();
  virtual void unresolved_vfunc_77();
  virtual void unresolved_vfunc_78();
  virtual void unresolved_vfunc_79();
  virtual void Set3DUpdateFlag(bool b);
  virtual void unresolved_vfunc_81();
  virtual void unresolved_vfunc_82();
  virtual void unresolved_vfunc_83();
  virtual void unresolved_vfunc_84();
  virtual void unresolved_vfunc_85();
  virtual void unresolved_vfunc_86();
  virtual void unresolved_vfunc_87();
  virtual void unresolved_vfunc_88();
  virtual void unresolved_vfunc_89();
  virtual void unresolved_vfunc_90();
  virtual void unresolved_vfunc_91();
  virtual void *GetCurrentScene();
  virtual void unresolved_vfunc_93();
  virtual void unresolved_vfunc_94();
  virtual void unresolved_vfunc_95();
  virtual void unresolved_vfunc_96();
  virtual void unresolved_vfunc_97();
  virtual void unresolved_vfunc_98();
  virtual void unresolved_vfunc_99();
  virtual void unresolved_vfunc_100();
  virtual void unresolved_vfunc_101();
  virtual void unresolved_vfunc_102();
  virtual void unresolved_vfunc_103();
  virtual void unresolved_vfunc_104();
  virtual void unresolved_vfunc_105();
  virtual void unresolved_vfunc_106();
  virtual void unresolved_vfunc_107();
  virtual void unresolved_vfunc_108();
  virtual void unresolved_vfunc_109();
  virtual void unresolved_vfunc_110();
  virtual void unresolved_vfunc_111();
  virtual void unresolved_vfunc_112();
  virtual void unresolved_vfunc_113();
  virtual void unresolved_vfunc_114();
  virtual void unresolved_vfunc_115();
  virtual void unresolved_vfunc_116();
  virtual void unresolved_vfunc_117();
  virtual void unresolved_vfunc_118();
  virtual void unresolved_vfunc_119();
  virtual void unresolved_vfunc_120();
  virtual void unresolved_vfunc_121();
  virtual void unresolved_vfunc_122();
  virtual void unresolved_vfunc_123();
  virtual void unresolved_vfunc_124();
  virtual void unresolved_vfunc_125();
  virtual void unresolved_vfunc_126();
  virtual void unresolved_vfunc_127();
  virtual void unresolved_vfunc_128();
  virtual void unresolved_vfunc_129();
  virtual void unresolved_vfunc_130();
  virtual void unresolved_vfunc_131();
  virtual void unresolved_vfunc_132();
  virtual void unresolved_vfunc_133();
  virtual void unresolved_vfunc_134();
  virtual void unresolved_vfunc_135();
  virtual void unresolved_vfunc_136();
  virtual void unresolved_vfunc_137();
  virtual void unresolved_vfunc_138();
  virtual void unresolved_vfunc_139();
  virtual void unresolved_vfunc_140();
  virtual void unresolved_vfunc_141();
  virtual void unresolved_vfunc_142();
  virtual void unresolved_vfunc_143();
  virtual void unresolved_vfunc_144();
  virtual void unresolved_vfunc_145();
  virtual void unresolved_vfunc_146();
  virtual void unresolved_vfunc_147();
  virtual void unresolved_vfunc_148();
  virtual void unresolved_vfunc_149();
  virtual void unresolved_vfunc_150();
  virtual void unresolved_vfunc_151();
  virtual void unresolved_vfunc_152();
  virtual void unresolved_vfunc_153();
  virtual void unresolved_vfunc_154();
  virtual void unresolved_vfunc_155();
  virtual void unresolved_vfunc_156();
  virtual void unresolved_vfunc_157();
  virtual void unresolved_vfunc_158();
  virtual void unresolved_vfunc_159();
  virtual void unresolved_vfunc_160();
  virtual BipedPointer &GetBiped(bool firstPerson);
  virtual void unresolved_vfunc_162();
  virtual void unresolved_vfunc_163();
  virtual void unresolved_vfunc_164();
  virtual void unresolved_vfunc_165();
  virtual void unresolved_vfunc_166();
  virtual void unresolved_vfunc_167();
  virtual void unresolved_vfunc_168();
  virtual void unresolved_vfunc_169();
  virtual void unresolved_vfunc_170();
  virtual void unresolved_vfunc_171();
  virtual void unresolved_vfunc_172();
  virtual void unresolved_vfunc_173();
  virtual void unresolved_vfunc_174();
  virtual void unresolved_vfunc_175();
  virtual void unresolved_vfunc_176();
  virtual void unresolved_vfunc_177();
  virtual void unresolved_vfunc_178();
  virtual void unresolved_vfunc_179();
  virtual void unresolved_vfunc_180();
  virtual void unresolved_vfunc_181();
  virtual void unresolved_vfunc_182();
  virtual void unresolved_vfunc_183();
  virtual void unresolved_vfunc_184();
  virtual void unresolved_vfunc_185();
  virtual void unresolved_vfunc_186();
  virtual void unresolved_vfunc_187();
  virtual void unresolved_vfunc_188();
  virtual void unresolved_vfunc_189();
  virtual void unresolved_vfunc_190();
  virtual void unresolved_vfunc_191();
  virtual bool IsDead(bool notEssential);
  virtual void unresolved_vfunc_193();
  virtual void unresolved_vfunc_194();
  virtual void unresolved_vfunc_195();
  virtual void unresolved_vfunc_196();
  virtual void unresolved_vfunc_197();
  virtual void unresolved_vfunc_198();
  virtual void unresolved_vfunc_199();
  virtual void unresolved_vfunc_200();
  virtual void unresolved_vfunc_201();
  virtual void unresolved_vfunc_202();
  virtual void unresolved_vfunc_203();
  virtual void unresolved_vfunc_204();
  virtual void unresolved_vfunc_205();
  virtual void unresolved_vfunc_206();
  virtual void unresolved_vfunc_207();
  virtual void unresolved_vfunc_208();
  virtual void unresolved_vfunc_209();
  virtual void unresolved_vfunc_210();
  virtual void unresolved_vfunc_211();
  virtual void unresolved_vfunc_212();
  virtual void unresolved_vfunc_213();
  virtual void unresolved_vfunc_214();
  virtual void unresolved_vfunc_215();
  virtual void unresolved_vfunc_216();
  virtual void unresolved_vfunc_217();
  virtual void unresolved_vfunc_218();
  virtual void unresolved_vfunc_219();
  virtual void unresolved_vfunc_220();
  virtual void unresolved_vfunc_221();
  virtual void unresolved_vfunc_222();
  virtual void unresolved_vfunc_223();
  virtual void unresolved_vfunc_224();
  virtual void unresolved_vfunc_225();
  virtual void unresolved_vfunc_226();
  virtual void unresolved_vfunc_227();
  virtual void unresolved_vfunc_228();
  virtual void unresolved_vfunc_229();
  virtual void unresolved_vfunc_230();
  virtual void unresolved_vfunc_231();
  virtual void unresolved_vfunc_232();
  virtual void unresolved_vfunc_233();
  virtual void unresolved_vfunc_234();
  virtual void unresolved_vfunc_235();
  virtual void unresolved_vfunc_236();
  virtual void unresolved_vfunc_237();
  virtual void unresolved_vfunc_238();
  virtual void unresolved_vfunc_239();
  virtual void unresolved_vfunc_240();
  virtual void unresolved_vfunc_241();
  virtual void unresolved_vfunc_242();
  virtual void unresolved_vfunc_243();
  virtual void unresolved_vfunc_244();
  virtual void unresolved_vfunc_245();
  virtual void unresolved_vfunc_246();
  virtual void unresolved_vfunc_247();
  virtual void unresolved_vfunc_248();
  virtual void unresolved_vfunc_249();
  virtual void unresolved_vfunc_250();
  virtual void unresolved_vfunc_251();
  virtual void unresolved_vfunc_252();
  virtual void unresolved_vfunc_253();
  virtual void unresolved_vfunc_254();
  virtual void unresolved_vfunc_255();
  virtual void unresolved_vfunc_256();
  virtual void unresolved_vfunc_257();
  virtual void unresolved_vfunc_258();
  virtual void unresolved_vfunc_259();
  virtual void unresolved_vfunc_260();
  virtual void unresolved_vfunc_261();
  virtual void unresolved_vfunc_262();
  virtual void unresolved_vfunc_263();
  virtual void unresolved_vfunc_264();
  virtual void unresolved_vfunc_265();
  virtual void unresolved_vfunc_266();
  virtual void unresolved_vfunc_267();
  virtual void unresolved_vfunc_268();
  virtual void unresolved_vfunc_269();
  virtual void unresolved_vfunc_270();
  virtual void unresolved_vfunc_271();
  virtual void unresolved_vfunc_272();
  virtual void unresolved_vfunc_273();
  virtual void unresolved_vfunc_274();
  virtual void unresolved_vfunc_275();
  virtual void CreateMovementController();
  char pad138[0x2d0 - 0x138];
  unsigned m_uFlags;
  float fUpdateTargetTimer;
  char pad2d8[0x300 - 0x2d8];
  AIProcess *pCurrentProcess;
  ActorMover *pActorMover;
  BGSKeyword *pSpeakingAnimArchType;
  BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;
  TESPackage* pInitialPackage;
  CombatController *pCombatController;
  TESFaction* pVendorFaction;
  ActorValueStorage AVStorage;
  BGSDialogueBranch *pExclusiveBranch;
  ACTOR_CRITICAL_STAGE eCriticalStage;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hDialogueItemTarget;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hCurrentCombatTarget;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hMyKiller;
  float fCheckMyDeadBodyTimer;
  float fVoiceTimer;
  float fVoiceLengthTotal;
  float fUnderWaterTimer;
  int iThiefCrimeStamp;
  int iActionValue;
  float fTimeronAction;
  float fCalculateVendorFactionTimer;
  unsigned iIntimidateBribeDayStamp;
  float fEquippedWeight;
  AddedSpellArray AddedSpellsA;
  void *pMagicCastersA[4];
  MagicItem *pSelectedSpell[4];
  CastPowerItem* pCastPowerItems;
  TESForm *pSelectedPower;
  TESRace *pRace;
  Perks *pPerks;
  BipedPointer spBiped;
  char locks[0xc];
  unsigned uiFlags;
  unsigned uiMoreFlags;
  Modifiers HealthModifiers;
  Modifiers ActionPointsModifiers;
  Modifiers StaminaModifiers;
  Modifiers RadsModifiers;
  float fLastUpdate;
  unsigned iLastSeenTime;
  float fArmorRating;
  float fArmorBaseFactorSum;
  unsigned nVisFlags : 4;
  bool bRaceSwitchPending : 1;
  char cSoundCallBackSet;

  void ForEachMagicCaster(SaveLoadMagicCasterVisitor &visitor) {
    bool keepGoing = true;
    for (int i = 0; i < 4 && keepGoing; ++i)
      keepGoing = visitor.Visit(i);
  }
  bool InScene() const { return ((m_uFlags >> 3) & 1) != 0; }
  unsigned GetDetachTime() const {
    unsigned t = 0xffffffff;
    if (pParentCell) {
      t = TESObjectCELL_GetDetachTime(pParentCell);
    } else {
      BGSEncounterZone *zone = TESObjectREFR_GetEncounterZone(this);
      if (zone)
        t = zone->detachTime;
    }
    return t;
  }
  void ClearMovementController() {
    MovementControllerNPC *old = spMovementController.pPtr;
    spMovementController.pPtr = 0;
    if (old && _InterlockedDecrement(&old->refCount) == 0)
      delete old;
  }
};

// src: PC_PDB_2019 0x140d9f8b0
void Actor::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
  PathingSmartPointerMaps pathingSmartPointerMaps;
  CombatObjectLoadManager combatObjectLoadManager;

  pRace = reinterpret_cast<TESNPC *>(data.pObjectReference)->pFormRace;
  unsigned lifeState = GetLifeState();
  int eprocessLevel = PROCESS_TYPE_NONE;
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eprocessLevel, 4, 4);
  Actor_ChangeProcessLevel_PROCESS_TYPE(this, eprocessLevel);
  unsigned uflags = 0;
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uflags, 4, 4);
  m_uFlags = uflags;
  TESObjectREFR_LoadGame(this, apLoadGameBuffer);
  if (pCurrentProcess)
    AIProcess_LoadGame(pCurrentProcess, *this, apLoadGameBuffer);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &cSoundCallBackSet, 1, 1);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fUpdateTargetTimer, 4, 4);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fVoiceTimer, 4, 4);
  SetLifeState(lifeState);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fLastUpdate, 4, 4);
  fLastUpdate = ProcessLists_GetSystemTimeClock(BSTSingletonSDMBase_pinstanceS_ProcessLists) - fLastUpdate;
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fCheckMyDeadBodyTimer, 4, 4);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iActionValue, 4, 4);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fTimeronAction, 4, 4);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eCriticalStage, 4, 4);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iThiefCrimeStamp, 4, 4);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iLastSeenTime, 4, 4);
  if (iLastSeenTime == 0 && eprocessLevel == PROCESS_TYPE_MIDDLE_HIGH && Actor_GetDesiredProcessLevel(this) > 1)
    Actor_SetLastSeenTime(this, GetDetachTime());

  TESNPC *npc = reinterpret_cast<TESNPC *>(data.pObjectReference);
  NiPoint3 knewWeight = TESNPC_QDefaultMorphWeight();
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &knewWeight, 12, 4);
  NiPoint3 koldWeight = TESNPC_QDefaultMorphWeight();
  TESNPC_GetWeight(npc, *this, koldWeight);
  if (koldWeight != knewWeight) {
    BipedPointer &biped = GetBiped(false);
    if (biped.pPtr)
      BipedAnim_RemoveAllParts(biped.pPtr);
    BipedPointer &biped1st = GetBiped(true);
    if (biped1st.pPtr)
      BipedAnim_RemoveAllParts(biped1st.pPtr);
  }
  BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hMyKiller.iBits);
  ActorState_LoadGame(this, apLoadGameBuffer);

  unsigned char ucMagicCasters = 0;
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ucMagicCasters, 1, 1);
  LoadGameMagicCasterVisitor visitor(this, apLoadGameBuffer, 0);
  visitor.ucActiveCasters = ucMagicCasters;
  ForEachMagicCaster(visitor);

  for (unsigned i = 0; i < 4; ++i)
    apLoadGameBuffer->LoadForm(pSelectedSpell[i]);
  unsigned powerID = 0;
  BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, powerID);
  pSelectedPower = TESForm_GetFormByNumericID(powerID);
  Modifiers_LoadGame(&HealthModifiers, apLoadGameBuffer);
  Modifiers_LoadGame(&ActionPointsModifiers, apLoadGameBuffer);
  Modifiers_LoadGame(&StaminaModifiers, apLoadGameBuffer);
  Modifiers_LoadGame(&RadsModifiers, apLoadGameBuffer);
  ActorValueStorage_LoadGame(&AVStorage, apLoadGameBuffer);

  unsigned iaddedSpellCount = 0;
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iaddedSpellCount, 4, 4);
  AddedSpellsA.ReserveAdditional(iaddedSpellCount);
  for (unsigned i = 0; i < iaddedSpellCount; ++i) {
    SpellItem *spell;
    apLoadGameBuffer->LoadForm(spell);
    if (spell)
      AddedSpellsA.Add(spell);
  }

  if (!IsDead(false) && eCriticalStage != 0)
    eCriticalStage = ACS_NONE;

  bool bhasMovementControllerSaved = false;
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bhasMovementControllerSaved, 1, 1);
  if (bhasMovementControllerSaved) {
    if (!spMovementController.pPtr)
      CreateMovementController();
    MovementControllerNPC_LoadGame(spMovementController.pPtr, *apLoadGameBuffer);
    if (pRace->Flies())
      MovementControllerNPC_SetFlying(spMovementController.pPtr, IsFlying());
  } else if (spMovementController.pPtr && pRace->Flies()) {
    ClearMovementController();
    CreateMovementController();
    MovementControllerNPC_SetFlying(spMovementController.pPtr, IsFlying());
  }
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiFlags, 4, 4);
  bool bcombat = false;
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bcombat, 1, 1);
  if (bcombat) {
    pCombatController = new CombatController(0, 0);
    pCombatController->LoadGame(apLoadGameBuffer);
  }
  Actor_LoadCastPowers(this, apLoadGameBuffer);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iIntimidateBribeDayStamp, 4, 4);
  if (InScene() && !GetCurrentScene())
    m_uFlags &= ~8u;
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fUnderWaterTimer, 4, 4);
  apLoadGameBuffer->LoadForm(pExclusiveBranch);
  bool btemp;
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &btemp, 1, 1);
  bRaceSwitchPending = btemp;
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiMoreFlags, 4, 4);
  bool bhasPerks = false;
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bhasPerks, 1, 1);
  if (bhasPerks) {
    pPerks = new Perks;
    pPerks->LoadGame(apLoadGameBuffer);
  }
  apLoadGameBuffer->LoadForm(pSpeakingAnimArchType);
  Set3DUpdateFlag(true);
}
