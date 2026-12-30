// Functions of game/ai/combat/CombatBehaviorEquip in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESForm.h"
#include "shared/CombatBehaviorStackFrame.h"
#include "shared/CombatState.h"
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "IMovementState.h"
#include "ActorState.h"

// @f4 0x141106320  game/ai/combat/CombatBehaviorEquip.cpp:113
namespace ns_CombatBehaviorEquipObject_Enter {
class TESObjectWEAP;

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

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x1a - 0x8];
	uint8_t ucFormType;
	uint8_t pad1b[0x20 - 0x1b];
};

class TBO_InstanceData
{
public:
	virtual void Release(uint32_t auiFlags);   // slot 0, called when the count drops to zero
	uint32_t uiRefCount;
};

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
	BGSObjectInstance(const BGSObjectInstance& a);
	~BGSObjectInstance()
	{
		TBO_InstanceData* p = pInstanceData;
		if (p && !_InterlockedDecrement((long*)&p->uiRefCount))
			p->Release(1);
	}
	BGSObjectInstance& operator=(const BGSObjectInstance& a);
	bool operator==(const BGSObjectInstance& a) const { return pObject == a.pObject && pInstanceData == a.pInstanceData; }

	TESForm* pObject;
	TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class TESObjectREFR : public TESForm
{
public:
	unsigned int GetInventoryItemStack(const BGSObjectInstance& arInstance) const;
};


enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
};

class AIProcess;
class BGSEquipSlot;

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool IsAttacking(BGSEquipIndex aEquipIndex) const;
	BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;

	uint8_t pad30[0x300 - 0x30];
	AIProcess* pCurrentProcess;
};

class AIProcess
{
public:
	BGSObjectInstance GetEquippedItem(const BGSEquipSlot* apSlot) const;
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

	struct ObjectPtr
	{
		CombatBehaviorStack* pStack;
		uint32_t uiIndex;

		template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
	};
};

class CombatInventoryItem
{
public:
	uint8_t pad00[0x10];
	BGSObjectInstance kInstance;
	uint8_t pad20[0x28 - 0x20];
	const BGSEquipSlot* pEquipSlot;
};

class CombatInventoryItemDataMap
{
public:
	unsigned int GetCount(const BGSObjectInstance& arInstance) const;
};

class CombatInventory
{
public:
	bool IsItemEquipped(const BGSObjectInstance& arInstance) const;
	void Equip(unsigned int auiIndex, CombatInventoryItem* apItem);

	uint8_t pad00[0xe8];
	CombatInventoryItemDataMap kItemMap;
};

class CombatController
{
public:
	uint8_t pad00[0x50];
	CombatInventory* pInventory;
	uint8_t pad58[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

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
	CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return kCurrentObject; }

	uint8_t pad00[0x128];
	CombatBehaviorStack::ObjectPtr kCurrentObject;
	uint8_t pad138[0x158 - 0x138];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class ActorEquipManager
{
public:
	bool EquipObject(Actor* apActor, const BGSObjectInstance& arInstance, unsigned int auiStackID, unsigned int auiCount, const BGSEquipSlot* apSlot, bool abQueue, bool abForce, bool abSounds, bool abApplyNow, bool abLocked);
	bool UnequipSlot(Actor* apActor, const BGSEquipSlot* apSlot, bool abQueue, bool abSounds);
};
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern const BGSEquipIndex BGSEquipIndex_INVALID;

class CombatBehaviorEquipContext
{
public:
	unsigned int uiIndex;
	CombatInventoryItem* pItem;
	bool bEquipped;
};

class CombatBehaviorEquipObject
{
public:
	void Enter();
};

// src: PC_PDB_2019 0x141106320
void CombatBehaviorEquipObject::Enter()
{
	bool bResult = false;
	ActorSmartPtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pTree->pController->GetAttacker());
	CombatBehaviorEquipContext* pContext = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorEquipContext>();
	if (!spattacker.pPointer->IsAttacking(BGSEquipIndex_INVALID))
	{
		const BGSEquipSlot* pSlot = pContext->pItem->pEquipSlot;
		BGSObjectInstance currentItem = spattacker.pPointer->pCurrentProcess->GetEquippedItem(pSlot);
		BGSObjectInstance newItem(pContext->pItem->kInstance);
		if (newItem.pObject->ucFormType == 0x2b && spattacker.pPointer->GetUnarmedWeapon() == newItem)
		{
			BGSObjectInstance kEmpty(0, 0);
			newItem = kEmpty;
		}
		if (newItem == currentItem)
		{
			bResult = true;
		}
		else if (newItem.pObject)
		{
			CombatInventory* pInventory = CombatBehaviorController_pCurrentThread->pTree->pController->pInventory;
			if (!pInventory->IsItemEquipped(newItem) || pInventory->kItemMap.GetCount(newItem) > 1)
			{
				unsigned int uiStack = spattacker.pPointer->GetInventoryItemStack(newItem);
				BGSObjectInstance kInstance(newItem.pObject, 0);
				bResult = BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(spattacker.pPointer, kInstance, uiStack, 1, pSlot, true, false, true, false, false);
			}
		}
		else
		{
			bResult = BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipSlot(spattacker.pPointer, pSlot, true, false);
		}
	}
	if (bResult)
	{
		CombatBehaviorController_pCurrentThread->pTree->pController->pInventory->Equip(pContext->uiIndex, pContext->pItem);
		pContext->bEquipped = true;
	}
	else
	{
		CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace ns_CombatBehaviorEquipObject_Enter

// @f4 0x1411066b0  game/ai/combat/CombatBehaviorEquip.cpp:153
namespace ns_CombatBehaviorEquipObject_Update {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};




class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    virtual void VirtualSlot182();
    virtual void VirtualSlot183();
    virtual void VirtualSlot184();
    virtual void VirtualSlot185();
    virtual void VirtualSlot186();
    virtual void VirtualSlot187();
    virtual void VirtualSlot188();
    virtual void VirtualSlot189();
    virtual void VirtualSlot190();
    virtual void VirtualSlot191();
    virtual void VirtualSlot192();
    virtual void VirtualSlot193();
    virtual void VirtualSlot194();
    virtual void VirtualSlot195();
    virtual void VirtualSlot196();
    virtual void VirtualSlot197();
    virtual void VirtualSlot198();
    virtual void VirtualSlot199();
    virtual void VirtualSlot200();

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    TESObjectCELL* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    TESBoundObject* pUnknown0E0;
    void* pUnknown0E8;
    LOADED_REF_DATA* pUnknown0F0;
    BGSInventoryList* pUnknown0F8;
    ExtraDataList* pUnknown100;
    void* pUnknown108;
};



class ActorState : public IMovementState {
public:
    // Bits 25-27 of the first flags word.
    unsigned int GetFlags1Bits25() const { return (uiFlags1 >> 25) & 7; }

    enum WEAPON_STATE {
        WEAPON_STATE_SHEATHED,
        WEAPON_STATE_WANT_TO_DRAW,
        WEAPON_STATE_DRAWING,
        WEAPON_STATE_DRAWN
    };

    // Bits 1-3 of the second flags word.
    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>((uiFlags2 >> 1) & 7); }

    unsigned int uiFlags1;    // +0x08
    unsigned int uiFlags2;    // +0x0c
};

struct UnknownBlock100 {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

class AIProcess {
public:
    bool CurrentlyLoadingWeaponSet() const;
    bool IsItemQueued() const;
};

class BGSLocation;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    virtual void DrawWeaponMagicHands(bool abDraw);    // slot 201

    UnknownBlock100 Unknown138;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    void* pUnknown2D0;
    void* pUnknown2D8;
    void* pUnknown2E0;
    void* pUnknown2E8;
    TESForm* pUnknown2F0;
    BGSLocation* pUnknown2F8;
    AIProcess* currentProcess;    // +0x300
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the CombatHandlePtr
    // fields stay in registers across later direct calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// A resolved proxy: keeps the looked-up actor alive while it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) {
        if (arProxy.hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};


class CombatGroup;
class CombatInventory;
class CombatBlackboard;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatState* GetCombatState() const { return pCombatState; }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    CombatGroup* pUnknown040;
    CombatState* pCombatState;                // +0x048
    CombatInventory* pUnknown050;
    CombatBlackboard* pUnknown058;
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    TESCombatStyle* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    CombatAimController* pUnknown0B0;
    CombatAimController* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    CombatViewController* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    CombatArea* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    CombatTargetSelector* pUnknown118;
    CombatTargetSelector* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorController {
public:
    static CombatController* GetCurrentCombatController();

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    CombatBehaviorThread* pUnknown60;
    CombatController* pCombatController;      // +0x68
};

class CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    void Ascend();

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    CombatBehaviorThread* pUnknown128;
    void* pUnknown130;
    CombatBehaviorTreeNode* pUnknown138;
    CombatBehaviorTreeNode* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class CombatBehaviorEquipContext;

template <class T>
class CombatBehaviorContextAction {
};

class CombatBehaviorEquipObject : public CombatBehaviorContextAction<CombatBehaviorEquipContext> {
public:
    void Update();
};

// src: PC_PDB_2019 0x1411066b0
void CombatBehaviorEquipObject::Update()
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
    if (!spattacker->currentProcess->IsItemQueued() && !spattacker->currentProcess->CurrentlyLoadingWeaponSet()) {
        spattacker->DrawWeaponMagicHands(true);
        if (spattacker->GetWeaponState() >= ActorState::WEAPON_STATE_DRAWN) {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    }
}
}   // namespace ns_CombatBehaviorEquipObject_Update

// @f4 0x1411067d0  game/ai/combat/CombatBehaviorEquip.cpp:173
namespace ns_CombatBehaviorEquipSpell_Enter {
class TESObjectCELL;

class BSFixedString;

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
  char actorData[0x128 - 0xc0];
  ActorState state;
  bool IsAttacking(BGSEquipIndex aEquipIndex) const throw();
  bool IsMovementAnimationDriven() const throw();
  float GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const throw();
  char actorPad[0x300 - 0x138];
  class AIProcess *pCurrentProcess;
  struct Methods {
    void *formAndReferenceMethods[201];
    void (*DrawWeaponMagicHands)(Actor *, bool);
  };
  void DrawWeaponMagicHands(bool abDraw) {
    (*reinterpret_cast<Methods **>(this))->DrawWeaponMagicHands(this, abDraw);
  }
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

class BGSEquipSlot;
class SpellItem;
class TBO_InstanceData {
public:
  virtual void DeleteThis(unsigned int auiFlags) throw();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(const BGSObjectInstance &) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *p = spInstanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      p->DeleteThis(1);
  }
};
class AIProcess {
public:
  BGSObjectInstance GetEquippedItem(const BGSEquipSlot *apSlot) const throw();
};
class CombatInventoryItem {
public:
  char itemData[0x10];
  BGSObjectInstance Instance;
  char moreData[0x8];
  const BGSEquipSlot *pEquipSlot;
  BGSObjectInstance GetInstance() const throw() { return Instance; }
  const BGSEquipSlot *GetEquipSlot() const throw() { return pEquipSlot; }
};
class CombatInventory {
public:
  void Equip(unsigned auiSlot, CombatInventoryItem *apItem) throw();
};
class CombatState;
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char state58[0x68 - 0x58];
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
  BehaviorFrames *pThread;
  unsigned uiStackIndex;
  unsigned depth;
};
struct CombatBehaviorThread {
  char stack[0x128];
  ObjectPtr current;
  char pad[0x158 - 0x128 - sizeof(ObjectPtr)];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() throw() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() throw() {
    ObjectPtr current = CombatBehaviorController_pCurrentThread->current;
    BehaviorFrames *frames = current.pThread;
    BehaviorFrame *entries =
        (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    return reinterpret_cast<T *>(frames->stack.pBuffer +
                                 entries[current.uiStackIndex].stackOffset);
  }
};
class CombatBehaviorEquipContext : public CombatBehaviorContext<CombatBehaviorEquipContext> {
public:
  unsigned uiSlot;
  NiPointer<CombatInventoryItem> spItem;
  const NiPointer<CombatInventoryItem> &GetItem() const { return spItem; }
  bool bEquipped;
};
template <class Context> class CombatBehaviorContextAction {};
namespace MagicSystem {
enum CastingSource { LEFT_HAND = 0, RIGHT_HAND = 1, OTHER = 2, INSTANT = 3 };
}
class ActorEquipManager {
public:
  bool EquipSpell(Actor *apActor, SpellItem *apSpell,
                  MagicSystem::CastingSource aeSource) throw();
};
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern MagicSystem::CastingSource Actor_GetMagicCastingSource_BGSEquipSlot(const Actor *self, const BGSEquipSlot *apSlot) throw();
class CombatBehaviorEquipSpell
    : public CombatBehaviorContextAction<CombatBehaviorEquipContext> {
public:
  void Enter();
};

// src: PC_PDB_2019 0x1411067d0
void CombatBehaviorEquipSpell::Enter() {
  ActorRef spattacker(CurrentController()->Attacker());
  CombatBehaviorEquipContext *context = CombatBehaviorEquipContext::GetContext();
  TESForm *pEquipped = spattacker.actor->pCurrentProcess->GetEquippedItem(context->GetItem()->GetEquipSlot()).pObject;
  TESForm *pSpell = context->GetItem()->GetInstance().pObject;
  if (pEquipped != pSpell)
    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipSpell(spattacker.actor, (SpellItem *)pSpell,
                              Actor_GetMagicCastingSource_BGSEquipSlot(spattacker.actor, context->GetItem()->GetEquipSlot()));
  CurrentController()->pCombatInventory->Equip(context->uiSlot, context->GetItem());
  context->bEquipped = true;
  spattacker.actor->DrawWeaponMagicHands(true);
}
}   // namespace ns_CombatBehaviorEquipSpell_Enter
