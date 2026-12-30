// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e7ac10  game/ai/AIProcess_MiddleHigh.cpp:9737
#pragma push_macro("_VARIADIC_MAX")
#define _VARIADIC_MAX 10

// src: PC_PDB_2019 0x140e7ac10
//
// AIProcess::SetupAnimationForSitSleep hands the animation graph of a usable piece of
// furniture to the sitting actor's own graph so the two play the furniture's animation
// together.

struct BSTSmartPointerIntrusiveRefCount
{
};

class BSAnimationGraphManager;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : m_pObject(0)
	{
	}

	~BSTSmartPointer()
	{
		T* pObject = m_pObject;
		if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
			delete pObject;
	}

	T* Get() const
	{
		return m_pObject;
	}

	T* m_pObject;
};

class BSAnimationGraphManager
{
public:
	virtual ~BSAnimationGraphManager();

	bool AddDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& apManager, bool abFlag);

	long iRefCount;
};

typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> BSAnimationGraphManagerPtr;

bool ContainsUntaggedKeyAt58(const unsigned __int64* apKey, const unsigned __int64* apValue);

class IAnimationGraphManagerHolder
{
public:
	virtual bool Unk00();
	virtual bool NotifyAnimationGraphImpl();
	virtual bool EventSuccessfullyProcessed();
	virtual bool ModifyInitialAnimationStateImpl();
	virtual bool GetAnimationGraphManager(BSAnimationGraphManagerPtr* apOut);
};

class TESObjectREFR
{
public:
	char pad_0000[0x1a];
	unsigned char ucFormType;
	char pad_001b[0x48 - 0x1b];
	IAnimationGraphManagerHolder AnimGraphHolder;
	char pad_0050[0x43c - 0x50];
	unsigned int uiFlags;
};

class Actor
{
public:
	char pad_0000[0x48];
	IAnimationGraphManagerHolder AnimGraphHolder;
};

class AIProcess
{
public:
	void SetupAnimationForSitSleep(Actor& arActor, TESObjectREFR* apFurniture);
};

void AIProcess::SetupAnimationForSitSleep(Actor& arActor, TESObjectREFR* apFurniture)
{
	if (!apFurniture)
		return;

	BSAnimationGraphManagerPtr spfurnGraph;
	BSAnimationGraphManagerPtr spactorGraph;

	TESObjectREFR* pFurniture = apFurniture->ucFormType == 0x41 ? apFurniture : 0;
	if (pFurniture)
	{
		bool bAnimationDisabled = ((pFurniture->uiFlags >> 1) & 1) != 0;
		if (bAnimationDisabled)
			return;
	}

	if (!apFurniture->AnimGraphHolder.GetAnimationGraphManager(&spfurnGraph))
		return;
	if (!arActor.AnimGraphHolder.GetAnimationGraphManager(&spactorGraph))
		return;
	if (ContainsUntaggedKeyAt58((const unsigned __int64*)spactorGraph.Get(), (const unsigned __int64*)&spfurnGraph))
		return;

	spactorGraph.Get()->AddDependentManager(spfurnGraph, true);
}
#pragma pop_macro("_VARIADIC_MAX")
