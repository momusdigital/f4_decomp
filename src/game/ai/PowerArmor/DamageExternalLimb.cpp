#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "ACTOR_VALUE_MODIFIER.h"
#include <intrin.h>
#include "shared/TESObjectWEAP.h"
#include "shared/HandleManager.h"

class TESRace;
class BGSBodyPart;
class ActorValueInfo;
class BGSBodyPartData;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
        m_pObject = arOther.m_pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long iRefCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pInstanceData = spInstanceData;
        if (pInstanceData && _InterlockedDecrement(&pInstanceData->iRefCount) == 0)
            delete pInstanceData;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class Actor : public TESObjectREFR
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    void OnCrippleLimb(BGSBodyPart* apBodyPart);
    void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afDelta, Actor* apAttacker);

    uint8_t unk110[0x418 - 0x110];
    TESRace* pRace;
};

class ActorValueInfo
{
public:
    uint8_t unk000[0x170];
    int eType;
};

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
};
}

class BGSBodyPart
{
public:
    uint8_t unk000[0x100];
    ActorValueInfo* pActorValue;
    uint8_t unk108[0x115 - 0x108];
    uint8_t cType;
};

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESRace
{
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class HitData
{
public:
    uint8_t unk00[0x40];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;
    uint8_t unk44[0x58 - 0x44];
    BGSObjectInstance weapon;
    uint8_t unk68[0x9c - 0x68];
    float fTargetedLimbDamage;
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle> class BSPointerHandleManager
{
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// Points the smart pointer at the handle's object, or clears it.  src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
{
    const unsigned int iBits = arHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        arSmartPointer = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != iIndex)
            arSmartPointer = 0;
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer.m_pObject != 0;
}

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kModTargetDamage = 0x73
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace TESObjectREFR_Events
{
void SendLimbCrippleEvent(const ActorValueInfo& arInfo, bool abCrippled, NiPointer<TESObjectREFR> aspRef, bool abFromSave);
}

extern TESForm* pDefaultUnarmedWeapon;   // the default unarmed weapon form

namespace
{
struct DamageEquippedLimbClosure
{
    BGSBodyPart** ppHumanBodyPart;
    Actor* pHitActor;
    const HitData* pHitData;
    BGSBodyPart* pExternalBodyPart;
};
}

BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* TESObjectREFR_GetHandle(TESObjectREFR* apRef, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apResult);   // TESObjectREFR::GetHandle
void TESObjectREFR_ForEachEquippedItem_lambda_e1854635(TESObjectREFR* apRef, const DamageEquippedLimbClosure* apFunctor);   // TESObjectREFR::ForEachEquippedItem<lambda>

namespace
{
// src: PC_PDB_2019 0x1409d07b0
void DamageExternalLimb(Actor& arHitActor, const HitData& arHitData, BGSBodyPart& arExternalBodyPart)
{
    float flimbDamage;
    BGSBodyPartData* pbodyPartData = arHitActor.pRace->GetBodyPartData();
    BGSBodyPart* phumanBodyPart = pbodyPartData ? pbodyPartData->GetBodyPart(static_cast<BGSBodyPartDefs::LIMB_ENUM>(arExternalBodyPart.cType)) : 0;
    if (phumanBodyPart && phumanBodyPart->pActorValue)
    {
        DamageEquippedLimbClosure kFunctor = { &phumanBodyPart, &arHitActor, &arHitData, &arExternalBodyPart };
        TESObjectREFR_ForEachEquippedItem_lambda_e1854635(&arHitActor, &kFunctor);
        return;
    }

    ActorValueInfo* pActorValue = arExternalBodyPart.pActorValue;
    if (pActorValue && pActorValue->eType == 5)
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > haggressor = arHitData.hAggressor;
        flimbDamage = arHitData.fTargetedLimbDamage;
        const BGSObjectInstance& rweapon = arHitData.weapon;
        NiPointer<Actor> spaggressor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(haggressor, spaggressor);
        Actor* paggressor = spaggressor;
        BGSObjectInstance aggressorInstance(paggressor, 0);
        BGSObjectInstance unarmedInstance(paggressor ? paggressor->GetUnarmedWeapon() : BGSObjectInstanceT<TESObjectWEAP>(pDefaultUnarmedWeapon, 0));
        TESForm* pweaponObject = rweapon.pObject;
        if (spaggressor)
        {
            BGSObjectInstance targetInstance(&arHitActor, 0);
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModTargetDamage, spaggressor, &targetInstance,
                                            pweaponObject ? &rweapon : &unarmedInstance, &flimbDamage);
        }
        float fcurrent = arHitActor.GetActorValue(*pActorValue);
        if (fcurrent > 0.0f && !(fcurrent - flimbDamage > 0.0f))
        {
            arHitActor.OnCrippleLimb(&arExternalBodyPart);
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hhitActor;
            const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rhitActor = *TESObjectREFR_GetHandle(&arHitActor, &hhitActor);
            NiPointer<TESObjectREFR> sphitActor;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rhitActor, sphitActor);
            TESObjectREFR_Events::SendLimbCrippleEvent(*pActorValue, true, sphitActor, false);
        }
        arHitActor.ModActorValue(AVM_DAMAGE, *pActorValue, -flimbDamage, spaggressor);
    }
}
}
