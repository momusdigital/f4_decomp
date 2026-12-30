// Functions of shared/ai/BGSProcedureHeadtrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/BGSPackageDataList.h"
#include "shared/BGSTypedItem.h"
#include "shared/HandleManager.h"
#include "types/BGSPackageFlagOverrides.h"

// @f4 0x14000f4c0  shared/ai/BGSProcedureHeadtrack.cpp:84
// BGSProcedureHeadtrack::Process  // src: PC_PDB_2019 0x14000f4c0

class AIProcess;
class Actor;
class TESObjectREFR;
class TESQuest;

// The process levels.  src: PDB 1.10.155 (enum PROCESS_TYPE)
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3
};

// Private stand-ins until include/ has these types: names and layouts from the PDB (src: PDB 1.10.155).
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float GetZAngleFromVector() const;

    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& arPoint) const { return NiPoint3A(_mm_sub_ps(*this, arPoint)); }
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        // The low ten bits count the references; the bits from 11 up hold the object's handle entry index.
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { Release(m_pObject); }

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

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* previous = m_pObject;
            m_pObject = Acquire(apObject);
            Release(previous);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// A handle: an entry index in the low bits, the entry's age above it.
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // In use: the bit above the index and age bits.
        unsigned int IsInUse() const { return iHandleEntryBits & (1 << 26); }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class TESObjectREFR;

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool IsValid(const BSPointerHandle<T>& aHandle);
    // The header's body: the game keeps it out of line, and this unit's code shows it saw the body.
    static bool GetSmartPointer(const BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiIndex = aHandle.QIndex();
            const unsigned int uiAge = aHandle.QAge();
            BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(entry.spPointer.m_pObject);
            if (!entry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR>& handle) { Interface::GetSmartPointer(handle, *this); }
};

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

    uint8_t AllocateLocation[0x18];
};

class TESBoundObject;
struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
    uint8_t unknown028[0x8];
};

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

    uint8_t unknown030[0x90];
    OBJ_REFR data;
    uint8_t IsHeadingMarker[0x20];
};

template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool abVal, T uMask)
    {
        if (abVal)
            Flags |= uMask;
        else
            Flags &= ~uMask;
    }

    T Flags;
};

class Actor : public TESObjectREFR
{
public:
    enum BOOL_FLAGS
    {
        BOOL_SCENE_HEADTRACK_ROTATION = 0x16
    };

    virtual void unknown630();
    virtual float GetHeading() const;

    PROCESS_TYPE GetProcessLevel() const;   // Actor::GetProcessLevel (src: PDB 1.10.155)
    bool IsPathing() const;           // Actor::IsPathing (src: PDB 1.10.155)
    const NiPoint3& GetLocationOnActor() const;
    bool RequestRotate(NiPoint3 aTargetPoint, float afAngleTolerance);

    void SetSceneRotationHeadTrack(bool abVal) { m_uFlags.SetBit(abVal, 1 << BOOL_SCENE_HEADTRACK_ROTATION); }

    uint8_t GetObstacle[0x1C0];
    NiTFlags<unsigned int, Actor> m_uFlags;
    uint8_t unknown2d4[0x2C];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x188];
};

class AIProcess
{
public:
    void SetProcedureHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef);
};

namespace BSRandom
{
    float Float(float aMin, float aMax);
}

extern float AITimer_fTimer;          // AITimer::fTimer (src: PDB 1.10.155)
extern const float TWOPI_BGSProcedureHeadtrack;    // TWOPI (src: PDB 1.10.155)
extern const float DEG_TO_RAD_BGSProcedureHeadtrack;    // DEG_TO_RAD (src: PDB 1.10.155)
extern SettingT<GameSettingCollection> fDefaultAngleTolerance;

class AITimeStamp
{
public:
    float RemainingTime() const { return fTimeStamp - AITimer_fTimer; }
    float SetRemainingTime(float afTime)
    {
        fTimeStamp = afTime + AITimer_fTimer;
        return fTimeStamp;
    }

    float fTimeStamp;
};

class AITargetContext
{
public:
    AITargetContext(TESObjectREFR& arUser, const TESQuest* apQuest) : rUser(arUser), pQuest(apQuest) {}

    TESObjectREFR& rUser;
    const TESQuest* pQuest;
};

template <class Interface>
class BGSNamedPackageData : public Interface
{
public:
    static const unsigned __int64 uiUserFlagC = 2;

    bool QUserFlag() const { return (NameAndFlags & uiUserFlagC) != 0; }

    unsigned __int64 NameAndFlags;
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData>
{
public:
    bool QData() const { return QUserFlag(); }
};

class BGSPackageDataFloat : public BGSNamedPackageData<IPackageData>
{
public:
    float Data;
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual void AllocateLocation();
    virtual void GetAsPackageLocation();
    virtual void IsRefAtLocation();
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

class IAITarget : public IPackageDataAIWorldLocationHandle
{
public:
    virtual BSPointerHandle<TESObjectREFR> GetRefOrContainer(AITargetContext& arContext) const = 0;
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual bool GetHasFurtherTargets() const = 0;
    virtual void AdvanceToNextTarget() = 0;
};

class BGSProcessParams
{
public:
    Actor& rProcessingActor;
    TESQuest* pQuest;
    BGSPackageDataList& PackageData;
    uint8_t unknown018[0x20];
};


class BGSProcedureHeadtrackExecState : public BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>
{
public:
    AITimeStamp TimeToPickNewTarget;
    bool bInitialized;
};

class BGSProcessContext
{
public:
    Actor& QActor() const { return rParams.rProcessingActor; }
    TESQuest* QQuest() const { return rParams.pQuest; }
    BGSPackageDataList& QPackageData() { return rParams.PackageData; }
    IProcedureTreeExecState& QExecState() const { return rExecState; }
    void SetNodeSucceeded();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureBase : public IProcedure
{
public:
    class ParameterArray
    {
    public:
        // BGSProcedureBase::ParameterArray::GetParam (src: PDB 1.10.155)
        IPackageData* GetParam(unsigned int aiIndex, BGSPackageDataList& aPackageDataList) const;

        uint8_t unknown000[0x20];
    };

    virtual void Process(BGSProcessContext& arContext) const = 0;

    ParameterArray Parameters;
    unsigned int uiFlags;
    BGSPackageFlagOverrides* pFlagOverrides;
};

class BGSProcedureHeadtrack : public BGSProcedureBase
{
public:
    virtual void Process(BGSProcessContext& arContext) const;
};

void BGSProcedureHeadtrack::Process(BGSProcessContext& arContext) const
{
    Actor& actor = arContext.QActor();
    BGSProcedureHeadtrackExecState& execState = static_cast<BGSProcedureHeadtrackExecState&>(arContext.QExecState());
    AIProcess* process = actor.pCurrentProcess;
    if (!process)
        return;
    const PROCESS_TYPE level = actor.GetProcessLevel();
    if (level != PROCESS_TYPE_HIGH && level != PROCESS_TYPE_MIDDLE_HIGH)
        return;

    IAITarget* target = static_cast<IAITarget*>(Parameters.GetParam(0, arContext.QPackageData()));
    if (!target)
        return;

    const bool bInitialized = execState.bInitialized;
    execState.bInitialized = true;
    const float fRemainingTime = execState.TimeToPickNewTarget.RemainingTime();
    AITargetContext targContext(actor, arContext.QQuest());
    if (fRemainingTime <= 0.0f)
    {
        const BGSPackageDataFloat* minTime = static_cast<const BGSPackageDataFloat*>(Parameters.GetParam(2, arContext.QPackageData()));
        float fMinTime = minTime ? minTime->Data : 0.0f;
        if (fMinTime < 0.0f)
            fMinTime = 0.0f;
        const BGSPackageDataFloat* maxTime = static_cast<const BGSPackageDataFloat*>(Parameters.GetParam(3, arContext.QPackageData()));
        float fMaxTime = maxTime ? maxTime->Data : 0.0f;
        if (fMaxTime < 0.0f)
            fMaxTime = 0.0f;
        if (fMinTime > 0.0f || fMaxTime > 0.0f)
        {
            execState.TimeToPickNewTarget.SetRemainingTime(BSRandom::Float(fMinTime, fMaxTime));
            if (bInitialized)
            {
                do
                {
                    target->AdvanceToNextTarget();
                } while (!BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(target->GetRefOrContainer(targContext))
                         && target->GetHasFurtherTargets());
            }
        }
    }

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(target->GetRefOrContainer(targContext));
    if (sptarget)
    {
        process->SetProcedureHeadTrackTarget(&actor, sptarget);
        const BGSPackageDataBool* rotate = static_cast<const BGSPackageDataBool*>(Parameters.GetParam(4, arContext.QPackageData()));
        const bool bRotate = rotate ? rotate->QData() : false;
        const BGSPackageDataBool* sceneRotation = static_cast<const BGSPackageDataBool*>(Parameters.GetParam(1, arContext.QPackageData()));
        const bool bSceneRotation = sceneRotation ? sceneRotation->QData() : false;
        if (bRotate)
        {
            if (!actor.IsPathing())
            {
                const float fTolerance = fDefaultAngleTolerance.uValue.f * DEG_TO_RAD_BGSProcedureHeadtrack;
                NiPoint3 toTarget = sptarget->data.Location - actor.GetLocationOnActor();
                float fAngle = toTarget.GetZAngleFromVector() - actor.GetHeading();
                if (fAngle != 0.0f)
                {
                    if (fAngle < 0.0f)
                    {
                        if (fAngle > -3.14159265f)
                            fAngle = -fAngle;
                        else
                            fAngle += TWOPI_BGSProcedureHeadtrack;
                    }
                    else if (fAngle > 3.14159265f)
                    {
                        fAngle = TWOPI_BGSProcedureHeadtrack - fAngle;
                    }
                }
                if (fabs(fAngle) < fTolerance)
                    arContext.SetNodeSucceeded();
                else
                    actor.RequestRotate(sptarget->data.Location, fTolerance);
            }
        }
        else if (bSceneRotation)
        {
            actor.SetSceneRotationHeadTrack(true);
        }
    }
    else
    {
        arContext.SetNodeSucceeded();
    }
}
