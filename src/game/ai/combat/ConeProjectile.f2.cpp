// Functions of game/ai/combat/ConeProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140fa7c00  game/ai/combat/ConeProjectile.cpp:453
// ConeProjectile::ProcessImpacts  // src: PDB 1.10.155

struct Projectile
{
    virtual bool ProcessImpacts();

    float GetSpeed() const;

    uint8_t m_pad000[0x118];
    uint32_t m_targetCount;
    uint8_t m_pad124[0xFC];
    float m_startRadius;
    char m_pad224[0x08];
    float m_speedThreshold;
    uint8_t m_pad230[0x24];
    float m_impactDistance;
    uint8_t m_pad258[0x08];
    union
    {
        uint64_t m_flags;
        uint8_t m_flagsLow;
    };
};

struct ConeProjectile : Projectile
{
    bool ProcessImpacts() throw();
};

extern float real_3d086595;

bool ConeProjectile::ProcessImpacts()
{
    if (((uint8_t)(m_flags >> 22) & 1) || !m_targetCount)
        return false;
    if (m_flagsLow & 1)
    {
        float radius = m_startRadius;
        float delta = GetSpeed() * real_3d086595;
        if (m_speedThreshold > 0.0f)
        {
            radius -= fabsf(delta);
            if (radius >= m_impactDistance)
                return false;
        }
    }
    return Projectile::ProcessImpacts();
}
