// Functions of Scaleform/render/Render_ScreenToWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14239cfd0  Scaleform/render/Render_ScreenToWorld.cpp:32
// src: Scaleform GFx 4.3.28, Src/Render/Render_ScreenToWorld.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14239cfd0
extern "C" void* memcpy(void* dst, const void* src, size_t count);
extern "C" void* memset(void* dst, int value, size_t count);

namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform { namespace Render {
template <class T>
class Point3
{
public:
    T   x;
    T   y;
    T   z;
    inline Point3()                               { }
};
typedef Point3<float> Point3F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        Matrix3x4(const Matrix3x4 &m1, const Matrix3x4 &m2)     { MultiplyMatrix(m1, m2); }
         void MultiplyMatrix(const Matrix3x4 &m1, const Matrix3x4 &m2);
    };
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
    };
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    Matrix4x4()                              { SetIdentity(); }
    inline Matrix4x4(
        T v1, T v2, T v3, T v4,
        T v5, T v6, T v7, T v8,
        T v9, T v10, T v11, T v12,
        T v13, T v14, T v15, T v16);
    Matrix4x4(const Matrix3x4<T> &m);
    operator T * ()                     { return Data(); }
    T *Data()                           { return (T*)M;  }
    void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix4x4 &mat)      { Set(&mat.M[0][0], 16); }
     void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
    T &Tx()                             ;
    T &Ty()                             ;
    T &Tz()                             ;
    const T &Tx() const                 { return M[0][3]; }
    const T &Ty() const                 { return M[1][3]; }
    const T &Tz() const                 { return M[2][3]; }
    inline const Matrix4x4&            operator =  (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }
    inline Matrix4x4<T> GetInverse() const;
    void  SetInverse(const Matrix4x4& mIn)  { *this = mIn.GetInverse(); }
};
template<typename T>
inline Matrix4x4<T>::Matrix4x4(const Matrix3x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
    M[2][0] = m.M[2][0];
    M[2][1] = m.M[2][1];
    M[2][2] = m.M[2][2];
    M[2][3] = m.M[2][3];
    M[3][0] = 0;
    M[3][1] = 0;
    M[3][2] = 0;
    M[3][3] = 1.0f;
}
template<typename T>
inline Matrix4x4<T>::Matrix4x4(
                               T v1, T v2, T v3, T v4,
                               T v5, T v6, T v7, T v8,
                               T v9, T v10, T v11, T v12,
                               T v13, T v14, T v15, T v16)
{
    M[0][0] = v1;
    M[0][1] = v2;
    M[0][2] = v3;
    M[0][3] = v4;
    M[1][0] = v5;
    M[1][1] = v6;
    M[1][2] = v7;
    M[1][3] = v8;
    M[2][0] = v9;
    M[2][1] = v10;
    M[2][2] = v11;
    M[2][3] = v12;
    M[3][0] = v13;
    M[3][1] = v14;
    M[3][2] = v15;
    M[3][3] = v16;
}
template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}
template<typename T>
inline Matrix4x4<T> Matrix4x4<T>::GetInverse() const
{
    T m00 = M[0][0], m01 = M[0][1], m02 = M[0][2], m03 = M[0][3];
    T m10 = M[1][0], m11 = M[1][1], m12 = M[1][2], m13 = M[1][3];
    T m20 = M[2][0], m21 = M[2][1], m22 = M[2][2], m23 = M[2][3];
    T m30 = M[3][0], m31 = M[3][1], m32 = M[3][2], m33 = M[3][3];
    T v0 = m20 * m31 - m21 * m30;
    T v1 = m20 * m32 - m22 * m30;
    T v2 = m20 * m33 - m23 * m30;
    T v3 = m21 * m32 - m22 * m31;
    T v4 = m21 * m33 - m23 * m31;
    T v5 = m22 * m33 - m23 * m32;
    T t00 = + (v5 * m11 - v4 * m12 + v3 * m13);
    T t10 = - (v5 * m10 - v2 * m12 + v1 * m13);
    T t20 = + (v4 * m10 - v2 * m11 + v0 * m13);
    T t30 = - (v3 * m10 - v1 * m11 + v0 * m12);
    T det = (t00 * m00 + t10 * m01 + t20 * m02 + t30 * m03);
    if (det == 0)
    {
        Matrix4x4<T> tmp;
        tmp.Tx() = -Tx();
        tmp.Ty() = -Ty();
        tmp.Tz() = -Tz();
        return tmp;
    }
    T invDet = 1 / det;
    T d00 = t00 * invDet;
    T d10 = t10 * invDet;
    T d20 = t20 * invDet;
    T d30 = t30 * invDet;
    T d01 = - (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
    T d11 = + (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
    T d21 = - (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
    T d31 = + (v3 * m00 - v1 * m01 + v0 * m02) * invDet;
    v0 = m10 * m31 - m11 * m30;
    v1 = m10 * m32 - m12 * m30;
    v2 = m10 * m33 - m13 * m30;
    v3 = m11 * m32 - m12 * m31;
    v4 = m11 * m33 - m13 * m31;
    v5 = m12 * m33 - m13 * m32;
    T d02 = + (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
    T d12 = - (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
    T d22 = + (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
    T d32 = - (v3 * m00 - v1 * m01 + v0 * m02) * invDet;
    v0 = m21 * m10 - m20 * m11;
    v1 = m22 * m10 - m20 * m12;
    v2 = m23 * m10 - m20 * m13;
    v3 = m22 * m11 - m21 * m12;
    v4 = m23 * m11 - m21 * m13;
    v5 = m23 * m12 - m22 * m13;
    T d03 = - (v5 * m01 - v4 * m02 + v3 * m03) * invDet;
    T d13 = + (v5 * m00 - v2 * m02 + v1 * m03) * invDet;
    T d23 = - (v4 * m00 - v2 * m01 + v0 * m03) * invDet;
    T d33 = + (v3 * m00 - v1 * m01 + v0 * m02) * invDet;
    return Matrix4x4<T>(
        d00, d01, d02, d03,
        d10, d11, d12, d13,
        d20, d21, d22, d23,
        d30, d31, d32, d33);
}
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class ScreenToWorld
{
public:
    void GetWorldPoint(Point3F *ptOut);
private:
    void VectorMult(float *po, const float *pa, float x, float y, float z, float w);
    void VectorMult(float *po, const float *pa, const float *v);
    void VectorInvHomog(float *v);
    float Sx, Sy;
    float LastX, LastY;
    Matrix4F MatProj;
    Matrix3F MatView;
    Matrix3F MatWorld;
    Matrix4F MatInvProj;
};
}}
namespace Scaleform { namespace Render {
void ScreenToWorld::GetWorldPoint(Point3F *ptOut)
{
    if (Sx == 3.402823466e+38F || Sy == 3.402823466e+38F)
          return;
    Point3F v, vPickRayDir, vPickRayOrig;
    Matrix4F invMVMat, MVMat;
    MatInvProj.SetInverse(MatProj);
    MVMat = Matrix3F(MatView, MatWorld);
    invMVMat.SetInverse(MVMat);
    float *InvMV = invMVMat;
    float *InvProj = MatInvProj;
    const float *Proj = MatProj;
    float x1p[4], x1o[4];
    float x2p[4], x2o[4];
    float wz1[4], wz2[4];
    VectorMult(wz1, Proj, 0, 0, -0.5, 1);
    VectorMult(wz2, Proj, 0, 0, -100.0, 1);
    VectorMult(x1p, InvProj, Sx*wz1[3], Sy*wz1[3], wz1[2]*wz1[3], wz1[3]);
    VectorMult(x2p, InvProj, Sx*wz2[3], Sy*wz2[3], wz2[2]*wz2[3], wz2[3]);
    VectorInvHomog(x1p);
    VectorInvHomog(x2p);
    VectorMult(x1o, InvMV, x1p);
    VectorMult(x2o, InvMV, x2p);
    float dx = x2o[0]-x1o[0];
    float dy = x2o[1]-x1o[1];
    float dz = x2o[2]-x1o[2];
    float mz = (dz != 0) ? -x1o[2]/dz : 0.0f;
    LastX = ptOut->x = x1o[0] + mz * dx;
    LastY = ptOut->y = x1o[1] + mz * dy;
            ptOut->z = x1o[2] + mz * dz;
}
// @f4-second-body 0x14239d720
void ScreenToWorld::VectorMult(float *po, const float *pa, float x, float y, float z, float w)
{
    po[0] = pa[(0)+(0)*4] * x + pa[(1)+(0)*4] * y + pa[(2)+(0)*4] * z + pa[(3)+(0)*4] * w;
    po[1] = pa[(0)+(1)*4] * x + pa[(1)+(1)*4] * y + pa[(2)+(1)*4] * z + pa[(3)+(1)*4] * w;
    po[2] = pa[(0)+(2)*4] * x + pa[(1)+(2)*4] * y + pa[(2)+(2)*4] * z + pa[(3)+(2)*4] * w;
    po[3] = pa[(0)+(3)*4] * x + pa[(1)+(3)*4] * y + pa[(2)+(3)*4] * z + pa[(3)+(3)*4] * w;
}
void ScreenToWorld::VectorMult(float *po, const float *pa, const float *v)
{
    po[0] = pa[(0)+(0)*4] * v[0] + pa[(1)+(0)*4] * v[1] + pa[(2)+(0)*4] * v[2] + pa[(3)+(0)*4] * v[3];
    po[1] = pa[(0)+(1)*4] * v[0] + pa[(1)+(1)*4] * v[1] + pa[(2)+(1)*4] * v[2] + pa[(3)+(1)*4] * v[3];
    po[2] = pa[(0)+(2)*4] * v[0] + pa[(1)+(2)*4] * v[1] + pa[(2)+(2)*4] * v[2] + pa[(3)+(2)*4] * v[3];
    po[3] = pa[(0)+(3)*4] * v[0] + pa[(1)+(3)*4] * v[1] + pa[(2)+(3)*4] * v[2] + pa[(3)+(3)*4] * v[3];
}
void ScreenToWorld::VectorInvHomog(float *v)
{
    v[0] *= v[3];
    v[1] *= v[3];
    v[2] *= v[3];
    v[3] = 1;
}
}}
