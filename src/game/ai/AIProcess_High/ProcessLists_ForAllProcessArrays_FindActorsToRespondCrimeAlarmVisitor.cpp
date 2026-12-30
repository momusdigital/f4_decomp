#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"

class Actor;
class TESObjectCELL;
class TESWorldSpace;
class TESFaction;
class TESPackage;
class AIProcess;
class CombatGroup;
class DoorTeleportData;
class Calendar;

extern int iCrimeAlarmRecDistance_uValue_str;   // the radius around the criminal, in units
extern int iCrimeAlarmLowRecDistance_uValue_str;   // the radius around a door, in units
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;   // Calendar::pinstanceS

// src: reasoned (only the flag byte this function reads)
struct GlobalState
{
    char pad[0xdff];
    unsigned char flags;
};
extern GlobalState* pPlayer_2;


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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iBits(ahHandle.iBits) {}

    unsigned int iBits;   // 0x0
};

template <class T, class H>
class BSPointerHandle : public H
{
};

// One slot of the global reference handle table (names are reasoned).
struct HandleEntry
{
    unsigned int uiBits;         // 0x0 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // 0x8
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of HandleManager

enum
{
    HANDLE_INDEX_MASK = (1u << 21) - 1,
    HANDLE_AGE_MASK = ((1u << 5) - 1) << 21,
    HANDLE_IN_USE_BIT = 1u << 26
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy per type.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & HANDLE_INDEX_MASK;
            unsigned int uiAge = uiHandle & HANDLE_AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & HANDLE_IN_USE_BIT) || (rEntry.uiBits & HANDLE_AGE_MASK) != uiAge
                || ((unsigned int)aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class ActorState
{
public:
    virtual void UnknownVirtual00(), UnknownVirtual01(), UnknownVirtual02(), UnknownVirtual03(), UnknownVirtual04(),
        UnknownVirtual05(), UnknownVirtual06(), UnknownVirtual07(), UnknownVirtual08(), UnknownVirtual09(),
        UnknownVirtual10(), UnknownVirtual11(), UnknownVirtual12(), UnknownVirtual13(), UnknownVirtual14(),
        UnknownVirtual15(), UnknownVirtual16(), UnknownVirtual17(), UnknownVirtual18(), UnknownVirtual19(),
        UnknownVirtual20(), UnknownVirtual21(), UnknownVirtual22(), UnknownVirtual23(), UnknownVirtual24(),
        UnknownVirtual25(), UnknownVirtual26(), UnknownVirtual27(), UnknownVirtual28(), UnknownVirtual29(),
        UnknownVirtual30(), UnknownVirtual31(), UnknownVirtual32(), UnknownVirtual33(), UnknownVirtual34(),
        UnknownVirtual35();
    virtual int DoGetSitSleepState() const;   // slot 36

    int GetSitSleepState() const { return DoGetSitSleepState(); }
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }

    char pad00[0x40];
    unsigned char cCellFlags;   // 0x40
};

class TESForm
{
public:
    virtual void UnknownVirtual000();

    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }
    bool IsDisabled() const { return (iFormFlags & 0x800) != 0; }

    char pad08[0x8];
    unsigned int iFormFlags;   // 0x10
    char pad14[0xc];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void UnknownVirtual001(), UnknownVirtual002(), UnknownVirtual003(),
        UnknownVirtual004(), UnknownVirtual005(), UnknownVirtual006(), UnknownVirtual007(), UnknownVirtual008(),
        UnknownVirtual009(), UnknownVirtual010(), UnknownVirtual011(), UnknownVirtual012(), UnknownVirtual013(),
        UnknownVirtual014(), UnknownVirtual015(), UnknownVirtual016(), UnknownVirtual017(), UnknownVirtual018(),
        UnknownVirtual019(), UnknownVirtual020(), UnknownVirtual021(), UnknownVirtual022(), UnknownVirtual023(),
        UnknownVirtual024(), UnknownVirtual025(), UnknownVirtual026(), UnknownVirtual027(), UnknownVirtual028(),
        UnknownVirtual029(), UnknownVirtual030(), UnknownVirtual031(), UnknownVirtual032(), UnknownVirtual033(),
        UnknownVirtual034(), UnknownVirtual035(), UnknownVirtual036(), UnknownVirtual037(), UnknownVirtual038(),
        UnknownVirtual039(), UnknownVirtual040(), UnknownVirtual041(), UnknownVirtual042(), UnknownVirtual043(),
        UnknownVirtual044(), UnknownVirtual045(), UnknownVirtual046(), UnknownVirtual047(), UnknownVirtual048(),
        UnknownVirtual049(), UnknownVirtual050(), UnknownVirtual051(), UnknownVirtual052(), UnknownVirtual053(),
        UnknownVirtual054(), UnknownVirtual055(), UnknownVirtual056(), UnknownVirtual057(), UnknownVirtual058(),
        UnknownVirtual059(), UnknownVirtual060(), UnknownVirtual061(), UnknownVirtual062(), UnknownVirtual063(),
        UnknownVirtual064(), UnknownVirtual065(), UnknownVirtual066(), UnknownVirtual067(), UnknownVirtual068(),
        UnknownVirtual069(), UnknownVirtual070(), UnknownVirtual071(), UnknownVirtual072(), UnknownVirtual073(),
        UnknownVirtual074(), UnknownVirtual075(), UnknownVirtual076(), UnknownVirtual077(), UnknownVirtual078(),
        UnknownVirtual079(), UnknownVirtual080(), UnknownVirtual081(), UnknownVirtual082(), UnknownVirtual083(),
        UnknownVirtual084(), UnknownVirtual085(), UnknownVirtual086(), UnknownVirtual087(), UnknownVirtual088(),
        UnknownVirtual089(), UnknownVirtual090(), UnknownVirtual091(), UnknownVirtual092(), UnknownVirtual093(),
        UnknownVirtual094(), UnknownVirtual095(), UnknownVirtual096(), UnknownVirtual097(), UnknownVirtual098(),
        UnknownVirtual099(), UnknownVirtual100(), UnknownVirtual101(), UnknownVirtual102(), UnknownVirtual103(),
        UnknownVirtual104(), UnknownVirtual105(), UnknownVirtual106(), UnknownVirtual107(), UnknownVirtual108(),
        UnknownVirtual109(), UnknownVirtual110(), UnknownVirtual111(), UnknownVirtual112(), UnknownVirtual113(),
        UnknownVirtual114(), UnknownVirtual115(), UnknownVirtual116(), UnknownVirtual117(), UnknownVirtual118(),
        UnknownVirtual119(), UnknownVirtual120(), UnknownVirtual121(), UnknownVirtual122(), UnknownVirtual123(),
        UnknownVirtual124(), UnknownVirtual125(), UnknownVirtual126(), UnknownVirtual127(), UnknownVirtual128(),
        UnknownVirtual129(), UnknownVirtual130(), UnknownVirtual131(), UnknownVirtual132(), UnknownVirtual133(),
        UnknownVirtual134(), UnknownVirtual135(), UnknownVirtual136(), UnknownVirtual137(), UnknownVirtual138(),
        UnknownVirtual139(), UnknownVirtual140(), UnknownVirtual141(), UnknownVirtual142(), UnknownVirtual143(),
        UnknownVirtual144(), UnknownVirtual145(), UnknownVirtual146(), UnknownVirtual147(), UnknownVirtual148(),
        UnknownVirtual149(), UnknownVirtual150(), UnknownVirtual151(), UnknownVirtual152(), UnknownVirtual153(),
        UnknownVirtual154(), UnknownVirtual155(), UnknownVirtual156(), UnknownVirtual157(), UnknownVirtual158(),
        UnknownVirtual159(), UnknownVirtual160(), UnknownVirtual161(), UnknownVirtual162(), UnknownVirtual163(),
        UnknownVirtual164(), UnknownVirtual165(), UnknownVirtual166(), UnknownVirtual167(), UnknownVirtual168(),
        UnknownVirtual169(), UnknownVirtual170(), UnknownVirtual171(), UnknownVirtual172(), UnknownVirtual173(),
        UnknownVirtual174(), UnknownVirtual175(), UnknownVirtual176(), UnknownVirtual177(), UnknownVirtual178(),
        UnknownVirtual179(), UnknownVirtual180(), UnknownVirtual181(), UnknownVirtual182(), UnknownVirtual183(),
        UnknownVirtual184(), UnknownVirtual185(), UnknownVirtual186(), UnknownVirtual187(), UnknownVirtual188(),
        UnknownVirtual189(), UnknownVirtual190(), UnknownVirtual191();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192

    DoorTeleportData* GetTeleport() const;
    TESWorldSpace* GetWorldspace();
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreDisabled, bool abIgnoreZ,
                                     bool abUseEditorLocation) const;

    char pad30[0x88];
    TESObjectCELL* pParentCell;         // 0xb8
};

enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = 0   // src: reasoned
};

class Actor : public TESObjectREFR
{
public:
    virtual void UnknownVirtual193(), UnknownVirtual194(), UnknownVirtual195(), UnknownVirtual196(),
        UnknownVirtual197(), UnknownVirtual198(), UnknownVirtual199(), UnknownVirtual200(), UnknownVirtual201(),
        UnknownVirtual202(), UnknownVirtual203(), UnknownVirtual204(), UnknownVirtual205(), UnknownVirtual206(),
        UnknownVirtual207(), UnknownVirtual208(), UnknownVirtual209(), UnknownVirtual210(), UnknownVirtual211(),
        UnknownVirtual212(), UnknownVirtual213(), UnknownVirtual214(), UnknownVirtual215(), UnknownVirtual216(),
        UnknownVirtual217(), UnknownVirtual218(), UnknownVirtual219(), UnknownVirtual220(), UnknownVirtual221(),
        UnknownVirtual222(), UnknownVirtual223(), UnknownVirtual224(), UnknownVirtual225(), UnknownVirtual226(),
        UnknownVirtual227(), UnknownVirtual228(), UnknownVirtual229(), UnknownVirtual230(), UnknownVirtual231(),
        UnknownVirtual232(), UnknownVirtual233(), UnknownVirtual234(), UnknownVirtual235(), UnknownVirtual236(),
        UnknownVirtual237(), UnknownVirtual238(), UnknownVirtual239(), UnknownVirtual240(), UnknownVirtual241();
    virtual CombatGroup* GetCombatGroup() const;   // slot 242
    virtual void UnknownVirtual243(), UnknownVirtual244(), UnknownVirtual245(), UnknownVirtual246(),
        UnknownVirtual247(), UnknownVirtual248(), UnknownVirtual249(), UnknownVirtual250(), UnknownVirtual251(),
        UnknownVirtual252(), UnknownVirtual253();
    virtual bool IsInCombat() const;   // slot 254

    TESPackage* GetCurrentPackage() const;
    bool HasFactionThatCaresAboutCrime(TESFaction* apFaction);
    bool IsAlarmed();
    bool StartCombat(Actor* apTarget, Actor* apAlly);
    PROCESS_TYPE GetCurrentProcessType() const;

    char padc0[0x68];
    ActorState actorState;        // 0x128
    char pad130[0x1a0];
    unsigned int uiFlags;         // 0x2d0
    char pad2d4[0x2c];
    AIProcess* pCurrentProcess;   // 0x300
};

class TESPackage
{
public:
    char pad00[0x24];
    unsigned char cPackType;   // 0x24
};

class Crime;

class AlarmPackage : public TESPackage
{
public:
    bool IsCrimeInList(Crime* apCrime);
};

class Crime
{
public:
    void AddtoActorKnowList(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor);

    char pad00[0x10];
    bool bReported;            // 0x10
    char pad11[0x3b];
    bool bGuardsResponding;    // 0x4c
    char pad4d[0x13];
    TESFaction* GetCrimeFaction() const { return pCrimeFaction; }   // src: reasoned (inline getter)

    TESFaction* pCrimeFaction;      // 0x60
};

class AIProcess
{
public:
    void SetLastTimeProcessed(float afTime, bool abValue);
};

class CombatGroup
{
public:
    void NotifyMemberAttacked(Actor* apAttacked, Actor* apAttacker);
};

float Calendar_GetHour(const Calendar* apCalendar);   // Calendar::GetHour

int Actor_GetProcessLevel(const Actor* apActor);

// src: reasoned (the door list the visitor walks: an array of references at +0x8)
struct DoorRefList
{
    void* pOwner;                                               // 0x0
    BSTArray<TESObjectREFR*, BSTArrayHeapAllocator> doors;     // 0x8
};

namespace
{
class FindActorsToRespondCrimeAlarmVisitor
{
public:
    Actor* pAlarmActor;          // 0x0
    Crime& rCrime;               // 0x8
    DoorRefList* pDoorList;      // 0x10
    Actor* pCriminal;            // 0x18
    bool bCrimeReported;         // 0x20

    bool operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hActor);
};

// src: PC_PDB_2019 0x140e6ad20
// @f4-second-body 0x140e6ad20
bool FindActorsToRespondCrimeAlarmVisitor::operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& hActor)
{
    bool bContinue = pCriminal != 0;
    if (bContinue)
    {
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
        if (spactor)
        {
            if (!bCrimeReported)
            {
                rCrime.bReported = true;
                bCrimeReported = true;
            }
            if (!spactor->IsDead(false) && !spactor->IsDisabled() && !spactor->IsDeleted() && !spactor->IsDead(false))
            {
                TESObjectCELL* pCell = spactor->pParentCell;
                bool bInRange = false;
                TESPackage* pPackage = spactor->GetCurrentPackage();
                if (!pPackage || pPackage->cPackType != 21
                    || !static_cast<AlarmPackage*>(pPackage)->IsCrimeInList(&rCrime))
                {
                    int iCriminalLevel = Actor_GetProcessLevel(pCriminal);
                    if (iCriminalLevel == Actor_GetProcessLevel(spactor))
                    {
                        bInRange = spactor->GetDistanceSqFromReference(pCriminal, false, false, true)
                                   <= (float)(iCrimeAlarmRecDistance_uValue_str * iCrimeAlarmRecDistance_uValue_str);
                    }
                    else
                    {
                        for (unsigned int i = 0; i < pDoorList->doors.size && !bInRange; ++i)
                        {
                            TESObjectREFR* pDoor = static_cast<TESObjectREFR**>(pDoorList->doors.data)[i];
                            if (pDoor && pDoor->GetTeleport())
                            {
                                TESObjectCELL* pDoorCell = pDoor->pParentCell;
                                if ((pDoorCell && pDoorCell->IsInterior() && pDoorCell == pCell)
                                    || (pDoor->GetWorldspace() && pDoor->GetWorldspace() == spactor->GetWorldspace()))
                                {
                                    bInRange = spactor->GetDistanceSqFromReference(pDoor, false, false, true)
                                               <= (float)(iCrimeAlarmLowRecDistance_uValue_str * iCrimeAlarmLowRecDistance_uValue_str);
                                }
                            }
                        }
                    }
                    if (bInRange && spactor->pCurrentProcess
                        && spactor->HasFactionThatCaresAboutCrime(rCrime.GetCrimeFaction()) && !spactor->IsAlarmed()
                        && spactor->actorState.GetSitSleepState() != 7
                        && (!spactor->IsInCombat() || (pPlayer_2->flags & 4)))
                    {
                        spactor->StartCombat(pCriminal, 0);
                        CombatGroup* pGroup = spactor->GetCombatGroup();
                        if (pGroup)
                            pGroup->NotifyMemberAttacked(pAlarmActor, pCriminal);
                        rCrime.AddtoActorKnowList(hActor);
                        if (spactor->GetCurrentProcessType())
                        {
                            AIProcess* pProcess = spactor->pCurrentProcess;
                            pProcess->SetLastTimeProcessed(Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar) - 1.0f, true);
                            bool bIsGuard = (spactor->uiFlags & 0x40000000) != 0;
                            if (bIsGuard)
                                rCrime.bGuardsResponding = true;
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace

class ProcessLists
{
public:
    template <class T>
    void ForAllProcessArrays(T& aVisitor) const;

    char pad00[0xa0];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* AllProcessArrays[4];   // 0xa0
};

// src: PC_PDB_2019 0x140e66bc0
template <>
void ProcessLists::ForAllProcessArrays<FindActorsToRespondCrimeAlarmVisitor>(FindActorsToRespondCrimeAlarmVisitor& aVisitor) const
{
    bool bContinue = true;
    for (unsigned int i = 0; i < 4 && bContinue; ++i)
    {
        BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>* pArray = AllProcessArrays[i];
        for (unsigned int j = 0; j < pArray->size; ++j)
            bContinue = aVisitor(static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(pArray->data)[j]);
    }
}
