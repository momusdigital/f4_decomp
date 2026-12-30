// Functions of game/magic/MagicCaster in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include <new>
#include "NiTransform.h"
#include "Setting.h"
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "hkPlanarPrelude.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleManager.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "BSSoundHandle.h"
#include "BSPointerHandle.h"
#include "NiAVObject.h"
#include "MagicTarget.h"
#include "fields/TESObjectREFR.h"
#include "types/MagicCaster.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/NiNode.h"
#include "types/ActiveEffect.h"
#include "enums/BSContainer.h"

// @f4 0x140c62cf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicCaster_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MagicCaster_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MagicCaster_lambda_3917b636_operator_call

// @f4 0x140c62d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicCaster_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicCaster_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicCaster_lambda_4b841932_operator_call

// @f4 0x140c62d90  game/magic/MagicCaster.cpp:91
namespace ns_MagicCaster_ctor {
// addr: 0x140c62d90
// src: reasoned from PC_PDB_2019 0x140c62d90

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

void BSTArrayHeapAllocator_ctor(void* apAllocator) throw();
void BSTArrayBase_ctor(void* apBase) throw();

class LocalMagicCaster;

// The virtual function table of MagicCaster.
extern void (*MagicCaster_vftable[])(LocalMagicCaster* apCaster) throw();

// Holds the virtual function table pointer, set before the members are built.
struct MagicCasterBase {
    MagicCasterBase() { pVirtuals = MagicCaster_vftable; }

    void (**pVirtuals)(LocalMagicCaster* apCaster) throw();
};

struct SoundArrayAllocator {
    SoundArrayAllocator() { BSTArrayHeapAllocator_ctor(this); }

    BSTArrayHeapAllocator allocator;
};

struct SoundArrayBase {
    SoundArrayBase() { BSTArrayBase_ctor(this); }

    BSTArrayBase base;
};

// BSTArray of sound handles.
struct SoundArray : SoundArrayAllocator, SoundArrayBase {};

bool BSTArray_BSSoundHandle_BSTArrayHeapAllocator_SetSize(SoundArray* apArray, uint32_t auiSize) throw();

struct ObjectRefHandle {
    ObjectRefHandle() : uiHandle(0) {}

    uint32_t uiHandle;
};

class MagicItem;

class LocalMagicCaster : public MagicCasterBase {
public:
    LocalMagicCaster();

    void ClearCurrentSpell() throw() {
        pCurrentSpell = 0;
        fNextTargetUpdate = 0.0f;
        fCastingTimer = 0.0f;
        fCurrentSpellCost = 1.0f;
        eState = 0;
        pVirtuals[17](this);
    }

    SoundArray hSounds;
    ObjectRefHandle hDesiredTarget;
    MagicItem* pCurrentSpell;
    int eState;
    float fCastingTimer;
    float fCurrentSpellCost;
    float fMagnitudeOverride;
    float fNextTargetUpdate;
    float fProjectileTimer;
};

LocalMagicCaster::LocalMagicCaster() : eState(0), fMagnitudeOverride(0.0f), fNextTargetUpdate(0.0f), fProjectileTimer(0.0f) {
    ScopedMemoryContext memoryContext(0x5c);
    ClearCurrentSpell();
    fCurrentSpellCost = 1.0f;
    BSTArray_BSSoundHandle_BSTArrayHeapAllocator_SetSize(&hSounds, 5);
}
}   // namespace ns_MagicCaster_ctor

// @f4 0x140c62e60  game/magic/MagicCaster.cpp:112
namespace ns_MagicCaster_dtor {
namespace MagicSystem {
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

struct BSSoundHandle
{
    bool IsValid() const throw();
    bool Release(bool abImmediate) throw();

    char pad00[0x8];
};

class BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator() throw();
    void Deallocate() throw();

    void* pBuffer;               // 0x0
    unsigned int iAllocSize;     // 0x8
};

class BSTArrayBase
{
public:
    ~BSTArrayBase() throw();

    unsigned int iSize;   // 0x0
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() throw()
    {
        if (this->pBuffer) {
            this->Deallocate();
            iSize = 0;
        }
    }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->pBuffer)[aiIndex]; }
};

class MagicCaster
{
public:
    virtual ~MagicCaster();

    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;   // 0x8
};

// src: PC_PDB_2019 0x140c62e60
MagicCaster::~MagicCaster()
{
    for (int eid = 0; eid <= MagicSystem::ESSID_CAST_LOOP; ++eid) {
        if (hSounds[eid].IsValid()) {
            hSounds[eid].Release(true);
        }
    }
}
}   // namespace ns_MagicCaster_dtor

// @f4 0x140c63050  game/magic/MagicCaster.cpp:145
namespace ns_MagicCaster_CastSpell {
class TESForm {
public:
  virtual ~TESForm();
};
class BGSLocation;
class TESObjectREFR;
class MagicItem;
namespace MagicUtilities {
struct QuickReleaseParameters {
  MagicItem *pSpell;
  TESObjectREFR *pTarget;
  void *pSource;
  void *pWeapon;
  unsigned int uiCount;
  bool bLoadCast;
};
}
class TESObjectREFR : public TESForm {
public:
  char refrData[0x50];
  BGSLocation *GetCurrentLocation() const;
  void QuickRelease(const MagicUtilities::QuickReleaseParameters &arParams);
};
class Actor : public TESObjectREFR, public ActorValueOwner {
public:
  bool GetIsDualCasting() const;
  bool IsInActiveCombat() const;
};
class MagicItem : public TESForm {
public:
  virtual void vpad0();
  virtual void vpad1();
  virtual void vpad2();
  virtual void vpad3();
  virtual void vpad4();
  virtual void vpad5();
  virtual void vpad6();
  virtual void vpad7();
  virtual void vpad8();
  virtual void vpad9();
  virtual void vpad10();
  virtual void vpad11();
  virtual void vpad12();
  virtual void vpad13();
  virtual void vpad14();
  virtual void vpad15();
  virtual void vpad16();
  virtual void vpad17();
  virtual void vpad18();
  virtual void vpad19();
  virtual void vpad20();
  virtual void vpad21();
  virtual void vpad22();
  virtual void vpad23();
  virtual void vpad24();
  virtual void vpad25();
  virtual void vpad26();
  virtual void vpad27();
  virtual void vpad28();
  virtual void vpad29();
  virtual void vpad30();
  virtual void vpad31();
  virtual void vpad32();
  virtual void vpad33();
  virtual void vpad34();
  virtual void vpad35();
  virtual void vpad36();
  virtual void vpad37();
  virtual void vpad38();
  virtual void vpad39();
  virtual void vpad40();
  virtual void vpad41();
  virtual void vpad42();
  virtual void vpad43();
  virtual void vpad44();
  virtual void vpad45();
  virtual void vpad46();
  virtual void vpad47();
  virtual void vpad48();
  virtual void vpad49();
  virtual void vpad50();
  virtual void vpad51();
  virtual void vpad52();
  virtual void vpad53();
  virtual void vpad54();
  virtual void vpad55();
  virtual void vpad56();
  virtual void vpad57();
  virtual void vpad58();
  virtual void vpad59();
  virtual void vpad60();
  virtual void vpad61();
  virtual void vpad62();
  virtual void vpad63();
  virtual void vpad64();
  virtual void vpad65();
  virtual void vpad66();
  virtual void vpad67();
  virtual void vpad68();
  virtual void vpad69();
  virtual void vpad70();
  virtual void vpad71();
  virtual void vpad72();
  virtual void vpad73();
  virtual void vpad74();
  virtual void vpad75();
  virtual void vpad76();
  virtual void vpad77();
  virtual void vpad78();
  virtual void vpad79();
  virtual void vpad80();
  virtual void vpad81();
  virtual void vpad82();
  virtual void vpad83();
  virtual void vpad84();
  virtual void vpad85();
  virtual void vpad86();
  virtual void vpad87();
  virtual void vpad88();
  virtual void vpad89();
  virtual void vpad90();
  virtual void vpad91();
  virtual void vpad92();
  virtual void vpad93();
  virtual void vpad94();
  virtual void vpad95();
  virtual void vpad96();
  virtual void vpad97();
  virtual void vpad98();
  virtual void vpad99();
  virtual void vpad100();
  virtual void vpad101();
  virtual void LoadCastPermanent();
  float GetCost(Actor *apActor) const;
  bool IsDisabled() const;
  bool IsPermanent() const;
};
class MagicFormulas {
public:
  static float CalcDualCastCost(ActorValueOwner *, float afSpellCost);
};
class BGSCastMagicEvent {
public:
  BGSCastMagicEvent(TESObjectREFR *apCaster, TESObjectREFR *apTarget,
                    BGSLocation *apLocation, TESForm *apSpell);
  char eventData[0x28];
};
class BGSStoryEventManager;
extern unsigned int BGSCastMagicEvent_uiIndex;
extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern unsigned int BGSStoryEventManager_AddEvent(BGSStoryEventManager *self,
                                  unsigned int auiIndex, const void *apEvent);

class MagicCaster {
public:
  enum State {
    STATE_NONE,
    STATE_START,
    STATE_DISABLED = 7,
    STATE_BUSY = 8
  };
  virtual ~MagicCaster();
  virtual void vpadA0();
  virtual void vpadA1();
  virtual void vpadA2();
  virtual void StartCast();
  virtual void vpadB0();
  virtual void vpadB1();
  virtual void vpadB2();
  virtual void vpadB3();
  virtual void vpadB4();
  virtual void vpadB5();
  virtual void vpadB6();
  virtual void vpadB7();
  virtual Actor *GetCasterAsActor();
  virtual TESObjectREFR *GetCasterObjectReference(Actor **appActor);
  virtual void vpadC0();
  virtual void vpadC1();
  virtual void vpadC2();
  virtual void vpadC3();
  virtual void vpadC4();
  virtual void vpadC5();
  virtual void vpadC6();
  virtual void vpadC7();
  virtual bool GetIsDualCasting();
  virtual void SetDualCasting(bool abDualCasting);
  bool CastSpell(MagicItem *apSpell, TESObjectREFR *apDesiredTarget,
                 bool abLoadCast);
  void SetCurrentSpell(MagicItem *apSpell);
  void SetDesiredTarget(TESObjectREFR *apDesiredTarget);

  char hSounds[0x18];
  unsigned int hDesiredTarget;
  MagicItem *pCurrentSpell;
  State eState;
  float fCastingTimer;
  float fCurrentSpellCost;
  float fMagnitudeOverride;
  float fNextTargetUpdate;
  float fProjectileTimer;
};

struct CastPermanentMagic {
  MagicItem *pSpell;
  TESObjectREFR *pTarget;
  void *pSource;
  unsigned short usCount;
  bool bLoadCast : 1;
  bool bCast : 1;
  bool bUnused : 1;
};

// src: PC_PDB_2019 0x140c63050
bool MagicCaster::CastSpell(MagicItem *apSpell, TESObjectREFR *apDesiredTarget,
                            bool abLoadCast) {
  fCurrentSpellCost = apSpell->GetCost(GetCasterAsActor());
  SetDualCasting(GetCasterAsActor() && GetCasterAsActor()->GetIsDualCasting());
  if (GetIsDualCasting())
    fCurrentSpellCost =
        MagicFormulas::CalcDualCastCost(GetCasterAsActor(), fCurrentSpellCost);
  if (apSpell->IsDisabled()) {
    eState = STATE_DISABLED;
    return false;
  }
  CastPermanentMagic castPermanentMagic;
  castPermanentMagic.pSpell = apSpell;
  castPermanentMagic.pTarget = apDesiredTarget;
  castPermanentMagic.pSource = 0;
  castPermanentMagic.bLoadCast = abLoadCast;
  castPermanentMagic.bCast = false;
  castPermanentMagic.bUnused = false;
  if (apSpell && apSpell->IsPermanent()) {
    apSpell->LoadCastPermanent();
    TESObjectREFR *pcaster = GetCasterObjectReference(0);
    if (pcaster) {
      MagicUtilities::QuickReleaseParameters params;
      params.pSpell = castPermanentMagic.pSpell;
      params.pTarget = castPermanentMagic.pTarget;
      params.pSource = castPermanentMagic.pSource;
      params.uiCount = 0;
      params.bLoadCast = castPermanentMagic.bLoadCast;
      params.pWeapon = 0;
      pcaster->QuickRelease(params);
    }
    castPermanentMagic.bCast = true;
  }
  if (castPermanentMagic.bCast)
    return true;
  if (pCurrentSpell) {
    eState = STATE_BUSY;
    return false;
  }
  SetCurrentSpell(apSpell);
  SetDesiredTarget(apDesiredTarget);
  eState = STATE_START;
  StartCast();
  if (pCurrentSpell) {
    Actor *pactor = GetCasterAsActor();
    if (pactor && !pactor->IsInActiveCombat()) {
      BGSCastMagicEvent castMagicEvent(pactor, apDesiredTarget,
                                       pactor->GetCurrentLocation(), apSpell);
      BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSCastMagicEvent_uiIndex, &castMagicEvent);
    }
  }
  return pCurrentSpell != 0;
}
}   // namespace ns_MagicCaster_CastSpell

// @f4 0x140c63250  game/magic/MagicCaster.cpp:251
namespace ns_MagicCaster_CastAbility {
// addr: 0x140c632f0

class TESObjectREFR;
class LocalActor;

enum SpellType
{
    kAddiction = 4
};

// src: PC_PDB_2019 (MagicItem, reduced): slot 103 returns the spell type
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual SpellType GetSpellType() const;

    bool MagicItem_IsPermanent() const;
};

// src: PC_PDB_2019 (QuickReleaseParameters)
struct QuickReleaseParameters
{
    MagicItem* pSpell;          // 00
    TESObjectREFR* pTarget;     // 08
    void* pSource;              // 10
    void* pData;                // 18
    uint32_t uiFlags;           // 20
    bool bLoadCast : 1;         // 24
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
    bool bUnk03 : 1;
    bool bUnk04 : 1;
    bool bUnk05 : 1;
    bool bUnk06 : 1;
    bool bUnk07 : 1;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    void TESObjectREFR_QuickRelease_MagicUtilities(const QuickReleaseParameters& params);
};

// src: PC_PDB_2019 (MagicCaster, reduced)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    // src: reasoned name: returns the reference doing the casting
    virtual TESObjectREFR* GetCasterObjectReference(LocalActor** appActor) const;

    void MagicCaster_CastAbility(MagicItem* apSpell, bool abLoadCast);
};

// The cast settings gathered before the spell is checked; only the flag bits are known.
struct CastFlags
{
    uint8_t pad00[0x1a];
    bool bLoadCast : 1;         // 1a
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
};

// src: PC_PDB_2019 0x140c632f0
void MagicCaster::MagicCaster_CastAbility(MagicItem* apSpell, bool abLoadCast)
{
    CastFlags flags;
    flags.bLoadCast = abLoadCast;
    flags.bNoHitEffect = false;
    flags.bNoProjectile = false;
    if (apSpell)
    {
        if (apSpell->MagicItem_IsPermanent() && apSpell->GetSpellType() == kAddiction)
        {
            TESObjectREFR* pCaster = GetCasterObjectReference(0);
            if (pCaster)
            {
                QuickReleaseParameters params;
                params.pSpell = apSpell;
                params.pTarget = 0;
                params.pSource = 0;
                params.uiFlags = 0;
                params.pData = 0;
                params.bLoadCast = flags.bLoadCast;
                params.bNoHitEffect = flags.bNoHitEffect;
                params.bNoProjectile = flags.bNoProjectile;
                params.bNoHitEffect = false;
                params.bNoProjectile = false;
                params.bUnk03 = false;
                params.bUnk04 = false;
                params.bUnk05 = false;
                params.bUnk06 = false;
                params.bUnk07 = false;
                pCaster->TESObjectREFR_QuickRelease_MagicUtilities(params);
            }
        }
    }
}
}   // namespace ns_MagicCaster_CastAbility

// @f4 0x140c632f0  game/magic/MagicCaster.cpp:261
namespace ns_MagicCaster_CastAddiction {
// addr: 0x140c632f0

class TESObjectREFR;
class LocalActor;

enum SpellType
{
    kAddiction = 10
};

// src: PC_PDB_2019 (MagicItem, reduced): slot 103 returns the spell type
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual SpellType GetSpellType() const;

    bool MagicItem_IsPermanent() const;
};

// src: PC_PDB_2019 (QuickReleaseParameters)
struct QuickReleaseParameters
{
    MagicItem* pSpell;          // 00
    TESObjectREFR* pTarget;     // 08
    void* pSource;              // 10
    void* pData;                // 18
    uint32_t uiFlags;           // 20
    bool bLoadCast : 1;         // 24
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
    bool bUnk03 : 1;
    bool bUnk04 : 1;
    bool bUnk05 : 1;
    bool bUnk06 : 1;
    bool bUnk07 : 1;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    void TESObjectREFR_QuickRelease_MagicUtilities(const QuickReleaseParameters& params);
};

// src: PC_PDB_2019 (MagicCaster, reduced)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    // src: reasoned name: returns the reference doing the casting
    virtual TESObjectREFR* GetCasterObjectReference(LocalActor** appActor) const;

    void MagicCaster_CastAddiction(MagicItem* apSpell, bool abLoadCast);
};

// The cast settings gathered before the spell is checked; only the flag bits are known.
struct CastFlags
{
    uint8_t pad00[0x1a];
    bool bLoadCast : 1;         // 1a
    bool bNoHitEffect : 1;
    bool bNoProjectile : 1;
};

// src: PC_PDB_2019 0x140c632f0
void MagicCaster::MagicCaster_CastAddiction(MagicItem* apSpell, bool abLoadCast)
{
    CastFlags flags;
    flags.bLoadCast = abLoadCast;
    flags.bNoHitEffect = false;
    flags.bNoProjectile = false;
    if (apSpell)
    {
        if (apSpell->MagicItem_IsPermanent() && apSpell->GetSpellType() == kAddiction)
        {
            TESObjectREFR* pCaster = GetCasterObjectReference(0);
            if (pCaster)
            {
                QuickReleaseParameters params;
                params.pSpell = apSpell;
                params.pTarget = 0;
                params.pSource = 0;
                params.uiFlags = 0;
                params.pData = 0;
                params.bLoadCast = flags.bLoadCast;
                params.bNoHitEffect = flags.bNoHitEffect;
                params.bNoProjectile = flags.bNoProjectile;
                params.bNoHitEffect = false;
                params.bNoProjectile = false;
                params.bUnk03 = false;
                params.bUnk04 = false;
                params.bUnk05 = false;
                params.bUnk06 = false;
                params.bUnk07 = false;
                pCaster->TESObjectREFR_QuickRelease_MagicUtilities(params);
            }
        }
    }
}
}   // namespace ns_MagicCaster_CastAddiction

// @f4 0x140c63390  game/magic/MagicCaster.cpp:276
namespace ns_MagicCaster_CastSpellImmediate {
class MagicItem;
class TESObjectREFR;
class TESBoundObject;
class Actor;

class MagicCaster
{
public:
    virtual void V0();
    virtual void Update();
    virtual void V2();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void PrepareSpell(MagicItem* apSpell);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void ResetCastValues();
    virtual void CastSpellImmediate(MagicItem* apSpell, bool abLoadCast, TESObjectREFR* apDesiredTarget, float afEffectivenessMult,
        bool abAdjustOnlyHostileEffectiveness, float afMagnitudeOverride, Actor*);

    void SetDesiredTarget(TESObjectREFR* apTarget);
    bool FindTargets(float afEffectivenessMult, unsigned int& auiTargetCount, TESBoundObject* apSource, bool abLoadCast, bool abAdjustOnlyHostileEffectiveness);

    char pad08[0x20];
    MagicItem* pCurrentSpell;
    unsigned int uiState;
    float fCastingTimer;
    float fPowerMult;
    float fMagnitudeOverride;
    unsigned int uiFlags40;
};

// src: PC_PDB_2019 0x140c63390
void MagicCaster::CastSpellImmediate(MagicItem* apSpell, bool abLoadCast, TESObjectREFR* apDesiredTarget, float afEffectivenessMult,
    bool abAdjustOnlyHostileEffectiveness, float afMagnitudeOverride, Actor*)
{
    if (apDesiredTarget)
        SetDesiredTarget(apDesiredTarget);
    pCurrentSpell = apSpell;
    if (apSpell)
        ResetCastValues();
    else
    {
        uiFlags40 = 0;
        fCastingTimer = 0.0f;
        fPowerMult = 1.0f;
    }
    uiState = 0;
    PrepareSpell(apSpell);
    fMagnitudeOverride = afMagnitudeOverride;
    unsigned int& uitargetCount = reinterpret_cast<unsigned int&>(afMagnitudeOverride);
    uitargetCount = 0;
    FindTargets(afEffectivenessMult, uitargetCount, 0, abLoadCast, abAdjustOnlyHostileEffectiveness);
    fMagnitudeOverride = 0.0f;
}
}   // namespace ns_MagicCaster_CastSpellImmediate

// @f4 0x140c63450  game/magic/MagicCaster.cpp:294
namespace ns_MagicCaster_CastWornEnchantment {
void MagicCaster_FindTargets_uint(char*, float, uint32_t*, char*, uint8_t, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicCaster_CastWornEnchantment(char* self, char* apSpell, char* apSource, bool abLoadCast)
{
    uint32_t uitargetCount;
    if (apSpell != 0) {
        char* value1 = *reinterpret_cast<char**>(self);
        *reinterpret_cast<char**>((self + 0x28)) = apSpell;
        (*reinterpret_cast<void (***)(char*)>(self))[21](self);
        char* value3 = *reinterpret_cast<char**>(self);
        *reinterpret_cast<uint32_t*>((self + 0x30)) = 0;
        (*reinterpret_cast<void (***)(char*, char*)>(self))[17](self, apSpell);
        uitargetCount = 0x0;
        MagicCaster_FindTargets_uint(self, 0.0f, &uitargetCount, apSource, abLoadCast, 0x0);
    }
}
}   // namespace ns_MagicCaster_CastWornEnchantment

// @f4 0x140c63700  game/magic/MagicCaster.cpp:370
namespace ns_MagicCaster_ReleaseCast {
namespace MagicSystem
{
    enum CannotCastReason : int
    {
        NOCAST_OK = 0,
        NOCAST_MAGICKA = 1,
        NOCAST_POWERUSED = 2,
        NOCAST_RANGEDUNDERWATER = 3,
        NOCAST_MULTIPLECAST = 4,
        NOCAST_ITEM_CHARGE = 5,
        NOCAST_CASTWHILESHOUTING = 6,
        NOCAST_SHOUTWHILECASTING = 7,
        NOCAST_SHOUTWHILERECOVERING = 8,
        NOCAST_CUSTOMREASON_START = 100
    };
}


struct Object6;
struct LocalMagicCaster;
struct CastCaster;

class MagicCaster
{
public:
    enum State : int
    {
        FIND_TARGETS = 6,
        RELEASE = 5
    };

    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(int8_t);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float&, MagicSystem::CannotCastReason&, bool);
    virtual void GetCasterStatsObject();
    virtual Actor* GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual void GetCastingSource();
    virtual bool GetIsDualCasting();

    bool MagicCaster_ReleaseCast(TESBoundObject* apSource, bool abPlayReleaseSound);

    BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;
    MagicItem* pCurrentSpell;
    State eState;
    float fCastingTimer;
    float fCurrentSpellCost;
    float fMagnitudeOverride;
    float fNextTargetUpdate;
    float fProjectileTimer;
};

extern void* TESObjectREFR_pPlayerRefr;

void MagicCaster_FinishCast(LocalMagicCaster*);
void BSSoundHandle_Stop(void*);
bool MagicCaster_FindTargets_uint(MagicCaster*, float, unsigned int&, TESBoundObject*, bool, bool);
void MagicCaster_PlayReleaseSound(MagicCaster*, MagicItem*);
float MagicSystem_GetMagicCasterTargetUpdateInterval(void);
Object6* MagicItem_GetAVEffect(void*);
TESForm* MagicSystem_GetMagicFailureSound(unsigned int);
BSSoundHandle* Actor_PlayASound(Actor*, BSSoundHandle*, TESForm*, bool);
const char* MagicSystem_GetCannotCastString(MagicSystem::CannotCastReason);
void SendHUDMessage_ShowHUDMessage(const char*, const char*, bool, bool);
void MagicCaster_InterruptCast(CastCaster*, bool);

typedef unsigned int (*MagicItemSpellTypeFunction)(MagicItem*);
typedef bool (*MagicItemFlagFunction)(MagicItem*);


bool MagicCaster::MagicCaster_ReleaseCast(TESBoundObject* apSource, bool abPlayReleaseSound)
{
    bool success = true;
    MagicItem* spell = this->pCurrentSpell;
    if (spell == nullptr)
    {
        MagicCaster_FinishCast(reinterpret_cast<LocalMagicCaster*>(this));
        success = false;
    }
    else
    {
        BSSoundHandle_Stop(static_cast<uint8_t*>(hSounds.data) + 0x10);

        bool release = eState != FIND_TARGETS;
        eState = RELEASE;
        MagicSystem::CannotCastReason ereason = MagicSystem::NOCAST_OK;
        float feffectStrength = 1.0f;

        bool canCast = CheckCast(spell, GetIsDualCasting(), feffectStrength, ereason, false) ||
            (!release && ereason == MagicSystem::NOCAST_SHOUTWHILERECOVERING);
        union { unsigned int uitargetCount; BSSoundHandle soundHandle; };
        uitargetCount = 0;
        if (canCast && MagicCaster_FindTargets_uint(this, feffectStrength, uitargetCount, apSource, false, false))
        {
            if (release)
            {
                SpellCast(true, uitargetCount, spell);
                if (abPlayReleaseSound)
                    MagicCaster_PlayReleaseSound(this, spell);
                float timer = fCastingTimer;
                fNextTargetUpdate = timer + MagicSystem_GetMagicCasterTargetUpdateInterval();
            }
        }
        else
        {
            Actor* caster = GetCasterAsActor();
            Object6* effect = MagicItem_GetAVEffect(spell);
            uint8_t* vtable = *reinterpret_cast<uint8_t**>(spell);
            unsigned int spellType = (*reinterpret_cast<MagicItemSpellTypeFunction*>(vtable + 0x338))(spell);
            bool isShout = spellType == 8;
            if (caster && effect && !isShout)
            {
                TESForm* sound = MagicSystem_GetMagicFailureSound(spellType);
                if (sound)
                    Actor_PlayASound(caster, new (&soundHandle) BSSoundHandle, sound, true);
            }
            const char* message = MagicSystem_GetCannotCastString(ereason);
            if (caster && caster == TESObjectREFR_pPlayerRefr)
            {
                if (!isShout || (*reinterpret_cast<MagicItemFlagFunction*>(
                    *reinterpret_cast<uint8_t**>(spell) + 0x388))(spell))
                    SendHUDMessage_ShowHUDMessage(message, nullptr, true, true);
            }
            MagicCaster_InterruptCast(reinterpret_cast<CastCaster*>(this), true);
            success = false;
        }
    }
    return success;
}
}   // namespace ns_MagicCaster_ReleaseCast

// @f4 0x140c63910  game/magic/MagicCaster.cpp:442
void BSSoundHandle_Stop(char*);
void MagicCaster_FinishCast(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MagicCaster_InterruptCast(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        (*reinterpret_cast<void (***)(char*)>(self))[9](self);
        char* value4 = *reinterpret_cast<char**>((self + 0x8));
        BSSoundHandle_Stop((value4 + 0x8));
        char* value6 = *reinterpret_cast<char**>((self + 0x8));
        BSSoundHandle_Stop((value6 + 0x10));
        char* value8 = *reinterpret_cast<char**>((self + 0x8));
        BSSoundHandle_Stop((value8 + 0x20));
        char* value10 = *reinterpret_cast<char**>(self);
        *reinterpret_cast<uint32_t*>((self + 0x30)) = 9;
        (*reinterpret_cast<void (***)(char*, uint32_t, uint32_t, uint32_t)>(self))[10](self, 0, 0, 0);
        MagicCaster_FinishCast(self);
    }
}

// @f4 0x140c63980  game/magic/MagicCaster.cpp:2053
namespace ns_MagicCaster_ProcessQuickRelease {
extern "C" float real_3f800000;
extern "C" bool MagicItem_IsPermanent(void* target);
extern "C" void MagicCaster_SetDesiredTarget(void* self, void* source);
extern "C" bool MagicTarget_IsSpellTarget(void* object, void* target);
extern "C" bool MagicCaster_FindTargets_uint(void* self, float scale, int* state, void* data, bool flag, bool preserve);
extern "C" void MagicCaster_InterruptCast(void* self, int value);
extern "C" bool MagicCaster_ReleaseCast(void* self, void* data, int value);

class MagicItem;
struct MagicCaster
{
    void** unk00;
    uint64_t hSounds_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* pCurrentSpell;
    uint32_t eState;
    uint32_t fCastingTimer;
    float fCurrentSpellCost;
    uint32_t fMagnitudeOverride;
    uint32_t fNextTargetUpdate;
};

struct QuickReleaseParameters
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
    bool unk24;
};

struct VTableObject
{
    void** unk00;
};

typedef void (__fastcall* SelfCallFn)(MagicCaster* self);
typedef void (__fastcall* SelfCallArgFn)(MagicCaster* self, void* arg);
typedef MagicCaster* (__fastcall* SelfFetchFn)(MagicCaster* self);
typedef uint32_t (__fastcall* TargetCheckFn)(VTableObject* target);
typedef VTableObject* (__fastcall* ProviderGetFn)(VTableObject* provider);
typedef void (__fastcall* CompletionFn)(void* target, void* provider, uint32_t arg);

void MagicCaster_ProcessQuickRelease(MagicCaster* self, QuickReleaseParameters* params)
{
    if (params->unk00 == 0)
        return;

    uint32_t zero = 0;
    void* spell = params->unk00;
    self->pCurrentSpell = spell;
    if (spell != 0)
        ((SelfCallFn)self->unk00[0x15])(self);
    else {
        self->fNextTargetUpdate = zero;
        self->fCastingTimer = zero;
        self->fCurrentSpellCost = 1.0f;
    }
    self->eState = zero;
    ((SelfCallArgFn)self->unk00[0x11])(self, spell);
    MagicCaster_SetDesiredTarget(self, params->unk08);

    void* provider = params->unk08;
    if (MagicItem_IsPermanent(params->unk00))
    {
        if (provider == 0)
        {
            VTableObject* targetObject = (VTableObject*)params->unk00;
            if (((TargetCheckFn)targetObject->unk00[0x6b])(targetObject) != 0)
                goto failure;
            provider = ((SelfFetchFn)self->unk00[0xc])(self);
            if (provider == 0)
                goto failure;
        }
        VTableObject* providerObject = (VTableObject*)provider;
        void* candidate = ((ProviderGetFn)providerObject->unk00[0x7d])(providerObject);
        if (candidate == 0)
            goto failure;
        if (MagicTarget_IsSpellTarget(candidate, params->unk00))
            goto failure;
        bool flag = params->unk24;
        void* data = params->unk10;
        float scale = real_3f800000;
        int state = (int)zero;
        if (MagicCaster_FindTargets_uint(self, scale, &state, data, flag, zero != 0))
            goto accepted;
        goto failure;
    }
    else
    {
        if (!MagicCaster_ReleaseCast(self, params->unk10, 0))
            goto exit;
    }
accepted:
    {
        CompletionFn completion = (CompletionFn)params->unk18;
        if (completion != 0)
            completion(params->unk00, provider, params->unk20);
    }
    goto exit;
failure:
    MagicCaster_InterruptCast(self, 0);
exit:
    ;
}
}   // namespace ns_MagicCaster_ProcessQuickRelease

// @f4 0x140c64a20  game/magic/MagicCaster.cpp:937
// The target forwards a query to the request handler, supplying the item's
// extra record and a pair of tuning scalars.  A zero source or item ends it.
extern "C" void MagicCaster_FindTargets_NiPoint3(void* owner, void* extras, void* item, int flags,
                              float itemValue, float sourceValue,
                              bool useItemValue, bool useSourceValue);

void MagicCaster_FindTargets_Explosion(void* owner, const void* source, const void* item)
{
    if (!source || !item)
        return;

    const char* sourceBytes = static_cast<const char*>(source);
    const char* itemBytes = static_cast<const char*>(item);
    float sourceValue = *reinterpret_cast<const float*>(sourceBytes + 0x53c);
    float itemValue = *reinterpret_cast<const float*>(itemBytes + 0x218);

    MagicCaster_FindTargets_NiPoint3(owner, const_cast<char*>(itemBytes + 0xd0),
                  const_cast<void*>(item), 0, itemValue, sourceValue,
                  true, true);
}

// @f4 0x140c65870  game/magic/MagicCaster.cpp:1531
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MagicCaster_ExplodeActor {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

struct __declspec(align(16)) AlignedPoint : NiPoint3A {
  AlignedPoint(const NiPoint3 &p) : NiPoint3A(p) {}
  AlignedPoint(float x, float y, float z) { this->x = x; this->y = y; this->z = z; }
  AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
  operator __m128() const { return _mm_load_ps(&x); }
  AlignedPoint operator*(const float &s) const { return _mm_mul_ps(*this, _mm_set1_ps(s)); }
  AlignedPoint operator+(const AlignedPoint &p) const { return _mm_add_ps(*this, p); }
};
struct __declspec(align(16)) PackedVector {
  float cells[4];
  PackedVector(__m128 v) { _mm_store_ps(cells, v); }
  operator __m128() const { return _mm_load_ps(cells); }
};

struct RotationRows {
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  AlignedPoint apply(const NiPoint3 &v) const {
    return AlignedPoint(v.x * row[0].cells[0] + v.y * row[1].cells[0] + v.z * row[2].cells[0],
                        v.x * row[0].cells[1] + v.y * row[1].cells[1] + v.z * row[2].cells[1],
                        v.x * row[0].cells[2] + v.y * row[1].cells[2] + v.z * row[2].cells[2]);
  }
  PackedVector rotate(__m128 v) const {
    RotationRows weighted;
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(
        _mm_add_ps(static_cast<__m128>(weighted.row[0]), static_cast<__m128>(weighted.row[1])),
        static_cast<__m128>(weighted.row[2]));
  }
};


// Keep the inverse in aligned rows until the scalar point multiplication.
struct PackedTransform {
  RotationRows rotation;
  NiPoint3 translate;
  float scale;
  PackedTransform() : scale(1.0f) {}
  static __forceinline void inverse(const NiTransform &world, PackedTransform &result) {
    RotationRows matrix;
    matrix.row[0] = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    matrix.row[1] = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    matrix.row[2] = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    RotationRows inv;
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    PackedVector ab = _mm_shuffle_ps(matrix.row[0], matrix.row[1], 0x44);
    PackedVector abHigh = _mm_shuffle_ps(matrix.row[0], matrix.row[1], 0xee);
    PackedVector cd = _mm_shuffle_ps(matrix.row[2], fourth, 0x44);
    __m128 origin = _mm_load_ps(&world.m_Translate.x);
    PackedVector cdHigh = _mm_shuffle_ps(matrix.row[2], fourth, 0xee);
    inv.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
    inv.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
    inv.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
    __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(origin, origin, 0xff));
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), origin);
    __m128 offset = inv.rotate(negative);
    offset = _mm_mul_ps(offset, reciprocal);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    __m128 translated = _mm_shuffle_ps(offset, offset, 0x27);

    result.rotation = inv;
    _mm_store_ps(&result.translate.x, translated);
  }
  AlignedPoint apply(const NiPoint3 &p) const {
    AlignedPoint offset(translate);
    return rotation.apply(p) * scale + offset;
  }
};
struct BGSExplosionData {
  char effectsAndProjectile[0x44];
  float force;
};
class BGSExplosion {
public:
  BGSExplosionData *GetData();
};
class EffectSetting {
public:
  char effectState[0xe8];
  BGSExplosion *explosion;
};
class EffectItem {
public:
  char magnitudeAreaDuration[0x10];
  EffectSetting *pEffectSetting;
};
struct NiAVObject {
  char hierarchyAndLocalTransform[0x70];
  NiTransform world;
};
extern void AIProcess_KnockExplosion(AIProcess *self, Actor *apActor, const NiPoint3 &aSourceLocation, float afMagnitude);

// The reference calls use the primary virtual table, including the hidden point results.
struct ReferenceMethods {
  void *before3D[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
  void *beforeBounds[6];
  NiPoint3 *(*GetBoundMin)(TESObjectREFR *, NiPoint3 *);
  NiPoint3 *(*GetBoundMax)(TESObjectREFR *, NiPoint3 *);
};
static inline ReferenceMethods *Methods(TESObjectREFR *ref) {
  return *reinterpret_cast<ReferenceMethods **>(ref);
}
static inline float GetHeight(TESObjectREFR *ref) {
  NiPoint3 high, low;
  const NiPoint3 &maxBound = *Methods(ref)->GetBoundMax(ref, &high);
  return maxBound.z - Methods(ref)->GetBoundMin(ref, &low)->z;
}

class MagicCaster;
struct MagicCasterMethods {
  void *beforeCaster[13];
  TESObjectREFR *(*GetCaster)(MagicCaster *);
};
extern SettingT<GameSettingCollection> fMagicExplosionPowerMax, fMagicExplosionPowerMin;
class MagicCaster {
public:
  MagicCasterMethods *methods;
  void ExplodeActor(Actor *apTargetActor, NiPoint3 aSourceLoc, EffectItem *apDominantEffect);
};
// src: PC_PDB_2019 0x140c65870
void MagicCaster::ExplodeActor(Actor *apTargetActor, NiPoint3 aSourceLoc, EffectItem *apDominantEffect) {
  float height = GetHeight(apTargetActor);
  NiPoint3 target(apTargetActor->data.Location);
  target.z += height * 0.75f;
  float power;
  if (apDominantEffect && apDominantEffect->pEffectSetting && apDominantEffect->pEffectSetting->explosion)
    power = apDominantEffect->pEffectSetting->explosion->GetData()->force;
  else
    power = 0.0f;
  if (power > fMagicExplosionPowerMax.uValue.f)
    power = fMagicExplosionPowerMax.uValue.f;
  if (power > fMagicExplosionPowerMin.uValue.f) {
    AIProcess_KnockExplosion(apTargetActor->pCurrentProcess, apTargetActor, aSourceLoc, power);
  } else if (power > 0.0f) {
    TESObjectREFR *caster = methods->GetCaster(this);
    if (caster) {
      NiAVObject *root = Methods(caster)->Get3D(caster);
      if (root) {
        PackedTransform t;
        PackedTransform::inverse(root->world, t);
        t.apply(aSourceLoc);
        t.apply(target);
      }
    }
  }
}
}   // namespace ns_MagicCaster_ExplodeActor
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140c66130  game/magic/MagicCaster.cpp:1933
namespace ns_MagicCaster_CheckCast {
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).
class MagicItem;

namespace MagicSystem {
enum CannotCastReason { NOCAST_OK };
}

class MagicCaster
{
public:
    virtual bool CheckCast(MagicItem*, bool, float* afEffectStrength, MagicSystem::CannotCastReason* apReason, bool);
};

// src: PC_PDB_2019 0x140c66130
bool MagicCaster::CheckCast(MagicItem*, bool, float* afEffectStrength, MagicSystem::CannotCastReason* apReason, bool)
{
    if (afEffectStrength) {
        *afEffectStrength = 1.0f;
    }
    if (apReason) {
        *apReason = MagicSystem::NOCAST_OK;
    }
    return true;
}
}   // namespace ns_MagicCaster_CheckCast

// @f4 0x140c66160  game/magic/MagicCaster.cpp:2093


// src: PC_PDB_2019 0x140c66160
Actor* MagicCaster::GetCasterAsActor() const
{
    return NULL;
}

// @f4 0x140c66170  game/magic/MagicCaster.cpp:2099
namespace ns_MagicCaster_GetCasterObjectReference {
class Actor : public TESObjectREFR {};

class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;   // slot 14
};

// src: PC_PDB_2019 0x140c66170
TESObjectREFR* MagicCaster::GetCasterObjectReference(Actor** appCasterActor) const
{
    TESObjectREFR* pobj = GetCasterStatsObject();
    if (appCasterActor) {
        *appCasterActor = GetCasterAsActor();
    }
    if (!pobj) {
        return GetCasterAsActor();
    }
    return pobj;
}
}   // namespace ns_MagicCaster_GetCasterObjectReference

// @f4 0x140c661e0  game/magic/MagicCaster.cpp:1902
class MagicItem;

namespace MagicSystem {
enum CannotCastReason : int;
}


// src: PC_PDB_2019 0x140c661e0
unsigned int MagicCaster::GetMagicCasterFormID()
{
    TESObjectREFR* pobj = GetCasterObjectReference(NULL);
    if (pobj) {
        return pobj->GetFormID();
    }
    return 0;
}

// @f4 0x140c66210  game/magic/MagicCaster.cpp:1912
class MagicCaster_GetMagicCasterByNumericID_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void* GetValue(int32_t which); // 0x3e0
};

class MagicCaster_GetMagicCasterByNumericID_Holder
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual MagicCaster_GetMagicCasterByNumericID_Target* GetTarget(); // 0x198
};

MagicCaster_GetMagicCasterByNumericID_Holder* TESForm_GetFormByNumericID(); // the current holder

// Reasoned: value 4 of the current holder's target, or NULL.
void* MagicCaster_GetMagicCasterByNumericID()
{
    MagicCaster_GetMagicCasterByNumericID_Holder* holder = TESForm_GetFormByNumericID();
    if (holder)
    {
        MagicCaster_GetMagicCasterByNumericID_Target* target = holder->GetTarget();
        if (target)
            return target->GetValue(4);
    }
    return NULL;
}

// @f4 0x140c66260  game/magic/MagicCaster.cpp:121
namespace ns_MagicCaster_SetCurrentSpell {
class Actor;
class MagicItem;
class MagicTarget;
class NiNode;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    enum State { NO_SPELL, REQUEST, CHARGE, READY, CAST, RELEASE, FIND_TARGETS, ERR_SPELL_DISABLED, ERR_ALREADY_CASTING, ERR_CANNOT_CAST };

    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();   // slot 21

    void SetCurrentSpell(MagicItem* apSpell);

    char pad08[0x20];
    MagicItem* pCurrentSpell;   // 0x28
    State eState;               // 0x30
    float fCastingTimer;        // 0x34
    float fCurrentSpellCost;    // 0x38
    float fMagnitudeOverride;   // 0x3C
    float fNextTargetUpdate;    // 0x40
};

// src: PC_PDB_2019 0x140c66260
void MagicCaster::SetCurrentSpell(MagicItem* apSpell)
{
    pCurrentSpell = apSpell;
    if (apSpell) {
        SetCastingTimerForCharge();
    } else {
        fNextTargetUpdate = 0.0f;
        fCastingTimer = 0.0f;
        fCurrentSpellCost = 1.0f;
    }
    eState = NO_SPELL;
    SetCurrentSpellImpl(apSpell);
}
}   // namespace ns_MagicCaster_SetCurrentSpell

// @f4 0x140c662c0  game/magic/MagicCaster.cpp:139
namespace ns_MagicCaster_SetCurrentSpellImpl {
class MagicItem;

class MagicCaster
{
public:
    virtual void SetCurrentSpellImpl(MagicItem*);
};

// src: PC_PDB_2019 0x140c662c0
void MagicCaster::SetCurrentSpellImpl(MagicItem*)
{
}
}   // namespace ns_MagicCaster_SetCurrentSpellImpl

// @f4 0x140c66310  game/magic/MagicCaster.cpp:2127
namespace ns_MagicCaster_SetDesiredTarget {
enum { HANDLE_REF_COUNT_MASK = 0x3ff };

extern uint32_t DAT_1438cce04;   // the bits of the null handle

template <uint32_t Bits, uint32_t GenBits>
class BSUntypedPointerHandle;

template <class T, class Handle>
class BSPointerHandle
{
public:
    static const BSPointerHandle DAT_1438cce04;   // the null handle

    BSPointerHandle() : iBits(ns_MagicCaster_SetDesiredTarget::DAT_1438cce04) {}
    BSPointerHandle(const BSPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    uint32_t iBits;   // 0x0
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static ObjectRefHandle CreateHandle(T* apPtr);
};

inline ObjectRefHandle GetHandle(TESObjectREFR* apRefr)
{
    if (!(apRefr->m_uiRefCount & HANDLE_REF_COUNT_MASK)) {
        return ObjectRefHandle::DAT_1438cce04;
    }
    const ObjectRefHandle& rhandle = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRefr);
    return rhandle;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();

    void SetDesiredTarget(TESObjectREFR* apDesiredTarget);

    char pad08[0x18];
    ObjectRefHandle hDesiredTarget;   // 0x20
};

// src: PC_PDB_2019 0x140c66310
void MagicCaster::SetDesiredTarget(TESObjectREFR* apDesiredTarget)
{
    hDesiredTarget = apDesiredTarget ? GetHandle(apDesiredTarget) : ObjectRefHandle();
}
}   // namespace ns_MagicCaster_SetDesiredTarget

// @f4 0x140c66390  game/magic/MagicCaster.cpp:465
namespace ns_MagicCaster_SelectSpell {
class Actor;
class MagicItem;
class MagicTarget;
class NiNode;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();   // slot 18

    void SelectSpell();
};

// src: PC_PDB_2019 0x140c66390
void MagicCaster::SelectSpell()
{
    SelectSpellImpl();
}
}   // namespace ns_MagicCaster_SelectSpell

// @f4 0x140c663a0  game/magic/MagicCaster.cpp:471

// src: PC_PDB_2019 0x140c663a0
void MagicCaster::SelectSpellImpl()
{
}

// @f4 0x140c663b0  game/magic/MagicCaster.cpp:477
namespace ns_MagicCaster_DeselectSpell {
class BSSoundHandle
{
public:
    unsigned int iSoundID;   // 0x0
    bool bAssumeSuccess;     // 0x4
    unsigned char eState;    // 0x5

    bool Stop();
};

class Actor;
class MagicItem;
class MagicTarget;
class NiNode;

namespace MagicSystem {
enum CannotCastReason : int;
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

class MagicCaster
{
public:
    enum State { NO_SPELL, REQUEST, CHARGE, READY, CAST, RELEASE, FIND_TARGETS, ERR_SPELL_DISABLED, ERR_ALREADY_CASTING, ERR_CANNOT_CAST };

    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();   // slot 19

    void DeselectSpell();
    void FinishCast();

    BSSoundHandle* hSounds;     // 0x08 (the array's data pointer)
    char pad10[0x18];
    MagicItem* pCurrentSpell;   // 0x28
    State eState;               // 0x30
};

// src: PC_PDB_2019 0x140c663b0
void MagicCaster::DeselectSpell()
{
    if (pCurrentSpell) {
        InterruptCastImpl(true);
        hSounds[MagicSystem::ESSID_CHARGE].Stop();
        hSounds[MagicSystem::ESSID_READY_LOOP].Stop();
        hSounds[MagicSystem::ESSID_CAST_LOOP].Stop();
        eState = ERR_CANNOT_CAST;
        SpellCast(false, 0, NULL);
        FinishCast();
    }
    DeselectSpellImpl();
}
}   // namespace ns_MagicCaster_DeselectSpell

// @f4 0x140c66430  game/magic/MagicCaster.cpp:485
namespace ns_MagicCaster_DeselectSpellImpl {
class MagicCaster
{
public:
    virtual void DeselectSpellImpl();
};

// src: PC_PDB_2019 0x140c66430
void MagicCaster::DeselectSpellImpl()
{
}
}   // namespace ns_MagicCaster_DeselectSpellImpl

// @f4 0x140c66440  game/magic/MagicCaster.cpp:2113
namespace ns_MagicCaster_SetCastingTimerForCharge {
class MagicItem;
class Actor : public TESObjectREFR {};

// MagicItem::GetChargeTime, slot 120.
inline float GetChargeTime(MagicItem* apSpell) { return (*reinterpret_cast<float (***)(MagicItem*)>(apSpell))[120](apSpell); }

class MagicFormulas
{
public:
    static float CalcDualCastingTime(ActorValueOwner*, float afSingleCastingTime);
};

class MagicTarget;
class NiNode;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;   // slot 23

    char pad08[0x20];
    MagicItem* pCurrentSpell;   // 0x28
    char pad30[0x4];
    float fCastingTimer;        // 0x34
};

// src: PC_PDB_2019 0x140c66440
void MagicCaster::SetCastingTimerForCharge()
{
    if (pCurrentSpell) {
        fCastingTimer = GetChargeTime(pCurrentSpell);
        if (GetIsDualCasting()) {
            fCastingTimer = MagicFormulas::CalcDualCastingTime(GetCasterAsActor(), fCastingTimer);
        }
    }
}
}   // namespace ns_MagicCaster_SetCastingTimerForCharge

// @f4 0x140c664b0  game/magic/MagicCaster.cpp:2149
namespace MagicSystem {
float GetMagicCasterTargetUpdateInterval();
}


// src: PC_PDB_2019 0x140c664b0
void MagicCaster::SetNextTargetUpdate()
{
    const float castingTimer = fCastingTimer;
    fNextTargetUpdate = MagicSystem::GetMagicCasterTargetUpdateInterval() + castingTimer;
}

// @f4 0x140c664f0  game/magic/MagicCaster.cpp:2311
namespace ns_MagicCaster_GetCastingSource {
namespace MagicSystem {
enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT, CASTING_SOURCE_COUNT };
}

class MagicCaster
{
public:
    virtual MagicSystem::CastingSource GetCastingSource() const;
};

// src: PC_PDB_2019 0x140c664f0
MagicSystem::CastingSource MagicCaster::GetCastingSource() const
{
    return MagicSystem::LEFT_HAND;
}
}   // namespace ns_MagicCaster_GetCastingSource

// @f4 0x140c66500  game/magic/MagicCaster.cpp:2030
namespace ns_MagicCaster_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = aValue;
                const uint32_t uiSize = m_size + sizeof(T);
                if (uiSize > m_capacity)
                    ExpandBuffer(uiSize);
                *(T*)(m_buffer + m_size) = copy;
                m_size = uiSize;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];       // 18 BGSSaveLoadFormHeader
    TESForm* pForm;             // 28
};

class MagicItem;

// src: PC_PDB_2019
class MagicCaster
{
public:
    // src: PC_PDB_2019
    enum State
    {
        STATE_NONE = 0,
    };

    virtual ~MagicCaster();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 25

    uint8_t hSounds[0x20 - 0x08];               // 08 BSTArray<BSSoundHandle>
    ObjectRefHandle hDesiredTarget;             // 20
    MagicItem* pCurrentSpell;                   // 28
    State eState;                               // 30
    float fCastingTimer;                        // 34
    float fCurrentSpellCost;                    // 38
    float fMagnitudeOverride;                   // 3c
    float fNextTargetUpdate;                    // 40
    float fProjectileTimer;                     // 44
};

// src: PC_PDB_2019 0x140c66500
void MagicCaster::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveDataEndian(&eState, 4, 4, 0);
    apSaveGameBuffer->SaveFormID((const TESForm*)pCurrentSpell, 0);
    apSaveGameBuffer->Write(fCastingTimer);
    apSaveGameBuffer->Write(fCurrentSpellCost);
    HandlePointer<TESObjectREFR> spdesiredTarget = LookupHandle(hDesiredTarget);
    apSaveGameBuffer->SaveFormID(spdesiredTarget.m_pointer, 0);
    if (spdesiredTarget.m_pointer)
        spdesiredTarget.m_pointer->DecRefCount();
    apSaveGameBuffer->Write(fProjectileTimer);
}
}   // namespace ns_MagicCaster_SaveGame

// @f4 0x140c66630  game/magic/MagicCaster.cpp:2018
namespace ns_MagicCaster_LoadGame {
template <int V0, int V1>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;   // 0x0
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

class MagicItem : public ::TESForm {};

class TESForm
{
public:
    static ::TESForm* GetFormByNumericID(unsigned int aiSearchID) throw();
};

class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
    bool LoadFormID(unsigned int& aiFormID) throw();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle) throw();
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

class MagicCaster
{
public:
    enum State : int;

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    char pad08[0x18];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;   // 0x20
    MagicItem* pCurrentSpell;   // 0x28
    State eState;               // 0x30
    float fCastingTimer;        // 0x34
    float fCurrentSpellCost;    // 0x38
    char pad3c[0x8];
    float fProjectileTimer;     // 0x44
};

// src: PC_PDB_2019 0x140c66630
void MagicCaster::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&eState, 4, 4);
    {
        unsigned int iformID = 0;
        apLoadGameBuffer->LoadFormID(iformID);
        pCurrentSpell = dynamic_cast<MagicItem*>(TESForm::GetFormByNumericID(iformID));
    }
    apLoadGameBuffer->LoadDataEndian(&fCastingTimer, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fCurrentSpellCost, 4, 4);
    apLoadGameBuffer->LoadFormID(hDesiredTarget);
    apLoadGameBuffer->LoadDataEndian(&fProjectileTimer, 4, 4);
}
}   // namespace ns_MagicCaster_LoadGame

// @f4 0x140c66700  game/magic/MagicCaster.cpp:2042
namespace ns_MagicCaster_FinishLoadGame {
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class MagicItem;
class MagicTarget;
class NiNode;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource : int;
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void PrepareSound(MagicSystem::SoundID, MagicItem*);   // slot 28

    char pad08[0x20];
    MagicItem* pCurrentSpell;   // 0x28
};

// src: PC_PDB_2019 0x140c66700
void MagicCaster::FinishLoadGame(BGSLoadFormBuffer*)
{
    MagicItem* pspell = pCurrentSpell;
    if (pspell) {
        for (int eid = 0; eid <= MagicSystem::ESSID_CAST_LOOP; ++eid) {
            PrepareSound(static_cast<MagicSystem::SoundID>(eid), pspell);
        }
    }
}
}   // namespace ns_MagicCaster_FinishLoadGame

// @f4 0x140c668d0  game/magic/MagicCaster.cpp:2365
namespace ns_MagicCaster_GetSoundHandle {
class BSSoundHandle
{
public:
    unsigned int iSoundID;   // 0x0
    bool bAssumeSuccess;     // 0x4
    unsigned char eState;    // 0x5

};

namespace MagicSystem {
enum SoundID : int;
}

class MagicCaster
{
public:
    BSSoundHandle& GetSoundHandle(MagicSystem::SoundID aeID);

    char pad00[0x8];
    BSSoundHandle* hSounds;   // 0x08 (the array's data pointer)
};

// src: PC_PDB_2019 0x140c668d0
BSSoundHandle& MagicCaster::GetSoundHandle(MagicSystem::SoundID aeID)
{
    return hSounds[static_cast<uint32_t>(aeID)];
}
}   // namespace ns_MagicCaster_GetSoundHandle

// @f4 0x140c668f0  game/magic/MagicCaster.cpp:2172
class MagicItem;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource : int;
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}


// src: PC_PDB_2019 0x140c668f0
void MagicCaster::PrepareCastingSounds(MagicItem* apSpell)
{
    for (int eid = 0; eid <= MagicSystem::ESSID_CAST_LOOP; ++eid) {
        PrepareSound(static_cast<MagicSystem::SoundID>(eid), apSpell);
    }
}

// @f4 0x140c66940  game/magic/MagicCaster.cpp:2219
namespace ns_MagicCaster_StopCastingSounds {
class BSSoundHandle
{
public:
    unsigned int iSoundID;   // 0x0
    bool bAssumeSuccess;     // 0x4
    unsigned char eState;    // 0x5

    bool Stop();
};

namespace MagicSystem {
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

class MagicCaster
{
public:
    void StopCastingSounds();

    char pad00[0x8];
    BSSoundHandle* hSounds;   // 0x08 (the array's data pointer)
};

// src: PC_PDB_2019 0x140c66940
void MagicCaster::StopCastingSounds()
{
    for (uint32_t eid = 0; static_cast<int>(eid) <= MagicSystem::ESSID_CAST_LOOP; ++eid) {
        hSounds[eid].Stop();
    }
}
}   // namespace ns_MagicCaster_StopCastingSounds

// @f4 0x140c66980  game/magic/MagicCaster.cpp:2182
namespace ns_MagicCaster_PrepareSound {
// src: PC_PDB_2019 0x140c66980
//
// MagicCaster::PrepareSound: looks up the sound the current spell makes for one
// of the magic system's sound ids, releases the handle the caster kept for that
// id, and starts the sound on the caster's reference so it follows it.
//
// Only the engine types this function touches are declared below, with the
// layouts the pack gives and the virtual tables of the executable.

namespace MagicSystem
{
enum SoundID
{
	kSoundID_None = 0
};
}

class BGSSoundDescriptorForm;
class EffectSetting;
class TESObjectREFR;

// The interface the audio manager starts a sound from. The per-playback data it
// can carry along is nested in it.
class BSISoundDescriptor
{
public:
	struct ExtraResolutionData;

	virtual void Reserved00();
	virtual void DoResolve();
	virtual void DoMultiResolve();
};

// A running sound: the handle id plus its flags.
class BSSoundHandle
{
public:
	bool Release(bool abFadeOut);
	void SetObjectToFollow(NiAVObject* apObject);

	uint32_t uiHandle;   // +0
	uint32_t uiFlags;    // +4
};

// The audio manager. Only the one query this function makes is declared.
class BSAudioManager
{
public:
	float GetListenerDistance(const NiPoint3& arPosition) const;
	bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor,
	                    float afDistance, unsigned int auiType, BSISoundDescriptor::ExtraResolutionData* apExtraData);
};

// BSAudioManager::QPlatformInstance
BSAudioManager* BSAudioManager_QInstance();


// A sound descriptor that is also a form: the descriptor interface sits after
// the form header.
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
};

// The magic item's effect setting; its sound table is what PrepareSound reads.
class EffectSetting
{
public:
	BGSSoundDescriptorForm* GetSound(MagicSystem::SoundID aeID) const;
};

// The spell being cast.
class MagicItem
{
public:
	EffectSetting* GetAVEffect();
};

// The engine's dynamic array: the allocator's block comes first, the element
// count last. Only the element access this function makes is declared here; the
// shared header owns the allocator and the count.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// A pointer handle the caster keeps for its desired target.
struct BSPointerHandle
{
	uint64_t m_handle;
};

// A reference in the world. The table is walked by the reference's own
// interface; the node accessor this function calls sits at 0x460, and the
// position its 3D is measured from at 0xd0.
class TESObjectREFR
{
public:
	virtual void Reserved000();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void Reserved005();
	virtual void Reserved006();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void Reserved050();
	virtual void Reserved051();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void Reserved076();
	virtual void Reserved077();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void Reserved112();
	virtual void Reserved113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual NiAVObject* Load3D(bool abBackground);
	virtual void Release3DRelatedData();
	virtual void Set3D(NiAVObject* apNode, bool abBackground);
	virtual bool ShouldBackgroundClone() const;
	virtual void IsReadyForAttach();
	virtual NiAVObject* Get3D() const;
	virtual NiAVObject* Get3D(bool abBackground) const;
};

// The position a reference's 3D sits at; the members before it are not part of
// what this function reads.
inline NiPoint3& PositionOf(TESObjectREFR* apRefr)
{
	return *(NiPoint3*)((char*)apRefr + 0xd0);
}

class MagicCaster
{
public:
	virtual ~MagicCaster();
	virtual void Update(float afTime);
	virtual void CastSpellImmediate();
	virtual MagicTarget* FindTouchTarget();
	virtual void RequestCastImpl();
	virtual void StartChargeImpl();
	virtual void StartReadyImpl();
	virtual void StartCastImpl();
	virtual void FinishCastImpl();
	virtual void InterruptCastImpl();
	virtual void SpellCast();
	virtual void CheckCast();
	virtual TESObjectREFR* GetCasterRefr();
	virtual void PrepareSound(MagicSystem::SoundID aeID, MagicItem* apSpell);

	BSTArray<BSSoundHandle, BSTArrayHeapAllocator> hSounds;   // +8
	BSPointerHandle hDesiredTarget;                           // +0x20
	MagicItem* pCurrentSpell;                                 // +0x28
};

void MagicCaster::PrepareSound(MagicSystem::SoundID aeID, MagicItem* apSpell)
{
	MagicItem* pSpell = apSpell ? apSpell : pCurrentSpell;
	EffectSetting* pEffect = pSpell ? pSpell->GetAVEffect() : NULL;
	BGSSoundDescriptorForm* pSound = pEffect ? pEffect->GetSound(aeID) : NULL;

	BSSoundHandle& hSound = hSounds[aeID];
	hSound.Release(true);

	TESObjectREFR* pRefr = GetCasterRefr();
	if (pSound && pRefr)
	{
		float fDistance = BSAudioManager_QInstance()->GetListenerDistance(PositionOf(pRefr));
		BSAudioManager_QInstance()->GetSoundHandle(hSound, *pSound, fDistance, 0, NULL);
		hSound.SetObjectToFollow(pRefr->Get3D());
	}
}
}   // namespace ns_MagicCaster_PrepareSound

// @f4 0x140c66a70  game/magic/MagicCaster.cpp:2233
namespace ns_MagicCaster_PlaySound {
class BSSoundHandle
{
public:
    unsigned int iSoundID;   // 0x0
    bool bAssumeSuccess;     // 0x4
    unsigned char eState;    // 0x5

    bool IsValid() const;
    bool IsPlaying() const;
    bool Play();
    bool SetPosition(const NiPoint3& arPos);
    bool Stop();
};

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class MagicItem;
class MagicTarget;
class NiNode;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource : int;
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void PrepareSound(MagicSystem::SoundID, MagicItem*);   // slot 28

    void PlaySound(MagicSystem::SoundID aeID);

    BSSoundHandle* hSounds;   // 0x08 (the array's data pointer)
};

// src: PC_PDB_2019 0x140c66a70
void MagicCaster::PlaySound(MagicSystem::SoundID aeID)
{
    BSSoundHandle& handle = hSounds[static_cast<uint32_t>(aeID)];
    if (!handle.IsValid()) {
        PrepareSound(aeID, NULL);
    }
    if (handle.IsValid()) {
        if (handle.IsPlaying()) {
            handle.Stop();
        }
        handle.SetPosition(GetCasterStatsObject()->data.Location);
        handle.Play();
    }
}
}   // namespace ns_MagicCaster_PlaySound

// @f4 0x140c66b20  game/magic/MagicCaster.cpp:2258
namespace ns_MagicCaster_ReleaseSound {
struct MagicCaster {
    uintptr_t header;
    uint64_t* hSounds_pBuffer;
    void ReleaseSound(uint32_t index);
};

extern bool BSSoundHandle_IsValid(const uint64_t* handle);
extern bool BSSoundHandle_Release(uint64_t* handle, bool release);

void MagicCaster::ReleaseSound(uint32_t aeID)
{
    if (BSSoundHandle_IsValid(&hSounds_pBuffer[aeID])) {
        BSSoundHandle_Release(&hSounds_pBuffer[aeID], true);
    }
}
}   // namespace ns_MagicCaster_ReleaseSound

// @f4 0x140c66b90  game/magic/MagicCaster.cpp:213
namespace ns_MagicCaster_StartCharge {
class MagicItem;

namespace MagicSystem {
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

class MagicCaster
{
public:
    enum State { NO_SPELL, REQUEST, CHARGE, READY, CAST, RELEASE, FIND_TARGETS, ERR_SPELL_DISABLED, ERR_ALREADY_CASTING, ERR_CANNOT_CAST };

    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();   // slot 5

    void StartCharge();
    void PlaySound(MagicSystem::SoundID aeID);

    char pad08[0x28];
    State eState;   // 0x30
};

// src: PC_PDB_2019 0x140c66b90
void MagicCaster::StartCharge()
{
    eState = CHARGE;
    if (StartChargeImpl()) {
        PlaySound(MagicSystem::ESSID_CHARGE);
    }
}
}   // namespace ns_MagicCaster_StartCharge

// @f4 0x140c66bd0  game/magic/MagicCaster.cpp:224
namespace ns_MagicCaster_StartReady {
class Actor;
class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

class MagicCaster
{
public:
    enum State { NO_SPELL, REQUEST, CHARGE, READY, CAST, RELEASE, FIND_TARGETS, ERR_SPELL_DISABLED, ERR_ALREADY_CASTING, ERR_CANNOT_CAST };

    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();   // slot 6

    void StartReady();
    void PlaySound(MagicSystem::SoundID aeID);

    char pad08[0x28];
    State eState;   // 0x30
};

// src: PC_PDB_2019 0x140c66bd0
void MagicCaster::StartReady()
{
    eState = READY;
    StartReadyImpl();
    if (eState == READY) {
        PlaySound(MagicSystem::ESSID_READY_LOOP);
    }
}
}   // namespace ns_MagicCaster_StartReady

// @f4 0x140c66c10  game/magic/MagicCaster.cpp:237
namespace ns_MagicCaster_StartCast {
class Actor;
class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CastingType { CONSTANT_EFFECT, FIRE_AND_FORGET, CONCENTRATION, CASTING_COUNT };
}

// MagicItem::GetCastingType, slot 105.
inline MagicSystem::CastingType GetCastingType(MagicItem* apSpell) { return (*reinterpret_cast<MagicSystem::CastingType (***)(MagicItem*)>(apSpell))[105](apSpell); }

class MagicCaster
{
public:
    enum State { NO_SPELL, REQUEST, CHARGE, READY, CAST, RELEASE, FIND_TARGETS, ERR_SPELL_DISABLED, ERR_ALREADY_CASTING, ERR_CANNOT_CAST };

    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();   // slot 7

    void StartCast();

    char pad08[0x20];
    MagicItem* pCurrentSpell;   // 0x28
    State eState;               // 0x30
    char pad34[0x10];
    float fProjectileTimer;     // 0x44
};

// src: PC_PDB_2019 0x140c66c10
void MagicCaster::StartCast()
{
    eState = CAST;
    if (GetCastingType(pCurrentSpell) == MagicSystem::CONCENTRATION) {
        fProjectileTimer = 0.0f;
    }
    StartCastImpl();
}
}   // namespace ns_MagicCaster_StartCast

// @f4 0x140c66dd0  game/magic/MagicCaster.cpp:2136
namespace ns_MagicCaster_GetDefaultProjectileOrigin {
class Actor;
class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}
class NiNode : public NiAVObject {};

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();   // slot 15

    void GetDefaultProjectileOrigin(NiPoint3& arResult, TESObjectREFR* apCasterREFR);
};

// src: PC_PDB_2019 0x140c66dd0
void MagicCaster::GetDefaultProjectileOrigin(NiPoint3& arResult, TESObjectREFR* apCasterREFR)
{
    if (!apCasterREFR) {
        apCasterREFR = GetCasterObjectReference(NULL);
    }
    NiNode* pnode = GetMagicNode();
    if (pnode) {
        arResult = pnode->m_kWorld.m_Translate;
    } else if (apCasterREFR) {
        arResult = apCasterREFR->data.Location;
    }
}
}   // namespace ns_MagicCaster_GetDefaultProjectileOrigin

// @f4 0x140c67c60  game/magic/MagicCaster.cpp:1723
namespace ns_MagicCaster_TestProjectilePlacement {
class BGSProjectile;

class EffectSetting
{
public:
    char pad000[0xE0];
    BGSProjectile* projectileBase;  // E0
    char pad0E8[0xF4 - 0xE8];
    int32_t delivery;  // F4
};

class EffectItem
{
public:
    float magnitude;               // 00
    uint32_t area;                 // 04
    uint32_t duration;             // 08
    EffectSetting* effectSetting;  // 10
};

class bhkPickData
{
public:
    bool HasHit() const;

    char pad000[0xAC];
    uint32_t collisionFilterInfo;  // AC
    char pad0B0[0xDE - 0xB0];
    bool ignoreHit;  // DE
};

class MagicCaster
{
protected:
    static bool TestProjectilePlacement(const EffectItem& effect, const bhkPickData& pickData);
};

// src: PC_PDB_2019 0x140c67c60
bool MagicCaster::TestProjectilePlacement(const EffectItem& arEffect, const bhkPickData& arPickData)
{
    const EffectSetting* setting = arEffect.effectSetting;
    if (setting->delivery == 4 && setting->projectileBase) {
        if (arPickData.ignoreHit || !arPickData.HasHit()) {
            return false;
        }
        int32_t layer = arPickData.collisionFilterInfo & 0x7F;
        switch (layer) {
        case 17:
        case 13:
        case 1:
            return true;
        }
        return false;
    }
    return true;
}
}   // namespace ns_MagicCaster_TestProjectilePlacement

// @f4 0x140c67cd0  game/magic/MagicCaster.cpp:895


// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).
// src: PC_PDB_2019 0x140c67cd0
void MagicCaster::AdjustActiveEffect(ActiveEffect* apActiveEffect, float afEffectStrength, bool abAdjustOnlyHostileEffectiveness)
{
    if (apActiveEffect) {
        apActiveEffect->Adjust(afEffectStrength, abAdjustOnlyHostileEffectiveness);
    }
}

// @f4 0x140c67cf0  game/magic/MagicCaster.cpp:2264
namespace ns_MagicCaster_PlayReleaseSound {
// Plays a caster's release sounds for a spell and sends the casting detection event: a concentration spell plays its
// cast loop, and the release too when the player casts it; any other spell plays its release.
// Paired with the matched Skyrim SE source of the same function (skyrim_decomp, CC0); Fallout 4's body differs and
// is written from the game's code.


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (enum and enumerator names)
namespace MagicSystem
{
    enum CastingType
    {
        CONSTANT_EFFECT = 0,
        FIRE_AND_FORGET = 1,
        CONCENTRATION = 2
    };

    enum SoundID
    {
        ESSID_DRAWSHEATHE_LPM = 0,
        ESSID_CHARGE = 1,
        ESSID_READY_LOOP = 2,
        ESSID_RELEASE = 3,
        ESSID_CAST_LOOP = 4,
        ESSID_HIT = 5
    };
}

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;  // the player's reference

// src: RTTI (MagicItem); slots 01-68 named by their offset, GetCastingType (69) from the PDB
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void unknown270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void unknown290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual MagicSystem::CastingType GetCastingType() const = 0;  // src: PDB 1.10.155 (function name)
};

// src: RTTI (MagicCaster); slots 01-0C named by their offset, GetCasterAsActor (0D) from the PDB
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual Actor* GetCasterAsActor() const;  // src: PDB 1.10.155 (function name)

    void PlaySound(MagicSystem::SoundID sound);  // MagicCaster::PlaySound (src: PDB 1.10.155)
    void SendCastingDetectionEvent(MagicItem* spell);            // MagicCaster::SendCastingDetectionEvent (src: PDB 1.10.155)

    void PlayReleaseSound(MagicItem* spell);
};

// src: PDB 1.10.155 (function name)
void MagicCaster::PlayReleaseSound(MagicItem* apSpell)
{
    bool playRelease = true;
    if (apSpell->GetCastingType() == MagicSystem::CONCENTRATION) {
        PlaySound(MagicSystem::ESSID_CAST_LOOP);
        Actor* caster = GetCasterAsActor();
        playRelease = caster && caster == TESObjectREFR_pPlayerRefr;
    }
    if (playRelease) {
        PlaySound(MagicSystem::ESSID_RELEASE);
    }
    SendCastingDetectionEvent(apSpell);
}
}   // namespace ns_MagicCaster_PlayReleaseSound

// @f4 0x140c686b0  game/magic/MagicCaster.cpp:499
namespace ns_MagicCaster_FindTargetsInAreaFunctor_ctor {
class Actor;
class MagicItem;
class MagicTarget;
class NiPoint3;
class Projectile;
class TESBoundObject;
class TESObjectREFR;
class EffectItem
{
public:
    int GetArea() const;
};

namespace MagicSystem {
enum CannotCastReason : int;
}

extern float DAT_14372d328;   // the setting fMagicUnitsPerFoot

class MagicCaster
{
public:
    struct FindTargetsInAreaFunctor
    {
        FindTargetsInAreaFunctor(MagicCaster& arCaster, MagicTarget* apTarget, bool abLoadCast, EffectItem* apEffectItem, EffectItem* apDominantEffect, MagicItem* apSpell,
                                 TESBoundObject* apSource, float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster,
                                 const NiPoint3& arExplosionLocation, bool abSkipAreaCheck, Projectile* apProjectile);

        MagicCaster& rCaster;                        // 0x0
        MagicTarget* pTarget;                        // 0x8
        EffectItem* pEffectItem;                     // 0x10
        EffectItem* pDominantEffect;                 // 0x18
        MagicItem* pSpell;                           // 0x20
        TESBoundObject* pSource;                     // 0x28
        Actor* pActorCaster;                         // 0x30
        float fEffectivenessMult;                    // 0x38
        const NiPoint3& rLocation;                   // 0x40
        float fAreaSq;                               // 0x48
        Projectile* pProjectile;                     // 0x50
        unsigned int uiTargetCount;                  // 0x58
        bool bLoadCast;                              // 0x5C
        bool bAdjustOnlyHostileEffectiveness;        // 0x5D
        bool bTargetLocationEffectAppliedToCaster;   // 0x5E
        bool bSkipAreaCheck;                         // 0x5F
        bool bProjectileCollision;                   // 0x60
    };

    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;   // slot 13
};

// src: PC_PDB_2019 0x140c686b0
MagicCaster::FindTargetsInAreaFunctor::FindTargetsInAreaFunctor(MagicCaster& arCaster, MagicTarget* apTarget, bool abLoadCast, EffectItem* apEffectItem, EffectItem* apDominantEffect,
                                                                MagicItem* apSpell, TESBoundObject* apSource, float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness,
                                                                bool abTargetLocationEffectAppliedToCaster, const NiPoint3& arExplosionLocation, bool abSkipAreaCheck,
                                                                Projectile* apProjectile)
    : rCaster(arCaster),
      pTarget(apTarget),
      pEffectItem(apEffectItem),
      pDominantEffect(apDominantEffect),
      pSpell(apSpell),
      pSource(apSource),
      fEffectivenessMult(afEffectivenessMult),
      rLocation(arExplosionLocation),
      pProjectile(apProjectile),
      uiTargetCount(0),
      bLoadCast(abLoadCast),
      bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostileEffectiveness),
      bTargetLocationEffectAppliedToCaster(abTargetLocationEffectAppliedToCaster),
      bSkipAreaCheck(abSkipAreaCheck),
      bProjectileCollision(false)
{
    const float unitsPerFoot = DAT_14372d328;
    const float area = apEffectItem->GetArea() * unitsPerFoot;
    fAreaSq = area * area;
    pActorCaster = rCaster.GetCasterAsActor();
}
}   // namespace ns_MagicCaster_FindTargetsInAreaFunctor_ctor

// @f4 0x140c68a80  game/magic/MagicCaster.cpp:553
namespace ns_MagicCaster_PostCreationCallback_ctor {
class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;
class MagicTarget;
class NiPoint3;
class Projectile;
class TESObjectREFR;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    struct PostCreationCallback
    {
        PostCreationCallback(MagicCaster& arCaster, bool abLoadCast, EffectItem* apEffectItem, EffectItem* apDominantEffect, float afEffectivenessMult,
                             bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster, const NiPoint3& arExplosionLocation, Projectile* apProjectile);
        virtual ~PostCreationCallback();
        virtual void ModifyActiveEffect(ActiveEffect* apActiveEffect);

        MagicCaster& rCaster;                        // 0x8
        EffectItem* pEffectItem;                     // 0x10
        EffectItem* pDominantEffect;                 // 0x18
        Actor* pActorCaster;                         // 0x20
        Projectile* pProjectile;                     // 0x28
        float fEffectivenessMult;                    // 0x30
        const NiPoint3& rLocation;                   // 0x38
        bool bLoadCast;                              // 0x40
        bool bAdjustOnlyHostileEffectiveness;        // 0x41
        bool bTargetLocationEffectAppliedToCaster;   // 0x42
        bool bProjectileCollision;                   // 0x43
        bool bDualCasting;                           // 0x44
    };

    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;   // slot 13
};

// src: PC_PDB_2019 0x140c68a80
MagicCaster::PostCreationCallback::PostCreationCallback(MagicCaster& arCaster, bool abLoadCast, EffectItem* apEffectItem, EffectItem* apDominantEffect, float afEffectivenessMult,
                                                        bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster, const NiPoint3& arExplosionLocation,
                                                        Projectile* apProjectile)
    : rCaster(arCaster),
      pEffectItem(apEffectItem),
      pDominantEffect(apDominantEffect),
      pProjectile(apProjectile),
      fEffectivenessMult(afEffectivenessMult),
      rLocation(arExplosionLocation),
      bLoadCast(abLoadCast),
      bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostileEffectiveness),
      bTargetLocationEffectAppliedToCaster(abTargetLocationEffectAppliedToCaster),
      bProjectileCollision(false),
      bDualCasting(false)
{
    pActorCaster = rCaster.GetCasterAsActor();
}
}   // namespace ns_MagicCaster_PostCreationCallback_ctor

// @f4 0x140c68c20  game/magic/MagicCaster.cpp:2317
namespace ns_CastPermanentMagicFunctor_operator_call {
namespace BSContainer {
enum ForEachResult { Stop, Continue, SkipChildren };
}

class MagicItem;
class TESBoundObject;
class TESObjectREFR;

namespace MagicUtilities {
struct QuickReleaseParameters
{
    MagicItem* pSpell;                                                    // 0x0
    TESObjectREFR* pTarget;                                               // 0x8
    TESBoundObject* pSource;                                              // 0x10
    void (*pSuccessCallback)(MagicItem&, TESObjectREFR*, unsigned int);   // 0x18
    unsigned int SuccessCallbackPayload;                                  // 0x20
    bool LoadCast;                                                        // 0x24
};
}

class TESObjectREFR
{
public:
    void QuickRelease(const MagicUtilities::QuickReleaseParameters& arParams);
};

class Actor;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;   // slot 14
};

class CastPermanentMagicFunctor
{
public:
    BSContainer::ForEachResult operator()(MagicItem* apItemToCast);
    bool ShouldCast(MagicItem* apItemToCast) const;

    MagicCaster& rCaster;                                                 // 0x0
    TESObjectREFR* pDesiredTarget;                                        // 0x8
    void (*pSuccessCallback)(MagicItem&, TESObjectREFR*, unsigned int);   // 0x10
    unsigned char ucSingleInclusion;                                      // 0x18
    unsigned char ucSingleExclusion;                                      // 0x19
    bool bLoadCast : 1;                                                   // 0x1A
    bool bPerformed : 1;
    bool bSuccess : 1;
};

// src: PC_PDB_2019 0x140c68c20
BSContainer::ForEachResult CastPermanentMagicFunctor::operator()(MagicItem* apItemToCast)
{
    MagicUtilities::QuickReleaseParameters params;
    if (ShouldCast(apItemToCast)) {
        TESObjectREFR* pcasterRef = rCaster.GetCasterObjectReference(NULL);
        if (pcasterRef) {
            params.pSpell = apItemToCast;
            params.pTarget = pDesiredTarget;
            params.pSource = NULL;
            params.SuccessCallbackPayload = 0;
            params.pSuccessCallback = pSuccessCallback;
            params.LoadCast = bLoadCast;
            pcasterRef->QuickRelease(params);
        }
        bPerformed = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CastPermanentMagicFunctor_operator_call

// @f4 0x140c68ca0  game/magic/MagicCaster.cpp:2335
namespace ns_CastPermanentMagicFunctor_ShouldCast {
// True when the reference passes MagicItem_IsPermanent and its value from virtual slot 103 equals the required value
// (+0x18), or, when no value is required, differs from the excluded one (+0x19). 0xff in either byte means "none"
// (14). Real names unknown.

class MagicItem
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk50();
    virtual void Unk51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk82();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk94();
    virtual void Unk95();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual uint32_t GetKind();   // slot 103
};

bool MagicItem_IsPermanent(MagicItem* reference);

struct KindFilter
{
    bool Accepts(MagicItem* reference) const;

    uint32_t GetRequired() const { return required == 0xff ? 14 : required; }
    uint32_t GetExcluded() const { return excluded == 0xff ? 14 : excluded; }

    char unk00[0x18];
    uint8_t required;   // 18
    uint8_t excluded;   // 19
};

bool KindFilter::Accepts(MagicItem* apItemToCast) const
{
    if (apItemToCast && MagicItem_IsPermanent(apItemToCast)) {
        uint32_t kind = apItemToCast->GetKind();
        uint32_t requiredKind = GetRequired();
        uint32_t excludedKind = GetExcluded();
        if (kind == requiredKind || (requiredKind == 14 && kind != excludedKind))
            return true;
    }
    return false;
}
}   // namespace ns_CastPermanentMagicFunctor_ShouldCast

// @f4 0x140c68d30  game/ai/AIProcess.h:1380
namespace ns_MagicCaster_lambda_366084ac_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MagicCaster_lambda_366084ac_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_MagicCaster_lambda_366084ac_operator_call

// @f4 0x140c68d60  game/ai/AIProcess.h:1395
namespace ns_MagicCaster_lambda_63b842c0_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MagicCaster_lambda_63b842c0_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_MagicCaster_lambda_63b842c0_operator_call

// @f4 0x140c68e80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicCaster_lambda_817c5312_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MagicCaster_lambda_817c5312_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MagicCaster_lambda_817c5312_operator_call

// @f4 0x140c68f00  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MagicCaster_lambda_f9411829_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140c68f80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MagicCaster_lambda_a33d9f8c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MagicCaster_lambda_a33d9f8c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MagicCaster_lambda_a33d9f8c_operator_call

// @f4 0x140c69010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicCaster_lambda_cddf3ba0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicCaster_lambda_cddf3ba0_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicCaster_lambda_cddf3ba0_operator_call

// @f4 0x140c69060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicCaster_lambda_cddf3ba0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicCaster_lambda_cddf3ba0_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicCaster_lambda_cddf3ba0_helper_func_cdecl

// @f4 0x140c690e0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MagicCaster_lambda_2d22699f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140c69100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicCaster_lambda_2d22699f_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool MagicCaster_lambda_2d22699f_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MagicCaster_lambda_2d22699f_helper_func_cdecl

// @f4 0x140c69150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicCaster_lambda_88029055_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicCaster_lambda_88029055_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicCaster_lambda_88029055_operator_call

// @f4 0x140c691a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MagicCaster_lambda_88029055_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MagicCaster_lambda_88029055_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MagicCaster_lambda_88029055_helper_func_cdecl

// @f4 0x140c69260  game/ai/AIProcess.h:1441
namespace ns_MagicCaster_lambda_e2ba4da9_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int MagicCaster_lambda_e2ba4da9_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_MagicCaster_lambda_e2ba4da9_operator_call

// @f4 0x140c692a0  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int MagicCaster_lambda_4e93d8f7_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x140c692e0  game/ai/AIProcess.h:1441
namespace ns_MagicCaster_lambda_5de3dc32_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int MagicCaster_lambda_5de3dc32_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_MagicCaster_lambda_5de3dc32_operator_call

// @f4 0x140c69320  bscore/bstarrayalg.h:197
extern "C" bool Projectile_FindMatchingProjectileFunctor_operator_call(void* a, void* b, void* c);

struct Cls {
    void** data;
    uint64_t unk08;
    uint32_t count;
};

extern "C" uint32_t Find_FindMatchingProjectileFunctor(Cls* self, void* key, uint32_t start, void* value)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    for (uint32_t i = start; i < count && idx == 0xFFFFFFFF; ++i) {
        if (Projectile_FindMatchingProjectileFunctor_operator_call(value, &self->data[i], key)) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x140c694d0  bscore/BSTArray.h:676
class Item;

class ItemVisitor
{
public:
    uint32_t MagicCaster_FindTargetsInAreaFunctor_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_MagicCaster(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_MagicCaster(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->MagicCaster_FindTargetsInAreaFunctor_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x140c69540  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_6aec5a6b {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int MagicCaster_lambda_6aec5a6b_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_6aec5a6b(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = MagicCaster_lambda_6aec5a6b_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_6aec5a6b

// @f4 0x140c695b0  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_6aec5a6b {
class TESObjectREFR;

void BSTArray_ForEach_lambda_6aec5a6b(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_6aec5a6b();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_6aec5a6b()
{
    unk18++;
    BSTArray_ForEach_lambda_6aec5a6b(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_6aec5a6b

// @f4 0x140c695d0  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_6aec5a6b {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_6aec5a6b(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_6aec5a6b(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_6aec5a6b

// @f4 0x140c69610  shared/magic/EffectSetting.h:192
struct EffectSetting_ForEachCastingSound_PrepareSoundFunctor_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void EffectSetting_ForEachCastingSound_PrepareSoundFunctor(EffectSetting_ForEachCastingSound_PrepareSoundFunctor_Struct* self)
{
    int32_t index = 0;
    do {
        void* obj = self->unk00;
        void* arg = self->unk08;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, int32_t, void*);
        Func func = reinterpret_cast<Func>(vtable[0x1C]);
        func(obj, index, arg);
        ++index;
    } while (index <= 4);
}

// @f4 0x140c69650  shared/magic/EffectSetting.h:192
namespace ns_EffectSetting_ForEachCastingSound_ReleaseSoundFunctor {
struct SlotEntry
{
    uint64_t value;
};

bool BSSoundHandle_IsValid(SlotEntry* entry);
void BSSoundHandle_Release(SlotEntry* entry, uint8_t flag);

struct MagicCaster
{
    uint8_t    unk00[8];
    SlotEntry* hSounds_pBuffer;
};

struct ReleaseSoundFunctor
{
    MagicCaster* rCaster;

    void EffectSetting_ForEachCastingSound_ReleaseSoundFunctor();
};

void ReleaseSoundFunctor::EffectSetting_ForEachCastingSound_ReleaseSoundFunctor()
{
    int i = 0;
    do
    {
        MagicCaster* t = rCaster;
        SlotEntry* e = t->hSounds_pBuffer + static_cast<uint32_t>(i);
        if (BSSoundHandle_IsValid(e))
            BSSoundHandle_Release(t->hSounds_pBuffer + static_cast<uint32_t>(i), 1);
        ++i;
    } while (i <= 4);
}
}   // namespace ns_EffectSetting_ForEachCastingSound_ReleaseSoundFunctor

// @f4 0x140c696c0  shared/magic/EffectSetting.h:192
namespace ns_EffectSetting_ForEachCastingSound_StopSoundFunctor {
uint64_t BSSoundHandle_Stop(uint64_t, uint64_t);

uint64_t EffectSetting_ForEachCastingSound_StopSoundFunctor(uint64_t functor)
{
    uint32_t loopValue1 = 0;
    for (;;) {
        const uint64_t value161 = *reinterpret_cast<const uint64_t*>(functor);
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(value161 + 0x8);
        const uint64_t callResult271 = BSSoundHandle_Stop(value191 + (static_cast<uint64_t>(loopValue1) * 8), value191);
        loopValue1 = (loopValue1 + 1);
        if (static_cast<int32_t>(loopValue1) <= static_cast<int32_t>(4)) {
            continue;
        } else {
            return callResult271;
        }
    }
}
}   // namespace ns_EffectSetting_ForEachCastingSound_StopSoundFunctor

// @f4 0x140c69700  bsmain/bspointerhandlesmartpointer.h:69
extern "C" {
    void BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(void* param1, void* param2);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSPointerHandleSmartPointer_ctor_MagicCaster(TargetObject* self, void* unk_arg1) {
    self->unk_field_0 = nullptr;
    BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(unk_arg1, self);
    return self;
}

// @f4 0x140c69840  gamebryo/corelibs/nimain/nismartpointer.h:143
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& NiPointer_Projectile_operator_assign_MagicCaster(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}

// @f4 0x140c698b0  game/magic/MagicCaster.cpp:2159
namespace ns_PrepareSoundFunctor_operator_call {
namespace BSContainer {
enum ForEachResult { Stop, Continue, SkipChildren };
}

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class MagicItem;
class MagicTarget;
class NiNode;
class TESObjectREFR;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource : int;
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference(Actor**) const;
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem*);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool);
    virtual void SaveGame(BGSSaveFormBuffer*);
    virtual void LoadGame(BGSLoadFormBuffer*);
    virtual void FinishLoadGame(BGSLoadFormBuffer*);
    virtual void PrepareSound(MagicSystem::SoundID, MagicItem*);   // slot 28
};

class PrepareSoundFunctor
{
public:
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;

    MagicCaster& rCaster;   // 0x0
    MagicItem* pSpell;      // 0x8
};

// src: PC_PDB_2019 0x140c698b0
BSContainer::ForEachResult PrepareSoundFunctor::operator()(MagicSystem::SoundID aeID) const
{
    rCaster.PrepareSound(aeID, pSpell);
    return BSContainer::Continue;
}
}   // namespace ns_PrepareSoundFunctor_operator_call

// @f4 0x140c698e0  game/magic/MagicCaster.cpp:104
namespace ns_ReleaseSoundFunctor_operator_call {
namespace BSContainer {
enum ForEachResult { Stop, Continue, SkipChildren };
}

namespace MagicSystem {
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}


class MagicCaster
{
public:
    char pad00[0x8];
    BSSoundHandle* hSounds;   // 0x8 (the array's data pointer)
};

class ReleaseSoundFunctor
{
public:
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;

    MagicCaster& rCaster;   // 0x0
};

// src: PC_PDB_2019 0x140c698e0
BSContainer::ForEachResult ReleaseSoundFunctor::operator()(MagicSystem::SoundID aeID) const
{
    MagicCaster& caster = rCaster;
    if (caster.hSounds[static_cast<uint32_t>(aeID)].IsValid()) {
        caster.hSounds[static_cast<uint32_t>(aeID)].Release(true);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ReleaseSoundFunctor_operator_call

// @f4 0x140c69930  game/magic/MagicCaster.cpp:2210
namespace ns_StopSoundFunctor_operator_call {
namespace BSContainer {
enum ForEachResult { Stop, Continue, SkipChildren };
}

namespace MagicSystem {
enum SoundID { ESSID_DRAWSHEATHE_LPM, ESSID_CHARGE, ESSID_READY_LOOP, ESSID_RELEASE, ESSID_CAST_LOOP, ESSID_HIT, ESSID_COUNT };
}

class BSSoundHandle
{
public:
    bool Stop();

    unsigned int iSoundID;   // 0x0
    bool bAssumeSuccess;     // 0x4
    unsigned char eState;    // 0x5
};

class MagicCaster
{
public:
    char pad00[0x8];
    BSSoundHandle* hSounds;   // 0x8 (the array's data pointer)
};

class StopSoundFunctor
{
public:
    BSContainer::ForEachResult operator()(MagicSystem::SoundID aeID) const;

    MagicCaster& rCaster;   // 0x0
};

// src: PC_PDB_2019 0x140c69930
BSContainer::ForEachResult StopSoundFunctor::operator()(MagicSystem::SoundID aeID) const
{
    rCaster.hSounds[static_cast<uint32_t>(aeID)].Stop();
    return BSContainer::Continue;
}
}   // namespace ns_StopSoundFunctor_operator_call

// @f4 0x140c69960
namespace ns_ActorTargetCheck_scalar_deleting_dtor_MagicCaster {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGetActorsFilter@ProcessLists@@)
class ProcessLists {
public:
    class GetActorsFilter {
    public:
        virtual ~GetActorsFilter() {}
    };
};

// src: RTTI (.?AVActorTargetCheck@@)
class ActorTargetCheck : public ProcessLists::GetActorsFilter {
public:
    virtual ~ActorTargetCheck() {}
};

// src: RTTI (slot 0 of ActorTargetCheck's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorTargetCheck* object, unsigned int flags)
{
    object->ActorTargetCheck::~ActorTargetCheck();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActorTargetCheck_scalar_deleting_dtor_MagicCaster

// @f4 0x140c699b0
namespace ns_ProcessLists_GetActorsFilter_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGetActorsFilter@ProcessLists@@)
class ProcessLists {
public:
    class GetActorsFilter {
    public:
        virtual ~GetActorsFilter() {}
    };
};

// src: RTTI (slot 0 of ProcessLists::GetActorsFilter's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ProcessLists::GetActorsFilter* object, unsigned int flags)
{
    object->ProcessLists::GetActorsFilter::~GetActorsFilter();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ProcessLists_GetActorsFilter_scalar_deleting_dtor

// @f4 0x140c69a00
namespace ns_MagicCaster_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MagicCaster;

void MagicCaster_dtor(MagicCaster* object);  // MagicCaster's destructor

// src: RTTI (slot 0 of MagicCaster's vtable, .?AVMagicCaster@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MagicCaster* object, unsigned int flags)
{
    MagicCaster_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MagicCaster_scalar_deleting_dtor

// @f4 0x140c69a60
namespace ns_MagicCaster_PostCreationCallback_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MagicTarget_IPostCreationModification_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MagicCaster_PostCreationCallback_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MagicTarget_IPostCreationModification_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MagicCaster_PostCreationCallback_scalar_deleting_dtor

// @f4 0x140c69b30  bshavok/bhkCharacterController.h:565
class CFilter
{
public:
    CFilter();

    unsigned int GetGroup() const { return uiFilter >> 16; }

    unsigned int uiFilter;   // 0x0
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject
{
public:
    unsigned int GetCollisionGroup() const;
};

// The group is the upper half of the filter.
// src: PC_PDB_2019 0x140c69b30
unsigned int bhkCharacterController::GetCollisionGroup() const
{
    return GetCollisionFilterInfo().GetGroup();
}

// @f4 0x140c69b80  bsmain/bspointerhandlemanager.h:460
namespace ns_BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster {
// src: PC_PDB_2019 0x140c69b80
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};


// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};


struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace ns_BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster

// @f4 0x140c69cd0  game/magic/MagicCaster.cpp:1950
namespace ns_ActorTargetCheck_IsValid_MagicCaster {
class NiAVObject;
class NiPoint3;
class Actor
{
public:
    // TESObjectREFR::Get3D, slot 140.
    NiAVObject* Get3D() { return (*reinterpret_cast<NiAVObject* (***)(Actor*)>(this))[140](this); }
    bool GetGhost() const;
};

class MagicCaster
{
public:
    static bool RunExplosionLOSPick(const NiPoint3& arLocation, Actor* apTarget);
};

class ActorTargetCheck
{
public:
    virtual ~ActorTargetCheck();
    virtual bool IsValid(Actor* apActor);

    const NiPoint3& rExplosionLocation;   // 0x8
    Actor* pCaster;                       // 0x10
    bool bIgnoreLOS;                      // 0x18
};

// src: PC_PDB_2019 0x140c69cd0
bool ActorTargetCheck::IsValid(Actor* apActor)
{
    if (apActor && apActor->Get3D() && !apActor->GetGhost() && apActor != pCaster) {
        if (!bIgnoreLOS && !MagicCaster::RunExplosionLOSPick(rExplosionLocation, apActor)) {
            return false;
        }
        return true;
    }
    return false;
}
}   // namespace ns_ActorTargetCheck_IsValid_MagicCaster

// @f4 0x140c69ed0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void operator_delete_array(void* ptr);
}

struct SoundHandle {
    SoundHandle() : soundID(0xffffffffu), assumeSuccess(false), state(0) {}
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t startIndex, uint32_t count) {
        SoundHandle* p = static_cast<SoundHandle*>(data) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) SoundHandle();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x140c69ed0
bool Arr::SetSize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(SoundHandle));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(SoundHandle));
        }
        if (ok) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_SetSize

// @f4 0x140c6a020  bshavok/bhkWorld.h:770
namespace ns_bhkPickData_SetStartDirectionLen {
extern float fBS2HkScaleSC_MagicCaster; // fBS2HkScaleSC

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir;
		dir.setXYZ_W(direction, fraction);
		dir.zeroIfTrue(dir.equalZero());
		hkVector4f invDir;
		invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
		int mask = dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
		invDir.setInt24W(mask);
		m_direction = dir;
		m_invDirection = invDir;
	}

	__forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		setDirection(direction, fraction);
		m_origin = origin;
	}
};

class hknpCollisionFilter;
class hknpRayCastQuery
{
public:
	hknpCollisionFilter* m_filter_m_storage;
	void* unk08;
	void* m_filterData_m_userData_m_storage;
	void* unk18;
	hkcdRay m_ray;
};

class bhkPickData
{
public:
	hknpRayCastQuery npCastQuery;

	void SetStartDirectionLen(NiPoint3 const& arStart, NiPoint3 const& arDir, float afLen);
};

// src: PC_PDB_2019 0x140c6a020
void bhkPickData::SetStartDirectionLen(NiPoint3 const& arStart, NiPoint3 const& arDir, float afLen)
{
	hkVector4f dir;
	dir.m_quad.m128_f32[0] = arDir.x;
	dir.m_quad.m128_f32[1] = arDir.y;
	dir.m_quad.m128_f32[2] = arDir.z;
	dir.m_quad.m128_f32[3] = 0.0f;

	hkVector4f start;
	start.m_quad.m128_f32[0] = arStart.x * fBS2HkScaleSC_MagicCaster;
	start.m_quad.m128_f32[1] = arStart.y * fBS2HkScaleSC_MagicCaster;
	start.m_quad.m128_f32[2] = arStart.z * fBS2HkScaleSC_MagicCaster;
	start.m_quad.m128_f32[3] = 0.0f;

	hkSimdFloat32 len;
	len.m_real = _mm_set1_ps(afLen * fBS2HkScaleSC_MagicCaster);
	npCastQuery.m_ray.setOriginDirection(start, dir, len);
}
}   // namespace ns_bhkPickData_SetStartDirectionLen

// @f4 0x140c6a130  shared/magic/MagicItem.h:223
namespace ns_MagicItem_UsesFixedCastDuration {
class MagicItem
{
public:
    // Slot 109.
    float GetFixedCastDuration() const { return (*reinterpret_cast<float (***)(const MagicItem*)>(const_cast<MagicItem*>(this)))[109](this); }
    bool UsesFixedCastDuration(float* apfCastDurationOut) const;
};

// src: PC_PDB_2019 0x140c6a130
bool MagicItem::UsesFixedCastDuration(float* apfCastDurationOut) const
{
    const float fcd = GetFixedCastDuration();
    if (apfCastDurationOut) {
        *apfCastDurationOut = fcd;
    }
    return fcd > 0.0f;
}
}   // namespace ns_MagicItem_UsesFixedCastDuration

// @f4 0x142a96a50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MagicCaster {
extern float DEG_1_MagicCaster;
extern float real_41700000;
extern float DEG_15_MagicCaster;

void init_DEG_15_MagicCaster()
{
	DEG_15_MagicCaster = real_41700000 * DEG_1_MagicCaster;
}
}   // namespace ns_init_DEG_15_MagicCaster

// @f4 0x142a96a70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MagicCaster {
extern float DEG_TO_RAD_MagicCaster;
extern float DEG_1_MagicCaster;

void init_DEG_1_MagicCaster()
{
    DEG_1_MagicCaster = DEG_TO_RAD_MagicCaster;
}
}   // namespace ns_init_DEG_1_MagicCaster

// @f4 0x142a96a90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MagicCaster[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MagicCaster()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MagicCaster, 0);
}

// @f4 0x142a96b00  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_MagicCaster;
extern float fBS2HkScaleSC_MagicCaster;

float init_bhkConvert_fBS2HkScaleSC_MagicCaster()
{
    fBS2HkScaleSC_MagicCaster = 1.0f / fHk2BSScaleSC_MagicCaster;
    return 1.0f / fHk2BSScaleSC_MagicCaster;
}

// @f4 0x142a96c00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicCaster {
extern float DEG_15_MagicCaster;
extern float fMaxAngleToConsiderForwardC_MagicCaster;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicCaster()
{
    fMaxAngleToConsiderForwardC_MagicCaster = DEG_15_MagicCaster;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MagicCaster

// @f4 0x142a96c20  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MagicCaster {
extern float DEG_15_MagicCaster;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_MagicCaster;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MagicCaster()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_MagicCaster = DEG_15_MagicCaster;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MagicCaster

// @f4 0x142a96c40  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MagicCaster {
extern float DEG_1_MagicCaster;
extern float fSmallAngleS_MagicCaster;

void init_Movement_Constants_fSmallAngleS_MagicCaster()
{
    fSmallAngleS_MagicCaster = DEG_1_MagicCaster;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MagicCaster

// @f4 0x142a96c60  bspathfinding/MovementDefines.h:208
extern float DEG_1_MagicCaster;
extern float fSmallAngleSpeedS_MagicCaster;

void init_Movement_Constants_fSmallAngleSpeedS_MagicCaster()
{
    fSmallAngleSpeedS_MagicCaster = DEG_1_MagicCaster;
}

// @f4 0x142a96c80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicCaster {
extern float fBS2HkScaleSC_MagicCaster;
extern float vBS2HkScaleSC_MagicCaster;
extern float vBS2HkScaleSC_m128_f32_1_MagicCaster;
extern float vBS2HkScaleSC_m128_f32_2_MagicCaster;

void init_bhkConvert_vBS2HkScaleSC_MagicCaster()
{
	vBS2HkScaleSC_MagicCaster = fBS2HkScaleSC_MagicCaster;
	vBS2HkScaleSC_m128_f32_1_MagicCaster = fBS2HkScaleSC_MagicCaster;
	vBS2HkScaleSC_m128_f32_2_MagicCaster = fBS2HkScaleSC_MagicCaster;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MagicCaster

// @f4 0x142a96cb0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MagicCaster {
extern float fHk2BSScaleSC_MagicCaster;
extern float vHk2BSScaleSC_MagicCaster;
extern float vHk2BSScaleSC_m128_f32_1_MagicCaster;
extern float vHk2BSScaleSC_m128_f32_2_MagicCaster;

void init_bhkConvert_vHk2BSScaleSC_MagicCaster()
{
	vHk2BSScaleSC_MagicCaster = fHk2BSScaleSC_MagicCaster;
	vHk2BSScaleSC_m128_f32_1_MagicCaster = fHk2BSScaleSC_MagicCaster;
	vHk2BSScaleSC_m128_f32_2_MagicCaster = fHk2BSScaleSC_MagicCaster;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MagicCaster

// @f4 0x142bd5470
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MagicCaster()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
