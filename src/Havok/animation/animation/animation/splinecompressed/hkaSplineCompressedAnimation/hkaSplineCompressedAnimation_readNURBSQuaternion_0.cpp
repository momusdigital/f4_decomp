// src: PC_PDB_2019 0x141ec6d50
#include "f4_common.h"
#include "hkPlanarPrelude.h"

extern "C" const __m128 g_vectorfConstants_32_m128_f32_0;   // identity quaternion {0,0,0,1}

class hkaSignedQuaternion
{
public:
    static void __cdecl unpackSignedQuaternion32(const unsigned char* data, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation
{
private:
    template <int N>
    void __cdecl readNURBSQuaternion(const unsigned char* __restrict& dataInOut,
        unsigned char quantizedTime, float frameDuration, float u,
        unsigned char mask, hkQuaternionf& out) const;

    static int __cdecl readKnots(const unsigned char* __restrict& dataInOut,
        int* __restrict n, int* __restrict numKnots, unsigned char quantizedTime,
        float frameDuration, float* __restrict U);

    template <int N>
    void __cdecl readPackedQuaternions(const unsigned char* __restrict& dataInOut,
        int n, int numKnots, int packed, hkQuaternionf* __restrict P) const;

    static void __cdecl evaluateSimple1(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple2(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple3(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
};

template <>
void hkaSplineCompressedAnimation::readNURBSQuaternion<0>(const unsigned char* __restrict& dataInOut,
    unsigned char quantizedTime, float frameDuration, float u,
    unsigned char mask, hkQuaternionf& out) const
{
    if ((mask & 0xf0) != 0)
    {
        hkVector4f U[2];
        int n;
        int numKnots;
        hkVector4f P[3 + 1];

        int packed = readKnots(dataInOut, &n, &numKnots, quantizedTime, frameDuration, reinterpret_cast<float*>(U));
        int k = numKnots;
        readPackedQuaternions<0>(dataInOut, n, numKnots, packed, reinterpret_cast<hkQuaternionf*>(P));

        switch (k)
        {
        case 1:
            evaluateSimple1(u, k, reinterpret_cast<const float*>(U), P, out.m_vec);
            break;
        case 2:
            evaluateSimple2(u, k, reinterpret_cast<const float*>(U), P, out.m_vec);
            break;
        case 3:
            evaluateSimple3(u, k, reinterpret_cast<const float*>(U), P, out.m_vec);
            break;
        }
    }
    else if ((mask & 0x0f) != 0)
    {
        dataInOut = reinterpret_cast<const unsigned char*>(
            (reinterpret_cast<unsigned __int64>(dataInOut) + 3) & ~3ull);
        hkaSignedQuaternion::unpackSignedQuaternion32(dataInOut, &out);
        dataInOut += 4;
    }
    else
    {
        out.m_vec.m_quad = g_vectorfConstants_32_m128_f32_0;
    }
}
