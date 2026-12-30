// Functions of game/ai/combat/ChainExplosion in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSIntrusiveRefCounted.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include "BSScrapArray.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/Projectile.h"
#include "types/TESObjectCELL.h"
#include "types/CombatController.h"

// @f4 0x140d20330  game/ai/combat/ChainExplosion.cpp:95
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ChainExplosion_dtor {
#define BSTARRAY_SPECIAL_MEMBERS


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
    char pad[0x58];
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
struct BeamProjectileImpactEvent;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};



class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    virtual ~TESObjectREFR();
    char pad60[0x110 - 0x60];
};

class Projectile : public TESObjectREFR
{
public:
    char pad110[0x278 - 0x110];
    BSTEventSource<BeamProjectileImpactEvent> BeamImpactEventSource;
};

class Explosion : public TESObjectREFR
{
public:
    virtual ~Explosion();
    char pad110[0x600 - 0x110];
};


class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }
    T* pPtr;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BGSProjectile;
class MagicItem;
namespace MagicSystem { enum CastingSource { kLeftHand }; }

class ChainExplosion : public Explosion, public BSTEventSink<BeamProjectileImpactEvent>
{
public:
    virtual ~ChainExplosion();

    NiPoint3 NextProjectileOrigin;
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> hPastTargetsA;
    BSPointerHandle<Actor> hCurrentTarget;
    BSPointerHandle<Projectile> hProjectile;
    BGSProjectile* pOriginalProjectileBase;
    MagicItem* pSpell;
    BGSObjectInstanceT<TESObjectWEAP> SourceWeapon;
    MagicSystem::CastingSource eCastingSource;
    float fTimer;
    float fEffectiveness;
    float fProjectilePower;
    bool bWaiting;
};

ChainExplosion::~ChainExplosion()
{
    NiPointer<Projectile> spprojectile;
    BSPointerHandleManagerInterface<Projectile, HandleManager>::GetSmartPointer(hProjectile, spprojectile);
    if (spprojectile)
        spprojectile->BeamImpactEventSource.UnregisterSink(this);
}
}   // namespace ns_ChainExplosion_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140d20550  game/ai/combat/ChainExplosion.cpp:411
namespace ns_ChainExplosion_SaveGame {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned auiMinSize);
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *self, const void *apData,
                          unsigned auiSize, unsigned auiElementSize,
                          unsigned aiUnusuedMetaDataArg);
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void *aHandle, void *spSmartPointerOut);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *self, const TESForm *apForm,
                          unsigned aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer *self, unsigned aiVariableValue);
template <class T> struct HeldForm {
  T *form;
  explicit HeldForm(T *value) : form(value) {}
  ~HeldForm() {
    if (form)
      form->DecRefCount();
  }
};
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *Buffer;
  unsigned iBufferSize, iBufferPosition;
  template <class T>
  void Save(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes != sizeof(T)) {
      BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(T), flags);
      return;
    }
    T value = *source;
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      BGSSaveGameBuffer_ExpandBuffer(this, end);
    *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
    iBufferPosition = end;
  }
  template <class T>
  void SaveHandle(unsigned handle, bool (*resolve)(void *, void *)) {
    T *held = 0;
    resolve(&handle, &held);
    HeldForm<T> owned(held);
    BGSSaveGameBuffer_SaveFormID_TESForm(this, owned.form, 0);
  }
};
struct ActorHandleArray : BSTArrayHeapAllocator, BSTArrayBase {};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class Explosion;
extern void Explosion_SaveGame(Explosion *, BGSSaveFormBuffer *);
extern bool BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(void *, void *);
class Explosion {
public:
  virtual void SaveGame(BGSSaveFormBuffer *);
private:
  char explosionState[1528];
};
class ChainExplosion : public Explosion {
  void *eventSink;
  float NextProjectileOrigin[3];
  ActorHandleArray hPastTargetsA;
  unsigned hCurrentTarget;
  unsigned hProjectile;
  void *pOriginalProjectileBase, *pSpell;
  char SourceWeapon[16];
  unsigned eCastingSource;
  float fTimer, fEffectiveness, fProjectilePower;
  bool bWaiting;
public:
  virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140d20550
void ChainExplosion::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  Explosion_SaveGame(this, apSaveGameBuffer);
  apSaveGameBuffer->Save(&fEffectiveness, sizeof(fEffectiveness));
  apSaveGameBuffer->Save(&fTimer, sizeof(fTimer));
  apSaveGameBuffer->Save(&bWaiting, sizeof(bWaiting));
  apSaveGameBuffer->Save(&fProjectilePower, sizeof(fProjectilePower));
  apSaveGameBuffer->SaveHandle<Actor>(hCurrentTarget, BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange);
  apSaveGameBuffer->SaveHandle<Projectile>(hProjectile, BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster);
  ActorHandleArray *targets = &hPastTargetsA;
  unsigned count = targets ? hPastTargetsA.size : 0;
  BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, count);
  for (unsigned i = 0; i < count; ++i)
    apSaveGameBuffer->SaveHandle<Actor>(static_cast<unsigned *>(targets->data)[static_cast<int>(i)], BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange);
}
}   // namespace ns_ChainExplosion_SaveGame

// @f4 0x140d20990  game/ai/combat/ChainExplosion.cpp:276
namespace ns_ChainExplosion_ProcessEvent {
enum BSEventNotifyControl {
  BSEventNotifyControl_Continue = 0,
  BSEventNotifyControl_Stop = 1
};






template <unsigned int A, unsigned int B> class BSUntypedPointerHandle {
public:
  unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};


template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T> CreateHandle(T *apObject);
  static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T> &arHandle,
                              NiPointer<T> &arSmartPointer);
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  __forceinline unsigned int Add(const T &arItem) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> Functor(this);
    unsigned int uiIndex = AddUninitialized(Functor, capacity, sizeof(T));
    if (uiIndex != 0xffffffff)
      new (&((T *)data)[uiIndex]) T(arItem);
    return uiIndex;
  }
};

struct BeamProjectileImpactEvent {
  class Projectile *pProjectile;
  NiPoint3 ContactPoint;
};

template <class Event> class BSTEventSource;

template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual BSEventNotifyControl ProcessEvent(const Event &arEvt,
                                            BSTEventSource<Event> *apSrc) = 0;
};

template <class Event> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<Event> *apSink);
};

class Explosion {
public:
  virtual ~Explosion();
  char pad8[0x600 - 8];
};

extern "C" float fMagicChainExplosionEffectivenessDelta_uValue_str;
extern "C" BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

class BGSProjectile;
class MagicItem;
class ChainExplosion : public Explosion,
                       public BSTEventSink<BeamProjectileImpactEvent> {
public:
  virtual BSEventNotifyControl
  ProcessEvent(const BeamProjectileImpactEvent &arEvt,
               BSTEventSource<BeamProjectileImpactEvent> *apSrc);

  __forceinline void ChainToNextTarget() {
    fEffectiveness -= fMagicChainExplosionEffectivenessDelta_uValue_str;
    BSPointerHandle<Actor> hNext =
        BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(0);
    hCurrentTarget = hNext;
    if (hCurrentTarget.iHandle != BSUntypedPointerHandle_21_5_hNull.iHandle)
      hPastTargetsA.Add(hCurrentTarget);
  }

  NiPoint3 NextProjectileOrigin;
  char pad614[4];
  BSTArray<BSPointerHandle<Actor> > hPastTargetsA;
  BSPointerHandle<Actor> hCurrentTarget;
  BSPointerHandle<class Projectile> hProjectile;
  BGSProjectile* pOriginalProjectileBase;
  MagicItem* pSpell;
  char SourceWeapon[0x10];
  int eCastingSource;
  float fTimer;
  float fEffectiveness;
  float fProjectilePower;
  bool bWaiting;
};

// src: PC_PDB_2019 0x140d20990
BSEventNotifyControl
ChainExplosion::ProcessEvent(const BeamProjectileImpactEvent &arEvt,
                             BSTEventSource<BeamProjectileImpactEvent> *apSrc) {
  bWaiting = false;
  fTimer = 0.0f;
  NextProjectileOrigin = arEvt.ContactPoint;
  apSrc->UnregisterSink(this);

  BSPointerHandle<Actor> hTarget = hCurrentTarget;
  NiPointer<Actor> sptarget;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hTarget, sptarget);
  if (sptarget) {
    ChainToNextTarget();
  }
  return BSEventNotifyControl_Continue;
}
}   // namespace ns_ChainExplosion_ProcessEvent

// @f4 0x140d20b90  game/ai/combat/ChainExplosion.cpp:344
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ChainExplosion_FindNextTarget {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }

    long refCount;
};

template <class T>
class NiPointer;

class Actor;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }
    BSPointerHandle& operator=(T* object);
    bool operator!=(const BSPointerHandle& other) const { return this->handle != other.handle; }
    operator bool() const;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;   // the null handle


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* object);
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

template <class T, class Handle>
inline BSPointerHandle<T, Handle>& BSPointerHandle<T, Handle>::operator=(T* object)
{
    BSPointerHandle created = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
    this->handle = created.handle;
    return *this;
}

template <class T, class Handle>
inline BSPointerHandle<T, Handle>::operator bool() const
{
    return this->handle != BSUntypedPointerHandle_21_5_hNull;
}

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(BSPointerHandle<T> handle) : m_pObject(0)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(uint32_t count) { InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), count, sizeof(T)); }
    ~BSTArray()
    {
        T* items = static_cast<T*>(this->QBuffer());
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t QSize() const { return size; }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (&(*this)[index]) T(item);
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    BSScrapArray(uint32_t count) : BSTArray<T, BSScrapArrayAllocator>(count) {}
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    float GetDistanceSqFromPoint(const NiPoint3& point) const;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    NiPoint3 location;
    uint32_t unkDC;
};

class Actor : public TESObjectREFR {
public:
    float GetHeight() const;
};

class Explosion : public TESObjectREFR {
public:
    Actor* GetOwnerActor() const;

    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t Collector_m_hits_m_data;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t Collector_spLatentWorld_m_pntr;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t hExplosionDBHandle_pEntry;
    uint64_t unk528;
    uint64_t unk530;
    uint32_t fInnerRadius;
    float radius;
    uint64_t unk540;
    uint64_t TargetList_m_item;
    uint64_t TargetList_m_pkNext;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t spLight_m_pObject;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t spActorCause_pPtr;
    uint64_t pCaster;
    uint64_t WeaponSource_pObject;
    uint64_t WeaponSource_spInstanceData_pPtr;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
};

class ProcessLists {
public:
    class GetActorsFilter {
    public:
        virtual ~GetActorsFilter() {}
        virtual bool IsValid(Actor* actor) = 0;
    };

    void GetActorsWithinRangeOfPointFilter(const NiPoint3& point, float range, BSScrapArray<NiPointer<Actor> >& actors,
        GetActorsFilter& filter) const;
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// The table of live handles.
struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

namespace {
class ActorTargetCheck : public ProcessLists::GetActorsFilter {
public:
    ActorTargetCheck(const NiPoint3& point, Actor* ownerActor, const BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>& targets)
        : origin(&point), owner(ownerActor), pastTargets(&targets)
    {
    }
    virtual bool IsValid(Actor* actor);

    const NiPoint3* origin;
    Actor* owner;
    const BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>* pastTargets;
};
}

class ChainExplosion : public Explosion {
protected:
    bool FindNextTarget();
    void SetCurrentTarget(Actor* actor);

public:
    uint64_t unk600;
    NiPoint3 NextProjectileOrigin;
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> hPastTargetsA;
    BSPointerHandle<Actor> hCurrentTarget;
};

// src: PC_PDB_2019 0x140d20b90
bool ChainExplosion::FindNextTarget()
{
    bool found = false;
    NiPoint3 origin;
    origin.x = location.x;
    origin.y = location.y;
    origin.z = location.z;

    NiPointer<Actor> sptarget(hCurrentTarget);
    if (sptarget) {
        origin.x = sptarget->location.x;
        origin.y = sptarget->location.y;
        origin.z = sptarget->location.z;
        origin.z += sptarget->GetHeight() * 0.5f;
    }

    hCurrentTarget = 0;
    if (hCurrentTarget)
        hPastTargetsA.Add(hCurrentTarget);

    Actor* owner = GetOwnerActor();
    BSScrapArray<NiPointer<Actor> > actorA(4);
    ActorTargetCheck filter(origin, owner, hPastTargetsA);
    BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorsWithinRangeOfPointFilter(origin, radius, actorA, filter);

    if (actorA.QSize()) {
        uint32_t closest = 0;
        float closestDistance = FLT_MAX;
        for (uint32_t i = 0; i < actorA.QSize(); ++i) {
            float distance = actorA[i]->GetDistanceSqFromPoint(origin);
            if (distance >= closestDistance)
                continue;
            closest = i;
            closestDistance = distance;
        }
        SetCurrentTarget(actorA[closest]);
        found = true;
    }
    return found;
}
}   // namespace ns_ChainExplosion_FindNextTarget
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140d20ef0  game/ai/combat/ChainExplosion.cpp:219
namespace ns_ChainExplosion_LaunchProjectile {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &r) : x(r.x), y(r.y), z(r.z) {}
  NiPoint3 &operator=(const NiPoint3 &r) {
    x = r.x;
    y = r.y;
    z = r.z;
    return *this;
  }
};
class Projectile;
struct FormOps {
  void *members[201];
  bool (*isBeam)(Projectile *);
};
class TESForm {
public:
  virtual ~TESForm();
  char formState[24];
  FormOps *Methods() const { return *reinterpret_cast<FormOps *const *>(this); }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  unsigned char referenceData[136];
  TESObjectCELL* parentCell;
};
class Actor : public TESObjectREFR {};
class BGSExplosion;
class Projectile : public TESObjectREFR {
public:
  char state[0x100];
  BGSExplosion* pExplosionType;
  char flight[0x98];
  unsigned __int64 uiFlags;
  char impactState[16];
  char impactEvents;
};
struct BGSProjectileData {
  unsigned iFlags;
  float fGravity, fSpeed;
  bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
};
struct BGSProjectile {
  char formState[192];
  BGSProjectileData Data;
  float GetSpeed() const { return Data.fSpeed; }
};
class InstanceData {
public:
  virtual ~InstanceData();
  long refs;
  char properties[92];
  void *ammo;
};
struct Weapon {
  char state[0x200];
  void *ammo;
};
class BGSObjectInstance {
public:
  Weapon *object;
  InstanceData *instanceData;
  ~BGSObjectInstance() {
    InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refs))
      delete p;
  }
  BGSObjectInstance &operator=(const BGSObjectInstance &);
};
class TESAmmo;
class AlchemyItem;
struct ProjectileLaunchData {
  NiPoint3 Origin, ContactNormal;
  BGSProjectile *pProjectileBase;
  TESObjectREFR *pShooter;
  CombatController* pShooterCombatController;
  BGSObjectInstance FromWeapon;
  void *pFromAmmo;
  unsigned EquipIndex;
  float fZAngle, fXAngle, fYAngle;
  TESObjectREFR *pHomingTarget;
  void *pParentCell, *pSpell;
  unsigned eCastingSource;
  AlchemyItem* pPoison;
  int iArea;
  float fPower, fScale, fConeOfFireRadiusMult;
  int eTargetLimb;
  bool bAlwaysHit, bNoDamageOutsideCombat, bAutoAim, bUseOrigin,
      bDeferInitialization, bTracer, bForceConeOfFire, bIntentionalMiss,
      bAllow3D, bPenetrates, bIgnoreNearCollisions;
  ProjectileLaunchData();
};
template <int N, int A> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() : value(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &p) : value(p.value) {}
};
template <class T, class S = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public S {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &r) : ptr(r.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T> inline NiPointer<T> Resolve(BSPointerHandle<T> h) {
  NiPointer<T> p;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
      static_cast<const BSPointerHandle<T> &>(h), p);
  return p;
}
enum ACTOR_LOS_LOCATION : int;
class CombatUtilities {
public:
  static NiPoint3 GetAngleToProjectedTarget(NiPoint3, TESObjectREFR *, float,
                                            float, ACTOR_LOS_LOCATION);
};
extern BSPointerHandle<Projectile> Projectile_Launch(const ProjectileLaunchData &);
extern void BSTEventSource_BeamProjectileImpactEvent_RegisterSink(void *, void *), Projectile_Initialize(Projectile *);

class MagicItem;
class ChainExplosion {
  char explosion[0x590];
  BSPointerHandle<TESObjectREFR> hOwner;
  char effects[0x6c];
  void *eventSink;
  NiPoint3 NextProjectileOrigin;
  char pastTargets[28];
  BSPointerHandle<Actor> hCurrentTarget;
  BSPointerHandle<Projectile> hProjectile;
  BGSProjectile *pOriginalProjectileBase;
  MagicItem* pSpell;
  BGSObjectInstance SourceWeapon;
  unsigned eCastingSource;
  float fTimer, fEffectiveness, fProjectilePower;
  bool bWaiting;

protected:
  void LaunchProjectile();
};
// src: PC_PDB_2019 0x140d20ef0
void ChainExplosion::LaunchProjectile() {
  if (!pOriginalProjectileBase)
    return;
  NiPointer<Actor> sptarget = Resolve<Actor>(hCurrentTarget);
  NiPointer<TESObjectREFR> spshooter = Resolve<TESObjectREFR>(hOwner);
  ProjectileLaunchData data;
  data.Origin = NextProjectileOrigin;
  data.pHomingTarget = sptarget.ptr;
  data.pProjectileBase = pOriginalProjectileBase;
  data.FromWeapon = SourceWeapon;
  if (SourceWeapon.object) {
    if (SourceWeapon.instanceData)
      data.pFromAmmo = SourceWeapon.instanceData->ammo;
    else
      data.pFromAmmo = SourceWeapon.object->ammo;
  } else
    data.pFromAmmo = 0;
  const BGSProjectileData &projectileData = pOriginalProjectileBase->Data;
  float gravity = projectileData.TestFlag(17) ? 1.0f : projectileData.fGravity;
  Actor *targetActor = sptarget.ptr;
  NiPoint3 angle = CombatUtilities::GetAngleToProjectedTarget(
      NextProjectileOrigin, targetActor, pOriginalProjectileBase->GetSpeed(),
      gravity, static_cast<ACTOR_LOS_LOCATION>(3));
  data.fXAngle = angle.x;
  data.fZAngle = angle.z;
  TESObjectREFR *owner = spshooter.ptr;
  data.pShooter = owner;
  void *cell = targetActor ? targetActor->parentCell
               : owner     ? owner->parentCell
                           : 0;
  data.pParentCell = cell;
  data.pSpell = pSpell;
  data.eCastingSource = eCastingSource;
  data.fPower = fEffectiveness;
  data.bAutoAim = false;
  data.bUseOrigin = true;
  data.bDeferInitialization = true;
  BSPointerHandle<Projectile> hprojectile = Projectile_Launch(data);
  NiPointer<Projectile> spprojectile;
  BSPointerHandleManagerInterface<Projectile, HandleManager>::GetSmartPointer(
      hprojectile, spprojectile);
  Projectile *projectile = spprojectile.ptr;
  if (projectile && projectile->Methods()->isBeam(projectile)) {
    hProjectile = hprojectile;
    projectile->pExplosionType = 0;
    projectile->uiFlags |= 1ui64 << 35;
    BSTEventSource_BeamProjectileImpactEvent_RegisterSink(&projectile->impactEvents, &eventSink);
    Projectile_Initialize(projectile);
    bWaiting = true;
    fTimer = 1.0f;
  }
}
}   // namespace ns_ChainExplosion_LaunchProjectile

// @f4 0x142a9ec60  game/ai/combat/ChainExplosion.cpp:151
namespace ns_init_bChainExplosionDebug {
// src: PC_PDB_2019 0x142a9ec60: bChainExplosionDebug. One definition, two functions: its dynamic initializer 0x142a9ec60 and its atexit
// destructor 0x142bd94a0.
SettingT<INISettingCollection> bChainExplosionDebug("bChainExplosionDebug:Combat", false);
}   // namespace ns_init_bChainExplosionDebug

// @f4 0x142bd94a0
// src: PC_PDB_2019 0x142a9ec60: bChainExplosionDebug. One definition, two functions: its dynamic initializer 0x142a9ec60 and its atexit
// destructor 0x142bd94a0.
SettingT<INISettingCollection> bChainExplosionDebug("bChainExplosionDebug:Combat", false);
