#include "f4_common.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "shared/HandleManager.h"

class BGSEquipSlot;
class TESRace;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

    operator T*() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut); // Q14: models interprocedural knowledge that the out-param address does not escape
};

extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject)
    {
        hObject.iBits = (apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject).iBits;
    }

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) : spObject()
    {
        if (arProxy.hObject.iBits)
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

class BGSAttackData
{
public:
    BGSEquipSlot* QRequiredEquipSlot() const { return pRequiredEquipSlot; }

    unsigned char unk00[0x50];
    BGSEquipSlot* pWeaponEquipSlot;
    BGSEquipSlot* pRequiredEquipSlot;
};

class CombatAttackData
{
public:
    BGSAttackData* pAttackData;
    NiPoint3 AttackVector;
    NiPoint3 AttackTranslation;
    float fAttackDistance;
    float fAttackTime;
    AITimer RecoveryTimer;
};

namespace
{
    bool CheckEquipSlotCrippled(Actor* apActor, const BGSEquipSlot* apSlot);
}

class TESRace
{
public:
    bool QCanUseCrippledLimbs() const { return (uiFlags2 >> 19) & 1; }

    unsigned char unk000[0x1d8];
    unsigned int uiFlags2;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker.getPtr(), hAttacker); }

    unsigned char unk000[0x68];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    unsigned char unk06c[0x10c];
    NiPointer<Actor> spCachedAttacker;
};

class CombatBehaviorController
{
public:
    unsigned char unk00[0x68];
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    unsigned char unk000[0x158];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMelee
{
public:
    bool CheckLimbCrippled(const CombatAttackData& arAttackData) const;

    unsigned char unk00[0x70];
};

// src: PC_PDB_2019 0x141165d70
bool CombatBehaviorContextMelee::CheckLimbCrippled(const CombatAttackData& arAttackData) const
{
    const CombatHandlePtr<Actor> spattacker = CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker();
    if (const BGSEquipSlot* pRequiredEquipSlot = !spattacker->pRace->QCanUseCrippledLimbs() ? arAttackData.pAttackData->QRequiredEquipSlot() : 0)
        return CheckEquipSlotCrippled(spattacker, pRequiredEquipSlot);
    return false;
}
