// src: PC_PDB_2019 0x141d58d00
#include <f4_common.h>

namespace DirectX {

extern "C" {
    extern const float DirectX_OptimizeAlpha_0_pC6[6];
    extern const float DirectX_OptimizeAlpha_0_pD6[6];
    extern const float DirectX_OptimizeAlpha_0_pC8[8];
    extern const float DirectX_OptimizeAlpha_0_pD8[8];
}

// src: PC_PDB_2019 0x141d58d00
template <bool bRange>
void OptimizeAlpha(float* pX, float* pY, const float* pPoints, size_t cSteps) {
    const float* pC = (6 == cSteps) ? DirectX_OptimizeAlpha_0_pC6 : DirectX_OptimizeAlpha_0_pC8;
    const float* pD = (6 == cSteps) ? DirectX_OptimizeAlpha_0_pD6 : DirectX_OptimizeAlpha_0_pD8;

    const float MAX_VALUE = 1.0f;
    const float MIN_VALUE = bRange ? -1.0f : 0.0f;

    float fX = MAX_VALUE;
    float fY = MIN_VALUE;

    if (8 == cSteps) {
        for (size_t iPoint = 0; iPoint < 16; ++iPoint) {
            if (pPoints[iPoint] < fX) {
                fX = pPoints[iPoint];
            }
            if (pPoints[iPoint] > fY) {
                fY = pPoints[iPoint];
            }
        }
    } else {
        for (size_t iPoint = 0; iPoint < 16; ++iPoint) {
            if (pPoints[iPoint] < fX && pPoints[iPoint] > MIN_VALUE) {
                fX = pPoints[iPoint];
            }
            if (pPoints[iPoint] > fY && pPoints[iPoint] < MAX_VALUE) {
                fY = pPoints[iPoint];
            }
        }

        if (fX == fY) {
            fY = MAX_VALUE;
        }
    }

    const float fSteps = static_cast<float>(cSteps - 1);

    for (size_t iIteration = 0; iIteration < 8; ++iIteration) {
        if ((fY - fX) < (1.0f / 256.0f)) {
            break;
        }

        float fScale = fSteps / (fY - fX);

        float pSteps[8];
        for (size_t iStep = 0; iStep < cSteps; ++iStep) {
            pSteps[iStep] = pC[iStep] * fX + pD[iStep] * fY;
        }

        if (6 == cSteps) {
            pSteps[6] = MIN_VALUE;
            pSteps[7] = MAX_VALUE;
        }

        float dX = 0.0f;
        float dY = 0.0f;
        float d2X = 0.0f;
        float d2Y = 0.0f;

        for (size_t iPoint = 0; iPoint < 16; ++iPoint) {
            float fDot = (pPoints[iPoint] - fX) * fScale;

            size_t iStep;
            if (fDot <= 0.0f) {
                iStep = ((6 == cSteps) && (pPoints[iPoint] <= (fX + MIN_VALUE) * 0.5f)) ? 6 : 0;
            } else if (fDot >= fSteps) {
                iStep = ((6 == cSteps) && (pPoints[iPoint] >= (fY + MAX_VALUE) * 0.5f)) ? 7 : (cSteps - 1);
            } else {
                iStep = static_cast<int>(fDot + 0.5f);
            }

            if (iStep < cSteps) {
                float fDiff = pSteps[iStep] - pPoints[iPoint];

                dX += pC[iStep] * fDiff;
                d2X += pC[iStep] * pC[iStep];

                dY += pD[iStep] * fDiff;
                d2Y += pD[iStep] * pD[iStep];
            }
        }

        if (d2X > 0.0f) {
            fX -= dX / d2X;
        }

        if (d2Y > 0.0f) {
            fY -= dY / d2Y;
        }

        if (fX > fY) {
            float f = fX;
            fX = fY;
            fY = f;
        }

        if ((dX * dX < (1.0f / 64.0f)) && (dY * dY < (1.0f / 64.0f))) {
            break;
        }
    }

    *pX = (fX < MIN_VALUE) ? MIN_VALUE : ((fX > MAX_VALUE) ? MAX_VALUE : fX);
    *pY = (fY < MIN_VALUE) ? MIN_VALUE : ((fY > MAX_VALUE) ? MAX_VALUE : fY);
}

template void OptimizeAlpha<false>(float* pX, float* pY, const float* pPoints, size_t cSteps);

} // namespace DirectX
