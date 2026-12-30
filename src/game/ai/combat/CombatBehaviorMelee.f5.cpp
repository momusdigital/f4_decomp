// Functions of game/ai/combat/CombatBehaviorMelee in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSFixedString.h"
#include "AITimer.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSEquipIndex.h"
#include "shared/HandleManager.h"
#include "types/ClipGeneratorData.h"
#include "types/TBO_InstanceData.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// @f4 0x1411665f0  game/ai/combat/CombatBehaviorMelee.cpp:609
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorContextMelee_CalculateAnimationData {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class CombatMeleeAimController;


namespace InteractionUtils { struct InteractionCombatData; }
template <class T> class BSScrapArray;

struct SubgraphIdentifier
{
	SubgraphIdentifier& operator=(const SubgraphIdentifier& arRhs) { ulIdentifier = arRhs.ulIdentifier; return *this; }
	bool operator==(const SubgraphIdentifier& arRhs) const { return ulIdentifier == arRhs.ulIdentifier; }
	bool operator!=(const SubgraphIdentifier& arRhs) const { return ulIdentifier != arRhs.ulIdentifier; }
	uint64_t ulIdentifier;
};

class Actor : public TESObjectREFR
{
public:
	SubgraphIdentifier GetCurrentEquipmentSet() const;
	bool GetAttackArray(BSScrapArray<InteractionUtils::InteractionCombatData>& arArray) const;
};

template <class T, class Handle> class BSPointerHandle : public Handle
{
public:
	BSPointerHandle(const Handle& arHandle) : Handle(arHandle) {}
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // BSUntypedPointerHandle<21,5>::hNull

// One slot of the handle table: in-use, age and index bits, and the object.
struct HandleEntry
{
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface // src: PC_PDB_2019
{
public:
    // src: PC_PDB_2019 0x140023870
    // proven body, kept copy 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& result)
    {
        const unsigned int bits = handle.iBits;
        if (bits) {
            const unsigned int index = bits & 0x1fffff;
            const unsigned int age = bits & 0x3e00000;
            const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            BSHandleRefObject* object = entry.spPointer;
            result = static_cast<T*>(object);
            if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age
                || (result->m_uiRefCount >> 11) != index)
                result = 0;
        } else {
            result = 0;
        }
        return result != 0;
    }
};

template <class T>
class CombatHandlePtrProxy
{
public:
	CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > arHandle)
		: pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : arHandle)
	{
	}
	T* pObject;
	BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
	{
		if (arProxy.hObject.iBits != 0)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
			pObject = spObject;
		}
		else
		{
			pObject = arProxy.pObject;
		}
	}
	operator T*() const { return pObject; }
	T* operator->() const { return pObject; }
	NiPointer<T> spObject;
	T* pObject;
};

template <class T> class BSTInterpolatorData;
const NiPoint3& BSTInterpolatorData_NiPoint3_GetZeroItem(const BSTInterpolatorData<NiPoint3>& arData);   // BSTInterpolatorData<NiPoint3>::GetZeroItem

template <class T>
class BSTInterpolatorData
{
public:
	const T& GetEnd() const
	{
		unsigned char uiTerm = ~*reinterpret_cast<const unsigned char*>(&pData) & 1;
		if (uiSize > uiTerm)
			return reinterpret_cast<const T*>((uintptr_t)pData & ~(uintptr_t)1)[uiSize - 1];
		return BSTInterpolatorData_NiPoint3_GetZeroItem(*this);
	}
	void* pData;
	uint32_t uiSize;
};

class BoundAnimationData
{
public:
	uint64_t unk00;
	BSTInterpolatorData<NiPoint3> TranslationData;
	uint64_t Rotation_InterpolatorDataA;
	uint64_t unk20;
	uint64_t AnimationFilepath_pData;
	float fDuration;
};

class AnimationClipDataSingleton
{
public:
	class AnimationClipData
	{
	public:
		const ClipGeneratorData* pClipData;
		const BoundAnimationData* pAnimData;
	};
};

namespace InteractionUtils
{
	struct InteractionCombatData
	{
		AnimationClipDataSingleton::AnimationClipData ClipData;
		SubgraphIdentifier Identifier;
		BSFixedString EventName;
		bool bMotionDriven;
	};
}



template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		T* pData = static_cast<T*>(this->data);
		if (pData)
		{
			uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i)
				pData[i].~T();
			this->Deallocate();
			size = 0;
		}
	}
	void* QBuffer() { return this->data; }
	const void* QBuffer() const { return this->data; }
	// proven body, kept copy 0x1400ad280 / 0x1400ad290
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
	const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
	bool empty() const { return size == 0; }
	// proven body, kept copy 0x14007c720 / 0x14007c740
	BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(empty() ? 0 : static_cast<T*>(this->QBuffer())); }
	BSTArrayIterator<T> end() { return BSTArrayIterator<T>(empty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 0x141168b30 (static in this file; called through Find's function reference, so not inlined)
static bool FindAttackAnimation(const InteractionUtils::InteractionCombatData& arAttackAnimation, const BSFixedString& arEvent)
{
	return arAttackAnimation.EventName.pData == arEvent.pData;
}

// src: PC_PDB_2019 0x141169ab0 (and the lambda instance 0x141169b20)
// proven body, kept copy 0x141169ab0
template <class T, class F, class A, class V>
uint32_t Find(const BSTArray<T, A>& arArray, const V& arValue, uint32_t aiStartIndex, const F& arFunctor)
{
	uint32_t uiIndex = (uint32_t)-1;
	const uint32_t uiSize = arArray.size;
	for (uint32_t i = aiStartIndex; i < uiSize && uiIndex == (uint32_t)-1; ++i)
	{
		if (arFunctor(arArray[i], arValue))
			uiIndex = i;
	}
	return uiIndex;
}

class BGSAttackData : public NiRefObject
{
public:
	struct ATTACK_DATA
	{
		float fDamageMult;
		float fAttackChance;
		uint64_t unk08;
		uint32_t uiFlags;
	};
	bool QFlag(uint32_t auiBit) const { return (Data.uiFlags >> auiBit) & 1; }
	static bool GetAttackClipData(const InteractionUtils::InteractionCombatData& arData, float& afTime, NiPoint3& arVector, NiPoint3& arTranslation);
	BSFixedString Event;
	ATTACK_DATA Data;
};

class CombatAttackData
{
public:
	NiPointer<BGSAttackData> spAttackData;
	NiPoint3 AttackVector;
	NiPoint3 AttackTranslation;
	float fAttackDistance;
	float fAttackTime;
	AITimer RecoveryTimer;
};

// Q14: the engine's scalar min and max, as inline helpers
inline float Min(float a, float b) { return a < b ? a : b; }
inline float Max(float a, float b) { return a > b ? a : b; }

// Q14: an attack with a timed animation and a chance to be chosen
inline bool IsAttackUsable(const CombatAttackData& arAttackData) { return arAttackData.fAttackTime > 0.0f && arAttackData.spAttackData->Data.fAttackChance > 0.0f; }

class CombatController
{
public:
	CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
	uint64_t unk00[0x68 / 8];
	BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
	BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
	uint64_t unk70[(0x178 - 0x70) / 8];
	NiPointer<Actor> spCachedAttacker;
	NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorTree
{
public:
	uint64_t unk00[0x68 / 8];
	CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
	uint64_t unk00[0x158 / 8];
	CombatBehaviorTree* pBehaviorTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class CombatBehaviorContext
{
public:
	static CombatController* GetCombatController() { return CombatBehaviorController_pCurrentThread->pBehaviorTree->pCombatController; }
};



static const float fCHARGE_ATTACK_MIN_DISTANCE = 192.0f;
static const float fPOWER_ATTACK_TIME = 1.5f;

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee>
{
public:
	enum ATTACK_TYPE
	{
		ATTACK_TYPE_0 = 0
	};
protected:
	void CalculateAnimationData();
public:
	BSTArray<CombatAttackData, BSTArrayHeapAllocator> AttackDataArray;
	BSTArray<CombatAttackData, BSTArrayHeapAllocator> ChargeAttackDataArray;
	ATTACK_TYPE eType;
	float fReach;
	float fMinAttackDistance;
	float fMaxAttackDistance;
	float fSpeedMult;
	SubgraphIdentifier CurrentEquipmentSet;
	BGSObjectInstance Item;
	BGSEquipIndex EquipIndex;
	NiPointer<CombatMeleeAimController> spAimController;
};

// src: PC_PDB_2019 0x1411665f0
void CombatBehaviorContextMelee::CalculateAnimationData()
{
	CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());
	SubgraphIdentifier equipmentSet = spattacker->GetCurrentEquipmentSet();
	if (CurrentEquipmentSet != equipmentSet || fMaxAttackDistance == -3.402823466e38f)
	{
		BSScrapArray<InteractionUtils::InteractionCombatData> attackAnimationArray;
		if (spattacker->GetAttackArray(attackAnimationArray))
		{
			CurrentEquipmentSet = equipmentSet;
			fMinAttackDistance = 3.402823466e38f;
			fMaxAttackDistance = -1.0f;
			float fScale = spattacker->GetScale();
			for (CombatAttackData& attackData : AttackDataArray)
			{
				float fattackTime = 0.0f;
				NiPoint3 attackVector = NiPoint3::ZERO;
				NiPoint3 attackTranslation = NiPoint3::ZERO;
				float fDistance = 0.0f;
				uint32_t uiIndex = Find(attackAnimationArray, attackData.spAttackData->Event, 0, FindAttackAnimation);
				if (uiIndex != (uint32_t)-1)
				{
					if (!attackData.spAttackData->QFlag(3))
					{
						const InteractionUtils::InteractionCombatData& attackAnimation = attackAnimationArray[uiIndex];
						BGSAttackData::GetAttackClipData(attackAnimation, fattackTime, attackVector, attackTranslation);
						if (attackAnimation.bMotionDriven)
							fDistance = -1.0f;
						else
							fDistance = attackVector.Length();
						if (attackData.spAttackData->QFlag(5))
							fattackTime = fPOWER_ATTACK_TIME;
					}
					else
					{
						uint32_t uiFirst = Find(attackAnimationArray, attackData.spAttackData->Event, 0, FindAttackAnimation);
						uint32_t uiSecond = Find(attackAnimationArray, attackData.spAttackData->Event, uiFirst + 1, FindAttackAnimation);
						uint32_t uiCharge = Find(ChargeAttackDataArray, attackData.spAttackData, 0, [](const CombatAttackData& arData, BGSAttackData* const& apAttackData) { return arData.spAttackData == apAttackData; });
						if (uiFirst != (uint32_t)-1 && uiSecond != (uint32_t)-1 && uiCharge != (uint32_t)-1)
						{
							const InteractionUtils::InteractionCombatData& attackAnimation = attackAnimationArray[uiFirst];
							const InteractionUtils::InteractionCombatData& chargeAnimation = attackAnimationArray[uiSecond];
							fattackTime = attackAnimation.ClipData.pAnimData->fDuration;
							attackVector = attackAnimation.ClipData.pAnimData->TranslationData.GetEnd();
							attackTranslation = attackVector;
							if (attackAnimation.bMotionDriven)
								fDistance = -1.0f;
							else
								fDistance = attackVector.Length();
							NiPoint3 chargeAttackVector = NiPoint3::ZERO;
							float fchargeAttackTime = 0.0f;
							NiPoint3 chargeAttackTranslation = NiPoint3::ZERO;
							BGSAttackData::GetAttackClipData(chargeAnimation, fchargeAttackTime, chargeAttackVector, chargeAttackTranslation);
							float fChargeDistance;
							if (chargeAnimation.bMotionDriven)
								fChargeDistance = -1.0f;
							else
								fChargeDistance = chargeAttackVector.Length();
							CombatAttackData& chargeAttackData = ChargeAttackDataArray[uiCharge];
							chargeAttackData.fAttackTime = fchargeAttackTime;
							chargeAttackData.fAttackDistance = fChargeDistance;
							chargeAttackData.AttackVector = chargeAttackVector;
							chargeAttackData.AttackTranslation = chargeAttackTranslation;
						}
					}
				}
				NiPoint3 scaledAttackTranslation = attackTranslation * fScale;
				attackData.fAttackDistance = fDistance;
				attackData.fAttackTime = fattackTime;
				attackData.AttackVector = attackVector * fScale;
				attackData.AttackTranslation = scaledAttackTranslation;
				fMinAttackDistance = IsAttackUsable(attackData) ? Min(fMinAttackDistance, Max(fDistance, attackData.spAttackData->QFlag(3) ? fCHARGE_ATTACK_MIN_DISTANCE : 0.0f)) : fMinAttackDistance;
				fMaxAttackDistance = IsAttackUsable(attackData) ? Max(fMaxAttackDistance, Max(fDistance, 0.0f)) : fMaxAttackDistance;
			}
		}
	}
}
}   // namespace ns_CombatBehaviorContextMelee_CalculateAnimationData
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
