// Functions of game/ai/combat/CombatBehaviorRangedThrow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimeStamp.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>
#include "shared/CombatBehaviorStackFrame.h"
#include "shared/HandleManager.h"
#include "shared/TESObjectWEAP.h"
#include "NiPointer.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/BGSEquipIndex.h"
#include "BSFixedString.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "types/TBO_InstanceData.h"
#include "types/ActionInput.h"
#include "types/CombatBehaviorContextThrow.h"
#include "types/BGSLoadFormBuffer.h"

// @f4 0x140899ba0  game/ai/combat/CombatBehaviorRangedThrow.cpp:94
namespace ns_CombatBehaviorContextThrow_StartThrow {

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class Actor : public TESForm, public BSHandleRefObject
{
};


template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

struct CombatController
{
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

class ActionInput
{
public:
	struct Data
	{
		BGSEquipIndex kEquipIndex;
		Data(BGSEquipIndex akEquipIndex) { kEquipIndex = akEquipIndex; }
	};
};

class CombatAnimation
{
public:
	enum ANIM { ANIM_THROW = 0x14 };
	static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};

extern float AITimer_fTimer;

class AITimeStamp
{
public:
	AITimeStamp(float afTime) : fTime(afTime) {}
	static AITimeStamp GetCurrent() { return AITimeStamp(AITimer_fTimer); }

	float fTime;
};

class CombatProjectileAimController
{
public:
	void StartFiring();
	void IncRefCount();
	void DecRefCount();
};



class CombatBehaviorContextThrow
{
public:
	bool StartThrow();

	NiPointer<CombatProjectileAimController> spAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	BGSEquipIndex EquipIndex;
	AITimeStamp fLastThrowTimeStamp;
};

// src: PC_PDB_2019 0x140899ba0
bool CombatBehaviorContextThrow::StartThrow()
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	bool bResult = CombatAnimation::Execute(spattacker, CombatAnimation::ANIM_THROW, ActionInput::Data(EquipIndex));
	if (bResult && spAimController)
	{
		spAimController->StartFiring();
		fLastThrowTimeStamp = AITimeStamp::GetCurrent();
	}
	return bResult;
}
}   // namespace ns_CombatBehaviorContextThrow_StartThrow

// @f4 0x140899dc0  game/ai/combat/CombatBehaviorRangedThrow.cpp:148
namespace ns_CombatBehaviorContextThrow_CalcThrowChance {

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
	bool ShouldUseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};


template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

struct CombatController
{
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;



extern float AITimer_fTimer;
extern const float real_ff7fffff;
extern const float fCombatRangedThrowChanceMultMin_uValue_str;
extern const float fCombatRangedThrowChanceMultMax_uValue_str;
extern const float fCombatRangedThrowChanceMultInitial_uValue_str;
extern const float fCombatRangedThrowChanceMultTimeMin_uValue_str;
extern const float fCombatRangedThrowChanceMultTimeMax_uValue_str;
extern const float fCombatRangedThrowChanceMultLimited_uValue_str;
extern const float real_3f800000;

class AITimeStamp
{
public:
	float fTime;
};

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);
float CombatAIFormulas_CalcRangedThrowChance(Actor* apActor);

class CombatProjectileAimController
{
public:
	void IncRefCount();
	void DecRefCount();
};



class CombatBehaviorContextThrow
{
public:
	float CalcThrowChance() const;

	NiPointer<CombatProjectileAimController> spAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	BGSEquipIndex EquipIndex;
	AITimeStamp fLastThrowTimeStamp;
};

// src: PC_PDB_2019 0x140899dc0
float CombatBehaviorContextThrow::CalcThrowChance() const
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	float fChance = CombatAIFormulas_CalcRangedThrowChance(spattacker);
	float fTimeMult;
	if (fLastThrowTimeStamp.fTime > real_ff7fffff)
		fTimeMult = MapRangeClamped(AITimer_fTimer - fLastThrowTimeStamp.fTime, fCombatRangedThrowChanceMultTimeMin_uValue_str, fCombatRangedThrowChanceMultTimeMax_uValue_str, fCombatRangedThrowChanceMultMin_uValue_str, fCombatRangedThrowChanceMultMax_uValue_str);
	else
		fTimeMult = fCombatRangedThrowChanceMultInitial_uValue_str;
	fTimeMult *= fChance;
	float fAmmoMult = spattacker.pPointer->ShouldUseAmmo(Weapon) ? fCombatRangedThrowChanceMultLimited_uValue_str : real_3f800000;
	return fAmmoMult * fTimeMult;
}
}   // namespace ns_CombatBehaviorContextThrow_CalcThrowChance

// @f4 0x14089a000  game/ai/combat/CombatBehaviorRangedThrow.cpp:186
namespace ns_CombatBehaviorThrow_Enter {
class TESObjectCELL;


class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  T *operator->() const throw() { return ptr; }
  operator T *() const throw() { return ptr; }

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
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

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  bool IsStartingAttack(BGSEquipIndex aEquipIndex) const throw();
  bool CanThrow(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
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
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char state[0x22];
  bool bCanAttack;
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorStack {
  unsigned char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiSize;
};
struct BehaviorFrame {
  const void *node;
  unsigned stackOffset;
  unsigned state;
};
struct BehaviorFrames {
  CombatBehaviorStack stack;
  unsigned capacity;
  union {
    BehaviorFrame *heap;
    BehaviorFrame local[1];
  };
};
struct ObjectPtr {
  BehaviorFrames *frames;
  unsigned index;
  unsigned depth;
};
class CombatBehaviorThread {
public:
  char stack[0x128];
  ObjectPtr current;
  char pad[0x158 - 0x128 - sizeof(ObjectPtr)];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() throw() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() throw() {
    ObjectPtr current = CombatBehaviorController_pCurrentThread->current;
    BehaviorFrames *frames = current.frames;
    BehaviorFrame *entries =
        (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    return reinterpret_cast<T *>(frames->stack.pBuffer +
                                 entries[current.index].stackOffset);
  }
};

class CombatProjectileAimController {
public:
  virtual ~CombatProjectileAimController() throw();
  virtual void DeleteThis() throw();
  virtual void GetObjectType() throw();
  virtual void SaveGame() throw();
  virtual void LoadGame() throw();
  virtual void Slot05() throw();
  virtual void Slot06() throw();
  virtual void Slot07() throw();
  virtual void Slot08() throw();
  virtual void Slot09() throw();
  virtual bool CheckAim(float afArc) throw();
  bool CheckRange() throw();
};

class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow> {
public:
  CombatProjectileAimController *pAimController;
  char pad08[0x10];
  BGSEquipIndex EquipIndex;
  bool CheckShouldThrow() const throw();
  bool StartThrow() throw();
};
template <class Context> class CombatBehaviorContextAction {};

extern BGSEquipIndex BGSEquipIndex_INVALID;
extern SettingT<GameSettingCollection> fCombatRangedThrowProjectileFiringArc;

class CombatBehaviorThrow
    : public CombatBehaviorContextAction<CombatBehaviorContextThrow> {
public:
  void Enter();
};

// src: PC_PDB_2019 0x14089a000
void CombatBehaviorThrow::Enter() {
  ActorRef spattacker(CurrentController()->Attacker());
  CombatBehaviorContextThrow *context = CombatBehaviorContextThrow::GetContext();
  if (spattacker.actor->IsStartingAttack(BGSEquipIndex_INVALID) ||
      !spattacker.actor->CanThrow(context->EquipIndex) || !context->CheckShouldThrow() ||
      !CurrentController()->pCombatState->bCanAttack ||
      (context->pAimController &&
       (!context->pAimController->CheckRange() ||
        (context->pAimController &&
         !context->pAimController->CheckAim(fCombatRangedThrowProjectileFiringArc.uValue.f)))) ||
      !context->StartThrow()) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorThrow_Enter

// @f4 0x14089a190  game/ai/combat/CombatBehaviorRangedThrow.cpp:206
namespace ns_CombatBehaviorThrow_Update {

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};


enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_15 = 15
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
	ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const;
};


template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

struct CombatController
{
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? BSUntypedPointerHandle_21_5_hNull : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

struct CombatBehaviorStack
{
	char* pDataBuffer;
	uint64_t unk08;
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	uint32_t unk14;
	union
	{
		CombatBehaviorStackFrame* pHeap;
		CombatBehaviorStackFrame kLocal[1];
	};

	CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
	template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct ObjectPtr
{
	CombatBehaviorStack* pStack;
	uint32_t uiIndex;

	template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
	bool GetInitialUpdate() const;
	void Ascend();
	ObjectPtr GetCurrentObject() const { return kCurrentObject; }

	uint8_t pad00[0x128];
	ObjectPtr kCurrentObject;
	uint8_t pad138[0x20];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class CombatBehaviorContextThrow
{
public:
	BGSEquipIndex GetEquipIndex() const { return EquipIndex; }
	uint8_t pad00[0x18];
	BGSEquipIndex EquipIndex;
};

class CombatBehaviorThrow
{
public:
	void Update();
};

// src: PC_PDB_2019 0x14089a190
void CombatBehaviorThrow::Update()
{
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	if (!CombatBehaviorController_pCurrentThread->GetInitialUpdate())
	{
		if (spattacker.pPointer->GetAttackState(CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextThrow>()->GetEquipIndex()) != ATTACK_STATE_15)
			CombatBehaviorController_pCurrentThread->Ascend();
	}
}
}   // namespace ns_CombatBehaviorThrow_Update

// @f4 0x14089aae0  game/ai/combat/CombatBehaviorTree.inl:56
namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorContextThrow {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text, assignment from text and the
// destructor are bound by name; the move construction and move assignment are called by their addresses.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString& operator=(const char* a_string);

	BSFixedString() {}
	~BSFixedString();
	BSFixedString* BSFixedString_ctor_3(BSFixedString* a_other);
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@Z
// V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextThrow@@P81@EBAMXZ@@@@@@@@@@6B@ at
// CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextThrow, the vtable installed here).
extern const void* const CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextThrow;


// The chance: an expression that calls a const float member function of the throw context.
struct ChanceExpression
{
	float (CombatBehaviorContextThrow::*m_function)() const;  // 00
};

// The condition: a bool function of one float, called with the chance.
struct RandomCondition
{
	bool (*m_function)(float);   // 00
	ChanceExpression m_argument;  // 08
};

bool RandomBoolChance(float a_chance);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20
};

// The conditional node built here: the base node, its condition and a flag set on creation.
struct RandomConditionalNode : CombatBehaviorTreeNode
{
	RandomCondition m_condition;  // 28
	bool m_flag38;                // 38
};

struct TreeBuilder;

// The value returned: what CombatBehaviorTree_AddNode makes of the node's name and the builder.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* a_node, TreeBuilder* a_builder);
TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, TreeBuilder* a_builder);

// Creates a random node: a conditional node that passes with the given chance, named "RandomNode - <name>", hands
// it to the builder and returns the builder's result for the name.
TreeNodeResult CombatBehaviorTree_AddRandomNode_CombatBehaviorContextThrow(const char* apName, const ChanceExpression* arChance, TreeBuilder* apNode)
{
	RandomCondition condition;
	condition.m_function = RandomBoolChance;
	condition.m_argument = *arChance;

	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	RandomConditionalNode* node = static_cast<RandomConditionalNode*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(RandomConditionalNode), 0, false));
	if (node)
	{
		CombatBehaviorTreeNode_ctor(node);
		node->m_vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextThrow;
		node->m_condition = condition;
		node->m_flag38 = true;
	}
	else
	{
		node = 0;
	}

	char pname[260];
	FormatTextBuffer(pname, 260, "RandomNode - %s", apName);
	node->m_name.BSFixedString_operator_assign_2(BSFixedString(pname));
	CombatBehaviorTreeNode_AddChild(node, apNode);
	return CombatBehaviorTree_AddNode(apName, apNode);
}
}   // namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorContextThrow

// @f4 0x14089b500
namespace ns_CombatBehaviorContextThrow_dtor {

// A registered member handler: knows the offset of its member inside the owner.
class MemberHandler
{
public:
    virtual ~MemberHandler();
    virtual void GetObjectSize();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Destroy(void* member);

    uint64_t Name_pData;
    uint32_t offset;
};

struct MemberHandlerArray
{
    MemberHandler** data;
    uint64_t unk08;
    uint32_t size;
};

MemberHandlerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();

class CombatProjectileAimController : public NiRefObject
{
};



// Instance data of a weapon; deleted through its virtual destructor when the last reference goes.
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;
};

template <class T>
class BGSObjectInstanceT
{
public:
    ~BGSObjectInstanceT()
    {
        TBO_InstanceData* current = instanceData;
        if (current)
        {
            long count = _InterlockedDecrement(&current->refCount);
            if (count == 0)
                delete current;
        }
    }

    T* object;
    TBO_InstanceData* instanceData;
};



template <class T>
class CombatBehaviorContext
{
public:
    ~CombatBehaviorContext()
    {
        MemberHandlerArray* handlers = BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();
        if (handlers->size)
        {
            for (uint32_t i = 0; i < handlers->size; ++i)
            {
                MemberHandler* handler = handlers->data[i];
                handler->Destroy(this + handler->offset);
            }
        }
    }
};

// src: PC_PDB_2019 0x14089b500 (layout)
class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow>
{
public:
    ~CombatBehaviorContextThrow();

    NiPointer<CombatProjectileAimController> spAimController;  // 00
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                   // 08
    BGSEquipIndex EquipIndex;                                   // 18
    AITimeStamp fLastThrowTimeStamp;                            // 1C
};

// src: PC_PDB_2019 0x14089b500
CombatBehaviorContextThrow::~CombatBehaviorContextThrow()
{
}
}   // namespace ns_CombatBehaviorContextThrow_dtor

// @f4 0x14089c030  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_LoadGame {

class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorStack* apStack, uint32_t auiOffset) : pStack(apStack), uiOffset(auiOffset) {}

        template <class T> T* Get() const { return pStack ? (T*)(pStack->pDataBuffer + uiOffset) : 0; }

        CombatBehaviorStack* pStack;
        uint32_t uiOffset;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T> ObjectPtr Allocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        uiObjectSize = (uiObjectSize + 3) & ~3u;
        uint32_t uiNewSize = uiSize + uiObjectSize;
        CheckBuffer(uiNewSize);
        ObjectPtr kResult(this, uiSize);
        uiSize = uiNewSize;
        new (pDataBuffer + kResult.uiOffset) T();
        return kResult;
    }

    template <class T> void Push(const T& aValue)
    {
        uint32_t uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        ObjectPtr kResult(this, uiSize);
        uiSize = uiNewSize;
        T* p = kResult.Get<T>();
        *p = aValue;
    }

    char* pDataBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct CombatBehaviorStackFrameArray
{
    uint8_t pad00[0x108];
    uint32_t uiSize;
    uint32_t pad10c;
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorStack* apStack, uint32_t auiIndex) : pStack(apStack), uiIndex(auiIndex) {}

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    CombatBehaviorStack Stack;
    CombatBehaviorStackFrameArray StackFrameArray;
    uint32_t uiStackPosition;
    uint32_t pad124;
    ObjectPtr ContextPtr; // +0x128
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};



template <class B>
class CombatStaticBlackboardMemberArray
{
public:
    uint8_t pad00[0x18];
    uint32_t uiSize;
};


template <class B>
class CombatStaticBlackboard : public B
{
public:
    CombatStaticBlackboard();

    static uint32_t GetBlackboardSize() { return BSTSingletonImplicit<CombatStaticBlackboardMemberArray<B> >::QInstance().uiSize; }
};

class CombatProjectileAimController;
class CombatBehaviorContextThrow : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase> >
{
public:
    CombatBehaviorContextThrow() : pUnk00(0), kObject(0, 0), uiUnk18(0xFFFFFFFF), fUnk1c(-3.402823466e+38F) {}

    static uint32_t GetStackSize() { return ((GetBlackboardSize() + 3) & ~3u) + sizeof(CombatBehaviorContextThrow); }

    void LoadGame(BGSLoadFormBuffer* apBuffer);

    CombatProjectileAimController* pUnk00;
    BGSObjectInstance kObject;
    uint32_t uiUnk18;
    float fUnk1c;
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode
{
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    CombatBehaviorStack::ObjectPtr kObject = apThread->Stack.Allocate<T>();
    kObject.Get<T>()->LoadGame(apLoadGameBuffer);
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(&apThread->Stack, apThread->StackFrameArray.uiSize - 1);
}

// src: PC_PDB_2019 0x14089c030
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>;
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_LoadGame
