// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include <intrin.h>
#include <math.h>
#include "shared/HandleManager.h"
#include "ActorState.h"
#include "shared/BGSSaveGameBuffer.h"
#include "types/BGSLoadGameBuffer.h"
#include "BSPathingLocation.h"
#include "types/BSPathingRequest.h"
#include "types/CombatController.h"
#include "types/CombatObjectBase.h"
#include "shared/CombatEventT.h"
#include "shared/CombatPathController.h"
#include "types/CombatPathingRequest.h"
#include "shared/CombatAimControllerBase.h"

// @f4 0x1408ab9a0  game/ai/combat/CombatCoveredPath.cpp:303
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatCoveredPath_ProcessEvent {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1408ab9a0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and enumerator names and layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (the destructor slot, IncRefCount and DecRefCount)
class BSHandleRefObject : public NiRefObject
{
public:
    virtual ~BSHandleRefObject();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20; virtual slots unnamed here are gaps by their offset)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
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

    uint8_t DoGetNumericID[0x18];
};

class TESBoundObject;

// src: PDB 1.10.155 (bases, member)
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
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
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
    virtual void unknown440();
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

    uint8_t unknown030[0x90];
    OBJ_REFR data;             // c0
    uint8_t IsHeadingMarker[0x20];
};

// src: PDB 1.10.155 (the destructor slot and the virtual functions up to DoGetLookingHeight)
class IMovementState
{
public:
    virtual ~IMovementState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual float DoGetLookingHeight() const = 0;
};




// src: PDB 1.10.155 (bases, member, GetHeading in its virtual slot, GetDesiredAimHeading)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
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
    virtual float GetHeading() const;

    float GetDesiredAimHeading() const;

    uint8_t GetIgnoredBySandbox[0x1f0];
    CombatController* pCombatController;   // 328
    uint8_t unknown330[0x160];
};

// src: PDB 1.10.155 (member, the constructor, the conversion, Check, CheckAll, QFlags and Set)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() const { return Flags; }

    bool Check(T aFlags) const { return (Flags & aFlags) != 0; }
    bool CheckAll(T aFlags) const { return (Flags & aFlags) == aFlags; }
    T QFlags() const { return Flags; }
    void Set(T aFlags, bool abValue)
    {
        if (abValue)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }

    T Flags;
};

// src: PDB 1.10.155 (member, the constructors, the assignment, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer()
    {
        if (m_pObject)
            Release(m_pObject);
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther) { return *this = arOther.m_pObject; }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (the handle: its members, IsBitwiseNull, QIndex and QAge)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor, the assignment from a value)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the manager: its nested Entry with IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;              // 00
        NiPointer<BSHandleRefObject> spPointer;     // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), read through its placeholder.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); the non-const overload with its body as the
// header defines it: the entry gives the object, kept only while in use, of the handle's age and still naming that
// entry; a stale handle is cleared.
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        if (!arHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = arHandle.QIndex();
            const unsigned int uiEntryAge = arHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arSmartPointer = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || arSmartPointer->QHandleEntryIndex() != uiEntryIndex)
            {
                arHandle = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PDB 1.10.155 (members, the constructor from a handle, the conversion and the dereference)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, spObject);
    }

    operator T*() const { return spObject.getPtr(); }
    T* operator->() const { return spObject.getPtr(); }

    NiPointer<T> spObject;
    T* pObject;
};

// AITimer::fTimer (src: PDB 1.10.155), read through its placeholder.
extern float AITimer_fTimer;

// src: PDB 1.10.155 (members, ElapsedTime)
class AITimer
{
public:
    float ElapsedTime() const { return AITimer_fTimer - fStartTime; }

    float fStartTime;    // 00
    float fTargetTime;   // 04
};

// src: PDB 1.10.155 (enumerators the code passes)
class CombatAimController;

class CombatCoverLocation;

class CombatSuppressiveFireBehavior;

// src: PDB 1.10.155 (class, the tuple the suppressor array holds)
template <class TTupleFirst, class TTupleSecond>
struct BSTTuple
{
    TTupleFirst First;
    TTupleSecond Second;
};

// src: PDB 1.10.155 (the array: the member template Add is declared only; the game calls it out of line)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    template <class TTupleFirst, class TTupleSecond>
    unsigned int Add(TTupleFirst aP0, TTupleSecond aP1);
};



// src: PDB 1.10.155 (base, the save and load slots)
class CombatObject : public CombatObjectBase
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const = 0;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer) = 0;
};



// src: PDB 1.10.155 (base, members, the enumerations, the path virtual functions in slots 5 to 22, QState and SetState)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        NONE = 0,
        BUILDING = 1,
        FOLLOWING = 2,
        RETRYING = 3,
        PAUSED = 4,
        COMPLETED = 5,
        FAILED = 6,
        QUEUED = 7,
        BUILT = 8,
        REQUEUING = 9,
        STATE_COUNT = 10
    };

    enum SPEED
    {
        SPEED_NONE = 0
    };

    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual void* GetPathDestination(unsigned int auiIndex) = 0;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void SetSpeed(SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void* GetPathRequest(unsigned int auiIndex) = 0;
    virtual CombatPathingRequest* GetRequest() const = 0;
    virtual BSPathingRequest* GetPathingRequest() const = 0;
    virtual unsigned int GetPathType() const = 0;
    virtual unsigned int GetRequestType() const = 0;
    virtual void BuildRequest(CombatFlagsT<__int64> aFlags);
    virtual void UpdateDestination() = 0;

    STATE QState() const { return eState; }
    void UpdatePathControllers();

protected:
    void SetState(STATE aeState);

public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;   // 10
    STATE eState;                                                    // 14
    STATE eLastState;                                                // 18
    SPEED eSpeed;                                                    // 1c
    AITimer RetryTimer;                                              // 20
    AITimer WaitTimer;                                               // 28
    NiPointer<CombatPathController> spPathController;                // 30
    CombatFlagsT<int> Flags;                                         // 38
};

// src: PDB 1.10.155 (members)
class CombatCoverLocation : public CombatObject
{
public:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }

    uint8_t unknown010[0x9c];
    CombatFlagsT<int> Flags;   // ac
    float fCoverOffset;        // b0
    float fAttackOffset;       // b4
    unsigned char ucMinHeight; // b8
    unsigned char ucMaxHeight; // b9
    uint8_t unknown0ba[0x6];
};

// src: PDB 1.10.155 (the aim controller: its priority enumeration and members)
class CombatAimController : public CombatAimControllerBase
{
public:
    enum PRIORITY
    {
        NONE = 0,
        VERY_LOW = 1,
        LOW = 2,
        MEDIUM = 3,
        HIGH = 4,
        VERY_HIGH = 5,
        CRITICAL = 6,
        PRIORITY_COUNT = 7
    };

    CombatAimController(CombatController* apCombatController, PRIORITY aePriority, const NiPoint3& arAimLocation);

    CombatController* pCombatController;               // 10
    NiPoint3 AimLocation;                              // 18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;   // 24
    PRIORITY ePriority;                                // 28
    PRIORITY eCurrentPriority;                         // 2c
    unsigned int uiOwnerID;                            // 30
    CombatFlagsT<int> Flags;                           // 34
    AITimer UpdateTimer;                               // 38
};

// src: PDB 1.10.155 (base, members, StartedSuppression and CheckReady)
class CombatSharedObject : public CombatObject
{
};
// src: PDB 1.10.155 (the behavior: its type enumeration, members, StartedSuppression and CheckReady)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    enum TYPE
    {
        TYPE_NONE = 0
    };

    void StartedSuppression();
    bool CheckReady() const;

    NiPoint3 ThreatLocation;                                                      // 10
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSuppressor;           // 1c
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hRequester;            // 20
    AITimer WaitTimer;                                                            // 24
    TYPE eType;                                                                   // 2c
    CombatFlagsT<int> Flags;                                                      // 30
};

class CombatCoverSearchResult;

// src: PDB 1.10.155 (base, members, CreateSuppressiveFireBehavior and QFlag)
class CombatSuppressiveFireRequest : public CombatEventT<CombatSuppressiveFireRequest>
{
public:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    const NiPointer<CombatSuppressiveFireBehavior>& CreateSuppressiveFireBehavior(Actor* apActor);

    BSTArray<BSTTuple<float, CombatController*>, BSTArrayHeapAllocator> SuppressorArray;   // 00
    Actor* pActor;                                                                           // 18
    NiPoint3 ActorLocation;                                                                 // 20
    NiPoint3 ThreatLocation;                                                                // 2c
    float fActorThreatAngle;                                                                // 38
    NiPointer<CombatSuppressiveFireBehavior> spBehavior;                                    // 40
    CombatSuppressiveFireBehavior::TYPE eType;                                              // 48
    CombatFlagsT<int> Flags;                                                                // 4c
};

namespace CombatCoverActorUtilities
{
    // src: PC_PDB_2019 0x141011920
    bool StartAttackFromCover(Actor* apActor);
}

// src: PDB 1.10.155 (the utilities class: CalculateDistanceSquared)
class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6b10
    static float CalculateDistanceSquared(const TESObjectREFR* apObject, const NiPoint3& arPoint);
};

// src: PC_PDB_2019 0x1406c7d90
float GetAngleDelta(float afStartAngle, float afTargetAngle);

// src: PC_PDB_2019 (the settings this function reads)
extern SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorDistance;
extern SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorTimeLimit;
extern SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireThreatDistance;
extern SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle;
extern SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireScoreThreatDistance;
// fCombatCoveredPathSuppressiveFireSuppressorAimAngle (src: PDB 1.10.155), read through its placeholder.
extern float fCombatCoveredPathSuppressiveFireSuppressorAimAngle_uValue_str;
// DEG_1 (src: PDB 1.10.155), read through its placeholder.
extern float DEG_1_CombatCoveredPath;

// src: PDB 1.10.155 (base, members, the covered-path virtual functions, ProcessEvent)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual bool GetPathDistance(float& afDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual void SetSpeed(SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);

    void ProcessEvent(CombatSuppressiveFireRequest& arRequest);

protected:
    STATE eInternalState;   // 40

public:
    NiPointer<CombatPath> spCoveredPath;                             // 48
    NiPointer<CombatCoverLocation> spCoverLocation;                  // 50
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;          // 58
    NiPointer<CombatAimController> spAimController;                  // 60
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;   // 68
    AITimer CoverTimer;                                              // 70
};

// src: PC_PDB_2019 0x1408ab9a0
void CombatCoveredPath::ProcessEvent(CombatSuppressiveFireRequest& arRequest)
{
    CombatHandlePtr<Actor> spactor(hActor);
    if (!spactor)
        return;

    if (arRequest.QFlag(0x20000000))
    {
        if (CombatCoverActorUtilities::StartAttackFromCover(spactor))
        {
            if (spAimController && (!spAimController->Flags.Check(1) || spAimController->Flags.Check(0x4000)))
                spAimController->Flags.Set(0x4000, false);
        }
        spSuppressiveFireBehavior = arRequest.CreateSuppressiveFireBehavior(spactor);
        spSuppressiveFireBehavior->StartedSuppression();
        return;
    }

    if (spCoveredPath)
        return;
    if (!spCoverLocation->Flags.CheckAll(0x2800))
        return;
    if (spSuppressiveFireBehavior)
        return;
    if (CoverTimer.ElapsedTime() >= fCombatCoveredPathSuppressiveFireSuppressorTimeLimit.Float())
        return;

    if (CombatUtilities::CalculateDistanceSquared(spactor, arRequest.ActorLocation) >= fCombatCoveredPathSuppressiveFireSuppressorDistance.Float() * fCombatCoveredPathSuppressiveFireSuppressorDistance.Float()
        && CombatUtilities::CalculateDistanceSquared(spactor, arRequest.ThreatLocation) >= fCombatCoveredPathSuppressiveFireThreatDistance.Float() * fCombatCoveredPathSuppressiveFireThreatDistance.Float())
        return;

    NiPoint3 threatVec;
    threatVec = arRequest.ThreatLocation - spactor->data.Location;
    if ((arRequest.ThreatLocation - arRequest.ActorLocation).Dot(threatVec) < 0.0f)
        return;

    float fThreatAngle = threatVec.GetZAngleFromVector();
    float fHeadingDelta = GetAngleDelta(fThreatAngle, spactor->GetHeading());
    float fAimDelta = GetAngleDelta(fThreatAngle, spactor->GetDesiredAimHeading());
    if (fabsf(fHeadingDelta) >= fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle.Float() * DEG_1_CombatCoveredPath
        && fabsf(fAimDelta) >= fCombatCoveredPathSuppressiveFireSuppressorAimAngle_uValue_str * DEG_1_CombatCoveredPath)
        return;

    float fSuppressorScore = fCombatCoveredPathSuppressiveFireScoreThreatDistance.Float()
        - sqrtf(threatVec.x * threatVec.x + threatVec.y * threatVec.y + threatVec.z * threatVec.z);
    if (fSuppressorScore > 0.0f)
        arRequest.SuppressorArray.Add<float, CombatController*>(fSuppressorScore, spactor->pCombatController);
}
}   // namespace ns_CombatCoveredPath_ProcessEvent
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
