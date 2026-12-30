// Functions of Havok/physics/constraint/data/fixed/hkpFixedConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14192b750  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:36
namespace ns_hkpFixedConstraintData_setMaximumLinearImpulse {
// addr: 0x14192b750
// src: reasoned
// hkpFixedConstraintData::setMaximumLinearImpulse

extern "C" float real_7f7fffee;

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();

private:
    unsigned char m_state[0x18];    // 0x08, state of the base constraint data
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
    struct Atoms
    {
        unsigned char m_state[0x94];        // 0x00
        float m_maximumLinearImpulse;       // 0x94
        unsigned char m_gap[0x0D];          // 0x98
        bool m_limitValid;                  // 0xA5
    };

    virtual void reservedSlot();
    virtual void setMaximumLinearImpulse(float maxLinearImpulse);

    Atoms m_atoms;                // 0x20
};

void hkpFixedConstraintData_setMaximumLinearImpulse(hkpFixedConstraintData* self, float maxLinearImpulse)
{
    self->m_atoms.m_maximumLinearImpulse = maxLinearImpulse;
    self->m_atoms.m_limitValid = 3.40282e38f > maxLinearImpulse;
}
}   // namespace ns_hkpFixedConstraintData_setMaximumLinearImpulse

// @f4 0x14192b870  Havok/physics/constraint/data/fixed/hkpFixedConstraintData.cpp:76
namespace ns_hkpFixedConstraintData_getRuntimeInfo {
extern float real_7f7fffee;

struct hkpFixedConstraintData
{
    uint8_t unk00[0xc8];
    float m_atoms_m_ballSocket_m_breachImpulse;
};

struct RuntimeInfo
{
    uint32_t m_sizeOfExternalRuntime;
    uint32_t m_numSolverResults;
};

void hkpFixedConstraintData_getRuntimeInfo(const hkpFixedConstraintData* object, bool wantRuntime, RuntimeInfo* infoOut)
{
    if (!wantRuntime && real_7f7fffee == object->m_atoms_m_ballSocket_m_breachImpulse)
    {
        infoOut->m_sizeOfExternalRuntime = 0;
        infoOut->m_numSolverResults = 0;
        return;
    }

    infoOut->m_numSolverResults = 6;
    infoOut->m_sizeOfExternalRuntime = 0x30;
}
}   // namespace ns_hkpFixedConstraintData_getRuntimeInfo
