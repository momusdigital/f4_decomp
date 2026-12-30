// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "Actor.h"
#include "shared/BGSSaveGameBuffer.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectBase.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatTargetLocationData.h"
#include "shared/CombatTargetLocationAngle.h"
#include "NiPointer.h"

// @f4 0x141093330  game/ai/combat/CombatTargetMap.cpp:368
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatTargetLocationSearch_ReserveGoalLocation {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class CombatObject;
class CombatTargetLocation;
class CombatTargetLocationSearch;
class CombatTargetLocationSearchResult;

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
	T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
	BSPointerHandle& operator=(const BSPointerHandle& arOther) { this->iBits = arOther.iBits; return *this; }
};


template <class T0, class T1, class T2, class T3>
class CombatObjectT : public CombatObjectBase
{
public:
	virtual void SaveGame(T2*) const = 0;
	virtual void LoadGame(T3*) = 0;
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};



class CombatTargetLocation : public CombatObject
{
public:
	CombatTargetLocation(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahOwner, const CombatTargetLocationAngle& arAngle, const NiPoint3& arLocationOffset);
	CombatTargetLocation();

	virtual ~CombatTargetLocation();
	virtual unsigned int GetObjectType() const;
	virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
	virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

	BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;
	unsigned int uiTargetID;
	CombatTargetLocationAngle Angle;
	NiPoint3 LocationOffset;
};


class CombatTargetLocationSearchResult : public CombatObject
{
public:
	CombatTargetLocationSearchResult(CombatTargetLocationSearch* apSearch);
	CombatTargetLocationSearchResult();

	virtual ~CombatTargetLocationSearchResult();
	virtual unsigned int GetObjectType() const;
	virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
	virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

	NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
	NiPointer<CombatTargetLocation> spTargetLocation;
};

class CombatTargetLocationSearch : public CombatObject
{
public:
	enum STATE
	{
		NONE = 0,
		FAILED = 1,
		FULL = 2,
		SUCCESS = 3
	};

	CombatTargetLocationSearch(Actor* apAttacker, Actor* apTarget, float afDistance);
	CombatTargetLocationSearch();

	bool ReserveGoalLocation(unsigned int auiIndex);

	virtual unsigned int GetObjectType() const;
	virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
	virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

	CombatTargetLocationSearchResult* pTargetLocationSearchResult;
	BSTArray<unsigned int, BSTArrayHeapAllocator> GoalTriangleKeyArray;
	BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator> GoalLocationArray;
	BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
	BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
	unsigned int uiTargetID;
	NiPoint3 TargetLocation;
	float fDistance;
	float fActorSize;
	CombatTargetLocationSearch::STATE eState;
	unsigned int uiGoalLocationIndex;
	BSSpinLock ResultLock;
};

class CombatTargetMap
{
public:
	CombatTargetLocation* ReserveTarget(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, const CombatTargetLocationAngle& arAngle, const NiPoint3& arLocationOffset);

};

extern CombatTargetMap* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;

// src: PC_PDB_2019 0x141093330
bool CombatTargetLocationSearch::ReserveGoalLocation(unsigned int auiIndex)
{
	if (pTargetLocationSearchResult)
	{
		const NiPoint3& rGoalLocation = GoalLocationArray[auiIndex].Location;
		CombatTargetLocation* pTargetLocation = BSTSingletonSDMBase_pinstanceS_CombatTargetMap->ReserveTarget(uiTargetID, hActor, GoalLocationArray[auiIndex].Angle, rGoalLocation - TargetLocation);
		if (pTargetLocation)
		{
			NiPointer<CombatTargetLocation> spTargetLocation(pTargetLocation);
			uiGoalLocationIndex = auiIndex;
			eState = SUCCESS;
			{
				BSAutoLock<BSSpinLock> kLock(ResultLock);
				if (pTargetLocationSearchResult)
					pTargetLocationSearchResult->spTargetLocation = spTargetLocation;
			}
		}
	}
	return eState == SUCCESS;
}
}   // namespace ns_CombatTargetLocationSearch_ReserveGoalLocation
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
