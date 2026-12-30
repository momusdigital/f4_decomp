// Functions of game/interface/hud/HUDDirectionalHitIndicatorDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "Actor.h"

// @f4 0x140a27820  game/interface/hud/HUDDirectionalHitIndicatorDataModel.cpp:87
// addr: 0x140a27820
// src: reasoned name (PC_PDB_2019 0x140a27820, hit indicator lambda)



struct HitIndicatorData
{
    uint64_t uiTimestamp;
    float fAngle;
    float fAlpha;
};

struct ActorPtr
{
    Actor* pActor;
};

struct HitIndicatorLambda
{
    const NiPoint3* pPlayerPos;
    const float* pPlayerHeading;
};

const NiPoint3& Actor_GetLocationOnActor(const Actor* actor);

extern uint64_t appTimer_uiLastTime;
extern unsigned int uDirectionalHitIndicatorLifespan_uValue_str;
extern const float real_3f000000;
extern const float real_42c80000;
extern const float real_3f800000;
extern const float real_40800000;

void HUDDirectionalHitIndicatorDataModel_lambda_932a4241_operator_call(HitIndicatorLambda* self, HitIndicatorData* arHit, ActorPtr* arspActor)
{
    float ratio = (float)(appTimer_uiLastTime - arHit->uiTimestamp) / (float)uDirectionalHitIndicatorLifespan_uValue_str;
    float alpha;
    if (!(ratio >= real_3f000000)) {
        alpha = real_42c80000;
    } else {
        float t = ratio - real_3f000000;
        alpha = (real_3f800000 - t * t * real_40800000) * real_42c80000;
    }
    arHit->fAlpha = alpha;

    const NiPoint3* origin = self->pPlayerPos;
    const NiPoint3& loc = Actor_GetLocationOnActor(arspActor->pActor);
    float dx = loc.x - origin->x;
    float dy = loc.y - origin->y;
    float dz = loc.z - origin->z;
    float lenSq = dx * dx + dy * dy + dz * dz;
    float angle = lenSq == 0.0f ? 0.0f : -atan2f(dy, dx) - *self->pPlayerHeading;
    arHit->fAngle = angle;
}

// @f4 0x140a27b70  bscore/bstarrayalg.inl:495
struct WeightedEntry {
    void* item;
    float lower, upper;
    unsigned type;
    unsigned char flags;

    bool operator==(const WeightedEntry& other) const {
        return item == other.item && lower == other.lower && upper == other.upper &&
               type == other.type && flags == other.flags;
    }
};

struct WeightedEntries {
    WeightedEntry* entries;
    unsigned capacity;
    unsigned allocatorState;
    unsigned count;
};

bool CompareArrays_HUDDirectionalHitIndicatorData(const WeightedEntries& arArray, const WeightedEntries& arOtherArray) {
    bool equal = false;
    if (arOtherArray.count == arArray.count) {
        equal = true;
        for (unsigned i = 0; i < arArray.count && equal; ++i)
            equal = arArray.entries[i] == arOtherArray.entries[i];
    }
    return equal;
}
