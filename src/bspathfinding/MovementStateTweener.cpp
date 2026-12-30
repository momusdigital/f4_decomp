// Functions of bspathfinding/MovementStateTweener in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "IMovementInterface.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include "IMovementState.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include <locale>
#include <new>
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/MovementAgent.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "types/IMovementQueryTweener.h"

// @f4 0x14254d690  bspathfinding/MovementStateTweener.cpp:33
namespace ns_MovementStateTweener_ctor {
// MovementStateTweener: primary vtable at +0, MovementStateTransformOverride interface vtable at +0x18.  src: RTTI
struct MovementStateTweener {
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* interfaceVtable;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

// vtables of MovementStateTweener and of its MovementStateTransformOverride subobject (src: RTTI)
extern const void* const MovementStateTweener_vftable_MovementAgent[];
extern const void* const MovementStateTweener_vftable_MovementStateTransformOverride[];
// base-class constructor
void MovementAgent_ctor(MovementStateTweener* object);

// src: RTTI: constructor of MovementStateTweener
MovementStateTweener* ConstructMovementStateTweener(MovementStateTweener* object)
{
    MovementAgent_ctor(object);
    object->vtable = MovementStateTweener_vftable_MovementAgent;
    object->interfaceVtable = MovementStateTweener_vftable_MovementStateTransformOverride;
    object->pRegisterInterface = nullptr;
    return object;
}
}   // namespace ns_MovementStateTweener_ctor

// @f4 0x14254d6d0  bspathfinding/MovementStateTweener.cpp:38
namespace ns_MovementStateTweener_dtor {
struct MovementStateTweener;
struct IMovementControllerRegisterInterface;

struct MovementStateTweener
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

extern int S4_MovementStateTweener;
extern unsigned char IMovementState_vftable[];
extern unsigned char MovementStateTweener_vftable_MovementAgent[];
extern unsigned char MovementStateTweener_vftable_MovementStateTransformOverride[];
extern unsigned char typeString_MovementStateTweener[];
void* BSFixedString_ctor_char(void*, const char*);
void MovementAgent_dtor(MovementStateTweener*);
void* IMovementInterface_dtor(void*);
void* atexit_atonexit(void (*)());
void atexit_MovementStateTweener_QClassAgentType_typeString();

void MovementStateTweener_dtor(MovementStateTweener* apArg1)
{
    apArg1->m0 = MovementStateTweener_vftable_MovementAgent;
    apArg1->m18 = MovementStateTweener_vftable_MovementStateTransformOverride;
    if (apArg1->pRegisterInterface != 0)
    {
        if ((S4_MovementStateTweener & 1) == 0)
        {
            S4_MovementStateTweener = S4_MovementStateTweener | 1;
            BSFixedString_ctor_char(typeString_MovementStateTweener, "Untweened Movement State");
            atexit_atonexit(atexit_MovementStateTweener_QClassAgentType_typeString);
        }
        apArg1->pRegisterInterface->UnregisterInterface(typeString_MovementStateTweener);
        apArg1->pRegisterInterface = 0;
    }
    apArg1->m18 = IMovementState_vftable;
    IMovementInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
}
}   // namespace ns_MovementStateTweener_dtor

// @f4 0x14254d770  bspathfinding/MovementStateTweener.cpp:45
namespace ns_MovementStateTweener_GetAgentType {
extern int S4_MovementStateTweener;
extern unsigned char typeString_MovementStateTweener[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementStateTweener_QClassAgentType_typeString();

void* MovementStateTweener_GetAgentType()
{
    if ((S4_MovementStateTweener & 1) == 0)
    {
        S4_MovementStateTweener = S4_MovementStateTweener | 1;
        BSFixedString_ctor_char(typeString_MovementStateTweener, "Untweened Movement State");
        atexit_atonexit(atexit_MovementStateTweener_QClassAgentType_typeString);
    }
    return typeString_MovementStateTweener;
}
}   // namespace ns_MovementStateTweener_GetAgentType

// @f4 0x14254d7d0  bspathfinding/MovementStateTweener.cpp:52
namespace ns_MovementStateTweener_QClassAgentType {
extern int S4_MovementStateTweener;
extern unsigned char typeString_MovementStateTweener[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementStateTweener_QClassAgentType_typeString();

void* MovementStateTweener_QClassAgentType()
{
    if ((S4_MovementStateTweener & 1) == 0)
    {
        S4_MovementStateTweener = S4_MovementStateTweener | 1;
        BSFixedString_ctor_char(typeString_MovementStateTweener, "Untweened Movement State");
        atexit_atonexit(atexit_MovementStateTweener_QClassAgentType_typeString);
    }
    return typeString_MovementStateTweener;
}
}   // namespace ns_MovementStateTweener_QClassAgentType

// @f4 0x14254d830  bspathfinding/MovementStateTweener.cpp:60
namespace ns_MovementStateTweener_GetAgentSaveType {
class MovementStateTweener;

bool MovementStateTweener_GetAgentSaveType(const MovementStateTweener*)
{
    return true;
}
}   // namespace ns_MovementStateTweener_GetAgentSaveType

// @f4 0x14254d840  bspathfinding/MovementStateTweener.cpp:67
// Always true (a trivial override).
bool MovementStateTweener_QClassAgentSaveType()
{
    return true;
}

// @f4 0x14254d850  bspathfinding/MovementStateTweener.cpp:75
namespace ns_MovementStateTweener_GetPipelineStageInterface {
class MovementStateTweener;

int MovementStateTweener_GetPipelineStageInterface(const MovementStateTweener*)
{
    return 0;
}
}   // namespace ns_MovementStateTweener_GetPipelineStageInterface

// @f4 0x14254d860  bspathfinding/MovementStateTweener.cpp:82
namespace ns_MovementStateTweener_RegisterWithController {
struct Object
{
    void* unk00;
};

struct IMovementControllerRegisterInterface
{
    virtual void unk00();
    virtual void RegisterInterface(Object* name, void* outParam);
};

struct MovementStateTweener
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pMovementState;
    void* outParam;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

extern Object typeString_MovementStateTweener;
extern uint32_t S4_MovementStateTweener;
extern char str_Untweened_Movement_State[];
extern uint8_t atexit_MovementStateTweener_QClassAgentType_typeString_address;

void BSFixedString_ctor_char(Object* self, const char* text);
void atexit_atonexit(void* target);

void MovementStateFollowPath_RegisterWithController(MovementStateTweener* __restrict event, IMovementControllerRegisterInterface& arRegisterInterface)
{
    event->pRegisterInterface = &arRegisterInterface;
    void* outParam = &event->outParam;
    uint32_t flags = S4_MovementStateTweener;
    if ((flags & 1) == 0)
    {
        S4_MovementStateTweener = flags | 1;
        BSFixedString_ctor_char(&typeString_MovementStateTweener, str_Untweened_Movement_State);
        atexit_atonexit(&atexit_MovementStateTweener_QClassAgentType_typeString_address);
    }
    arRegisterInterface.RegisterInterface(&typeString_MovementStateTweener, outParam);
}
}   // namespace ns_MovementStateTweener_RegisterWithController

// @f4 0x14254d8d0  bspathfinding/MovementStateTweener.cpp:90
namespace ns_MovementStateTweener_UnregisterWithController {
struct MovementStateTweener;
struct IMovementControllerRegisterInterface;

struct MovementStateTweener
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

extern int S4_MovementStateTweener;
extern unsigned char typeString_MovementStateTweener[];
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_MovementStateTweener_QClassAgentType_typeString();

void MovementStateTweener_UnregisterWithController(MovementStateTweener* apArg1)
{
    if (apArg1->pRegisterInterface != 0)
    {
        if ((S4_MovementStateTweener & 1) == 0)
        {
            S4_MovementStateTweener = S4_MovementStateTweener | 1;
            BSFixedString_ctor_char(typeString_MovementStateTweener, "Untweened Movement State");
            atexit_atonexit(atexit_MovementStateTweener_QClassAgentType_typeString);
        }
        apArg1->pRegisterInterface->UnregisterInterface(typeString_MovementStateTweener);
        apArg1->pRegisterInterface = 0;
    }
}
}   // namespace ns_MovementStateTweener_UnregisterWithController

// @f4 0x14254d940  bspathfinding/MovementStateTweener.cpp:101
void* MovementStateTweener_GetBaseMovementState(void* self) {
    return *(void**)((char*)self - 8);
}

// @f4 0x14254d950  bspathfinding/MovementStateTweener.cpp:118
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MovementStateTweener_DoGetLocation {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;
extern const unsigned char IMovementQueryTweener_TypeString;
// GetCCRotation takes the state as its receiver and writes the matrix by reference.
extern void IMovementState_GetCCRotation(IMovementState const *self, NiMatrix3 &arRetRotation);

struct IMovementQueryTweener {
    virtual ~IMovementQueryTweener();
    virtual void UnknownSlot1() = 0;
    virtual void GetTransform(NiTransform &) const = 0;
};
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void UnknownSlot1() = 0;
    virtual void UnknownSlot2() = 0;
    virtual IMovementQueryTweener *Query(const void *) = 0;
};
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent();
    const IMovementState *pMovementState;
};
struct MovementStateTransformOverride : IMovementState {
    virtual void DoGetLocation(NiPoint3 &) const = 0;
};
class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride {
    IMovementControllerRegisterInterface *pRegisterInterface;
    virtual void DoGetLocation(NiPoint3 &) const;
};

// Slot three receives both the state and an output reference. The shared declaration omits the output.
static __forceinline void GetPosition(const IMovementState *state, NiPoint3 &position) {
    typedef void (*Getter)(const IMovementState *, NiPoint3 &);
    (*reinterpret_cast<Getter const *const *>(state))[3](state, position);
}

static inline __m128 RotatePosition(const __m128 *axes, __m128 v) {
    __m128 x = _mm_mul_ps(axes[0], _mm_shuffle_ps(v, v, 0));
    __m128 y = _mm_mul_ps(axes[1], _mm_shuffle_ps(v, v, 0x55));
    __m128 z = _mm_mul_ps(axes[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static __forceinline void Invert(const NiTransform &source, NiTransform &dest) {
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = _mm_load_ps(DirectX_g_XMIdentityR3);
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    translation =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                   _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                              _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    __m128 inv = _mm_mul_ps(translation, scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&dest.m_Translate.x, inv);
}

struct PackedRotation {
    __m128 row[3];

    __m128 rotateRow(__m128 v) const {
        PackedRotation lanes;
        lanes.row[0] = _mm_shuffle_ps(v, v, 0x0);
        lanes.row[1] = _mm_shuffle_ps(v, v, 0x55);
        lanes.row[2] = _mm_shuffle_ps(v, v, 0xaa);
        PackedRotation weighted;
        weighted.row[0] = _mm_mul_ps(lanes.row[0], row[0]);
        weighted.row[1] = _mm_mul_ps(lanes.row[1], row[1]);
        weighted.row[2] = _mm_mul_ps(lanes.row[2], row[2]);
        return _mm_add_ps(_mm_add_ps(weighted.row[0], weighted.row[1]), weighted.row[2]);
    }
};

struct AffineMatrix {
    PackedRotation rotation;
    __m128 origin;
};

static inline AffineMatrix loadTransform(const NiTransform &src) {
    AffineMatrix value;
    value.rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
    value.rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
    value.rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
    value.origin = _mm_load_ps(&src.m_Translate.x);
    return value;
}

static inline void storeTransform(NiTransform &dest, const AffineMatrix &src) {
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
    _mm_store_ps(&dest.m_Translate.x, src.origin);
}

static inline NiTransform compose(const NiTransform &left, const NiTransform &right) {
    AffineMatrix product;
    PackedRotation basis = loadTransform(left).rotation;
    PackedRotation input;
    input.row[0] = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
    input.row[1] = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
    product.rotation.row[0] = basis.rotateRow(input.row[0]);
    input.row[2] = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
    product.rotation.row[1] = basis.rotateRow(input.row[1]);
    product.rotation.row[2] = basis.rotateRow(input.row[2]);
    __m128 origin = _mm_load_ps(&left.m_Translate.x);
    __m128 position = _mm_load_ps(&right.m_Translate.x);
    __m128 rotated = RotatePosition(basis.row, position);
    __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
    __m128 translation = _mm_and_ps(origin, DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(position, DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    product.origin = _mm_add_ps(_mm_mul_ps(composed, factor), translation);
    NiTransform result;
    storeTransform(result, product);
    return result;
}

// src: PC_PDB_2019 0x14254d950
void MovementStateTweener::DoGetLocation(NiPoint3 &arRetLocation) const {
    IMovementQueryTweener *frame = pRegisterInterface ? pRegisterInterface->Query(&IMovementQueryTweener_TypeString) : 0;
    if (frame) {
        NiTransform actorXForm;
        actorXForm.m_fScale = 1.0f;
        GetPosition(pMovementState, actorXForm.m_Translate);
        IMovementState_GetCCRotation(pMovementState, actorXForm.m_Rotate);
        actorXForm.m_fScale = 1.0f;
        NiTransform tweenerXForm;
        tweenerXForm.m_fScale = 1.0f;
        frame->GetTransform(tweenerXForm);
        NiTransform invTweenerXForm;
        invTweenerXForm.m_fScale = 1.0f;
        Invert(tweenerXForm, invTweenerXForm);

        NiTransform untweenedXForm = compose(invTweenerXForm, actorXForm);
        arRetLocation = untweenedXForm.m_Translate;
    } else {
        GetPosition(pMovementState, arRetLocation);
    }
}
}   // namespace ns_MovementStateTweener_DoGetLocation
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14254dc00  bspathfinding/MovementStateTweener.cpp:146
namespace ns_MovementStateTweener_DoGetEulerAngles {

// The interface name the movement query tweener registers under (set up by InitializeIMovementQueryTweenerFixedString).
extern BSFixedString IMovementQueryTweener_TypeString;


// The controller's registration interface: destructor, RegisterInterface, GetInterface, GetMutableInterface.
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface(const BSFixedString& arInterfaceName, IMovementInterface* apInterface) = 0;
    virtual const IMovementInterface* GetInterface(const BSFixedString& arInterfaceName) const = 0;
    virtual IMovementInterface* GetMutableInterface(const BSFixedString& arInterfaceName) = 0;
};

// The movement state as the tweener reads it: GetRotation is a plain member function, DoGetEulerAngles is vtable slot 4
// (slots 1 and 2 have no known name; the tweener overrides them).
struct IMovementState {
    void GetRotation(NiMatrix3& arRotation) const;
    virtual ~IMovementState();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void DoGetLocation(NiPoint3& arLocation) const = 0;
    virtual void DoGetEulerAngles(NiPoint3& arEulerAngles) const = 0;
};

class MovementAgent {
protected:
    virtual ~MovementAgent();
    unsigned int uiUnknown08; // meaning unknown
    IMovementState* pMovementState;
};

struct MovementStateTransformOverride : IMovementState {};

class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride {
    IMovementControllerRegisterInterface* pRegisterInterface;
    virtual void DoGetEulerAngles(NiPoint3& arRetEulerAngles) const;
};

// Q14: the inline NiMatrix3::Transpose(), shaped like its kept copy 0x14013f260: DirectX's 4x4 transpose of the three rows
// and g_XMIdentityR3; the fourth row is not stored.
static inline NiMatrix3 TransposeNiMatrix3(const NiMatrix3& arMat)
{
    __m128 r0 = _mm_load_ps(arMat.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(arMat.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(arMat.m_pEntry[2].m_pt);
    __m128 r3 = DirectX::g_XMIdentityR3;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    NiMatrix3 result;
    _mm_store_ps(result.m_pEntry[0].m_pt, r0);
    _mm_store_ps(result.m_pEntry[1].m_pt, r1);
    _mm_store_ps(result.m_pEntry[2].m_pt, r2);
    return result;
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

// src: PC_PDB_2019 0x14254dc00

void MovementStateTweener::DoGetEulerAngles(NiPoint3& arRetEulerAngles) const
{
    if (pRegisterInterface) {
        const IMovementQueryTweener* pQueryTweener = static_cast<const IMovementQueryTweener*>(
            pRegisterInterface->GetMutableInterface(IMovementQueryTweener_TypeString));
        if (pQueryTweener) {
            NiMatrix3 actorRot;
            pMovementState->GetRotation(actorRot);

            NiTransform tweenerXForm;
            tweenerXForm.m_fScale = 1.0f;
            pQueryTweener->GetTransform(tweenerXForm);

            // the actor's rotation with the tween's rotation undone
            NiMatrix3 untweenedRot = MultiplyNiMatrix3(TransposeNiMatrix3(tweenerXForm.m_Rotate), actorRot);
            untweenedRot.ToEulerAnglesZXY(arRetEulerAngles.z, arRetEulerAngles.x, arRetEulerAngles.y);
            return;
        }
    }
    pMovementState->DoGetEulerAngles(arRetEulerAngles);
}
}   // namespace ns_MovementStateTweener_DoGetEulerAngles

// @f4 0x14254df90  bspathfinding/MovementStateTweener.cpp:206
struct ContainerAllocatorFunctor {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
};

struct BSTArrayHeapAllocator;

void MovementStateTweener_DoGetAnimationSpeed(BSTArrayHeapAllocator* allocator)
{
    ContainerAllocatorFunctor* functor = *(ContainerAllocatorFunctor**)((uint8_t*)allocator - 8);
    functor->unk30();
}

// @f4 0x14254dfb0  bspathfinding/MovementStateTweener.cpp:214
// An object with at least eight virtual functions.
struct VirtualOwner {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

// MovementStateTweener_DoGetCurrentSpeed: forwards to the object whose pointer sits just before this sub-object.  src: reasoned name (placeholder kept)
void MovementStateTweener_DoGetCurrentSpeed(char* self)
{
    VirtualOwner* owner = *(VirtualOwner**)(self - 8);
    owner->unk38();
}

// @f4 0x14254dfd0  bspathfinding/MovementStateTweener.cpp:221
namespace ns_MovementStateTweener_DoGetRotationSpeed {

class IMovementQueryTweener
{
public:
    virtual ~IMovementQueryTweener();
    virtual void Reset();
    virtual void Update();
    virtual void GetVelocity(NiPoint3& velocity, float& blend);
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Reset();
    virtual void Update();
    virtual IMovementQueryTweener* FindState(uint32_t& typeId);
};

struct MovementSource;

struct MovementSourceDispatch
{
    void (*sourceOperations[8])();
    void (*getVelocity)(MovementSource*, NiPoint3&);
};

struct MovementSource
{
    MovementSourceDispatch* dispatch;
};

struct MovementStateTweener
{
    const void* dispatch;
    IMovementControllerRegisterInterface* provider;
};

struct MovementStateOwner
{
    MovementSource* source;
    MovementStateTweener tweener;
};

extern NiPoint3 NiPoint3_ZERO;
extern uint32_t IMovementQueryTweener_TypeString;

void MovementStateTweener_DoGetRotationSpeed(MovementStateTweener* tweener, NiPoint3& arOutRotationSpeed)
{
    IMovementControllerRegisterInterface* provider = tweener->provider;
    IMovementQueryTweener* state = provider ? provider->FindState(IMovementQueryTweener_TypeString) : 0;
    arOutRotationSpeed = NiPoint3_ZERO;
    MovementStateOwner* owner = reinterpret_cast<MovementStateOwner*>(
        reinterpret_cast<char*>(tweener) - offsetof(MovementStateOwner, tweener));
    if (state) {
        NiPoint3 dummy(NiPoint3_ZERO);
        float blend = 0.0f;
        state->GetVelocity(dummy, blend);
        NiPoint3 rotationSpeed;
        owner->source->dispatch->getVelocity(owner->source, rotationSpeed);
        arOutRotationSpeed = rotationSpeed;
    } else {
        owner->source->dispatch->getVelocity(owner->source, arOutRotationSpeed);
    }
}
}   // namespace ns_MovementStateTweener_DoGetRotationSpeed

// @f4 0x14254e0c0  bspathfinding/MovementStateTweener.cpp:244
namespace ns_MovementStateTweener_DoGetMovementRotation {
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


// Slot nine is unresolved on IMovementState. Both calls pass a point by reference.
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

class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride {
public:
  IMovementControllerRegisterInterface *pRegisterInterface;

private:
  virtual void DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const;
};

namespace MovementUtils {
void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle, NiMatrix3& arOutRotation);
}

// src: PC_PDB_2019 0x14254e0c0
void MovementStateTweener::DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const {
  NiMatrix3 actorMovementRot;
  NiMatrix3 untweenedMovementRot;
  NiPoint3 actorMovementRotEuler;
  if (pRegisterInterface) {
    IMovementQueryTweener *pTweener = pRegisterInterface->QueryInterface(&IMovementQueryTweener_TypeString);
    if (pTweener) {
      reinterpret_cast<const IMovementState *>(pMovementState)->DoGetMovementRotation(actorMovementRotEuler);
      MovementUtils::ComputeRotationFromEulerAngles(actorMovementRotEuler.z, actorMovementRotEuler.x, actorMovementRotEuler.y, actorMovementRot);
      NiTransform tweenerXForm;
      tweenerXForm.m_fScale = real_3f800000;
      pTweener->GetTransform(tweenerXForm);
      untweenedMovementRot = multiply(actorMovementRot, tweenerXForm.m_Rotate);
      untweenedMovementRot.ToEulerAnglesZXY(arRetMovementRotation.z, arRetMovementRotation.x, arRetMovementRotation.y);
      return;
    }
  }
  reinterpret_cast<const IMovementState *>(pMovementState)->DoGetMovementRotation(arRetMovementRotation);
}
}   // namespace ns_MovementStateTweener_DoGetMovementRotation

// @f4 0x14254e250  bspathfinding/MovementStateTweener.cpp:108
namespace ns_MovementStateTweener_MakeActorCCXform {
struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Fill(void* target);
};

void IMovementState_GetCCRotation(void* source, void* record);

// Lets the object's source (+0x10) fill the record's part at +0x30, completes the record with IMovementState_GetCCRotation and sets
// its float at +0x3C to 1.
void MovementStateTweener_MakeActorCCXform(char* object, NiTransform* arRetXForm)
{
    (*reinterpret_cast<IMovementState**>(object + 0x10))->Fill(reinterpret_cast<char*>(arRetXForm) + 0x30);
    IMovementState_GetCCRotation(*reinterpret_cast<IMovementState**>(object + 0x10), arRetXForm);
    arRetXForm->m_fScale = 1.0f;
}
}   // namespace ns_MovementStateTweener_MakeActorCCXform

// @f4 0x14254e290  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementStateTweener {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementStateTweener;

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

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementStateTweener, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementStateTweener, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementStateTweener, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementStateTweener

// @f4 0x14254e2e0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementStateTweener {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_MovementStateTweener[];


struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const BSFixedString& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_MovementStateTweener(const BSFixedString& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_MovementStateTweener(const BSFixedString& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_MovementStateTweener;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementStateTweener

// @f4 0x14254e330  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_MovementStateTweener_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementStateTweener;
extern void* AutoRegisterMovementAgentCreator_MovementStateTweener_vftable;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementStateTweener_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementStateTweener;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_MovementStateTweener_vftable;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementStateTweener_ctor

// @f4 0x14254e420
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementStateTweener {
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

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementStateTweener

// @f4 0x14254e470
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementStateTweener {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementStateTweener(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementStateTweener(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementStateTweener

// @f4 0x14254e4c0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateTweener {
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

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateTweener

// @f4 0x14254e510
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementStateTweener {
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

	void* BSTDerivedCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::BSTDerivedCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementStateTweener

// @f4 0x14254e560
namespace ns_MovementStateTransformOverride_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementState, vtable slot 0 is its scalar deleting destructor)
class IMovementState
{
public:
	virtual ~IMovementState() { IMovementInterface_dtor(this); }

	void* MovementStateTransformOverride_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementState::MovementStateTransformOverride_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementState::~IMovementState();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementStateTransformOverride_scalar_deleting_dtor

// @f4 0x14254e5c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementStateTweener_dtor(void*, int);

void* MovementStateTweener_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementStateTweener_dtor(apArg1, apArg2);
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

// @f4 0x14254e620  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementStateTweener_MovementAgent_Create {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementStateTweener@@6B@
extern const void* const MovementStateTweener_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementStateTweener@@6BMovementStateTransformOverride@@@
extern const void* const MovementStateTweener_vftable_MovementStateTransformOverride[];

// MovementStateTweener (src: RTTI), 0x28 bytes
struct MovementStateTweener {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableMovementStateTransformOverride;
    uint64_t pRegisterInterface;
};

// base class constructor
void MovementAgent_ctor(MovementStateTweener* object);

// src: RTTI (allocates and constructs a MovementStateTweener)
MovementStateTweener* CreateMovementStateTweener()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementStateTweener* object = static_cast<MovementStateTweener*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementStateTweener), 0, false));
    if (object) {
        MovementAgent_ctor(object);
        object->pRegisterInterface = 0;
        object->vtable = MovementStateTweener_vftable_MovementAgent;
        object->vtableMovementStateTransformOverride = MovementStateTweener_vftable_MovementStateTransformOverride;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementStateTweener_MovementAgent_Create

// @f4 0x14254e6a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementStateTweener_MovementAgent_Destroy(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3eec0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementStateTweener {
extern float DEG_1_MovementStateTweener;
extern float real_41700000;
extern float DEG_15_MovementStateTweener;

void init_DEG_15_MovementStateTweener()
{
	DEG_15_MovementStateTweener = real_41700000 * DEG_1_MovementStateTweener;
}
}   // namespace ns_init_DEG_15_MovementStateTweener

// @f4 0x142b3eee0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementStateTweener {
extern float DEG_TO_RAD_MovementStateTweener;
extern float DEG_1_MovementStateTweener;

void init_DEG_1_MovementStateTweener()
{
    DEG_1_MovementStateTweener = DEG_TO_RAD_MovementStateTweener;
}
}   // namespace ns_init_DEG_1_MovementStateTweener

// @f4 0x142b3f020  bspathfinding/MovementDefines.h:247
extern float DEG_15_MovementStateTweener;
extern float fMaxAngleToConsiderForwardC_MovementStateTweener;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementStateTweener()
{
    fMaxAngleToConsiderForwardC_MovementStateTweener = DEG_15_MovementStateTweener;
}

// @f4 0x142b3f040  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementStateTweener {
extern float DEG_1_MovementStateTweener;
extern float fSmallAngleS_MovementStateTweener;

void init_Movement_Constants_fSmallAngleS_MovementStateTweener()
{
    fSmallAngleS_MovementStateTweener = DEG_1_MovementStateTweener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementStateTweener

// @f4 0x142b3f060  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementStateTweener {
extern float DEG_1_MovementStateTweener;
extern float fSmallAngleSpeedS_MovementStateTweener;

void init_Movement_Constants_fSmallAngleSpeedS_MovementStateTweener()
{
    fSmallAngleSpeedS_MovementStateTweener = DEG_1_MovementStateTweener;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementStateTweener

// @f4 0x142c03c20
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementStateTweener;

void atexit_autoRegisterMovementStateTweener()
{
    autoRegisterMovementStateTweener = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142c03c30
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementStateTweener;
void BSFixedString_dtor(void *object);

void atexit_MovementStateTweener_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementStateTweener); }
