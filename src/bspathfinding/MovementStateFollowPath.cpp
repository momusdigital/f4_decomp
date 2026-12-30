// Functions of bspathfinding/MovementStateFollowPath in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "IMovementState.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "IMovementInterface.h"
#include "BSFixedString.h"
#include <DirectXMath.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <locale>
#include <new>
#include <intrin.h>
#include "shared/FixedString.h"
#include "shared/MovementAgent.h"
#include "NiPoint3A.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "types/IMovementQueryTweener.h"

// @f4 0x14254e6c0  bspathfinding/MovementStateFollowPath.cpp:34
namespace ns_MovementStateFollowPath_ctor {
// MovementStateFollowPath: primary vtable at +0, MovementStateTransformOverride interface vtable at +0x18.  src: RTTI
struct MovementStateFollowPath {
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* interfaceVtable;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

// vtables of MovementStateFollowPath and of its MovementStateTransformOverride subobject (src: RTTI)
extern const void* const MovementStateFollowPath_vftable_MovementAgent[];
extern const void* const MovementStateFollowPath_vftable_MovementStateTransformOverride[];
// base-class constructor
void MovementAgent_ctor(MovementStateFollowPath* object);

// src: RTTI: constructor of MovementStateFollowPath
MovementStateFollowPath* ConstructMovementStateFollowPath(MovementStateFollowPath* object)
{
    MovementAgent_ctor(object);
    object->vtable = MovementStateFollowPath_vftable_MovementAgent;
    object->interfaceVtable = MovementStateFollowPath_vftable_MovementStateTransformOverride;
    object->pRegisterInterface = nullptr;
    return object;
}
}   // namespace ns_MovementStateFollowPath_ctor

// @f4 0x14254e700  bspathfinding/MovementStateFollowPath.cpp:39
namespace ns_MovementStateFollowPath_dtor {
struct MovementStateFollowPath;
struct IMovementControllerRegisterInterface;

struct MovementStateFollowPath
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    IMovementControllerRegisterInterface* pRegisterInterface; // +0x20
};

struct IMovementControllerRegisterInterface
{
    virtual void vf0();
    virtual void RegisterInterface();
    virtual void vf2();
    virtual void vf3();
    virtual void* UnregisterInterface(void*);
};

extern int S4_MovementStateFollowPath;
extern unsigned char IMovementState_vftable[];
extern unsigned char MovementStateFollowPath_vftable_MovementAgent[];
extern unsigned char MovementStateFollowPath_vftable_MovementStateTransformOverride[];
extern unsigned char typeString_MovementStateFollowPath[];
void* BSFixedString_ctor_char(void*, const char*);
void MovementAgent_dtor(MovementStateFollowPath*);
void* IMovementInterface_dtor(void*);
void* atexit_atonexit(void (*)());
void atexit_MovementStateFollowPath_QClassAgentType_typeString();

void MovementStateFollowPath_dtor(MovementStateFollowPath* apArg1)
{
    apArg1->m0 = MovementStateFollowPath_vftable_MovementAgent;
    apArg1->m18 = MovementStateFollowPath_vftable_MovementStateTransformOverride;
    if (apArg1->pRegisterInterface != 0)
    {
        if ((S4_MovementStateFollowPath & 1) == 0)
        {
            S4_MovementStateFollowPath = S4_MovementStateFollowPath | 1;
            BSFixedString_ctor_char(typeString_MovementStateFollowPath, "Path Following Movement State");
            atexit_atonexit(atexit_MovementStateFollowPath_QClassAgentType_typeString);
        }
        apArg1->pRegisterInterface->UnregisterInterface(typeString_MovementStateFollowPath);
        apArg1->pRegisterInterface = 0;
    }
    apArg1->m18 = IMovementState_vftable;
    IMovementInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
}
}   // namespace ns_MovementStateFollowPath_dtor

// @f4 0x14254e7a0  bspathfinding/MovementStateFollowPath.cpp:46
namespace ns_MovementStateFollowPath_GetAgentType {
extern int S4_MovementStateFollowPath;
extern unsigned char typeString_MovementStateFollowPath[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementStateFollowPath_QClassAgentType_typeString();

void* MovementStateFollowPath_GetAgentType()
{
    if ((S4_MovementStateFollowPath & 1) == 0)
    {
        S4_MovementStateFollowPath = S4_MovementStateFollowPath | 1;
        BSFixedString_ctor_char(typeString_MovementStateFollowPath, "Path Following Movement State");
        atexit_atonexit(atexit_MovementStateFollowPath_QClassAgentType_typeString);
    }
    return typeString_MovementStateFollowPath;
}
}   // namespace ns_MovementStateFollowPath_GetAgentType

// @f4 0x14254e800  bspathfinding/MovementStateFollowPath.cpp:53
extern int S4_MovementStateFollowPath;
extern unsigned char typeString_MovementStateFollowPath[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementStateFollowPath_QClassAgentType_typeString();

void* MovementStateFollowPath_QClassAgentType()
{
    if ((S4_MovementStateFollowPath & 1) == 0)
    {
        S4_MovementStateFollowPath = S4_MovementStateFollowPath | 1;
        BSFixedString_ctor_char(typeString_MovementStateFollowPath, "Path Following Movement State");
        atexit_atonexit(atexit_MovementStateFollowPath_QClassAgentType_typeString);
    }
    return typeString_MovementStateFollowPath;
}

// @f4 0x14254e860  bspathfinding/MovementStateFollowPath.cpp:61
namespace ns_MovementStateFollowPath_GetAgentSaveType {
class MovementStateFollowPath;

bool MovementStateFollowPath_GetAgentSaveType(const MovementStateFollowPath*)
{
    return false;
}
}   // namespace ns_MovementStateFollowPath_GetAgentSaveType

// @f4 0x14254e870  bspathfinding/MovementStateFollowPath.cpp:68
// Always false (a trivial override).
bool MovementStateFollowPath_QClassAgentSaveType()
{
    return false;
}

// @f4 0x14254e880  bspathfinding/MovementStateFollowPath.cpp:76
namespace ns_MovementStateFollowPath_GetPipelineStageInterface {
class MovementStateFollowPath;

int MovementStateFollowPath_GetPipelineStageInterface(const MovementStateFollowPath*)
{
    return 0;
}
}   // namespace ns_MovementStateFollowPath_GetPipelineStageInterface

// @f4 0x14254e890  bspathfinding/MovementStateFollowPath.cpp:83
namespace ns_MovementStateFollowPath_RegisterWithController {
struct Object
{
    void* unk00;
};

struct IMovementControllerRegisterInterface
{
    virtual void unk00();
    virtual void RegisterInterface(Object* name, void* outParam);
};

struct MovementStateFollowPath
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pMovementState;
    void* outParam;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

extern Object typeString_MovementStateFollowPath;
extern uint32_t S4_MovementStateFollowPath;
extern char str_Path_Following_Movement_State[];
extern uint8_t atexit_MovementStateFollowPath_QClassAgentType_typeString_address;

void BSFixedString_ctor_char(Object* self, const char* text);
void atexit_atonexit(void* target);

void MovementStateFollowPath_RegisterWithController(MovementStateFollowPath* __restrict event, IMovementControllerRegisterInterface& arRegisterInterface)
{
    event->pRegisterInterface = &arRegisterInterface;
    void* outParam = &event->outParam;
    uint32_t flags = S4_MovementStateFollowPath;
    if ((flags & 1) == 0)
    {
        S4_MovementStateFollowPath = flags | 1;
        BSFixedString_ctor_char(&typeString_MovementStateFollowPath, str_Path_Following_Movement_State);
        atexit_atonexit(&atexit_MovementStateFollowPath_QClassAgentType_typeString_address);
    }
    arRegisterInterface.RegisterInterface(&typeString_MovementStateFollowPath, outParam);
}
}   // namespace ns_MovementStateFollowPath_RegisterWithController

// @f4 0x14254e900  bspathfinding/MovementStateFollowPath.cpp:91
namespace ns_MovementStateFollowPath_UnregisterWithController {
struct MovementStateFollowPath;
struct IMovementControllerRegisterInterface;

struct MovementStateFollowPath
{
    uint8_t pad0[0x20];
    IMovementControllerRegisterInterface* pRegisterInterface; // +0x20
};

struct IMovementControllerRegisterInterface
{
    virtual void vf0();
    virtual void RegisterInterface();
    virtual void vf2();
    virtual void vf3();
    virtual void* UnregisterInterface(void*);
};

extern int S4_MovementStateFollowPath;
extern unsigned char typeString_MovementStateFollowPath[];
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_MovementStateFollowPath_QClassAgentType_typeString();

void MovementStateFollowPath_UnregisterWithController(MovementStateFollowPath* apArg1)
{
    if (apArg1->pRegisterInterface != 0)
    {
        if ((S4_MovementStateFollowPath & 1) == 0)
        {
            S4_MovementStateFollowPath = S4_MovementStateFollowPath | 1;
            BSFixedString_ctor_char(typeString_MovementStateFollowPath, "Path Following Movement State");
            atexit_atonexit(atexit_MovementStateFollowPath_QClassAgentType_typeString);
        }
        apArg1->pRegisterInterface->UnregisterInterface(typeString_MovementStateFollowPath);
        apArg1->pRegisterInterface = 0;
    }
}
}   // namespace ns_MovementStateFollowPath_UnregisterWithController

// @f4 0x14254e970  bspathfinding/MovementStateFollowPath.cpp:103
void* MovementStateFollowPath_GetBaseMovementState(void* self) {
    return *(void**)((char*)self - 8);
}

// @f4 0x14254e980  bspathfinding/MovementStateFollowPath.cpp:111
namespace ns_MovementStateFollowPath_DoGetLocation {

class IMovementState;

extern unsigned char IMovementQueryPathFollowing_TypeString[];  // IMovementQueryPathFollowing::TypeString, src: PDB 1.10.155


class IMovementState : public IMovementInterface
{
public:
    virtual unsigned int DoGetNumericID() const = 0;                                                        // 01
    virtual void DoGetPathingLocation(BSPathingLocation& arPathingLocation) = 0;                            // 02
    virtual void DoGetLocation(NiPoint3* arRetLocation) = 0;                                                // 03
};

// src: RTTI (MovementStateFollowPath : MovementAgent, MovementStateTransformOverride; PDB 1.10.155)
class MovementStateTransformOverride : public IMovementState
{
};

// src: PDB 1.10.155 (IMovementControllerRegisterInterface_vtbl: RegisterInterface / GetInterface x2 / UnregisterInterface)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface() = 0;                                                    // 00
    virtual bool RegisterInterface(const BSFixedString* acsTypeString, IMovementInterface* apInterface) = 0; // 01
    virtual IMovementInterface* GetInterface(const BSFixedString* acsTypeString) = 0;                        // 02
    virtual const IMovementInterface* GetInterface(const BSFixedString* acsTypeString) const = 0;            // 03
    virtual void UnregisterInterface(const BSFixedString* acsTypeString) = 0;                                // 04
};

// src: PDB 1.10.155 (IMovementQueryPathFollowing_vtbl, slot 16 = FindClosestPointOnPath at vtable offset 0x80)
class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing() = 0;                                                             // 00
    virtual bool QLastGoalReached() = 0;                                                                    // 01
    virtual bool QLastPathInterrupted() = 0;                                                                // 02
    virtual float QCurrentPathParameter() = 0;                                                              // 03
    virtual bool IsPathing() = 0;                                                                           // 04
    virtual bool IsMoving() = 0;                                                                            // 05
    virtual bool GetCurrentRequest(void* apRequest) = 0;                                                    // 06
    virtual bool GetCurrentPath(void* apPath) = 0;                                                          // 07
    virtual bool GetCurrentGoalAndRadius(NiPoint3* arRetGoal, float* afRetRadius) = 0;                      // 08
    virtual bool GetDistanceToCurrentGoal(float* afRetDistance) = 0;                                        // 09
    virtual bool HasCurrentGoalAngle() = 0;                                                                 // 0A
    virtual bool CalculateAnticipatedLocation(float afAhead, NiPoint3* arRetLocation) = 0;                  // 0B
    virtual bool CalculateAnticipatedLocationAndDirection(float afAhead, NiPoint3* arRetLocation, NiPoint3* arRetDirection) = 0; // 0C
    virtual bool CalculateMaximumSpeedToFollowPath(float afX, float afY, float afZ, float afA, float afB, float afC, float* afRet) = 0; // 0D
    virtual bool FindPointOnPath(float afParameter, NiPoint3A* arRetPoint, NiPoint3A* arRetDirection, float* afRet) = 0;         // 0E
    virtual bool FindPointOnPathFromParameter(float afParameter, NiPoint3A* arRetPoint) = 0;                // 0F
    virtual bool FindClosestPointOnPath(const NiPoint3A* acpLocation, const float& afParameter, NiPoint3A* arRetPoint, NiPoint3A* arRetDirection) = 0; // 10
};

// src: PDB 1.10.155 (MovementAgent : BSIntrusiveRefCounted, member pMovementState)
class MovementAgent
{
public:
    virtual ~MovementAgent();
    unsigned long uiRefCount;         // BSIntrusiveRefCounted
    IMovementState* pMovementState;   // +0x10, the base movement state this agent drives
};

class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride
{
public:
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x20, src: PDB 1.10.155
    void DoGetLocation(NiPoint3* arRetLocation);               // IMovementState slot 03
};

// 0x14254e980 - MovementStateFollowPath::DoGetLocation // src: RTTI (vtable slot 3), PDB 1.10.155
void MovementStateFollowPath::DoGetLocation(NiPoint3* arRetLocation)
{
    NiPoint3A actorLoc;
    NiPoint3A tempLocation;
    NiPoint3A ignoreTangent;
    IMovementQueryPathFollowing* pQuery;

    pMovementState->DoGetLocation(&actorLoc);

    if (pRegisterInterface != nullptr &&
        ((pQuery = reinterpret_cast<IMovementQueryPathFollowing*>(pRegisterInterface->GetInterface(
              (const BSFixedString*)IMovementQueryPathFollowing_TypeString))) != nullptr) &&
        pQuery->FindClosestPointOnPath(&actorLoc, 0.0f, &tempLocation, &ignoreTangent)) {
        arRetLocation->x = tempLocation.x;
        arRetLocation->y = tempLocation.y;
        arRetLocation->z = tempLocation.z;
    } else {
        arRetLocation->x = actorLoc.x;
        arRetLocation->y = actorLoc.y;
        arRetLocation->z = actorLoc.z;
    }
}
}   // namespace ns_MovementStateFollowPath_DoGetLocation

// @f4 0x14254ea40  bspathfinding/MovementStateFollowPath.cpp:130
namespace ns_MovementStateFollowPath_DoGetEulerAngles {
// The interface name the movement query tweener registers under (set up by InitializeIMovementQueryTweenerFixedString).
extern BSFixedString IMovementQueryTweener_TypeString;


// The wrapped state as this function reads it: IMovementState's slot 4 is GetEulerAngles (the shared header leaves it unnamed,
// and without the NiPoint3& it takes).
struct IMovementState {
    virtual void unk00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void GetEulerAngles(NiPoint3& arEulerAngles) const = 0;
};

// The controller's registration interface: destructor, RegisterInterface, GetInterface, GetMutableInterface.
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString& arInterfaceName, IMovementInterface* apInterface) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString& arInterfaceName) const = 0;
    virtual IMovementInterface* GetMutableInterface(const BSFixedString& arInterfaceName) = 0;
};

class MovementAgent {
protected:
    virtual ~MovementAgent();
    unsigned int uiUnknown08; // meaning unknown
    IMovementState* pMovementState;
};

// Introduces the DoGet... implementation slots the derived states override (vtable slot 4: DoGetEulerAngles).
struct MovementStateTransformOverride : IMovementState {
private:
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const = 0;
};

class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride {
    IMovementControllerRegisterInterface* pRegisterInterface;
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const;
};

namespace MovementUtils
{
    void ComputeRotationFromEulerAngles(float fZAngle, float fXAngle, float fYAngle, NiMatrix3& kRot);
}

// Q14: the inline NiMatrix3::Transpose(NiMatrix3&), shaped like its kept copies 0x14013f2c0 / 0x14013f260: DirectX's 4x4
// transpose of the three padded rows and g_XMIdentityR3; the fourth row is not stored.
static inline void TransposeNiMatrix3(const NiMatrix3& arMat, NiMatrix3& result)
{
    __m128 r0 = _mm_load_ps(arMat.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(arMat.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(arMat.m_pEntry[2].m_pt);
    __m128 r3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    _mm_store_ps(result.m_pEntry[0].m_pt, r0);
    _mm_store_ps(result.m_pEntry[1].m_pt, r1);
    _mm_store_ps(result.m_pEntry[2].m_pt, r2);
}

// Q14: the inline NiMatrix3::operator*(const NiMatrix3&), shaped like its kept copy 0x14013e380: row i of the result
// combines the rows of arLhs with the elements of arRhs's row i (arRhs * arLhs). The row loads are staged as the original
// stages them.
static inline NiMatrix3 MultiplyNiMatrix3(const NiMatrix3& arLhs, const NiMatrix3& arRhs)
{
    NiMatrix3 result;
    __m128 a0 = _mm_load_ps(arLhs.m_pEntry[0].m_pt);
    __m128 a1 = _mm_load_ps(arLhs.m_pEntry[1].m_pt);
    __m128 a2 = _mm_load_ps(arLhs.m_pEntry[2].m_pt);
    __m128 b0 = _mm_load_ps(arRhs.m_pEntry[0].m_pt);
    __m128 b1 = _mm_load_ps(arRhs.m_pEntry[1].m_pt);
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xAA), a2)));
    __m128 b2 = _mm_load_ps(arRhs.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xAA), a2)));
    _mm_store_ps(result.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), a0),
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1)),
        _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xAA), a2)));
    return result;
}

// src: PC_PDB_2019 0x14254ea40

void MovementStateFollowPath::DoGetEulerAngles(NiPoint3& arRetEulerAngles) const
{
    NiPoint3 baseEulerAngles;
    pMovementState->GetEulerAngles(baseEulerAngles);

    IMovementControllerRegisterInterface* pRegister = pRegisterInterface;
    if (pRegister)
    {
        const IMovementQueryTweener* pTweener = static_cast<const IMovementQueryTweener*>(
            pRegister->GetMutableInterface(IMovementQueryTweener_TypeString));
        if (pTweener)
        {
            NiMatrix3 actorRot;
            MovementUtils::ComputeRotationFromEulerAngles(baseEulerAngles.z, baseEulerAngles.x, baseEulerAngles.y, actorRot);

            NiTransform tweenerXForm;
            tweenerXForm.m_fScale = 1.0f;
            pTweener->GetTransform(tweenerXForm);

            // the actor's rotation with the tween's rotation undone
            NiMatrix3 transposed;
            TransposeNiMatrix3(tweenerXForm.m_Rotate, transposed);
            NiMatrix3 untweenedRot = MultiplyNiMatrix3(transposed, actorRot);
            untweenedRot.ToEulerAnglesZXY(arRetEulerAngles.z, arRetEulerAngles.x, arRetEulerAngles.y);
            return;
        }
    }

    arRetEulerAngles = baseEulerAngles;
}
}   // namespace ns_MovementStateFollowPath_DoGetEulerAngles

// @f4 0x14254ee10  bspathfinding/MovementStateFollowPath.cpp:193
class MovementStateFollowPath_DoGetAnimationSpeed_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();    virtual void Run();
};

// Reasoned: the record holding this part at 0x08; its target pointer is at 0x00.
struct MovementStateFollowPath_DoGetAnimationSpeed_Outer
{
    MovementStateFollowPath_DoGetAnimationSpeed_Target* target;
};

struct MovementStateFollowPath_DoGetAnimationSpeed_Inner
{
    void MovementStateFollowPath_DoGetAnimationSpeed();
};

void MovementStateFollowPath_DoGetAnimationSpeed_Inner::MovementStateFollowPath_DoGetAnimationSpeed()
{
    reinterpret_cast<MovementStateFollowPath_DoGetAnimationSpeed_Outer*>(reinterpret_cast<char*>(this) - 8)->target->Run();
}

// @f4 0x14254ee30  bspathfinding/MovementStateFollowPath.cpp:200
class MovementStateFollowPath_DoGetCurrentSpeed_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();    virtual void Run();
};

// Reasoned: the record holding this part at 0x08; its target pointer is at 0x00.
struct MovementStateFollowPath_DoGetCurrentSpeed_Outer
{
    MovementStateFollowPath_DoGetCurrentSpeed_Target* target;
};

struct MovementStateFollowPath_DoGetCurrentSpeed_Inner
{
    void MovementStateFollowPath_DoGetCurrentSpeed();
};

void MovementStateFollowPath_DoGetCurrentSpeed_Inner::MovementStateFollowPath_DoGetCurrentSpeed()
{
    reinterpret_cast<MovementStateFollowPath_DoGetCurrentSpeed_Outer*>(reinterpret_cast<char*>(this) - 8)->target->Run();
}

// @f4 0x14254ee50  bspathfinding/MovementStateFollowPath.cpp:208
namespace ns_MovementStateFollowPath_DoGetRotationSpeed {

// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO;

// Interface id passed to the controller's interface lookup (name unknown).
extern const char IMovementQueryTweener_TypeString[];

// The interface IMovementQueryTweener_TypeString identifies (name unknown): slot 3 reports a translation and a heading change.
class IMovementQueryTweener
{
public:
    virtual ~IMovementQueryTweener();
    virtual void GetTransform();
    virtual void GetCCTransform();
    virtual void GetDelta(NiPoint3& arTranslation, float& arHeading) const = 0;
};

// src: PC_PDB_2019 (IMovementControllerRegisterInterface, reduced; slot 3 looks an interface up by its id)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void Unk_02();
    virtual void* QueryInterface(const void* apID);
};

// src: PC_PDB_2019 (MovementStateTransformOverride; slot 8 is DoGetRotationSpeed)
struct MovementStateTransformOverride
{
    virtual ~MovementStateTransformOverride();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const = 0;
};

// src: PC_PDB_2019 (MovementAgent, reduced; the field at 0x10 is the transform the state falls back to, reasoned name)
class MovementAgent
{
public:
    virtual ~MovementAgent();

    void* pName;                                        // 08
    MovementStateTransformOverride* pBaseTransform;     // 10
};

// src: PC_PDB_2019 (MovementStateFollowPath)
class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride
{
public:
    virtual void DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const;

    IMovementControllerRegisterInterface* pRegisterInterface;   // 20
};

// src: PC_PDB_2019 0x14254ee50 (BSPathfinding/MovementStateFollowPath.cpp)
// The rotation speed of the fallback transform; when the controller offers a heading change, it is taken off the
// rotation speed's z.
void MovementStateFollowPath::DoGetRotationSpeed(NiPoint3& arOutRotationSpeed) const
{
    arOutRotationSpeed = NiPoint3_ZERO;
    if (pRegisterInterface)
    {
        IMovementQueryTweener* pQuery = (IMovementQueryTweener*)pRegisterInterface->QueryInterface(IMovementQueryTweener_TypeString);
        if (pQuery)
        {
            NiPoint3 dummy = NiPoint3_ZERO;
            float ftweenRotSpeed = 0.0f;
            pQuery->GetDelta(dummy, ftweenRotSpeed);
            NiPoint3 rotationSpeed;
            pBaseTransform->DoGetRotationSpeed(rotationSpeed);
            arOutRotationSpeed.x = rotationSpeed.x;
            arOutRotationSpeed.y = rotationSpeed.y;
            arOutRotationSpeed.z = rotationSpeed.z - ftweenRotSpeed;
            return;
        }
    }
    pBaseTransform->DoGetRotationSpeed(arOutRotationSpeed);
}
}   // namespace ns_MovementStateFollowPath_DoGetRotationSpeed

// @f4 0x14254ef50  bspathfinding/MovementStateFollowPath.cpp:232
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MovementStateFollowPath_DoGetMovementRotation {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float real_3f800000;

static inline __m128 loadRow(const NiPoint4 &row) {
    return _mm_load_ps(row.m_pt);
}

static inline NiPoint4 rotate(const __m128& basisX, const __m128& basisY, const __m128& basisZ, __m128 v) {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), basisX);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), basisY);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), basisZ);
    NiPoint4 row;
    _mm_store_ps(row.m_pt, _mm_add_ps(_mm_add_ps(x, y), z));
    return row;
}

static inline NiMatrix3 multiply(const NiMatrix3 &lhs, const NiMatrix3 &rhs) {
    NiMatrix3 result;
    const __m128& basisX = loadRow(rhs.m_pEntry[0]);
    const __m128& basisY = loadRow(rhs.m_pEntry[1]);
    const __m128& basisZ = loadRow(rhs.m_pEntry[2]);
    NiPoint4 first = lhs.m_pEntry[0];
    NiPoint4 second = lhs.m_pEntry[1];
    NiPoint4 rotatedFirst = rotate(basisX, basisY, basisZ, loadRow(first));
    NiPoint4 third = lhs.m_pEntry[2];
    NiPoint4 rotatedSecond = rotate(basisX, basisY, basisZ, loadRow(second));
    NiPoint4 rotatedThird = rotate(basisX, basisY, basisZ, loadRow(third));
    result.m_pEntry[0] = rotatedFirst;
    result.m_pEntry[1] = rotatedSecond;
    result.m_pEntry[2] = rotatedThird;
    return result;
}


// Slot nine is unresolved on IMovementState. The call passes a point by reference.
class IMovementState : public IMovementInterface {
public:
  virtual ~IMovementState();
  virtual unsigned DoGetNumericID() const = 0;
  virtual void DoGetPathingLocation(BSPathingLocation &) const = 0;
  virtual void DoGetLocation(NiPoint3 &) const = 0;
  virtual void DoGetEulerAngles(NiPoint3 &) const = 0;
  virtual float DoGetMovementSpeed() const = 0;
  virtual float DoGetAnimationSpeed() const = 0;
  virtual float DoGetCurrentSpeed() const = 0;
  virtual void DoGetRotationSpeed(NiPoint3 &) const = 0;
  virtual void DoGetMovementRotation(NiPoint3 &) const = 0;
};

class IMovementQueryTweener {
public:
  virtual ~IMovementQueryTweener();
  virtual void unresolved_vfunc_1();
  virtual void GetTransform(NiTransform &) const = 0;
};

extern const char IMovementQueryTweener_TypeString;

class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual IMovementQueryTweener *QueryInterface(const void *) = 0;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pMovementController;
  IMovementState *pMovementState;
};

class MovementStateTransformOverride : public IMovementState {};

class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride {
public:
  IMovementControllerRegisterInterface *pRegisterInterface;

private:
  virtual void DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const;
};

// Slot nine supplies Euler angles. The separate matrix getter takes the state as its first argument.
extern void IMovementState_GetRotation(const IMovementState *self, NiMatrix3 &arRetRotation);

// src: PC_PDB_2019 0x14254ef50
void MovementStateFollowPath::DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const {
  NiPoint3 actorMovementRotEuler;
  reinterpret_cast<const IMovementState *>(pMovementState)->DoGetMovementRotation(actorMovementRotEuler);
  if (pRegisterInterface) {
    IMovementQueryTweener *pTweener = pRegisterInterface->QueryInterface(&IMovementQueryTweener_TypeString);
    if (pTweener) {
      NiMatrix3 untweenedMovementRot;
      NiMatrix3 actorMovementRot;
      IMovementState_GetRotation(pMovementState, actorMovementRot);
      NiTransform tweenerXForm;
      tweenerXForm.m_fScale = real_3f800000;
      pTweener->GetTransform(tweenerXForm);
      untweenedMovementRot = multiply(actorMovementRot, tweenerXForm.m_Rotate);
      untweenedMovementRot.ToEulerAnglesZXY(arRetMovementRotation.z, arRetMovementRotation.x, arRetMovementRotation.y);
      return;
    }
  }
  arRetMovementRotation = actorMovementRotEuler;
}
}   // namespace ns_MovementStateFollowPath_DoGetMovementRotation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14254f0d0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementStateFollowPath {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MovementStateFollowPath[];
extern const void* const AutoRegisterCreator_vftable_MovementStateFollowPath[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_MovementStateFollowPath(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_MovementStateFollowPath(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MovementStateFollowPath;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_MovementStateFollowPath;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementStateFollowPath

// @f4 0x14254f120  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementStateFollowPath {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementStateFollowPath;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementStateFollowPath, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementStateFollowPath

// @f4 0x14254f170  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_MovementStateFollowPath_ctor {
// Both via the DAT address form (claim 155 rule): literal address bindings.
extern char AutoRegisterFactory_vftable_MovementStateFollowPath;      // ??_7?$AutoRegisterFactory@...MovementStateFollowPath...
extern char AutoRegisterMovementAgentCreator_MovementStateFollowPath_vftable;      // ??_7?$AutoRegisterMovementAgentCreator@VMovementStateFollowPath@@@@6B@

extern void* BSTSingletonImplicit_QInstance_MovementAgent(void*, void*);
extern void BSTScatterTableBase_SetAtImpl_MovementAgent(void*, void*, void*);
extern void MovementAgent_RegisterSaveType(uint8_t, void*);

// Return of call 1: inner member at +8 whose address is taken.
struct R161 {
    uint64_t unk00;         // +0x00
    uint64_t f08;           // +0x08 (address taken)
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (two phase stores)

    Cls* AutoRegisterMovementAgentCreator_MovementStateFollowPath_ctor(void* p2, uint8_t flag);
};

Cls* Cls::AutoRegisterMovementAgentCreator_MovementStateFollowPath_ctor(void* arIdentifier, uint8_t aucSaveType)
{
    Cls* v = this;
    vtbl = &AutoRegisterFactory_vftable_MovementStateFollowPath;
    R161* r = (R161*)BSTSingletonImplicit_QInstance_MovementAgent(this, arIdentifier);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&r->f08, arIdentifier, &v);
    vtbl = &AutoRegisterMovementAgentCreator_MovementStateFollowPath_vftable;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementStateFollowPath_ctor

// @f4 0x14254f240
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementStateFollowPath {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementStateFollowPath, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementStateFollowPath_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementStateFollowPath

// @f4 0x14254f290
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementStateFollowPath {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementStateFollowPath(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementStateFollowPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementStateFollowPath

// @f4 0x14254f2e0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateFollowPath {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateFollowPath(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateFollowPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateFollowPath

// @f4 0x14254f330

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementStateFollowPath, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementStateFollowPath_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x14254f380
namespace ns_MovementStateFollowPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementStateFollowPath_dtor(void*, int);

void* MovementStateFollowPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementStateFollowPath_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MovementStateFollowPath_scalar_deleting_dtor

// @f4 0x14254f3e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementStateFollowPath_MovementAgent_Create {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementStateFollowPath@@6B@
extern const void* const MovementStateFollowPath_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementStateFollowPath@@6BMovementStateTransformOverride@@@
extern const void* const MovementStateFollowPath_vftable_MovementStateTransformOverride[];

// MovementStateFollowPath (src: RTTI), 0x28 bytes
struct MovementStateFollowPath {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableMovementStateTransformOverride;
    uint64_t pRegisterInterface;
};

// base class constructor
void MovementAgent_ctor(MovementStateFollowPath* object);

// src: RTTI (allocates and constructs a MovementStateFollowPath)
MovementStateFollowPath* CreateMovementStateFollowPath()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementStateFollowPath* object = static_cast<MovementStateFollowPath*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementStateFollowPath), 0, false));
    if (object) {
        MovementAgent_ctor(object);
        object->pRegisterInterface = 0;
        object->vtable = MovementStateFollowPath_vftable_MovementAgent;
        object->vtableMovementStateTransformOverride = MovementStateFollowPath_vftable_MovementStateTransformOverride;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementStateFollowPath_MovementAgent_Create

// @f4 0x14254f460  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementStateFollowPath_MovementAgent_Destroy(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3f080  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementStateFollowPath {
extern float DEG_1_MovementStateFollowPath;
extern float real_41700000;
extern float DEG_15_MovementStateFollowPath;

void init_DEG_15_MovementStateFollowPath()
{
	DEG_15_MovementStateFollowPath = real_41700000 * DEG_1_MovementStateFollowPath;
}
}   // namespace ns_init_DEG_15_MovementStateFollowPath

// @f4 0x142b3f0a0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MovementStateFollowPath;
extern float DEG_1_MovementStateFollowPath;

void init_DEG_1_MovementStateFollowPath()
{
    DEG_1_MovementStateFollowPath = DEG_TO_RAD_MovementStateFollowPath;
}

// @f4 0x142b3f1e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementStateFollowPath {
extern float DEG_15_MovementStateFollowPath;
extern float fMaxAngleToConsiderForwardC_MovementStateFollowPath;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementStateFollowPath()
{
    fMaxAngleToConsiderForwardC_MovementStateFollowPath = DEG_15_MovementStateFollowPath;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementStateFollowPath

// @f4 0x142b3f200  bspathfinding/MovementDefines.h:205
extern float DEG_1_MovementStateFollowPath;
extern float fSmallAngleS_MovementStateFollowPath;

void init_Movement_Constants_fSmallAngleS_MovementStateFollowPath()
{
    fSmallAngleS_MovementStateFollowPath = DEG_1_MovementStateFollowPath;
}

// @f4 0x142b3f220  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementStateFollowPath {
extern float DEG_1_MovementStateFollowPath;
extern float fSmallAngleSpeedS_MovementStateFollowPath;

void init_Movement_Constants_fSmallAngleSpeedS_MovementStateFollowPath()
{
    fSmallAngleSpeedS_MovementStateFollowPath = DEG_1_MovementStateFollowPath;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementStateFollowPath

// @f4 0x142c03c40
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementStateFollowPath;

void atexit_autoRegisterMovementStateFollowPath()
{
    autoRegisterMovementStateFollowPath = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142c03c50
namespace ns_atexit_MovementStateFollowPath_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementStateFollowPath;
void BSFixedString_dtor(void *object);

void atexit_MovementStateFollowPath_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementStateFollowPath); }
}   // namespace ns_atexit_MovementStateFollowPath_QClassAgentType_typeString
