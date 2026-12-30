// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3A.h"
#include "enums/BSContainer.h"

// @f4 0x1410315b0  game/ai/combat/CombatGroup.cpp:550
// src: PC_PDB_2019 0x1410315b0
// <lambda_670f92901049c0ce28db5d4e4e716452>::operator()
// Game/AI/Combat/CombatGroup.cpp


class Actor {
public:
    bool HasLookAtTarget() const;
    float GetAimHeading() const;
    char m_pad00[0xd0];
    NiPoint3A m_aimPoint;   // +0xd0
};

class CombatUtilities {
public:
    static NiPoint3& CalculateHeadingVector(float heading, NiPoint3& out);
};

template <class T, class Alloc> class BSTArray {
public:
    template <class U> unsigned int Add(U item);
};

extern "C" { extern float fCombatClusterHeadingLookAtTargetWeight_uValue_str; extern float real_3f800000; }

struct Ctx {
    NiPoint3* m_accum;     // +0x00
    NiPoint3* m_hevec;     // +0x08
    void*     m_arr;       // +0x10
    float*    m_floatOut;  // +0x18
};

int lambda(Ctx* ctx, const Actor* arMember) {
    float scale = arMember->HasLookAtTarget() ? fCombatClusterHeadingLookAtTargetWeight_uValue_str : real_3f800000;
    float heading = arMember->GetAimHeading();
    NiPoint3& hp = CombatUtilities::CalculateHeadingVector(heading, *ctx->m_hevec);
    NiPoint3 scaled;
    scaled.x = scale * hp.x;
    scaled.y = scale * hp.y;
    scaled.z = scale * hp.z;
    NiPoint3* acc = ctx->m_accum;
    acc->x += scaled.x; acc->y += scaled.y; acc->z += scaled.z;
    __m128 aimv = _mm_load_ps((const float*)&arMember->m_aimPoint);
    ((BSTArray<NiPoint3, BSScrapArrayAllocator>*)ctx->m_arr)->Add(*(NiPoint3A*)&aimv);
    *ctx->m_floatOut += scale;
    return BSContainer::Continue;
}
