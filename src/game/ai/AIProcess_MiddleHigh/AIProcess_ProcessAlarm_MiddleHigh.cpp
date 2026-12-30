#include "f4_common.h"
#include "AIProcess.h"
#include "Actor.h"
#include "NiPointer_NiTexture.h"
#include "Setting.h"
#include "shared/HandleManager.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

// src: PDB 1.10.155
namespace PackageNS
{
    enum CRIME_TYPE
    {
        CRIME_TYPE_TRESPASS = 2
    };
}

// src: PDB 1.10.155
class Crime
{
public:
    unsigned int iRefCount;
    PackageNS::CRIME_TYPE ecrime;
    ReferenceHandle hCrimetarget;
    ReferenceHandle hCriminal;
    bool breported;
};

// src: PC_PDB_2019 0x14072a210
class PackageTarget
{
public:
private:
    ReferenceHandle GetTargReference() const;

    friend void AIProcess_ProcessAlarm_MiddleHigh(AIProcess*, Actor*);
};

// src: PDB 1.10.155
class TESPackage : public TESForm
{
public:
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    PackageTarget* pPackTarg;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
    __int64 : 64;
};

// src: PDB 1.10.155
class AlarmPackage : public TESPackage
{
public:
    BSSimpleList<Crime*> Crimes;
};

// src: PDB 1.10.155
template <>
class NiPointer<TESObjectREFR>
{
public:
    TESObjectREFR* getPtr() const { return m_pObject; }
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->BSHandleRefObject::DecRefCount();
    }
    operator TESObjectREFR*() const { return m_pObject; }

    NiPointer& operator=(TESObjectREFR* object)
    {
        if (m_pObject != object)
        {
            TESObjectREFR* oldObject = m_pObject;
            if (object)
                object->BSHandleRefObject::IncRefCount();
            m_pObject = object;
            if (oldObject)
                oldObject->BSHandleRefObject::DecRefCount();
        }
        return *this;
    }

private:
    TESObjectREFR* m_pObject;
};


// src: PDB 1.10.155
template <class UntypedHandle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        unsigned int iHandleEntryBits;
        BSHandleRefObject* spPointer;
    };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const ReferenceHandle& handle, NiPointer<T>& result) throw() // Q14: Handle resolution does not unwind.
    {
        if (handle.iBits)
        {
            const unsigned int index = handle.iBits & 0x1fffff;
            const unsigned int age = handle.iBits & 0x3e00000;
            const auto& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            result = static_cast<T*>(entry.spPointer);
            if (!(entry.iHandleEntryBits & 0x4000000) ||
                (entry.iHandleEntryBits & 0x3e00000) != age ||
                (result.getPtr()->m_uiRefCount >> 11) != index)
                result = nullptr;
        }
        else
        {
            result = nullptr;
        }

        return result.getPtr() != nullptr;
    }
};

// src: PDB 1.10.155
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const ReferenceHandle& handle)
    {
        Manager::GetSmartPointer(handle, *this);
    }
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    ReferenceSmartPointer;

// src: PC_PDB_2019 0x1401125e0
class TESDataHandler
{
public:
    void EnumReferencesCloseToPoint(TESObjectCELL* cell, const NiPoint3& center, float radius,
                                    const NiPoint3& otherCenter, float otherRadius,
                                    bool (*callback)(TESObjectREFR*, __int64), __int64 arg) throw(); // Q14: Door enumeration does not unwind.
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern SettingT<GameSettingCollection> iCrimeAlarmRecDistance; // src: STRING "iCrimeAlarmRecDistance"
namespace
{
    bool FindDoorsToSendYellAlarm(TESObjectREFR*, __int64); // src: PC_PDB_2019 0x140e876b0
}
bool Actor_GetShouldAttackActor(Actor*, Actor*, char) throw(); // Q14: The attack query does not unwind.
void AIProcess_AddToProcedureIndexRunning(AIProcess*, Actor*, int);
bool AIProcess_EnterCombat(AIProcess*, Actor*, Actor*, Actor*);

// src: PC_PDB_2019 0x14072a210
extern "C" ReferenceHandle* PackageTarget_GetTargReference(const PackageTarget* target, ReferenceHandle* result);

// Reads one flag from the actor's bounded flag-storage field.
template <size_t Size>
inline unsigned char ReadActorFlagBits(const unsigned char (&flags)[Size], unsigned int bit)
{
    if (bit >= sizeof(flags) * 8)
        return 0;
    unsigned int word;
    memcpy(&word, flags, sizeof(word));
    return static_cast<unsigned char>(word >> bit);
}
inline TESObjectREFR* GetAlarmTarget(const PackageTarget* target)
{
    ReferenceHandle handle;
    return ReferenceSmartPointer(*PackageTarget_GetTargReference(target, &handle));
}
// AIProcess::ProcessAlarm_MiddleHigh
// src: PC_PDB_2019 0x140e815b0
void AIProcess_ProcessAlarm_MiddleHigh(AIProcess* process, Actor* apActor)
{
    AlarmPackage* package = static_cast<AlarmPackage*>(process->CurrentPackage.pPackage);
    TESObjectREFR* target = GetAlarmTarget(package->pPackTarg);
    bool shouldAttack = false;
    if (!(ReadActorFlagBits(apActor->m_uFlags, 30) & 1))
    {
        BSSimpleList<Crime*>* entry = &package->Crimes;
        while (entry && entry->m_item)
        {
            Crime* crime = entry->m_item;
            Actor* crimeActor = nullptr;
            ReferenceSmartPointer spcrimeRef(ReferenceHandle(crime->hCrimetarget));
            if (spcrimeRef && spcrimeRef.getPtr()->cFormType == 0x41)
                crimeActor = static_cast<Actor*>(spcrimeRef.getPtr());

            if (!crime->breported)
            {
                float radius = static_cast<float>(iCrimeAlarmRecDistance.uValue.i);
                BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(apActor->pParentCell, apActor->data.Location, radius,
                                                          apActor->data.Location, radius, &FindDoorsToSendYellAlarm,
                                                          reinterpret_cast<__int64>(crime));
            }

            if (!shouldAttack)
            {
                if (crime->ecrime > PackageNS::CRIME_TYPE_TRESPASS)
                {
                    if (crimeActor && Actor_GetShouldAttackActor(apActor, static_cast<Actor*>(target), -1))
                        shouldAttack = true;
                }
                else if (Actor_GetShouldAttackActor(apActor, static_cast<Actor*>(target), 0))
                {
                    shouldAttack = true;
                }
            }

            entry = entry->m_pkNext;
        }
        if (shouldAttack)
        {
            AIProcess_EnterCombat(process, apActor, static_cast<Actor*>(target), nullptr);
            return;
        }
        AIProcess_AddToProcedureIndexRunning(process, apActor, 3);
        return;
    }
    AIProcess_AddToProcedureIndexRunning(process, apActor, 1);
}

