// Functions of shared/ai/BGSProcedureActivate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <float.h>
#include <math.h>
#include "shared/HandleManager.h"
#include "ActorPackage.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingSpline.h"
#include "types/BGSDeferredPathHelper.h"
#include "enums/SIT_SLEEP_STATE.h"

// @f4 0x1406c4630  shared/ai/BGSProcedureActivate.cpp:599
namespace ns_BGSProcedureActivateExecState_ProcessHigh {
// One high-process update of the activate procedure: resolves the target, exits power armor or mounts when needed,
// paths to furniture or to the target, then uses the furniture or activates the target and advances.

class TESObjectREFR;
class Actor;
class TESBoundObject;
class TESWorldSpace;
class TESIdleForm;
class BSPathingAvoidNodeArray;
class AIProcess;

// The engine's typed handle: a copy constructor of its own, so it is passed through a copy in memory.
template<class T, class THandle> class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arRhs) { this->iBits = arRhs.iBits; }
    bool operator!=(const BSPointerHandle& arRhs) const { return this->iBits != arRhs.iBits; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void R001(); virtual void R002(); virtual void R003(); virtual void R004(); virtual void R005(); virtual void R006(); virtual void R007(); virtual void R008(); virtual void R009(); virtual void R010();
    virtual void R011(); virtual void R012(); virtual void R013(); virtual void R014(); virtual void R015(); virtual void R016(); virtual void R017(); virtual void R018(); virtual void R019(); virtual void R020();
    virtual void R021(); virtual void R022(); virtual void R023(); virtual void R024(); virtual void R025(); virtual void R026(); virtual void R027(); virtual void R028(); virtual void R029(); virtual void R030();
    virtual void R031(); virtual void R032(); virtual void R033(); virtual void R034(); virtual void R035(); virtual void R036(); virtual void R037(); virtual void R038(); virtual void R039(); virtual void R040();
    virtual void R041(); virtual void R042(); virtual void R043(); virtual void R044(); virtual void R045(); virtual void R046(); virtual void R047(); virtual void R048(); virtual void R049(); virtual void R050();
    virtual void R051(); virtual void R052(); virtual void R053(); virtual void R054(); virtual void R055(); virtual void R056(); virtual void R057(); virtual void R058(); virtual void R059(); virtual void R060();
    virtual void R061(); virtual void R062(); virtual void R063(); virtual void R064(); virtual void R065(); virtual void R066(); virtual void R067(); virtual void R068(); virtual void R069(); virtual void R070();
    virtual void R071(); virtual void R072(); virtual void R073(); virtual void R074(); virtual void R075(); virtual void R076(); virtual void R077(); virtual void R078(); virtual void R079(); virtual void R080();
    virtual void R081(); virtual void R082(); virtual void R083(); virtual void R084(); virtual void R085(); virtual void R086(); virtual void R087(); virtual void R088(); virtual void R089(); virtual void R090();
    virtual void R091(); virtual void R092(); virtual void R093(); virtual void R094(); virtual void R095(); virtual void R096(); virtual void R097(); virtual void R098(); virtual void R099(); virtual void R100();
    virtual void R101(); virtual void R102(); virtual void R103(); virtual void R104(); virtual void R105(); virtual void R106(); virtual void R107(); virtual void R108(); virtual void R109(); virtual void R110();
    virtual void R111(); virtual void R112(); virtual void R113(); virtual void R114(); virtual void R115(); virtual void R116(); virtual void R117(); virtual void R118(); virtual void R119(); virtual void R120();
    virtual void R121(); virtual void R122(); virtual void R123(); virtual void R124(); virtual void R125(); virtual void R126(); virtual void R127(); virtual void R128(); virtual void R129(); virtual void R130();
    virtual void R131(); virtual void R132(); virtual void R133(); virtual void R134(); virtual void R135(); virtual void R136(); virtual void R137(); virtual void R138(); virtual void R139(); virtual void R140();
    virtual void R141(); virtual void R142(); virtual void R143(); virtual void R144(); virtual void R145(); virtual void R146(); virtual void R147(); virtual void R148(); virtual void R149(); virtual void R150();
    virtual void R151(); virtual void R152(); virtual void R153(); virtual void R154(); virtual void R155(); virtual void R156(); virtual void R157(); virtual void R158(); virtual void R159(); virtual void R160();
    virtual void R161(); virtual void R162(); virtual void R163(); virtual void R164(); virtual void R165(); virtual void R166(); virtual void R167(); virtual void R168(); virtual void R169(); virtual void R170();
    virtual void R171(); virtual void R172(); virtual void R173(); virtual void R174(); virtual void R175(); virtual void R176(); virtual void R177(); virtual void R178(); virtual void R179(); virtual void R180();
    virtual void R181(); virtual void R182(); virtual void R183(); virtual void R184(); virtual void R185(); virtual void R186(); virtual void R187(); virtual void R188(); virtual void R189(); virtual void R190();
    virtual void R191();
    virtual bool IsActivationBlocked(bool abIgnoreLocked);
    virtual void R193(); virtual void R194(); virtual void R195(); virtual void R196(); virtual void R197(); virtual void R198(); virtual void R199(); virtual void R200(); virtual void R201(); virtual void R202();
    virtual void R203(); virtual void R204();
    virtual void UseFurniture(TESObjectREFR* apFurniture, unsigned int auiMarker);
    virtual void R206(); virtual void R207(); virtual void R208(); virtual void R209(); virtual void R210(); virtual void R211(); virtual void R212(); virtual void R213(); virtual void R214(); virtual void R215();
    virtual void R216(); virtual void R217(); virtual void R218(); virtual void R219(); virtual void R220(); virtual void R221(); virtual void R222(); virtual void R223(); virtual void R224(); virtual void R225();
    virtual void R226(); virtual void R227(); virtual void R228(); virtual void R229(); virtual void R230(); virtual void R231(); virtual void R232(); virtual void R233(); virtual void R234(); virtual void R235();
    virtual void R236(); virtual void R237(); virtual void R238(); virtual void R239(); virtual void R240(); virtual void R241(); virtual void R242(); virtual void R243(); virtual void R244(); virtual void R245();
    virtual void R246(); virtual void R247(); virtual void R248();
    virtual void InterruptSitSleep();
    virtual void R250(); virtual void R251(); virtual void R252(); virtual void R253();
    virtual bool IsFlyingOrLanding();
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;   // 0x10
    uint32_t iFormID;   // 0x14
    uint16_t usChangeFlags;   // 0x18
    uint8_t formType;   // 0x1a
    uint8_t unk1b;
    uint32_t unk1c;
};

class TESPackage
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t iPackFlags;   // 0x20
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsPerch() const;
    RefrHandle GetHandle();
    RefrHandle GetMarkerUser(uint32_t auiMarker, bool abFlag) const;

    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* pParentCell;   // 0xb8
    NiPoint3 angle;   // 0xc0
    uint32_t unkcc;
    NiPoint3 position;   // 0xd0
    uint32_t unkdc;
    TESBoundObject* pObjectReference;   // 0xe0
    uint64_t unke8;
    LOADED_REF_DATA* pLoadedData;   // 0xf0

    TESBoundObject* GetObjectReference() const { return pObjectReference; }
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    bool IsInitiallyDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
};

class ActorState
{
public:
    virtual void S000(); virtual void S001(); virtual void S002(); virtual void S003(); virtual void S004(); virtual void S005(); virtual void S006(); virtual void S007(); virtual void S008(); virtual void S009();
    virtual void S010(); virtual void S011(); virtual void S012(); virtual void S013(); virtual void S014(); virtual void S015(); virtual void S016(); virtual void S017(); virtual void S018(); virtual void S019();
    virtual void S020(); virtual void S021(); virtual void S022(); virtual void S023(); virtual void S024(); virtual void S025(); virtual void S026(); virtual void S027(); virtual void S028(); virtual void S029();
    virtual void S030(); virtual void S031(); virtual void S032(); virtual void S033(); virtual void S034();
    virtual void SetSitSleepState(uint32_t aeState);
    virtual uint32_t GetSitSleepState();
    uint32_t uiFlags;   // 0x130 in the actor
    uint32_t unk0c;
};

class Actor : public TESObjectREFR
{
public:
    void ClearPath();
    void InitiateMovementBlockedPackage();
    void InitiateLandingPackage(TESObjectREFR* apPerch, bool abA, bool abB, bool abC, bool abD);
    ActorHandle GetActorHandle();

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
    uint64_t pSinksA_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pPendingRegistersA_pBuffer;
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
    uint64_t pPendingUnregistersA_pBuffer;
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
    uint64_t unk2b0;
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
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
    uint64_t unk430;
    uint32_t PerkArrayLock_uiLock;
    uint32_t uiBoolBits;   // 0x43c
};

class AIProcess
{
public:
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    uint64_t pHigh;
    uint64_t unk18;
    uint64_t CurrentPackage_pPackage;
    uint64_t CurrentPackage_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t pCachedValues;
    uint64_t unk60;
    uint64_t ObjectList_m_item;
    uint64_t ObjectList_m_pkNext;
    uint64_t GenericLocationsList_m_item;
    uint64_t GenericLocationsList_m_pkNext;
    uint64_t pAcquireObject;
    uint64_t pSavedAcquireObject;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t pItemBeingUsed;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t pTargetFormList;
    uint64_t unkd0;
    uint32_t hIdleTarget_iBits;
    uint16_t sFormListNumb;
    uint8_t ucLowProcessFlags;
    unsigned char ucProcessLevel;   // 0xdf

    RefrHandle GetCurrentFurniture() const;
    RefrHandle GetOccupiedFurniture() const;
};

class BGSProcessParams
{
public:
    Actor* pActor;
    TESPackage* pPackage;
    uint64_t PackageData;
    uint64_t rActorPackage;
    uint64_t rVisitor;
    float fDeltaTime;   // 0x28
    uint32_t uiUpdateType;   // 0x2c
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    void*& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;

    Actor* GetActor() const { return rParams.pActor; }
    void SetNodeSucceeded();
    void SetNodeFailed();
};

struct BGSProcedureTargetContext
{
    BGSProcedureTargetContext(Actor* apActor, TESPackage* apPackage) : pActor(apActor), pPackage(apPackage) {}
    Actor* pActor;
    TESPackage* pPackage;
};

class IAITarget
{
public:
    virtual void T00();
    virtual void T01();
    virtual void T02();
    virtual void T03();
    virtual RefrHandle GetTarget(BGSProcedureTargetContext& arContext);
    virtual TESBoundObject* GetObject(BGSProcedureTargetContext& arContext);
    virtual uint32_t GetTargetType();
    virtual bool Accepts(BGSProcedureTargetContext& arContext, TESObjectREFR* apRef);
    virtual bool HasNextTarget();
    virtual void AdvanceTarget();
};

class IAIWorldLocation
{
public:
    virtual void L00();
    virtual void L01();
    virtual void L02();
    virtual bool IsWithinLocation(Actor* apActor) const;
    virtual void L04();
    virtual void L05();
    virtual float GetAngle() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual void L10();
    virtual float GetRadius() const;
    virtual void L12();
    virtual bool HasAngle() const;
};

extern __m128 DirectX_g_XMInfinity;

struct BSPathingGoal
{
    float fAngle;   // 0x0
    uint32_t TargetPoint_y;
    uint32_t TargetPoint_z;
    float fAngleTolerance;   // 0xc
    uint32_t Location_Location_x;
    uint32_t Location_Location_y;
    uint32_t Location_Location_z;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint16_t Location_usTriangle;
    uint8_t Location_uiFlags;
    union
    {
        struct
        {
            uint8_t uiGoalType : 2;   // 0x3b
            uint8_t uiAngleType : 2;
            uint8_t bFlag4 : 1;
        };
        uint8_t uiGoalFlagsRaw;
    };

    void SetGoalType(uint8_t auiType)
    {
        uiGoalType = auiType;
    }

    void SetGoalTypeDynamic(bool abExact)
    {
        uiGoalFlagsRaw &= 0xfc;
        uiGoalFlagsRaw |= abExact ? 1 : 2;
    }

    void SetGoalAngle(float afAngle, float afTolerance, float afDefaultTolerance)
    {
        uiAngleType = 1;
        fAngle = afAngle;
        if (afTolerance != afDefaultTolerance)
        {
            fAngleTolerance = afTolerance;
        }
    }

    void SetGoalAngle(float afAngle)
    {
        uiAngleType = 1;
        fAngle = afAngle;
    }
};

struct BSPathingLocation
{
    NiPoint3 Location;
    uint32_t unk0c;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    uint64_t spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    ~BSPathingLocation();

    void SetClientDataType(unsigned char aucType)
    {
        uiClientData = (uiClientData & ~3) | aucType;
    }
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual uint32_t GetClassType() const;
    long uiRefCount;   // 0x8
    uint32_t unk0c;
    BSPathingLocation Start;   // 0x10
    float fStartHeading;   // 0x40
    uint32_t unk44;
    BSPathingGoal goal;   // 0x48
    uint32_t unk84;
    uint64_t unk88;
    float fMaxSpeed;   // 0x90
    uint32_t unk94;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint16_t SearchParameters_uiRetryCount;
    uint16_t usFlags;   // 0xba
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t ActorAttributes_spLockData_pPtr;
    uint32_t uiFlags;   // 0xd8
    uint32_t unkdc;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t spDefaultParameters_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t OptionalStartArray_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint16_t unk138;
    bool bMaintainSpeedAtGoal;   // 0x13a
    uint8_t unk13b;
    uint32_t unk13c;

    void SetStartHeading(float afHeading)
    {
        fStartHeading = afHeading;
        Start.SetClientDataType(1);
    }
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
};

template<class T0> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T0* apObject) { if (apObject) _InterlockedIncrement(&apObject->uiRefCount); }
    static void Release(T0* apObject) { if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0) delete apObject; }
};

template<class T0, template<class> class T1> class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() { T1<T0>::Release(ptr); }
    BSTSmartPointer& operator=(T0* apObject)
    {
        if (apObject != ptr)
        {
            T0* pold = ptr;
            T1<T0>::Acquire(apObject);
            ptr = apObject;
            T1<T0>::Release(pold);
        }
        return *this;
    }
    T0* operator->() const { return ptr; }

    T0* ptr;   // 0x0
};
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> BSTSmartPointerPathingRequest;

struct BSPathingSolutionNode
{
    NiPoint3 pos;   // 0x0
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    NiPoint3 tangent;   // 0x38
    uint32_t unk44;
};

struct BSPathingSolution
{
    long uiRefCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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
    BSPathingSolutionNode* pNodes;   // 0x90
    uint64_t unk98;
    uint32_t uiNumNodes;   // 0xa0
};

struct Pathing
{
    BSPathingLocation MakePathingLocation(const NiPoint3&, TESObjectCELL*, TESWorldSpace*);
};


struct BSTSmartPointerPathingSolution;

class IMovementInterface
{
public:
    virtual void M00();
    virtual void GetCurrentRequest();
    virtual bool GetPathingSolution(BSTSmartPointerPathingSolution& arSolution);
};

class MovementControllerNPC
{
public:
    virtual void C00();
    virtual void C01();
    virtual void C02();
    virtual IMovementInterface* QueryInterface(char* apType);
};

struct BSTSmartPointerMovementController
{
    MovementControllerNPC* ptr;
};

struct ActivationCompletionInfo
{
    ActivationCompletionInfo(RefrHandle ahActor, RefrHandle ahTarget, uint32_t auiType) : hActor(ahActor), hTarget(ahTarget), uiType(auiType) {}
    RefrHandle hActor;
    RefrHandle hTarget;
    uint32_t uiType;
};


class BGSProcedureActivateExecState
{
public:
    void* vtable0;
    void* vtable8;
    void* vtable10;
    BGSDeferredPathHelper DeferredPathHelper;
    IAITarget* pActivateItem;
    TESBoundObject* pActivateObject;
    const IAIWorldLocation* pLocation;
    BSTSmartPointerPathingRequest spRequest;
    ActivationCompletionInfo* pCompletionInfo;
    int iNumToActivate;
    float fActivateAnimTimer;
    bool bActivateAnim;
    bool bLocationIsExactForFurniture;
    bool bCheckedIfCanMaintainSpeedAtGoal;
    bool bWalkingEnterFailed;
    bool bFailedPathingToFurniture;

protected:
    void SetLocationFromTarget(BGSProcessContext& arContext);
    void ProcessHigh(BGSProcessContext& arContext);
};

extern __declspec(thread) int etMemContextS;

// Q14: our own scope for the thread's memory context
struct AutoMemContext
{
    int previous;
    explicit AutoMemContext(int value) : previous(etMemContextS) { etMemContextS = value; }
    ~AutoMemContext() { etMemContextS = previous; }
};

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
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleManager;

template<class TManager> class BSPointerHandleSmartPointer;
// Q14: our own stand-in for the engine's handle smart pointer (the look-up fills the pointer when it is built)
template<class T, class TManager> class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, TManager> > : public NiPointer<T>
{
public:
    explicit BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(arHandle, *this);
    }
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<T, TManager>::GetSmartPointer(arHandle, *this);
    }
};
typedef BSPointerHandleSmartPointer<RefrHandleManager> RefrSmartPointer;

extern float fAIActivateReach_uValue_str;
extern float real_3f733333;
extern float fAIMarkerDestinationRadius_uValue_str;
extern float fAIMoveDistanceToRecalcFollowPath_uValue_str;
extern float fFurnitureMarkerAngleTolerance_uValue_str;
extern float fMaxFurnitureApproachAngleToMaintainSpeed_uValue_str;
extern const float DEG_TO_RAD_BGSProcedureActivate;
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern RefrHandle BSUntypedPointerHandle_21_5_hNull;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern TESObjectREFR* pPlayer_2;
extern char IMovementQueryPathingState_TypeString[];

extern const IAIWorldLocation* BGSAIWorldLocationPointRadius_Allocate(const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, float); // BGSAIWorldLocationPointRadius::Allocate
extern RefrHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR*); // CreateHandle
extern const IAIWorldLocation* BGSAIWorldLocationRefRadius_Allocate(const NiPointer<TESObjectREFR>&, float); // BGSAIWorldLocationRefRadius::Allocate
extern bool BGSDeferredPathHelper_BuildDeferredPath(BGSDeferredPathHelper*, Actor&, BSTSmartPointerPathingRequest&, float, bool); // BGSDeferredPathHelper::BuildDeferredPath
extern bool BGSDeferredPathHelper_CheckAndSetDeferredPath(BGSDeferredPathHelper*, Actor&); // BGSDeferredPathHelper::CheckAndSetDeferredPath
extern const BSTSmartPointerPathingRequest& BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2(BSTSmartPointerPathingRequest*, BSPathingRequest*);
extern BSPathingSpline* BSPathingSpline_ctor(BSPathingSpline*);
extern void BSPathingSpline_SetKeys_NiPoint3(BSPathingSpline*, const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&, bool);
extern void TESObjectREFR_Events_RegisterForFurniture(void*);
extern uint32_t TESObjectREFR_GetInventoryObjectCount(TESObjectREFR*, const TESBoundObject*);
extern bool TESObjectREFR_ActivateRef(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int, bool, bool, bool);
extern TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR*);
extern bool TESObjectREFR_GetMarkerUsed(TESObjectREFR*, uint32_t, bool);
extern uint32_t TESObjectREFR_SetFirstFreeMarkerUsed(TESObjectREFR*, Actor&, bool);
extern bool TESObjectREFR_IsFurniture(const TESObjectREFR*);
extern void BGSAIWorldLocationFactory_DestroySafe(const IAIWorldLocation*);
extern void BGSProcedureActivateExecState_AdvanceToNextTargetOrSetProcedureComplete(BGSProcedureActivateExecState*, BGSProcessContext&);
extern int GetAmountToTake(TESObjectREFR*, TESBoundObject*, int);
extern bool IsDogmeatFetching(Actor*, TESObjectREFR*, TESBoundObject*, int);
extern bool NeedToExitPowerArmorToUseTarget(Actor*, RefrHandle);
extern bool ShouldExitPowerArmor(Actor*, RefrHandle);
extern float GetAngleDelta_BGSProcedureActivate(float, float);
extern void BSPathingSpline_Interpolate(BSPathingSpline*, float, NiPoint3&);
extern uint32_t PathingRequestFlyLand_GetClassType();
extern bool PowerArmor_IsExitLocationClear(const Actor&, TESObjectREFR**);
extern void PowerArmor_SwitchFromPowerArmorStart(Actor&);
extern void AttachReference_RegisterSink(void*);
extern bool Actor_DoesFly(const Actor*);
extern int Actor_GetCurrentProcessType(const Actor*);
extern float Actor_GetNormalizedSpeedFromMoveMode(const Actor*, bool, bool);
extern bool Actor_IsTryingToEnterFurniture(const Actor*);
extern const BSTSmartPointerMovementController& Actor_QMovementControllerNPC(const Actor*);
extern void Actor_GetCurrentPathingRequest(Actor*, BSTSmartPointerPathingRequest&);
extern void Actor_BuildRequest_TESObjectCELL(Actor*, const BSTSmartPointerPathingRequest&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, BSPathingAvoidNodeArray*, bool);
extern void Actor_BuildRequest_BSPathingLocation(Actor*, const BSTSmartPointerPathingRequest&, BSPathingLocation&, float, BSPathingAvoidNodeArray*, bool);
extern bool Actor_IsPathingComplete(const Actor*);
extern bool Actor_IsWaitingOnPath(const Actor*);
extern bool Actor_IsPathing(const Actor*);
extern bool Actor_DidPathingFail(const Actor*);
extern bool Actor_InitiateMountPackage(Actor*, Actor*);
extern void Actor_InitiateClearPowerArmorExit(Actor*);
extern int Actor_GetProcessLevel(const Actor*);
extern bool Actor_SeatAvailableOnMount(const Actor*, const Actor*);
extern uint16_t ActorState_GetMoveModeForMaxSpeed(ActorState*, uint8_t);
extern bool ActorState_DoSetMoveMode(ActorState*, uint16_t);
extern void AIProcess_SetTarget(AIProcess*, Actor*, RefrHandle);
extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess*);
extern void AIProcess_SetTargetActivated(AIProcess*, bool);
extern bool AIProcess_FindSpecialIdletoPlay(AIProcess*, Actor&, int, TESBoundObject*, TESObjectREFR*);
extern void AIProcess_SetLastSeenLocation(AIProcess*, const NiPoint3&);
extern const NiPoint3* AIProcess_GetLastSeenLocation(const AIProcess*);
extern void AIProcess_SetActivationHeight(AIProcess*, float);
extern bool AIProcess_CanForceGreet(const AIProcess*, Actor*);
extern void AIProcess_SetActionHeadTrackTarget(AIProcess*, Actor*, TESObjectREFR*);
extern void AIProcess_ClearActionHeadTrackTarget(AIProcess*, Actor*, bool);
extern void AIProcess_ClearFurniture(AIProcess*, Actor&, int);
extern ActorPackage* AIProcess_GetActorPackageThatIsRunning(AIProcess*);
extern void AIProcess_ProcessGetUpOneHour(AIProcess*, Actor*);
extern void AIProcess_AlignToFurnitureAndAddPostAnimSitSleep(AIProcess*, Actor&);
extern const TESIdleForm* AIProcess_GetFurnitureIdle(const AIProcess*);
extern uint32_t AIProcess_GetFurnitureMarkerID(const AIProcess*);
extern void AIProcess_SetFurnitureMarkerID(AIProcess*, uint32_t);
extern const NiPoint3& AIProcess_GetFurnitureEntryPosition(const AIProcess*);
extern float AIProcess_GetFurnitureEntryAngle(const AIProcess*);
extern float AIProcess_GetFurnitureEntryFootstepDeltaTarget(const AIProcess*);
extern uint32_t AIProcess_GetFurnitureIndex(const AIProcess*);
extern bool AIProcess_CalculateFurnitureEntryPointandAnimation(AIProcess*, Actor&, bool);
extern void AIProcess_SetFurniture(AIProcess*, Actor&, RefrHandle);
extern void MemoryManager_Deallocate(void*, void*, bool);
extern void MemoryManager_UpdateInitState(char*, uint32_t*);
extern float NiPoint3_GetZAngleFromVector(const NiPoint3*);
extern void BSPathingLocation_dtor(BSPathingLocation*);
extern bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle(BSPathingLocation*);
extern void BSPathingSolution_dtor(BSPathingSolution*);
extern float IMovementState_GetMovementHeading(const ActorState*);
extern void BSPathingGoal_SetPointToFace(BSPathingGoal*, const NiPoint3&, float);

inline BSPathingLocation::~BSPathingLocation()
{
    BSPathingLocation_dtor(this);
}

struct BSTSmartPointerPathingSolution
{
    BSPathingSolution* ptr;
    BSTSmartPointerPathingSolution() : ptr(0) {}
    ~BSTSmartPointerPathingSolution()
    {
        BSPathingSolution* psolution = ptr;
        if (psolution)
        {
            if (_InterlockedDecrement(&psolution->uiRefCount) == 0)
            {
                BSPathingSolution_dtor(psolution);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, psolution, false);
            }
        }
    }
};

// Q14: our own aligned form of the shared point type; the game moves this temporary with aligned loads
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
};

// Q14: our own stand-in for the distance between two points (the game's aligned four-lane length)
static inline float ComputeDistance(const NiPoint3& a, const NiPoint3& b)
{
    AlignedPoint3A diff;
    diff.x = a.x - b.x;
    diff.y = a.y - b.y;
    diff.z = a.z - b.z;
    __m128 v = _mm_load_ps(&diff.x);
    v = _mm_mul_ps(v, v);
    __m128 t = _mm_shuffle_ps(v, v, 0x66);
    v = _mm_add_ss(v, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    v = _mm_add_ss(v, t);
    v = _mm_shuffle_ps(v, v, 0);
    __m128 s = _mm_sqrt_ps(v);
    __m128 res = _mm_and_ps(_mm_cmpneq_ps(s, DirectX_g_XMInfinity), s);
    return _mm_cvtss_f32(res);
}

// Q14: our own stand-in for a flag-word bit test (shifted then masked)
inline bool IsFlagBitSet(uint32_t auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

// Q14: our own stand-in for the actor's flag-bit test (a bit number, shifted then masked)
inline bool IsBoolBitSet(const Actor* apActor, unsigned int auiBit)
{
    return ((apActor->uiBoolBits >> auiBit) & 1) != 0;
}

inline Actor* AsActor(TESObjectREFR* apRef)
{
    return (apRef->formType == 0x41) ? static_cast<Actor*>(apRef) : 0;
}

// Q14: our own stand-in for the engine's handle getter on a counted reference (null handle for an uncounted one)
static RefrHandle GetRefHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3FF) == 0)
    {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apRef);
}

// src: PC_PDB_2019 0x1406c4630
void BGSProcedureActivateExecState::ProcessHigh(BGSProcessContext& arContext)
{
  Actor* pactor = arContext.rParams.pActor;
  AIProcess* pprocess = pactor->pCurrentProcess;
  if (!pprocess)
  {
    return;
  }

  bool bContinueIfBlocked = false;
  bool bUseMaxSpeed = false;
  TESPackage* ppackage = AIProcess_GetPackageThatIsRunning_2(pprocess);
  ActorPackage* pactorPkg = AIProcess_GetActorPackageThatIsRunning(pprocess);
  if (ppackage)
  {
    bContinueIfBlocked = ((ppackage->iPackFlags >> 2) & 1) != 0;
    bUseMaxSpeed = ((pactorPkg->iModifiedPackageFlag >> 13) & 1) != 0;
  }

  if (iNumToActivate <= 0)
  {
    arContext.SetNodeSucceeded();
    return;
  }

  BGSProcedureTargetContext targContext(pactor, arContext.rParams.pPackage);

  RefrHandle htarget = pActivateItem->GetTarget(targContext);
  RefrSmartPointer sptarget(htarget);

  bool bShouldExitPA = ShouldExitPowerArmor(pactor, htarget);
  if (!sptarget ||
    sptarget->IsDeleted() ||
    (sptarget->IsInitiallyDisabled() && !bShouldExitPA) ||
    (sptarget->pObjectReference == pActivateObject && sptarget->IsActivationBlocked(true)))
  {
    arContext.SetNodeFailed();
  }
  else if (bShouldExitPA || NeedToExitPowerArmorToUseTarget(pactor, htarget))
  {
    if (PowerArmor_IsExitLocationClear(*pactor, 0))
    {
      PowerArmor_SwitchFromPowerArmorStart(*pactor);
      if (bShouldExitPA)
      {
        iNumToActivate = 0;
      }
    }
    else
    {
      Actor_InitiateClearPowerArmorExit(pactor);
    }
  }
  else
  {
    Actor* pmount = AsActor(sptarget);
    if (pmount && IsBoolBitSet(pmount, 1) && Actor_SeatAvailableOnMount(pmount, pactor))
    {
      Actor_InitiateMountPackage(pactor, pmount);
    }
    else
    {
      BGSDeferredPathHelper_CheckAndSetDeferredPath(&DeferredPathHelper, *pactor);
      uint32_t uiSitSleep = pactor->actorState.GetSitSleepState();
      RefrSmartPointer spcurrentFurniture(pprocess->GetOccupiedFurniture());
      if (Actor_GetProcessLevel(pactor) == 1 && uiSitSleep != 0 && spcurrentFurniture &&
        (sptarget != spcurrentFurniture || !pActivateItem->Accepts(targContext, spcurrentFurniture)))
      {
        pactor->InterruptSitSleep();
        return;
      }

      AIProcess_SetTarget(pprocess, pactor, htarget);
      bool bAtTarget = false;
      float fRadius = pLocation->GetRadius();
      bool bIsFurniture = TESObjectREFR_IsFurniture(sptarget);
      if (bIsFurniture) {
        if (!pCompletionInfo || pCompletionInfo->uiType != 1) {
          AutoMemContext ctx(0x70);
          pCompletionInfo = new ActivationCompletionInfo(pactor->GetHandle(), htarget, 1);
          TESObjectREFR_Events_RegisterForFurniture(&vtable10);
        }
        if (spcurrentFurniture == sptarget && uiSitSleep != 0) {
          bAtTarget = true;
        }
        if (uiSitSleep == 0) {
          if (TESObjectREFR_GetMarkerUsed(sptarget, AIProcess_GetFurnitureIndex(pprocess), true) && !Actor_IsPathingComplete(pactor)) {
            AIProcess_ClearFurniture(pprocess, *pactor, SIT_SLEEP_COUNT);
            RefrHandle hnull = BSUntypedPointerHandle_21_5_hNull;
            AIProcess_SetTarget(pprocess, pactor, hnull);
            return;
          }
        }
        bool bFailedPath = Actor_DidPathingFail(pactor);
        bool bRecalcLoc = false;
        bool bTargetLoaded = (sptarget->pLoadedData != 0);
        if (!bLocationIsExactForFurniture && Actor_GetCurrentProcessType(pactor) == 0 && pLocation->IsWithinLocation(pactor) && bTargetLoaded) {
          spRequest = 0;
          bRecalcLoc = true;
        }
        if (!bAtTarget &&
          ((AIProcess_GetFurnitureIndex(pprocess) == ~0u && !spRequest.ptr) ||
          ((bFailedPath || bFailedPathingToFurniture) && !Actor_IsWaitingOnPath(pactor)) ||
          bRecalcLoc ||
          (bLocationIsExactForFurniture && !AIProcess_GetFurnitureIdle(pprocess)))) {
          if (sptarget->GetHandle() != pprocess->GetCurrentFurniture()) {
            AIProcess_ClearFurniture(pprocess, *pactor, SIT_SLEEP_COUNT);
          }
          AIProcess_SetFurniture(pprocess, *pactor, sptarget->GetHandle());
          if (bTargetLoaded) {
            bLocationIsExactForFurniture = (pprocess->ucProcessLevel == 0 && AIProcess_CalculateFurnitureEntryPointandAnimation(pprocess, *pactor, bWalkingEnterFailed));
          }
          if (bLocationIsExactForFurniture) {
            AutoMemContext ctx(0x70);
            BGSAIWorldLocationFactory_DestroySafe(pLocation);
            uint32_t flyState = (pactor->actorState.uiFlags >> 14) & 7;
            float fLocRad = (flyState == 0 || flyState == 5) ? fAIMarkerDestinationRadius_uValue_str : (fAIMarkerDestinationRadius_uValue_str * 10.0f);
            TESObjectREFR* ptarget = sptarget;
            TESObjectCELL* pcell = ptarget->pParentCell;
            float fEntryAngle = AIProcess_GetFurnitureEntryAngle(pprocess);
            TESWorldSpace* pws = TESObjectREFR_GetWorldSpace(ptarget);
            const NiPoint3& entryPos = AIProcess_GetFurnitureEntryPosition(pprocess);
            pLocation = BGSAIWorldLocationPointRadius_Allocate(entryPos, pcell, pws, fLocRad, fEntryAngle);
            if (bFailedPath && !bFailedPathingToFurniture) {
              bFailedPathingToFurniture = true;
              pactor->ClearPath();
              pactor->InitiateMovementBlockedPackage();
              return;
            }
          } else {
            AutoMemContext ctx(0x70);
            BGSAIWorldLocationFactory_DestroySafe(pLocation);
            uint32_t flyState = (pactor->actorState.uiFlags >> 14) & 7;
            float fLocRad = (flyState == 0 || flyState == 5) ? fAIMarkerDestinationRadius_uValue_str : (fAIMarkerDestinationRadius_uValue_str * 10.0f);
            pLocation = BGSAIWorldLocationRefRadius_Allocate(sptarget, fLocRad);
            if (bFailedPath || bRecalcLoc) {
              if (pActivateItem->HasNextTarget()) {
                BGSProcedureTargetContext targContext2(pactor, arContext.rParams.pPackage);
                pActivateItem->AdvanceTarget();
                pActivateObject = pActivateItem->GetObject(targContext2);
                AIProcess_SetTarget(pprocess, pactor, pActivateItem->GetTarget(targContext2));
                SetLocationFromTarget(arContext);
              } else {
                pactor->InitiateMovementBlockedPackage();
              }
              return;
            }
          }
          if (Actor_DoesFly(pactor) && sptarget->IsPerch()) {
            if ((pactor->actorState.uiFlags & 0x1c000) == 0x8000) {
              pactor->InitiateLandingPackage(sptarget, false, false, false, false);
            } else {
              pactor->InterruptSitSleep();
            }
            return;
          }
          {
            AutoMemContext ctx(0x4a);
            BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2(&spRequest, new PathingRequest);
            const IAIWorldLocation* plocation = pLocation;
            TESWorldSpace* pws = plocation->GetWorldSpace();
            TESObjectCELL* pcell = plocation->GetCell();
            const NiPoint3& pos = plocation->GetPosition();
            Actor_BuildRequest_TESObjectCELL(pactor, spRequest, pos, pcell, pws, fAIMarkerDestinationRadius_uValue_str, 0, false);
            spRequest->goal.SetGoalType(1);
            spRequest->usFlags &= 0xfffe;
            if (bFailedPathingToFurniture) {
              spRequest->usFlags |= 1;
              spRequest->goal.SetGoalType(2);
              bFailedPathingToFurniture = false;
            }
            if (pLocation->HasAngle()) {
              float fTol = DEG_TO_RAD_BGSProcedureActivate * fFurnitureMarkerAngleTolerance_uValue_str;
              spRequest->goal.SetGoalAngle(pLocation->GetAngle(), fTol, FLT_MIN);
            }
            if (AIProcess_GetFurnitureEntryFootstepDeltaTarget(pprocess) >= 0.0f) {
              float fMaxSpeed = Actor_GetNormalizedSpeedFromMoveMode(pactor, false, false);
              spRequest->fMaxSpeed = fMaxSpeed;
              spRequest->bMaintainSpeedAtGoal = true;
              bCheckedIfCanMaintainSpeedAtGoal = false;
            }
          }
          spRequest->SetStartHeading(IMovementState_GetMovementHeading(&pactor->actorState));
          BGSDeferredPathHelper_BuildDeferredPath(&DeferredPathHelper, *pactor, spRequest, 1.0f, false);
        }
      }
      bool bPathFailed = false;
      bool bNeedNewPath = true;
      bool bIsPathing = Actor_IsPathing(pactor);
      BGSProcedureTargetContext targContext2(pactor, arContext.rParams.pPackage);
      bool bCurFurnAccepted = (spcurrentFurniture && pActivateItem->Accepts(targContext2, spcurrentFurniture));
      if (bAtTarget && bCurFurnAccepted) {
        bIsPathing = false;
      } else {
        BSTSmartPointerPathingRequest spactorCurrentRequest;
        Actor_GetCurrentPathingRequest(pactor, spactorCurrentRequest);
        if ((spRequest.ptr && spRequest.ptr == spactorCurrentRequest.ptr) ||
          (spactorCurrentRequest.ptr && spactorCurrentRequest.ptr->GetClassType() == PathingRequestFlyLand_GetClassType())) {
          bPathFailed = Actor_DidPathingFail(pactor);
          bNeedNewPath = Actor_IsPathingComplete(pactor);
          if (bNeedNewPath && !bPathFailed) {
            bAtTarget = true;
          } else {
            bAtTarget = false;
          }
        } else {
          spRequest = 0;
          bAtTarget = false;
        }
      }
      if (!bAtTarget && !bPathFailed) {
        const NiPoint3* plastSeen = AIProcess_GetLastSeenLocation(pprocess);
        float fDist = plastSeen ? ComputeDistance(*plastSeen, sptarget->position) : 0.0f;
        if (bNeedNewPath || fDist > ((fAIMoveDistanceToRecalcFollowPath_uValue_str < fRadius * 0.75f) ? fAIMoveDistanceToRecalcFollowPath_uValue_str : (fRadius * 0.75f))) {
          if (TESObjectREFR_IsFurniture(sptarget)) {
            AIProcess_SetFurniture(pprocess, *pactor, GetRefHandle(sptarget));
            bool bInLoc = (!bLocationIsExactForFurniture && pprocess->ucProcessLevel == 0 && pLocation->IsWithinLocation(pactor));
            if (pprocess->ucProcessLevel == 0 && (AIProcess_GetFurnitureIndex(pprocess) == ~0u || bInLoc)) {
              bLocationIsExactForFurniture = AIProcess_CalculateFurnitureEntryPointandAnimation(pprocess, *pactor, bWalkingEnterFailed);
              if (bLocationIsExactForFurniture) {
                AutoMemContext ctx(0x70);
                BGSAIWorldLocationFactory_DestroySafe(pLocation);
                uint32_t flyState = (pactor->actorState.uiFlags >> 14) & 7;
                float fLocRad = (flyState == 0 || flyState == 5) ? fAIMarkerDestinationRadius_uValue_str : (fAIMarkerDestinationRadius_uValue_str * 10.0f);
                TESObjectREFR* ptarget = sptarget;
                TESObjectCELL* pcell = ptarget->pParentCell;
                float fEntryAngle = AIProcess_GetFurnitureEntryAngle(pprocess);
                TESWorldSpace* pws = TESObjectREFR_GetWorldSpace(ptarget);
                const NiPoint3& entryPos = AIProcess_GetFurnitureEntryPosition(pprocess);
                pLocation = BGSAIWorldLocationPointRadius_Allocate(entryPos, pcell, pws, fLocRad, fEntryAngle);
              }
            }
            if (Actor_DoesFly(pactor) && sptarget->IsPerch()) {
              if ((pactor->actorState.uiFlags & 0x1c000) == 0x8000) {
                pactor->InitiateLandingPackage(sptarget, false, false, false, false);
              } else {
                pactor->InterruptSitSleep();
              }
              return;
            }
            {
              AutoMemContext ctx(0x4a);
              BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2(&spRequest, new PathingRequest);
              const IAIWorldLocation* plocation = pLocation;
              TESWorldSpace* pws = plocation->GetWorldSpace();
              TESObjectCELL* pcell = plocation->GetCell();
              const NiPoint3& pos = plocation->GetPosition();
              Actor_BuildRequest_TESObjectCELL(pactor, spRequest, pos, pcell, pws, fAIMarkerDestinationRadius_uValue_str, 0, false);
              if (pLocation->HasAngle()) {
                float fTol = DEG_TO_RAD_BGSProcedureActivate * fFurnitureMarkerAngleTolerance_uValue_str;
                spRequest->goal.SetGoalAngle(pLocation->GetAngle(), fTol, FLT_MIN);
              }
              spRequest->usFlags &= 0xfffe;
              spRequest->goal.bFlag4 = 1;
              spRequest->goal.SetGoalType(1);
              if (AIProcess_GetFurnitureEntryFootstepDeltaTarget(pprocess) >= 0.0f) {
                float fMaxSpeed = Actor_GetNormalizedSpeedFromMoveMode(pactor, false, false);
                spRequest->fMaxSpeed = fMaxSpeed;
                spRequest->bMaintainSpeedAtGoal = true;
                bCheckedIfCanMaintainSpeedAtGoal = false;
              }
            }
          } else {
            bool bNotDogmeatFetching = !IsDogmeatFetching(pactor, sptarget, pActivateObject, iNumToActivate);
            if (sptarget && AsActor(sptarget) &&
              AsActor(sptarget)->actorState.GetSitSleepState() == 3) {
              uint32_t uiFurnitureIndex = AIProcess_GetFurnitureIndex(pprocess);
              if (uiFurnitureIndex != ~0u) {
                AutoMemContext ctx(0x4a);
                BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2(&spRequest, new PathingRequest);
                TESObjectREFR* ptarget = sptarget;
                TESObjectCELL* pcell = ptarget->pParentCell;
                TESWorldSpace* pws = TESObjectREFR_GetWorldSpace(ptarget);
                const NiPoint3& entryPos = AIProcess_GetFurnitureEntryPosition(pprocess);
                Actor_BuildRequest_TESObjectCELL(pactor, spRequest, entryPos, pcell, pws, fAIMarkerDestinationRadius_uValue_str, 0, false);
                spRequest->goal.SetGoalTypeDynamic(bNotDogmeatFetching);
                float fTol = DEG_TO_RAD_BGSProcedureActivate * fFurnitureMarkerAngleTolerance_uValue_str;
                spRequest->goal.SetGoalAngle(AIProcess_GetFurnitureEntryAngle(pprocess), fTol, FLT_MIN);
                spRequest->usFlags &= 0xfffe;
              } else {
                AutoMemContext ctx(0x4a);
                BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2(&spRequest, new PathingRequest);
                TESObjectREFR* ptarget = sptarget;
                TESObjectCELL* pcell = ptarget->pParentCell;
                TESWorldSpace* pws = TESObjectREFR_GetWorldSpace(ptarget);
                Actor_BuildRequest_TESObjectCELL(pactor, spRequest, ptarget->position, pcell, pws, fRadius, 0, false);
                spRequest->goal.SetGoalTypeDynamic(bNotDogmeatFetching);
              }
            } else {
              TESObjectREFR* ptarget = sptarget;
              TESObjectCELL* pcell = ptarget->pParentCell;
              Pathing* ppathing = BSTSingletonSDMBase_pinstanceS_Pathing;
              TESWorldSpace* pws = TESObjectREFR_GetWorldSpace(ptarget);
              BSPathingLocation refPathingLocation = ppathing->MakePathingLocation(ptarget->position, pcell, pws);
              BSPathingLocation_ResolveToClosestNavmeshAndTriangle(&refPathingLocation);
              {
                AutoMemContext ctx(0x4a);
                BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2(&spRequest, new PathingRequest);
                Actor_BuildRequest_BSPathingLocation(pactor, spRequest, refPathingLocation, fRadius, 0, false);
                BSPathingGoal_SetPointToFace(&spRequest->goal, sptarget->position, FLT_MIN);
                spRequest->goal.SetGoalTypeDynamic(bNotDogmeatFetching);
                spRequest->usFlags &= 0xfffe;
              }
            }
          }
          spRequest->SetStartHeading(IMovementState_GetMovementHeading(&pactor->actorState));
          if (!BGSDeferredPathHelper_BuildDeferredPath(&DeferredPathHelper, *pactor, spRequest, 1.0f, false)) {
            return;
          }
          AIProcess_SetLastSeenLocation(pprocess, sptarget->position);
          if (bNeedNewPath) {
            return;
          }
        }
        if (TESObjectREFR_IsFurniture(sptarget) && !bCheckedIfCanMaintainSpeedAtGoal) {
          const BSTSmartPointerMovementController& spmc = Actor_QMovementControllerNPC(pactor);
          IMovementInterface* piface = spmc.ptr->QueryInterface(IMovementQueryPathingState_TypeString);
          BSTSmartPointerPathingSolution sppathSolution;
          if (piface) {
            if (piface->GetPathingSolution(sppathSolution) && sppathSolution.ptr->uiNumNodes > 1) {
              BSPathingSpline spline;
              BSPathingSpline_ctor(&spline);
              uint32_t lastIdx = sppathSolution.ptr->uiNumNodes - 2;
              BSPathingSolutionNode* pnodes = sppathSolution.ptr->pNodes;
              const BSPathingSolutionNode& rstart = pnodes[lastIdx];
              const BSPathingSolutionNode& rend = pnodes[lastIdx + 1];
              BSPathingSpline_SetKeys_NiPoint3(&spline, rstart.pos, rstart.tangent, rend.pos, rend.tangent, false);
              NiPoint3 vnearPathEnd;
              BSPathingSpline_Interpolate(&spline, real_3f733333, vnearPathEnd);
              BSPathingSolutionNode* pend = (sppathSolution.ptr->uiNumNodes == 0) ? 0 : &sppathSolution.ptr->pNodes[sppathSolution.ptr->uiNumNodes - 1];
              NiPoint3 vpathEnd = pend->pos;
              NiPoint3 vpathEndDir;
              vpathEndDir.x = vpathEnd.x - vnearPathEnd.x;
              vpathEndDir.y = vpathEnd.y - vnearPathEnd.y;
              vpathEndDir.z = vpathEnd.z - vnearPathEnd.z;
              if (vpathEndDir.x != 0.0f || vpathEndDir.y != 0.0f) {
                float fPathAngle = NiPoint3_GetZAngleFromVector(&vpathEndDir);
                float fEntryAngle = AIProcess_GetFurnitureEntryAngle(pprocess);
                if (fabsf(GetAngleDelta_BGSProcedureActivate(fEntryAngle, fPathAngle)) >= fMaxFurnitureApproachAngleToMaintainSpeed_uValue_str) {
                  spRequest->fMaxSpeed = 0.0f;
                  if (!bWalkingEnterFailed && AIProcess_GetFurnitureEntryFootstepDeltaTarget(pprocess) >= 0.0f) {
                    AIProcess_SetFurnitureMarkerID(pprocess, ~0u);
                    spRequest = 0;
                    bWalkingEnterFailed = true;
                    return;
                  }
                }
                bCheckedIfCanMaintainSpeedAtGoal = true;
              }
            }
          }
        }
        if (pactor->IsFlyingOrLanding()) {
          ActorState_DoSetMoveMode(&pactor->actorState, 0x80);
        } else if (bUseMaxSpeed) {
          uint16_t mode = ActorState_GetMoveModeForMaxSpeed(&pactor->actorState, pactorPkg->ucPreferredSpeed);
          ActorState_DoSetMoveMode(&pactor->actorState, mode);
        } else if (IsFlagBitSet(pactor->actorState.uiFlags, 29)) {
          ActorState_DoSetMoveMode(&pactor->actorState, 0x80);
        }
      } else {
        if (!(sptarget && sptarget == pPlayer_2 && !bPathFailed) ||
          AIProcess_CanForceGreet(AsActor(sptarget)->pCurrentProcess, pactor)) {
          if (bPathFailed || bIsPathing) {
            if (!TESObjectREFR_IsFurniture(sptarget)) {
              if (!bContinueIfBlocked) {
                if (!bPathFailed) {
                  if (!bActivateAnim) {
                    bActivateAnim = true;
                    AIProcess_FindSpecialIdletoPlay(pprocess, *pactor, 0x2b, sptarget->GetObjectReference(), sptarget);
                    AIProcess_SetActionHeadTrackTarget(pprocess, pactor, sptarget);
                  } else if (pActivateObject) {
                    if (sptarget) {
                      bool bSkipAct = (pactor == sptarget && pActivateItem->GetTargetType() == 0);
                      int iAmount = GetAmountToTake(sptarget, pActivateObject, iNumToActivate);
                      if (!bSkipAct) {
                        TESObjectREFR_ActivateRef(sptarget, pactor, pActivateObject, iAmount, false, false, false);
                      }
                      iNumToActivate -= iAmount;
                      AIProcess_SetTargetActivated(pprocess, true);
                    }
                    BGSProcedureActivateExecState_AdvanceToNextTargetOrSetProcedureComplete(this, arContext);
                  }
                } else {
                  bActivateAnim = false;
                  AIProcess_ClearActionHeadTrackTarget(pprocess, pactor, true);
                  TESObjectREFR* ptarget = sptarget;
                  TESObjectCELL* pcell = ptarget->pParentCell;
                  Pathing* ppathing = BSTSingletonSDMBase_pinstanceS_Pathing;
                  TESWorldSpace* pws = TESObjectREFR_GetWorldSpace(ptarget);
                  BSPathingLocation refPathingLocation = ppathing->MakePathingLocation(ptarget->position, pcell, pws);
                  BSPathingLocation_ResolveToClosestNavmeshAndTriangle(&refPathingLocation);
                  bool bNotDogmeat = !IsDogmeatFetching(pactor, sptarget, pActivateObject, iNumToActivate);
                  float fUseRad;
                  if (bNotDogmeat) {
                    fUseRad = pLocation->GetRadius();
                  } else {
                    float fMaxRad = fAIActivateReach_uValue_str - 10.0f;
                    float fLocRad = pLocation->GetRadius();
                    fUseRad = (fLocRad < fMaxRad) ? fLocRad : fMaxRad;
                  }
                  Actor_BuildRequest_BSPathingLocation(pactor, spRequest, refPathingLocation, fUseRad, 0, false);
                  spRequest->goal.SetGoalTypeDynamic(bNotDogmeat);
                  if (pLocation->HasAngle()) {
                    spRequest->goal.SetGoalAngle(pLocation->GetAngle());
                  }
                  spRequest->usFlags |= 1;
                  spRequest->uiFlags &= 0xfffffbff;
                  spRequest->SetStartHeading(IMovementState_GetMovementHeading(&pactor->actorState));
                  BGSDeferredPathHelper_BuildDeferredPath(&DeferredPathHelper, *pactor, spRequest, 1.0f, false);
                }
              } else if (bNeedNewPath) {
                const IAIWorldLocation* plocation = pLocation;
                float fLocRad = plocation->GetRadius();
                TESWorldSpace* pws = plocation->GetWorldSpace();
                TESObjectCELL* pcell = plocation->GetCell();
                const NiPoint3& pos = plocation->GetPosition();
                Actor_BuildRequest_TESObjectCELL(pactor, spRequest, pos, pcell, pws, fLocRad, 0, false);
                spRequest->goal.SetGoalType(1);
                if (pLocation->HasAngle()) {
                  spRequest->goal.SetGoalAngle(pLocation->GetAngle());
                }
                spRequest->usFlags |= 1;
                spRequest->SetStartHeading(IMovementState_GetMovementHeading(&pactor->actorState));
                BGSDeferredPathHelper_BuildDeferredPath(&DeferredPathHelper, *pactor, spRequest, 1.0f, false);
              }
            }
          } else {
            if (!TESObjectREFR_IsFurniture(sptarget) && !AsActor(sptarget)) {
              AIProcess_SetActionHeadTrackTarget(pprocess, pactor, sptarget);
              if (IsDogmeatFetching(pactor, sptarget, pActivateObject, iNumToActivate)) {
                if (!pCompletionInfo) {
                  AIProcess_SetActivationHeight(pprocess, sptarget->position.z - pactor->position.z);
                  if (AIProcess_FindSpecialIdletoPlay(pprocess, *pactor, 0x2b, sptarget->GetObjectReference(), sptarget)) {
                    AutoMemContext ctx(0x70);
                    pCompletionInfo = new ActivationCompletionInfo(pactor->GetHandle(), htarget, 0);
                    AttachReference_RegisterSink(&vtable8);
                  }
                }
              } else {
                bool bPlayedAnim = false;
                if (!bActivateAnim) {
                  bActivateAnim = true;
                  AIProcess_SetActionHeadTrackTarget(pprocess, pactor, sptarget);
                  bPlayedAnim = AIProcess_FindSpecialIdletoPlay(pprocess, *pactor, 0x2b, sptarget->GetObjectReference(), sptarget);
                  fActivateAnimTimer = 1.0f;
                }
                if (!bPlayedAnim) {
                  if (fActivateAnimTimer <= 0.0f) {
                    int iCount = (sptarget->pObjectReference == pActivateObject) ? 1 : static_cast<int>(TESObjectREFR_GetInventoryObjectCount(sptarget, pActivateObject));
                    int iTake = (iCount < iNumToActivate) ? iCount : iNumToActivate;
                    TESObjectREFR_ActivateRef(sptarget, pactor, pActivateObject, iTake, false, false, false);
                    iNumToActivate -= iTake;
                    AIProcess_SetTargetActivated(pprocess, true);
                    BGSProcedureActivateExecState_AdvanceToNextTargetOrSetProcedureComplete(this, arContext);
                  } else {
                    fActivateAnimTimer -= arContext.rParams.fDeltaTime;
                  }
                }
              }
            } else if (TESObjectREFR_IsFurniture(sptarget)) {
              if (uiSitSleep == 0 || uiSitSleep == 1 || uiSitSleep == 2 || uiSitSleep == 4 || uiSitSleep == 6) {
                if (arContext.rParams.uiUpdateType == 0) {
                  AIProcess_AlignToFurnitureAndAddPostAnimSitSleep(pprocess, *pactor);
                  Actor_GetCurrentPathingRequest(pactor, spRequest);
                } else {
                  uint32_t uiMarker;
                  if (pprocess->GetCurrentFurniture() == htarget &&
                    sptarget->GetMarkerUser(AIProcess_GetFurnitureMarkerID(pprocess), false) == pactor->GetActorHandle()) {
                    uiMarker = AIProcess_GetFurnitureMarkerID(pprocess);
                  } else {
                    uiMarker = TESObjectREFR_SetFirstFreeMarkerUsed(sptarget, *arContext.GetActor(), true);
                  }
                  pactor->actorState.SetSitSleepState(0);
                  AIProcess_SetFurniture(pprocess, *pactor, htarget);
                  AIProcess_SetTarget(pprocess, pactor, htarget);
                  pactor->UseFurniture(sptarget, uiMarker);
                }
              } else if (uiSitSleep == 3 || uiSitSleep == 7) {
                if (spcurrentFurniture != sptarget) {
                  AIProcess_ClearFurniture(pprocess, *pactor, SIT_SLEEP_COUNT);
                  RefrHandle hnull = BSUntypedPointerHandle_21_5_hNull;
                  AIProcess_SetTarget(pprocess, pactor, hnull);
                  return;
                } else {
                  AIProcess_SetTargetActivated(pprocess, true);
                  arContext.SetNodeSucceeded();
                  --iNumToActivate;
                }
              }
            } else {
              Actor* ptgtActor = AsActor(sptarget);
              if (pactor == ptgtActor && pActivateItem->GetTargetType() == 0) {
                --iNumToActivate;
                AIProcess_SetTargetActivated(pprocess, true);
                BGSProcedureActivateExecState_AdvanceToNextTargetOrSetProcedureComplete(this, arContext);
                return;
              }
              if (ptgtActor && Actor_IsTryingToEnterFurniture(ptgtActor)) {
                AIProcess_ProcessGetUpOneHour(ptgtActor->pCurrentProcess, ptgtActor);
              } else {
                int iCount = pActivateObject ? iNumToActivate : 1;
                if (!TESObjectREFR_ActivateRef(sptarget, pactor, pActivateObject, iCount, false, false, false)) {
                  return;
                }
                --iNumToActivate;
                AIProcess_SetTargetActivated(pprocess, true);
                BGSProcedureActivateExecState_AdvanceToNextTargetOrSetProcedureComplete(this, arContext);
              }
            }
          }
        }
      }
    }
  }
}
}   // namespace ns_BGSProcedureActivateExecState_ProcessHigh
