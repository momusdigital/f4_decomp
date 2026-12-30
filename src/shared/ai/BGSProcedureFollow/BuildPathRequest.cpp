#include "f4_common.h"
#include "MagicTarget.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <float.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "BSPathingLocation.h"

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1406df100 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and
// virtual slots of the stand-in types; untouched ranges are gaps named by their offset)

class BSPathingCell;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSPathingAvoidNodeArray;
class IDebugText;
class IMovementParameters;
namespace Movement
{
    struct MaxSpeeds;
}
class TESBoundObject;
class TESObjectCELL;
class TESWorldSpace;
struct BSNavmeshInfo;
template <class T, class TAllocator> class BSTArray;
class BSTArrayHeapAllocator;

// DirectX::g_XMInfinity (src: PDB 1.10.155), read through its placeholder because the shared map names it at no address.
extern __m128 DirectX_g_XMInfinity;
// Degrees-to-radians conversion factor (src: PDB 1.10.155), read through its placeholder because the shared map does not name it.
extern const float fDegreesToRadians;
// DEG_45 (src: PDB 1.10.155), file-static const float initialized dynamically (matching the unit's dynamic initializer).
static const float DEG_45_BGSProcedureFollow = fDegreesToRadians * 45.0f;

// src: PDB 1.10.155 (base, the constructors, the conversion, the assignments, the operators, NormalizeXM and
// Unitize with their parameters; the size, 0x10; the kit's NiPoint3A header carries only some of these, so this
// stand-in carries them all, counted debt)
class __declspec(align(16)) NiPoint3A : public NiPoint3 // aligned SIMD point: the aligned accesses need it
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    NiPoint3A(const NiPoint3A& rhs) { _mm_store_ps(&x, _mm_load_ps(&rhs.x)); }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }

    operator __m128() const { return _mm_load_ps(&x); }

    const NiPoint3A& operator=(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; return *this; }
    const NiPoint3A& operator=(const __m128& aXM) { _mm_store_ps(&x, aXM); return *this; }
    const NiPoint3A& operator=(const NiPoint3A& rhs) { _mm_store_ps(&x, _mm_load_ps(&rhs.x)); return *this; }

    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x))); }
    NiPoint3A operator-() const { return NiPoint3A(_mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&x))); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x))); }
    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(fScalar))); }
    float operator*(const NiPoint3A& pt) const;
    NiPoint3A operator/(float fScalar) const;
    NiPoint3A& operator+=(const NiPoint3A& pt);
    NiPoint3A& operator-=(const NiPoint3A& pt);
    NiPoint3A& operator*=(float fScalar)
    {
        _mm_store_ps(&x, _mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(fScalar)));
        return *this;
    }
    NiPoint3A& operator/=(float fScalar);

    static __m128 NormalizeXM(const __m128& aXM)
    {
        __m128 vLengthSq = _mm_mul_ps(aXM, aXM);
        __m128 vShuffle = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x99);
        vLengthSq = _mm_add_ss(vLengthSq, vShuffle);
        vShuffle = _mm_shuffle_ps(vShuffle, vShuffle, 0x55);
        vLengthSq = _mm_add_ss(vLengthSq, vShuffle);
        __m128 vLength = _mm_sqrt_ps(_mm_shuffle_ps(vLengthSq, vLengthSq, 0));
        __m128 vResult = _mm_div_ps(aXM, vLength);
        __m128 vNotZero = _mm_cmpneq_ps(_mm_setzero_ps(), vLength);
        vLength = _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity);
        vNotZero = _mm_and_ps(vNotZero, vResult);
        vNotZero = _mm_and_ps(vNotZero, vLength);
        return vNotZero;
    }

    void Unitize() { *this = NormalizeXM(*this); }
    float UnitizeGetLength();
    NiPoint3A Cross(const NiPoint3A& pt) const;
    NiPoint3A UnitCross(const NiPoint3A& pt) const;
    float Length() const;
    float SqrLength() const;
    float Dot(const NiPoint3A& pt) const;
    bool CloseEnough(const NiPoint3A& pt, float fEpsilon) const;

    uint8_t unknown00c[0x4];
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor, the assignment and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    template <class TFrom>
    BSTSmartPointer(const BSTSmartPointer<TFrom, RefCountPolicy>& arspOther) : pPtr(arspOther.pPtr)
    {
        RefCountPolicy<T>::Acquire(arspOther.pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr)
    {
        RefCountPolicy<T>::Acquire(arspOther.pPtr);
    }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};



// src: PDB 1.10.155 (enumerations FACE_TARGET_TYPE and GOAL_RADIUS_TYPE and their enumerators, members at their
// offsets, SetTargetType, SetRadiusType, SetAngleToFace and SetPointToFace with their parameters, the size, 0x50)
class BSPathingGoal
{
public:
    enum FACE_TARGET_TYPE
    {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 4,
        FACE_TARGET_POINT = 8,
        FACE_TARGET_POINT_HEADING = 12,
        FACE_TARGET_MASK = 12
    };

    enum GOAL_RADIUS_TYPE
    {
        GOAL_RADIUS_NONE = 0,
        GOAL_RADIUS_SOFT = 1,
        GOAL_RADIUS_HARD = 2,
        GOAL_RADIUS_MASK = 3
    };

    void SetTargetType(FACE_TARGET_TYPE aeType)
    {
        Location.uiClientData = (Location.uiClientData & ~FACE_TARGET_MASK) | aeType;
    }
    void SetRadiusType(GOAL_RADIUS_TYPE aeType)
    {
        Location.uiClientData = (Location.uiClientData & ~GOAL_RADIUS_MASK) | aeType;
    }
    void SetAngleToFace(float afTargetAngle, float afTolerance)
    {
        SetTargetType(FACE_TARGET_ANGLE);
        TargetPoint.x = afTargetAngle;
        if (afTolerance != FLT_MIN) fTargetAngleTolerance = afTolerance;
    }
    void SetPointToFace(const NiPoint3& arPoint, float afTolerance);

    NiPoint3 TargetPoint;               // 00
    float fTargetAngleTolerance;        // 0c
    BSPathingLocation Location;         // 10
    float fZDelta;                      // 40
    float fGoalRadius;                  // 44
    float fNormalizedSpeedAtGoal;       // 48
};

// src: PDB 1.10.155 (enumeration START_TANGENT_TYPE and its enumerators, members at their offsets, SetTangentType
// with its parameter, the size, 0x38)
class BSPathingStart
{
public:
    enum START_TANGENT_TYPE
    {
        START_TANGENT_NONE = 0,
        START_TANGENT_SET = 1,
        START_TANGENT_KEEP = 2,
        START_TANGENT_MASK = 3
    };

    void SetTangentType(START_TANGENT_TYPE aeType)
    {
        Location.uiClientData = (Location.uiClientData & ~START_TANGENT_MASK) | aeType;
    }

    BSPathingLocation Location;  // 00
    float Tangent;               // 30
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 7, members at their offsets, SetStartsMoving,
// SetInitialPathHeading and SetActorAvoidanceParametersIgnoreOneActor with their parameters, the size, 0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    void SetStartsMoving(bool aStartsMoving);
    void SetInitialPathHeading(float afInitialPathHeading)
    {
        Start.Tangent = afInitialPathHeading;
        Start.SetTangentType(BSPathingStart::START_TANGENT_SET);
    }
    void SetGoalAngleToFace(float afTargetAngle, float afTolerance) { Goal.SetAngleToFace(afTargetAngle, afTolerance); }
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int aiActorID);

    BSPathingStart Start;      // 10
    BSPathingGoal Goal;        // 48
    uint8_t unknown098[0xa8];
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 7, the constructor, the size, 0x140)
class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();

    virtual ~PathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();
};

// src: PDB 1.10.155 (class, the virtual destructor, virtual slot 1 and the size, 0x8)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 32, GetDirectionAngles with its parameters, the
// size, 0x8; RequestedMoving's copy has no name in the shared map, so it is reached through its placeholder)
struct IMovementState : public IMovementInterface
{
    enum CHARACTER_STATE;

    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
    virtual float DoGetMovementSpeed() const = 0;
    virtual float DoGetAnimationSpeed() const = 0;
    virtual float DoGetCurrentSpeed() const = 0;
    virtual void DoGetRotationSpeed(NiPoint3&) const = 0;
    virtual void DoGetMovementRotation(NiPoint3&) const = 0;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds&) const = 0;
    virtual float DoGetMovementRadius() const = 0;
    virtual float DoGetMovementWidth() const = 0;
    virtual float DoGetMovementLength() const = 0;
    virtual float DoGetMovementHeight() const = 0;
    virtual float DoGetMovementPitch() const = 0;
    virtual float DoGetLookingHeight() const = 0;
    virtual float DoGetPathingRadius() const = 0;
    virtual bool DoMakeDefaultMovementParameters(BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual const IMovementParameters& DoGetDefaultMovementParameters() const = 0;
    virtual float DoGetFlightAngleGain() const = 0;
    virtual IMovementState::CHARACTER_STATE DoGetCharacterState() const = 0;
    virtual bool DoGetUseVelocityObstacles() const = 0;
    virtual unsigned int DoGetCollisionFilter() const = 0;
    virtual bool DoCanRotate() const = 0;
    virtual bool DoUpdatePathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual void DoGetFaceTargetSource(NiPoint3& arLocation, NiPoint3&) const = 0;
    virtual bool DoGetFaceTargetAllowRoll() const = 0;
    virtual bool DoShouldDecelerateToStop(const float, float&) const = 0;
    virtual void DoGetMaxAngles(NiPoint3&) const = 0;
    virtual void DoGetLookingLocation(NiPoint3&) const = 0;
    virtual bool DoGetSprinting() const = 0;
    virtual bool DoIsHovering() const = 0;

    void GetDirectionAngles(NiPoint3& arAngles, bool abHeadingOnly) const;
    // IMovementState::RequestedMoving (src: PDB 1.10.155): the shared map has no name at this address.
    bool RequestedMoving() const;
};

// src: PDB 1.10.155 (base, member, the size, 0x10)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;             // 08
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;           // 0c
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};


// src: PDB 1.10.155 (base, members at their offsets, the size, 0x30)
struct OBJ_REFR
{
    NiPoint3A Angle;              // 00
    NiPoint3A Location;           // 10
    TESBoundObject* pObjectReference;  // 20
};

// src: PDB 1.10.155 (bases, virtual slots 74 to 197 by their offset, members at their offsets, the size, 0x110)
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

    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;               // c0
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (bases, PlayPickUpSound in slot 198, GetHeading in slot 199, BuildRequest with its
// parameters, the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void PlayPickUpSound(TESBoundObject* apBoundObj, bool abPickUp, bool abUse);
    virtual float GetHeading() const;

    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest, const NiPoint3& aGoalLocation, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace, float afTargetRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool bWalkingExitsOnly);

    uint8_t unknown138[0x358];
};

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_NM_PATH = 0x4a
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);   // the kit's Setting.h declares the thread's context as uint32_t
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

namespace
{
    // src: PC_PDB_2019 0x1406df100
    void BuildPathRequest(Actor& arActor, Actor* apTarget, const NiPoint3A& arTargetGoalC, const NiPoint3A& arVectorFromActorToTargetC, TESObjectCELL* apTargetCell, TESWorldSpace* apTargetWorldSpace, float afTargetRadius, const bool aShouldGoalTangentC, const bool aShouldSetGoalToFaceTargetC, const bool aShouldSetInitialHeading, BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest)
    {
        AutoMemContext memContext(MC_NM_PATH, false, __FILE__, __LINE__);
        aspRequest = new PathingRequest();

        NiPoint3A targetToMeVec = -arVectorFromActorToTargetC;
        targetToMeVec.Unitize();
        targetToMeVec *= 10.0f;

        arActor.BuildRequest(aspRequest, arTargetGoalC + targetToMeVec, apTargetCell, apTargetWorldSpace, afTargetRadius, 0, false);

        NiPoint3A rotAngles;
        if (apTarget)
        {
            if (aShouldGoalTangentC)
            {
                if (aShouldSetGoalToFaceTargetC)
                {
                    aspRequest->Goal.SetPointToFace(apTarget->data.Location, DEG_45_BGSProcedureFollow);
                }
                else
                {
                    apTarget->GetDirectionAngles(rotAngles, true);
                    aspRequest->SetGoalAngleToFace(rotAngles.z, DEG_45_BGSProcedureFollow);
                }
            }
        }
        aspRequest->SetActorAvoidanceParametersIgnoreOneActor(apTarget ? apTarget->iFormID : 0);
        const bool bMoving = apTarget && apTarget->RequestedMoving();  // Q14: whether the target requested moving, kept for the bytes (the PDB lists no such local)
        aspRequest->Goal.SetRadiusType(bMoving ? BSPathingGoal::GOAL_RADIUS_SOFT : BSPathingGoal::GOAL_RADIUS_HARD);

        if (aShouldSetInitialHeading)
        {
            aspRequest->SetInitialPathHeading(arActor.GetHeading());
        }
    }
}
