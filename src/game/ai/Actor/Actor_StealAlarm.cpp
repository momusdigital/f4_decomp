#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "types/Calendar.h"

// src: PC_PDB_2019 0x140d828f0

class TESForm;
class TESObjectREFR;
class Actor;
class PlayerCharacter;
class TESFaction;
class TESNPC;
class BGSKeyword;
class BGSLocation;
class BGSDefaultObjectManager;
class AIProcess;
class ExtraDataList;
class TBO_InstanceData;
class BGSObjectInstance;
class Crime;
class ProcessLists;
class TESDataHandler;

namespace PackageNS {
    enum CRIME_TYPE { kCrimeSteal = 0 };
}

enum DETECTION_PRIORITY { kDetectionPriority3 = 3 };
enum PLAYER_ACTION { kPlayerAction4 = 4 };
enum DIALOGUE_SUBTYPE { kDialogueSubtype2E = 0x2e, kDialogueSubtype37 = 0x37 };
enum COMMAND_TYPE { kCommandType6 = 6 };

template<int V0, int V1> class BSUntypedPointerHandle;

template<> class BSUntypedPointerHandle<21, 5> {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    unsigned int iBits;
    static const BSUntypedPointerHandle<21, 5> hNull;
};

template<class T, class Handle> class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& arOther) : Handle(arOther) {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    NiPointer<T> get() const;
    NiPointer<T> get_nc();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template<class T, class Mgr> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObj);
    __declspec(noalias) static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObj);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspOut);
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspOut);
};

template<class T, class Handle>
__forceinline NiPointer<T> BSPointerHandle<T, Handle>::get() const {
    NiPointer<T> sp;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, sp);
    return sp;
}

template<class T, class Handle>
__forceinline NiPointer<T> BSPointerHandle<T, Handle>::get_nc() {
    NiPointer<T> sp;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, sp);
    return sp;
}

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };

    BSTArray() {}
    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }

    T* begin_ptr() { return !this->size ? 0 : static_cast<T*>(this->QBuffer()); }
    T* end_ptr() { return !this->size ? 0 : static_cast<T*>(this->QBuffer()) + this->size; }

    iterator begin() { return iterator(begin_ptr()); }
    iterator end() { return iterator(end_ptr()); }

    T& operator[](uint32_t auiIndex) {
        return static_cast<T*>(this->QBuffer())[auiIndex];
    }
    uint32_t QSize() const { return this->size; }
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
};


class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TBO_InstanceData {
public:
    virtual void VF0();
    virtual void GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void GetEnchantmentArray();
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void GetMaterialSwapArray();
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual void GetWeight();
    virtual int GetValue() const; // +0x70
};

class BGSObjectInstance {
public:
    TESForm* pObject;                 // +0x00
    TBO_InstanceData* pInstanceData;  // +0x08
};

class TESValueForm {
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apData);
};

class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x08];
    uint32_t iFormFlags;  // +0x10
    uint32_t iFormID;     // +0x14
    uint16_t sInGameFlags;// +0x18
    uint8_t cFormType;    // +0x1a
    uint8_t pad1b[0x05];  // -> 0x20

    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
};

class TESActorBaseData {
public:
    uint8_t pad00[0x08];
    uint32_t iFlags; // +0x08 (+0x70 in TESNPC)

    bool IsInFaction(const TESFaction* apFaction) const;
    bool IsUnique() const { return ((iFlags >> 5) & 1) != 0; }
};

class TESNPC : public TESForm {
public:
    uint8_t pad20[0x48];
    TESActorBaseData kActorData; // +0x68

    static Actor* GetUniqueActor(TESNPC* apNPC);
};

class TESFaction : public TESForm {
public:
    uint8_t pad20[0x7c];
    float fCrimeGoldMultiplier; // +0x9c

    void SetPCAnEnemy(bool abEnemy, bool ab2);
};

class BGSDefaultObjectManager {
public:
    uint8_t pad00[0x660];
    BGSKeyword* pKeyword660; // +0x660
};

class ExtraDataList {
public:
    void AddToPlayerCrimeList(Crime* apCrime, float afHour);
};

class AIProcess {
public:
    uint8_t pad00[0xdf];
    uint8_t ucProcessLevel; // +0xdf

    void SetCommandType(COMMAND_TYPE aeType);
    void CallforHelp(Actor* apActor, Crime* apCrime);
    void SetCrimeReaction(Crime* apCrime);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t pad30[0x20];
    IKeywordFormBase kKeywordForm; // +0x50
    uint8_t pad58[0xa8];
    ExtraDataList* pExtraList;     // +0x100
    uint8_t pad108[0x08];          // -> 0x110

    TESForm* GetOwner() const;

private:
    static TESObjectREFR* pPlayerRefr;
    friend class Actor;
public:
};

#define V10(n) virtual void V_##n##_0(); virtual void V_##n##_1(); virtual void V_##n##_2(); virtual void V_##n##_3(); virtual void V_##n##_4(); virtual void V_##n##_5(); virtual void V_##n##_6(); virtual void V_##n##_7(); virtual void V_##n##_8(); virtual void V_##n##_9();

class Actor : public TESObjectREFR {
public:
    V10(a) V10(b) V10(c) V10(d) V10(e) V10(f) V10(g) V10(h) V10(i)
    virtual void V_91();
    virtual void* GetVFunc2E0(); // slot 92 (+0x2e0)
    V10(j) V10(k) V10(l) V10(m) V10(n) V10(o) V10(p) V10(q) V10(r)
    virtual void V_183(); virtual void V_184(); virtual void V_185(); virtual void V_186();
    virtual void V_187(); virtual void V_188(); virtual void V_189(); virtual void V_190(); virtual void V_191();
    virtual bool IsDead(bool abNotEssential) const; // slot 192 (+0x600)
    V10(s) V10(t) V10(u) V10(v) V10(w) V10(x) V10(y)
    virtual void V_263(); virtual void V_264(); virtual void V_265();
    virtual bool IsInFaction(const TESFaction* apFaction) const; // slot 266 (+0x850)

    uint8_t pad110[0x1c0];
    uint32_t m_uFlags;           // +0x2d0
    uint8_t pad2d4[0x2c];
    AIProcess* pCurrentProcess;  // +0x300
    uint8_t pad308[0x90];
    int iThiefCrimeStamp;        // +0x398
    uint8_t pad39c[0xf4];        // -> 0x490

    bool IsThief() const { return ((m_uFlags >> 15) & 1) != 0; }
    bool IsCommandedActor() const { return ((m_uFlags >> 26) & 1) != 0; }
    bool IsGuard() const { return ((m_uFlags >> 30) & 1) != 0; }
    __forceinline int GetProcessLevel() const {
        return pCurrentProcess ? (int)pCurrentProcess->ucProcessLevel : -1;
    }

    ActorHandle GetActorHandle();
    TESFaction* GetCrimeTrackingFaction() const;
    bool GetIgnoreCrime(PackageNS::CRIME_TYPE aeType, Actor* apCriminal, TESObjectREFR* apRef, unsigned int auiValue);
    void SayCrimeDialogue(PackageNS::CRIME_TYPE aeType, Actor* apCriminal, TESObjectREFR* apRef, DIALOGUE_SUBTYPE aeSubtype);
    int RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY aePriority);
    bool GetShouldAttackActor(Actor* apTarget, char acUnknown);
    bool IsHorse() const;
    void ForceDetect(Actor* apTarget, bool ab2, float af3);
    void AddFactionMinorCrime(int aiCount);
    void InitiateAlarm(Crime* apCrime, int ai2, bool ab3, Actor* ap4);
    void InitiateStealWarning(TESForm* apOwner);
    bool HasFactionThatCaresAboutCrime(TESFaction* apFaction);
    void AddCrimeTrackingFactionCrimeGold(Crime* apCrime);

    void StealAlarm(TESObjectREFR* apRef, BGSObjectInstance* apObj, int ainumb, int aiTotal, TESForm* apowner, bool abAllowWarning);
};

class PlayerCharacter : public Actor {
public:
    uint8_t pad490[0x578];
    int iStealWarnings;   // +0xa08
    uint8_t pada0c[0x1d4];
    int iItemsStolen;     // +0xbe0
    uint8_t padbe4[0x21b];
    uint8_t ucFlagsDFF;   // +0xdff

    bool IsActionInList(PLAYER_ACTION aeAction) const;
    void ModStolenItemValueCrime(TESFaction* apFaction, int aiValue);
    void ModStolenItemValueNoCrime(TESFaction* apFaction, int aiValue);
};

extern NiPointer<PlayerCharacter> pPlayer;

class Crime {
public:
    uint32_t uiField00;          // +0x00
    PackageNS::CRIME_TYPE eType; // +0x04
    ObjectRefHandle hTarget;     // +0x08
    ActorHandle hCriminal;       // +0x0c
    uint8_t pad10[0x50];
    TESFaction* pCrimeFaction;   // +0x60
    uint8_t pad68[0x0c];
    bool bProcessed;             // +0x74
    uint8_t pad75[0x13];         // -> 0x88

    void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

    Crime(PackageNS::CRIME_TYPE aeType, ObjectRefHandle ahTarget, ActorHandle ahCriminal, BGSObjectInstance* apObj, int aiCount, TESForm* apOwner);
    void AddtoActorKnowList(ActorHandle ahActor);

    ActorHandle GetCriminalHandle() const { return hCriminal; }
    ObjectRefHandle GetTargetHandle() const { return hTarget; }
};

class ProcessLists {
public:
    void AddtoGlobalCrimeList(Crime* apCrime);
    ActorHandle GetOwnerIfStealingIsCrime(TESFaction* apFaction, TESNPC* apNPC, Crime* apCrime, bool abPlayer);
    void ForHighProcessArray(void* apVisitor) const;
};

class TESDataHandler {
public:
    uint8_t pad00[0x4a0];
    BSTArray<TESForm*> pNPCArray; // +0x4a0 (data at +0x4a0, size at +0x4b0)
};


class BGSLocation {
public:
    static TESFaction* GetUnreportedCrimeFactionForRef(TESObjectREFR* apRef);
};

namespace SendHUDMessage {
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool ab3, bool ab4);
}

template<class T> class BSTEventSource {
public:
    void Notify(const T& arEvent);
};

namespace GrandTheftHorse {
    struct Event {
        bool bPad;
    };
    BSTEventSource<Event>& QEventSource();
}

BGSKeyword* PowerArmor_GetFurnitureKeyword();
int BSsprintf(char* apDest, size_t auiSize, const char* apFormat, ...);

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern SettingT<GameSettingCollection> iStealWarnings;
extern SettingT<GameSettingCollection> sStealAttack;

class FindActorsToRespondToCrimeinHighListVisitor {
public:
    FindActorsToRespondToCrimeinHighListVisitor(BSScrapArray<ActorHandle>& arArray, const Crime& arCrime)
        : rArray(arArray)
        , spCriminal(arCrime.GetCriminalHandle().get())
        , spTarget(arCrime.GetTargetHandle().get())
    {
    }

    BSScrapArray<ActorHandle>& rArray;
    NiPointer<Actor> spCriminal;
    NiPointer<TESObjectREFR> spTarget;
};

static __forceinline bool CheckCriminalValid(const NiPointer<Actor>& arspActor) {
    Actor* p = arspActor;
    if (!p)
        return true;
    return !p->IsDisabled() && !p->IsDeleted() && !p->IsDead(true);
}

static __forceinline ActorHandle MakeActorHandle(Actor* apActor) {
    if ((apActor->m_uiRefCount & 0x3ff) == 0)
        return ActorHandle(BSUntypedPointerHandle<21, 5>::hNull);
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

static __forceinline bool TargetHasIgnoreKeyword(Actor* apTarget) {
    BGSKeyword* pKw = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pKeyword660;
    return apTarget->kKeywordForm.HasKeyword(pKw, 0);
}

static __forceinline TESNPC* AsNPC(TESForm* apForm) {
    return apForm ? (apForm->cFormType == 0x2d ? static_cast<TESNPC*>(apForm) : 0) : 0;
}

static __forceinline Actor* AsActor(TESObjectREFR* apRef) {
    return apRef ? (apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0) : 0;
}

void Actor::StealAlarm(TESObjectREFR* apRef, BGSObjectInstance* apObj, int ainumb, int aiTotal, TESForm* apowner, bool abAllowWarning)
{
    if (!pCurrentProcess)
        return;

    bool bDetected = false;
    bool bIsPlayer = (this == TESObjectREFR::pPlayerRefr);

    bool bNoWarning;
    if ((apObj && apObj->pObject->cFormType == 0x2d) ||
        (apRef && apRef->kKeywordForm.HasKeyword(PowerArmor_GetFurnitureKeyword(), apObj ? apObj->pInstanceData : 0)))
    {
        bNoWarning = true;
    }
    else
    {
        bNoWarning = false;
    }

    if (bIsPlayer && !(pPlayer->ucFlagsDFF & 0x20))
        return;

    if (!IsCommandedActor() && !bIsPlayer)
        return;

    bool bWarn = false;
    Actor* pTargetActor = AsActor(apRef);

    unsigned int uiValue = (unsigned int)aiTotal;
    if (apObj)
    {
        int iSingleVal = apObj->pInstanceData
            ? apObj->pInstanceData->GetValue()
            : TESValueForm::GetFormValue(apObj->pObject, 0);
        uiValue = (unsigned int)(iSingleVal * ainumb);
    }
    if (uiValue < 1)
        uiValue = 1;

    if (pTargetActor &&
        !(uiValue & 1 ? TargetHasIgnoreKeyword(pTargetActor) : TargetHasIgnoreKeyword(pTargetActor)) &&
        pTargetActor->GetIgnoreCrime(PackageNS::kCrimeSteal, this, apRef, uiValue))
    {
        pTargetActor->SayCrimeDialogue(PackageNS::kCrimeSteal, this, apRef, kDialogueSubtype37);
        return;
    }

    TESFaction* pOwnerFaction = 0;
    TESNPC* pOwnerNPC = 0;

    TESForm* pOwner = apowner;
    if (!pOwner && apRef)
        pOwner = apRef->GetOwner();

    Crime* pCrime;
    if (apObj)
    {
        pCrime = new Crime(
            PackageNS::kCrimeSteal,
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef),
            GetActorHandle(),
            apObj,
            ainumb,
            apowner);
    }
    else
    {
        pCrime = new Crime(
            PackageNS::kCrimeSteal,
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef),
            GetActorHandle(),
            0,
            aiTotal,
            apowner);
    }

    TESFaction* pCrimeFaction = 0;
    if (pTargetActor)
        pCrimeFaction = pTargetActor->GetCrimeTrackingFaction();
    pCrime->pCrimeFaction = pCrimeFaction;

    BSTSingletonSDMBase_pinstanceS_ProcessLists->AddtoGlobalCrimeList(pCrime);

    if (pOwner && pOwner->cFormType == 0x0e)
        pOwnerFaction = static_cast<TESFaction*>(pOwner);
    else
        pOwnerNPC = static_cast<TESNPC*>(pOwner);

    Actor* pVictim = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetOwnerIfStealingIsCrime(
        pOwnerFaction, pOwnerNPC, pCrime, this == (pPlayer)).get();

    if (!pVictim)
    {
        if (!pOwnerNPC && pOwnerFaction)
        {
            TESNPC* pFoundNPC = 0;
            pVictim = 0;
            BSTArray<TESForm*>& rNPCs = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pNPCArray;
            BSTArray<TESForm*>::iterator it = rNPCs.begin();
            BSTArray<TESForm*>::iterator* pIt = &it;
            BSTArray<TESForm*>::iterator end = rNPCs.end();
            for (; *pIt != end; ++(*pIt))
            {
                TESNPC* pNPC = AsNPC(**pIt);
                if (pNPC && pNPC->kActorData.IsUnique())
                {
                    if (!pFoundNPC && pNPC->kActorData.IsInFaction(pOwnerFaction))
                        pFoundNPC = pNPC;
                    Actor* pFound = TESNPC::GetUniqueActor(pNPC);
                    pVictim = pFound;
                    if (pFound && pVictim->IsInFaction(pOwnerFaction))
                    {
                        pFoundNPC = pNPC;
                        break;
                    }
                    pVictim = 0;
                }
            }
            pOwnerNPC = pFoundNPC;
        }
        if (pOwnerNPC && pOwnerNPC->kActorData.IsUnique() && !pVictim)
            pVictim = TESNPC::GetUniqueActor(pOwnerNPC);
    }

    if (!pVictim)
    {
        if (this == TESObjectREFR::pPlayerRefr)
        {
            TESFaction* pLocFaction = BGSLocation::GetUnreportedCrimeFactionForRef(pPlayer);
            if (pLocFaction)
                pPlayer->ModStolenItemValueNoCrime(pLocFaction, uiValue);
        }
        return;
    }

    if (pVictim->IsDead(true))
    {
    }
    else if (pVictim->RequestDetectionLevel(pPlayer, kDetectionPriority3) > 0)
    {
        bDetected = true;
    }

    pCrime->pCrimeFaction = pVictim->GetCrimeTrackingFaction();

    bool bVictimHighProcess = false;
    if (pVictim->GetProcessLevel() == 0)
        bVictimHighProcess = true;

    if (bDetected &&
        !GetShouldAttackActor(pPlayer, -1) &&
        bVictimHighProcess &&
        !pVictim->GetVFunc2E0() &&
        abAllowWarning &&
        pPlayer->iStealWarnings < iStealWarnings.uValue.i &&
        !bNoWarning)
    {
        bWarn = true;
    }

    if (this == TESObjectREFR::pPlayerRefr)
    {
        pPlayer->iItemsStolen += ainumb;
        if (pTargetActor && pTargetActor->IsHorse())
        {
            GrandTheftHorse::QEventSource().Notify(GrandTheftHorse::Event());
        }
    }

    TESForm* pWarnOwner = apowner;
    if (!pWarnOwner && pTargetActor)
        pWarnOwner = pTargetActor->GetOwner();

    if (bVictimHighProcess && bDetected)
    {
        ActorHandle hact = MakeActorHandle(pVictim);
        pVictim->ForceDetect(this, false, -1.0f);
        if (!bWarn)
            pCrime->AddtoActorKnowList(hact);
        ExtraDataList* pExtra = pVictim->pExtraList;
        pExtra->AddToPlayerCrimeList(pCrime, BSTSingletonSDMBase_pinstanceS_Calendar->GetHour());
    }

    if (IsThief())
    {
        int iStamp = iThiefCrimeStamp;
        if (iStamp > 0)
        {
            int iDay = (BSTSingletonSDMBase_pinstanceS_Calendar ? (iStamp & 0x1ff) : (iStamp & 0x1ff));
            if (iDay != (int)BSTSingletonSDMBase_pinstanceS_Calendar->GetDay())
                m_uFlags &= ~0x8000u;
            else
                bWarn = false;
        }
        else
        {
            bWarn = false;
        }
    }
    else if (!pPlayer->IsActionInList(kPlayerAction4))
    {
        m_uFlags |= 0x8000u;
        iThiefCrimeStamp = BSTSingletonSDMBase_pinstanceS_Calendar->GetPackedDate();
    }

    if (bWarn)
    {
        pCurrentProcess->SetCommandType(kCommandType6);
        pVictim->InitiateStealWarning(pWarnOwner);
        return;
    }

    if (IsCommandedActor())
    {
        (pPlayer)->StealAlarm(apRef, apObj, ainumb, aiTotal, apowner, true);
    }
    else
    {
        NiPointer<Actor> spcriminal = pCrime->GetCriminalHandle().get();
        pVictim->AddFactionMinorCrime(1);
        SayCrimeDialogue(pCrime->eType, spcriminal, apRef, kDialogueSubtype2E);

        if (bVictimHighProcess && bDetected)
        {
            char strTemp[260];
            BSsprintf(strTemp, 0x104, "%s", sStealAttack.uValue.str);
            SendHUDMessage::ShowHUDMessage(strTemp, 0, true, true);
            pVictim->InitiateAlarm(pCrime, 0, true, 0);
        }

        if (pCrime->pCrimeFaction && CheckCriminalValid(pCrime->GetCriminalHandle().get()))
        {
            BSScrapArray<ActorHandle> actorarray;
            FindActorsToRespondToCrimeinHighListVisitor CrimeVisitor(actorarray, *pCrime);
            BSTSingletonSDMBase_pinstanceS_ProcessLists->ForHighProcessArray(&CrimeVisitor);
            NiPointer<TESObjectREFR> spcrimeRef = pCrime->GetTargetHandle().get();

            if (this == TESObjectREFR::pPlayerRefr && pCrimeFaction)
            {
                pPlayer->ModStolenItemValueCrime(pCrimeFaction, uiValue);
            }

            bool bFoundGuardFaction = false;
            TESFaction* pBackupFaction = 0;

            for (uint32_t i = 0; i < actorarray.QSize(); ++i)
            {
                ActorHandle hactor = actorarray[i];
                NiPointer<Actor> spactor = hactor.get_nc();
                if (spactor && spactor != apRef)
                {
                    TESFaction* pActorFaction = spactor->GetCrimeTrackingFaction();
                    if (!pBackupFaction && pActorFaction && pCrimeFaction != pActorFaction &&
                        !(0.0f >= pActorFaction->fCrimeGoldMultiplier) &&
                        spactor->HasFactionThatCaresAboutCrime(pCrimeFaction) &&
                        spactor->RequestDetectionLevel(pPlayer, kDetectionPriority3) > 0)
                    {
                        if (spactor->IsGuard())
                        {
                            pCrimeFaction = spactor->GetCrimeTrackingFaction();
                            pCrime->pCrimeFaction = pCrimeFaction;
                            bFoundGuardFaction = true;
                        }
                        else
                        {
                            pBackupFaction = spactor->GetCrimeTrackingFaction();
                        }
                    }

                    if (!bDetected &&
                        spactor->RequestDetectionLevel(this, kDetectionPriority3) > 0 &&
                        spactor->HasFactionThatCaresAboutCrime(pCrimeFaction))
                    {
                        bDetected = true;
                    }

                    pCrime->AddtoActorKnowList(actorarray[i]);
                    spactor->pCurrentProcess->SetCrimeReaction(pCrime);
                }
            }

            if (pBackupFaction && !bFoundGuardFaction)
            {
                pCrimeFaction = pBackupFaction;
                pCrime->pCrimeFaction = pBackupFaction;
            }
        }

        if (bDetected)
        {
            if (pCrimeFaction)
            {
                pCrime->pCrimeFaction = pCrimeFaction;
                pCrimeFaction->SetPCAnEnemy(true, true);
            }
            pVictim->AddCrimeTrackingFactionCrimeGold(pCrime);
            if (pCrime->pCrimeFaction)
                pCurrentProcess->CallforHelp(this, pCrime);
        }
        else if (this == TESObjectREFR::pPlayerRefr)
        {
            TESFaction* pLocFaction = BGSLocation::GetUnreportedCrimeFactionForRef(pPlayer);
            if (pLocFaction)
                pPlayer->ModStolenItemValueNoCrime(pLocFaction, uiValue);
        }

        pCrime->bProcessed = true;
    }
}
