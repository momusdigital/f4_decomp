// Functions of game/ai/AIProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimer.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/IAIWorldLocation.h"
#include "BSHandleRefObject.h"
#include "types/ActorPackageData.h"
#include "types/CachedValues.h"

// @f4 0x140e2bcb0  game/ai/AIProcess.cpp:2388
class TESPackage;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class ObjectstoAcquire;
class TESBoundObject;
class BGSListForm;
class HandleManager;
class Actor;
class AIProcess;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    Handle kHandle;
};


class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList
{
public:
    TESPackage* GetPackageExtra() const;
    BSPointerHandle<class TESObjectREFR> GetPackageExtraTarget();
    int GetPackageExtraIndex();
    bool GetPackageExtraComplete();
    bool GetPackageExtraDoneOnce();
    bool GetPackageExtraActivate();
    void RemovePackageExtra();
    ActorPackageData* GetActorPackageData();
    void SetActorPackageData(ActorPackageData* apData);
    void RemoveActorPackageData();
    void RemovePackageStartLocation();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // spExtraList (offset 0x100) is not in the shared headers yet.
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

// The handle table: one entry per handle index, holding the age and in-use bits of the handle using it and the object.
class HandleManager
{
public:
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class CombatController
{
public:
    void UpdatePackageData(TESPackage* apPackage);
};

enum PACKAGE_PROCEDURE_TYPE
{
    PACKAGE_PROCEDURE_TYPE_NONE = -1
};

class Procedure
{
public:
    static int GetProcedureCount(PACKAGE_PROCEDURE_TYPE aeType);
};

// The package's procedure type (offset 0xc0) is not in the shared headers yet.
inline PACKAGE_PROCEDURE_TYPE QProcedureType(const TESPackage* apPackage)
{
    return *reinterpret_cast<const PACKAGE_PROCEDURE_TYPE*>(reinterpret_cast<const char*>(apPackage) + 0xc0);
}

class Actor : public TESObjectREFR
{
public:
    void AddChangeFlagsForPackage(TESPackage* apPackage);

    // pCurrentProcess (offset 0x300) and pCombatController (offset 0x328) are not in the shared headers yet.
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    CombatController* QCombatController() const { return *reinterpret_cast<CombatController* const*>(reinterpret_cast<const char*>(this) + 0x328); }
};

inline Actor* AsActor(TESForm* apForm)
{
    return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : 0;
}

class ActorPackage
{
public:
    void Clear(Actor& arMob);
    void InitFromPackage(TESPackage* apPackage, TESObjectREFR* apTarget, Actor& arMob);
    void ReplaceInstanceData(ActorPackageData* apData);

    void* unk00;
    TESPackage* pPackage;
    ActorPackageData* pData;
    BSPointerHandle<TESObjectREFR> hTarget;
    int iCurrentProcedureIndex;
    void* unk20;
    void* unk28;
};


enum LOW_PROCESS_FLAGS
{
    LPF_PACKAGE_ACTIVATE = 0x01,
    LPF_PACKAGE_COMPLETE = 0x02,
    LPF_PACKAGE_DONE_ONCE = 0x20,
    LPF_UNK40 = 0x40
};

class AIProcess
{
public:
    void LoadPackageFromExtraData(Actor* apMob);
    void ClearCurrentDataforProcess(Actor* apMob);
    void SetTarget_MiddleHigh(Actor* apMob, BSPointerHandle<TESObjectREFR> ahTarget);
    void ClearTarget_MiddleHigh();
    void SetSandboxLocation(const IAIWorldLocation* apLocation);
    bool CheckforNewPackage(Actor* apMob, bool abForce);

    void SetTarget(Actor* apMob, BSPointerHandle<TESObjectREFR> ahTarget)
    {
        if (pMiddleHigh)
            SetTarget_MiddleHigh(apMob, ahTarget);
        else
            hTarget = ahTarget;
    }

    void SetLowProcessFlag(unsigned char aucFlag, bool abSet)
    {
        if (abSet)
            ucLowProcessFlags |= aucFlag;
        else
            ucLowProcessFlags &= ~aucFlag;
    }

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR> hFollowTarget;
    BSPointerHandle<TESObjectREFR> hTarget;
    BSPointerHandle<TESObjectREFR> hGenericLocation;
    BSPointerHandle<TESObjectREFR> hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    BSPointerHandle<TESObjectREFR> hPatrolLocation;
    BSPointerHandle<TESObjectREFR> hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

// src: PC_PDB_2019 0x140e2bcb0
void AIProcess::LoadPackageFromExtraData(Actor* apMob)
{
    if (apMob->QExtraList()->GetPackageExtra())
    {
        if (AsActor(apMob))
            ClearCurrentDataforProcess(apMob);

        CurrentPackage.InitFromPackage(apMob->QExtraList()->GetPackageExtra(), GetReference(apMob->QExtraList()->GetPackageExtraTarget()).get(),
                                       *apMob);

        apMob->AddChangeFlagsForPackage(CurrentPackage.pPackage);
        int iProcedureIndex = apMob->QExtraList()->GetPackageExtraIndex();
        PACKAGE_PROCEDURE_TYPE eType = QProcedureType(CurrentPackage.pPackage);
        if (eType != PACKAGE_PROCEDURE_TYPE_NONE && iProcedureIndex >= Procedure::GetProcedureCount(eType))
            iProcedureIndex = 0;
        CurrentPackage.iCurrentProcedureIndex = iProcedureIndex;

        SetTarget(apMob, apMob->QExtraList()->GetPackageExtraTarget());
        SetLowProcessFlag(LPF_PACKAGE_COMPLETE, apMob->QExtraList()->GetPackageExtraComplete());
        SetLowProcessFlag(LPF_PACKAGE_DONE_ONCE, apMob->QExtraList()->GetPackageExtraDoneOnce());
        SetLowProcessFlag(LPF_PACKAGE_ACTIVATE, apMob->QExtraList()->GetPackageExtraActivate());
        apMob->QExtraList()->RemovePackageExtra();

        ActorPackageData* pData = apMob->QExtraList()->GetActorPackageData();
        if (pData)
        {
            apMob->QExtraList()->SetActorPackageData(0);
            CurrentPackage.ReplaceInstanceData(pData);
            apMob->QExtraList()->RemoveActorPackageData();
        }
    }
    else
    {
        ClearCurrentDataforProcess(apMob);
        CurrentPackage.Clear(*apMob);
        if (pMiddleHigh)
            ClearTarget_MiddleHigh();
        else
            hTarget = BSUntypedPointerHandle_21_5_hNull;
        ucLowProcessFlags &= ~(LPF_PACKAGE_ACTIVATE | LPF_PACKAGE_COMPLETE | LPF_PACKAGE_DONE_ONCE | LPF_UNK40);
        CurrentPackage.InitFromPackage(0, 0, *apMob);
        apMob->QExtraList()->RemovePackageStartLocation();
        SetSandboxLocation(0);
        if (apMob->QCombatController())
            apMob->QCombatController()->UpdatePackageData(0);
        apMob->QCurrentProcess()->CheckforNewPackage(apMob, true);
    }
}
