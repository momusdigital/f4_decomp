// Functions of shared/ai/BGSProcedureHover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "AIProcess.h"
#include "shared/BGSPackageDataList.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/CustomActorPackageData.h"

// @f4 0x1406e5650  shared/ai/BGSProcedureHover.cpp:295
namespace ns_BGSProcedureHover_ProcessHigh {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class Actor;
class ActorState;
class TESObjectREFR;
class BGSProcedureHover;

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern const __m128 DirectX_g_XMInfinity;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3& pos) : x(pos.x), y(pos.y), z(pos.z) {}
    NiPoint3A operator-(const NiPoint3A& rhs) const {
        NiPoint3A difference;
        _mm_store_ps(&difference.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
        return difference;
    }
    float Length() const {
        __m128 point = _mm_load_ps(&x);
        __m128 square = _mm_mul_ps(point, point);
        __m128 yz = _mm_shuffle_ps(square, square, _MM_SHUFFLE(1, 2, 1, 2));
        square = _mm_add_ss(square, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        square = _mm_add_ss(square, yz);
        square = _mm_shuffle_ps(square, square, 0);
        __m128 root = _mm_sqrt_ps(square);
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(root, DirectX_g_XMInfinity), root));
    }
    float x, y, z, w;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}
    Handle handle;
};

struct BSIntrusiveRefCounted {
    void IncRef() { _InterlockedIncrement(&refCount); }
    bool DecRef() { return _InterlockedDecrement(&refCount) == 0; }
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* pointer) {
        if (pointer) {
            pointer->IncRef();
        }
    }
    template <class T> static void Release(T* pointer) {
        if (pointer && pointer->DecRef()) {
            delete pointer;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(T* value) : pointer(value) { RefCount::Acquire(pointer); }
    BSTSmartPointer(const BSTSmartPointer& rhs) : pointer(rhs.pointer) { RefCount::Acquire(pointer); }
    ~BSTSmartPointer() { RefCount::Release(pointer); }
    T* get() const { return pointer; }
    bool operator==(const BSTSmartPointer& rhs) const { return pointer == rhs.pointer; }
    T* operator->() const { return pointer; }
    template <class U>
    const BSTSmartPointer& operator=(const BSTSmartPointer<U, RefCount>& rhs) {
        T* previous = pointer;
        T* value = rhs.get();
        RefCount::Acquire(value);
        pointer = value;
        RefCount::Release(previous);
        return *this;
    }
private:
    BSTSmartPointer& operator=(const BSTSmartPointer&);
    T* pointer;
};

struct BSPathingFaceTarget {
    enum Mode { kNone, kAngle, kPoint, kDirection };
    explicit BSPathingFaceTarget(float heading)
        : mode(kAngle), point(NiPoint3_INFINITY_POINT3), angle(heading), tolerance(0.0f), maxTolerance(0.0f) {}
    Mode mode;
    NiPoint3 point;
    float angle;
    float tolerance;
    float maxTolerance;
};

class BSPathingGoal {
public:
    void SetFaceTarget(const BSPathingFaceTarget& target);
    char goalData[0x40];
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    char requestData[0x3c];
    BSPathingGoal goal;
    char pathData[0xb8];
};

class PathingRequest : public BSPathingRequest {};

class PathingRequestFly : public PathingRequest {
public:
    BSPointerHandle<TESObjectREFR> actorHandle;
    char flightData[0x1c];
};

void* AllocateDefaultAlignedBytes(size_t size);

class PathingRequestFlyHover : public PathingRequestFly {
public:
    PathingRequestFlyHover();
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
    char hoverData[0x28];
};
static_assert(sizeof(PathingRequestFlyHover) == 0x188, "Hover path request size");

extern const BSFixedString IMovementQueryPathingState_TypeString;

class IMovementQueryPathingState {
public:
    enum REQUEST_QUERY_RESULT { kNo, kYes, kUnknown };
    virtual ~IMovementQueryPathingState();
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& request) const = 0;
    virtual void ReservedRequestQuery() = 0;
    virtual REQUEST_QUERY_RESULT IsRequestComplete(const BSTSmartPointer<BSPathingRequest>& request) const = 0;
    virtual REQUEST_QUERY_RESULT CanRetryRequest(const BSTSmartPointer<BSPathingRequest>& request) const = 0;
};

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void ReservedControllerSlot1() = 0;
    virtual void ReservedControllerSlot2() = 0;
    virtual void* GetInterface(const BSFixedString& interfaceName) = 0;
};

class MovementControllerAI : public BSIntrusiveRefCounted, public IMovementControllerRegisterInterface {};

class MovementControllerNPC : public MovementControllerAI {};

struct ActorReferenceVTable {
    void* precedingMethods[0x7c8 / sizeof(void*)];
    void (*InitiateGetUpPackage)(Actor* actor);
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    const ActorReferenceVTable* referenceVTable;
    char referenceData[0xc8];
    NiPoint3A position;
    char extraReferenceData[0x38];
};

enum FLY_STATE { kGrounded = 0, kCruising = 2, kHovering = 3, kPerched = 5 };
struct ActorStateVTable {
    void* precedingMethods[0x100 / sizeof(void*)];
    bool (*IsHovering)(const ActorState* state);
};

class ActorState {
public:
    FLY_STATE GetFlyState() const { return static_cast<FLY_STATE>(flyState); }
    const ActorStateVTable* vtable;
    unsigned movementState : 14;
    unsigned flyState : 3;
    unsigned otherState : 15;
    unsigned combatState;
};

class Actor : public TESObjectREFR {
public:
    bool CanFly() const;
    bool IsMidAction();
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& request, const NiPoint3& position,
                      TESObjectCELL* cell, TESWorldSpace* world, float radius,
                      BSPathingAvoidNodeArray* avoidNodes, bool useCurrentPath);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& request);

    void InitiateGetUpPackage() { referenceVTable->InitiateGetUpPackage(this); }
    char referenceTail[8];
    ActorState actorState;
    char actorData[0x1c8];
    AIProcess* currentProcess;
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void ReservedLocationSlot1() = 0;
    virtual void ReservedLocationSlot2() = 0;
    virtual void ReservedLocationSlot3() = 0;
    virtual void ReservedLocationSlot4() = 0;
    virtual bool IsRefAt(TESObjectREFR* ref) const = 0;
    virtual float GetAngleZ() const = 0;
    virtual const NiPoint3& GetPosition() const = 0;
    virtual TESObjectCELL* GetCell() const = 0;
    virtual TESWorldSpace* GetWorldSpace() const = 0;
    virtual void ReservedLocationSlot10() = 0;
    virtual float GetRadius() const = 0;
    virtual void ReservedLocationSlot12() = 0;
    virtual void ReservedLocationSlot13() = 0;
    virtual void ReservedLocationSlot14() = 0;
    virtual void ReservedLocationSlot15() = 0;
    virtual void ReservedLocationSlot16() = 0;
    virtual bool HasPosition() const = 0;
};

class BGSProcedureHoverExecState {
public:
    void* vtable;
    const IAIWorldLocation* location;
    BSTSmartPointer<PathingRequest> activeRequest;
};

class TESQuest;
struct BGSProcessParams {
    Actor* rProcessingActor;
    TESQuest* pQuest;
    BGSPackageDataList* PackageData;
};

void* PackageDataArray_GetAt(void* data, unsigned index, void* customData);

class BGSProcessContext {
public:
    void SetNodeSucceeded();
    BGSPackageDataList* GetCustomData() const { return processData->PackageData; }
    BGSProcessParams* processData;
    BGSProcedureHoverExecState* execState;
};

struct BGSProcedureHoverVTable {
    void* precedingMethods[0x48 / sizeof(void*)];
    void (*UpdateExecState)(const BGSProcedureHover* procedure, BGSProcessContext& context);
};

struct BGSPackageDataFloat;

struct ParameterArray {
    const BGSPackageDataFloat* GetFloat(unsigned index, BGSPackageDataList* customData) const {
        return static_cast<const BGSPackageDataFloat*>(PackageDataArray_GetAt(
            const_cast<ParameterArray*>(this), index, customData));
    }
    void* ParametersA_pBuffer;
    char indexData[0x10];
    bool bPointerMode;
};
struct BGSPackageDataFloat {
    char packageData[0x10];
    float value;
};

class BGSProcedureHover {
protected:
    void ProcessHigh(BGSProcessContext& context) const;
    const BGSProcedureHoverVTable* vtable;
    ParameterArray params;
};

extern BGSAIOperationsMeter* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern __declspec(thread) unsigned etMemContextS;

class ScopedPathingCategory {
public:
    explicit ScopedPathingCategory(unsigned category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    ~ScopedPathingCategory() { etMemContextS = previous; }
private:
    unsigned previous;
};

extern "C" void UpdateActorSpeed(Actor* actor);

// src: PC_PDB_2019 0x1406e5650
void BGSProcedureHover::ProcessHigh(BGSProcessContext& arContext) const {
    Actor* actor = arContext.processData->rProcessingActor;
    BGSProcedureHoverExecState* state = arContext.execState;
    if (!actor->currentProcess) {
        return;
    }
    vtable->UpdateExecState(this, arContext);
    if (!actor->CanFly()) {
        return;
    }
    const ActorState& actorState = actor->actorState;
    FLY_STATE flight = actorState.GetFlyState();
    if (flight == kGrounded || flight == kPerched) {
        actor->InitiateGetUpPackage();
        return;
    }

    const IAIWorldLocation* location = state->location;
    NiPoint3 centerPos = location->GetPosition();
    bool hasPosition = location->HasPosition();
    const BGSPackageDataFloat* height = params.GetFloat(1, arContext.GetCustomData());
    const float altitude = hasPosition && height ? height->value : 0.0f;
    const ActorStateVTable* stateMethods = actorState.vtable;
    centerPos.z += altitude;

    bool atGoal;
    if (stateMethods->IsHovering(&actorState) &&
        (hasPosition ? (actor->position - NiPoint3A(centerPos)).Length() <= location->GetRadius()
                     : location->IsRefAt(actor))) {
        atGoal = true;
    } else {
        atGoal = false;
    }
    bool checkGoal = true;
    if (state->activeRequest.get()) {
        BSTSmartPointer<MovementControllerNPC> controller = actor->QMovementControllerNPC();
        if (controller == BSTSmartPointer<MovementControllerNPC>()) {
            goto checkHoverGoal;
        }

        IMovementQueryPathingState* query =
            static_cast<IMovementQueryPathingState*>(controller->GetInterface(IMovementQueryPathingState_TypeString));
        if (query) {
            BSTSmartPointer<BSPathingRequest> sprequest;
            query->GetCurrentRequest(sprequest);
            if (sprequest.get() && state->activeRequest.get() == sprequest.get()) {
                if (query->IsRequestComplete(sprequest) == IMovementQueryPathingState::kYes) {
                    checkGoal = false;
                    if (atGoal) {
                        arContext.SetNodeSucceeded();
                    }
                } else {
                    checkGoal = query->CanRetryRequest(sprequest) == IMovementQueryPathingState::kYes;
                }
            }
        }
    }

checkHoverGoal:
    if (!checkGoal || actor->IsMidAction()) {
        return;
    }
    if (atGoal) {
        arContext.SetNodeSucceeded();
        return;
    }

    ScopedPathingCategory category(0x4a);
    BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->LogPathing();
    if (actor->actorState.GetFlyState() != kCruising) {
        actor->InitiateGetUpPackage();
        return;
    }

    BSTSmartPointer<PathingRequestFlyHover> request = new PathingRequestFlyHover;
    actor->BuildRequest(request.get(), centerPos, location->GetCell(), location->GetWorldSpace(),
                        location->GetRadius(), nullptr, false);
    request->actorHandle = actor->GetHandle();
    BSPathingFaceTarget faceTarget(location->GetAngleZ());
    request->goal.SetFaceTarget(faceTarget);
    if (actor->SetPathfindingGoal(request.get())) {
        state->activeRequest = request;
    }
    UpdateActorSpeed(actor);
}
}   // namespace ns_BGSProcedureHover_ProcessHigh

// @f4 0x1406e5b20  shared/ai/BGSProcedureHover.cpp:423
namespace ns_BGSProcedureHover_ProcessLow {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class TESObjectREFR;
class BGSProcessContext;

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

    float x;
    float y;
    float z;
};

extern const __m128 DirectX_g_XMInfinity;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3A operator-(const NiPoint3A& rhs) const {
        NiPoint3A difference;
        _mm_store_ps(&difference.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
        return difference;
    }

    float Length() const {
        const __m128 point = _mm_load_ps(&x);
        __m128 squared = _mm_mul_ps(point, point);
        __m128 components = _mm_shuffle_ps(squared, squared, _MM_SHUFFLE(1, 2, 1, 2));
        squared = _mm_add_ss(squared, components);
        components = _mm_shuffle_ps(components, components, _MM_SHUFFLE(1, 1, 1, 1));
        squared = _mm_add_ss(squared, components);
        const __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0));
        return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
    }

    float x;
    float y;
    float z;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}

    Handle handle;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* pointer) {
        if (pointer) {
            _InterlockedIncrement(&pointer->refCount);
        }
    }

    template <class T> static void Release(T* pointer) {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0) {
            delete pointer;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    BSTSmartPointer(T* value) : pointer(value) { RefCount::Acquire(pointer); }
    BSTSmartPointer(const BSTSmartPointer& rhs) : pointer(rhs.pointer) {
        RefCount::Acquire(rhs.pointer);
    }
    ~BSTSmartPointer() { RefCount::Release(pointer); }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }
    const BSTSmartPointer& operator=(T* value);

private:
    T* pointer;
};

struct BSPathingFaceTarget {
    enum Mode { kNone, kAngle };

    explicit BSPathingFaceTarget(float heading)
        : mode(kAngle), point(NiPoint3_INFINITY_POINT3), angle(heading), tolerance(0.0f), maxTolerance(0.0f) {}

    Mode mode;
    NiPoint3 point;
    float angle;
    float tolerance;
    float maxTolerance;
};

class BSPathingGoal {
public:
    void SetFaceTarget(const BSPathingFaceTarget& target);

    char goalData[0x40];
};

class PathingRequest {
public:
    virtual ~PathingRequest();

    long refCount;
    char requestData[0x3c];
};

class BSPathingRequest : public PathingRequest {
public:
    BSPathingGoal goal;
    char pathingData[0xb0];
};

class PathingRequestFly : public BSPathingRequest {
public:
    char flightData[8];
    BSPointerHandle<TESObjectREFR> actorHandle;
    char flightTail[0xc];
};

void* AllocateDefaultAlignedBytes(size_t size);

class PathingRequestFlyHover : public PathingRequestFly {
public:
    PathingRequestFlyHover();
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }

    char hoverData[0x20];
    BSTArrayHeapAllocator hoverLocations;
    BSTArrayBase hoverLocationCount;
};

static_assert(sizeof(PathingRequestFlyHover) == 0x188, "Hover path request size");

extern const BSFixedString IMovementQueryPathingState_TypeString; // src: STRING "IMovementQueryPathingState"

class IMovementQueryPathingState {
public:
    enum REQUEST_QUERY_RESULT { kNo, kYes, kUnknown };

    virtual ~IMovementQueryPathingState();
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& request) const = 0;
    virtual void ReservedRequestQuery() = 0;
    virtual REQUEST_QUERY_RESULT IsRequestComplete(const BSTSmartPointer<BSPathingRequest>& request) const = 0;
    virtual REQUEST_QUERY_RESULT IsRequestFailed(const BSTSmartPointer<BSPathingRequest>& request) const = 0;
};

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void ReservedControllerSlot1() = 0;
    virtual void ReservedControllerSlot2() = 0;
    virtual void* GetInterface(const BSFixedString& interfaceName) = 0;

    long refCount;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    char referenceData[0xd0];
    NiPoint3A position;
    char referenceTail[0x40];
};

enum FLY_STATE { kCruising = 2, kHovering = 3 };

class ActorState {
public:
    enum { kFlyStateShift = 14, kFlyStateMask = 7u << kFlyStateShift };

    void* vtable;
    uint32_t stateBits;
    unsigned secondaryState;
};

class Actor : public TESObjectREFR {
public:
    bool CanFly() const;
    bool SetFlyState(FLY_STATE state);
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& request, const NiPoint3& position,
        TESObjectCELL* cell, TESWorldSpace* world, float radius, BSPathingAvoidNodeArray* avoidNodes, bool useCurrentPath);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& request);

    char referenceTail[8];
    ActorState actorState;
    char actorData[0x1c8];
    AIProcess* currentProcess;
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void ReservedLocationSlot1() = 0;
    virtual void ReservedLocationSlot2() = 0;
    virtual void ReservedLocationSlot3() = 0;
    virtual void ReservedLocationSlot4() = 0;
    virtual bool IsRefAt(TESObjectREFR* ref) const = 0;
    virtual float GetAngleZ() const = 0;
    virtual const NiPoint3& GetPosition() const = 0;
    virtual TESObjectCELL* GetCell() const = 0;
    virtual TESWorldSpace* GetWorldSpace() const = 0;
    virtual void ReservedLocationSlot10() = 0;
    virtual float GetRadius() const = 0;
    virtual void ReservedLocationSlot12() = 0;
    virtual void ReservedLocationSlot13() = 0;
    virtual void ReservedLocationSlot14() = 0;
    virtual void ReservedLocationSlot15() = 0;
    virtual void ReservedLocationSlot16() = 0;
    virtual bool HasPosition() const = 0;
};

class BGSProcedureHoverExecState {
public:
    void* vtable;
    const IAIWorldLocation* location;
    BSTSmartPointer<PathingRequest> activeRequest;
};

class TESQuest;
struct BGSProcessParams {
    Actor* rProcessingActor;
    TESQuest* pQuest;
    CustomActorPackageData* PackageData;
};

class BGSProcessContext {
public:
    void SetNodeSucceeded();

    BGSProcessParams* processData;
    BGSProcedureHoverExecState* execState;
};

struct BGSPackageDataFloat {
    char packageData[0x10];
    float value;
};

void* PackageDataArray_GetAt(void* data, unsigned index, void* customData);

struct ParameterArray {
    const BGSPackageDataFloat* GetFloat(unsigned index, CustomActorPackageData* customData) const {
        return static_cast<const BGSPackageDataFloat*>(
            PackageDataArray_GetAt(const_cast<ParameterArray*>(this), index, customData));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

class BGSProcedureBase {
protected:
    virtual ~BGSProcedureBase();
    virtual void ReservedProcedureSlot1() = 0;
    virtual void ReservedProcedureSlot2() = 0;
    virtual void ReservedProcedureSlot3() = 0;
    virtual void ReservedProcedureSlot4() = 0;
    virtual void ReservedProcedureSlot5() = 0;
    virtual void ReservedProcedureSlot6() = 0;
    virtual void ReservedProcedureSlot7() = 0;
    virtual void ReservedProcedureSlot8() = 0;
    virtual void UpdateExecState(BGSProcessContext& context) const = 0;

    ParameterArray params;
};

class BGSProcedureHover : public BGSProcedureBase {
protected:
    void ProcessLow(BGSProcessContext& context) const;
};

enum PathingCategory { kPackagePathing = 0x4a };
extern __declspec(thread) PathingCategory etMemContextS;

class ScopedPathingCategory {
public:
    explicit ScopedPathingCategory(PathingCategory category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    ~ScopedPathingCategory() { etMemContextS = previous; }

private:
    PathingCategory previous;
};

extern "C" void UpdateActorSpeed(Actor* actor);

// src: shared symbol map, BGSProcedureHover::ProcessLow
void BGSProcedureHover::ProcessLow(BGSProcessContext& arContext) const {
    Actor* actor = arContext.processData->rProcessingActor;
    BGSProcedureHoverExecState* state = arContext.execState;
    if (!actor->currentProcess) {
        return;
    }
    UpdateExecState(arContext);
    if (!actor->CanFly()) {
        return;
    }

    const IAIWorldLocation* location = state->location;
    NiPoint3 centerPos = location->GetPosition();
    const bool hasPosition = location->HasPosition();
    const BGSPackageDataFloat* height = params.GetFloat(1, arContext.processData->PackageData);
    const float altitude = hasPosition && height ? height->value : 0.0f;
    const float baseZ = centerPos.z;
    const uint32_t stateBits = actor->actorState.stateBits;
    centerPos.z = baseZ + altitude;
    const bool hovering = (stateBits & ActorState::kFlyStateMask) == (kHovering << ActorState::kFlyStateShift);

    const bool atGoal = hovering &&
        (hasPosition ? (actor->position - NiPoint3A(centerPos)).Length() <= location->GetRadius()
                     : location->IsRefAt(actor));

    bool needsRequest = true;
    if (state->activeRequest.get()) {
        const BSTSmartPointer<MovementControllerNPC> controller = actor->QMovementControllerNPC();
        if (controller.get()) {
            const IMovementQueryPathingState* query =
                static_cast<IMovementQueryPathingState*>(controller->GetInterface(IMovementQueryPathingState_TypeString));
            if (query) {
                BSTSmartPointer<BSPathingRequest> sprequest;
                query->GetCurrentRequest(sprequest);
                if (sprequest.get() && state->activeRequest.get() == sprequest.get()) {
                    if (query->IsRequestComplete(sprequest) == IMovementQueryPathingState::kYes) {
                        needsRequest = false;
                        if (atGoal) {
                            arContext.SetNodeSucceeded();
                        }
                    } else {
                        needsRequest = query->IsRequestFailed(sprequest) == IMovementQueryPathingState::kYes;
                    }
                }
            }
        }
    }
    if (!needsRequest) {
        return;
    }
    if (atGoal) {
        arContext.SetNodeSucceeded();
        return;
    }

    ScopedPathingCategory category(kPackagePathing);
    actor->SetFlyState(kCruising);
    const BSTSmartPointer<PathingRequestFlyHover> request = new PathingRequestFlyHover;
    actor->BuildRequest(request.get(), centerPos, location->GetCell(), location->GetWorldSpace(),
        location->GetRadius(), nullptr, false);
    request->actorHandle = actor->GetHandle();
    const BSPathingFaceTarget faceTarget(location->GetAngleZ());
    request->goal.SetFaceTarget(faceTarget);
    if (actor->SetPathfindingGoal(request.get())) {
        state->activeRequest = request.get();
    }
    UpdateActorSpeed(actor);
}
}   // namespace ns_BGSProcedureHover_ProcessLow

// @f4 0x1406e6280  shared/ai/BGSProcedureHover.cpp:565
namespace ns_BGSProcedureHoverExecState_InitLoadGame {
// src: PC_PDB_2019 0x1406e6280
class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

class BSPathingSolution
{
public:
    virtual ~BSPathingSolution();
    BSIntrusiveRefCounted kRef; // +0x08
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->kRef.iRefCount) == 0)
            delete p;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->kRef.iRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->kRef.iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

class Actor
{
public:
    void GetCurrentPathingRequest(BSTSmartPointer<BSPathingSolution>& arspSolution) throw(); // Actor::GetCurrentPathingSolution
};

class BGSLoadFormData
{
public:
    Actor* GetActor() throw();
};

class BGSLoadFormBuffer
{
public:
    char pad00[0x28];
    BGSLoadFormData kFormData;  // +0x28
    char pad29[0x48 - 0x29];
    volatile unsigned char ucFlags; // +0x48
    bool GetFlag5() const { unsigned char f = ucFlags >> 5; return f & 1; }
};

class IProcedureTreeExecState
{
public:
    virtual void vf00(); virtual void CleanUp(); virtual void RecycleChildren(); virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation(); virtual void QType(); virtual void SaveGame(); virtual void LoadGame();
    virtual void GetParentCell(); virtual void GetWorldSpace(); virtual void GetOuterBoundRadius(); virtual void GetRadius();
    virtual void IsMobile(); virtual void GetPathingShouldOrientAtEnd(); virtual void GetPreferSoftPathing(); virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation(); virtual void IsSpherical(); virtual void GetAsRef(); virtual void IsValid();
    virtual void IsAirborne(); virtual void GetHeight(); virtual void SetRadius(); virtual void vf23();
    virtual void vf24(); virtual void vf25();
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer); // slot 26
};

class BGSProcedureHoverExecState : public IProcedureTreeExecState
{
public:
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    IProcedureTreeExecState* pSubState;               // +0x08
    BSTSmartPointer<BSPathingSolution> spPathing;      // +0x10
    bool bStarted;                                     // +0x18
};

void BGSProcedureHoverExecState::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!apLoadGameBuffer->GetFlag5() && bStarted)
    {
        Actor* pActor = apLoadGameBuffer->kFormData.GetActor();
        if (pActor)
        {
            BSTSmartPointer<BSPathingSolution> sprequest;
            pActor->GetCurrentPathingRequest(sprequest);
            spPathing = sprequest;
        }
    }
    if (pSubState)
        pSubState->InitLoadGame(apLoadGameBuffer);
}
}   // namespace ns_BGSProcedureHoverExecState_InitLoadGame

// @f4 0x1406e6cc0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureHover_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureHover : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureHover();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureHover_IProcedure_Create()
{
    return new BGSProcedureHover();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureHover_IProcedure_Create
