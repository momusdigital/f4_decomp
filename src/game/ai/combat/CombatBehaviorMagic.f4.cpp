// Functions of game/ai/combat/CombatBehaviorMagic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "NiRefObject.h"
#include "AITimer.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSFixedString.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSPointerHandle.h"
#include "shared/CombatBehaviorTree.h"
#include "shared/CombatBehaviorIdle.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatStaticBlackboard.h"
#include "types/BGSEquipSlot.h"
#include "Actor.h"
#include "types/CombatGroup.h"
#include "types/CombatState.h"
#include "types/CombatInventory.h"
#include "types/CombatBlackboard.h"
#include "types/TESCombatStyle.h"
#include "shared/CombatViewController.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/ActorMagicCaster.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/ActorCause.h"
#include "types/CombatBehaviorRepeat.h"
#include "types/CombatBehaviorContextMagic.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLocation.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "shared/CombatBehaviorStack.h"

// @f4 0x14115e800  game/ai/combat/CombatBehaviorMagic.cpp:93
namespace ns_CombatBehaviorContextMagic_ctor_CombatInventoryItem {

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};


class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0xc];
    unsigned int iFormID;
    unsigned char pad18[8];
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class Actor;
// The null handle.
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

class NiAVObject;

class ActorMagicCaster
{
public:
    virtual ~ActorMagicCaster();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void UnknownVirtual68();  // placeholder, not used here
    virtual void UnknownVirtual70();  // placeholder, not used here
    virtual NiAVObject* GetMagicNode();  // src: reasoned
    virtual void UnknownVirtual80();  // placeholder, not used here
    virtual void UnknownVirtual88();  // placeholder, not used here
    virtual void UnknownVirtual90();  // placeholder, not used here
    virtual void UnknownVirtual98();  // placeholder, not used here
    virtual void UnknownVirtualA0();  // placeholder, not used here
    virtual void UnknownVirtualA8();  // placeholder, not used here
    virtual unsigned int GetCastingSource();  // src: reasoned
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void UnknownVirtual68();  // placeholder, not used here
    virtual void UnknownVirtual70();  // placeholder, not used here
    virtual void UnknownVirtual78();  // placeholder, not used here
    virtual void UnknownVirtual80();  // placeholder, not used here
    virtual void UnknownVirtual88();  // placeholder, not used here
    virtual void UnknownVirtual90();  // placeholder, not used here
    virtual void UnknownVirtual98();  // placeholder, not used here
    virtual void UnknownVirtualA0();  // placeholder, not used here
    virtual void UnknownVirtualA8();  // placeholder, not used here
    virtual void UnknownVirtualB0();  // placeholder, not used here
    virtual void UnknownVirtualB8();  // placeholder, not used here
    virtual void UnknownVirtualC0();  // placeholder, not used here
    virtual void UnknownVirtualC8();  // placeholder, not used here
    virtual void UnknownVirtualD0();  // placeholder, not used here
    virtual void UnknownVirtualD8();  // placeholder, not used here
    virtual void UnknownVirtualE0();  // placeholder, not used here
    virtual void UnknownVirtualE8();  // placeholder, not used here
    virtual void UnknownVirtualF0();  // placeholder, not used here
    virtual void UnknownVirtualF8();  // placeholder, not used here
    virtual void UnknownVirtual100();  // placeholder, not used here
    virtual void UnknownVirtual108();  // placeholder, not used here
    virtual void UnknownVirtual110();  // placeholder, not used here
    virtual void UnknownVirtual118();  // placeholder, not used here
    virtual void UnknownVirtual120();  // placeholder, not used here
    virtual void UnknownVirtual128();  // placeholder, not used here
    virtual void UnknownVirtual130();  // placeholder, not used here
    virtual void UnknownVirtual138();  // placeholder, not used here
    virtual void UnknownVirtual140();  // placeholder, not used here
    virtual void UnknownVirtual148();  // placeholder, not used here
    virtual void UnknownVirtual150();  // placeholder, not used here
    virtual void UnknownVirtual158();  // placeholder, not used here
    virtual void UnknownVirtual160();  // placeholder, not used here
    virtual void UnknownVirtual168();  // placeholder, not used here
    virtual void UnknownVirtual170();  // placeholder, not used here
    virtual void UnknownVirtual178();  // placeholder, not used here
    virtual void UnknownVirtual180();  // placeholder, not used here
    virtual void UnknownVirtual188();  // placeholder, not used here
    virtual void UnknownVirtual190();  // placeholder, not used here
    virtual void UnknownVirtual198();  // placeholder, not used here
    virtual void UnknownVirtual1A0();  // placeholder, not used here
    virtual void UnknownVirtual1A8();  // placeholder, not used here
    virtual void UnknownVirtual1B0();  // placeholder, not used here
    virtual void UnknownVirtual1B8();  // placeholder, not used here
    virtual void UnknownVirtual1C0();  // placeholder, not used here
    virtual void UnknownVirtual1C8();  // placeholder, not used here
    virtual void UnknownVirtual1D0();  // placeholder, not used here
    virtual void UnknownVirtual1D8();  // placeholder, not used here
    virtual void UnknownVirtual1E0();  // placeholder, not used here
    virtual void UnknownVirtual1E8();  // placeholder, not used here
    virtual void UnknownVirtual1F0();  // placeholder, not used here
    virtual void UnknownVirtual1F8();  // placeholder, not used here
    virtual void UnknownVirtual200();  // placeholder, not used here
    virtual void UnknownVirtual208();  // placeholder, not used here
    virtual void UnknownVirtual210();  // placeholder, not used here
    virtual void UnknownVirtual218();  // placeholder, not used here
    virtual void UnknownVirtual220();  // placeholder, not used here
    virtual void UnknownVirtual228();  // placeholder, not used here
    virtual void UnknownVirtual230();  // placeholder, not used here
    virtual void UnknownVirtual238();  // placeholder, not used here
    virtual void UnknownVirtual240();  // placeholder, not used here
    virtual void UnknownVirtual248();  // placeholder, not used here
    virtual void UnknownVirtual250();  // placeholder, not used here
    virtual void UnknownVirtual258();  // placeholder, not used here
    virtual void UnknownVirtual260();  // placeholder, not used here
    virtual void UnknownVirtual268();  // placeholder, not used here
    virtual void UnknownVirtual270();  // placeholder, not used here
    virtual void UnknownVirtual278();  // placeholder, not used here
    virtual void UnknownVirtual280();  // placeholder, not used here
    virtual void UnknownVirtual288();  // placeholder, not used here
    virtual void UnknownVirtual290();  // placeholder, not used here
    virtual void UnknownVirtual298();  // placeholder, not used here
    virtual void UnknownVirtual2A0();  // placeholder, not used here
    virtual void UnknownVirtual2A8();  // placeholder, not used here
    virtual void UnknownVirtual2B0();  // placeholder, not used here
    virtual void UnknownVirtual2B8();  // placeholder, not used here
    virtual void UnknownVirtual2C0();  // placeholder, not used here
    virtual void UnknownVirtual2C8();  // placeholder, not used here
    virtual void UnknownVirtual2D0();  // placeholder, not used here
    virtual void UnknownVirtual2D8();  // placeholder, not used here
    virtual void UnknownVirtual2E0();  // placeholder, not used here
    virtual void UnknownVirtual2E8();  // placeholder, not used here
    virtual void UnknownVirtual2F0();  // placeholder, not used here
    virtual void UnknownVirtual2F8();  // placeholder, not used here
    virtual void UnknownVirtual300();  // placeholder, not used here
    virtual void UnknownVirtual308();  // placeholder, not used here
    virtual void UnknownVirtual310();  // placeholder, not used here
    virtual void UnknownVirtual318();  // placeholder, not used here
    virtual void UnknownVirtual320();  // placeholder, not used here
    virtual void UnknownVirtual328();  // placeholder, not used here
    virtual void UnknownVirtual330();  // placeholder, not used here
    virtual void UnknownVirtual338();  // placeholder, not used here
    virtual void UnknownVirtual340();  // placeholder, not used here
    virtual void UnknownVirtual348();  // placeholder, not used here
    virtual void UnknownVirtual350();  // placeholder, not used here
    virtual void UnknownVirtual358();  // placeholder, not used here
    virtual void UnknownVirtual360();  // placeholder, not used here
    virtual void UnknownVirtual368();  // placeholder, not used here
    virtual void UnknownVirtual370();  // placeholder, not used here
    virtual void UnknownVirtual378();  // placeholder, not used here
    virtual void UnknownVirtual380();  // placeholder, not used here
    virtual void UnknownVirtual388();  // placeholder, not used here
    virtual void UnknownVirtual390();  // placeholder, not used here
    virtual void UnknownVirtual398();  // placeholder, not used here
    virtual void UnknownVirtual3A0();  // placeholder, not used here
    virtual void UnknownVirtual3A8();  // placeholder, not used here
    virtual void UnknownVirtual3B0();  // placeholder, not used here
    virtual void UnknownVirtual3B8();  // placeholder, not used here
    virtual void UnknownVirtual3C0();  // placeholder, not used here
    virtual void UnknownVirtual3C8();  // placeholder, not used here
    virtual void UnknownVirtual3D0();  // placeholder, not used here
    virtual void UnknownVirtual3D8();  // placeholder, not used here
    virtual ActorMagicCaster* GetMagicCaster(int aeSource);  // src: reasoned
};

int Actor_GetMagicCastingSource_BGSEquipSlot(Actor* apActor, void* apSlot);  // Actor::GetMagicCastingSource


// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        unsigned int iHandle = ahHandle.iBits;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & 0x1FFFFF;
            unsigned int uiAge = iHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
                || ((unsigned int)arspObject.m_pObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject.m_pObject != 0;
    }
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr.m_pObject;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }

    unsigned char pad00[0x68];
    BSPointerHandle<Actor> hAttacker;
    unsigned char pad6c[0x10c];
    NiPointer<Actor> spCachedAttacker;
};

struct CombatBehaviorTree
{
    unsigned char pad00[0x68];
    CombatController* pCombatController;
};

struct CombatBehaviorThread
{
    unsigned char pad000[0x158];
    CombatBehaviorTree* pTree;
};

// The behavior thread that runs on this thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;


class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData = 0);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && !_InterlockedDecrement(&pData->iRefCount))
            delete pData;
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class BGSProjectile;

class EffectSetting
{
public:
    unsigned char pad00[0xe0];
    BGSProjectile* pProjectileBase;
};

class MagicItem : public TESForm
{
public:
    struct Data
    {
        int iCostOverride;
        unsigned int iFlags;
    };

    EffectSetting* GetAVEffect();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void UnknownVirtual68();  // placeholder, not used here
    virtual void UnknownVirtual70();  // placeholder, not used here
    virtual void UnknownVirtual78();  // placeholder, not used here
    virtual void UnknownVirtual80();  // placeholder, not used here
    virtual void UnknownVirtual88();  // placeholder, not used here
    virtual void UnknownVirtual90();  // placeholder, not used here
    virtual void UnknownVirtual98();  // placeholder, not used here
    virtual void UnknownVirtualA0();  // placeholder, not used here
    virtual void UnknownVirtualA8();  // placeholder, not used here
    virtual void UnknownVirtualB0();  // placeholder, not used here
    virtual void UnknownVirtualB8();  // placeholder, not used here
    virtual void UnknownVirtualC0();  // placeholder, not used here
    virtual void UnknownVirtualC8();  // placeholder, not used here
    virtual void UnknownVirtualD0();  // placeholder, not used here
    virtual void UnknownVirtualD8();  // placeholder, not used here
    virtual void UnknownVirtualE0();  // placeholder, not used here
    virtual void UnknownVirtualE8();  // placeholder, not used here
    virtual void UnknownVirtualF0();  // placeholder, not used here
    virtual void UnknownVirtualF8();  // placeholder, not used here
    virtual void UnknownVirtual100();  // placeholder, not used here
    virtual void UnknownVirtual108();  // placeholder, not used here
    virtual void UnknownVirtual110();  // placeholder, not used here
    virtual void UnknownVirtual118();  // placeholder, not used here
    virtual void UnknownVirtual120();  // placeholder, not used here
    virtual void UnknownVirtual128();  // placeholder, not used here
    virtual void UnknownVirtual130();  // placeholder, not used here
    virtual void UnknownVirtual138();  // placeholder, not used here
    virtual void UnknownVirtual140();  // placeholder, not used here
    virtual void UnknownVirtual148();  // placeholder, not used here
    virtual void UnknownVirtual150();  // placeholder, not used here
    virtual void UnknownVirtual158();  // placeholder, not used here
    virtual void UnknownVirtual160();  // placeholder, not used here
    virtual void UnknownVirtual168();  // placeholder, not used here
    virtual void UnknownVirtual170();  // placeholder, not used here
    virtual void UnknownVirtual178();  // placeholder, not used here
    virtual void UnknownVirtual180();  // placeholder, not used here
    virtual void UnknownVirtual188();  // placeholder, not used here
    virtual void UnknownVirtual190();  // placeholder, not used here
    virtual void UnknownVirtual198();  // placeholder, not used here
    virtual void UnknownVirtual1A0();  // placeholder, not used here
    virtual void UnknownVirtual1A8();  // placeholder, not used here
    virtual void UnknownVirtual1B0();  // placeholder, not used here
    virtual void UnknownVirtual1B8();  // placeholder, not used here
    virtual void UnknownVirtual1C0();  // placeholder, not used here
    virtual void UnknownVirtual1C8();  // placeholder, not used here
    virtual void UnknownVirtual1D0();  // placeholder, not used here
    virtual void UnknownVirtual1D8();  // placeholder, not used here
    virtual void UnknownVirtual1E0();  // placeholder, not used here
    virtual void UnknownVirtual1E8();  // placeholder, not used here
    virtual void UnknownVirtual1F0();  // placeholder, not used here
    virtual void UnknownVirtual1F8();  // placeholder, not used here
    virtual void UnknownVirtual200();  // placeholder, not used here
    virtual void UnknownVirtual208();  // placeholder, not used here
    virtual void UnknownVirtual210();  // placeholder, not used here
    virtual void UnknownVirtual218();  // placeholder, not used here
    virtual void UnknownVirtual220();  // placeholder, not used here
    virtual void UnknownVirtual228();  // placeholder, not used here
    virtual void UnknownVirtual230();  // placeholder, not used here
    virtual void UnknownVirtual238();  // placeholder, not used here
    virtual void UnknownVirtual240();  // placeholder, not used here
    virtual void UnknownVirtual248();  // placeholder, not used here
    virtual void UnknownVirtual250();  // placeholder, not used here
    virtual void UnknownVirtual258();  // placeholder, not used here
    virtual void UnknownVirtual260();  // placeholder, not used here
    virtual void UnknownVirtual268();  // placeholder, not used here
    virtual void UnknownVirtual270();  // placeholder, not used here
    virtual void UnknownVirtual278();  // placeholder, not used here
    virtual void UnknownVirtual280();  // placeholder, not used here
    virtual void UnknownVirtual288();  // placeholder, not used here
    virtual void UnknownVirtual290();  // placeholder, not used here
    virtual void UnknownVirtual298();  // placeholder, not used here
    virtual void UnknownVirtual2A0();  // placeholder, not used here
    virtual void UnknownVirtual2A8();  // placeholder, not used here
    virtual void UnknownVirtual2B0();  // placeholder, not used here
    virtual void UnknownVirtual2B8();  // placeholder, not used here
    virtual void UnknownVirtual2C0();  // placeholder, not used here
    virtual void UnknownVirtual2C8();  // placeholder, not used here
    virtual void UnknownVirtual2D0();  // placeholder, not used here
    virtual void UnknownVirtual2D8();  // placeholder, not used here
    virtual void UnknownVirtual2E0();  // placeholder, not used here
    virtual void UnknownVirtual2E8();  // placeholder, not used here
    virtual void UnknownVirtual2F0();  // placeholder, not used here
    virtual void UnknownVirtual2F8();  // placeholder, not used here
    virtual void UnknownVirtual300();  // placeholder, not used here
    virtual void UnknownVirtual308();  // placeholder, not used here
    virtual void UnknownVirtual310();  // placeholder, not used here
    virtual void UnknownVirtual318();  // placeholder, not used here
    virtual void UnknownVirtual320();  // placeholder, not used here
    virtual void UnknownVirtual328();  // placeholder, not used here
    virtual void UnknownVirtual330();  // placeholder, not used here
    virtual void UnknownVirtual338();  // placeholder, not used here
    virtual void UnknownVirtual340();  // placeholder, not used here
    virtual int GetCastingType();  // src: reasoned
    virtual void UnknownVirtual350();  // placeholder, not used here
    virtual int GetDelivery();  // src: reasoned
    virtual void UnknownVirtual360();  // placeholder, not used here
    virtual void UnknownVirtual368();  // placeholder, not used here
    virtual void UnknownVirtual370();  // placeholder, not used here
    virtual void UnknownVirtual378();  // placeholder, not used here
    virtual void UnknownVirtual380();  // placeholder, not used here
    virtual void UnknownVirtual388();  // placeholder, not used here
    virtual void UnknownVirtual390();  // placeholder, not used here
    virtual void UnknownVirtual398();  // placeholder, not used here
    virtual void UnknownVirtual3A0();  // placeholder, not used here
    virtual void UnknownVirtual3A8();  // placeholder, not used here
    virtual void UnknownVirtual3B0();  // placeholder, not used here
    virtual void UnknownVirtual3B8();  // placeholder, not used here
    virtual void UnknownVirtual3C0();  // placeholder, not used here
    virtual void UnknownVirtual3C8();  // placeholder, not used here
    virtual void UnknownVirtual3D0();  // placeholder, not used here
    virtual void UnknownVirtual3D8();  // placeholder, not used here
    virtual void UnknownVirtual3E0();  // placeholder, not used here
    virtual void UnknownVirtual3E8();  // placeholder, not used here
    virtual void UnknownVirtual3F0();  // placeholder, not used here
    virtual void UnknownVirtual3F8();  // placeholder, not used here
    virtual Data* GetData();  // src: reasoned
};

class NiAVObject;

class CombatAimController
{
public:
    enum PRIORITY
    {
    };
};

class CombatProjectileAimController : public NiRefObject
{
public:
    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    CombatProjectileAimController(CombatController* apController, BGSProjectile* apProjectile,
                                  const BGSObjectInstance& arInstance, NiAVObject* apNode, float afSpeed,
                                  CombatAimController::PRIORITY aePriority);
    bool CanUpdate() const { return !((uiFlags >> 1) & 1); }
    void SetOwnerID(const TESForm* apForm, unsigned int auiSource) { uiOwnerID = (apForm ? apForm->iFormID << 8 : 0) | auiSource; }
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void Update();  // src: reasoned

    unsigned char pad10[0x20];
    unsigned int uiOwnerID;
    unsigned int uiFlags;
    float fTimerStart;
    float fTimerLength;
    unsigned char pad40[0x74];
    float fAimVariance;
    unsigned char padb8[0x18];
};

class CombatMagicCaster : public NiRefObject
{
public:
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void SetAimController(CombatProjectileAimController* apController);  // src: reasoned
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void UnknownVirtual18();  // placeholder, not used here
    virtual void UnknownVirtual20();  // placeholder, not used here
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual float GetSpeed();  // src: reasoned
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual void UnknownVirtual50();  // placeholder, not used here
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void UnknownVirtual68();  // placeholder, not used here
    virtual void UnknownVirtual70();  // placeholder, not used here
    virtual void UnknownVirtual78();  // placeholder, not used here
    virtual void UnknownVirtual80();  // placeholder, not used here
    virtual void UnknownVirtual88();  // placeholder, not used here
    virtual void UnknownVirtual90();  // placeholder, not used here
    virtual void UnknownVirtual98();  // placeholder, not used here
    virtual void UnknownVirtualA0();  // placeholder, not used here
    virtual CombatMagicCaster* CreateMagicCaster();  // src: reasoned
    virtual MagicItem* GetMagicItem();  // src: reasoned

    unsigned char pad08[0x1c];
    int Flags;
    BGSEquipSlot* Slot;
};

// The magic aim speed multipliers for concentration and fire-and-forget spells, and the current game time.
extern float fCombatMagicConcentrationAimVariance_uValue_str;
extern float fCombatMagicImmediateAimVariance_uValue_str;
extern float AITimer_fTimer;

template <class T>
class CombatBehaviorContext
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
public:
    static CombatController* GetCombatController() { return CombatBehaviorController_pCurrentThread->pTree->pCombatController; }
};

class CombatBehaviorContextMagic : public CombatBehaviorContext<CombatBehaviorContextMagic>
{
public:
    CombatBehaviorContextMagic(CombatInventoryItem* apEquippedItem);

    ActorMagicCaster* pMagicCaster;
    MagicItem* pMagic;
    NiPointer<CombatMagicCaster> spCaster;
    NiPointer<CombatProjectileAimController> spAimController;
};

// src: PC_PDB_2019 0x14115e800
CombatBehaviorContextMagic::CombatBehaviorContextMagic(CombatInventoryItem* apEquippedItem)
{
    CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());
    pMagic = apEquippedItem->GetMagicItem();
    int eSource = (pMagic->GetData()->iFlags & 0x40000) ? 3 : Actor_GetMagicCastingSource_BGSEquipSlot(spattacker, apEquippedItem->Slot);
    pMagicCaster = spattacker->GetMagicCaster(eSource);
    spCaster = apEquippedItem->CreateMagicCaster();
    int eDelivery = pMagic->GetDelivery();
    if (eDelivery == 2 || eDelivery == 3)
    {
        BGSProjectile* pProjectile = eDelivery == 2 ? pMagic->GetAVEffect()->pProjectileBase : 0;
        spAimController = new CombatProjectileAimController(GetCombatController(), pProjectile,
                                                            pMagic, pMagicCaster->GetMagicNode(),
                                                            apEquippedItem->GetSpeed(), (CombatAimController::PRIORITY)4);
        {
            CombatProjectileAimController* pAim = spAimController;
            pAim->SetOwnerID(pMagic, pMagicCaster->GetCastingSource());
        }
        if (!(apEquippedItem->Flags & 0xf))
            spAimController->uiFlags |= 4;
        else
            spAimController->uiFlags &= ~4;
        {
            CombatProjectileAimController* pAim = spAimController;
            if (pMagic->GetCastingType() == 2)
                pAim->uiFlags |= 0x400;
            else
                pAim->uiFlags &= ~0x400;
        }
        spAimController->fAimVariance = pMagic->GetCastingType() == 2 ? fCombatMagicConcentrationAimVariance_uValue_str : fCombatMagicImmediateAimVariance_uValue_str;
        spCaster->SetAimController(spAimController);
        CombatProjectileAimController* pAim = spAimController;
        if (AITimer_fTimer - pAim->fTimerStart >= pAim->fTimerLength && pAim->CanUpdate())
            pAim->Update();
    }
}
}   // namespace ns_CombatBehaviorContextMagic_ctor_CombatInventoryItem

// @f4 0x14115ec60  game/ai/combat/CombatBehaviorMagic.cpp:126
namespace ns_CombatBehaviorContextMagic_CastSpell {


class MagicItem;
class TESBoundObject;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void QuickRelease(MagicItem* spell, TESObjectREFR* target, TESBoundObject* source);
};

class Actor : public TESObjectREFR {
public:
    bool DualCastSpell(TESObjectREFR* target);
};


template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iBits(rhs.iBits) {}

    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};


template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& object);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// An actor known by a cached pointer, or by its handle when nothing is cached.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* ptr, BSPointerHandle<T> handle) : pPtr(ptr), hHandle(ptr ? BSUntypedPointerHandle_21_5_hNull : handle) {}

    T* pPtr;                     // 00
    BSPointerHandle<T> hHandle;  // 08
};

// Holds the actor a proxy names for as long as it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& proxy)
    {
        if (proxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T>::GetSmartPointer(proxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = proxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    NiPointer<T> spPtr;  // 00
    T* pPtr;             // 08
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetActor() const { return CombatHandlePtrProxy<Actor>(pCachedActor, hActor); }

    char pad000[0x68];
    BSPointerHandle<Actor> hActor;   // 68
    BSPointerHandle<Actor> hTarget;  // 6C
    char pad070[0x178 - 0x70];
    Actor* pCachedActor;   // 178
    Actor* pCachedTarget;  // 180
};

class CombatBehaviorController {
public:
    char pad000[0x68];
    CombatController* pCombatController;  // 68
};

class CombatBehaviorThread {
public:
    char pad000[0x158];
    CombatBehaviorController* pController;  // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class MagicItem {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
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
    virtual void Unk032();
    virtual void Unk033();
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
    virtual void Unk04E();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk052();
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
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual int GetCastingType() const;  // 348
};

class MagicCaster {
public:
    virtual void Unk00();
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
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual int GetCastingSource() const;  // B0

    bool CastSpell(MagicItem* spell, TESObjectREFR* target, bool loadCast);

    char pad08[0x30 - 0x08];
    uint32_t state;  // 30
};

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void GetCategory();
    virtual void CheckStartCast();
    virtual void CheckStopCast();
    virtual void CalcCastMagicChance();
    virtual void CalcMagicHoldTime();
    virtual CombatHandlePtrProxy<Actor> GetTarget(const CombatController* controller) const;  // 50
    virtual void NotifyStartCast(const CombatController* controller);                        // 58

    long refCount;  // 08
};

class CombatProjectileAimController {
public:
    void StartFiring();
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }

    T* ptr;
};

class CombatBehaviorContextMagic {
public:
    bool CastSpell(bool dualCast) const;

    MagicCaster* pMagicCaster;                                       // 00
    MagicItem* pSpell;                                               // 08
    BSTSmartPointer<CombatMagicCaster> spCombatMagicCaster;          // 10
    BSTSmartPointer<CombatProjectileAimController> spAimController;  // 18
};

// src: PC_PDB_2019 0x14115ec60
bool CombatBehaviorContextMagic::CastSpell(bool abDualCast) const
{
    bool result = false;
    if (pMagicCaster->state == 0) {
        CombatHandlePtrProxy<Actor> targetProxy = spCombatMagicCaster->GetTarget(CombatBehaviorController_pCurrentThread->pController->pCombatController);
        CombatHandlePtr<Actor> sptarget(targetProxy);
        if (abDualCast) {
            CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetActor());
            result = spattacker->DualCastSpell(sptarget);
        } else if (pMagicCaster->GetCastingSource() == 3) {
            CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetActor());
            spattacker->QuickRelease(pSpell, sptarget, 0);
            result = true;
        } else {
            result = pMagicCaster->CastSpell(pSpell, sptarget, false);
            if (result && pSpell->GetCastingType() == 2) {
                spCombatMagicCaster->NotifyStartCast(CombatBehaviorController_pCurrentThread->pController->pCombatController);
                if (spAimController) {
                    spAimController->StartFiring();
                }
            }
        }
    }
    return result;
}
}   // namespace ns_CombatBehaviorContextMagic_CastSpell

// @f4 0x14115f230  game/ai/combat/CombatBehaviorMagic.cpp:242
namespace ns_CombatBehaviorContextMagic_CheckStartCast {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};






namespace MagicSystem {
    enum CastingSource {
        CASTING_SOURCE_0,
        CASTING_SOURCE_1
    };
}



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

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatAimController;
class CombatArea;
class CombatTargetSelector;
class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    CombatGroup* pUnknown040;
    CombatState* pUnknown048;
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

class CombatBehaviorController {
public:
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
    CombatController* pCombatController;    // +0x68

    static CombatController* GetCurrentCombatController();
};

class CombatBehaviorThread {
public:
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

    void Ascend();
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class MagicItem;

class MagicCaster {
public:
    virtual void VirtualSlot00();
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
    virtual MagicSystem::CastingSource GetCastingSource() const;    // slot 22 (ActorMagicCaster: +0xf4)

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    MagicItem* pUnknown28;    // +0x28, casting is not started while set
};

class ActorMagicCaster : public MagicCaster {
};

class CombatMagicCaster : public NiRefObject {
public:
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual bool CheckStartCast(const CombatController* apController);    // slot 6
};

class CombatProjectileAimController;

class CombatBehaviorContextMagic : public CombatBehaviorContext<CombatBehaviorContextMagic> {
public:
    bool CheckStartCast() const;

    ActorMagicCaster* pMagicCaster;                             // +0x00
    MagicItem* pMagic;                                          // +0x08
    NiPointer<CombatMagicCaster> spCaster;                      // +0x10
    NiPointer<CombatProjectileAimController> spAimController;   // +0x18
};

// src: PC_PDB_2019 0x14115f230
bool CombatBehaviorContextMagic::CheckStartCast() const
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
    bool bResult = false;
    const MagicSystem::CastingSource eSource = pMagicCaster->GetCastingSource();
    if (!pMagicCaster->pUnknown28 && spattacker->CanCast(eSource)
        && (eSource != MagicSystem::CASTING_SOURCE_1 || !spattacker->GetIsDualCasting())) {
        bResult = spCaster->CheckStartCast(CombatBehaviorController::GetCurrentCombatController());
    }
    return bResult;
}
}   // namespace ns_CombatBehaviorContextMagic_CheckStartCast

// @f4 0x14115f680  game/ai/combat/CombatBehaviorMagic.cpp:327
namespace ns_CombatBehaviorContextMagic_CheckDualCastSpells {
class MagicItem;
class CombatMagicCaster;
class CombatProjectileAimController;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the looked-up pointer is kept in rcx
    // instead of rdx up to the release.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
// src: reasoned layout (the members up to 3f0 are not used here)
class Actor : public TESObjectREFR
{
public:
    uint64_t unk110;                    // 110
    uint64_t pPostUpdateDispelList;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    uint64_t pSinksA_pBuffer;                    // 178
    uint64_t unk180;                    // 180
    uint64_t unk188;                    // 188
    uint64_t unk190;                    // 190
    uint64_t unk198;                    // 198
    uint64_t unk1a0;                    // 1a0
    uint64_t unk1a8;                    // 1a8
    uint64_t unk1b0;                    // 1b0
    uint64_t unk1b8;                    // 1b8
    uint64_t unk1c0;                    // 1c0
    uint64_t unk1c8;                    // 1c8
    uint64_t unk1d0;                    // 1d0
    uint64_t unk1d8;                    // 1d8
    uint64_t unk1e0;                    // 1e0
    uint64_t unk1e8;                    // 1e8
    uint64_t unk1f0;                    // 1f0
    uint64_t unk1f8;                    // 1f8
    uint64_t pPendingUnregistersA_pBuffer;                    // 200
    uint64_t unk208;                    // 208
    uint64_t unk210;                    // 210
    uint64_t unk218;                    // 218
    uint64_t unk220;                    // 220
    uint64_t unk228;                    // 228
    uint64_t unk230;                    // 230
    uint64_t unk238;                    // 238
    uint64_t pPendingRegistersA_pBuffer;                    // 240
    uint64_t unk248;                    // 248
    uint64_t unk250;                    // 250
    uint64_t unk258;                    // 258
    uint64_t unk260;                    // 260
    uint64_t unk268;                    // 268
    uint64_t unk270;                    // 270
    uint64_t unk278;                    // 278
    uint64_t unk280;                    // 280
    uint64_t unk288;                    // 288
    uint64_t unk290;                    // 290
    uint64_t unk298;                    // 298
    uint64_t unk2a0;                    // 2a0
    uint64_t unk2a8;                    // 2a8
    uint64_t unk2b0;                    // 2b0
    uint64_t unk2b8;                    // 2b8
    uint64_t unk2c0;                    // 2c0
    uint64_t unk2c8;                    // 2c8
    uint64_t unk2d0;                    // 2d0
    uint64_t unk2d8;                    // 2d8
    uint64_t unk2e0;                    // 2e0
    uint64_t unk2e8;                    // 2e8
    uint64_t pEditorLocForm;                    // 2f0
    uint64_t pEditorLocation;                    // 2f8
    uint64_t pCurrentProcess;                    // 300
    uint64_t pActorMover;                    // 308
    uint64_t pSpeakingAnimArchType;                    // 310
    uint64_t spMovementController_pPtr;                    // 318
    uint64_t pInitialPackage;                    // 320
    uint64_t pCombatController;                    // 328
    uint64_t pVendorFaction;                    // 330
    uint64_t AVStorage_BaseValuesA_pBuffer;                    // 338
    uint64_t unk340;                    // 340
    uint64_t unk348;                    // 348
    uint64_t AVStorage_ModifiersA_pBuffer;                    // 350
    uint64_t unk358;                    // 358
    uint64_t unk360;                    // 360
    uint64_t unk368;                    // 368
    uint64_t pExclusiveBranch;                    // 370
    uint64_t unk378;                    // 378
    uint64_t unk380;                    // 380
    uint64_t unk388;                    // 388
    uint64_t unk390;                    // 390
    uint64_t unk398;                    // 398
    uint64_t unk3a0;                    // 3a0
    uint64_t unk3a8;                    // 3a8
    uint64_t unk3b0;                    // 3b0
    uint64_t unk3b8;                    // 3b8
    uint64_t unk3c0;                    // 3c0
    uint64_t unk3c8;                    // 3c8
    uint64_t unk3d0;                    // 3d0
    uint64_t unk3d8;                    // 3d8
    uint64_t unk3e0;                    // 3e0
    uint64_t unk3e8;                    // 3e8
    // src: reasoned name (the spell the actor has selected for its second casting hand, compared with the
    // context's spell to tell whether both hands hold it)
    MagicItem* pSecondHandSpell;        // 3f0
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t pCombatGroup;                     // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t hTarget_iBits;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t pCurrentCombatStyle;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t AimControllerArray_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t pActiveAimController;                     // b0
    uint64_t pCurrentAimController;                     // b8
    uint64_t ViewControllerArray_pBuffer;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t pActiveViewController;                     // d8
    uint64_t CombatAreaArray_pBuffer;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t pActiveCombatArea;                     // f8
    uint64_t TargetSelectorArray_pBuffer;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t spDefaultTargetSelector_m_pObject;                    // 118
    uint64_t pActiveTargetSelector;                    // 120
    uint64_t CombatObjectArray_pBuffer;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t BehaviorTreeMap_pTerminator;                    // 158
    uint64_t unk160;                    // 160
    uint64_t BehaviorTreeMap_pTable;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t ResourceMap_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t ResourceMap_pTable;                     // 28
    uint64_t ThreadArray_pBuffer;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t CurrentThreadStack_pBuffer;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t pDefaultThread;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t Stack_pBuffer;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t ContextPtr_pThread;                    // 128
    uint64_t unk130;                    // 130
    uint64_t pCurrentNode;                    // 138
    uint64_t pPreviousNode;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (CombatBehaviorContextMagic; 0x20 bytes)
class CombatBehaviorContextMagic
{
public:
    bool CheckDualCastSpells() const;

    ActorMagicCaster* pMagicCaster;                         // 00
    MagicItem* pMagic;                                      // 08
    NiPointer<CombatMagicCaster> spCaster;                  // 10
    NiPointer<CombatProjectileAimController> spAimController;   // 18
};

// src: PC_PDB_2019 0x14115f680
bool CombatBehaviorContextMagic::CheckDualCastSpells() const
{
    // Look up the attacker of the combat controller this behavior runs for.
    CombatHandlePtrProxy<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    // Both hands cast this spell when the attacker's second-hand spell is the same one.
    return spattacker.GetPointer()->pSecondHandSpell == pMagic;
}
}   // namespace ns_CombatBehaviorContextMagic_CheckDualCastSpells

// @f4 0x14115f750  game/ai/combat/CombatBehaviorMagic.cpp:336
namespace ns_CombatBehaviorContextMagic_CheckDualCastCost {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};



class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}




class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
};

namespace MagicSystem {
    enum CastingSource {
        CASTING_SOURCE_0,
        CASTING_SOURCE_1
    };
}

class Actor : public TESObjectREFR {
public:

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

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatGroup;
class CombatState;
class CombatInventory;
class TESCombatStyle;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    CombatGroup* pUnknown040;
    CombatState* pUnknown048;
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

class CombatBehaviorController {
public:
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
    CombatController* pCombatController;    // +0x68

    static CombatController* GetCurrentCombatController();
};

class CombatBehaviorThread {
public:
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

    void Ascend();
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class MagicItem {
public:
    float GetCost(Actor* apCaster) const;
};

class MagicFormulas {
public:
    static float CalcDualCastCost(ActorValueOwner* apCaster, float afCost);
};

namespace MagicUtilities {
    const ActorValueInfo* GetAssociatedResource(const MagicItem* apItem, MagicSystem::CastingSource aeSource);
}

class MagicCaster {
public:
    float GetCurrentSpellCost();

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    MagicItem* pUnknown28;    // +0x28, a spell is being cast while set
};

class ActorMagicCaster : public MagicCaster {
};

class CombatMagicCaster : public NiRefObject {
};

class CombatProjectileAimController;

class CombatBehaviorContextMagic : public CombatBehaviorContext<CombatBehaviorContextMagic> {
public:
    bool CheckDualCastCost() const;

    ActorMagicCaster* pMagicCaster;                             // +0x00
    MagicItem* pMagic;                                          // +0x08
    NiPointer<CombatMagicCaster> spCaster;                      // +0x10
    NiPointer<CombatProjectileAimController> spAimController;   // +0x18
};

// src: PC_PDB_2019 0x14115f750
bool CombatBehaviorContextMagic::CheckDualCastCost() const
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
    const float fCost = pMagicCaster->pUnknown28 ? pMagicCaster->GetCurrentSpellCost() : pMagic->GetCost(spattacker);
    const float fDualCastCost = MagicFormulas::CalcDualCastCost(spattacker, fCost);
    const ActorValueInfo* pResource = MagicUtilities::GetAssociatedResource(pMagic, MagicSystem::CASTING_SOURCE_0);
    return !pResource || spattacker->GetActorValue(*pResource) >= fDualCastCost;
}
}   // namespace ns_CombatBehaviorContextMagic_CheckDualCastCost

// @f4 0x14115f910  game/ai/combat/CombatBehaviorMagic.cpp:362
namespace ns_CombatBehaviorContextMagic_LoadGame {
class HandleManager;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BGSLocation;
class NiPoint3;
class DialogueResponse;
class ActorCause;
struct FORM;
template <class Key, class Value> class BSTHashMap;

namespace MagicSystem
{
    enum CastingSource : int { kNoSource = 4 };     // value name is a guess
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    long uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (!count)
            DeleteSelf();
        return count;
    }
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

struct TESFileContainer { TESFile** pFiles; };  // member name inferred

// Virtual slot names come from the symbol map (TESForm vtable);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned);
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class MagicCaster;

// Only the TESForm and BSHandleRefObject bases are declared; the later bases are not used here.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    // Later slots are not used here.
};

class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}

    unsigned int uiHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int uiBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<unsigned>(arspObject->uiRefCount) >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // Inline element storage for the small array.
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
struct CombatFlagsT
{
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred

    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
class MagicCaster {};
class ActorMagicCaster : public MagicCaster {};
class MagicItem : public TESForm {};

class BGSLoadGameBuffer
{
public:
    bool LoadFormID(unsigned& formID);
    void LoadDataEndian(void* data, unsigned size, unsigned elementSize);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class CombatObjectSaveLoadManager;

template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject
{
public:
    static Object* Load(LoadBuffer*);
};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager,
                                           BGSSaveGameBuffer, BGSLoadGameBuffer> {};
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager,
                                               BGSSaveFormBuffer, BGSLoadFormBuffer> {};
class CombatMagicCaster : public CombatFormObject {};
class CombatAimController : public CombatObject {};
class CombatProjectileAimController : public CombatAimController {};

class CombatBehaviorContextBase;
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase {};
template <class Board>
class CombatStaticBlackboard
{
public:
    void LoadGame(BGSLoadGameBuffer*);
};
template <class Context>
class CombatBehaviorContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, CombatBehaviorContextBase> > {};

class CombatBehaviorContextMagic : public CombatBehaviorContext<CombatBehaviorContextMagic>
{
public:
    ActorMagicCaster* pMagicCaster;
    MagicItem* pMagic;
    NiPointer<CombatMagicCaster> spCaster;
    NiPointer<CombatProjectileAimController> spAimController;

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x14115f910
void CombatBehaviorContextMagic::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
    CombatBehaviorContext<CombatBehaviorContextMagic>::LoadGame(apLoadGameBuffer);
    MagicSystem::CastingSource esource = MagicSystem::kNoSource;
    apLoadGameBuffer->LoadDataEndian(&esource, sizeof(esource), sizeof(esource));
    pMagicCaster = static_cast<ActorMagicCaster*>(spattacker.pPointer->GetMagicCaster(esource));
    unsigned formID = 0;
    apLoadGameBuffer->LoadFormID(formID);
    pMagic = dynamic_cast<MagicItem*>(TESForm::GetFormByNumericID(formID));
    spCaster = static_cast<CombatMagicCaster*>(CombatFormObject::Load(apLoadGameBuffer));
    spAimController = static_cast<CombatProjectileAimController*>(CombatObject::Load(apLoadGameBuffer));
}
}   // namespace ns_CombatBehaviorContextMagic_LoadGame

// @f4 0x1411600f0  game/ai/combat/CombatBehaviorMagic.cpp:553
namespace ns_CombatBehaviorPrepareDualCast_Enter {
class HandleManager;
class BaseFormComponent;
class TESFile;
class BGSSaveFormBuffer;
class NiPoint3;
class DialogueResponse;
struct FORM;
template <class Key, class Value> class BSTHashMap;

namespace MagicSystem
{
    enum CastingType : int { kConcentration = 2 };  // value name is a guess
    enum CastingSource : int { kRightHand = 1 };     // value name is a guess
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Virtual slot names come from the symbol map (TESForm vtable);
// slots it does not name are UnknownVirtual<offset>. Parameter names are guesses.
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual void UnknownVirtual050();
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* map);
    virtual bool AddChange(int flags);
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buf) const;
    virtual void SaveGame(BGSSaveFormBuffer* buf);
    virtual void LoadGame(BGSLoadFormBuffer* buf);
    virtual void InitLoadGame(BGSLoadFormBuffer* buf);
    virtual void FinishLoadGame(BGSLoadFormBuffer* buf);
    virtual void Revert(BGSLoadFormBuffer* buf);
    virtual void InitItemImpl();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void GetFormDetailedString(char* buffer, unsigned int size) const;
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual bool GetObstacle() const;
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetDelete(bool deleted);
    virtual void SetAltered(bool altered);
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual const char* GetTextForParsedSubTag(const BSFixedString& tag) const;
    virtual void Copy(TESForm* src);
    virtual bool BelongsInGroup(FORM* group, bool a, bool b);
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void SetFormID(unsigned int formID, bool updateFile);
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileArray* SourceFiles;  // +08 a TESFileContainer, not used here
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class MagicCaster;

// Only the TESForm and BSHandleRefObject bases are declared; the later bases are not used here.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Predestroy();
    virtual void UnknownVirtual258();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3& position, NiPoint3& rotation, TESForm*& location, TESForm* defaultLocation);
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void Update3DPosition(bool warp);
    virtual void UpdateSoundCallBack(bool endSound);
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual bool UpdateInDialogue(DialogueResponse* response, bool unused);
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void StopCurrentDialogue(bool force);
    virtual void FadeCurrentDialogue();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void SetActorCause(ActorCause* cause);
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual float GetActorHeightOrRefBound() const;
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void SetStartingPosition(const NiPoint3& position);
    virtual void UpdateRefLight(float delta);
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void RemoveAllObjectsWorn();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual NiPoint3 GetLookingAtLocation() const;
    virtual MagicCaster* GetMagicCaster(MagicSystem::CastingSource source);
    // Later slots are not used here.
};

class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned auiIndex) const { return static_cast<const T*>(this->GetBuffer())[auiIndex]; }
};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const
    {
        return (uiCapacity & 0x80000000) ? (void*)kData.cLocalBuffer : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
struct CombatFlagsT
{
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred

        template <class T>
        T* Get() const;
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

    void SetFailed(bool abFailed);
    void Ascend();

    template <class T>
    T* GetCurrentContext() const
    {
        return ContextPtr.Get<T>();
    }
};

template <class T>
T* CombatBehaviorThread::ObjectPtr::Get() const
{
    return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackPosition].second);
}

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Names are guesses: +28 is tested for null, +30 compared with a state value.
class MagicCaster
{
public:
    enum State : int { kConcentrating = 6 };  // value name is a guess

    virtual ~MagicCaster();

    uint64_t uiUnknown08;      // +08 meaning unknown
    uint64_t uiUnknown10;      // +10 meaning unknown
    uint64_t uiUnknown18;      // +18 meaning unknown
    uint64_t uiUnknown20;      // +20 meaning unknown
    class MagicItem* pCurrentSpell;  // +28 guess
    State eState;              // +30 guess
};

// The slots before GetCastingType are placeholders: they are not used here.
class MagicItem : public TESForm
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual MagicSystem::CastingType GetCastingType() const;  // name is a guess (returns a data field)
};

class CombatInventoryItem;

// Only the members this function needs (field names are guesses).
class CombatBehaviorContextMagic
{
public:
    bool CheckStartCast() const;
    bool CheckDualCastSpells() const;
    bool CheckDualCastCost() const;

    uint64_t uiUnknown00;   // +00 static blackboard base, meaning unknown
    MagicItem* pMagicItem;  // +08 set from the inventory item in the constructor
};

class CombatBehaviorBranch
{
};

template <class Context, class Node>
class CombatBehaviorContextChild
{
public:
    Context* GetContext() const
    {
        return CombatBehaviorController_pCurrentThread->GetCurrentContext<Context>();
    }
};

template <class Context>
class CombatBehaviorContextBranch : public CombatBehaviorContextChild<Context, CombatBehaviorBranch>
{
};

class CombatBehaviorPrepareDualCast : public CombatBehaviorContextBranch<CombatBehaviorContextMagic>
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x1411600f0
void CombatBehaviorPrepareDualCast::Enter()
{
    CombatBehaviorContextMagic* pContext = GetContext();
    if (pContext->CheckDualCastSpells() && pContext->CheckDualCastCost() && pContext->CheckStartCast())
    {
        bool bReady = true;
        if (pContext->pMagicItem->GetCastingType() == MagicSystem::kConcentration)
        {
            CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
            MagicCaster* pCaster = spattacker.pPointer->GetMagicCaster(MagicSystem::kRightHand);
            if (pCaster->pCurrentSpell && pCaster->eState != MagicCaster::kConcentrating)
                bReady = false;
        }
        if (bReady)
            return;
    }

    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace ns_CombatBehaviorPrepareDualCast_Enter

// @f4 0x141160280  game/ai/combat/CombatBehaviorMagic.cpp:578
namespace ns_CombatBehaviorPrepareDualCast_Update {
class Actor;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
namespace MagicSystem {
enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT };
enum CastingType { CONSTANT_EFFECT, FIRE_AND_FORGET, CONCENTRATION, SCROLL };
}
class MagicItem {
public:
  virtual void SpellVirtual0(); virtual void SpellVirtual1(); virtual void SpellVirtual2(); virtual void SpellVirtual3(); virtual void SpellVirtual4(); virtual void SpellVirtual5(); virtual void SpellVirtual6(); virtual void SpellVirtual7(); virtual void SpellVirtual8(); virtual void SpellVirtual9(); virtual void SpellVirtual10(); virtual void SpellVirtual11(); virtual void SpellVirtual12(); virtual void SpellVirtual13(); virtual void SpellVirtual14(); virtual void SpellVirtual15(); virtual void SpellVirtual16(); virtual void SpellVirtual17(); virtual void SpellVirtual18(); virtual void SpellVirtual19(); virtual void SpellVirtual20(); virtual void SpellVirtual21(); virtual void SpellVirtual22(); virtual void SpellVirtual23(); virtual void SpellVirtual24(); virtual void SpellVirtual25(); virtual void SpellVirtual26(); virtual void SpellVirtual27(); virtual void SpellVirtual28(); virtual void SpellVirtual29(); virtual void SpellVirtual30(); virtual void SpellVirtual31(); virtual void SpellVirtual32(); virtual void SpellVirtual33(); virtual void SpellVirtual34(); virtual void SpellVirtual35(); virtual void SpellVirtual36(); virtual void SpellVirtual37(); virtual void SpellVirtual38(); virtual void SpellVirtual39(); virtual void SpellVirtual40(); virtual void SpellVirtual41(); virtual void SpellVirtual42(); virtual void SpellVirtual43(); virtual void SpellVirtual44(); virtual void SpellVirtual45(); virtual void SpellVirtual46(); virtual void SpellVirtual47(); virtual void SpellVirtual48(); virtual void SpellVirtual49(); virtual void SpellVirtual50(); virtual void SpellVirtual51(); virtual void SpellVirtual52(); virtual void SpellVirtual53(); virtual void SpellVirtual54(); virtual void SpellVirtual55(); virtual void SpellVirtual56(); virtual void SpellVirtual57(); virtual void SpellVirtual58(); virtual void SpellVirtual59(); virtual void SpellVirtual60(); virtual void SpellVirtual61(); virtual void SpellVirtual62(); virtual void SpellVirtual63(); virtual void SpellVirtual64(); virtual void SpellVirtual65(); virtual void SpellVirtual66(); virtual void SpellVirtual67(); virtual void SpellVirtual68(); virtual void SpellVirtual69(); virtual void SpellVirtual70(); virtual void SpellVirtual71(); virtual void SpellVirtual72(); virtual void SpellVirtual73(); virtual void SpellVirtual74(); virtual void SpellVirtual75(); virtual void SpellVirtual76(); virtual void SpellVirtual77(); virtual void SpellVirtual78(); virtual void SpellVirtual79(); virtual void SpellVirtual80(); virtual void SpellVirtual81(); virtual void SpellVirtual82(); virtual void SpellVirtual83(); virtual void SpellVirtual84(); virtual void SpellVirtual85(); virtual void SpellVirtual86(); virtual void SpellVirtual87(); virtual void SpellVirtual88(); virtual void SpellVirtual89(); virtual void SpellVirtual90(); virtual void SpellVirtual91(); virtual void SpellVirtual92(); virtual void SpellVirtual93(); virtual void SpellVirtual94(); virtual void SpellVirtual95(); virtual void SpellVirtual96(); virtual void SpellVirtual97(); virtual void SpellVirtual98(); virtual void SpellVirtual99(); virtual void SpellVirtual100(); virtual void SpellVirtual101(); virtual void SpellVirtual102(); virtual void SpellVirtual103(); virtual void SpellVirtual104();
  virtual MagicSystem::CastingType GetCastingType() const;
};
class MagicCaster {
public:
  virtual ~MagicCaster();
  char pad08[0x20];
  MagicItem *pCurrentSpell;
  int eState;
  float fCastingTimer;
  void InterruptCast(bool abRefund) throw();
};
class TESForm {
public:
  virtual void ActorVirtual0(); virtual void ActorVirtual1(); virtual void ActorVirtual2(); virtual void ActorVirtual3(); virtual void ActorVirtual4(); virtual void ActorVirtual5(); virtual void ActorVirtual6(); virtual void ActorVirtual7(); virtual void ActorVirtual8(); virtual void ActorVirtual9(); virtual void ActorVirtual10(); virtual void ActorVirtual11(); virtual void ActorVirtual12(); virtual void ActorVirtual13(); virtual void ActorVirtual14(); virtual void ActorVirtual15(); virtual void ActorVirtual16(); virtual void ActorVirtual17(); virtual void ActorVirtual18(); virtual void ActorVirtual19(); virtual void ActorVirtual20(); virtual void ActorVirtual21(); virtual void ActorVirtual22(); virtual void ActorVirtual23(); virtual void ActorVirtual24(); virtual void ActorVirtual25(); virtual void ActorVirtual26(); virtual void ActorVirtual27(); virtual void ActorVirtual28(); virtual void ActorVirtual29(); virtual void ActorVirtual30(); virtual void ActorVirtual31(); virtual void ActorVirtual32(); virtual void ActorVirtual33(); virtual void ActorVirtual34(); virtual void ActorVirtual35(); virtual void ActorVirtual36(); virtual void ActorVirtual37(); virtual void ActorVirtual38(); virtual void ActorVirtual39(); virtual void ActorVirtual40(); virtual void ActorVirtual41(); virtual void ActorVirtual42(); virtual void ActorVirtual43(); virtual void ActorVirtual44(); virtual void ActorVirtual45(); virtual void ActorVirtual46(); virtual void ActorVirtual47(); virtual void ActorVirtual48(); virtual void ActorVirtual49(); virtual void ActorVirtual50(); virtual void ActorVirtual51(); virtual void ActorVirtual52(); virtual void ActorVirtual53(); virtual void ActorVirtual54(); virtual void ActorVirtual55(); virtual void ActorVirtual56(); virtual void ActorVirtual57(); virtual void ActorVirtual58(); virtual void ActorVirtual59(); virtual void ActorVirtual60(); virtual void ActorVirtual61(); virtual void ActorVirtual62(); virtual void ActorVirtual63(); virtual void ActorVirtual64(); virtual void ActorVirtual65(); virtual void ActorVirtual66(); virtual void ActorVirtual67(); virtual void ActorVirtual68(); virtual void ActorVirtual69(); virtual void ActorVirtual70(); virtual void ActorVirtual71(); virtual void ActorVirtual72(); virtual void ActorVirtual73(); virtual void ActorVirtual74(); virtual void ActorVirtual75(); virtual void ActorVirtual76(); virtual void ActorVirtual77(); virtual void ActorVirtual78(); virtual void ActorVirtual79(); virtual void ActorVirtual80(); virtual void ActorVirtual81(); virtual void ActorVirtual82(); virtual void ActorVirtual83(); virtual void ActorVirtual84(); virtual void ActorVirtual85(); virtual void ActorVirtual86(); virtual void ActorVirtual87(); virtual void ActorVirtual88(); virtual void ActorVirtual89(); virtual void ActorVirtual90(); virtual void ActorVirtual91(); virtual void ActorVirtual92(); virtual void ActorVirtual93(); virtual void ActorVirtual94(); virtual void ActorVirtual95(); virtual void ActorVirtual96(); virtual void ActorVirtual97(); virtual void ActorVirtual98(); virtual void ActorVirtual99(); virtual void ActorVirtual100(); virtual void ActorVirtual101(); virtual void ActorVirtual102(); virtual void ActorVirtual103(); virtual void ActorVirtual104(); virtual void ActorVirtual105(); virtual void ActorVirtual106(); virtual void ActorVirtual107(); virtual void ActorVirtual108(); virtual void ActorVirtual109(); virtual void ActorVirtual110(); virtual void ActorVirtual111(); virtual void ActorVirtual112(); virtual void ActorVirtual113(); virtual void ActorVirtual114(); virtual void ActorVirtual115(); virtual void ActorVirtual116(); virtual void ActorVirtual117(); virtual void ActorVirtual118(); virtual void ActorVirtual119(); virtual void ActorVirtual120(); virtual void ActorVirtual121(); virtual void ActorVirtual122(); virtual void ActorVirtual123();
  virtual MagicCaster *GetMagicCaster(MagicSystem::CastingSource aeSource);
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  bool CanCast(MagicSystem::CastingSource aeSource) const throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor), hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_21_5_hNull) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};
class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  void *GetBuffer() const { return bLocal ? (void *)&acLocal : pHeap; }
  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
  union {
    void *pHeap;
    char acLocal[N];
  };
};
class CombatBehaviorStack {
public:
  struct ObjectEntry {
    unsigned __int64 uiTypeData;
    unsigned uiOffset;
  };
  class ObjectPtr {
  public:
    template <class T> T *GetObject() const {
      const ObjectEntry *pEntries =
          static_cast<const ObjectEntry *>(pStack->kObjects.GetBuffer());
      return reinterpret_cast<T *>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
    }
    CombatBehaviorStack *pStack;
    unsigned uiIndex;
  };
  char *pBuffer;
  unsigned __int64 uiBufferSize;
  BSTSmallArrayHeapAllocator<0x100> kObjects;
};
class CombatBehaviorThread {
public:
  char aUnknown[0x128];
  CombatBehaviorStack::ObjectPtr kCurrentObject;
  char pad138[0x20];
  CombatBehaviorController *pController;
  bool GetAscendingUpdate() const throw();
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
  void Descend(unsigned auiIndex) throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
extern float fCombatMagicDualCastInterruptTime_uValue_str;
class CombatBehaviorContextMagic {
public:
  ActorMagicCaster* pad00;
  MagicItem *pSpell;
  bool CheckDualCastSpells() const throw();
};
template <class T> class CombatBehaviorContextBranch {};
class CombatBehaviorPrepareDualCast
    : public CombatBehaviorContextBranch<CombatBehaviorContextMagic> {
public:
  void Update();
};
// src: PC_PDB_2019 0x141160280
void CombatBehaviorPrepareDualCast::Update() {
  if (CombatBehaviorController_pCurrentThread->GetAscendingUpdate()) {
    CombatBehaviorController_pCurrentThread->Ascend();
  } else {
    CombatBehaviorContextMagic *context =
        CombatBehaviorController_pCurrentThread->kCurrentObject.GetObject<CombatBehaviorContextMagic>();
    if (!context->CheckDualCastSpells()) {
      CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
      thread->SetFailed(true);
      thread->Ascend();
    } else {
      CombatController *pController = GetCombatController();
      ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
      MagicCaster *caster = spattacker->GetMagicCaster(MagicSystem::RIGHT_HAND);
      if (caster->pCurrentSpell) {
        if (context->pSpell->GetCastingType() == MagicSystem::CONCENTRATION &&
            caster->eState == ::MagicCaster::FIND_TARGETS && !(fCombatMagicDualCastInterruptTime_uValue_str >= caster->fCastingTimer))
          caster->InterruptCast(false);
      } else if (spattacker->CanCast(MagicSystem::RIGHT_HAND)) {
        CombatBehaviorController_pCurrentThread->Descend(0);
      }
    }
  }
}
}   // namespace ns_CombatBehaviorPrepareDualCast_Update

// @f4 0x141160470  game/ai/combat/CombatBehaviorMagic.cpp:49
namespace ns_CombatBehaviorTreeMagic_Initialize {
// CombatBehaviorTreeMagic, virtual function slot 0: builds the magic casting behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& BSFixedString_operator_assign_2(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

namespace MagicSystem {
    enum CastingType {
        kConstantEffect,
        kFireAndForget,
        kConcentration
    };
}

class CombatInventoryItem;

class CombatBehaviorContextMagic {
public:
    float CalcCastMagicChance() const;
    float CalcDualCastMagicChance() const;
    MagicSystem::CastingType GetCastingType() const;
};

class CombatBehaviorEquipContext {
public:
    const NiPointer<CombatInventoryItem>& QEquippedItem() const;
};

bool RandomBoolChance(float chance);

class CombatBehaviorTreeNode_ctor_;
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode_ctor_* parent, CombatBehaviorTreeNode_ctor_* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_ctor_ {
public:
    CombatBehaviorTreeNode_ctor_() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_ctor_* parent;
    CombatBehaviorTreeNode_ctor_** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_ctor_ TreeNode;


class CombatBehaviorCastConcentrationSpell;
class CombatBehaviorCastImmediateSpell;
class CombatBehaviorPrepareDualCast;
class NextChildSelector;
class ValueChildSelector;
template <class S> class CombatBehaviorFallbackSelector;
template <class S> class CombatBehaviorChildSelector;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class T, class A>
class CombatBehaviorTreeNodeObject1 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject1(A a) : arg(a) {}
    virtual void Unk00();
    A arg;
};
template <class C, class E>
class CombatBehaviorTreeCreateContextNode1 : public TreeNode {
public:
    CombatBehaviorTreeCreateContextNode1(const E& e) : expr(e) {}
    virtual void Unk00();
    E expr;
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_CombatBehaviorTree_AddNode {
public:
    TreeBuilder_CombatBehaviorTree_AddNode(const char* name, TreeNode* node) throw();
    ~TreeBuilder_CombatBehaviorTree_AddNode() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_comma(const TreeBuilder_CombatBehaviorTree_AddNode& sibling) throw();
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_index(const TreeBuilder_CombatBehaviorTree_AddNode& children) throw();
    TreeNode* CombatBehaviorTree_TreeBuilder_GetNode() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_CombatBehaviorTree_AddNode TreeBuilder;
void CombatBehaviorTree_CreateTree(CombatBehaviorTree* tree, TreeNode* root) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class C, class E>
inline TreeNode* CreateContext1(const E& e) {
    return new CombatBehaviorTreeCreateContextNode1<C, E>(e);
}

class NodeHolder {
public:
    NodeHolder(TreeNode* n) : node(n) {}
    operator TreeNode*() const { return node; }
    TreeNode* node;
};

template <class T, class A>
inline NodeHolder CreateHeld1(A arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.BSFixedString_operator_assign_2(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateRandom(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "RandomNode - %s", name);
    node->name.BSFixedString_operator_assign_2(BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const> MagicFloatFunc;
typedef CombatBehaviorExpression<MagicFloatFunc> MagicFloat;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), MagicFloat> > MagicChance;
typedef CombatBehaviorMemberFunc<CombatBehaviorContextMagic, MagicSystem::CastingType (CombatBehaviorContextMagic::*)() const> CastingTypeFunc;
typedef CombatBehaviorExpression<CastingTypeFunc> CastingTypeValue;
typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> EquipItemFunc;
typedef CombatBehaviorExpression<EquipItemFunc> EquipItem;

inline MagicChance ChanceTest(float (CombatBehaviorContextMagic::*func)() const) {
    return CombatBehaviorFunc1<bool (*)(float), MagicFloat>(RandomBoolChance, MagicFloatFunc(func));
}

void CombatBehaviorTreeMagic_Initialize(CombatBehaviorTree* tree) {
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("Magic Context", CreateContext1<CombatBehaviorContextMagic, EquipItem>(EquipItemFunc(&CombatBehaviorEquipContext::QEquippedItem))).CombatBehaviorTree_TreeBuilder_operator_index(
            CreateValueNode<CombatBehaviorChildSelector<ValueChildSelector>, unsigned int, CastingTypeValue>("Casting Type Selector", CastingTypeFunc(&CombatBehaviorContextMagic::GetCastingType), CreateObject<CombatBehaviorChildSelector<ValueChildSelector> >()).CombatBehaviorTree_TreeBuilder_operator_index(
                CreateValueNode<CombatBehaviorRepeat, unsigned int, MagicSystem::CastingType>("Cast Immediate Repeat", MagicSystem::kFireAndForget, CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_operator_index(
                    TreeBuilder("Cast Immediate Spell Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector> >()).CombatBehaviorTree_TreeBuilder_operator_index(
                        CreateRandom<CombatBehaviorPrepareDualCast, MagicChance>("Prepare Dual Cast Immediate", ChanceTest(&CombatBehaviorContextMagic::CalcDualCastMagicChance), true, CreateObject<CombatBehaviorPrepareDualCast>()).CombatBehaviorTree_TreeBuilder_operator_index(
                            TreeBuilder("Dual Cast Immediate Spell", CreateHeld1<CombatBehaviorCastImmediateSpell, bool>(true)))
                        .CombatBehaviorTree_TreeBuilder_operator_comma(
                            CreateRandom<CombatBehaviorCastImmediateSpell, MagicChance>("Cast Immediate Spell", ChanceTest(&CombatBehaviorContextMagic::CalcCastMagicChance), true, CreateObject<CombatBehaviorCastImmediateSpell>()))
                        .CombatBehaviorTree_TreeBuilder_operator_comma(
                            TreeBuilder("Cast Immediate Spell Idle", CreateHeld1<CombatBehaviorIdle, float>(0.25f)))))
                .CombatBehaviorTree_TreeBuilder_operator_comma(
                    CreateValueNode<CombatBehaviorRepeat, unsigned int, MagicSystem::CastingType>("Cast Concentration Repeat", MagicSystem::kConcentration, CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_operator_index(
                        TreeBuilder("Cast Concentration Spell Selector", CreateObject<CombatBehaviorFallbackSelector<NextChildSelector> >()).CombatBehaviorTree_TreeBuilder_operator_index(
                            CreateRandom<CombatBehaviorPrepareDualCast, MagicChance>("Prepare Dual Cast Concentration", ChanceTest(&CombatBehaviorContextMagic::CalcDualCastMagicChance), true, CreateObject<CombatBehaviorPrepareDualCast>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                TreeBuilder("Dual Cast Concentration Spell", CreateHeld1<CombatBehaviorCastConcentrationSpell, bool>(true)))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateRandom<CombatBehaviorCastConcentrationSpell, MagicChance>("Cast Concentration Spell", ChanceTest(&CombatBehaviorContextMagic::CalcCastMagicChance), true, CreateObject<CombatBehaviorCastConcentrationSpell>()))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                TreeBuilder("Cast Concentration Spell Idle", CreateHeld1<CombatBehaviorIdle, float>(0.25f))))))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace ns_CombatBehaviorTreeMagic_Initialize

// @f4 0x1411618e0  game/ai/combat/CombatBehaviorTree.inl:56
namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorContextMagic {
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
// V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextMagic@@P81@EBAMXZ@@@@@@@@@@6B@ at
// CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextMagic, the vtable installed here).
extern const void* const CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextMagic;


// The chance: an expression that calls a const float member function of the magic context.
struct ChanceExpression
{
	float (CombatBehaviorContextMagic::*m_function)() const;  // 00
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
TreeNodeResult CombatBehaviorTree_AddRandomNode_CombatBehaviorContextMagic(const char* apName, const ChanceExpression* arChance, TreeBuilder* apNode)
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
		node->m_vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextMagic;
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
}   // namespace ns_CombatBehaviorTree_AddRandomNode_CombatBehaviorContextMagic

// @f4 0x1411620f0  game/ai/combat/CombatBehaviorTree.inl:109
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastConcentrationSpell_bool {
void CombatBehaviorTreeNode_ctor(void* node);

struct __declspec(novtable) CombatBehaviorTreeNode {
    virtual void Run() = 0;
    char data[0x20];
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
};

class CombatBehaviorCastConcentrationSpell;

template <class T, class P>
struct CombatBehaviorTreeNodeObject1 : CombatBehaviorTreeNode {
    P param;
    CombatBehaviorTreeNodeObject1(const P& p) : param(p) {}
    virtual void Run();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* guard);

CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorCastConcentrationSpell(const bool* arData1)
{
    typedef CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool> Node;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false);
    return mem ? new (mem) Node(*arData1) : 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorCastConcentrationSpell_bool

// @f4 0x1411635c0  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
// src: RTTI (class key)
class CombatBehaviorContextMagic;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorContextMagic...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic(); }
};


// The context CombatBehaviorContextMagic behaviors run in.  src: RTTI (name); layout src: reasoned (32 bytes)
class CombatMagicCaster;
class CombatProjectileAimController;
class CombatBehaviorContextMagic : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorContextMagic() : first(0), second(0) {}

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t unset[0x10];  // src: reasoned (not set by the constructor)
    CombatMagicCaster* first;  // src: reasoned (cleared by the constructor)
    CombatProjectileAimController* second;  // src: reasoned (cleared by the constructor)
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // Saves the thread's context and makes the newest stack object the context. The context starts; unless that
    // changed the thread's node, it updates once and the thread enters the first child.  src: modding community
    // (Buffout 4 PDB)
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
    {
        thread->stack.Push(thread->context);
        CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
        thread->context = newContext;
        void* node = thread->activeNode;
        Context* context = object.Get<Context>();
        context->Enter();
        if (node == thread->activeNode) {
            context->Update();
            if (thread->state != 1) {
                thread->CombatBehaviorThread_Descend_uint(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorContextMagic) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorContextMagic();
    EnterContext(thread, object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_Enter

// @f4 0x141164030  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_LoadGame {




class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatSharedObject : public CombatRefBase {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray* GetSingletonArray();
class CombatBehaviorContextMagic : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextMagic, CombatBehaviorContextBase> > {
public:
    uint64_t u00;
    uint64_t u08;
    uint64_t u10;
    uint64_t u18;
    __forceinline CombatBehaviorContextMagic() : u10(0), u18(0) {}
    void LoadGame(BGSLoadFormBuffer* apBuffer);
};


class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x141164030
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0x1d) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorContextMagic();
    reinterpret_cast<CombatBehaviorContextMagic*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apLoadGameBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextMagic_LoadGame
