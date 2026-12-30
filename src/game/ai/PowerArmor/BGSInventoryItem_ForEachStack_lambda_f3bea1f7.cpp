// BGSInventoryItem::ForEachStack for the power armor limb damage walk (PowerArmor.obj). // src: PDB 1.10.155
#include "f4_common.h"
#include "Actor.h"
#include "ActorValueOwner.h"
#include "BSPointerHandle.h"
#include "types/BGSAction.h"

class ActorValueInfo;
class BGSBodyPart;
class ExtraDataList;
class HitData;
class TBO_InstanceData;
class TESBoundObject;

// Constants and globals of the power armor damage model. // src: PDB 1.10.155
extern const float real_3f800000;             // 1.0f
extern const float real_3c23d70a;             // 0.01f
extern const float real_42c80000;             // 100.0f
extern const unsigned char BGSInventoryItem_CheckStackIDFunctor_vftable[];   // BGSInventoryItem::CheckStackIDFunctor vftable
extern const unsigned char BGSInventoryItem_SetHealthFunctor_vftable[];   // BGSInventoryItem::SetHealthFunctor vftable
extern const char str_UIPowerArmorPartStatusDestroyed[];            // "UIPowerArmorPartStatusDestroyed"
extern const char str_UIPowerArmorPartStatusRed[];            // "UIPowerArmorPartStatusRed"
extern float PowerArmor_fPowerArmorNPCArmorDamageMultiplier_uValue_str;                   // 2.0f: fPowerArmorNPCArmorDamageMultiplier
extern float PowerArmor_fPowerArmorPCArmorDamageMultiplier_uValue_str;                   // 1.0f: fPowerArmorPCArmorDamageMultiplier
extern float fPowerArmorCriticalDamagePercent_uValue_str;                   // 25.0f: fPowerArmorCriticalDamagePercent
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;          // TESObjectREFR::pPlayerRefr
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ActorEquipManager;        // ActorEquipManager::pinstanceS

// Item instance data; the reference count sits behind the vftable. // src: PDB 1.10.155
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();   // 0x00
    long refCount;                 // 0x08
};

// A form plus the instance data of one of its object modifications. // src: PDB 1.10.155
class BGSObjectInstance
{
public:
    TESBoundObject* pObject;          // 0x00
    TBO_InstanceData* pInstanceData;  // 0x08
};

// The body part of the limb that took the hit. // src: PDB 1.10.155
class BGSBodyPart
{
public:
    struct PartData
    {
        ActorValueInfo* pActorValue;    // 0x000
        char pad_0008[0xc];
        unsigned short usFlags;         // 0x014
    };

    char pad_0000[0x100];
    PartData Data;                      // 0x100
};

// The default object manager indexes its object array to reach named forms. // src: PDB 1.10.155
class BGSDefaultObjectManager
{
public:
    char pad_0000[0x4d8];
    BGSAction* pStaggerExtraLarge;   // 0x4d8: pObjectArray[151]
};

// One inventory stack of the item. // src: PDB 1.10.155
class BGSInventoryItem
{
public:
    class StackDataCompareFunctor
    {
    public:
        void* vftable;   // 0x00
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) { vftable = (void*)BGSInventoryItem_CheckStackIDFunctor_vftable; }
        unsigned int uiTargetIndex;   // 0x08
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor(bool abShouldSplitStacks, bool abTransferEquippedToSplitStack)
            : bShouldSplitStacks(abShouldSplitStacks), bTransferEquippedToSplitStack(abTransferEquippedToSplitStack)
        {
        }
        void* vftable;                         // 0x00
        bool bShouldSplitStacks;               // 0x08
        bool bTransferEquippedToSplitStack;    // 0x09
    };

    class SetHealthFunctor : public StackDataWriteFunctor
    {
    public:
        SetHealthFunctor(float afHealth) : StackDataWriteFunctor(true, true)
        {
            vftable = (void*)BGSInventoryItem_SetHealthFunctor_vftable;
            fHealth = afHealth;
        }
        float fHealth;   // 0x10
    };

    class Stack
    {
    public:
        void* vftable;             // 0x00
        unsigned int uiRefCount;   // 0x08
        Stack* pNextStack;         // 0x10
        ExtraDataList* pExtra;     // 0x18
        unsigned int uiCount;      // 0x20
        unsigned short usFlags;    // 0x24
    };

    TESBoundObject* pObject;   // 0x00
    Stack* pStackData;         // 0x08
};

// Reference-counting smart pointer. // src: PDB 1.10.155
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
        m_pObject = arOther.m_pObject;
    }
    NiPointer(NiPointer&& arOther) : m_pObject(arOther.m_pObject) { arOther.m_pObject = nullptr; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// The captures of the power armor limb damage lambda. // src: PDB 1.10.155
class DamageExternalLimbFunctor
{
public:
    Actor* arHitActor;                 // 0x00
    HitData* arHitData;                // 0x08
    TESBoundObject** parmorObj;        // 0x10
    unsigned int* uistackcount;        // 0x18
    BGSBodyPart* arExternalBodyPart;   // 0x20
};

// IsDead is Actor virtual slot 0x600/8. // src: reasoned
struct ActorVtbl
{
    char pad_0000[0x600];
    bool (*IsDead)(Actor* apSelf, bool abIncludeDead);
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const void* apHandle, NiPointer<TESObjectREFR>& arOut);   // BSPointerHandleManagerInterface::GetSmartPointer
void TESObjectREFR_Events_SendLimbCrippleEvent(ActorValueInfo* apActorValue, bool abCrippled, NiPointer<TESObjectREFR> ahActor, bool abSubsegment);

// Looks up the reference a handle names; a failed lookup leaves it empty.
inline NiPointer<TESObjectREFR> GetHandleRef(const void* apHandle)
{
    NiPointer<TESObjectREFR> spRef;
    if (BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(apHandle, spRef))
        return spRef;
    return spRef;
}

extern "C"
{
    BGSDefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void);                                 // BGSDefaultObjectManager::QInstance
    void* ExtraDataList_GetInstanceData(ExtraDataList* apExtra);                                  // ExtraDataList::GetInstanceData
    bool ExtraDataList_IsBroken(ExtraDataList* apExtra);                                   // ExtraDataList::IsBroken
    float ExtraDataList_GetHealth(ExtraDataList* apExtra, TESBoundObject* apObject);        // ExtraDataList::GetHealth
    unsigned int TESHealthForm_GetFormHealth(const TESBoundObject* apObject, const void* apData); // TESHealthForm::GetFormHealth
    void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* apInstance, TESBoundObject* apObject, TBO_InstanceData* apData);
    void TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(Actor* apActor, TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor* apCompare,
                       BGSInventoryItem::StackDataWriteFunctor* apWrite, bool (*apFilter)(TESBoundObject*, TESBoundObject*), bool abSplit);
    void* TESObjectREFR_GetHandle(TESObjectREFR* apRefr, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apResult);
    float CalculateLimbArmorDamage(Actor* apActor, HitData* apHitData, TESBoundObject* apArmor, const void* apData);
    bool CompareObjects(TESBoundObject* apObject, TESBoundObject* apOther);        // CompareObjects
    bool Actor_CanMove(Actor* apActor);                                           // Actor::CanMove
    void Actor_Stagger(Actor* apActor, int aeStagger, BGSAction* apAction, HitData* apHitData);   // Actor::Stagger
    void Actor_OnCrippleLimb(Actor* apActor, BGSBodyPart* apBodyPart);                  // Actor::OnCrippleLimb
    void ActorEquipManager_UnequipObject(unsigned __int64 auiManager, Actor* apActor, BGSObjectInstance* apInstance, unsigned int auiSlot,
                       void* apA5, unsigned int auiStackID, bool abA7, bool abA8, bool abA9, bool abA10, void* apA11);
    void UIUtils_PlayMenuSound_char(const char* apSoundName);                                  // UIUtils::PlayMenuSound
}

unsigned int BGSInventoryItem_ForEachStack_lambda_f3bea1f7(BGSInventoryItem* apItem, const DamageExternalLimbFunctor* arFunctor)
{
    const float fOne = real_3f800000;                // 1.0f
    const float fFractionOfPercent = real_3c23d70a;  // 0.01f
    const float fPercent = real_42c80000;            // 100.0f
    BGSInventoryItem::Stack* pStack = apItem->pStackData;
    BGSObjectInstance arObject;
    unsigned int uiResult = 1;

    do
    {
        if (pStack == nullptr)
            break;

        uiResult = 1;
        if ((pStack->usFlags & 7) != 0)
        {
            float fDamage = CalculateLimbArmorDamage(arFunctor->arHitActor, arFunctor->arHitData, *arFunctor->parmorObj,
                                          ExtraDataList_GetInstanceData(pStack->pExtra));
            float fMultiplier;
            if (arFunctor->arHitActor == TESObjectREFR_pPlayerRefr)
                fMultiplier = PowerArmor_fPowerArmorPCArmorDamageMultiplier_uValue_str;
            else
                fMultiplier = PowerArmor_fPowerArmorNPCArmorDamageMultiplier_uValue_str;
            fDamage = fDamage * fMultiplier;

            unsigned int uiMaxHealth = TESHealthForm_GetFormHealth(*arFunctor->parmorObj, ExtraDataList_GetInstanceData(pStack->pExtra));
            float fHealth = ExtraDataList_GetHealth(pStack->pExtra, *arFunctor->parmorObj);
            if (!(fHealth >= fDamage))
                fDamage = fHealth;

            float fHealthPercent = fOne / (float)uiMaxHealth;
            float fNewHealth = (float)(unsigned int)(fHealth - fDamage) * fHealthPercent;

            BGSInventoryItem::CheckStackIDFunctor arCompareFunc(*arFunctor->uistackcount);
            BGSInventoryItem::SetHealthFunctor arWriteFunc(fNewHealth);

            TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(arFunctor->arHitActor, *arFunctor->parmorObj, &arCompareFunc, &arWriteFunc,
                          CompareObjects, true);

            if (ExtraDataList_IsBroken(pStack->pExtra))
            {
                BGSObjectInstance_ctor_TESForm(&arObject, *arFunctor->parmorObj, nullptr);
                ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, arFunctor->arHitActor, &arObject, 1u, nullptr,
                              *arFunctor->uistackcount, false, true, false, false, nullptr);
                TBO_InstanceData* pInstanceData = arObject.pInstanceData;
                if (pInstanceData != nullptr && _InterlockedDecrement(&pInstanceData->refCount) == 0)
                {
                    delete pInstanceData;
                }

                if (!(*reinterpret_cast<ActorVtbl**>(arFunctor->arHitActor))->IsDead(arFunctor->arHitActor, false))
                {
                    if (Actor_CanMove(arFunctor->arHitActor))
                    {
                        BGSDefaultObjectManager* pDefaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
                        Actor_Stagger(arFunctor->arHitActor, 4, pDefaults->pStaggerExtraLarge, arFunctor->arHitData);
                    }

                    if ((arFunctor->arExternalBodyPart->Data.usFlags & 0x20) != 0)
                        Actor_OnCrippleLimb(arFunctor->arHitActor, arFunctor->arExternalBodyPart);

                    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
                    void* apHandle = TESObjectREFR_GetHandle(arFunctor->arHitActor, &handle);
                    const NiPointer<TESObjectREFR>& rspActor = GetHandleRef(apHandle);
                    TESObjectREFR_Events_SendLimbCrippleEvent(arFunctor->arExternalBodyPart->Data.pActorValue, true, rspActor, false);
                }

                if (arFunctor->arHitActor == TESObjectREFR_pPlayerRefr)
                    UIUtils_PlayMenuSound_char(str_UIPowerArmorPartStatusDestroyed);
            }
            else if (arFunctor->arHitActor == TESObjectREFR_pPlayerRefr
                     && fHealthPercent * fHealth > fPowerArmorCriticalDamagePercent_uValue_str * fFractionOfPercent
                     && fNewHealth < fPowerArmorCriticalDamagePercent_uValue_str * fFractionOfPercent)
            {
                UIUtils_PlayMenuSound_char(str_UIPowerArmorPartStatusRed);
            }

            if (arFunctor->arExternalBodyPart->Data.pActorValue != nullptr)
                arFunctor->arHitActor->SetActorValue(*arFunctor->arExternalBodyPart->Data.pActorValue,
                                                     fNewHealth * fPercent);
            uiResult = 0;
        }
        else
        {
            ++*arFunctor->uistackcount;
        }

        pStack = pStack->pNextStack;
    } while (uiResult == 1);

    return uiResult;
}
