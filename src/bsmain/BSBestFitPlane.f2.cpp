// Functions of bsmain/BSBestFitPlane in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141cd4150  bsmain/BSBestFitPlane.cpp:120
struct Eigen {
    float vectors[3][3];
    float diagonal[3];
    float subdiagonal[3];
    bool QLAlgorithm();
};

bool Eigen::QLAlgorithm()
{
    for (int root = 0; root < 3; ++root) {
        int iteration;
        for (iteration = 0; iteration < 32; ++iteration) {
            int split;
            for (split = root; split <= 1; ++split) {
                float scale = fabsf(diagonal[split]) + fabsf(diagonal[split + 1]);
                if (fabsf(subdiagonal[split]) + scale == scale)
                    break;
            }
            if (split == root)
                break;

            float shift = (diagonal[root + 1] - diagonal[root]) /
                          (2.0f * subdiagonal[root]);
            float radius = sqrtf(shift * shift + 1.0f);
            if (shift < 0.0f)
                shift = diagonal[split] - diagonal[root] +
                        subdiagonal[root] / (shift - radius);
            else
                shift = diagonal[split] - diagonal[root] +
                        subdiagonal[root] / (shift + radius);

            float sine = 1.0f, cosine = 1.0f, correction = 0.0f;
            for (int col = split - 1; col >= root; --col) {
                float rotated = sine * subdiagonal[col];
                float projected = cosine * subdiagonal[col];
                if (fabsf(rotated) >= fabsf(shift)) {
                    cosine = shift / rotated;
                    radius = sqrtf(cosine * cosine + 1.0f);
                    subdiagonal[col + 1] = rotated * radius;
                    sine = 1.0f / radius;
                    cosine *= sine;
                } else {
                    sine = rotated / shift;
                    radius = sqrtf(sine * sine + 1.0f);
                    subdiagonal[col + 1] = shift * radius;
                    cosine = 1.0f / radius;
                    sine *= cosine;
                }
                shift = diagonal[col + 1] - correction;
                radius = (diagonal[col] - shift) * sine + 2.0f * projected * cosine;
                correction = sine * radius;
                diagonal[col + 1] = shift + correction;
                shift = cosine * radius - projected;
                for (int row = 0; row < 3; ++row) {
                    float next = vectors[row][col + 1];
                    vectors[row][col + 1] = sine * vectors[row][col] + cosine * next;
                    vectors[row][col] = cosine * vectors[row][col] - sine * next;
                }
            }
            diagonal[root] -= correction;
            subdiagonal[root] = shift;
            subdiagonal[split] = 0.0f;
        }
        if (iteration == 32)
            return false;
    }
    return true;
}

// @f4 0x141cd4530  bsmain/BSBestFitPlane.cpp:68
namespace SinglePrecision {

typedef struct  // src: PDB 1.10.155
{
    float mElement[3][3];
    float m_afDiag[3];
    float m_afSubd[3];
    bool m_bIsRotation;

    void Tridiagonal();  // src: PC_PDB_2019 0x141cd4530
} Eigen;

void Eigen::Tridiagonal()
{
    float fM00 = mElement[0][0];
    float fM01 = mElement[0][1];
    float fM02 = mElement[0][2];
    float fM12 = mElement[1][2];
    float fM22 = mElement[2][2];
    float fM11 = mElement[1][1];

    m_afDiag[0] = fM00;
    m_afSubd[2] = (float)0.0;

    if (fM02 != (float)0.0)
    {
        float fLength = sqrtf(fM01 * fM01 + fM02 * fM02);
        float fInvLength = (float)1.0 / fLength;
        fM01 *= fInvLength;
        fM02 *= fInvLength;
        float fQ = (float)2.0 * fM01 * fM12 + fM02 * (fM22 - fM11);

        m_afDiag[1] = fM11 + fM02 * fQ;
        m_afDiag[2] = fM22 - fM02 * fQ;
        m_afSubd[0] = fLength;
        m_afSubd[1] = fM12 - fM01 * fQ;

        mElement[1][1] = fM01;
        mElement[1][2] = fM02;
        mElement[2][0] = (float)0.0;
        m_bIsRotation = false;
        mElement[2][1] = fM02;
        mElement[2][2] = -fM01;
    }
    else
    {
        m_afDiag[1] = fM11;
        m_afDiag[2] = fM22;
        m_afSubd[0] = fM01;
        m_afSubd[1] = fM12;
        mElement[1][1] = (float)1.0;
        mElement[1][2] = (float)0.0;
        mElement[2][0] = (float)0.0;
        mElement[2][1] = (float)0.0;
        mElement[2][2] = (float)1.0;
        m_bIsRotation = true;
    }

    mElement[0][2] = (float)0.0;
    mElement[1][0] = (float)0.0;
    mElement[0][0] = (float)1.0;
    mElement[0][1] = (float)0.0;
}

}  // namespace SinglePrecision
