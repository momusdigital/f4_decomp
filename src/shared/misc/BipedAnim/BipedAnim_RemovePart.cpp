#include "f4_common.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "NiExtraData.h"
#include "shared/TESModel.h"
#include "shared/ProcessLists.h"
#include "types/BGSRetargetOnDeleteExtraData.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BGSObjectInstanceExtra.h"

class TESObjectREFR;
template <>
class BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : BSUntypedPointerHandle<21, 5>(arOther) {}
};

#include "Actor.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


template <class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer(T* apObj = 0) : m_pObject(apObj) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    void Clear()
    {
        T* pOld = m_pObject;
        if (pOld)
        {
            m_pObject = 0;
            pOld->DecRefCount();
        }
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObj)
    {
        if (_InterlockedDecrement((long*)&apObj->uiRefCount) == 0)
            delete apObj;
    }
};

template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
    BSTSmartPointer(T* apObj = 0) : pPtr(apObj) {}
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    void Clear()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            RefCount<T>::Release(pOld);
        }
    }
    void ReleaseLocal()
    {
        T* pOld = pPtr;
        if (pOld)
            RefCount<T>::Release(pOld);
    }
};

extern void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_lock(void*);
extern void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_unlock(void*);
extern TESObjectREFR* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_lookup(unsigned int);

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(ObjectRefHandle& arHandle, NiPointer<T>& arOut)
    {
        unsigned int bits = arHandle.iBits;
        if (bits == 0)
        {
            T* pOld = arOut.m_pObject;
            if (pOld)
            {
                arOut.m_pObject = 0;
                pOld->DecRefCount();
            }
            return false;
        }
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_lock(&arHandle);
        T* pFound = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_lookup(bits);
        if (pFound)
        {
            pFound->IncRefCount();
            T* pOld = arOut.m_pObject;
            arOut.m_pObject = pFound;
            if (pOld)
                pOld->DecRefCount();
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_unlock(&arHandle);
            return true;
        }
        T* pOld = arOut.m_pObject;
        if (pOld)
        {
            arOut.m_pObject = 0;
            pOld->DecRefCount();
        }
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_unlock(&arHandle);
        return false;
    }
};

class NiTimeController;
class NiNode;
class BSFadeNode;

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;

    NiExtraData* GetExtraData(const BSFixedString& arName) const;
    bool RemoveExtraData(const BSFixedString& arName);
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    uint64_t unk30[27];
    uint64_t m_uFlags;
    bool IsFadeFlagSet() const { return (static_cast<uint8_t>(m_uFlags >> 14) & 1) != 0; }
};

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();
    T* m_pBase;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
    uint16_t m_usPad;
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk110[2];
    NiTArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t GetArrayCount() const { return m_kChildren.m_usESize; }
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObj);
};


class ExtraDataList
{
public:
    void RemoveCulledBonesForParent(const BSFixedString& arParentName);
};


class WeaponAnimationGraphManagerHolder
{
public:
    virtual ~WeaponAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arOut);
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void PreUpdateAnimationGraphManager();
    virtual void PostUpdateAnimationGraphManager();
    virtual void PreLoadAnimationGraphManager();
    virtual void PostLoadAnimationGraphManager();
    virtual void SetManagerAsDependent();
    virtual void RemoveFromParent(IAnimationGraphManagerHolder* apParent);
    uint64_t unk08;
    unsigned int uiRefCount;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int uiRefCount;
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
    BGSObjectInstance(TESForm* apForm, TBO_InstanceData* apData);
    BGSObjectInstance& operator=(const BGSObjectInstance& arRhs);
};


class TESObjectARMA;
class BGSTextureSet;

class ModelReferenceEffect : public NiRefObject
{
};

namespace BSModelDB
{
    struct HandleListHead
    {
        void* pHead;
        void Clear();
    };
}

struct BIPOBJECT
{
    BGSObjectInstance Parent;
    BGSObjectInstanceExtra* pModExtra;
    TESObjectARMA* pArmorAddon;
    TESModel* pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    BSModelDB::HandleListHead HandleList;
    BSTSmartPointer<WeaponAnimationGraphManagerHolder, BSTSmartPointerIntrusiveRefCount> spObjectGraphManager;
    NiPointer<ModelReferenceEffect> spHitEffect;
    bool bSkinned;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    NiNode* pRoot;
    BIPOBJECT object[44];
    BIPOBJECT bufferedObjects[44];
    ObjectRefHandle hActorRef;

    void RemovePart(BIPOBJECT* apObj, bool abQueue3DTasks);
    static void RunBiped3DDetach(ObjectRefHandle ahRef, NiAVObject* apObject, bool abRetarget);
};

enum WEAPON_TYPE
{
    WEAPON_TYPE_NONE = 0
};

class TESObjectWEAP : public TESForm
{
public:
    uint8_t unk20[0x2af];
    int8_t eWeaponType;
};

template <int N> struct ActorVTagA {};
template <int N> struct ActorVTagB {};

template <int N> struct ActorVPadA : public ActorVPadA<N - 1>
{
    virtual void padA(ActorVTagA<N>*);
};
template <> struct ActorVPadA<0> : public Actor
{
    virtual void padA(ActorVTagA<0>*);
};

template <int N> struct ActorVPadB : public ActorVPadB<N - 1>
{
    virtual void padB(ActorVTagB<N>*);
};
template <> struct ActorVPadB<0> : public ActorVPadA<79>
{
    virtual void padB(ActorVTagB<0>*);
};

class ActorWithVTable : public ActorVPadB<79>
{
public:
    virtual bool TestActorFlag(int aiFlag) const;
};

class TaskQueueInterface
{
public:
    void QueueBiped3DDetach(ObjectRefHandle ahRef, NiAVObject* __restrict apObject, bool abRetarget);
};

class BGSDismembermentManager
{
public:
    void AddFinalizeDismembermentObject(ObjectRefHandle ahRef, NiAVObject* apObject, bool abRetarget, bool abExtra);
};


class BSTempEffectWeaponBlood
{
public:
    static void ClearEffectForWeapon(NiAVObject* apObject);
};

namespace WeaponUtils
{
    const BSFixedString& GetWeaponBoneName(WEAPON_TYPE aeType);
}

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abFirst, bool abSecond);
};

namespace BGSMod
{
    void DetachParentsAddedByNode(NiPointer<NiAVObject>& arNode, NiNode& arRoot);
}

struct DetachInnerLambda
{
    BSFadeNode** pRootFade;
    BipedAnim* pBiped;
    bool* pRetarget3D;
};

struct DetachMidLambda
{
    bool* pDetached;
    DetachInnerLambda* pInner;
};

struct DetachOuterLambda
{
    DetachMidLambda* pMid;
};

extern BSFixedString BGSRetargetOnDeleteExtraData_RetargetExtraName;
extern BSFixedString BSClothExtraData_ExtraDataStr;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern BGSDismembermentManager* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

extern bool TESObjectREFR_RemoveMasterParticleAddonNodes(NiNode* apNode);
extern TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apObj);
extern int TESObjectREFR_GetShieldObject(TESObjectREFR* apRef);
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_a72887d3(BGSObjectInstanceExtra* apModExtra, DetachOuterLambda* apFunc);
extern void DeferredDeleter_Add_BSAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>* apObj);
extern void AIProcess_RefreshClothExtraDataCache(AIProcess* apProcess, const Actor& arActor);
extern void ProcessLists_RemoveTempEffect(ProcessLists* apLists, ModelReferenceEffect* apEffect);

// src: PC_PDB_2019 0x1401bdf50
static inline NiNode* GetParentNode(const NiAVObject* apObject)
{
    return apObject->m_pkParent;
}

void BipedAnim::RemovePart(BIPOBJECT* apObj, bool abQueue3DTasks)
{
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hActorRef, spactorRef);

    if (apObj)
    {
        if (apObj->spPartClone.m_pObject)
        {
            TESObjectREFR_RemoveMasterParticleAddonNodes(apObj->spPartClone->IsNode());
            BSTempEffectWeaponBlood::ClearEffectForWeapon(apObj->spPartClone);

            bool bretarget3D = false;
            NiExtraData* pExtra = apObj->spPartClone->GetExtraData(BGSRetargetOnDeleteExtraData_RetargetExtraName);
            if (spactorRef.m_pObject && pExtra)
            {
                static_cast<BGSRetargetOnDeleteExtraData*>(static_cast<void*>(pExtra))->SkipRetarget();
                apObj->spPartClone->RemoveExtraData(BGSRetargetOnDeleteExtraData_RetargetExtraName);
                bretarget3D = true;
            }

            bool bHasCloth = apObj->spPartClone->GetExtraData(BSClothExtraData_ExtraDataStr) != 0;
            Actor* pActor = spactorRef.m_pObject
                ? (spactorRef.m_pObject->cFormType == 0x41 ? static_cast<Actor*>(spactorRef.m_pObject) : 0)
                : 0;

            NiNode* pParent = apObj->spPartClone.m_pObject ? GetParentNode(apObj->spPartClone.m_pObject) : 0;

            bool bIsWeaponParent = false;
            if (pParent)
            {
                if (apObj->Parent.pObject
                    && apObj->Parent.pObject->cFormType == 0x2b
                    && !(pParent->IsFadeFlagSet() && pParent->IsFadeNode())
                    && static_cast<TESObjectWEAP*>(apObj->Parent.pObject)->eWeaponType != 8
                    && TESObjectREFR_FindReferenceFor3D(pParent) == spactorRef.m_pObject)
                {
                    bIsWeaponParent = true;
                }
            }
            if (bIsWeaponParent)
            {
                NiAVObject* pFound = BSUtilities::GetObjectByName(
                    pRoot,
                    WeaponUtils::GetWeaponBoneName(static_cast<WEAPON_TYPE>(static_cast<TESObjectWEAP*>(apObj->Parent.pObject)->eWeaponType)),
                    true,
                    true);

                for (uint32_t i = 0; pParent && i < pParent->GetArrayCount(); ++i)
                {
                    NiAVObject* pChild = pParent->m_kChildren.m_pBase[i].m_pObject;
                    if (pChild)
                    {
                        if (!abQueue3DTasks)
                            RunBiped3DDetach(hActorRef, pChild, bretarget3D);
                        else
                            TaskQueueInterface_pInstance->QueueBiped3DDetach(hActorRef, pChild, bretarget3D);
                    }
                }

                if (spactorRef.m_pObject)
                {
                    int iPipboySlot = TESObjectREFR_GetShieldObject(spactorRef.m_pObject);
                    if (pFound && pParent != pFound && iPipboySlot != -1 && apObj != &object[iPipboySlot])
                    {
                        pParent = pFound->IsNode();
                        for (uint32_t i = 0; i < pParent->m_kChildren.m_usESize; ++i)
                        {
                            NiAVObject* pChild = pParent->m_kChildren.m_pBase[i].m_pObject;
                            if (pChild)
                            {
                                if (!abQueue3DTasks)
                                    RunBiped3DDetach(hActorRef, pChild, bretarget3D);
                                else
                                    TaskQueueInterface_pInstance->QueueBiped3DDetach(hActorRef, pChild, bretarget3D);
                            }
                        }
                    }
                }
            }
            else
            {
                if (pActor && static_cast<ActorWithVTable*>(pActor)->TestActorFlag(0x800))
                {
                    BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager->AddFinalizeDismembermentObject(hActorRef, apObj->spPartClone, bretarget3D, true);
                }
                else
                {
                    if (!abQueue3DTasks)
                        RunBiped3DDetach(hActorRef, apObj->spPartClone, bretarget3D);
                    else
                        TaskQueueInterface_pInstance->QueueBiped3DDetach(hActorRef, apObj->spPartClone, bretarget3D);
                }
            }

            if (spactorRef.m_pObject && pRoot && apObj->pModExtra)
            {
                BSFadeNode* prootfade = BSFadeNode::FindParentFadeNode(pRoot);
                BGSMod::DetachParentsAddedByNode(apObj->spPartClone, *pRoot);

                DetachInnerLambda inner = { &prootfade, this, &bretarget3D };
                bool bDetached = false;
                DetachMidLambda mid = { &bDetached, &inner };
                DetachOuterLambda outer = { &mid };
                BGSObjectInstanceExtra_ForEachModIndexData_lambda_a72887d3(apObj->pModExtra, &outer);
            }

            if (apObj->spObjectGraphManager.pPtr && spactorRef.m_pObject)
            {
                apObj->spObjectGraphManager->RemoveFromParent(spactorRef.m_pObject);
                BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spdeleting;
                if (apObj->spObjectGraphManager->GetAnimationGraphManagerImpl(spdeleting))
                    DeferredDeleter_Add_BSAnimationGraphManager(&spdeleting);
                if (BSAnimationGraphManager* pDel = spdeleting.pPtr)
                    BSTSmartPointerIntrusiveRefCount<BSAnimationGraphManager>::Release(pDel);
            }

            if (spactorRef.m_pObject && pParent)
                spactorRef.m_pObject->spExtraList.pPtr->RemoveCulledBonesForParent(pParent->m_kName);

            apObj->spPartClone.Clear();
            apObj->spObjectGraphManager.Clear();

            if (bHasCloth && pActor && pActor->pCurrentProcess && pRoot)
                AIProcess_RefreshClothExtraDataCache(pActor->pCurrentProcess, *pActor);
        }

        if (apObj->spHitEffect.m_pObject)
            ProcessLists_RemoveTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, apObj->spHitEffect.m_pObject);

        BGSObjectInstance emptyInstance(0, 0);
        apObj->Parent = emptyInstance;
        if (TBO_InstanceData* pInst = emptyInstance.spInstanceData.pPtr)
            BSTSmartPointerIntrusiveRefCount<TBO_InstanceData>::Release(pInst);

        apObj->pArmorAddon = 0;
        if (apObj->pModExtra)
        {
            delete apObj->pModExtra;
            apObj->pModExtra = 0;
        }
        apObj->pPart = 0;
        apObj->spHitEffect.Clear();
        apObj->HandleList.Clear();
    }

    if (spactorRef.m_pObject)
        spactorRef.m_pObject->DecRefCount();
}
