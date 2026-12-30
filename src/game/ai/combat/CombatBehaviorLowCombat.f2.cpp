// Functions of game/ai/combat/CombatBehaviorLowCombat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "shared/OpLessThan.h"
#include "shared/OpNot.h"
#include "shared/CombatState.h"
#include "types/OpAnd.h"

// @f4 0x14115cc40  game/ai/combat/CombatBehaviorExpression.h:37
namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorFunc2 {
typedef float (*Callback2R)(uint64_t, uint64_t);
extern uint64_t CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(uint64_t);
extern uint64_t CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(uint64_t);

unsigned int CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorFunc2(uint64_t *self)
{
  uint64_t actor;
  uint64_t actor2;
  float value3;

  actor = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor((uint64_t)((int64_t)self + 9));
  actor2 = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor((uint64_t)(self + 1));
  value3 = ((Callback2R)(*self))((uint64_t)(actor2), (uint64_t)(actor));
  return value3 < *(float *)(self + 2);
}
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorFunc2

// @f4 0x14115cc80  game/ai/combat/CombatBehaviorExpression.h:37
namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorUnaryExpression {
// src: PC_PDB_2019 0x14115cc80


CombatState* CombatBehaviorController_GetCurrentCombatState();

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    public:
        uint8_t ucUnused;
        operator Actor*() const;
    };

    class CombatBehaviorTarget
    {
    public:
        uint8_t ucUnused;
        operator Actor*() const;
    };
}

struct OpNot
{
    template <class T>
    static T Apply(T aValue)
    {
        return !aValue;
    }
};

struct OpLessThan
{
    template <class L, class R>
    static bool Apply(const L& arLeft, const R& arRight)
    {
        return arLeft < arRight;
    }
};

struct OpAnd
{
    template <class L, class R>
    static bool Apply(const L& arLeft, const R& arRight)
    {
        return static_cast<bool>(arLeft) && static_cast<bool>(arRight);
    }
};

template <class Owner, class Func>
class CombatBehaviorMemberFunc
{
    public:
    Func pFunc;

    template <class T>
    operator T() const
    {
        return (CombatBehaviorController_GetCurrentCombatState()->*pFunc)();
    }
};

template <class Func, class Arg1, class Arg2>
class CombatBehaviorFunc2
{
    public:
    Func pFunc;
    Arg1 kArg1;
    Arg2 kArg2;

    template <class T>
    operator T() const
    {
        return pFunc((static_cast<Actor*>(kArg1)), (static_cast<Actor*>(kArg2)));
    }
};

template <class Expr, class Op>
class CombatBehaviorUnaryExpression
{
    public:
    Expr kExpr;

    template <class T>
    operator T() const
    {
        return Op::Apply<T>(static_cast<T>(kExpr));
    }
};

template <class Left, class Right, class Op>
class CombatBehaviorBinaryExpression
{
    public:
    Left kLeft;
    Right kRight;

    template <class T>
    operator T() const
    {
        return static_cast<T>(Op::Apply(kLeft, kRight));
    }
};

template <class Expr>
class CombatBehaviorExpression
{
    public:
    Expr kExpr;

    template <class T>
    operator T() const
    {
        return static_cast<T>(kExpr);
    }
};

template <class Left, class Op>
class CombatBehaviorBinaryExpression<Left, float, Op>
{
    public:
    Left kLeft;
    float fRight;

    template <class T>
    operator T() const
    {
        return static_cast<T>(Op::Apply(static_cast<float>(kLeft), fRight));
    }
};

typedef CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot> NotInState;
typedef CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorFunc2<float (*)(const TESObjectREFR*, const TESObjectREFR*),
    CombatBehaviorTree::CombatBehaviorAttacker, CombatBehaviorTree::CombatBehaviorTarget>, float, OpLessThan> > DistanceBelow;

class LowDistanceOutOfStateCheck : public CombatBehaviorBinaryExpression<NotInState, DistanceBelow, OpAnd>
{
public:
    unsigned int CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorUnaryExpression() const;
};

unsigned int LowDistanceOutOfStateCheck::CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorUnaryExpression() const
{
    return *this;
}
}   // namespace ns_CombatBehaviorBinaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorUnaryExpression

// @f4 0x14115cd20  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpAnd {

namespace CombatBehaviorTree
{
    class CombatBehaviorAttacker
    {
    public:
        operator Actor*() const;
        char pad;
    };

    class CombatBehaviorTarget
    {
    public:
        operator Actor*() const;
        char pad;
    };
}

CombatState* CombatBehaviorController_GetCurrentCombatState();


typedef bool (CombatState::*CombatStateTest)() const;
typedef float (*ReferenceDistanceFunc)(const TESObjectREFR*, const TESObjectREFR*);

struct LowCombatExpression
{
    CombatStateTest pStateTest;                         // 0x00
    ReferenceDistanceFunc pFunc;                        // 0x08
    CombatBehaviorTree::CombatBehaviorAttacker Attacker; // 0x10
    CombatBehaviorTree::CombatBehaviorTarget Target;     // 0x11
    char pad12[6];
    float fValue;                                       // 0x18

    bool EvaluateNot() const { return !(CombatBehaviorController_GetCurrentCombatState()->*pStateTest)(); }
    float EvaluateFunc() const { return pFunc(Attacker, Target); }
    bool EvaluateLess() const { return EvaluateFunc() < fValue; }
    bool Evaluate() const { return EvaluateNot() && EvaluateLess(); }

    unsigned int CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpAnd() const;
};

// src: PC_PDB_2019 0x14115cd20 (CombatBehaviorExpression<...OpAnd>::operator unsigned int)
unsigned int LowCombatExpression::CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpAnd() const
{
    return Evaluate();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_OpAnd

// @f4 0x14115d5e0  game/ai/combat/CombatBehaviorExpression.h:24
namespace ns_OpLessThan_Apply_uint {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* self);

struct Cls {
    void* vtable;
    uint8_t unk08[8];
};

extern "C" bool OpLessThan_Apply(Cls* arValue1, float* arValue2)
{
    void* a = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(reinterpret_cast<uint8_t*>(arValue1) + 9);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&arValue1->unk08[0]);
    float result = reinterpret_cast<float (*)(void*, void*)>(arValue1->vtable)(b, a);
    return result < *arValue2;
}
}   // namespace ns_OpLessThan_Apply_uint

// @f4 0x14115d630  game/ai/combat/CombatBehaviorExpression.h:26
namespace ns_OpAnd_Apply {
struct Item
{
    float (*score)(void* a, void* b);   // 0x00
    char data[0x8];                     // 0x08
    float threshold;                    // 0x10
};

struct Filter
{
    bool (*reject)(void* value);        // 0x00
    bool OpAnd_Apply(Item* item);
};

void* CombatBehaviorController_GetCurrentCombatState(Filter* self);
void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* p);
void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* p);

bool Filter::OpAnd_Apply(Item* arValue2)
{
    if (!reject(CombatBehaviorController_GetCurrentCombatState(this)))
    {
        void* b = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(&arValue2->data[1]);
        void* a = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&arValue2->data[0]);
        if (arValue2->score(a, b) < arValue2->threshold)
            return true;
    }
    return false;
}
}   // namespace ns_OpAnd_Apply
