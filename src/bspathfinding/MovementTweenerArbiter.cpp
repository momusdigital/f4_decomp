// Functions of bspathfinding/MovementTweenerArbiter in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <type_traits>
#include "NiPoint3.h"
#include "NiPoint4.h"
#include <intrin.h>
#include "shared/CreatorObject.h"
#include "shared/FactoryBase.h"
#include "shared/IMovementSetTweener.h"
#include "shared/MovementArbiter.h"
#include "shared/StaticObject.h"
#include "shared/IMovementTweenerAgent.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "shared/BSPathingStreamRead.h"
#include "BSIntrusiveRefCounted.h"
#include "IMovementState.h"
#include "NiTransform.h"
#include "MemoryManager.h"
#include "shared/BSTDerivedCreator.h"
#include "Setting.h"
#include "types/IMovementQueryTweener.h"
#include "types/MovementCorrection.h"
#include "types/MovementTweenerAgentOutputData.h"
#include "types/MovementTweenerOutputData.h"
#include "types/IPipelineStageInterface.h"
#include "types/MovementTweenerAgent.h"

// @f4 0x1424f6470  bspathfinding/MovementTweenerArbiter.cpp:82
namespace ns_MovementTweenerArbiter_ctor {
extern char MovementTweenerArbiter_vftable_MovementArbiter[];
extern char MovementTweenerArbiter_vftable_IMovementSetTweener[];
extern char MovementTweenerArbiter_vftable_IMovementQueryTweener[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void MovementArbiter_ctor(void*);
void MovementCorrection_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void* BSTSingletonImplicit_QInstance_IMovementTweenerAgent();

struct State {
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
    float g;
    float h;
    float i;
    volatile int j;
};

class MovementTweenerArbiter {
public:
    MovementTweenerArbiter();
};

MovementTweenerArbiter::MovementTweenerArbiter()
{
    MovementArbiter_ctor(this);

    ((void**)this)[0] = MovementTweenerArbiter_vftable_MovementArbiter;
    ((void**)this)[3] = MovementTweenerArbiter_vftable_IMovementSetTweener;
    void* correction = this + 0x50;
    ((void**)this)[4] = MovementTweenerArbiter_vftable_IMovementQueryTweener;

    State* st = (State*)(this + 0x28);
    st->a = NiPoint3_ZERO;
    st->b = NiPoint3_ZERO_y;
    st->c = NiPoint3_ZERO_z;
    st->d = NiPoint3_ZERO;
    st->e = NiPoint3_ZERO_y;
    st->f = NiPoint3_ZERO_z;
    st->g = NiPoint3_ZERO;
    st->h = NiPoint3_ZERO_y;
    st->i = NiPoint3_ZERO_z;
    st->j = 0;

    void* agents = this + 0xe8;

    MovementCorrection_ctor(correction);
    *(unsigned int*)(this + 0xe0) = 0;
    BSTArrayHeapAllocator_ctor(agents);
    BSTArrayBase_ctor((uint8_t*)agents + 0x10);
    *(void**)(this + 0x100) = 0;
    *(void**)(this + 0x108) = BSTSingletonImplicit_QInstance_IMovementTweenerAgent();
}
}   // namespace ns_MovementTweenerArbiter_ctor

// @f4 0x1424f6580  bspathfinding/MovementTweenerArbiter.cpp:88
namespace ns_MovementTweenerArbiter_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t IMovementQueryTweener_vftable[];
extern uint8_t IMovementSetTweener_vftable[];
extern uint8_t MovementTweenerArbiter_vftable_MovementArbiter[];
extern uint8_t MovementTweenerArbiter_vftable_IMovementSetTweener[];
extern uint8_t MovementTweenerArbiter_vftable_IMovementQueryTweener[];
extern uint8_t IMovementSetTweener_TypeString[];
extern uint8_t IMovementQueryTweener_TypeString[];
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void IMovementInterface_dtor(uint64_t);
extern void MovementCorrection_dtor(uint64_t);
extern void MovementArbiter_dtor(uint64_t);

void MovementTweenerArbiter_dtor(uint64_t *self)
{
  int64_t *value1;

  *self = reinterpret_cast<uint64_t>(MovementTweenerArbiter_vftable_MovementArbiter);
  self[3] = reinterpret_cast<uint64_t>(MovementTweenerArbiter_vftable_IMovementSetTweener);
  self[4] = reinterpret_cast<uint64_t>(MovementTweenerArbiter_vftable_IMovementQueryTweener);
  value1 = (int64_t *)self[0x20];
  if (value1 != (int64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)(*value1 + 0x20)))((uint64_t)(value1), (uint64_t)(IMovementSetTweener_TypeString));
    ((Callback2V)(*(uint64_t *)(*(int64_t *)self[0x20] + 0x20)))((uint64_t)(self[0x20]), (uint64_t)(IMovementQueryTweener_TypeString));
    self[0x20] = 0;
  }
  if (self[0x1d] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 0x1d));
    *(uint32_t *)(self + 0x1f) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x1f));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 0x1d));
  MovementCorrection_dtor((uint64_t)(self + 10));
  self[4] = reinterpret_cast<uint64_t>(IMovementQueryTweener_vftable);
  IMovementInterface_dtor((uint64_t)(self + 4));
  self[3] = reinterpret_cast<uint64_t>(IMovementSetTweener_vftable);
  IMovementInterface_dtor((uint64_t)(self + 3));
  MovementArbiter_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_MovementTweenerArbiter_dtor

// @f4 0x1424f6680  bspathfinding/MovementTweenerArbiter.cpp:98
namespace ns_MovementTweenerArbiter_GetPipelineStage {
extern char IMovementTweenerAgent_StageString;

class BGSProcedureRangeExecState
{
public:
    const void* MovementTweenerArbiter_GetPipelineStage() const;
};

const void* BGSProcedureRangeExecState::MovementTweenerArbiter_GetPipelineStage() const
{
    return &IMovementTweenerAgent_StageString;
}
}   // namespace ns_MovementTweenerArbiter_GetPipelineStage

// @f4 0x1424f6690  bspathfinding/MovementTweenerArbiter.cpp:108
namespace ns_MovementTweenerArbiter_GetArbiterType {
extern int S4_MovementTweenerArbiter;
extern unsigned char typeString_MovementTweenerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementTweenerArbiter_QClassArbiterType_typeString();

void* MovementTweenerArbiter_GetArbiterType()
{
    if ((S4_MovementTweenerArbiter & 1) == 0)
    {
        S4_MovementTweenerArbiter = S4_MovementTweenerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementTweenerArbiter, "Tweener Arbiter");
        atexit_atonexit(atexit_MovementTweenerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementTweenerArbiter;
}
}   // namespace ns_MovementTweenerArbiter_GetArbiterType

// @f4 0x1424f66f0  bspathfinding/MovementTweenerArbiter.cpp:118
namespace ns_MovementTweenerArbiter_QClassArbiterType {
extern int S4_MovementTweenerArbiter;
extern unsigned char typeString_MovementTweenerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementTweenerArbiter_QClassArbiterType_typeString();

void* MovementTweenerArbiter_QClassArbiterType()
{
    if ((S4_MovementTweenerArbiter & 1) == 0)
    {
        S4_MovementTweenerArbiter = S4_MovementTweenerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementTweenerArbiter, "Tweener Arbiter");
        atexit_atonexit(atexit_MovementTweenerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementTweenerArbiter;
}
}   // namespace ns_MovementTweenerArbiter_QClassArbiterType

// @f4 0x1424f6750  bspathfinding/MovementTweenerArbiter.cpp:127
namespace ns_MovementTweenerArbiter_GetArbiterSaveType {
// MovementTweenerArbiter virtual slot 3: reports a fixed arbiter kind.
unsigned char MovementTweenerArbiter_GetArbiterSaveType()
{
    return 4;
}
}   // namespace ns_MovementTweenerArbiter_GetArbiterSaveType

// @f4 0x1424f6760  bspathfinding/MovementTweenerArbiter.cpp:135
uint8_t MovementTweenerArbiter_QClassArbiterSaveType()
{
    return 4;
}

// @f4 0x1424f6770  bspathfinding/MovementTweenerArbiter.cpp:143
namespace ns_MovementTweenerArbiter_RegisterWithController {
extern "C" void* IMovementSetTweener_TypeString;
extern "C" void* IMovementQueryTweener_TypeString;

struct MovementTweenerArbiter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pMovementState;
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
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t pAgentsA_pBuffer;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t pRegisterInterface;
};

typedef void (*FUN_VTABLE_FUNC)(void*, void*, void*);

extern "C" void MovementTweenerArbiter_RegisterWithController(MovementTweenerArbiter* self, void* arRegisterInterface)
{
    self->pRegisterInterface = (uint64_t)arRegisterInterface;
    void** vtable = *(void***)arRegisterInterface;
    FUN_VTABLE_FUNC func = (FUN_VTABLE_FUNC)vtable[1];
    func(arRegisterInterface, &IMovementSetTweener_TypeString, &self->unk18);
    void* obj = (void*)self->pRegisterInterface;
    void** vtable2 = *(void***)obj;
    FUN_VTABLE_FUNC func2 = (FUN_VTABLE_FUNC)vtable2[1];
    func2(obj, &IMovementQueryTweener_TypeString, &self->unk20);
}
}   // namespace ns_MovementTweenerArbiter_RegisterWithController

// @f4 0x1424f67c0  bspathfinding/MovementTweenerArbiter.cpp:160
namespace ns_MovementTweenerArbiter_UnregisterWithController {
class MovementTweenerArbiter;

extern const void* IMovementSetTweener_TypeString;  // an interface id
extern const void* IMovementQueryTweener_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementTweenerArbiter's vtable); the function's name is not known. Withdraws its two interfaces from the
// registry kept at +0x100 and forgets the registry.
void MovementTweenerArbiter_UnregisterWithController(MovementTweenerArbiter* object)
{
    IMovementControllerRegisterInterface*& registry = *reinterpret_cast<IMovementControllerRegisterInterface**>(reinterpret_cast<char*>(object) + 0x100);
    if (registry) {
        registry->Remove(&IMovementSetTweener_TypeString);
        registry->Remove(&IMovementQueryTweener_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementTweenerArbiter_UnregisterWithController

// @f4 0x1424f6810  bspathfinding/MovementTweenerArbiter.cpp:178
namespace ns_MovementTweenerArbiter_Activate {
class MovementTweenerArbiter;

struct IMovementState {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementTweenerArbiter's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0xE0.
void MovementTweenerArbiter_Activate(MovementTweenerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0xE0) = (*reinterpret_cast<IMovementState**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementTweenerArbiter_Activate

// @f4 0x1424f6840  bspathfinding/MovementTweenerArbiter.cpp:187
namespace ns_MovementTweenerArbiter_Init {
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

struct MovementTweenerArbiter {
    uint8_t unk00[0x28];
    float State_AccumTranslation_x;
    float State_AccumTranslation_y;
    float State_AccumTranslation_z;
    float State_AccumRotation_x;
    float State_AccumRotation_y;
    float State_AccumRotation_z;
};

extern "C" void MovementTweenerArbiter_Init(MovementTweenerArbiter* self)
{
    self->State_AccumTranslation_x = NiPoint3_ZERO;
    self->State_AccumTranslation_y = NiPoint3_ZERO_y;
    self->State_AccumTranslation_z = NiPoint3_ZERO_z;
    self->State_AccumRotation_x = NiPoint3_ZERO;
    self->State_AccumRotation_y = NiPoint3_ZERO_y;
    self->State_AccumRotation_z = NiPoint3_ZERO_z;
}
}   // namespace ns_MovementTweenerArbiter_Init

// @f4 0x1424f68a0  bspathfinding/MovementTweenerArbiter.cpp:228
namespace ns_MovementTweenerArbiter_UpdateSmallDelta {
class MovementTweenerArbiter;

void MovementTweenerArbiter_Update(MovementTweenerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementTweenerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0xF0 and +0x130) on to MovementTweenerArbiter_Update.
void MovementTweenerArbiter_UpdateSmallDelta(MovementTweenerArbiter* object, char* arUpdateData)
{
    MovementTweenerArbiter_Update(object, arUpdateData + 0xF0, arUpdateData + 0x130);
}
}   // namespace ns_MovementTweenerArbiter_UpdateSmallDelta

// @f4 0x1424f68c0  bspathfinding/MovementTweenerArbiter.cpp:237
namespace ns_MovementTweenerArbiter_UpdateLargeDelta {
class MovementTweenerArbiter;

void MovementTweenerArbiter_UpdateLargeDelta(MovementTweenerArbiter*)
{
}
}   // namespace ns_MovementTweenerArbiter_UpdateLargeDelta

// @f4 0x1424f68d0  bspathfinding/MovementTweenerArbiter.cpp:347
namespace ns_MovementTweenerArbiter_SetupTweenerForNextAnim {
class MovementTweenerArbiter;

void MovementCorrection_operator_assign(void* member);

// src: RTTI (slot 1 of MovementTweenerArbiter's vtable); the function's name is not known. Calls MovementCorrection_operator_assign on the
// member at +0x38 and answers true.
bool MovementTweenerArbiter_SetupTweenerForNextAnim(MovementTweenerArbiter* object)
{
    MovementCorrection_operator_assign(reinterpret_cast<char*>(object) + 0x38);
    return true;
}
}   // namespace ns_MovementTweenerArbiter_SetupTweenerForNextAnim

// @f4 0x1424f68f0  bspathfinding/MovementTweenerArbiter.cpp:356
namespace ns_MovementTweenerArbiter_ClearTweenerData {
struct MovementTweenerArbiter;

struct MovementTweenerArbiter
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

void MovementCorrection_ClearCorrection(void*);

void MovementTweenerArbiter_ClearTweenerData(MovementTweenerArbiter* apArg1)
{
    MovementCorrection_ClearCorrection(&apArg1->m38);
}
}   // namespace ns_MovementTweenerArbiter_ClearTweenerData

// @f4 0x1424f6900  bspathfinding/MovementTweenerArbiter.cpp:196
// src: reasoned layout from this function: a blackboard value (slot 1 takes the computed data)
class TweenerBlackboardValue {
public:
    virtual void v00();
    virtual void v01(void* data);
};

// src: reasoned layout from this function: the blackboard (slot 3 finds a key's value)
class TweenerBlackboard {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual TweenerBlackboardValue* v03(const void* key);
};

// src: RTTI (MovementTweenerArbiter's base); slot 2 is called at the end; fields from this function
class MovementTweenerArbiterView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();

    uint8_t unk08[0x30];
    uint8_t unk38[0xb0];              // 38
    TweenerBlackboard* blackboard;    // E8
};

extern bool bUseTweenedAnimationsSC_uValue_str;     // whether the tween data is published
extern uint8_t IMovementSetCorrectionData_TypeString;  // the blackboard key it is published under
bool MovementCorrection_ComputeCorrection(void* tweener, void* agent, void* data);   // computes the tween data

// src: RTTI (slot 3 of MovementTweenerArbiter's vtable); the function's name is not known. When enabled, computes the
// tween data for the owner (the pointer just before this base) and publishes it on the blackboard, then calls slot 2.
void MovementTweenerArbiter_InitTweeningCorrection(MovementTweenerArbiterView* arbiter)
{
    uint8_t data[0x80];
    if (bUseTweenedAnimationsSC_uValue_str) {
        if (MovementCorrection_ComputeCorrection(arbiter->unk38, reinterpret_cast<void**>(arbiter)[-1], data) && arbiter->blackboard) {
            TweenerBlackboardValue* value = arbiter->blackboard->v03(&IMovementSetCorrectionData_TypeString);
            if (value) {
                value->v01(data);
            }
        }
    }
    arbiter->v02();
}

// @f4 0x1424f6970  bspathfinding/MovementTweenerArbiter.cpp:366
namespace ns_MovementTweenerArbiter_GetTransform {
extern "C" void NiMatrix3_FromEulerAnglesZXY(void* self, float xmm1, float xmm2, float xmm3);

struct MovementTweenerArbiter {
    uint64_t unk00;
    uint32_t uiRefCount;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct NiTransform {
    uint8_t unk00[0x30];
    uint32_t m_Translate_x;
    uint32_t m_Translate_y;
    uint32_t m_Translate_z;
    uint32_t m_fScale;
};

extern "C" bool MovementTweenerArbiter_GetTransform(MovementTweenerArbiter* src, NiTransform& arRetTransform)
{
    arRetTransform.m_Translate_x = src->uiRefCount;
    arRetTransform.m_Translate_y = src->unk0c;
    arRetTransform.m_Translate_z = src->unk10;
    float f18 = *reinterpret_cast<float*>(&src->unk18);
    float f14 = *reinterpret_cast<float*>(&src->unk14);
    float f1c = *reinterpret_cast<float*>(&src->unk1c);
    NiMatrix3_FromEulerAnglesZXY(&arRetTransform, f1c, f14, f18);
    arRetTransform.m_fScale = 0x3F800000;
    return true;
}
}   // namespace ns_MovementTweenerArbiter_GetTransform

// @f4 0x1424f69c0  bspathfinding/MovementTweenerArbiter.cpp:378
namespace ns_MovementTweenerArbiter_GetCCTransform {
namespace DirectX { void XMScalarSinCos(float* pSin, float* pCos, float Value); }

extern const __m128 DirectX_g_XMIdentityR2;
extern const __m128 DirectX_g_XMNegateX;

struct NiPoint3Local { float x, y, z; };

struct __declspec(align(16)) NiMatrix3 {
    __m128 row[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    float m_Translate_x, m_Translate_y, m_Translate_z;
    float m_fScale;
};

class MovementTweenerArbiter {
public:
    float posX, posY, posZ;
    float pad2, pad3;
    float heading;
    virtual void Slot0();
    virtual void GetPipelineStage();
    virtual bool GetCCTransform(NiTransform& arRetTransform) const;
};

// src: PC_PDB_2019 0x1424f69c0
bool MovementTweenerArbiter::GetCCTransform(NiTransform& arRetTransform) const
{
    arRetTransform.m_Translate_x = posX;
    arRetTransform.m_Translate_y = posY;
    arRetTransform.m_Translate_z = posZ;
    float cosA, sinA;
    DirectX::XMScalarSinCos(&sinA, &cosA, -heading);
    __m128 sc = _mm_unpacklo_ps(_mm_set_ss(cosA), _mm_set_ss(sinA));
    __m128 row1 = _mm_mul_ps(_mm_shuffle_ps(sc, sc, 0xe1), DirectX_g_XMNegateX);
    __m128 row2 = DirectX_g_XMIdentityR2;
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[0], sc);
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[1], row1);
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[2], row2);
    arRetTransform.m_fScale = 1.0f;
    return true;
}
}   // namespace ns_MovementTweenerArbiter_GetCCTransform

// @f4 0x1424f6a50  bspathfinding/MovementTweenerArbiter.cpp:391
class MovementTweenerArbiter;

// src: RTTI (slot 3 of MovementTweenerArbiter's vtable); the function's name is not known. Copies the three values at
// +0x20 into the point it is given and the value at +0x2C into *heading; answers true.
bool MovementTweenerArbiter_GetSpeeds(MovementTweenerArbiter* object, uint32_t* point, uint32_t* heading)
{
    const uint32_t* fields = reinterpret_cast<const uint32_t*>(object);
    point[0] = fields[8];
    point[1] = fields[9];
    point[2] = fields[10];
    *heading = fields[11];
    return true;
}

// @f4 0x1424f6a70  bspathfinding/MovementTweenerArbiter.cpp:401
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* MovementTweenerArbiter_GetCorrection(UnkObject* self) {
    return &self->unk30;
}

// @f4 0x1424f6a80  bspathfinding/MovementTweenerArbiter.cpp:408
namespace ns_MovementTweenerArbiter_GetTweenerActive {
class MovementTweenerArbiter;

extern const void* IMovementQueryTweenerState_TypeString;  // an interface id

struct IMovementQueryTweenerState {
    virtual void Unused0();
    virtual bool IsActive();
};

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual IMovementQueryTweenerState* Find(const void* const* id);
};

// src: RTTI (slot 5 of MovementTweenerArbiter's vtable); the function's name is not known. Answers whether the tweener
// interface IMovementQueryTweenerState_TypeString of the registry at +0xE0 exists and reports itself active.
bool MovementTweenerArbiter_GetTweenerActive(MovementTweenerArbiter* object)
{
    IMovementControllerRegisterInterface* registry = *reinterpret_cast<IMovementControllerRegisterInterface**>(reinterpret_cast<char*>(object) + 0xE0);
    if (registry) {
        IMovementQueryTweenerState* tweener = registry->Find(&IMovementQueryTweenerState_TypeString);
        if (tweener) {
            return tweener->IsActive();
        }
    }
    return false;
}
}   // namespace ns_MovementTweenerArbiter_GetTweenerActive

// @f4 0x1424f6ac0  bspathfinding/MovementTweenerArbiter.cpp:416
namespace ns_MovementTweenerArbiter_GetTweenerTimeRemaining {
// Interface id passed to the controller's interface lookup (name unknown).
extern const char IMovementQueryTweenerState_TypeString[];

// src: PC_PDB_2019 (IMovementQueryTweener, reduced)
class IMovementQueryTweener
{
public:
    virtual ~IMovementQueryTweener();
    virtual void GetTransform();
    virtual float GetTweenerTimeRemaining() const = 0;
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


// src: PC_PDB_2019 (MovementCorrection, reduced; field names reasoned from use)
struct MovementCorrection
{
    int iCorrectionCount;           // 00
    char unk04[0x80 - 0x04];
    float fCorrectionTime;          // 80
    char unk84[0x88 - 0x84];
    float fMinimumTime;             // 88
    char unk8c[0x90 - 0x8c];
};

// src: PC_PDB_2019 (MovementTweenerArbiter, reduced)
class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener
{
public:
    virtual float GetTweenerTimeRemaining() const;

    char State[0x50 - 0x28];                                    // 28 StateData
    MovementCorrection ErrorCorrection;                         // 50
    unsigned int MyID;                                          // e0
    char pAgentsA[0x100 - 0xe8];                                // e8 BSTArray<IMovementTweenerAgent*>
    IMovementControllerRegisterInterface* pRegisterInterface;   // 100
};

// src: PC_PDB_2019 0x1424f6ac0
float MovementTweenerArbiter::GetTweenerTimeRemaining() const
{
    if (pRegisterInterface)
    {
        IMovementQueryTweener* pTweener = (IMovementQueryTweener*)pRegisterInterface->QueryInterface(IMovementQueryTweenerState_TypeString);
        if (pTweener)
            return pTweener->GetTweenerTimeRemaining();
    }
    if (ErrorCorrection.iCorrectionCount != 0)
    {
        float fResult = ErrorCorrection.fMinimumTime;
        if (ErrorCorrection.fCorrectionTime > fResult)
            fResult = ErrorCorrection.fCorrectionTime;
        return fResult;
    }
    return 0.0f;
}
}   // namespace ns_MovementTweenerArbiter_GetTweenerTimeRemaining

// @f4 0x1424f6b30  bspathfinding/MovementTweenerArbiter.cpp:426
namespace ns_MovementTweenerArbiter_AddAgent {
// src: PC_PDB_2019 0x1424f6b30
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    operator bool() const { return pPtr != nullptr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};


// src: RTTI for MovementAgent. The interface lookup uses the arbiter type as its key.
class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual const BSFixedString& GetAgentType() const;
    virtual const BSFixedString& GetAgentSaveType() const;
    virtual IMovementTweenerAgent* GetAgentInterface(const BSFixedString& arbiterType);
};

// src: PC_PDB_2019 0x1424f6b30
class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetArbiterType() const;

private:
    std::aligned_storage<16, 8>::type arbiterData;
};




template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void PushBack(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX) {
            ::new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

template <class Agent, class Output> class IMovementAgentDataTracker;

// src: PC_PDB_2019 0x1424f6b30
class MovementTweenerArbiter : public MovementArbiter,
                              public IMovementSetTweener,
                              public IMovementQueryTweener {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

private:
    struct StateData {
        std::aligned_storage<40, 8>::type stateData;
    };

    StateData State;
    MovementCorrection ErrorCorrection;
    unsigned int MyID;
    BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator> pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>* pDataTracker;
};

// src: PC_PDB_2019 0x1424f6b30
bool MovementTweenerArbiter::AddAgent(
    const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool added = false;
    if (aspAgent) {
        IMovementTweenerAgent* tweener = aspAgent->GetAgentInterface(GetArbiterType());
        added = tweener != nullptr;
        if (added) {
            pAgentsA.PushBack(tweener);
        }
    }
    return added;
}
}   // namespace ns_MovementTweenerArbiter_AddAgent

// @f4 0x1424f6bf0  bspathfinding/MovementTweenerArbiter.cpp:453
namespace ns_MovementTweenerArbiter_RemoveAgent {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetIndex(const T& aItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (((T*)data)[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiMove = size - auiIndex - auiCount < auiCount ? size - auiIndex - auiCount : auiCount;
        MoveItems(data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};


class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual void GetAgentType();
    virtual void GetAgentSaveType();
    virtual void* QInterface(void* apType);   // 18
    uint32_t uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;
};

class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    virtual void* QInterfaceType();   // 08
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);
    uint64_t unk08;
    uint64_t pMovementState;
};

class MovementTweenerArbiter : public MovementArbiter
{
public:
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);
    uint64_t pIMovementSetTweener;     // 18
    uint64_t pIMovementQueryTweener;   // 20
    uint64_t State0, State8, State10, State18, State20;   // 28
    uint64_t ErrorCorrection0, ErrorCorrection8, ErrorCorrection10, ErrorCorrection18, ErrorCorrection20, ErrorCorrection28, ErrorCorrection30, ErrorCorrection38, ErrorCorrection40, ErrorCorrection48, ErrorCorrection50, ErrorCorrection58, ErrorCorrection60, ErrorCorrection68, ErrorCorrection70, ErrorCorrection78, ErrorCorrection80, ErrorCorrection88;   // 50
    unsigned int MyID;   // e0
    BSTArray<IMovementTweenerAgent*> pAgentsA;   // e8
};

// src: PC_PDB_2019 0x1424f6bf0
bool MovementTweenerArbiter::RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    if (aspAgent)
    {
        IMovementTweenerAgent* pAgent = (IMovementTweenerAgent*)aspAgent->QInterface(QInterfaceType());
        bool bResult = pAgent != 0;
        if (bResult)
            pAgentsA.RemoveFast(pAgentsA.GetIndex(pAgent));
        return bResult;
    }
    return false;
}
}   // namespace ns_MovementTweenerArbiter_RemoveAgent

// @f4 0x1424f6cd0  bspathfinding/MovementTweenerArbiter.cpp:478
namespace ns_MovementTweenerArbiter_RemoveAllAgents {
class MovementTweenerArbiter;

// src: RTTI (slot 17 of MovementTweenerArbiter's vtable); the function's name is not known. Resets the 32-bit value at
// +0xF8 when the pointer at +0xE8 is set.
void MovementTweenerArbiter_RemoveAllAgents(MovementTweenerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0xE8)) {
        *reinterpret_cast<unsigned int*>(bytes + 0xF8) = 0;
    }
}
}   // namespace ns_MovementTweenerArbiter_RemoveAllAgents

// @f4 0x1424f6cf0  bspathfinding/MovementTweenerArbiter.cpp:488
namespace ns_MovementTweenerArbiter_SaveGame {
class BSPathingStreamWrite
{
public:
    virtual void Unknown00();
    virtual void WriteFloat(float value);   // slot 1
};

void MovementCorrection_Write(void* self, BSPathingStreamWrite* stream);

class MovementTweenerArbiter
{
public:
    virtual void Unknown00();
    virtual void GetPipelineStage();
    virtual void GetArbiterType();
    virtual void GetArbiterSaveType();
    virtual void RegisterWithController();
    virtual void GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init();
    virtual void UpdateSmallDelta();
    virtual void UpdateLargeDelta();
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();
    virtual void SaveGame(BSPathingStreamWrite& stream);   // slot 13

    uint8_t pad08[0x20];
    float v0, v1, v2, v3, v4, v5, v6, v7, v8, v9;
    uint8_t pad50[0x10];
};

void MovementTweenerArbiter::SaveGame(BSPathingStreamWrite& arStream)
{
    MovementCorrection_Write(pad50, &arStream);
    arStream.WriteFloat(v0);
    arStream.WriteFloat(v1);
    arStream.WriteFloat(v2);
    arStream.WriteFloat(v3);
    arStream.WriteFloat(v4);
    arStream.WriteFloat(v5);
    arStream.WriteFloat(v6);
    arStream.WriteFloat(v7);
    arStream.WriteFloat(v8);
    arStream.WriteFloat(v9);
}
}   // namespace ns_MovementTweenerArbiter_SaveGame

// @f4 0x1424f6db0  bspathfinding/MovementTweenerArbiter.cpp:501
namespace ns_MovementTweenerArbiter_LoadGame {



// A part of a movement controller that decides on the movement.  src: PC_PDB_2019 MovementArbiter
class MovementArbiter : public BSIntrusiveRefCounted {
public:
    virtual ~MovementArbiter();
    virtual void LoadGame(BSPathingStreamRead& arStream);

    const IMovementState* pMovementState;
};


// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}



// The data tracker of the tweener agents.  src: PC_PDB_2019 IMovementAgentDataTracker
template <class Agent, class Data>
class IMovementAgentDataTracker;

// A BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray layout
struct Unknown_AgentArray {
    IMovementTweenerAgent** data;
    uint32_t capacity;
    uint32_t size;
    uint64_t pad10;
};

// The arbiter that blends the movement of the tweener agents.  src: PC_PDB_2019 MovementTweenerArbiter
class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener {
public:
    // src: PC_PDB_2019 MovementTweenerArbiter::StateData
    struct StateData {
        NiPoint3 AccumTranslation;
        NiPoint3 AccumRotation;
        NiPoint3 LastFrameSpeedVector;
        float fLastFrameRotationSpeed;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    MovementCorrection ErrorCorrection;
    uint32_t MyID;
    Unknown_AgentArray pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>* pDataTracker;
};

// Reads the error correction and the accumulated movement state.  src: PC_PDB_2019 0x1424f6db0
void MovementTweenerArbiter::LoadGame(BSPathingStreamRead& arStream)
{
    ErrorCorrection.Read(arStream);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.AccumTranslation);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.AccumRotation);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.LastFrameSpeedVector);
    BSPathingStream::Trait<float>::Read(arStream, State.fLastFrameRotationSpeed);
}
}   // namespace ns_MovementTweenerArbiter_LoadGame

// @f4 0x1424f6e80  bspathfinding/MovementTweenerArbiter.cpp:246
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementTweenerArbiter_Update {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The engine's DirectXMath pieces this unit uses (Windows SDK names and layouts).
namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMVECTORF32
    {
        union
        {
            float f[4];
            XMVECTOR v;
        };
        operator XMVECTOR() const { return v; }
    };

    __declspec(align(16)) struct XMMATRIX
    {
        XMVECTOR r[4];
    };

    extern const XMVECTORF32 g_XMIdentityR3;

    const float XM_PI = 3.141592654f;
    const float XM_2PI = 6.283185307f;
    const float XM_1DIV2PI = 0.159154943f;
    const float XM_PIDIV2 = 1.570796327f;

    // DirectXMath's body (kept out of line by the compiler, as in the game)
    inline void XMScalarSinCos(float* pSin, float* pCos, float Value)
    {
        // Map Value to y in [-pi,pi], x = 2*pi*quotient + remainder.
        float quotient = XM_1DIV2PI * Value;
        if (Value >= 0.0f)
        {
            quotient = (float)((int)(quotient + 0.5f));
        }
        else
        {
            quotient = (float)((int)(quotient - 0.5f));
        }
        float y = Value - XM_2PI * quotient;

        // Map y to [-pi/2,pi/2] with sin(y) = sin(Value).
        float sign;
        if (y > XM_PIDIV2)
        {
            y = XM_PI - y;
            sign = -1.0f;
        }
        else if (y < -XM_PIDIV2)
        {
            y = -XM_PI - y;
            sign = -1.0f;
        }
        else
        {
            sign = +1.0f;
        }

        float y2 = y * y;

        // 11-degree minimax approximation
        *pSin = ( ( ( ( (-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f ) * y2 + 0.0083333310f ) * y2 - 0.16666667f ) * y2 + 1.0f ) * y;

        // 10-degree minimax approximation
        float p = ( ( ( ( -2.6051615e-07f * y2 + 2.4760495e-05f ) * y2 - 0.0013888378f ) * y2 + 0.041666638f ) * y2 - 0.5f ) * y2 + 1.0f;
        *pCos = sign * p;
    }

    inline XMMATRIX XMMatrixTranspose(const XMMATRIX& M)
    {
        // Q14: the two halves' shuffles in this order give the game's register choice
        XMVECTOR vTemp2 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(1, 0, 1, 0));
        XMVECTOR vTemp1 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(1, 0, 1, 0));
        XMMATRIX mResult;
        mResult.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
        XMVECTOR vTemp3 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(3, 2, 3, 2));
        XMVECTOR vTemp4 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(3, 2, 3, 2));
        mResult.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));
        return mResult;
    }
}

extern const DirectX::XMVECTORF32 DirectX_g_XMIdentityR2;
extern const DirectX::XMVECTORF32 DirectX_g_XMNegateX;

// src: PC_PDB_2019 (layout); the rotation helpers are the engine's DirectXMath forms
class NiMatrix3
{
public:
    void SetRows(const DirectX::XMMATRIX& kMatrix)
    {
        Row(0) = kMatrix.r[0];
        Row(1) = kMatrix.r[1];
        Row(2) = kMatrix.r[2];
    }

    DirectX::XMVECTOR& Row(int i) { return *reinterpret_cast<DirectX::XMVECTOR*>(&m_pEntry[i]); }
    const DirectX::XMVECTOR& Row(int i) const { return *reinterpret_cast<const DirectX::XMVECTOR*>(&m_pEntry[i]); }

    DirectX::XMMATRIX GetRows() const
    {
        DirectX::XMMATRIX kMatrix;
        kMatrix.r[0] = Row(0);
        kMatrix.r[1] = Row(1);
        kMatrix.r[2] = Row(2);
        kMatrix.r[3] = DirectX::g_XMIdentityR3;
        return kMatrix;
    }

    static DirectX::XMMATRIX ZRotationMatrix(float fAngle)
    {
        float fSin;
        float fCos;
        DirectX::XMScalarSinCos(&fSin, &fCos, fAngle);
        DirectX::XMVECTOR vSin = _mm_set_ss(fSin);
        DirectX::XMVECTOR vCos = _mm_set_ss(fCos);
        vCos = _mm_unpacklo_ps(vCos, vSin);
        DirectX::XMMATRIX kMatrix;
        kMatrix.r[0] = vCos;
        vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
        vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
        kMatrix.r[1] = vCos;
        kMatrix.r[2] = DirectX_g_XMIdentityR2;
        kMatrix.r[3] = DirectX::g_XMIdentityR3;
        return kMatrix;
    }

    void MakeZRotation(float fAngle)
    {
        DirectX::XMMATRIX kMatrix = ZRotationMatrix(-fAngle);
        _mm_store_ps(m_pEntry[0].m_pt, kMatrix.r[0]);
        _mm_store_ps(m_pEntry[1].m_pt, kMatrix.r[1]);
        _mm_store_ps(m_pEntry[2].m_pt, kMatrix.r[2]);
    }

    NiMatrix3 Transpose() const
    {
        NiMatrix3 kTranspose;
        kTranspose.SetRows(DirectX::XMMatrixTranspose(GetRows()));
        return kTranspose;
    }

    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[0].v.x * pt.x + m_pEntry[1].v.x * pt.y + m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x + m_pEntry[1].v.y * pt.y + m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x + m_pEntry[1].v.z * pt.y + m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    NiPoint4 m_pEntry[3];
};


struct MovementData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct MovementHandlerOutputDataSmallDelta : public MovementData
{
    float fTimeDelta;
    uint32_t unk34;
    uint64_t unk38;
};


struct MovementTweenerAgentOutputData
{
    MovementTweenerAgentOutputData() : Velocity(NiPoint3::ZERO), RotationSpeed(NiPoint3::ZERO) {}

    NiPoint3 Velocity;
    NiPoint3 RotationSpeed;
};

class IMovementState
{
public:
    virtual ~IMovementState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles(NiPoint3& rkEuler) const = 0;

    void GetEulerAngles(NiPoint3& rkEuler) const { DoGetEulerAngles(rkEuler); }
    void GetCCTransform(NiTransform& rkTransform) const;
};

class MovementArbiter
{
public:
    virtual ~MovementArbiter();

    uint64_t unknown008;
    const IMovementState* pMovementState;
};




template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::QBuffer())[index]; }
};

class IMovementTweenerAgent
{
public:
    virtual ~IMovementTweenerAgent();
    virtual void GetTweenerAgentType();
    virtual void ProcessUpdate(const MovementHandlerOutputDataSmallDelta& arUpdateData, MovementTweenerAgentOutputData& arOutputData);
};

template <class Agent, class OutputData>
class IMovementAgentDataTracker
{
public:
    virtual ~IMovementAgentDataTracker();
    virtual void TrackData(Agent* apAgent, OutputData& arOutputData);
};

class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener
{
public:
    struct StateData
    {
        NiPoint3 AccumTranslation;
        NiPoint3 AccumRotation;
        NiPoint3 LastFrameSpeedVector;
        float fLastFrameRotationSpeed;
    };

    StateData State;
    MovementCorrection ErrorCorrection;
    unsigned int MyID;
    BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator> pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>* pDataTracker;

private:
    void Update(const MovementHandlerOutputDataSmallDelta& arUpdateData, MovementTweenerOutputData& arRetData);
};

// src: PC_PDB_2019 0x1424f6e80
void MovementTweenerArbiter::Update(const MovementHandlerOutputDataSmallDelta& arUpdateData, MovementTweenerOutputData& arRetData)
{
    NiPoint3 linearAccum = NiPoint3::ZERO;
    NiPoint3 angularAccum = NiPoint3::ZERO;

    if (pAgentsA.GetSize() != 0)
    {
        NiPoint3 currentEuler;
        pMovementState->GetEulerAngles(currentEuler);
        NiTransform currentCCXForm;
        currentCCXForm.m_fScale = 1.0f;
        pMovementState->GetCCTransform(currentCCXForm);

        for (uint32_t i = 0; i < pAgentsA.GetSize(); ++i)
        {
            IMovementTweenerAgent* pAgent = pAgentsA[i];
            if (pAgent)
            {
                MovementTweenerAgentOutputData agentOutputData;
                pAgent->ProcessUpdate(arUpdateData, agentOutputData);
                pDataTracker->TrackData(pAgent, agentOutputData);
                linearAccum += agentOutputData.Velocity;
                angularAccum += agentOutputData.RotationSpeed;
            }
        }

        NiMatrix3 ccRot;
        ccRot.MakeZRotation(currentEuler.z);   // Q14: kept, the game stores this first rotation
        ccRot.MakeZRotation(currentEuler.z + angularAccum.z);
        NiPoint3 speed = ccRot.Transpose() * linearAccum;
        State.LastFrameSpeedVector = speed * (1.0f / arUpdateData.fTimeDelta);
        State.fLastFrameRotationSpeed = angularAccum.z / arUpdateData.fTimeDelta;
        float fInvTimeDelta = 1.0f / arUpdateData.fTimeDelta;
        arRetData.Velocity = speed * fInvTimeDelta;
        arRetData.RotationSpeed = angularAccum * fInvTimeDelta;

        State.AccumTranslation += linearAccum;
        State.AccumRotation += angularAccum;
    }
    else
    {
        arRetData.Velocity = NiPoint3::ZERO;
        arRetData.RotationSpeed = NiPoint3::ZERO;
    }
}
}   // namespace ns_MovementTweenerArbiter_Update
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424f7330  bspathfinding/MovementTweenerArbiter.cpp:37
namespace ns_MovementTweenerAgent_ctor {
extern void* MovementTweenerAgent_vftable_MovementAgent[];
extern void* MovementTweenerAgent_vftable_IMovementTweenerAgent[];
void MovementAgent_ctor(void* apThis);

void** MovementTweenerAgent_ctor(void** apThis)
{
	MovementAgent_ctor(apThis);
	apThis[0] = MovementTweenerAgent_vftable_MovementAgent;
	apThis[3] = MovementTweenerAgent_vftable_IMovementTweenerAgent;
	return apThis;
}
}   // namespace ns_MovementTweenerAgent_ctor

// @f4 0x1424f7370  bspathfinding/MovementTweenerArbiter.cpp:42
namespace ns_MovementTweenerAgent_dtor {
// IMovementTweenerAgent subobject of MovementTweenerAgent: only its vtable is touched here
struct MovementTweenerAgent_IMovementTweenerAgent {
    const void* const* vtable;
};

// MovementTweenerAgent: a MovementAgent (vtable at +0) implementing IMovementTweenerAgent (vtable at +0x18).  src: RTTI
struct MovementTweenerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementTweenerAgent_IMovementTweenerAgent iface;
};

// vtables of MovementTweenerAgent and of its IMovementTweenerAgent subobject (src: RTTI)
extern const void* const MovementTweenerAgent_vftable_MovementAgent[];
extern const void* const MovementTweenerAgent_vftable_IMovementTweenerAgent[];
// IMovementTweenerAgent subobject destructor
void IPipelineStageInterface_dtor(MovementTweenerAgent_IMovementTweenerAgent* iface);
// MovementAgent base destructor
void MovementAgent_dtor(MovementTweenerAgent* agent);

// src: RTTI: destructor of MovementTweenerAgent
void DestroyMovementTweenerAgent(MovementTweenerAgent* agent)
{
    agent->vtable = MovementTweenerAgent_vftable_MovementAgent;
    agent->iface.vtable = MovementTweenerAgent_vftable_IMovementTweenerAgent;
    IPipelineStageInterface_dtor(&agent->iface);
    MovementAgent_dtor(agent);
}
}   // namespace ns_MovementTweenerAgent_dtor

// @f4 0x1424f73b0  bspathfinding/MovementTweenerArbiter.cpp:49
namespace ns_MovementTweenerAgent_GetPipelineStageInterface {
extern "C" {
    extern const void* IMovementTweenerAgent_StageString;
}


extern "C" void* MovementTweenerAgent_GetPipelineStageInterface(MovementTweenerAgent* self, void* arStage)
{
    if (*(void**)arStage == IMovementTweenerAgent_StageString)
    {
        if (self != nullptr)
        {
            return (void*)((uint8_t*)self + 0x18);
        }
    }
    return nullptr;
}
}   // namespace ns_MovementTweenerAgent_GetPipelineStageInterface

// @f4 0x1424f73d0  bspathfinding/MovementTweenerArbiter.cpp:56
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementTweenerAgent_GetTweenerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}

// @f4 0x1424f73e0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_IMovementTweenerAgent {
// Fills `count` pointer slots starting at slot `start` of the array's storage with the value given (placement copies).
void BSTArray_ConstructItems_IMovementTweenerAgent(void*** storage, uint32_t aiStartIndex, uint32_t aiCount, void* const* aP0)
{
    void** slot = *storage + aiStartIndex;
    if (aiCount) {
        size_t left = aiCount;
        do {
            if (slot) {
                *slot = *aP0;
            }
            ++slot;
        } while (--left);
    }
}
}   // namespace ns_BSTArray_ConstructItems_IMovementTweenerAgent

// @f4 0x1424f7410  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_IMovementTweenerAgent(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1424f7460  bscore/bstarrayalg.h:220
namespace ns_Find_IMovementTweenerAgent_BSTArrayHeapAllocator_IMovementTweenerAgent {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(IMovementTweenerAgentPtrArray& arArray, IMovementTweenerAgent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<IMovementTweenerAgent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IMovementTweenerAgent_BSTArrayHeapAllocator_IMovementTweenerAgent

// @f4 0x1424f74b0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementTweenerArbiter {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementTweenerArbiter;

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
    bool BSTScatterTableBase_SetAtImpl_MovementArbiter(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementArbiter();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        BSTSingletonImplicit_QInstance_MovementArbiter()->creators.BSTScatterTableBase_SetAtImpl_MovementArbiter(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementTweenerArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementTweenerArbiter

// @f4 0x1424f7500  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementTweenerArbiter {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementTweenerArbiter;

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
    bool BSTScatterTableBase_SetAtImpl_MovementArbiter(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementArbiter();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    BSTSingletonImplicit_QInstance_MovementArbiter()->creators.BSTScatterTableBase_SetAtImpl_MovementArbiter(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementTweenerArbiter

// @f4 0x1424f7550  bspathfinding/MovementArbiter.h:157
namespace ns_AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementTweenerArbiter;
extern void* AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_vftable;

FactoryBase* BSTSingletonImplicit_QInstance_MovementArbiter(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementArbiter(void* subobject, void* manager, CreatorObject** owner);
void MovementArbiter_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementTweenerArbiter;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementArbiter(object);
    BSTScatterTableBase_SetAtImpl_MovementArbiter(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_vftable;
    MovementArbiter_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_ctor

// @f4 0x1424f75c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_ctor

// @f4 0x1424f7760  bscore/BSTArray.inl:155
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_dtor {
struct IMovementTweenerAgent;  // IMovementTweenerAgent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementTweenerAgentPtrArray::BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_dtor

// @f4 0x1424f7860
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerArbiter

// @f4 0x1424f78b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerArbiter

// @f4 0x1424f7900
namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementTweenerArbiter {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementTweenerArbiter(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementArbiterCreator_scalar_deleting_dtor_MovementTweenerArbiter

// @f4 0x1424f7950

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
//   BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementTweenerArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1424f79a0
namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_IMovementTweenerAgent {
struct IMovementTweenerAgent;
struct MovementTweenerAgentOutputData;

// src: RTTI (??_7?$IMovementAgentDataTracker@UIMovementTweenerAgent@@UMovementTweenerAgentOutputData@@@@6B@)
template <class A, class B>
struct IMovementAgentDataTracker {
    virtual void tick();
};

extern "C" {
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

typedef IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData> Tracker;

// src: RTTI, virtual function slot 0
Tracker* IMovementAgentDataTracker_scalar_deleting_dtor_IMovementTweenerAgent(Tracker* self, bool flag) {
    Tracker tmp;
    *(void**)self = *(void**)&tmp;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_IMovementAgentDataTracker_scalar_deleting_dtor_IMovementTweenerAgent

// @f4 0x1424f79f0
namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_IMovementTweenerAgent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementAgentDataTracker_vftable_IMovementTweenerAgent[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementAgentNullTracker_scalar_deleting_dtor_IMovementTweenerAgent(void** self, uint32_t flags) {
    *self = IMovementAgentDataTracker_vftable_IMovementTweenerAgent;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementAgentNullTracker_scalar_deleting_dtor_IMovementTweenerAgent

// @f4 0x1424f7a40
namespace ns_IMovementQueryTweener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryTweener, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryTweener
{
public:
	virtual ~IMovementQueryTweener() { IMovementInterface_dtor(this); }

	void* IMovementQueryTweener_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementQueryTweener::IMovementQueryTweener_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementQueryTweener::~IMovementQueryTweener();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementQueryTweener_scalar_deleting_dtor

// @f4 0x1424f7aa0
namespace ns_IMovementSetTweener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetTweener, vtable slot 0 is its scalar deleting destructor)
class IMovementSetTweener
{
public:
	virtual ~IMovementSetTweener() { IMovementInterface_dtor(this); }

	void* IMovementSetTweener_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementSetTweener::IMovementSetTweener_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementSetTweener::~IMovementSetTweener();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementSetTweener_scalar_deleting_dtor

// @f4 0x1424f7b00
namespace ns_MovementTweenerAgent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementTweenerAgent (src: RTTI)
struct MovementTweenerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementTweenerAgent;
};

// src: RTTI vtable ??_7MovementTweenerAgent@@6B@
extern const void* const MovementTweenerAgent_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementTweenerAgent@@6BIMovementTweenerAgent@@@
extern const void* const MovementTweenerAgent_vftable_IMovementTweenerAgent[];
void IPipelineStageInterface_dtor(void* object);
void MovementAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementTweenerAgent vtable)
MovementTweenerAgent* MovementTweenerAgent_ScalarDeletingDestructor(MovementTweenerAgent* object, uint32_t flags)
{
    object->vtable = MovementTweenerAgent_vftable_MovementAgent;
    object->vtableIMovementTweenerAgent = MovementTweenerAgent_vftable_IMovementTweenerAgent;
    IPipelineStageInterface_dtor(&object->vtableIMovementTweenerAgent);
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_MovementTweenerAgent_scalar_deleting_dtor

// @f4 0x1424f7b80
namespace ns_MovementTweenerArbiter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementTweenerArbiter_dtor(void*, int);

void* MovementTweenerArbiter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementTweenerArbiter_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementTweenerArbiter_scalar_deleting_dtor

// @f4 0x1424f7be0  bscore/BSTArray.inl:584
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_Add {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(IMovementTweenerAgent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t IMovementTweenerAgentPtrArray::Add(IMovementTweenerAgent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(IMovementTweenerAgent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<IMovementTweenerAgent**>(data)[index]) IMovementTweenerAgent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_Add

// @f4 0x1424f7c40  bscore/BSTArray.inl:731
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_AddUninitialized {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementTweenerAgentPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IMovementTweenerAgent*));
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1424f7c80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_Clear {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementTweenerAgentPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_Clear

// @f4 0x1424f7cb0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementTweenerArbiter_MovementArbiter_Create {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


class MovementTweenerArbiter;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementArbiter* MovementTweenerArbiter_ctor(void* memory);  // MovementTweenerArbiter's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerArbiter on the
// engine heap for this creator.
MovementArbiter* Create(BSTDerivedCreator<MovementTweenerArbiter, MovementArbiter>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return MovementTweenerArbiter_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementTweenerArbiter_MovementArbiter_Create

// @f4 0x1424f7d00  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementArbiter_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementArbiter_DESTRUCTOR_DECLARED
#define MovementArbiter_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_MovementTweenerArbiter_MovementArbiter_Destroy(void*, MovementArbiter* product)
{
    delete product;
}
#pragma pop_macro("MovementArbiter_DESTRUCTOR_DECLARED")

// @f4 0x1424f7d20  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1424f7d30  bscore/BSTArray.inl:1478
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_MoveItems {
struct IMovementTweenerAgent;  // IMovementTweenerAgent

// BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>
struct IMovementTweenerAgentPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void IMovementTweenerAgentPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(IMovementTweenerAgent*));
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_MoveItems

// @f4 0x1424f7da0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_IMovementTweenerAgent {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern int BSTSingletonImplicit_initBarrier_IMovementTweenerAgent;
extern uint32_t BSTSingletonImplicit_local_static_guard_IMovementTweenerAgent;
extern StaticObject BSTSingletonImplicit_instance_IMovementTweenerAgent;
extern char MovementAgentNullTracker_vftable_IMovementTweenerAgent;
extern void atexit_BSTSingletonImplicit_instance_IMovementTweenerAgent();

void atexit_atonexit(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* BSTSingletonImplicit_QInstance_IMovementTweenerAgent()
{
    int state = BeginInit(&BSTSingletonImplicit_initBarrier_IMovementTweenerAgent);
    if ((BSTSingletonImplicit_local_static_guard_IMovementTweenerAgent & 1) == 0) {
        BSTSingletonImplicit_local_static_guard_IMovementTweenerAgent |= 1;
        BSTSingletonImplicit_instance_IMovementTweenerAgent.vtable = &MovementAgentNullTracker_vftable_IMovementTweenerAgent;
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_IMovementTweenerAgent);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_IMovementTweenerAgent = 2;
    }
    return &BSTSingletonImplicit_instance_IMovementTweenerAgent;
}

}   // namespace ns_BSTSingletonImplicit_QInstance_IMovementTweenerAgent

// @f4 0x1424f7e50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_RemoveFast {
struct ArrayItem8 {
    uint8_t data[8];
};

class ArrayItem8Array {
public:
    void RemoveRangeUnordered(uint32_t index, uint32_t count);

    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

// src: reasoned name (BSTArray range erase that fills the hole with elements from the end)
void ArrayItem8Array::RemoveRangeUnordered(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t tail = base.size - aiIndex - aiHowMany;
    uint32_t moved = tail < aiHowMany ? tail : aiHowMany;
    base.MoveItems(allocator.data, aiIndex, base.size - moved, moved, sizeof(ArrayItem8));
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_IMovementTweenerAgent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1424f7eb0  bspathfinding/movementagentdatatracker.h:73
namespace ns_MovementAgentNullTracker_TrackAgentData_IMovementTweenerAgent {
struct IMovementTweenerAgent;
struct MovementTweenerAgentOutputData;
template <class Agent, class Data>
class MovementAgentNullTracker;

void MovementAgentNullTracker_TrackAgentData_IMovementTweenerAgent(MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>*)
{
}
}   // namespace ns_MovementAgentNullTracker_TrackAgentData_IMovementTweenerAgent

// @f4 0x142b3a060  bspathfinding/MovementTweenerArbiter.cpp:63
namespace ns_init_IMovementTweenerAgent_StageString {
class BSFixedString;

extern BSFixedString IMovementTweenerAgent_StageString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementTweenerAgent_StageString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementTweenerAgent_StageString()
{
    BSFixedString_ctor_char(&IMovementTweenerAgent_StageString, "Tweener Stage");
    atexit_atonexit(atexit_IMovementTweenerAgent_StageString);
}
}   // namespace ns_init_IMovementTweenerAgent_StageString

// @f4 0x142b3a090  bspathfinding/MovementTweenerArbiter.cpp:62
namespace ns_init_IMovementQueryTweener_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryTweener_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementQueryTweener_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryTweenerFixedString()
{
    BSFixedString_ctor_char(&IMovementQueryTweener_TypeString, "IMovementQueryTweener");
    atexit_atonexit(atexit_IMovementQueryTweener_TypeString);
}
}   // namespace ns_init_IMovementQueryTweener_TypeString

// @f4 0x142b3a0c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementTweenerArbiter {
extern float DEG_1_MovementTweenerArbiter;
extern float real_41700000;
extern float DEG_15_MovementTweenerArbiter;

void init_DEG_15_MovementTweenerArbiter()
{
	DEG_15_MovementTweenerArbiter = real_41700000 * DEG_1_MovementTweenerArbiter;
}
}   // namespace ns_init_DEG_15_MovementTweenerArbiter

// @f4 0x142b3a0e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementTweenerArbiter {
extern float DEG_TO_RAD_MovementTweenerArbiter;
extern float DEG_1_MovementTweenerArbiter;

void init_DEG_1_MovementTweenerArbiter()
{
    DEG_1_MovementTweenerArbiter = DEG_TO_RAD_MovementTweenerArbiter;
}
}   // namespace ns_init_DEG_1_MovementTweenerArbiter

// @f4 0x142b3a220  bspathfinding/MovementTweenerArbiter.cpp:71


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseTweenedAnimationsSC;   // INISetting "bUseTweenedAnimations:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseTweenedAnimationsSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTweenedAnimations:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseTweenedAnimations:Pathfinding" (the key of the setting at bUseTweenedAnimationsSC)
void InitINISetting_bUseTweenedAnimations_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseTweenedAnimationsSC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseTweenedAnimationsSC);
}

// @f4 0x142b3a280  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerArbiter {
extern float DEG_15_MovementTweenerArbiter;
extern float fMaxAngleToConsiderForwardC_MovementTweenerArbiter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerArbiter()
{
    fMaxAngleToConsiderForwardC_MovementTweenerArbiter = DEG_15_MovementTweenerArbiter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerArbiter

// @f4 0x142b3a2a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerArbiter {
extern float DEG_1_MovementTweenerArbiter;
extern float fSmallAngleS_MovementTweenerArbiter;

void init_Movement_Constants_fSmallAngleS_MovementTweenerArbiter()
{
    fSmallAngleS_MovementTweenerArbiter = DEG_1_MovementTweenerArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerArbiter

// @f4 0x142b3a2c0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerArbiter {
extern float DEG_1_MovementTweenerArbiter;
extern float fSmallAngleSpeedS_MovementTweenerArbiter;

void init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerArbiter()
{
    fSmallAngleSpeedS_MovementTweenerArbiter = DEG_1_MovementTweenerArbiter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerArbiter

// @f4 0x142c025b0
namespace ns_atexit_IMovementTweenerAgent_StageString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementTweenerAgent_StageString;
void BSFixedString_dtor(void *object);

void atexit_IMovementTweenerAgent_StageString() { BSFixedString_dtor(&IMovementTweenerAgent_StageString); }
}   // namespace ns_atexit_IMovementTweenerAgent_StageString

// @f4 0x142c025c0
namespace ns_atexit_IMovementQueryTweener_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryTweener_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryTweener_TypeString() { BSFixedString_dtor(&IMovementQueryTweener_TypeString); }
}   // namespace ns_atexit_IMovementQueryTweener_TypeString

// @f4 0x142c025d0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementArbiter_vftable;
extern void* autoRegisterMovementTweenerArbiter;

void atexit_autoRegisterMovementTweenerArbiter()
{
    autoRegisterMovementTweenerArbiter = &IBSTCreator_MovementArbiter_vftable;
}

// @f4 0x142c025e0
namespace ns_atexit_bUseTweenedAnimationsSC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseTweenedAnimationsSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseTweenedAnimations:Pathfinding" (the key of the setting at bUseTweenedAnimationsSC)
void DestroyINISetting_bUseTweenedAnimations_Pathfinding()
{
	bUseTweenedAnimationsSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseTweenedAnimationsSC));
	Setting_dtor(&bUseTweenedAnimationsSC);
}
}   // namespace ns_atexit_bUseTweenedAnimationsSC

// @f4 0x142c02620
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IMovementAgentDataTracker_vftable_IMovementTweenerAgent;
extern void* BSTSingletonImplicit_instance_IMovementTweenerAgent;

void atexit_BSTSingletonImplicit_instance_IMovementTweenerAgent()
{
    BSTSingletonImplicit_instance_IMovementTweenerAgent = &IMovementAgentDataTracker_vftable_IMovementTweenerAgent;
}

// @f4 0x142c02630
namespace ns_atexit_MovementTweenerArbiter_QClassArbiterType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementTweenerArbiter;
void BSFixedString_dtor(void *object);

void atexit_MovementTweenerArbiter_QClassArbiterType_typeString() { BSFixedString_dtor(&typeString_MovementTweenerArbiter); }
}   // namespace ns_atexit_MovementTweenerArbiter_QClassArbiterType_typeString
