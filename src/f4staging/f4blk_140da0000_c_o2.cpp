// src/f4staging/f4blk_140da0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "Setting.h"
#include <type_traits>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "NiPoint3A.h"

// @f4 0x140dac090
namespace f4m_140dac090 {
// src: PC_PDB_2019 0x140dac090
class Actor;

struct DetectionFormulaData
{
    DetectionFormulaData();
    int eType;          // +0x00
    char pad04[0x60];
    bool bFlag64;       // +0x64
    bool bFlag65;       // +0x65
    char pad66[0x1a];
};

bool FUN_140dcb920(Actor& arActor, Actor& arTarget, DetectionFormulaData& arData, int aiFlag); // GatherDetectionFormulaData

class AiFormulas
{
public:
    static void CalculateDetectionFormula(Actor& arActor, Actor& arTarget, DetectionFormulaData& arData);
    static float CalculateDetectionRange(const DetectionFormulaData& arData, float afDetectionLevel);
};

class Actor
{
public:
    char pad[0x300];
    void* pCurrentProcess; // +0x300
    float CalculateDetectionRange(Actor& arTarget, float afDetectionLevel);
};

float Actor::CalculateDetectionRange(Actor& arTarget, float afDetectionLevel)
{
    float fRange = -3.402823466e+38f;
    DetectionFormulaData detectionData;
    detectionData.bFlag64 = true;
    detectionData.bFlag65 = true;
    detectionData.eType = 2;
    if (pCurrentProcess && arTarget.pCurrentProcess && FUN_140dcb920(*this, arTarget, detectionData, true))
    {
        AiFormulas::CalculateDetectionFormula(*this, arTarget, detectionData);
        fRange = AiFormulas::CalculateDetectionRange(detectionData, afDetectionLevel);
    }
    return fRange;
}
}   // namespace f4m_140dac090

// @f4 0x140dac140
namespace f4m_140dac140 {
class AIProcess;

struct DetectionFormulaData
{
    int eType;                  // 0x00
    char pad04[0x34];
    float fTargetAngle;         // 0x38
    float fTargetVerticalAngle; // 0x3c
    char pad40[0x24];
    bool bFlagA;                // 0x64
    bool bFlagB;                // 0x65
    char pad66[0x1a];
    DetectionFormulaData();
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* currentProcess;     // 0x300

    AIProcess* GetCurrentProcess() const { return currentProcess; }
    float CalculateVisualDetectionRange(Actor& arTarget, float afTargetAngle, float afTargetVerticalAngle, float afDetectionLevel);
};

class AiFormulas
{
public:
    static void CalculateDetectionFormula(Actor& arActor, Actor& arTarget, DetectionFormulaData& arData);
    static float CalculateDetectionRange(const DetectionFormulaData& arData, float afDetectionLevel);
};

bool FUN_140dcb920(Actor* apActor, Actor* apTarget, DetectionFormulaData& arData, int aiType);

extern const float DAT_143719968;
extern const float DAT_145ac66e0;
extern const float DAT_142c4b1a0;
extern const float DAT_142c4b1f4;

// src: PC_PDB_2019 0x140dac140
float Actor::CalculateVisualDetectionRange(Actor& arTarget, float afTargetAngle, float afTargetVerticalAngle, float afDetectionLevel)
{
    DetectionFormulaData detectionData;
    detectionData.bFlagB = true;
    detectionData.eType = 2;
    detectionData.fTargetAngle = afTargetAngle;
    detectionData.bFlagA = DAT_145ac66e0 * DAT_143719968 * DAT_142c4b1a0 > afTargetAngle;
    detectionData.fTargetVerticalAngle = afTargetVerticalAngle;
    if (GetCurrentProcess() && arTarget.GetCurrentProcess() && FUN_140dcb920(this, &arTarget, detectionData, 2))
    {
        AiFormulas::CalculateDetectionFormula(*this, arTarget, detectionData);
        return AiFormulas::CalculateDetectionRange(detectionData, afDetectionLevel);
    }
    return DAT_142c4b1f4;
}
}   // namespace f4m_140dac140

// @f4 0x140dac230
namespace f4m_140dac230 {
// src: PC_PDB_2019 0x140dac230 (Actor::CalculateSoundDetectionRange(Actor&, bool, float) in f4decomp_symbols.json)

struct AIProcess140dac230;

struct DetectionFormulaData
{
    DetectionFormulaData();

    uint8_t pad00[0x65];
    bool soundOnly;  // 65
    uint8_t pad66[0x80 - 0x66];
};

struct Actor140dac230
{
    float FUN_140dac230(Actor140dac230& target, bool soundOnly, float distance);
    bool FUN_140dcb920(Actor140dac230& target, DetectionFormulaData& data, uint32_t type);

    uint8_t pad000[0x300];
    AIProcess140dac230* currentProcess;  // 300
};

void FUN_14065c500(Actor140dac230& actor, Actor140dac230& target, DetectionFormulaData& data);
float FUN_14065cac0(const DetectionFormulaData& data, float distance);

float Actor140dac230::FUN_140dac230(Actor140dac230& target, bool soundOnly, float distance)
{
    float range = -FLT_MAX;
    DetectionFormulaData data;
    data.soundOnly = soundOnly;
    if (currentProcess && target.currentProcess && FUN_140dcb920(target, data, 3)) {
        FUN_14065c500(*this, target, data);
        range = FUN_14065cac0(data, distance);
    }
    return range;
}
}   // namespace f4m_140dac230

// @f4 0x140dac2e0
namespace f4m_140dac2e0 {
class TESObjectCELL
{
public:
    std::aligned_storage<0x40, 8>::type formComponents;
    uint8_t cellFlags;  // src: reasoned name for the cell type flags

    enum { kInterior = 1 };
};

class TESWorldSpace
{
public:
    std::aligned_storage<0x190, 8>::type worldspaceData;
    TESWorldSpace* parentWorld;  // src: reasoned name from the parent world test
};

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldSpace() const;  // src: PC_PDB_2019 0x14040f290

    std::aligned_storage<0xb8, 8>::type referenceData;
    TESObjectCELL* parentCell;  // src: reasoned name from the interior cell test
    std::aligned_storage<0x50, 8>::type referenceState;
};

class AIProcess
{
public:
    float GetActorLightLevel() const;  // src: PC_PDB_2019 0x140e460c0
    void SetShouldCalculateLight();  // src: PC_PDB_2019 0x140e76f40
};

class Actor : public TESObjectREFR
{
public:
    float CalculateNormalizedLightLevel() const;

    std::aligned_storage<0x1f0, 8>::type actorBaseAndEditorData;
    AIProcess* pCurrentProcess;  // src: PC_PDB_2019 0x140dac2e0
};

// src: PC_PDB_2019
extern SettingT<GameSettingCollection> iLightLevelMax;
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakLightMult;

// src: PC_PDB_2019 0x140dac2e0
float Actor::CalculateNormalizedLightLevel() const
{
    float lightLevel = 0.0f;
    if (pCurrentProcess)
    {
        lightLevel = pCurrentProcess->GetActorLightLevel();
        pCurrentProcess->SetShouldCalculateLight();

        bool exterior;
        if (parentCell && (parentCell->cellFlags & TESObjectCELL::kInterior))
        {
            exterior = false;
        }
        else
        {
            exterior = true;
            TESWorldSpace* world = GetWorldSpace();
            if (world && world->parentWorld)
                exterior = false;
        }

        const float maxLightLevel = static_cast<float>(iLightLevelMax.uValue.i);
        if (lightLevel >= maxLightLevel)
            lightLevel = maxLightLevel;

        const float lightMultiplier = exterior ? fSneakLightExteriorMult.uValue.f : fSneakLightMult.uValue.f;
        lightLevel *= lightMultiplier;
    }
    return lightLevel;
}
}   // namespace f4m_140dac2e0

// @f4 0x140dac3b0
namespace f4m_140dac3b0 {
extern uint8_t DAT_1458d5120;
extern const float DAT_142c49180;
inline bool HasNumericQueryFlag(uint32_t flags) { return (flags >> 15) & 1; }
// src: reasoned — evaluates a flagged numeric property and applies its unit
// conversion.
float GetConvertedNumericProperty(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  const void *state = *reinterpret_cast<void **>(data + 0x418);
  float value = 0.0f;
  if (HasNumericQueryFlag(*reinterpret_cast<const uint32_t *>(
          static_cast<const uint8_t *>(state) + 0x1A0))) {
    void *component = data + 0x48;
    typedef void (*ReadProperty)(void *, const void *, float *);
    (*static_cast<ReadProperty **>(component))[19](component, &DAT_1458d5120,
                                                   &value);
  }
  value *= DAT_142c49180;
  return value;
}
}   // namespace f4m_140dac3b0

// @f4 0x140dac410
namespace f4m_140dac410 {
class TESPackage;
class TESAIForm {
public:
    bool HasAnAggroRadius() const;
    unsigned int GetAggroRadius(unsigned int radius) const;
};

class TESNPC {
    unsigned char beforeAIData[0xf8];
public:
    TESAIForm aiData;
};

class ActorPackage {
    BSSpinLock packageLock;
public:
    TESPackage* package;
private:
    unsigned char unmodeledPackageState[0x18];
    unsigned short modifiedInterruptFlag;
public:
    bool UsesAggroRadius() const { return (modifiedInterruptFlag >> 6) & 1; }
};

bool HasOptionalByteAt10Offset575(const unsigned char* const* processState);

class AIProcess {
    const unsigned char* processState[3];
    ActorPackage package;
public:
    ActorPackage* GetActorPackageThatIsRunning();
    ActorPackage* GetCurrentActorPackage() { return package.package ? &package : nullptr; }
    bool HasAggroRadiusOverride() const { return HasOptionalByteAt10Offset575(processState); }
};

class NiPoint3A {
public:
    NiPoint3A operator-(const NiPoint3A& other) const {
        NiPoint3A result;
        result.value = _mm_sub_ps(value, other.value);
        return result;
    }

    float DistanceSquared(const NiPoint3A& other) const {
        const NiPoint3A offset = *this - other;
        const float y = offset.value.m128_f32[1];
        const float x = offset.value.m128_f32[0];
        const float z = offset.value.m128_f32[2];
        return x * x + y * y + z * z;
    }

private:
    __m128 value;
};

enum ACTOR_AGGRO_RADIUS { kFirstRadius = 0, kAllRadii = 3 };

class Actor {
public:
    bool IsTargetInAggroRadius(Actor* target, ACTOR_AGGRO_RADIUS radius);

private:
    enum Flag : unsigned char { kCommanded = 1 };

    ActorPackage* GetCurrentActorPackage() {
        if (!currentProcess)
            return nullptr;
        ActorPackage* package = currentProcess->GetCurrentActorPackage();
        if (actorFlags & kCommanded)
            package = currentProcess->GetActorPackageThatIsRunning();
        return package;
    }

    unsigned char beforePosition[0xd0];
    NiPoint3A position;
    TESNPC* baseObject;
    unsigned char beforeProcess[0x300 - 0xe8];
    AIProcess* currentProcess;
    unsigned char beforeActorFlags[0x43e - 0x308];
    unsigned char actorFlags;
};

// src: PC_PDB_2019 0x140dac410
bool Actor::IsTargetInAggroRadius(Actor* target, ACTOR_AGGRO_RADIUS radius) {
    if (baseObject->aiData.HasAnAggroRadius() && !(currentProcess && currentProcess->HasAggroRadiusOverride())) {
        ActorPackage* package = GetCurrentActorPackage();
        if (!package || package->UsesAggroRadius()) {
            unsigned int maxRadius = 0;
            if (radius == kAllRadii) {
                for (unsigned int index = kFirstRadius; index < kAllRadii; ++index) {
                    const unsigned int limit = baseObject->aiData.GetAggroRadius(index);
                    maxRadius = maxRadius > limit ? maxRadius : limit;
                }
            } else {
                maxRadius = baseObject->aiData.GetAggroRadius(radius);
            }
            if (maxRadius != 0 &&
                !(position.DistanceSquared(target->position) >= static_cast<float>(maxRadius * maxRadius)))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_140dac410

// @f4 0x140dacb70
namespace f4m_140dacb70 {
struct BSHandleRefObject {
    virtual void vf0() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
    __forceinline void DecRefCount() throw() {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR {
    char pad0[0x20];
    BSHandleRefObject refs;
};

struct RefPtr {
    TESObjectREFR* p;
    __forceinline RefPtr() throw() : p(0) {}
    __forceinline ~RefPtr() throw() { if (p) p->refs.DecRefCount(); }
};

struct NamedThing {
    char pad0[0x50];
    BSFixedString name;
};

struct BSPathingRequest {
    virtual void DeleteThis(int) throw();
    virtual int GetId() throw();
    volatile long m_refCount;
    char pad0c[0x134];
    uint32_t hRef;
    char pad144[0x1c];
    int iAction;
    uint32_t hTarget;
    char pad168[0x18];
    NamedThing* p180;
    NamedThing* p188;
};

struct ReqPtr {
    BSPathingRequest* p;
    __forceinline ReqPtr() throw() : p(0) {}
    __forceinline ~ReqPtr() throw() {
        BSPathingRequest* q = p;
        if (q && _InterlockedDecrement(&q->m_refCount) == 0) q->DeleteThis(1);
    }
};

struct ActionList {
    char pad0[0x20];
    void* actions[1];
};

struct ActionData;
struct Actor;
struct FW { float f; __forceinline FW(float v) throw() : f(v) {} };
void FUN_14016a990(ActionData*, int, Actor*, void*, TESObjectREFR*, FW) throw();
void FUN_141b41ca0(BSFixedString*) throw();
void FUN_141b41e60(BSFixedString*) throw();
void FUN_14016a880(ActionData*) throw();
extern char DAT_142c4a2a8[];
extern char DAT_142c4a270[];
struct ActionData {
    void* vtable;
    char pad8[0x20];
    BSFixedString str1;
    BSFixedString str2;
    uint32_t f38;
    char pad3c[4];
    __m128i xmm;
    uint32_t f50;
    char pad54[4];
    uint32_t f58;
    char pad5c[4];
    __forceinline ActionData(int prio, Actor* src, void* action, TESObjectREFR* target, FW data) throw() {
        FUN_14016a990(this, prio, src, action, target, data);
        FUN_141b41ca0(&str1);
        FUN_141b41ca0(&str2);
        f38 = 0;
        xmm = _mm_setzero_si128();
        f50 = 0;
        f58 = 0;
        vtable = DAT_142c4a2a8;
    }
    __forceinline ~ActionData() throw() {
        vtable = DAT_142c4a270;
        FUN_141b41e60(&str2);
        FUN_141b41e60(&str1);
        FUN_14016a880(this);
    }
};

struct Actor;

extern void* DAT_145aa4710;

void* FUN_140dadfb0(Actor*) throw();
void FUN_140f21130(void*, ReqPtr*) throw();
int FUN_1407932a0() throw();
__declspec(noalias) void FUN_14000ac90(uint32_t*, RefPtr*) throw();
ActionList* FUN_14006b2a0() throw();
void FUN_141b41ed0(BSFixedString*, BSFixedString*) throw();
bool FUN_14072af80(void*, TESObjectREFR*, TESObjectREFR*) throw();
void FUN_140e20fb0(void*, ActionData*) throw();

struct Actor {
    void FUN_140dacb70() throw();
};

void Actor::FUN_140dacb70() throw()
{
    ReqPtr sprequest;
    FUN_140f21130(FUN_140dadfb0(this), &sprequest);
    if (sprequest.p && sprequest.p->GetId() == FUN_1407932a0()) {
        BSPathingRequest* req = sprequest.p;
        RefPtr spref;
        FUN_14000ac90(&req->hRef, &spref);
        RefPtr sptarget;
        FUN_14000ac90(&req->hTarget, &sptarget);
        int idx = req->iAction;
        ActionList* list = FUN_14006b2a0();
        ActionData actionData(0, this, list->actions[idx], sptarget.p, FW(0.0f));
        if (FUN_14072af80((char*)req->p180 + 0x20, spref.p, sptarget.p))
            FUN_141b41ed0(&actionData.str1, &req->p180->name);
        else
            FUN_141b41ed0(&actionData.str1, &req->p188->name);
        FUN_140e20fb0(DAT_145aa4710, &actionData);
    }
}
}   // namespace f4m_140dacb70

// @f4 0x140dacfa0
namespace f4m_140dacfa0 {
class BGSAction;
class TESIdleForm;
class TESConditionItem;

// src: reasoned name for the flight state set after a failed hover action.
enum FLY_STATE { kFlyStateHovering = 3 };

extern "C" void FUN_141b41ca0(BSFixedString*);
extern "C" void FUN_141b41e60(BSFixedString*);
extern "C" BSFixedString& FUN_141b41ed0(BSFixedString*, const BSFixedString&);
extern "C" unsigned int FUN_140793e60();
extern const float DAT_142c48d68;

// src: PC_PDB_2019 0x14016a990, with the layout from Actor::StopHover.
class ActionInput {
public:
    enum ACTIONPRIORITY { kNormal = 0 };

    struct Data {
        Data() : value(0.0f) {}

        union {
            float value;
            unsigned int equipIndex;
        };
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

private:
    TESObjectREFR* subject;
    TESObjectREFR* target;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

// src: Actor::StopHover.
class ActionOutput {
public:
    ActionOutput()
    {
        FUN_141b41ca0(&animEvent);
        FUN_141b41ca0(&targetAnimEvent);
        sequenceType = kNoSequence;
        idleSequence = nullptr;
        selectedIdle = nullptr;
        sequenceIndex = 0;
    }

    ~ActionOutput()
    {
        FUN_141b41e60(&targetAnimEvent);
        FUN_141b41e60(&animEvent);
    }

    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    enum SequenceType { kNoSequence } sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;
};

// src: Actor::StopHover.
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() {}

protected:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action,
                  TESObjectREFR* target, Data data)
        : ActionInput(priority, subject, action, target, data), flags(0) {}

private:
    unsigned int flags;
};

// src: Actor::StopHover.
class TESActionData : public BGSActionData {
public:
    virtual ~TESActionData() {}

    TESActionData(TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(kNormal, subject, action, target, data) {}
};

static_assert(sizeof(TESActionData) == 0x60, "TESActionData layout");

class BGSDefaultObjectManager;

// src: PC_PDB_2019 0x14006b2a0.
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// src: Actor::StopHover, with the start-hover action index inferred from its slot.
enum DEFAULT_OBJECT { kActionStartHover = 0x4f, kTotalDefaultObjects = 0x18a };

class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm* objects[kTotalDefaultObjects];
};

// src: Actor::StopHover, which uses the same event-name member.
class TESIdleForm : public TESForm {
private:
    // src: Reasoned prefix from the idle condition, child, and event members.
    TESConditionItem* conditions;
    uint32_t idleFlags;
    TESIdleForm** children;
    TESIdleForm* parent;
    TESIdleForm* previous;
    BSFixedString animationFile;

public:
    BSFixedString eventName;
};

// src: PC_PDB_2019 0x142503660. The location follows the goal's facing data.
class BSPathingGoal {
public:
    float GetZAngle(const NiPoint3&, float) const;

private:
    std::aligned_storage<0x10, 8>::type faceTarget;

public:
    BSPathingLocation destination;
};

// src: Actor::StopHover for the request hierarchy and intrusive reference count.
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    mutable long refCount;

private:
    BSPathingLocation start;
    float startAngle;

public:
    BSPathingGoal goal;

private:
    // The flight request follows the base request's search parameters.
    std::aligned_storage<0xb8, 8>::type pathSearchData;
};

// src: RTTI.
class PathingRequest : public BSPathingRequest {};

// src: RTTI, with the flight request fields from Actor::StopHover.
class PathingRequestFly : public PathingRequest {
private:
    unsigned int conditionSubjectHandle;
    unsigned int flightFlags;
};

// src: Actor::StopHover for the adjacent idle field. The start idle and hover
// position are named for their use in preparing the hover action.
class PathingRequestFlyHover : public PathingRequestFly {
public:
    TESIdleForm* hoverIdle;

private:
    NiPoint3A hoverOrientation;

public:
    NiPoint3 hoverPosition;
};

static_assert(sizeof(BSPathingRequest) == 0x140, "BSPathingRequest layout");

// src: Actor::StopHover, with the policy template from the request signature.
template <>
class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(nullptr) {}

    ~BSTSmartPointer() { Release(pPtr); }

    BSPathingRequest* get() const { return pPtr; }
    BSPathingRequest* operator->() const { return pPtr; }

private:
    static void Release(BSPathingRequest* request)
    {
        if (request && _InterlockedDecrement(&request->refCount) == 0)
            delete request;
    }

    BSPathingRequest* pPtr;
};

// src: PC_PDB_2019 0x140f21130.
class ActorMover {
public:
    bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) const;
};

// src: PC_PDB_2019 0x140e20fb0.
class ActorMediator {
public:
    bool DoAction(BGSActionData&);
};

// src: PC_PDB_2019, ActorMediator::pinstanceS.
extern ActorMediator* DAT_145aa4710;

extern "C" ActorMover* FUN_140dadfb0(const Actor*);
extern "C" bool FUN_140db8230(Actor*, FLY_STATE);
extern "C" void FUN_140dc4f30(Actor*, const NiPoint3&, const NiPoint3&);

// src: PC_PDB_2019 0x140dacfa0, Actor::StartHover.
extern "C" void FUN_140dacfa0(Actor* actor)
{
    const BGSDefaultObjectManager& defaults = BGSDefaultObjectManager::QInstance();
    BGSAction* action = reinterpret_cast<BGSAction*>(defaults.objects[kActionStartHover]);
    TESObjectREFR* subject = actor;
    TESActionData actionData(subject, action, nullptr, ActionInput::Data());

    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sprequest;
    FUN_140dadfb0(actor)->GetCurrentRequest(sprequest);
    if (sprequest.get() && sprequest->GetType() == FUN_140793e60()) {
        PathingRequestFlyHover* hover = static_cast<PathingRequestFlyHover*>(sprequest.get());
        if (const TESIdleForm* idle = hover->hoverIdle)
            FUN_141b41ed0(&actionData.animEvent, idle->eventName);

        const BSPathingGoal& goal = sprequest->goal;
        const NiPoint3 targetRotation = {
            0.0f, 0.0f, goal.GetZAngle(goal.destination.Location, DAT_142c48d68)
        };
        FUN_140dc4f30(actor, hover->hoverPosition, targetRotation);
    }

    if (!DAT_145aa4710->DoAction(actionData))
        FUN_140db8230(actor, kFlyStateHovering);
}
}   // namespace f4m_140dacfa0
