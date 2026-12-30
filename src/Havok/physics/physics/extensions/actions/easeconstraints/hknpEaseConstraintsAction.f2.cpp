// Functions of Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141884740  Havok/physics/physics/extensions/actions/easeconstraints/hknpEaseConstraintsAction.cpp:180
class hkContext;

// Havok array header: data, size, capacity and flags.
struct hkArrayHeader {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hknpEaseConstraintsAction_restoreLimits(hkContext* context, hkArrayHeader* first, hkArrayHeader* second);

class hknpBodyId;
struct hknpEaseConstraintsAction {
    void* unk00;
    void* unk08;
    void* m_userData;
    hknpBodyId* m_bodyIds_m_data;
    void* unk20;
    float m_duration;       // +0x28
    uint32_t m_timePassed;
    hkArrayHeader m_constraintIds;   // +0x30
    hkArrayHeader m_originalLimits;  // +0x40

    void hknpEaseConstraintsAction_restoreConstraints(hkContext* context, float newTime);
};

// Sets the time and clears the counter; at time zero both arrays are handed to the context.
void hknpEaseConstraintsAction::hknpEaseConstraintsAction_restoreConstraints(hkContext* world, float duration) {
    m_duration = duration;
    m_timePassed = 0;
    if (duration == 0.0f)
        hknpEaseConstraintsAction_restoreLimits(world, &m_constraintIds, &m_originalLimits);
}
