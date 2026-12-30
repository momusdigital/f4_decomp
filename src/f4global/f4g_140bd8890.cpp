#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTSingletonImplicit.h"
#include "NiPointer.h"
#include <intrin.h>
#include <new>

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
	return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
	MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140bd8890 (function name, parameter and locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, virtual function and template argument names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class BGSBodyPart;
class BGSKeyword;
class TBO_InstanceData;
class TESAmmo;
class TESObjectWEAP;
class VATSCommand;
class VatsEffectTarget;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
template <class T> class BSScrapArray;

// src: PDB 1.10.155 (class BSIntrusiveRefCounted: the count member, IncRef and DecRef with their bodies)
struct BSIntrusiveRefCounted
{
	unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
	unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

	unsigned int uiRefCount;
};

// src: PDB 1.10.155 (the policy: Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
	static T* Acquire(T* apPtr)
	{
		if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
		return apPtr;
	}

	static void Release(T* apPtr)
	{
		if (apPtr && apPtr->DecRef() == 0)
			delete apPtr;
	}
};

// src: PDB 1.10.155 (class template: the member, the constructors, the assignment and the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
	BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
	// Q14: the policy's release written out in the destructor, the pointer read once
	~BSTSmartPointer()
	{
		T* pOldPtr;
		pOldPtr = pPtr;
		if (pOldPtr && pOldPtr->DecRef() == 0)
			delete pOldPtr;
	}

	BSTSmartPointer& operator=(T* apPtr)
	{
		T* pOldPtr = pPtr;
		if (apPtr != pOldPtr)
		{
			RefCountPolicy<T>::Acquire(apPtr);
			pPtr = apPtr;
			RefCountPolicy<T>::Release(pOldPtr);
		}
		return *this;
	}

	T* get() const { return pPtr; }
	T* operator->() const { return pPtr; }
	T& operator*() const { return *pPtr; }

	T* pPtr;
};

// src: PDB 1.10.155 (class IKeywordFormBase: the virtual functions in slot order)
class IKeywordFormBase
{
public:
	virtual ~IKeywordFormBase();
	virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
	virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const;
};

// src: PDB 1.10.155 (class TESObjectREFR: the bases in order and the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
	unsigned char unknown060[0xb0];
};

// src: PDB 1.10.155 (struct TESObjectWEAP::InstanceData: the members at their offsets, the size 0x138)
struct TESObjectWEAPInstanceDataStandIn
{
	unsigned char unknown000[0x110];
	union {
		unsigned int uiFlags;
		struct {
			unsigned int bFlag0 : 3;
			unsigned int bChargingReload : 1;
			unsigned int bFlag4 : 11;
			unsigned int bFlag15 : 1;
		};
	};
	unsigned char unknown114[0x1c];
	unsigned short usAmmoCapacity;
	unsigned char unknown132[0x4];
	unsigned char cAccuracyBonus;
	char eType;
};

// src: PDB 1.10.155 (class TESObjectWEAP: the WeaponData member and the size, 0x300)
class TESObjectWEAP : public TESForm
{
public:
	typedef TESObjectWEAPInstanceDataStandIn InstanceData;

	unsigned char unknown020[0x178];
	InstanceData WeaponData;
	unsigned char unknown2d0[0x30];
};

// src: PDB 1.10.155 (class TBO_InstanceData: the vtable pointer, the intrusive-counted base at +8 and the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
	virtual ~TBO_InstanceData();

	unsigned char unknown00c[0x4];
};

// src: PDB 1.10.155 (class BGSObjectInstance: the members and the constructors)
class BGSObjectInstance
{
public:
	BGSObjectInstance();
	BGSObjectInstance(const BGSObjectInstance& arOther);
	BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apInstanceData);

	const BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>& QInstanceDataPtr() const;
	bool IsValid() const;

	TESForm* pObject;
	BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (class template BGSObjectInstanceT over the base: the constructors and GetObjectInstanceData)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
	BGSObjectInstanceT();
	BGSObjectInstanceT(const BGSObjectInstance& arOther) : BGSObjectInstance(arOther) {}
	BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData);

	static const typename T::InstanceData* GetObjectInstanceData(const BGSObjectInstanceT<T>& arInstance);
};

// src: PDB 1.10.155 (class template BGSObjectInstanceT: GetObjectInstanceData's body, the instance data when present, else the form's own data)
template <>
inline const TESObjectWEAP::InstanceData* BGSObjectInstanceT<TESObjectWEAP>::GetObjectInstanceData(const BGSObjectInstanceT<TESObjectWEAP>& arInstance)
{
	return arInstance.spInstanceData.get() != 0
		? static_cast<const TESObjectWEAP::InstanceData*>(static_cast<const void*>(arInstance.spInstanceData.get()))
		: &static_cast<const TESObjectWEAP*>(arInstance.pObject)->WeaponData;
}

// Q14: the weapon's flags and ammo capacity, read from the instance data when present, else from the form's own data
inline unsigned int QWeaponFlags(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
	return arWeapon.spInstanceData.get() != 0
		? static_cast<const TESObjectWEAP::InstanceData*>(static_cast<const void*>(arWeapon.spInstanceData.get()))->uiFlags
		: static_cast<const TESObjectWEAP*>(arWeapon.pObject)->WeaponData.uiFlags;
}

// Q14: one weapon flag by its bit number
inline unsigned char QWeaponFlag3(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
	return arWeapon.spInstanceData.get() != 0
		? (unsigned char)static_cast<const TESObjectWEAP::InstanceData*>(static_cast<const void*>(arWeapon.spInstanceData.get()))->bChargingReload
		: (unsigned char)static_cast<const TESObjectWEAP*>(arWeapon.pObject)->WeaponData.bChargingReload;
}

inline unsigned char QWeaponFlag15(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
	return arWeapon.spInstanceData.get() != 0
		? (unsigned char)static_cast<const TESObjectWEAP::InstanceData*>(static_cast<const void*>(arWeapon.spInstanceData.get()))->bFlag15
		: (unsigned char)static_cast<const TESObjectWEAP*>(arWeapon.pObject)->WeaponData.bFlag15;
}

// Q14: see QWeaponFlags
inline unsigned short QWeaponAmmoCapacity(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
	return arWeapon.spInstanceData.get() != 0
		? static_cast<const TESObjectWEAP::InstanceData*>(static_cast<const void*>(arWeapon.spInstanceData.get()))->usAmmoCapacity
		: static_cast<const TESObjectWEAP*>(arWeapon.pObject)->WeaponData.usAmmoCapacity;
}

// src: PDB 1.10.155 (struct AMMO_DATA in class TESAmmo: the members at their offsets)
struct AMMO_DATA
{
	void* pProjectile;
	unsigned int uiHealth;
	union {
		unsigned char cFlags;
		struct {
			unsigned char bFlag0 : 1;
			unsigned char bNonPlayable : 1;
		};
	};
	unsigned char unknown00d[0x3];
	float fDamage;
};

// src: PDB 1.10.155 (class TESAmmo: the data member and the size, 0x1b0)
class TESAmmo
{
public:
	static unsigned int GetInventoryAmmoTotal(TESObjectREFR& arRef, TESAmmo* apAmmo);

	unsigned char unknown000[0x160];
	AMMO_DATA data;
	unsigned char unknown178[0x38];
};

// Q14: one ammunition flag by its bit number
inline bool QAmmoNotFlag1(const TESAmmo* apAmmo)
{
	return (((unsigned char)~(unsigned char)(apAmmo->data.cFlags >> 1)) & 1) != 0;
}

// src: PDB 1.10.155 (class BGSEquipIndex: the member)
class BGSEquipIndex
{
public:
	unsigned int uiIndex;
};

// src: PDB 1.10.155 (class Actor: the members this function calls; the bases are the kit's TESObjectREFR)
class Actor : public TESObjectREFR
{
public:
	BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aeEquipIndex) const;
	TESAmmo* GetCurrentAmmo(BGSEquipIndex aeEquipIndex) const;
	unsigned int GetCurrentAmmoCount(BGSEquipIndex aeEquipIndex) const;
	const ActorValueInfo& GetActionCostActorValue() const;
};

// src: PDB 1.10.155 (enumeration ActionPoints::Action: the enumerators this function uses, with their values)
class ActionPoints
{
public:
	enum Action
	{
		ACTION_ATTACK_UNARMED = 0,
		ACTION_ATTACK_ONE_HAND_MELEE = 1,
		ACTION_ATTACK_TWO_HAND_MELEE = 2,
		ACTION_ATTACK_MAGIC = 3,
		ACTION_ATTACK_RANGED = 4,
		ACTION_RELOAD = 5,
		ACTION_SWITCH_WEAPON = 6,
		ACTION_TOGGLE_WEAPON_DRAWN = 7,
		ACTION_HEAL = 8,
		ACTION_PLAYER_VATS_DEATH = 9,
		ACTION_PLAYER_DIALOGUE = 10,
		ACTION_SIGHTED_ENTER = 11,
		ACTION_COUNT = 12
	};

	static float GetActionPoints(Action aeAction, bool abUnknown1, bool abUnknown2);
	static float GetWeaponAttackActionPoints(BGSObjectInstanceT<TESObjectWEAP> aWeapon, bool abUnknown1, bool abUnknown2);
};

// The attack-action test: a callee whose only shared-map name is a placeholder kind, reached by its placeholder name; the PDB names it ActionPoints::IsAttackAction.
bool FUN_140699520(ActionPoints::Action aeAction);

// src: PDB 1.10.155 (enumeration BGSEntryPoint::ENTRY_POINT: the enumerator this function uses, with its value)
class BGSEntryPoint
{
public:
	enum ENTRY_POINT
	{
		MOD_VATS_ATTACK_AP = 0x4f
	};

	static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
	void Initialize()
	{
		uiAllocSize = 0;
		uiUsingInternalBuffer = 1;
	}

	unsigned int QAllocSize() const { return uiAllocSize; }

	void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
	const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

	void Deallocate();

	unsigned int uiAllocSize : 31;
	unsigned int uiUsingInternalBuffer : 1;
	union
	{
		unsigned char InternalA[8];
		void* pExternal;
	} Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

	unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
	void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
	const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
	void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

	union
	{
		BSTSmallArrayHeapAllocatorCore Core;
		uint8_t unknown000[BufferBytes + 0x8];
	} ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the constructor, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
	template <class TElement, class TArrayAllocator>
	friend class BSTArray;

public:
	~BSTArrayConstIterator() {}

	bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
	const T& operator*() const { return *pCurrent; }
	BSTArrayConstIterator& operator++()
	{
		++pCurrent;
		return *this;
	}

protected:
	BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

	const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the constructor, the destructor, begin, end, operator[],
// AddUninitialized, Add, Clear and the member template Add over three arguments)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
	BSTArray() {}
	~BSTArray() { Clear(true); }

	BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
	BSTArrayConstIterator<T> end() const
	{
		return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
	}

	T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
	const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

	unsigned int AddUninitialized()
	{
		return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
	}

	unsigned int Add(const T& arItem)
	{
		const unsigned int uiIndex = AddUninitialized();
		new (&(*this)[uiIndex]) T(arItem);
		return uiIndex;
	}

	template <class TAction, class TCost, class TTarget>
	__declspec(noalias) unsigned int Add(TAction aeAction, TCost afCost, TTarget aspTarget);

	void Clear(bool abFreeMemory)
	{
		if (this->QBuffer())
		{
			T* pElement = static_cast<T*>(this->QBuffer());
			const unsigned int uiCount = size;
			for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
			{
				pElement->~T();
				++pElement;
			}
			if (abFreeMemory) this->Deallocate();
			size = 0;
		}
	}
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
	BSTSmallArray() {}
};

// src: PDB 1.10.155 (class HitData: the members at their offsets and the size, 0xe0)
class HitData
{
public:
	void InitializeHitData(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& arspCommand);
	void ClearVATSCommand();

	unsigned char unknown000[0x78];
	BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;
	unsigned char unknown080[0x44];
	unsigned int uiFlags;
	unsigned char unknown0c8[0x18];
};

// src: PDB 1.10.155 (class VATSCommand: the intrusive-counted base, the hit data member, the other members at their offsets and the size, 0x130)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
	VATSCommand();
	~VATSCommand();

	unsigned int DecRef()
	{
		if (uiRefCount == 2 && hitData.spVATSCommand.get() == this)
			hitData.ClearVATSCommand();
		return BSIntrusiveRefCounted::DecRef();
	}

	unsigned char unknown004[0x1c];
	HitData hitData;
	unsigned char unknown100[0x30];
};

// src: PDB 1.10.155 (class ActorValue: the singleton base and the info pointers; the size, 0x478)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
	ActorValueInfo* pABSORB_CHANCE;
	ActorValueInfo* pACTION_POINTS;
	unsigned char unknown010[0x468];
};

// src: PDB 1.10.155 (namespace BSRandom)
namespace BSRandom
{
	float Float0To1();
}

// src: PDB 1.10.155 (namespace VATSMenuPrivate: the free functions)
namespace VATSMenuPrivate
{
	class PartInfo;
	struct ActionInfo;

	unsigned int GetNumVATSRoundsToFire(BGSObjectInstanceT<TESObjectWEAP> aWeapon);
}

// src: PDB 1.10.155 (class PartInfo in namespace VATSMenuPrivate: the members at their offsets and the size, 0x38)
namespace VATSMenuPrivate
{
	// src: PDB 1.10.155 (class PartInfo: the members at their offsets and the size, 0x38)
	class PartInfo
	{
	public:
		const BGSBodyPart* pPart;
		NiPointer<NiAVObject> spPartObj;
		BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spVatsEffectTarget;
		unsigned int OcclusionResults[2];
		unsigned char unknown020[0x8];
		float fPercentVisible;
		float fChanceToHit;
		float fChanceToHitMod;
		bool bChanceUIDirty;
		bool bRaycastSuccess;
		unsigned char unknown036[0x2];
	};

	// src: PDB 1.10.155 (struct ActionInfo in namespace VATSMenuPrivate: the members at their offsets, the two constructors and the size, 0x38)
	struct ActionInfo
	{
		ActionInfo(ActionPoints::Action aeAction, float afCost, const NiPointer<TESObjectREFR>& aspTarget);

		ActionInfo(ActionPoints::Action aeAction, const NiPointer<TESObjectREFR>& aspTarget, const PartInfo& arPartInfo, unsigned int auiNumRoundsToFire, unsigned int auiLoadedAmmoCount, float afCost)
			: spTarget(aspTarget), pPart(arPartInfo.pPart), spAimObj(arPartInfo.spPartObj), eAction(aeAction), uiNumRoundsToFire(auiNumRoundsToFire),
			  uiLoadedAmmoCount(auiLoadedAmmoCount), fActionPointCost(afCost), fChanceToHit(arPartInfo.fChanceToHit), fDamageMult(1.0f), bAttackSuccess(fChanceToHit > 0.0f && BSRandom::Float0To1() <= fChanceToHit), bCritical(false)
		{
		}

		NiPointer<TESObjectREFR> spTarget;
		const BGSBodyPart* pPart;
		NiPointer<NiAVObject> spAimObj;
		ActionPoints::Action eAction;
		unsigned int uiNumRoundsToFire;
		unsigned int uiLoadedAmmoCount;
		float fActionPointCost;
		float fChanceToHit;
		float fDamageMult;
		bool bAttackSuccess;
		bool bCritical;
	};

	void SetVATSCommandValues(VATSCommand& arCommand, const ActionInfo& arActionInfo);

	// src: PDB 1.10.155 (struct TargetHeading in namespace VATSMenuPrivate: the size, 0x8; the first member indexes TargetsA)
	struct TargetHeading
	{
		unsigned int uiTargetIndex;
		float fHeading;
	};

	// src: PDB 1.10.155 (class VatsMenuObj in namespace VATSMenuPrivate: the members at their offsets, the called members and the size, 0x15e0)
	class VatsMenuObj
	{
	public:
		void QueueAction();

	private:
		bool GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget);
		void RefreshActions(bool abRefresh);

	public:
		unsigned char unknown000[0x220];
		BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> TargetsA;
		BSTArray<TargetHeading, BSTArrayHeapAllocator> TargetsByHeadingA;
		unsigned char unknown250[0xc0];
		BSTSmallArray<PartInfo, 16> TargetBodyPartsA;
		BSTSmallArray<BSTSmallArray<ActionInfo, 3>, 16> QueuedActions;
		unsigned int uiHeadingTargetIndex;
		unsigned int uiSelectedPartIndex;
		unsigned char unknown1238[0x397];
		bool bMeleeAttacking;
		unsigned char unknown15d0[0x10];
	};
}

// src: PDB 1.10.155 (namespace SendHUDMessage: the two functions)
namespace SendHUDMessage
{
	void ShowHUDMessage(const char* apTitle, const char* apMessage, bool abUnknown1, bool abUnknown2);
	void SendFlashMeterMessage(const ActorValueInfo& arInfo);
}

// src: PDB 1.10.155 (namespace UIUtils)
namespace UIUtils
{
	void PlayMenuSound(const char* apSound);
}

// src: PC_PDB_2019 0x140699220 (MapCategoryToGroup)
int MapCategoryToGroup(int aiCategory);

// src: PDB 1.10.155 (class VATS: the queue member)
class VATS
{
public:
	void QueueAction(VATSCommand& arCommand);
};

// The keyword tested against the current target; a global the map does not name.
extern "C" const BGSKeyword* DAT_1459dc4b0;
// A HUD message string pointer stored in a global the map does not name.
extern "C" const char* DAT_14372fa88;
// The player's equip index, a global the map does not name.
extern "C" BGSEquipIndex DAT_1458e2998;
// The player character, a global the map does not name.
extern "C" Actor* DAT_145aa4388;
// A HUD message string pointer stored in a global the map does not name.
extern "C" const char* DAT_143730c70;
// A HUD message string pointer stored in a global the map does not name.
extern "C" const char* DAT_14372fa58;
// The VATS queue object, a global the map does not name.
extern "C" VATS* DAT_1458e2a30;

// src: PC_PDB_2019 0x140bdb7a0 (the same unit's GetCurrentTarget: the target under the heading index, or none)
// Q14: our body of the same unit's callee, not yet checked at its own address; the caller sees that it keeps no pointer to the target
bool VATSMenuPrivate::VatsMenuObj::GetCurrentTarget(NiPointer<TESObjectREFR>& aspTarget)
{
	if (uiHeadingTargetIndex < TargetsByHeadingA.size)
		aspTarget = TargetsA[TargetsByHeadingA[uiHeadingTargetIndex].uiTargetIndex];
	else
		aspTarget = 0;
	return aspTarget != 0;
}

// Q14: a count limited to the range from zero to a bound, the bound tested first
inline int ClampAmmo(int aiValue, int aiMax)
{
	return aiValue > aiMax ? aiMax : (aiValue < 0 ? 0 : aiValue);
}

// src: PC_PDB_2019 0x140bd8890
void VATSMenuPrivate::VatsMenuObj::QueueAction()
{
	NiPointer<TESObjectREFR> sptarget;
	if (!GetCurrentTarget(sptarget))
		return;
	if (QueuedActions.size >= 16)
		return;
	if (TargetBodyPartsA.size == 0)
		return;
	if (sptarget->HasKeyword(DAT_1459dc4b0, 0))
	{
		SendHUDMessage::ShowHUDMessage(DAT_14372fa88, 0, true, true);
		return;
	}

	BGSObjectInstanceT<TESObjectWEAP> weapon = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
	float ffireActionCost;
	TESAmmo* ammo = DAT_145aa4388->GetCurrentAmmo(DAT_1458e2998);

	bool bWeaponFlag = weapon.pObject != 0 && QWeaponFlag3(weapon) != 0;

	unsigned int uiNumRounds = GetNumVATSRoundsToFire(weapon);

	int iAmmoPerShot;
	if (bWeaponFlag)
		iAmmoPerShot = 1;
	else if (weapon.pObject != 0)
		iAmmoPerShot = QWeaponAmmoCapacity(weapon);
	else
		iAmmoPerShot = 0;

	int iInventoryAmmoTotal;
	if (ammo == 0 || QAmmoNotFlag1(ammo))
		iInventoryAmmoTotal = TESAmmo::GetInventoryAmmoTotal(*DAT_145aa4388, ammo);
	else
		iInventoryAmmoTotal = 0x7fffffff;

	BSTSmallArray<ActionInfo, 3> newActionGroup;

	float fQueuedCost = 0.0f;
	unsigned int uiQueuedAmmoUsed = 0;
	unsigned int uiCurrentAmmo = DAT_145aa4388->GetCurrentAmmoCount(DAT_1458e2998);
	for (unsigned int uiGroup = 0; uiGroup < QueuedActions.size; ++uiGroup)
	{
		BSTSmallArray<ActionInfo, 3>& actionGroup = QueuedActions[uiGroup];
		for (unsigned int uiAction = 0; uiAction < actionGroup.size; ++uiAction)
		{
			ActionInfo& actionInfo = actionGroup[uiAction];
			fQueuedCost += actionInfo.fActionPointCost;
			if (actionInfo.eAction == ActionPoints::ACTION_RELOAD)
			{
				uiCurrentAmmo += ClampAmmo(iInventoryAmmoTotal - (int)uiQueuedAmmoUsed, iAmmoPerShot);
			}
			else
			{
				if (bWeaponFlag)
				{
					uiCurrentAmmo = 0;
				}
				else
				{
					int iRemaining = (int)uiCurrentAmmo - (int)actionInfo.uiNumRoundsToFire;
					uiCurrentAmmo = iRemaining > 0 ? (unsigned int)iRemaining : 0;
				}
				uiQueuedAmmoUsed += actionInfo.uiNumRoundsToFire;
			}
		}
	}

	bool bCanQueue = (weapon.pObject == 0 && ammo == 0)
		|| (weapon.pObject != 0 && ((ammo != 0 && iInventoryAmmoTotal > (int)uiQueuedAmmoUsed) || (unsigned int)(static_cast<TESObjectWEAP*>(weapon.pObject)->WeaponData.eType + 1) <= 7));
	int iGroup = MapCategoryToGroup(weapon.pObject != 0 ? static_cast<TESObjectWEAP*>(weapon.pObject)->WeaponData.eType : 0);
	if (!bCanQueue)
	{
		SendHUDMessage::ShowHUDMessage(DAT_143730c70, 0, true, true);
	}
	else
	{
		bCanQueue = 0.0f < TargetBodyPartsA[uiSelectedPartIndex].fChanceToHit;
		if (!bCanQueue)
			SendHUDMessage::ShowHUDMessage(DAT_14372fa58, 0, true, true);
	}

	float fCurrentAP = DAT_145aa4388->GetActorValue(DAT_145aa4388->GetActionCostActorValue());
	ffireActionCost = ActionPoints::GetWeaponAttackActionPoints(weapon, true, false);
	if (weapon.pObject != 0)
	{
		BGSObjectInstance targetInstance(sptarget, 0);
		if (bCanQueue)
			BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_ATTACK_AP, DAT_145aa4388, &weapon, &targetInstance, &ffireActionCost);
		else
			BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_ATTACK_AP, DAT_145aa4388, &weapon, &targetInstance, &ffireActionCost);
	}

	float fCostPerRound = ffireActionCost;
	if ((int)uiNumRounds > 0)
		fCostPerRound /= (float)(int)uiNumRounds;

	unsigned int uiRoundsToFire = 1;
	if (ammo != 0)
	{
		uiRoundsToFire = ClampAmmo(iInventoryAmmoTotal - (int)uiQueuedAmmoUsed, (int)uiNumRounds);
	}
	else if (bMeleeAttacking && weapon.pObject != 0)
	{
		if (QWeaponFlag15(weapon) != 0)
			uiRoundsToFire = uiNumRounds;
	}

	bool bTooExpensive = false;
	if (bCanQueue && !bMeleeAttacking && (int)uiRoundsToFire > (int)uiCurrentAmmo)
	{
		float fCurrentCost = (float)(int)uiCurrentAmmo * fCostPerRound;
		float fAttackCost = ActionPoints::GetActionPoints(ActionPoints::ACTION_RELOAD, true, false);
		float fCostBeforeReload = fCurrentCost + fQueuedCost;
		float fReloadPart = fCostBeforeReload + fAttackCost;
		float fRemPart = (float)((int)uiRoundsToFire - (int)uiCurrentAmmo) * fCostPerRound;
		float fTotalCost = fRemPart + fReloadPart;
		if (fTotalCost <= fCurrentAP)
		{
			if ((int)uiCurrentAmmo > 0)
			{
				newActionGroup.Add(ActionInfo((ActionPoints::Action)iGroup, sptarget, TargetBodyPartsA[uiSelectedPartIndex], uiCurrentAmmo, uiCurrentAmmo, fCurrentCost));
				uiQueuedAmmoUsed += uiCurrentAmmo;
				uiRoundsToFire -= uiCurrentAmmo;
				uiCurrentAmmo = 0;
				fQueuedCost = fCurrentCost + fQueuedCost;
			}
			if (iInventoryAmmoTotal > (int)uiQueuedAmmoUsed)
			{
				fQueuedCost += fAttackCost;
				newActionGroup.Add(ActionPoints::ACTION_RELOAD, fAttackCost, sptarget);
				uiCurrentAmmo = ClampAmmo(iAmmoPerShot, iInventoryAmmoTotal - (int)uiQueuedAmmoUsed);
			}
		}
		else
		{
			bTooExpensive = true;
		}
	}

	float fRoundsCost = (float)(int)uiRoundsToFire * fCostPerRound;
	bool bNotEnoughAP;
	if (bTooExpensive || fRoundsCost + fQueuedCost > fCurrentAP)
	{
		bNotEnoughAP = true;
		SendHUDMessage::SendFlashMeterMessage(*ActorValue::QInstance().pACTION_POINTS);
	}
	else
	{
		bNotEnoughAP = false;
	}

	if (bCanQueue && !bNotEnoughAP)
	{
		ActionInfo actionInfo((ActionPoints::Action)iGroup, sptarget, TargetBodyPartsA[uiSelectedPartIndex], uiRoundsToFire, uiCurrentAmmo, fRoundsCost);
		newActionGroup.Add(actionInfo);
	}
	else
	{
		UIUtils::PlayMenuSound("UIVATSInsufficientAP");
	}

	if (newActionGroup.size != 0)
	{
		BSTArrayConstIterator<ActionInfo> it = newActionGroup.begin();
		BSTArrayConstIterator<ActionInfo> end = newActionGroup.end();
		BSTArrayConstIterator<ActionInfo>* pIt = &it;
		for (; *pIt != end; ++(*pIt))
		{
			const ActionInfo& actionInfo = *(*pIt);
			BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCommand = new VATSCommand();
			SetVATSCommandValues(*spCommand, actionInfo);
			if (FUN_140699520(actionInfo.eAction))
			{
				HitData& rHitData = spCommand->hitData;
				rHitData.uiFlags |= 0x3000;
				rHitData.InitializeHitData(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>(spCommand));
			}
			DAT_1458e2a30->QueueAction(*spCommand);
		}
		QueuedActions.Add(newActionGroup);
		RefreshActions(true);
		UIUtils::PlayMenuSound("UIVATSMove");
	}
}
