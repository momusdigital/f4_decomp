// src/f4staging/f4blk_140d90000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140d9e6b0
#pragma push_macro("VSLOT")
namespace f4m_140d9e6b0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

#define VSLOT(n) virtual void VirtualSlot##n();

class NiNode;

class NiExtraData
{
public:
    uint8_t pad00[0x18];
    uint32_t uiValue;   // 18 (stand-in: the limb's part index)
};

class NiObjectNET
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3)
    virtual NiNode* IsNode();   // +0x20

    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET
{
};

template <class T>
class NiTObjectArray
{
public:
    VSLOT(0)
    T* m_pBase;              // 08
    uint16_t m_usMaxSize;    // 10
    uint16_t m_usSize;       // 12
    uint16_t m_usESize;      // 14
    uint16_t m_usGrowBy;     // 16

    uint16_t GetSize() const { return m_usSize; }
    T& GetAt(uint32_t uiIndex) { return m_pBase[uiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t pad008[0x120 - 0x8];
    NiTObjectArray<NiAVObject*> m_kChildren;   // 120
};

class hknpBSWorld
{
public:
    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    static bool Activate(NiAVObject* apObject, bool abActivate, bool abRecurse, bool abForce);

    uint8_t pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class TES
{
public:
    TESObjectCELL* GetCurrentCell();
};

extern TES* DAT_145aa4288;   // TES singleton

class ExtraDataList;

// stand-in: one dismembered limb record
struct DismemberedLimb_140d9e6b0
{
    uint8_t pad00[0x24];
    uint8_t ucPart;   // 24
};

// stand-in for the dismembered-limbs extra data
class ExtraDismemberedLimbs : public BSExtraData
{
public:
    uint8_t pad18[0x8];
    BSTArray<DismemberedLimb_140d9e6b0*> kLimbs;   // 20
};

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* apList);

class Actor;

class BGSDismembermentManager
{
public:
    void AddDismembermentVelocityToLimb(const Actor& arActor, NiAVObject& arLimb);
};

extern BGSDismembermentManager* DAT_1458d4bd0;   // pinstanceS
extern BSFixedString DAT_1458e2a00;

class Actor
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    virtual NiAVObject* Get3D() const;   // +0x460

    void UpdateDismemberedLimbVel();

    uint8_t pad008[0xb8 - 0x8];
    TESObjectCELL* pParentCell;     // B8
    uint8_t pad0c0[0x100 - 0xc0];
    ExtraDataList* pExtraList;      // 100
};

// src: PC_PDB_2019 0x140d9e6b0
void Actor::UpdateDismemberedLimbVel()
{
    ExtraDismemberedLimbs* pLimbsExtra = static_cast<ExtraDismemberedLimbs*>(GetDismemberedLimbsExtraData(pExtraList));
    if (!pLimbsExtra || !Get3D())
        return;
    NiNode* pRoot = Get3D()->IsNode();
    uint32_t uiCount = pLimbsExtra->kLimbs.GetSize();
    if (!pRoot)
        return;
    bhkWorld* pWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
    if (uiCount && DAT_145aa4288 && DAT_145aa4288->GetCurrentCell())
        bhkWorld::Activate(pRoot, true, true, false);
    for (uint32_t i = 0; i < uiCount; ++i)
    {
        DismemberedLimb_140d9e6b0* pLimb = pLimbsExtra->kLimbs[i];
        NiAVObject* pLimbNode = 0;
        for (uint32_t j = 0; j < pRoot->m_kChildren.GetSize() && !pLimbNode; ++j)
        {
            NiAVObject* pChild = pRoot->m_kChildren.GetAt(j);
            if (pChild)
            {
                NiExtraData* pData = pChild->GetExtraData(DAT_1458e2a00);
                if (pData && pData->uiValue == pLimb->ucPart)
                    pLimbNode = pChild;
            }
        }
        if (pLimbNode)
            DAT_1458d4bd0->AddDismembermentVelocityToLimb(*this, *pLimbNode);
    }
}
}   // namespace f4m_140d9e6b0
#pragma pop_macro("VSLOT")

// @f4 0x140d9efb0
namespace f4m_140d9efb0 {
class TESForm;
class TESNPC;
class TESObjectREFR;
class AIProcess;
class ProcessLists;
class MovementControllerNPC;
class CombatController;
class Perks;
class BGSSaveFormBuffer;
class Actor;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
  NiPoint3 &operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};

class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void FUN_140d09eb0(BGSSaveGameBuffer *self, void const *apData,
                          unsigned int auiSize, unsigned int auiElementSize,
                          unsigned int aiUnusuedMetaDataArg);
extern void FUN_140d09aa0(BGSSaveGameBuffer *self, class TESForm const *apForm,
                          unsigned int aiUnusuedMetaDataArg);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *buffer;
  unsigned int size, bufferPosition;

  template <class T> void Write(T value) {
    unsigned end = bufferPosition + sizeof(T);
    if (end > size)
      FUN_140d0a110(this, end);
    *reinterpret_cast<T *>(buffer + bufferPosition) = value;
    bufferPosition = end;
  }
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      Write(*source);
    } else {
      FUN_140d09eb0(this, source, bytes, sizeof(T), flags);
    }
  }
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class MemoryManager {
public:
  void Deallocate(void *apMem, bool abAlignmentRequired);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

// The three kinds of reference the pathing maps hold while a save runs.
class PathingRefObject {
public:
  virtual ~PathingRefObject();
  volatile long refCount;
};
class Container14249c4f0 {
public:
  ~Container14249c4f0();
  void operator delete(void *mem) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(mem, false);
  }
  volatile long refCount;
};
class PathingVirtualRef {
public:
  virtual ~PathingVirtualRef();
  virtual void Unk1();
  virtual void IncRef();
  virtual int DecRef();
};
template <class T> class BSTSmartPointer {
public:
  static void Release(T *object) {
    if (_InterlockedDecrement(&object->refCount) == 0)
      delete object;
  }
  ~BSTSmartPointer() {
    T *object = ptr;
    if (object)
      Release(object);
  }
  T *ptr;
};
class PathingVirtualPointer {
public:
  static void Release(PathingVirtualRef *object) {
    if (object->DecRef() == 0)
      delete object;
  }
  ~PathingVirtualPointer() {
    if (ptr)
      Release(ptr);
  }
  PathingVirtualRef *ptr;
};
template <class P> struct PathingMapEntry {
  unsigned __int64 key;
  P value;
};

class BSScrapArrayAllocator {
public:
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void *heap;
  void *data;
  unsigned capacity;
};
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern void FUN_141b114b0(BSScrapArrayAllocator *self);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
public:
  BSScrapArray() { FUN_141b10d00(&elements); }
  __forceinline ~BSScrapArray() {
    if (data) {
      DestructItems(static_cast<T *>(data), elements.size);
      FUN_141b114b0(this);
      elements.size = 0;
    }
    FUN_141b10fc0(&elements);
  }
  static __forceinline void DestructItems(T *items, unsigned count) {
    for (unsigned i = 0; i < count; ++i)
      items[i].~T();
  }
  BSTArrayBase elements;
};

class PathingSmartPointerMaps;
class CombatObjectSaveManager;
extern __declspec(thread) PathingSmartPointerMaps *DAT_146a8c8d8;
extern __declspec(thread) CombatObjectSaveManager *DAT_146a8c8e8;

class PathingSmartPointerMaps {
public:
  PathingSmartPointerMaps() { DAT_146a8c8d8 = this; }
  __forceinline ~PathingSmartPointerMaps() { DAT_146a8c8d8 = 0; }
  BSScrapArray<PathingMapEntry<BSTSmartPointer<PathingRefObject> > > objects;
  BSScrapArray<PathingMapEntry<BSTSmartPointer<Container14249c4f0> > > containers;
  BSScrapArray<PathingMapEntry<PathingVirtualPointer> > requests;
};

extern const char DAT_143789d2c;
struct CombatObjectTable {
  CombatObjectTable()
      : capacity(0), freeCount(0), lastFree(0), sentinel(&DAT_143789d2c),
        entries(0) {}
  unsigned flags, capacity, freeCount, lastFree;
  const void *sentinel;
  void *allocator;
  void *entries;
};
extern void FUN_140cf7e00(CombatObjectTable *self);
struct CombatObjectMap {
  ~CombatObjectMap() { FUN_140cf7e00(&table); }
  void *state;
  CombatObjectTable table;
};
class CombatObjectSaveManager {
public:
  CombatObjectSaveManager() { DAT_146a8c8e8 = this; }
  __forceinline ~CombatObjectSaveManager() { DAT_146a8c8e8 = 0; }
  CombatObjectMap objects;
};

class SaveLoadMagicCasterVisitor {
public:
  SaveLoadMagicCasterVisitor(Actor *actor, BGSSaveFormBuffer *buffer)
      : actor(actor), count(0), buffer(buffer), counting(true) {}
  virtual ~SaveLoadMagicCasterVisitor() {}
  virtual bool Visit(int index) = 0;
  Actor *actor;
  unsigned char count;
  BGSSaveFormBuffer *buffer;
  bool counting;
};
class SaveGameMagicCasterVisitor : public SaveLoadMagicCasterVisitor {
public:
  SaveGameMagicCasterVisitor(Actor *actor, BGSSaveFormBuffer *buffer)
      : SaveLoadMagicCasterVisitor(actor, buffer) {}
  virtual bool Visit(int index);
};

struct ActorHandle {
  unsigned id;
  ActorHandle() : id(0) {}
  ActorHandle(const ActorHandle &h) : id(h.id) {}
};
class SpellItem;
struct AddedSpellArray {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    SpellItem **heap;
    SpellItem *stored[1];
  };
  BSTArrayBase count;
  SpellItem *operator[](unsigned index) const {
    return (local ? stored : heap)[index];
  }
};
class ActorState {
public:
  char state[0x10];
};
class ActorValueStorage {
public:
  char storage[0x38];
};
class Modifiers {
public:
  float modifiers[3];
};
struct MovementSettings {
  char pad[0x360];
  unsigned flags;
  bool SaveMovement() const { return ((flags >> 2) & 1) != 0; }
};
extern MovementSettings *DAT_145a73360;
extern ProcessLists *DAT_1458cee98;

extern bool FUN_140e48330(AIProcess const *self);
extern void FUN_140d74b70(Actor *self);
extern void FUN_1403ef430(Actor *self, BGSSaveFormBuffer *apSaveGameBuffer);
extern void FUN_140e3d1c0(AIProcess *self, BGSSaveFormBuffer *apSaveGameBuffer);
extern float FUN_140f093c0(ProcessLists *self);
extern NiPoint3 const &FUN_1405bad50();
extern NiPoint3 const &FUN_1405ba7a0(TESNPC const *self, Actor const &arRef,
                                     NiPoint3 &arkWeight);
extern bool FUN_140023740(unsigned &aHandle, Actor *&spSmartPointerOut);
extern void FUN_140e230b0(ActorState *self, BGSSaveFormBuffer *apSaveGameBuffer);
extern void FUN_140e258d0(Modifiers *self, BGSSaveFormBuffer *apSaveGameBuffer);
extern void FUN_140e261f0(ActorValueStorage *self,
                          BGSSaveFormBuffer *apSaveGameBuffer);
extern void FUN_140f28eb0(MovementControllerNPC const *self,
                          BGSSaveFormBuffer &arStream);
extern void FUN_14089efb0(CombatController const *self,
                          BGSSaveFormBuffer *apSaveGameBuffer);
extern void FUN_140e11eb0(Actor *self, BGSSaveFormBuffer *apSaveGameBuffer);
extern void FUN_1409c9020(Perks *self, BGSSaveFormBuffer *apSaveGameBuffer);

struct AIProcessData {
  char pad[0xdf];
  unsigned char cProcessLevel;
};

class Actor {
public:
  virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
  char pad008[0x18];
  BSHandleRefObject handleRef;
  char pad030[0xe0 - 0x30];
  TESNPC *pObjectReference;
  char pad0e8[0x128 - 0xe8];
  ActorState actorState;
  char pad138[0x2d0 - 0x138];
  unsigned m_uFlags;
  float fUpdateTargetTimer;
  char pad2d8[0x300 - 0x2d8];
  AIProcess *pCurrentProcess;
  void *pActorMover;
  TESForm *pSpeakingAnimArchType;
  MovementControllerNPC *spMovementController;
  void *pInitialPackage;
  CombatController *pCombatController;
  void *pVendorFaction;
  ActorValueStorage AVStorage;
  TESForm *pExclusiveBranch;
  int eCriticalStage;
  ActorHandle hDialogueItemTarget;
  ActorHandle hCurrentCombatTarget;
  ActorHandle hMyKiller;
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
  TESForm *pSelectedSpell[4];
  void *pCastPowerItems;
  TESForm *pSelectedPower;
  void *pRace;
  Perks *pPerks;
  void *spBiped;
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
};

struct ActorHolder {
  Actor *ref;
  explicit ActorHolder(Actor *r) : ref(r) {}
  ~ActorHolder() {
    if (ref)
      ref->handleRef.DecRefCount();
  }
};
__forceinline Actor *ResolveActor(const ActorHandle &source) {
  ActorHandle handle = source;
  Actor *ptr = 0;
  FUN_140023740(handle.id, ptr);
  return ptr;
}
__forceinline void SaveActorHandle(BGSSaveGameBuffer *buffer,
                            const ActorHandle &handle) {
  ActorHolder holder(ResolveActor(handle));
  FUN_140d09aa0(buffer, (const TESForm *)holder.ref, 0);
}

// src: PC_PDB_2019 0x140d9efb0
void Actor::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  PathingSmartPointerMaps pathingSmartPointerMaps;
  CombatObjectSaveManager combatObjectSaveManager;

  int eprocessLevel =
      pCurrentProcess
          ? reinterpret_cast<AIProcessData *>(pCurrentProcess)->cProcessLevel
          : -1;
  FUN_140d09eb0(apSaveGameBuffer, &eprocessLevel, sizeof(eprocessLevel),
                sizeof(eprocessLevel), 0);
  unsigned flags = m_uFlags;
  apSaveGameBuffer->SaveData(&flags, sizeof(flags));
  if (eprocessLevel == 0 && FUN_140e48330(pCurrentProcess))
    FUN_140d74b70(this);
  FUN_1403ef430(this, apSaveGameBuffer);
  if (pCurrentProcess)
    FUN_140e3d1c0(pCurrentProcess, apSaveGameBuffer);
  apSaveGameBuffer->SaveData(&cSoundCallBackSet, sizeof(cSoundCallBackSet));
  apSaveGameBuffer->SaveData(&fUpdateTargetTimer, sizeof(fUpdateTargetTimer));
  apSaveGameBuffer->SaveData(&fVoiceTimer, sizeof(fVoiceTimer));
  float flastUpdateDelta = FUN_140f093c0(DAT_1458cee98) - fLastUpdate;
  apSaveGameBuffer->SaveData(&flastUpdateDelta, sizeof(flastUpdateDelta));
  apSaveGameBuffer->SaveData(&fCheckMyDeadBodyTimer,
                             sizeof(fCheckMyDeadBodyTimer));
  apSaveGameBuffer->SaveData(&iActionValue, sizeof(iActionValue));
  apSaveGameBuffer->SaveData(&fTimeronAction, sizeof(fTimeronAction));
  FUN_140d09eb0(apSaveGameBuffer, &eCriticalStage, sizeof(eCriticalStage),
                sizeof(eCriticalStage), 0);
  apSaveGameBuffer->SaveData(&iThiefCrimeStamp, sizeof(iThiefCrimeStamp));
  apSaveGameBuffer->SaveData(&iLastSeenTime, sizeof(iLastSeenTime));
  NiPoint3 kweight = FUN_1405bad50();
  FUN_1405ba7a0(pObjectReference, *this, kweight);
  apSaveGameBuffer->SaveData(&kweight, sizeof(kweight));
  SaveActorHandle(apSaveGameBuffer, hMyKiller);
  FUN_140e230b0(&actorState, apSaveGameBuffer);

  SaveGameMagicCasterVisitor visitor(this, apSaveGameBuffer);
  ForEachMagicCaster(visitor);
  unsigned char ucactiveCasters = visitor.count;
  apSaveGameBuffer->SaveData(&ucactiveCasters, sizeof(ucactiveCasters));
  visitor.counting = false;
  ForEachMagicCaster(visitor);

  for (unsigned i = 0; i < 4; ++i)
    FUN_140d09aa0(apSaveGameBuffer, pSelectedSpell[i], 0);
  FUN_140d09aa0(apSaveGameBuffer, pSelectedPower, 0);
  FUN_140e258d0(&HealthModifiers, apSaveGameBuffer);
  FUN_140e258d0(&ActionPointsModifiers, apSaveGameBuffer);
  FUN_140e258d0(&StaminaModifiers, apSaveGameBuffer);
  FUN_140e258d0(&RadsModifiers, apSaveGameBuffer);
  FUN_140e261f0(&AVStorage, apSaveGameBuffer);

  unsigned iaddedSpellCount = AddedSpellsA.count.size;
  apSaveGameBuffer->SaveData(&iaddedSpellCount, sizeof(iaddedSpellCount));
  for (unsigned i = 0; i < iaddedSpellCount; ++i)
    FUN_140d09aa0(apSaveGameBuffer, (const TESForm *)AddedSpellsA[i], 0);

  bool bhasMovementController =
      spMovementController && DAT_145a73360->SaveMovement();
  apSaveGameBuffer->SaveData(&bhasMovementController,
                             sizeof(bhasMovementController));
  if (bhasMovementController)
    FUN_140f28eb0(spMovementController, *apSaveGameBuffer);
  apSaveGameBuffer->SaveData(&uiFlags, sizeof(uiFlags));
  bool bcombat = pCombatController != 0;
  apSaveGameBuffer->SaveData(&bcombat, sizeof(bcombat));
  if (bcombat)
    FUN_14089efb0(pCombatController, apSaveGameBuffer);
  FUN_140e11eb0(this, apSaveGameBuffer);
  apSaveGameBuffer->SaveData(&iIntimidateBribeDayStamp,
                             sizeof(iIntimidateBribeDayStamp));
  apSaveGameBuffer->SaveData(&fUnderWaterTimer, sizeof(fUnderWaterTimer));
  FUN_140d09aa0(apSaveGameBuffer, pExclusiveBranch, 0);
  bool btemp = bRaceSwitchPending;
  apSaveGameBuffer->SaveData(&btemp, sizeof(btemp));
  unsigned uisaveFlags2 = uiMoreFlags & ~0x20u;
  apSaveGameBuffer->SaveData(&uisaveFlags2, sizeof(uisaveFlags2));
  bool bhasPerks = pPerks != 0;
  apSaveGameBuffer->SaveData(&bhasPerks, sizeof(bhasPerks));
  if (bhasPerks)
    FUN_1409c9020(pPerks, apSaveGameBuffer);
  FUN_140d09aa0(apSaveGameBuffer, pSpeakingAnimArchType, 0);
}
}   // namespace f4m_140d9efb0
