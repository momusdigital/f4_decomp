// Functions of Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/hkbModifier.h"
#include "types/hkbNodeInfo.h"

// @f4 0x141ecf050  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifier.cpp:112
namespace ns_hkbDelayedModifier_isChildActive {
// Stand-in layouts for the Havok behaviour classes this function reads.
// hkbDelayedModifier is 112 bytes with hkbModifierWrapper as its base at 0; the
// 88-byte hkbModifier region is declared as address-named stand-in fields.
typedef float hkFloat32;
typedef unsigned char hkBool;

class hkbVariableBindingSet;

class hkbModifierWrapper : public hkbModifier
{
public:
    hkbModifier* m_Child;
};

class hkbDelayedModifier : public hkbModifierWrapper
{
public:
    hkFloat32 m_delaySeconds;
    hkFloat32 m_durationSeconds;
    hkFloat32 m_secondsElapsed;
    hkBool m_isActive;

protected:
    bool isChildActive() const;
};

// src: PC_PDB_2019 0x141ecf050
bool hkbDelayedModifier::isChildActive() const
{
    return m_Child != 0 && m_secondsElapsed >= m_delaySeconds &&
           (m_durationSeconds == 0.0f ||
            m_secondsElapsed - m_delaySeconds <= m_durationSeconds);
}
}   // namespace ns_hkbDelayedModifier_isChildActive
