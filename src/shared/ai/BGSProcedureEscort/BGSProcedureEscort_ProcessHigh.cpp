#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "ActorPackage.h"
#include "Setting.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <intrin.h>
#include <float.h>
#include "shared/HandleManager.h"
#include "types/BSNavmeshInfo.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/BSPathingCell.h"

// One high-process update of the escort procedure: keeps the escorted actors following, waits for them when they fall
// behind, completes the package at the goal, otherwise builds a path request to the goal, then sets the move mode.

class Actor;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class BGSAction;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

template<class T> struct BSTSmartPointerIntrusiveRefCount;

template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T0* apPtr) : pPtr(apPtr) { if (pPtr) pPtr->IncRef(); }
    BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(arPtr.pPtr) { if (pPtr) pPtr->IncRef(); }
    template<class U> BSTSmartPointer(const BSTSmartPointer<U, T1>& arPtr) : pPtr(arPtr.get()) { if (pPtr) pPtr->IncRef(); }
    ~BSTSmartPointer() { if (pPtr) pPtr->DecRef(); }
    const BSTSmartPointer& operator=(T0* apPtr);
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        if (arPtr.pPtr != pPtr)
        {
            T0* pOld = pPtr;
            if (arPtr.pPtr)
                arPtr.pPtr->IncRef();
            pPtr = arPtr.pPtr;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    // Q14: our own member for the release of the procedure's request (the game's code clears it the same way)
    void reset()
    {
        T0* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            pOld->DecRef();
        }
    }
    T0* get() const { return pPtr; }
    T0* operator->() const { return pPtr ? pPtr : 0; }
    operator T0*() const { return pPtr; }

    T0* pPtr;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingRequest
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    virtual int GetClassType() const;
    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            DeleteThis(1);
    }
    unsigned int uiRefCount;   // 0x8
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Start_Location_pNavMesh;
    uint64_t Start_Location_pNavMeshes;
    uint64_t Start_Location_spCell_pPtr;
    uint16_t Start_Location_usTriangle;
    uint8_t Start_Location_uiFlags;
    unsigned char bStartMoving : 1;   // 0x3b
    unsigned char bStopFirst : 1;
    uint32_t unk3c;
    float fStartSpeed;   // 0x40
    uint32_t unk44;
    float fGoalSpeed;   // 0x48
    uint32_t Goal_TargetPoint_y;
    uint32_t Goal_TargetPoint_z;
    float fMinSpeed;   // 0x54
    uint64_t unk58;
    uint64_t unk60;
    uint64_t Goal_Location_pNavMesh;
    uint64_t Goal_Location_pNavMeshes;
    uint64_t Goal_Location_spCell_pPtr;
    uint16_t Goal_Location_usTriangle;
    uint8_t Goal_Location_uiFlags;
    unsigned char ucSpeedFlags;   // 0x83
    uint32_t unk84;
    uint64_t unk88;
    float fPathLength;   // 0x90
    uint32_t unk94;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint16_t SearchParameters_uiRetryCount;
    unsigned short usFlags;   // 0xba
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t ActorAttributes_spLockData_pPtr;
    unsigned int uiFlags;   // 0xd8
    uint32_t unkdc;
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
    static void* operator new(size_t auiSize);
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t spDefaultParameters_pPtr;
    int iDistanceMode;   // 0x108
    float fDistances[4];   // 0x10c
    uint32_t unk11c;
    uint64_t OptionalStartArray_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
};

void* AllocateDefaultAlignedBytes(size_t auiSize);
inline void* PathingRequest::operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }

class TESPackage
{
public:
    bool GetIsCreated();
};

class AIProcess;

class TESForm
{
public:
    virtual void R000(); virtual void R001(); virtual void R002(); virtual void R003(); virtual void R004(); virtual void R005(); virtual void R006(); virtual void R007(); virtual void R008(); virtual void R009();
    virtual void R010(); virtual void R011(); virtual void R012(); virtual void R013(); virtual void R014(); virtual void R015(); virtual void R016(); virtual void R017(); virtual void R018(); virtual void R019();
    virtual void R020(); virtual void R021(); virtual void R022(); virtual void R023(); virtual void R024(); virtual void R025(); virtual void R026(); virtual void R027(); virtual void R028(); virtual void R029();
    virtual void R030(); virtual void R031(); virtual void R032(); virtual void R033(); virtual void R034(); virtual void R035(); virtual void R036(); virtual void R037(); virtual void R038(); virtual void R039();
    virtual void R040(); virtual void R041(); virtual void R042(); virtual void R043(); virtual void R044(); virtual void R045(); virtual void R046(); virtual void R047(); virtual void R048(); virtual void R049();
    virtual void R050(); virtual void R051(); virtual void R052(); virtual void R053(); virtual void R054(); virtual void R055(); virtual void R056(); virtual void R057(); virtual void R058(); virtual void R059();
    virtual void R060(); virtual void R061(); virtual void R062(); virtual void R063(); virtual void R064(); virtual void R065(); virtual void R066(); virtual void R067(); virtual void R068(); virtual void R069();
    virtual void R070(); virtual void R071(); virtual void R072(); virtual void R073(); virtual void R074(); virtual void R075(); virtual void R076(); virtual void R077(); virtual void R078(); virtual void R079();
    virtual void R080(); virtual void R081(); virtual void R082(); virtual void R083(); virtual void R084(); virtual void R085(); virtual void R086(); virtual void R087(); virtual void R088(); virtual void R089();
    virtual void R090(); virtual void R091(); virtual void R092(); virtual void R093(); virtual void R094(); virtual void R095(); virtual void R096(); virtual void R097(); virtual void R098(); virtual void R099();
    virtual void R100(); virtual void R101(); virtual void R102(); virtual void R103(); virtual void R104(); virtual void R105(); virtual void R106(); virtual void R107(); virtual void R108(); virtual void R109();
    virtual void R110(); virtual void R111(); virtual void R112(); virtual void R113(); virtual void R114(); virtual void R115(); virtual void R116(); virtual void R117(); virtual void R118(); virtual void R119();
    virtual void R120(); virtual void R121(); virtual void R122(); virtual void R123(); virtual void R124(); virtual void R125(); virtual void R126(); virtual void R127(); virtual void R128(); virtual void R129();
    virtual void R130(); virtual void R131(); virtual void R132(); virtual void R133(); virtual void R134(); virtual void R135(); virtual void R136(); virtual void R137(); virtual void R138(); virtual void R139();
    virtual void R140(); virtual void R141(); virtual void R142(); virtual void R143(); virtual void R144(); virtual void R145(); virtual void R146(); virtual void R147(); virtual void R148(); virtual void R149();
    virtual void R150(); virtual void R151(); virtual void R152(); virtual void R153(); virtual void R154(); virtual void R155(); virtual void R156(); virtual void R157(); virtual void R158(); virtual void R159();
    virtual void R160(); virtual void R161(); virtual void R162(); virtual void R163(); virtual void R164(); virtual void R165(); virtual void R166(); virtual void R167(); virtual void R168(); virtual void R169();
    virtual void R170(); virtual void R171(); virtual void R172(); virtual void R173(); virtual void R174(); virtual void R175(); virtual void R176(); virtual void R177(); virtual void R178(); virtual void R179();
    virtual void R180(); virtual void R181(); virtual void R182(); virtual void R183(); virtual void R184(); virtual void R185(); virtual void R186(); virtual void R187(); virtual void R188(); virtual void R189();
    virtual void R190(); virtual void R191(); virtual void R192(); virtual void R193(); virtual void R194(); virtual void R195(); virtual void R196(); virtual void R197(); virtual void R198();
    virtual float GetCurrentSpeed();
    virtual void R200(); virtual void R201(); virtual void R202(); virtual void R203(); virtual void R204(); virtual void R205(); virtual void R206(); virtual void R207(); virtual void R208(); virtual void R209();
    virtual void R210(); virtual void R211(); virtual void R212(); virtual void R213(); virtual void R214(); virtual void R215(); virtual void R216(); virtual void R217(); virtual void R218(); virtual void R219();
    virtual void R220(); virtual void R221(); virtual void R222(); virtual void R223(); virtual void R224(); virtual void R225(); virtual void R226(); virtual void R227(); virtual void R228(); virtual void R229();
    virtual void R230(); virtual void R231(); virtual void R232(); virtual void R233(); virtual void R234(); virtual void R235(); virtual void R236(); virtual void R237(); virtual void R238(); virtual void R239();
    virtual void R240(); virtual void R241(); virtual void R242(); virtual void R243(); virtual void R244(); virtual void R245(); virtual void R246(); virtual void R247(); virtual void R248();
    virtual void InterruptSitSleep();
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;   // 0x10
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;   // 0x1a
    uint8_t unk1b;
    uint32_t unk1c;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    RefrHandle GetHandle();
private:
    friend class BGSProcedureEscort;
    static TESObjectREFR* pPlayerRefr;
};

class ActorState
{
public:
    virtual void S000(); virtual void S001(); virtual void S002(); virtual void S003(); virtual void S004(); virtual void S005(); virtual void S006(); virtual void S007(); virtual void S008(); virtual void S009();
    virtual void S010(); virtual void S011(); virtual void S012(); virtual void S013(); virtual void S014(); virtual void S015(); virtual void S016(); virtual void S017(); virtual void S018(); virtual void S019();
    virtual void S020(); virtual void S021(); virtual void S022(); virtual void S023(); virtual void S024(); virtual void S025(); virtual void S026(); virtual void S027(); virtual void S028(); virtual void S029();
    virtual void S030(); virtual void S031(); virtual void S032(); virtual void S033(); virtual void S034(); virtual void S035();
    virtual int GetLifeState();
    uint32_t uiFlags;   // 0x130 in the actor
    uint32_t unk0c;

    unsigned short GetMoveModeForMaxSpeed(unsigned char aucSpeed);
};

class Actor : public TESObjectREFR
{
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    ActorState actorState;   // 0x128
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
    uint64_t pSinksA_pBuffer;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    AIProcess* pCurrentProcess;   // 0x300

    bool IsInSittingSleepingState(bool abIncludeTransitions);
    bool IsFollowing(Actor* apActor);
    void ClearLookAtTarget();
    void StopMoving(float afDelta);
    void InitiateMovementBlockedPackage();
    bool GetRequiresIdleStop() const;
    bool GetMoving() const;
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, const NiPoint3& arGoal, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid, bool abFlag);
};

class AIProcess
{
public:
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    uint64_t pHigh;
    uint64_t unk18;
    TESPackage* pRunningPackage;   // 0x20
    void ClearDefaultHeadTrackTarget(Actor* apActor);
    void ClearActionHeadTrackTarget(Actor* apActor, bool abFlag);
    void SetCurrentActionComplete(bool abComplete);
    void SetUpdateEditorDeadActorModel(bool abUpdate);
    bool StopCurrentIdle(Actor& arActor, bool abA, bool abB);
    ActorPackage* GetActorPackageThatIsRunning();
    int CalculateMoveMode(Actor* apActor, float afA, float afB, float afC, bool abA, bool abB);
    void SetActorsAnimation(Actor* apActor, int aiMoveMode, bool abFlag);
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arPoint, TESObjectCELL* apCell, TESWorldSpace* apWorld);
};


class BGSDeferredPathHelper
{
public:
    bool CheckAndSetDeferredPath(Actor& arActor);
    bool BuildDeferredPath(Actor& arActor, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest, float afDelay, bool abFlag);
};

class IAIWorldLocation
{
public:
    virtual void G000(); virtual void G001(); virtual void G002(); virtual void G003(); virtual void G004();
    virtual bool IsReached(Actor* apActor);
    virtual float GetSpeedValue();
    virtual const NiPoint3& GetPosition();
    virtual TESObjectCELL* GetCell();
    virtual TESWorldSpace* GetWorldSpace();
    virtual void G010();
    virtual float GetRadius();
    virtual void G012();
    virtual bool HasSpeed();
    virtual bool AllowRun();
    virtual float GetMinSpeed();
    virtual void G016(); virtual void G017(); virtual void G018();
    virtual bool IsReady();
};

struct ProcedureParam
{
    uint64_t unk00;
    bool bUnk0 : 1;   // 0x8
    bool bValue : 1;
    uint8_t unk09;
    uint16_t unk0a;
    uint32_t unk0c;
    float value;
};

class IPackageDataBase
{
public:
    virtual void V00();
};

class IPackageDataAIWorldLocationHandle : public IPackageDataBase, public ProcedureParam
{
};

class TESQuest;
struct BGSProcessParams
{
    Actor* pActor;
    TESQuest* pQuest;
    void* key;   // 0x10
    void* pPackage;   // 0x18
};

struct EscortUpdate
{
    Actor* pActor;
    void* pPackage;
};

class BGSProcedureEscortExecState
{
public:
    virtual void E00();
    virtual void OnGoalReached(const EscortUpdate& arUpdate);
    IAIWorldLocation* pDestination;   // 0x8
    BSTArray<ActorHandle, BSTArrayHeapAllocator> escorted;   // 0x10
    BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x28
    BGSDeferredPathHelper DeferredPathHelper;   // 0x30
    uint8_t unk31;
    uint16_t unk32;
    uint32_t unk34;
    uint64_t DeferredPathHelper_spRequest;
    uint64_t unk40;
    uint64_t spMeToGoalRequest;
    uint64_t spEscortedToGoalRequest;
    uint64_t spMeToGoalMessageQueue;
    uint64_t spEscortedToGoalMessageQueue;
    float fStartStopDelay;   // 0x68
    float WaitEventTime;   // 0x6c
    float fDistEscorterToGoal;   // 0x70
    float fDistEscortedToGoal;   // 0x74
    bool bInitialized;   // 0x78
    bool bPreferPreferredPath;   // 0x79
    bool bWaitingForEscortedActors;   // 0x7a
    bool bEscorterArrived;   // 0x7b
    bool bSucceeded;   // 0x7c
};

class BGSProcessContext
{
public:
    void SetNodeFailed();
    BGSProcessParams& rParams;
    BGSProcedureEscortExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

ProcedureParam* BGSProcedureBase_ParameterArray_GetParam_2(const void* apParameters, int aiIndex, void* apKey);
class BGSProcedureBase
{
public:
    struct ParameterArray
    {
        uint64_t pData;
        ProcedureParam* GetParam(int aiIndex, void* apKey) const { return BGSProcedureBase_ParameterArray_GetParam_2(this, aiIndex, apKey); }
    };
    virtual void B000(); virtual void B001(); virtual void B002(); virtual void B003(); virtual void B004(); virtual void B005(); virtual void B006(); virtual void B007(); virtual void B008();
    virtual void Reset(BGSProcessContext& arContext) const;
    static bool MountOrDismountHorse(BGSProcessContext& arContext, bool abRide);
    ParameterArray parameters;   // 0x8
};

class BGSProcedureEscort : public BGSProcedureBase
{
protected:
    bool ShouldWaitForEscortTarget(BGSProcessContext& arContext, Actor* apActor, Actor* apEscortedActor, BSPathingLocation& goalLoc, float afGoalRadius, float afWaitDistance, bool* abSlowDownOut, bool* apbResultAvailable, float* apfDistEscorterToGoal, float* apfDistEscortedToGoal) const;
    void CreateFollower(Actor& arEscorted, Actor& arActor, IPackageDataAIWorldLocationHandle* apLocation, TESPackage* apPackage, float afA, float afB, bool abRide) const;
    void ProcessHigh(BGSProcessContext& arContext) const;
};

class ActionInput
{
public:
    enum ACTIONPRIORITY { kPriorityNormal = 2 };
    struct Data
    {
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };
    virtual ~ActionInput();
protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);
public:
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data ActionData;
};

class TESIdleForm;
struct ActionOutput
{
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) : ActionInput(aePriority, apSource, apAction, apTarget, aData), uiFlags(0) {}
    virtual ~BGSActionData() {}
    unsigned int uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData) : BGSActionData(aePriority, apSource, apAction, apTarget, aData) {}
    virtual bool DoIt();
};

namespace TESObjectREFR_Events
{
    void SendEscortWaitStart(const NiPointer<TESObjectREFR>& arRef);
    void SendEscortWaitStop(const NiPointer<TESObjectREFR>& arRef);
}

namespace BGSAnimationSystemUtils
{
    bool RunActionOnActor(Actor& arActor, TESActionData& arData, bool abFlag);
}

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern BGSAIOperationsMeter* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern ActorHandle hPlayer_2;
extern float appTimer_fDelta;
extern float AITimer_fTimer;
extern float fAIEscortStartStopDelayTime_uValue_str;
extern TESObjectREFR* ActionEscortWaitDO_SC_pForm;
extern const float real_42c80000;
extern const float real_7f7fffff;
extern const float real_3f800000;
extern const float real_00800000;
extern const float real_437a0000;
extern const float real_40000000;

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

template<class T, class TManager>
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
    // The game's body of this look-up (the same template is proven equal to its kept copy for references); a stale handle is cleared.
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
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
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefrHandle* apHandle, NiPointer<TESObjectREFR>& arOut);
void BSTArray_Remove_Actor(BSTArray<ActorHandle, BSTArrayHeapAllocator>* apArray, uint32_t auiIndex, uint32_t auiCount);
void BGSProcessContext_SetNodeSucceeded(BGSProcessContext* apContext);
TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* apProcess);
bool Actor_IsPathingComplete(Actor* apActor);
bool Actor_IsWaitingOnPath(Actor* apActor);
bool Actor_IsPathing(Actor* apActor);
bool Actor_DidPathingFail(Actor* apActor);
void Actor_GetCurrentPathingRequest(Actor* apActor, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arOut);
int PathingRequestRotate_GetClassType();
int PathingRequestStopMoving_GetClassType();

// Q14: our own stand-in for the array's iterator (an empty base with a destructor keeps it in memory, as the game's code does)
struct IteratorBase
{
    ~IteratorBase() {}
};

struct HandleIterator : IteratorBase
{
    explicit HandleIterator(ActorHandle* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const HandleIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    void operator++() { ++pCurrent; }
    ActorHandle& operator*() const { return *pCurrent; }
    ActorHandle* pCurrent;
};

// Q14: our own stand-in for the running package's flag test
inline bool IsPackageFlagSet(const ActorPackage* apPackage, unsigned int auiBit)
{
    return (apPackage->iModifiedPackageFlag >> auiBit) & 1;
}

// Q14: our own scope for the thread's memory context (set while the path request is changed)
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

// Q14: Inferred inline handle lookup returning a smart pointer. The temporary is constructed after GetHandle.
static inline NiPointer<TESObjectREFR> ResolveEscortActor(const RefrHandle& actorHandle)
{
    NiPointer<TESObjectREFR> result;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(actorHandle, result);
    return result;
}

// src: PC_PDB_2019 0x1406cd7c0
// Q14: Parameter 9 uses the observed bit at offset 8. Keep its null check before the flag test.
// Use the state member directly for the readiness test and removal, and the array reference for the iterator.
void BGSProcedureEscort::ProcessHigh(BGSProcessContext& arContext) const
{
    Actor* pActor = arContext.rParams.pActor;
    BGSProcedureEscortExecState& state = arContext.rExecState;
    int lifeState = pActor->actorState.GetLifeState();
    if (pActor->IsInSittingSleepingState(false))
        pActor->InterruptSitSleep();
    else if (lifeState != 0)
        return;

    BSTArray<ActorHandle, BSTArrayHeapAllocator>& escorted = state.escorted;
    uint32_t playerIndex = 0xFFFFFFFF;
    for (uint32_t i = 0; i < escorted.size && playerIndex == 0xFFFFFFFF; ++i)
    {
        if (static_cast<ActorHandle*>(escorted.data)[i] == hPlayer_2)
            playerIndex = i;
    }
    bool bforceWalkForEscortedActor = playerIndex != 0xFFFFFFFF;

    if (0.0f < state.fStartStopDelay && !(state.spRequest && 0.0f < state.spRequest->fPathLength && Actor_IsPathingComplete(pActor)))
    {
        state.fStartStopDelay -= appTimer_fDelta;
    }
    else if (!Actor_IsWaitingOnPath(pActor))
    {
        AIProcess* pProcess = pActor->pCurrentProcess;
        if (!pProcess)
            return;
        TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(pProcess);
        if (!state.bInitialized)
            Reset(arContext);
        if (state.pDestination && state.pDestination->IsReady() && state.bInitialized && state.escorted.size != 0)
        {
            bool bmovementBlocked = false;
            {
            state.DeferredPathHelper.CheckAndSetDeferredPath(*pActor);
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest;
            Actor_GetCurrentPathingRequest(pActor, spcurrentRequest);
            bool bcurrentIsOurs = spcurrentRequest == state.spRequest;
            pProcess->ClearDefaultHeadTrackTarget(pActor);
            pProcess->ClearActionHeadTrackTarget(pActor, false);
            pActor->ClearLookAtTarget();
            Pathing* pPathing = BSTSingletonSDMBase_pinstanceS_Pathing;
            BSPathingLocation goalLoc = pPathing->MakePathingLocation(state.pDestination->GetPosition(), state.pDestination->GetCell(), state.pDestination->GetWorldSpace());
            const BGSProcedureBase::ParameterArray* params = &parameters;

            ProcedureParam* pParam = params->GetParam(3, arContext.rParams.key);
            float fwaitDistance = pParam ? pParam->value : 0.0f;
            pParam = params->GetParam(4, arContext.rParams.key);
            float ffollowMin = pParam ? pParam->value : state.pDestination->GetRadius();
            pParam = params->GetParam(5, arContext.rParams.key);
            float ffollowMax = pParam ? pParam->value : state.pDestination->GetRadius() + real_42c80000;

            float fminDist = real_7f7fffff;
            bool bpathDistancesComputed = false;
            uint32_t index = 0;
            HandleIterator iter(escorted.size == 0 ? 0 : static_cast<ActorHandle*>(escorted.data));
            HandleIterator end(escorted.size == 0 ? 0 : static_cast<ActorHandle*>(escorted.data) + escorted.size);
            for (; iter != end; ++iter)
            {
                ActorHandle handle = *iter;
                NiPointer<Actor> spescortedActor;
                ActorHandleManager::GetSmartPointer(handle, spescortedActor);
                if (!spescortedActor)
                {
                    BSTArray_Remove_Actor(&state.escorted, index, 1);
                    break;
                }
                bool bdeleted = (spescortedActor->iFormFlags >> 11) & 1;
                if (!bdeleted)
                {
                    if (spescortedActor != TESObjectREFR::pPlayerRefr)
                    {
                        AIProcess* pEscortedProcess = spescortedActor->pCurrentProcess;
                        if (!pEscortedProcess || !pEscortedProcess->pRunningPackage || !pEscortedProcess->pRunningPackage->GetIsCreated() || !spescortedActor->IsFollowing(pActor))
                        {
                            ProcedureParam* pLoc = params->GetParam(2, arContext.rParams.key);
                            IPackageDataAIWorldLocationHandle* pLocation = pLoc ? static_cast<IPackageDataAIWorldLocationHandle*>(pLoc) : 0;
                            ProcedureParam* pRide = params->GetParam(6, arContext.rParams.key);
                            bool bride = pRide ? pRide->bValue : false;
                            CreateFollower(*spescortedActor, *pActor, pLocation, pPackage, ffollowMin, ffollowMax, bride);
                        }
                    }
                    float fdistEscortedToGoal = FLT_MAX;
                    bool bslowDown;
                    float fgoalRadius = state.pDestination->GetRadius();
                    bool bresultAvailable = false;
                    bool bwait = ShouldWaitForEscortTarget(arContext, pActor, spescortedActor, goalLoc, fgoalRadius, fwaitDistance, &bslowDown, &bresultAvailable, &state.fDistEscorterToGoal, &fdistEscortedToGoal);
                    if (bresultAvailable)
                    {
                        bpathDistancesComputed = true;
                        if (fminDist >= fdistEscortedToGoal)
                            fminDist = fdistEscortedToGoal;
                        if (state.bWaitingForEscortedActors != bwait)
                        {
                            NiPointer<TESObjectREFR> spthis = ResolveEscortActor(pActor->GetHandle());

                            if (bwait)
                            {
                                state.WaitEventTime = AITimer_fTimer;
                                TESObjectREFR_Events::SendEscortWaitStart(spthis);
                            }
                            else
                            {
                                TESObjectREFR_Events::SendEscortWaitStop(spthis);
                            }
                            state.bWaitingForEscortedActors = bwait;
                        }
                    }
                }
                ++index;
            }
            if (bpathDistancesComputed)
            {
                state.fDistEscortedToGoal = fminDist;
                state.fStartStopDelay = fAIEscortStartStopDelayTime_uValue_str;
            }

            if (!state.bEscorterArrived)
            {
                int type = spcurrentRequest ? spcurrentRequest->GetClassType() : PathingRequestStopMoving_GetClassType();
                bool bstopping = type == PathingRequestStopMoving_GetClassType() || type == PathingRequestRotate_GetClassType();
                if (bcurrentIsOurs)
                {
                    if (Actor_IsPathingComplete(pActor) && !bstopping)
                    {
                        if (state.pDestination->IsReached(pActor))
                        {
                            state.bEscorterArrived = true;
                        }
                        else
                        {
                            MemoryContextScope context(0x4a);
                            state.spRequest.reset();
                        }
                    }
                    else if (Actor_DidPathingFail(pActor))
                    {
                        MemoryContextScope context(0x4a);
                        state.spRequest.reset();
                        bmovementBlocked = true;
                        pActor->InitiateMovementBlockedPackage();
                    }
                }
            }
            if (bmovementBlocked)
            {
            }
            else if (state.bEscorterArrived && !state.bWaitingForEscortedActors)
            {
                EscortUpdate cleanUpContext = { arContext.rParams.pActor, arContext.rParams.pPackage };
                state.OnGoalReached(cleanUpContext);
                state.bSucceeded = true;
                pProcess->SetCurrentActionComplete(true);
                BGSProcessContext_SetNodeSucceeded(&arContext);
            }
            else
            {
                if (pActor->GetRequiresIdleStop())
                    pActor->pCurrentProcess->StopCurrentIdle(*pActor, false, true);
                if (state.bWaitingForEscortedActors && state.spRequest)
                {
                    if (Actor_IsPathing(pActor))
                    {
                        int type = state.spRequest->GetClassType();
                        if (type != PathingRequestStopMoving_GetClassType() && type != PathingRequestRotate_GetClassType())
                            pActor->StopMoving(real_3f800000);
                    }
                    else if (Actor_IsPathingComplete(pActor) && escorted.size > 0)
                    {
                        NiPointer<Actor> spescorted;
                        ActorHandleManager::GetSmartPointer(*static_cast<ActorHandle*>(state.escorted.data), spescorted);
                        if (spescorted)
                        {
                            if (!(state.WaitEventTime - AITimer_fTimer > 0.0f))
                            {
                                pParam = params->GetParam(15, arContext.rParams.key);
                                float fmin = pParam ? pParam->value : 0.0f;
                                pParam = params->GetParam(16, arContext.rParams.key);
                                float fmax = pParam ? pParam->value : 0.0f;
                                state.WaitEventTime = BSRandom::Float(fmin, fmax) + AITimer_fTimer;
                                BGSAction* pAction = (ActionEscortWaitDO_SC_pForm && ActionEscortWaitDO_SC_pForm->formType == 6) ? reinterpret_cast<BGSAction*>(ActionEscortWaitDO_SC_pForm) : 0;
                                if (pAction)
                                {
                                    ActionInput::Data data;
                                    data.fData = 0.0f;
                                    ActionInput::Data* ppData[1] = { &data };
                                    TESActionData waitActionData((ActionInput::ACTIONPRIORITY)2, pActor, pAction, spescorted, *ppData[0]);
                                    BGSAnimationSystemUtils::RunActionOnActor(*pActor, waitActionData, false);
                                }
                            }
                        }
                    }
                    state.fStartStopDelay = fAIEscortStartStopDelayTime_uValue_str;
                    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
                    Actor_GetCurrentPathingRequest(pActor, sprequest);
                    state.spRequest = static_cast<PathingRequest*>(sprequest.get());
                    return;
                }
                pProcess->SetUpdateEditorDeadActorModel(bforceWalkForEscortedActor);
                if (!state.bEscorterArrived && !(bcurrentIsOurs && Actor_IsPathing(pActor)))
                {
                    if (pActor->IsInSittingSleepingState(false))
                    {
                        pActor->InterruptSitSleep();
                    }
                    else if (!state.bWaitingForEscortedActors)
                    {
                        pParam = params->GetParam(6, arContext.rParams.key);
                        bool bride = pParam ? pParam->bValue : false;
                        if (!MountOrDismountHorse(arContext, bride) && BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->CheckAndLogPermissionForPathing())
                        {
                            MemoryContextScope context(0x4a);
                            BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest(new PathingRequest);
                            {
                                BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> bsspRequest(sprequest);
                                pActor->BuildRequest(bsspRequest, state.pDestination->GetPosition(), state.pDestination->GetCell(), state.pDestination->GetWorldSpace(), state.pDestination->GetRadius(), 0, false);
                            }
                            if (bforceWalkForEscortedActor)
                                sprequest->uiFlags |= 0x80;
                            else
                                sprequest->uiFlags &= ~0x80;
                            if (state.bPreferPreferredPath)
                                sprequest->usFlags |= 8;
                            else
                                sprequest->usFlags &= ~8;
                            if (state.pDestination->HasSpeed())
                            {
                                float fspeed = state.pDestination->GetSpeedValue();
                                float fminSpeed = state.pDestination->GetMinSpeed();
                                sprequest->ucSpeedFlags &= ~8;
                                sprequest->ucSpeedFlags |= 4;
                                sprequest->fGoalSpeed = fspeed;
                                if (fminSpeed != real_00800000)
                                    sprequest->fMinSpeed = fminSpeed;
                            }
                            bool ballowRun = state.pDestination->AllowRun();
                            sprequest->ucSpeedFlags &= ~3;
                            sprequest->ucSpeedFlags |= ballowRun ? 1 : 2;
                            state.fStartStopDelay = fAIEscortStartStopDelayTime_uValue_str;
                            pParam = params->GetParam(9, arContext.rParams.key);
                            unsigned char ucParamFlag = pParam ? (reinterpret_cast<const uint8_t*>(pParam)[8] >> 1) : 0;
                            if (pParam && (ucParamFlag & 1))
                            {
                                ProcedureParam* pA = params->GetParam(10, arContext.rParams.key);
                                ProcedureParam* pB = params->GetParam(11, arContext.rParams.key);
                                ProcedureParam* pC = params->GetParam(12, arContext.rParams.key);
                                ProcedureParam* pD = params->GetParam(13, arContext.rParams.key);
                                if (pA && pB && pC && pD)
                                {
                                    sprequest.pPtr->iDistanceMode = 1;
                                    sprequest.pPtr->fDistances[0] = pA->value;
                                    sprequest.pPtr->fDistances[1] = pB->value;
                                    sprequest.pPtr->fDistances[2] = pC->value;
                                    sprequest.pPtr->fDistances[3] = pD->value;
                                }
                            }
                            if (pActor->GetMoving())
                            {
                                sprequest->fStartSpeed = pActor->GetCurrentSpeed();
                                sprequest->bStopFirst = false;
                                sprequest->bStartMoving = true;
                            }
                            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spdeferred(sprequest);
                            if (state.DeferredPathHelper.BuildDeferredPath(*pActor, spdeferred, real_3f800000, false))
                                state.spRequest = sprequest;
                        }
                    }
                }
            }
            }
            if (bmovementBlocked)
                return;
        }
        else
        {
            arContext.SetNodeFailed();
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurrentRequest;
            Actor_GetCurrentPathingRequest(pActor, spcurrentRequest);
            if (!Actor_IsPathingComplete(pActor) && spcurrentRequest == state.spRequest)
                pActor->StopMoving(real_3f800000);
        }
    }
    else
    {
        state.DeferredPathHelper.CheckAndSetDeferredPath(*pActor);
    }

    AIProcess* pProcess = arContext.rParams.pActor->pCurrentProcess;
    if (!pProcess)
        return;
    ActorPackage* pRunning = pProcess->GetActorPackageThatIsRunning();
    const BGSProcedureBase::ParameterArray* params = &parameters;
    ProcedureParam* pParam = params->GetParam(8, arContext.rParams.key);
    float fslowDist = pParam ? pParam->value : real_437a0000;
    bool bforceWalkEscorted = bforceWalkForEscortedActor && state.fDistEscorterToGoal - state.fDistEscortedToGoal > fslowDist;
    pParam = params->GetParam(14, arContext.rParams.key);
    float frunDist = pParam ? pParam->value : 0.0f;
    bool bforceRun = bforceWalkForEscortedActor && frunDist > 0.0f && state.fDistEscortedToGoal - state.fDistEscorterToGoal > frunDist;
    float fspeed = state.pDestination ? state.pDestination->GetRadius() : 0.0f;
    int moveMode = pProcess->CalculateMoveMode(pActor, 0.0f, fspeed, fspeed * real_40000000, false, false);
    if (bforceWalkEscorted)
        moveMode = (moveMode & ~0x40) | 0x80;
    else if (bforceRun)
        moveMode = (moveMode & ~0x80) | 0x40;
    else
    {
        if (pRunning && IsPackageFlagSet(pRunning, 13))

        {
            moveMode = pActor->actorState.GetMoveModeForMaxSpeed(pRunning->ucPreferredSpeed);
        }
        else
        {
            bool bforceRunState = (pActor->actorState.uiFlags >> 29) & 1;
            if (bforceRunState)
                moveMode = (moveMode & ~0x40) | 0x80;
        }
    }
    pProcess->SetActorsAnimation(pActor, moveMode, false);
}
