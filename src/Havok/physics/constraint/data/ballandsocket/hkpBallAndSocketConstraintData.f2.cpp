// Functions of Havok/physics/constraint/data/ballandsocket/hkpBallAndSocketConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14192d500  Havok/physics/constraint/data/ballandsocket/hkpBallAndSocketConstraintData.cpp:45
// src: PC_PDB_2019 0x14192d500

class hkpBallAndSocketConstraintData
{
public:
    virtual void setMaximumLinearImpulse(float maxLinearImpulse);

private:
    // The constraint's data block is not described by the shared headers; the
    // impulse limit and the flag saying whether it is a real limit sit here.
    unsigned char m_data[0x4c];
    float m_maxLinearImpulse;
    unsigned char m_state[0xd];
    bool m_maxLinearImpulseSet;
};

void hkpBallAndSocketConstraintData::setMaximumLinearImpulse(float maxLinearImpulse)
{
    m_maxLinearImpulse = maxLinearImpulse;
    m_maxLinearImpulseSet = maxLinearImpulse < 3.40282e38f;
}

// @f4 0x14192d5f0  Havok/physics/constraint/data/ballandsocket/hkpBallAndSocketConstraintData.cpp:77
extern float real_7f7fffee;

struct ConstraintData {
    unsigned char pad00[0x68];  // +0x00 .. +0x67
    float m_sentinel;           // +0x68
};

struct RuntimeInfo {
    unsigned int size;     // +0x00
    unsigned int padding;  // +0x04
};

// src: PC_PDB_2019 0x14192d5f0
void hkpBallAndSocketConstraintData_getRuntimeInfo(const ConstraintData* self, bool wantRuntime, RuntimeInfo* infoOut)
{
    if (wantRuntime || real_7f7fffee != self->m_sentinel) {
        infoOut->padding = 3;
        infoOut->size = 0x18;
    } else {
        infoOut->size = 0;
        infoOut->padding = 0;
    }
}
