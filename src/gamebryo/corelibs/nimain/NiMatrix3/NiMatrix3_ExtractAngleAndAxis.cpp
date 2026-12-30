#include <xmmintrin.h>
#include "NiMatrix3.h"
#include <math.h>

// src: PC_PDB_2019 0x141b90350
void NiMatrix3::ExtractAngleAndAxis(float& fAngle, float& fX, float& fY, float& fZ) const
{
    float fCos = 0.5f * (m_pEntry[0].v.x + m_pEntry[1].v.y + m_pEntry[2].v.z - 1.0f);
    fAngle = (fCos > -1.0f) ? ((fCos < 1.0f) ? acosf(fCos) : 0.0f) : 3.1415927f;
    fX = m_pEntry[2].v.y - m_pEntry[1].v.z;
    fY = m_pEntry[0].v.z - m_pEntry[2].v.x;
    fZ = m_pEntry[1].v.x - m_pEntry[0].v.y;
    float fLength = sqrtf(fX * fX + fY * fY + fZ * fZ);
    const float fEpsilon = 1e-06f;
    if (fLength > fEpsilon)
    {
        float fInvLength = 1.0f / fLength;
        fX *= fInvLength;
        fY *= fInvLength;
        fZ *= fInvLength;
    }
    else if (fAngle > 1.0f)
    {
        fX = sqrtf(0.5f * (m_pEntry[0].v.x + 1.0f));
        fY = sqrtf(0.5f * (m_pEntry[1].v.y + 1.0f));
        fZ = sqrtf(0.5f * (m_pEntry[2].v.z + 1.0f));
        // Q14: Preserve accumulation order in the three axis tests.
        float tx = fY * m_pEntry[1].v.x;
        tx += fX * m_pEntry[0].v.x;
        tx += fZ * m_pEntry[2].v.x;
        tx -= fX;
        float ty = fY * m_pEntry[1].v.y;
        ty += fX * m_pEntry[0].v.y;
        ty += fZ * m_pEntry[2].v.y;
        ty -= fY;
        float tz = fY * m_pEntry[1].v.z;
        tz += fX * m_pEntry[0].v.z;
        tz += fZ * m_pEntry[2].v.z;
        tz -= fZ;
        if (tx * tx + ty * ty + tz * tz < fEpsilon)
            return;
        fY = -fY;
        tx = fY * m_pEntry[0].v.y;
        tx += fX * m_pEntry[0].v.x;
        tx += fZ * m_pEntry[0].v.z;
        tx -= fX;
        ty = fY * m_pEntry[1].v.y;
        ty += fX * m_pEntry[1].v.x;
        ty += fZ * m_pEntry[1].v.z;
        ty -= fY;
        tz = fX * m_pEntry[2].v.x;
        tz += fY * m_pEntry[2].v.y;
        tz += fZ * m_pEntry[2].v.z;
        tz -= fZ;
        if (tx * tx + ty * ty + tz * tz < fEpsilon)
            return;
        // Q14: The scalar SSE temporary keeps the sign mask shared across all three flips.
        float component;
        _mm_store_ss(&component, _mm_set_ss(fZ));
        fZ = -_mm_load_ss(&component).m128_f32[0];
        tx = fY * m_pEntry[1].v.x;
        tx += fX * m_pEntry[0].v.x;
        tx += fZ * m_pEntry[2].v.x;
        tx -= fX;
        ty = fX * m_pEntry[0].v.y + fY * m_pEntry[1].v.y + fZ * m_pEntry[2].v.y - fY;
        tz = fX * m_pEntry[0].v.z + fY * m_pEntry[1].v.z + fZ * m_pEntry[2].v.z - fZ;
        if (tx * tx + ty * ty + tz * tz < fEpsilon)
            return;
        fY = -fY;
    }
    else
    {
        fX = 1.0f;
        fY = 0.0f;
        fZ = 0.0f;
    }
}
