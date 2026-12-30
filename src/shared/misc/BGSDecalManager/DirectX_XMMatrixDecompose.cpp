/*
MIT License

    Copyright (c) Microsoft Corporation.

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all
    copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
    SOFTWARE
*/
#include "f4_common.h"
#include <DirectXMath.h>
namespace DirectX {
extern const XMVECTOR* DirectX_XMMatrixDecompose_pvCanonicalBasis[3];

// DirectXMath's positive-infinity and quiet-NaN vector constants.
extern const XMVECTORI32 DirectX_g_XMInfinity;
extern const XMVECTORI32 DirectX_g_XMQNaN;

inline XMVECTOR NormalizeBasis(FXMVECTOR axis)
{
    XMVECTOR squared = _mm_mul_ps(axis, axis);
    XMVECTOR components = _mm_shuffle_ps(squared, squared, _MM_SHUFFLE(2,1,2,1));
    squared = _mm_add_ss(squared, components);
    components = _mm_shuffle_ps(components, components, _MM_SHUFFLE(1,1,1,1));
    squared = _mm_add_ss(squared, components);
    squared = _mm_shuffle_ps(squared, squared, _MM_SHUFFLE(0,0,0,0));
    XMVECTOR length = _mm_sqrt_ps(squared);
    XMVECTOR nonzero = _mm_cmpneq_ps(_mm_setzero_ps(), length);
    XMVECTOR finite = _mm_cmpneq_ps(squared, DirectX_g_XMInfinity);
    XMVECTOR normalized = _mm_and_ps(_mm_div_ps(axis, length), nonzero);
    return _mm_or_ps(_mm_andnot_ps(finite,DirectX_g_XMQNaN),_mm_and_ps(normalized,finite));
}

// src: PC_PDB_2019 0x1401894b0, DirectXMathMatrix.inl
bool DirectX_XMMatrixDecompose(XMVECTOR* outScale, XMVECTOR* outRotQuat, XMVECTOR* outTrans, CXMMATRIX M)
{

    // Get the translation
    outTrans[0] = M.r[3];

    XMVECTOR* ppvBasis[3];
    XMMATRIX  matTemp;
    ppvBasis[0] = &matTemp.r[0];
    ppvBasis[1] = &matTemp.r[1];
    ppvBasis[2] = &matTemp.r[2];

    matTemp.r[0] = M.r[0];
    matTemp.r[1] = M.r[1];
    matTemp.r[2] = M.r[2];
    matTemp.r[3] = g_XMIdentityR3.v;

    auto pfScales = reinterpret_cast<float*>(outScale);

    size_t a, b, c;
    _mm_store_ss(&pfScales[0], XMVector3Length(ppvBasis[0][0]));
    _mm_store_ss(&pfScales[1], XMVector3Length(ppvBasis[1][0]));
    _mm_store_ss(&pfScales[2], XMVector3Length(ppvBasis[2][0]));
    pfScales[3] = 0.f;

        if ((pfScales[0]) < (pfScales[1]))
        {
            if ((pfScales[1]) < (pfScales[2]))
            {
                (a) = 2;
                (b) = 1;
                (c) = 0;
            }
            else
            {
                (a) = 1;

                if ((pfScales[0]) < (pfScales[2]))
                {
                    (b) = 2;
                    (c) = 0;
                }
                else
                {
                    (b) = 0;
                    (c) = 2;
                }
            }
        }
        else
        {
            if ((pfScales[0]) < (pfScales[2]))
            {
                (a) = 2;
                (b) = 0;
                (c) = 1;
            }
            else
            {
                (a) = 0;

                if ((pfScales[1]) < (pfScales[2]))
                {
                    (b) = 2;
                    (c) = 1;
                }
                else
                {
                    (b) = 1;
                    (c) = 2;
                }
            }
        }

    if (pfScales[a] < 0.0001f)
    {
        ppvBasis[a][0] = DirectX_XMMatrixDecompose_pvCanonicalBasis[a][0];
    }
    ppvBasis[a][0] = NormalizeBasis(ppvBasis[a][0]);

    if (pfScales[b] < 0.0001f)
    {
        size_t aa, bb, cc;
        float  fAbsX, fAbsY, fAbsZ;

        fAbsX = fabsf(XMVectorGetX(ppvBasis[a][0]));
        fAbsY = fabsf(XMVectorGetY(ppvBasis[a][0]));
        fAbsZ = fabsf(XMVectorGetZ(ppvBasis[a][0]));

            if ((fAbsX) < (fAbsY))
        {
            if ((fAbsY) < (fAbsZ))
            {
                (aa) = 2;
                (bb) = 1;
                (cc) = 0;
            }
            else
            {
                (aa) = 1;

                if ((fAbsX) < (fAbsZ))
                {
                    (bb) = 2;
                    (cc) = 0;
                }
                else
                {
                    (bb) = 0;
                    (cc) = 2;
                }
            }
        }
        else
        {
            if ((fAbsX) < (fAbsZ))
            {
                (aa) = 2;
                (bb) = 0;
                (cc) = 1;
            }
            else
            {
                (aa) = 0;

                if ((fAbsY) < (fAbsZ))
                {
                    (bb) = 2;
                    (cc) = 1;
                }
                else
                {
                    (bb) = 1;
                    (cc) = 2;
                }
            }
        }
        (void)aa;
        (void)bb;

        ppvBasis[b][0] = XMVector3Cross(ppvBasis[a][0], DirectX_XMMatrixDecompose_pvCanonicalBasis[cc][0]);
    }

    ppvBasis[b][0] = NormalizeBasis(ppvBasis[b][0]);

    if (pfScales[c] < 0.0001f)
    {
        ppvBasis[c][0] = XMVector3Cross(ppvBasis[a][0], ppvBasis[b][0]);
    }

    ppvBasis[c][0] = NormalizeBasis(ppvBasis[c][0]);

    float fDet = XMVectorGetX(XMMatrixDeterminant(matTemp));

    // use Kramer's rule to check for handedness of coordinate system
    if (fDet < 0.0f)
    {
        // switch coordinate system by negating the scale and inverting the basis vector on the x-axis
        pfScales[a]    = -pfScales[a];
        ppvBasis[a][0] = XMVectorNegate(ppvBasis[a][0]);

        fDet = -fDet;
    }

    fDet -= 1.0f;
    fDet *= fDet;

    if (0.0001f < fDet)
    {
        // Non-SRT matrix encountered
        return false;
    }

    // generate the quaternion from the matrix
    outRotQuat[0] = XMQuaternionRotationMatrix(matTemp);
    return true;
}
}
