// src: PC_PDB_2019 0x140e2e200 (function name)
// src: PDB 1.10.155 (class, base, member, method, parameter and enumerator names, layouts)
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "ActorPackage.h"
#include "ActorState.h"
#include "MagicTarget.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "BSPointerHandle.h"
#include "AITimer.h"
#include "shared/HandleManager.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"

// Private stand-ins until include/ has the types.

class Actor;
class AIProcess;
class CombatController;
class ActorMover;
class BGSKeyword;
class BGSLocation;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
struct ObjectstoAcquire;
struct Owner;
class TESPackage;

enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_0 = 0 };
enum PACK_TARG_TYPE { PACK_TARG_TYPE_0 = 0, PACK_TARG_TYPE_3 = 3 };
enum PACK_LOC_TYPE { PACK_LOC_TYPE_3 = 3 };
enum PROCESS_TYPE { PROCESS_TYPE_3 = 3 };

#include "NiPointer.h"


template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    // The look-up through a handle it may clear; a stale handle is cleared.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

// Q14: stand-in for the engine's handle smart pointer: a NiPointer filled by the handle look-up.
template <class Manager> class BSPointerHandleSmartPointer;
template <> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer() : NiPointer<TESObjectREFR>() {}
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) : NiPointer<TESObjectREFR>()
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    BSPointerHandleSmartPointer& operator=(const NiPointer<TESObjectREFR>& arPtr)
    {
        NiPointer<TESObjectREFR>::operator=(arPtr);
        return *this;
    }
};

// src: PDB 1.10.155 (the simple list node and its Remove)
template <class T>
class BSSimpleList
{
public:
    void Remove(const T& arItem, void (*apRemoveFunc)(BSSimpleList<T>*, void*), void* apArg);
    T m_item;
    BSSimpleList<T>* m_pkNext;
};

// src: PDB 1.10.155 (the bound object's virtuals up to the slot this function calls)
class TESBoundObject
{
public:
virtual ~TESBoundObject();
virtual void GetFormComponentType();
virtual void InitializeDataComponent();
virtual void ClearDataComponent();
virtual void InitComponent();
virtual void unknown028();
virtual void unknown030();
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
virtual bool IsHeadingMarker();
};

// src: PDB 1.10.155 (TESObjectREFR's fields and methods; its further virtual slots named by offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
virtual void unknown250();
virtual void unknown258();
virtual void unknown260();
virtual void unknown268();
virtual void unknown270();
virtual void unknown278();
virtual void unknown280();
virtual void unknown288();
virtual void unknown290();
virtual void unknown298();
virtual void unknown2a0();
virtual void unknown2a8();
virtual void unknown2b0();
virtual void unknown2b8();
virtual void unknown2c0();
virtual void unknown2c8();
virtual void unknown2d0();
virtual void unknown2d8();
virtual void unknown2e0();
virtual void unknown2e8();
virtual void unknown2f0();
virtual void unknown2f8();
virtual void unknown300();
virtual void unknownVirtual308();
virtual void unknown310();
virtual void unknown318();
virtual void unknown320();
virtual void unknown328();
virtual void unknown330();
virtual void unknown338();
virtual void unknown340();
virtual NiPoint3 unknown348();
virtual void unknown350();
virtual void unknown358();
virtual void unknown360();
virtual void unknown368();
virtual void unknown370();
virtual void unknown378();
virtual void unknown380();
virtual void unknown388();
virtual void unknown390();
virtual void unknown398();
virtual void unknown3a0();
virtual void unknown3a8();
virtual void unknown3b0();
virtual void unknown3b8();
virtual void unknown3c0();
virtual void unknown3c8();
virtual void unknown3d0();
virtual void unknown3d8();
virtual void unknown3e0();
virtual void unknown3e8();
virtual void unknown3f0();
virtual void unknown3f8();
virtual void unknown400();
virtual void unknown408();
virtual void unknown410();
virtual void unknown418();
virtual void unknown420();
virtual void unknown428();
virtual void unknown430();
virtual void unknown438();
virtual void unknown440(bool abArg, bool abArg2);
virtual void unknown448();
virtual void unknown450();
virtual void unknown458();
virtual void unknown460();
virtual void unknown468();
virtual void unknown470();
virtual void unknown478();
virtual void unknown480();
virtual void unknown488();
virtual void unknown490();
virtual void unknown498();
virtual void unknown4a0();
virtual void unknown4a8();
virtual void unknown4b0();
virtual void unknown4b8();
virtual void unknown4c0();
virtual void unknown4c8();
virtual void unknown4d0();
virtual void unknown4d8();
virtual void unknown4e0();
virtual void unknown4e8();
virtual void unknown4f0();
virtual void unknown4f8();
virtual void unknown500();
virtual void unknown508();
virtual void unknown510();
virtual void unknown518();
virtual void unknown520();
virtual void unknown528();
virtual void unknown530();
virtual void unknown538();
virtual void unknown540();
virtual void unknown548();
virtual void unknown550();
virtual void unknown558();
virtual void unknown560();
virtual void unknown568();
virtual void unknown570();
virtual void unknown578();
virtual void unknown580();
virtual void unknown588();
virtual void unknown590();
virtual void unknown598();
virtual void unknown5a0();
virtual void unknown5a8();
virtual void unknown5b0();
virtual void unknown5b8();
virtual void unknown5c0();
virtual void unknown5c8();
virtual void unknown5d0();
virtual void unknown5d8();
virtual void unknown5e0();
virtual void unknown5e8();
virtual void unknown5f0();
virtual void unknown5f8();
virtual void unknown600();
virtual void unknown608();
virtual void unknown610();
virtual void unknown618();
virtual void unknown620();
virtual void unknown628();
virtual void unknown630();
virtual void unknown638();
virtual void unknown640();
virtual void unknown648();
virtual void unknown650(NiPoint3* apLocation, bool abArg);
virtual void unknown658();
virtual void unknown660(bool abArg, bool abArg2);
virtual void unknown668();
virtual void unknown670();
virtual void unknown678();
virtual void unknown680();
virtual void unknown688();
virtual void unknown690();
virtual void unknown698();
virtual void unknown6a0();
virtual void unknown6a8();
virtual void unknown6b0();
virtual void unknown6b8();
virtual void unknown6c0();
virtual void unknown6c8();
virtual void unknown6d0();
virtual void unknown6d8();
virtual void unknown6e0();
virtual void unknown6e8();
virtual void unknown6f0();
virtual void unknown6f8();
virtual void unknown700();
virtual void unknown708();
virtual void unknown710();
virtual void unknown718();
virtual void unknown720();
virtual void unknown728();
virtual void unknown730();
virtual void unknown738();
virtual void unknown740();
virtual void unknown748();
virtual void unknown750();
virtual void unknown758();
virtual void unknown760();
virtual void unknown768();
virtual void unknown770();
virtual void unknown778();
virtual void unknown780();
virtual void unknown788();
virtual void unknown790();
virtual void unknown798();
virtual void unknown7a0();
virtual void unknown7a8();
virtual void unknown7b0();
virtual void unknown7b8();
virtual void unknown7c0();
virtual void unknown7c8();
virtual void unknown7d0();
virtual void unknown7d8();
virtual void unknown7e0();
virtual void unknown7e8();
virtual void unknown7f0();
virtual void unknown7f8();
virtual void unknown800();
    TESWorldSpace* GetWorldspace();
    float GetDistanceSqFromReference(const TESObjectREFR* apReference, bool abArg1, bool abArg2, bool abArg3) const;
    static void MoveRefToNewSpace(TESObjectREFR* apReference, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};

// src: PDB 1.10.155 (AIProcess's layout fields, from the shared header)
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
class CachedValues;
class BGSListForm;

// src: PDB 1.10.155 (Actor's fields and methods over TESObjectREFR, MagicTarget and ActorState)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > GetCurrentTarget();
    void SetCurrentTarget(TESObjectREFR* apTarget);
    void SetHeading(float afHeading);
    void AlertAccompanyToPackageChange();
    bool SetPathfindingGoal(const NiPoint3& arGoal, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afArg, BSPathingAvoidNodeArray* apAvoidNodes);
    void EndInterruptPackage(bool abArg);
    PROCESS_TYPE GetCurrentProcessType() const;
    void SetRunOnceExtraPackage(TESPackage* apPackage, char acDay);

    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t pSinksA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint32_t m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
};

class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
};

class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;
    int GetTargValue() const;
};

// src: PDB 1.10.155 (TESPackage's fields and methods; its virtual slots named by offset)
class TESPackage
{
public:
virtual ~TESPackage();
virtual void unknownVirtual008();
virtual void InitializeDataComponent();
virtual void ClearDataComponent();
virtual void InitComponent();
virtual void unknown028();
virtual void unknownVirtual030();
virtual void unknownVirtual038();
virtual void unknownVirtual040();
virtual void unknownVirtual048();
virtual void unknownVirtual050();
virtual void unknownVirtual058();
virtual void unknownVirtual060();
virtual void unknownVirtual068();
virtual void unknownVirtual070();
virtual void unknownVirtual078();
virtual void unknownVirtual080();
virtual void unknownVirtual088();
virtual void unknownVirtual090();
virtual void unknownVirtual098();
virtual void unknownVirtual0a0();
virtual void unknownVirtual0a8();
virtual void unknownVirtual0b0();
virtual void unknownVirtual0b8();
virtual void unknownVirtual0c0();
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
virtual void unknown190();
virtual void unknown198();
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
virtual bool IsActorAtLocation(Actor* apActor, bool abArg, float afArg, bool abArg2);
virtual bool IsActorAtSecondLocation(TESObjectREFR* apReference, Actor* apActor, bool abArg, float afArg, bool abArg2);
    int GetInitialTargetCount();
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    const NiPoint3 GetLocationCoord(Actor* apActor);
    PackageLocation* GetPackageSecondLocation();
    void SetWaiting(bool abWaiting);
    bool GetOncePerDay();
    bool GetIsCreated();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint16_t unk020;
    uint8_t unknown022;
    uint8_t unknown023;
    signed char PackData_cPackType;
    uint8_t PackData_cInterruptOverrideType;
    uint16_t unk026;
    uint64_t unk028;
    uint64_t pPackData;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
    uint64_t pIdleCollection;
    uint64_t unk050;
    int packSched_PSData_iDuration;
    uint32_t unk05c;
    uint64_t packConditions_pHead;
    uint64_t pCombatStyle;
    uint64_t pOwnerQuest;
    uint64_t OnBegin_pIdle;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t OnEnd_pIdle;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t OnChange_pIdle;
    uint64_t unk0b0;
    uint64_t unk0b8;
    int ePROCEDURE_TYPE;
};

// src: PDB 1.10.155 (the classifiers and loaders this function calls)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abArg);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apArg);
};

class ModelLoader
{
public:
    void QueueReference(TESObjectREFR* apReference, IO_TASK_PRIORITY aePriority, bool abArg);
};

class PlayerCharacter : public Actor
{
public:
    bool IsSleepingorResting();
    bool IsPlayerFollower(Actor* apActor);
    int GetNumberOfFollowers();
};

// src: PDB 1.10.155 (AIProcess's fields and methods)
class AIProcess
{
public:
    private:
    void UpdateLow(Actor* apActor);
    public:
    void ClearAll3DUpdateFlags();
    // Q14: the process's inline accessor for its current package (not a kept copy in the symbol map; always inlined).
    TESPackage* GetCurrentPackage() const { return CurrentPackage.pPackage; }
    bool CheckforNewPackage(Actor* apActor, bool abArg);
    void ClearCurrentDataforProcess(Actor* apActor);
    private:
    TESObjectREFR* GetLocationForPackage(Actor* apActor, TESPackage* apPackage, bool abArg);
    public:
    bool SetTargetForPackage(Actor* apActor);
    bool CanProcessPackage(Actor* apActor, TESPackage* apPackage) const;
    int GetProcedureIndexRunning() const;
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);
    void SetProcedureIndexRunning(int aiIndex);
    void PackageDone(Actor* apActor, TESPackage* apPackage);
    void ProcessFlee(Actor* apActor);
    private:
    void ProcessFleeNonCombat_Low(Actor* apActor);
    public:
    void ProcessRemoveWorn(Actor* apActor, bool abArg);
    private:
    void ProcessNotify(Actor* apActor);
    public:
    void ProcessGuard(Actor* apActor);
    private:
    void ProcessFollow_Low(Actor* apActor);
    public:
    private:
    bool ProcessUseItem_Low_Generic(Actor* apActor);
    public:
    private:
    bool ProcessActivate_Low(Actor* apActor, bool abArg);
    public:
    private:
    void ProcessAcquire_Low(Actor* apActor);
    public:
    private:
    void ProcessAlarm_Low(Actor* apActor);
    public:
    private:
    void ProcessPursue_MiddleHigh(Actor* apActor, int aiArg);
    public:
    private:
    void ProcessPursue_Low(Actor* apActor, int aiArg);
    public:
    private:
    void ProcessMovementBlocked(Actor* apActor);
    public:
    private:
    void ProcessAmbushWait_Low(Actor* apActor);
    public:
    private:
    void ProcessEscort_Low(Actor* apActor);
    public:
    private:
    void ProcessCustom(Actor* apActor, bool abArg1, bool abArg2, float afArg);
    public:
    void CreateFollowforEscort(Actor* apActor, TESPackage* apPackage);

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
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hPatrolLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hIdleTarget;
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

extern NiPointer<PlayerCharacter> pPlayer;
extern TES* tes;
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern float AIProcess_fCurrentGameHour;
extern unsigned int AIProcess_iCurrentGameYear;
extern signed char AIProcess_cCurrentGameDay;
extern int AIProcess_eCurrentGameMonth;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > BSUntypedPointerHandle_21_5_hNull;
extern float appTimer_fDelta;
extern unsigned int iNumberActorsAllowedToFollowPlayer_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern int* Procedure_Action[];

bool Actor_DidPathingFail(Actor* apActor);
bool Actor_IsPathing(Actor* apActor);
TESObjectCELL* TESPackage_GetLocationCell(TESPackage* apPackage, Actor* apActor);
int Actor_GetProcessLevel(Actor* apActor);
char Calendar_GetDay(void* apCalendar);
bool Actor_IsWaitingOnPath(Actor* apActor);
Owner* ReleaseOwner(Owner* apOwner, unsigned int auiFlags);

// Q14: stand-in for the engine's inline handle creation from a reference (a released reference gives the null handle).
inline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > CreateRefHandle(TESObjectREFR* apObject)
{
    if (apObject && (apObject->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apObject);
}

// Low-level processing of the actor's current package: sleeping and life-state handling, a new-package
// setup, then dispatch on the running procedure.
void AIProcess::UpdateLow(Actor* apActor)
{
    if (apActor->pCombatController && pPlayer->IsSleepingorResting())
        apActor->unknown800();

    if (apActor->nLifeState == 5)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargetRef(apActor->GetCurrentTarget());
        apActor->SetCurrentTarget(0);
        if (sptargetRef)
        {
            apActor->unknown650(&sptargetRef->data.Location, true);
            TESObjectCELL* pCell = sptargetRef->pParentCell;
            TESObjectREFR::MoveRefToNewSpace(apActor, pCell, sptargetRef->GetWorldspace());
        }
        apActor->unknown660(true, true);
        ClearAll3DUpdateFlags();
        TESObjectCELL* pCell = apActor->pParentCell;
        if (pCell && tes->IsCellLoaded(pCell, false))
        {
            apActor->unknown440(false, true);
            ModelLoader* pLoader = BSTSingletonSDMBase_pinstanceS_ModelLoader;
            pLoader->QueueReference(apActor, tes->GetCellPriority(pCell, 0), false);
        }
        return;
    }
    else if (apActor->nLifeState == 3)
    {
        AIProcess* pAIProcess = apActor->pCurrentProcess;
        pAIProcess->fHourLastProcessed = AIProcess_fCurrentGameHour;
        pAIProcess->fTimeAdjustmentsMade = 0;
        pAIProcess->iDateLastProcessed = (AIProcess_iCurrentGameYear << 4 | (unsigned int)AIProcess_eCurrentGameMonth) << 9 | (signed char)AIProcess_cCurrentGameDay;
        return;
    }

    TESPackage* pPackage = CurrentPackage.pPackage;
    bool bNewPackage = false;
    if (CheckforNewPackage(apActor, false))
    {
        bNewPackage = true;
        ClearCurrentDataforProcess(apActor);
        apActor->AlertAccompanyToPackageChange();
        if (CurrentPackage.pPackage)
        {
            TESObjectREFR* pLocation = GetLocationForPackage(apActor, CurrentPackage.pPackage, false);
            hGenericLocation = CreateRefHandle(pLocation);
        }
        pPackage = CurrentPackage.pPackage;
        if (pPackage)
        {
            PackageTarget* pPkgTarget = pPackage->pPackTarg;
            if (pPkgTarget && (int)pPkgTarget->GetTargType() != 0 && (int)pPkgTarget->GetTargType() != 3)
                iNumberItemsActivate = pPackage->GetInitialTargetCount();
        }
    }

    bool bPathingFailed = bSkippedTimeStampForPathing && Actor_DidPathingFail(apActor);

    if (pPackage && pPackage->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_NONE && (pPackage->unknown022 & 1) == 0)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptargetRef;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hGenericLocation, spref);
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        if (!sptarget)
        {
            SetTargetForPackage(apActor);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        }
        TESObjectREFR* pTarget = sptarget;
        if (CanProcessPackage(apActor, CurrentPackage.pPackage))
        {
            int iProcType = CurrentPackage.pPackage->ePROCEDURE_TYPE;
            switch (Procedure_Action[iProcType][GetProcedureIndexRunning()])
            {
            case 0:
                sptargetRef = spref;
                if (!CurrentPackage.pPackage->IsActorAtLocation(apActor, false, -1.0f, false))
                {
                    if (!Actor_IsPathing(apActor))
                    {
                        if (!apActor->SetPathfindingGoal(GetCurrentPackage()->GetLocationCoord(apActor), TESPackage_GetLocationCell(GetCurrentPackage(), apActor), GetCurrentPackage()->GetLocationWorld(apActor), -1.0f, 0))
                            break;
                    }
                    if (Actor_GetProcessLevel(apActor) != 3)
                        break;
                    if (!CurrentPackage.pPackage->IsActorAtLocation(apActor, false, -1.0f, false))
                        break;
                    AddToProcedureIndexRunning(apActor, 1);
                    if ((sptargetRef && sptargetRef->data.pObjectReference->IsHeadingMarker()) ||
                        (CurrentPackage.pPackage->pPackLoc && (int)CurrentPackage.pPackage->pPackLoc->GetLocType() == 3))
                    {
                        apActor->SetHeading(sptargetRef ? sptargetRef->data.Angle.z : apActor->unknown348().z);
                    }
                    break;
                }
                else
                {
                    if ((sptargetRef && sptargetRef->data.pObjectReference->IsHeadingMarker()) ||
                        (CurrentPackage.pPackage->pPackLoc && (int)CurrentPackage.pPackage->pPackLoc->GetLocType() == 3))
                    {
                        apActor->SetHeading(sptargetRef ? sptargetRef->data.Angle.z : apActor->unknown348().z);
                    }
                    AddToProcedureIndexRunning(apActor, 1);
                    break;
                }
            case 53:
                AddToProcedureIndexRunning(apActor, 1);
                break;
            case 40:
                AddToProcedureIndexRunning(apActor, 2);
                break;
            case 9:
                ProcessFlee(apActor);
                break;
            case 33:
                ProcessFleeNonCombat_Low(apActor);
                break;
            case 34:
                ProcessRemoveWorn(apActor, true);
                break;
            case 25:
                ProcessNotify(apActor);
                break;
            case 46:
                ProcessGuard(apActor);
                break;
            case 6:
            case 26:
                ProcessFollow_Low(apActor);
                break;
            case 27:
            case 49:
                ProcessUseItem_Low_Generic(apActor);
                break;
            case 16:
                if (pTarget && pTarget != pPlayer)
                {
                    TESObjectREFR* pReference = (pTarget->cFormType == 0x41) ? pTarget : 0;
                    if (pReference)
                        CreateFollowforEscort(apActor, CurrentPackage.pPackage);
                }
                AddToProcedureIndexRunning(apActor, 1);
                break;
            case 13:
                ProcessActivate_Low(apActor, false);
                break;
            case 3:
                ProcessAcquire_Low(apActor);
                break;
            case 11:
                apActor->EndInterruptPackage(false);
                break;
            case 48:
                if (pTarget)
                {
                    TESObjectREFR* pReference = (pTarget->cFormType == 0x41) ? pTarget : 0;
                    if (pReference)
                    {
                        NiPointer<TESObjectREFR> spReference(pReference);
                        if (!CurrentPackage.pPackage->GetPackageSecondLocation() || CurrentPackage.pPackage->IsActorAtSecondLocation(pReference, apActor, false, -1.0f, true))
                            ProcessActivate_Low(apActor, true);
                    }
                }
                break;
            case 8:
                ProcessAlarm_Low(apActor);
                break;
            case 14:
                if (pMiddleHigh)
                    ProcessPursue_MiddleHigh(apActor, 0);
                else
                    ProcessPursue_Low(apActor, 0);
                break;
            case 2:
                ProcessActivate_Low(apActor, true);
                break;
            case 1:
                if (CurrentPackage.pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC)
                    AddToProcedureIndexRunning(apActor, -1);
                break;
            case 50:
                ProcessMovementBlocked(apActor);
                break;
            case 29:
                ProcessAmbushWait_Low(apActor);
                break;
            case 12:
                if (!pTarget)
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    break;
                }
                if ((uint8_t)(pTarget->iFormFlags >> 5) & 1)
                {
                    AddToProcedureIndexRunning(apActor, 1);
                    break;
                }
                if (pPackage->unknown022 & 1)
                {
                    if (!pPlayer->IsPlayerFollower(apActor))
                    {
                        int iMaxFollowers = (int)iNumberActorsAllowedToFollowPlayer_uValue_str;
                        if (pPlayer->GetNumberOfFollowers() < iMaxFollowers)
                            CurrentPackage.pPackage->SetWaiting(false);
                    }
                    break;
                }
                if (pPackage->PackData_cPackType == 0x1c)
                    break;
                if (pPackage->PackData_cPackType == 1)
                {
                    int iValue = pPackage->pPackTarg->GetTargValue();
                    if (!(apActor->GetDistanceSqFromReference(pTarget, false, false, true) > (float)iValue * (float)iValue))
                        AddToProcedureIndexRunning(apActor, 1);
                    break;
                }
                pPackage->pPackTarg->GetTargValue();
                AddToProcedureIndexRunning(apActor, 1);
                break;
            case 7:
            {
                int iSubType = CurrentPackage.pPackage->PackData_cPackType;
                if (iSubType == 1 || iSubType == 2 || iSubType == 7 || iSubType == 22)
                    ProcessEscort_Low(apActor);
                break;
            }
            case 52:
                ProcessCustom(apActor, bNewPackage, false, appTimer_fDelta);
                break;
            case 55:
                ProcessCustom(apActor, bNewPackage, true, appTimer_fDelta);
                break;
            }
        }

        if ((int)apActor->GetCurrentProcessType() == 3 && CurrentPackage.pPackage)
        {
            int iDoneProcType = CurrentPackage.pPackage->ePROCEDURE_TYPE;
            if (Procedure_Action[iDoneProcType][GetProcedureIndexRunning()] == 55)
        {
            if ((ucLowProcessFlags & 0x20) == 0)
            {
                PackageDone(apActor, CurrentPackage.pPackage);
                ucLowProcessFlags |= 0x20;
            }
            ucLowProcessFlags &= ~4;
            if (CurrentPackage.pPackage && CurrentPackage.pPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EXPLORE_TRAVEL && !CurrentPackage.pPackage->IsActorAtLocation(apActor, false, -1.0f, false))
            {
                AddToProcedureIndexRunning(apActor, -1);
                return;
            }
            if (CurrentPackage.pPackage && CurrentPackage.pPackage->GetOncePerDay())
            {
                TESPackage* pOncePkg = CurrentPackage.pPackage;
                apActor->SetRunOnceExtraPackage(pOncePkg, (char)Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
            }
            if (CurrentPackage.pPackage && CurrentPackage.pPackage->GetIsCreated())
                apActor->EndInterruptPackage(false);
            if (pAcquireObject)
                ReleaseOwner((Owner*)pAcquireObject, 1);
            pAcquireObject = 0;
            ObjectstoAcquire* pobj;
            while (ObjectList.m_pkNext || ObjectList.m_item)
            {
                pobj = ObjectList.m_item;
                if (pobj)
                    ReleaseOwner((Owner*)pobj, 1);
                ObjectList.Remove(pobj, 0, 0);
            }
            if (CurrentPackage.pPackage && CurrentPackage.pPackage->packSched_PSData_iDuration == 0)
            {
                TESPackage* pSavedPackage = CurrentPackage.pPackage;
                CheckforNewPackage(apActor, true);
                if (pSavedPackage != CurrentPackage.pPackage)
                    SetProcedureIndexRunning(0);
            }
            }
        }
    }

    if (Actor_IsWaitingOnPath(apActor) && !bPathingFailed)
    {
        bSkippedTimeStampForPathing = true;
    }
    else
    {
        AIProcess* pAIProcess = apActor->pCurrentProcess;
        pAIProcess->fHourLastProcessed = AIProcess_fCurrentGameHour;
        pAIProcess->fTimeAdjustmentsMade = 0;
        pAIProcess->iDateLastProcessed = (AIProcess_iCurrentGameYear << 4 | (unsigned int)AIProcess_eCurrentGameMonth) << 9 | (signed char)AIProcess_cCurrentGameDay;
        bSkippedTimeStampForPathing = false;
    }
}
