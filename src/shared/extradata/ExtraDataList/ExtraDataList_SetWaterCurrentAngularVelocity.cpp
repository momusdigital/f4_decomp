#include "f4_common.h"
#include <xmmintrin.h>

// src: PC_PDB_2019 0x140099fa0
// ExtraDataList::SetWaterCurrentAngularVelocity

struct NiPoint3
{
    bool operator==(const NiPoint3& pt) const { return (x == pt.x && y == pt.y && z == pt.z); }
    bool operator!=(const NiPoint3& pt) const { return !(*this == pt); }
    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;      // NiPoint3::ZERO

class ExtraDataList;

namespace BSCurrent
{
    class Action
    {
    public:
        enum TYPE { TYPE_0 };
        uint8_t pad00[0x10];
        __m128 velocity;            // 0x10
    };

    class ActionArray
    {
    public:
        Action* GetFirstActionOfType(Action::TYPE type, Action* after) const throw();
        Action* Add(const __m128& a, const __m128& b) throw();
    };

    class Velocities
    {
        friend class ::ExtraDataList;
    protected:
        static void SetVel(const __m128& in, __m128& out) throw();
    };
}

class ExtraDataList
{
public:
    BSCurrent::ActionArray* GetWaterCurrentActionArray(bool create, uint32_t flags) throw();
    void SetWaterCurrentAngularVelocity(const NiPoint3& arVelocity);
};

void ExtraDataList::SetWaterCurrentAngularVelocity(const NiPoint3& arVelocity)
{
    BSCurrent::ActionArray* actions = GetWaterCurrentActionArray(NiPoint3_ZERO != arVelocity, 0x400);
    if (actions)
    {
        BSCurrent::Action* action = actions->GetFirstActionOfType(BSCurrent::Action::TYPE_0, 0);
        __m128 vang;
        vang.m128_f32[0] = arVelocity.x;
        vang.m128_f32[1] = arVelocity.y;
        vang.m128_f32[2] = arVelocity.z;
        vang.m128_f32[3] = 0.0f;
        if (!action)
        {
            __m128 vlin = _mm_setzero_ps();
            actions->Add(vlin, vang);
        }
        else
        {
            BSCurrent::Velocities::SetVel(vang, action->velocity);
        }
    }
}
