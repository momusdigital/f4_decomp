// Functions of Scaleform/render/Render_ScreenToWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x14239c7e0  Scaleform/render/Render_Matrix4x4.h:478
namespace ns_Scaleform_Render_Matrix4x4_float_ctor_Matrix3x4_Render_ScreenToWorld {
struct MatrixRow
{
    float x;
    float y;
    float z;
    float w;

    void CopyFrom(const MatrixRow& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
        w = source.w;
    }
};

struct Matrix3x4
{
    MatrixRow rows[3];
};

struct Matrix4x4
{
    MatrixRow rows[4];

    Matrix4x4* Scaleform_Render_Matrix4x4_float_ctor_Render_ScreenToWorld(const Matrix3x4& source);
};

Matrix4x4* Matrix4x4::Scaleform_Render_Matrix4x4_float_ctor_Render_ScreenToWorld(const Matrix3x4& m)
{
    rows[0].CopyFrom(m.rows[0]);
    rows[1].CopyFrom(m.rows[1]);
    rows[2].x = m.rows[2].x;
    rows[2].y = m.rows[2].y;
    rows[2].z = m.rows[2].z;
    uint32_t translationZ;
    memcpy(&translationZ, &m.rows[2].w, sizeof(translationZ));
    rows[3].w = 1.0f;
    memcpy(&rows[2].w, &translationZ, sizeof(translationZ));
    rows[3].x = 0.0f;
    rows[3].y = 0.0f;
    rows[3].z = 0.0f;
    return this;
}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_ctor_Matrix3x4_Render_ScreenToWorld

// @f4 0x14239c840  Scaleform/render/Render_Matrix4x4.h:507
namespace ns_Scaleform_Render_Matrix4x4_float_ctor_Render_ScreenToWorld {
// src: reasoned name; a constructor filling a row-major 4x4 float matrix from 16 values, returning this.
struct Matrix4x4
{
    float m[4][4];

    Matrix4x4(float m00, float m01, float m02, float m03,
              float m10, float m11, float m12, float m13,
              float m20, float m21, float m22, float m23,
              float m30, float m31, float m32, float m33);
};

Matrix4x4::Matrix4x4(float v1, float v2, float v3, float v4,
                     float v5, float v6, float v7, float v8,
                     float v9, float v10, float v11, float v12,
                     float v13, float v14, float v15, float v16)
{
    m[0][0] = v1; m[0][1] = v2; m[0][2] = v3; m[0][3] = v4;
    m[1][0] = v5; m[1][1] = v6; m[1][2] = v7; m[1][3] = v8;
    m[2][0] = v9; m[2][1] = v10; m[2][2] = v11; m[2][3] = v12;
    m[3][0] = v13; m[3][1] = v14; m[3][2] = v15; m[3][3] = v16;
}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_ctor_Render_ScreenToWorld

// @f4 0x14239c8f0  Scaleform/render/Render_Matrix4x4.h:142
void* Scaleform_Render_Matrix4x4_float_operator_cast_float(void* value)
{
    return value;
}

// @f4 0x14239c900  Scaleform/render/Render_Matrix4x4.h:1325
namespace ns_Scaleform_Render_Matrix4x4_float_GetInverse {
namespace Scaleform {
namespace Render {

// Matrix data lives in a base class template so it can be specialized for alignment.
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
    using Matrix4x4Data<T>::M;

    enum NoInitType { NoInit };

    // Construct matrix with no initializer; later assignment expected.
    Matrix4x4(NoInitType) { }
    // construct identity
    Matrix4x4() { SetIdentity(); }
    inline Matrix4x4(
        T v1, T v2, T v3, T v4,
        T v5, T v6, T v7, T v8,
        T v9, T v10, T v11, T v12,
        T v13, T v14, T v15, T v16);
    // copy constructor
    Matrix4x4(const Matrix4x4 &mat) { *this = mat; }

    void Set(const T *pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void Set(const Matrix4x4 &mat) { Set(&mat.M[0][0], 16); }

    void SetIdentity();
    void Clear() { memset(M, 0, sizeof(M)); }

    T &Tx() { return M[0][3]; }
    T &Ty() { return M[1][3]; }
    T &Tz() { return M[2][3]; }

    const T &Tx() const { return M[0][3]; }
    const T &Ty() const { return M[1][3]; }
    const T &Tz() const { return M[2][3]; }

    // assignment
    inline const Matrix4x4& operator = (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }

    // Inverse
    inline Matrix4x4<T> GetInverse() const;
};

// construct from data elements
template <typename T>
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

// set to identity
template <typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();

    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}

// Returns the inverse matrix
// src: PC_PDB_2019 0x14239c900
template <typename T>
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
        // Not invertible: set to identity and negate the translation.
        Matrix4x4<T> tmp;   // identity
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

template Matrix4x4<float> Matrix4x4<float>::GetInverse() const;

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Matrix4x4_float_GetInverse

// @f4 0x14239d4d0  Scaleform/render/Render_ScreenToWorld.cpp:24
struct Localm18;
struct Arg1;

struct Localm18
{
	float f0;
	float f4;
	char pad08[0x8];
};

struct Arg1
{
	float f0;
	float f4;
};

void Scaleform_Render_ScreenToWorld_GetWorldPoint_Point3(unsigned __int64, void*);

void Scaleform_Render_ScreenToWorld_GetWorldPoint_Point(unsigned __int64 auiArg0, Arg1* apArg1)
{
	Localm18 kLocalm18;
	Scaleform_Render_ScreenToWorld_GetWorldPoint_Point3(auiArg0, &kLocalm18);
	float v0 = kLocalm18.f0;
	float v1 = kLocalm18.f4;
	apArg1->f0 = v0;
	apArg1->f4 = v1;
}

// @f4 0x14239d500  Scaleform/render/Render_Matrix4x4.h:337
namespace ns_Scaleform_Render_Matrix4x4_float_SetInverse {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    Matrix4x4 GetInverse() const;

    // Sets this matrix to the inverse of m.
    // src: PC_PDB_2019 0x14239d500
    void SetInverse(const Matrix4x4& mIn)
    {
        *this = mIn.GetInverse();
    }

    T M[4][4];
};

template void Matrix4x4<float>::SetInverse(const Matrix4x4<float>& m);

}
}
}   // namespace ns_Scaleform_Render_Matrix4x4_float_SetInverse

// @f4 0x14239d720  Scaleform/render/Render_ScreenToWorld.cpp:85
void Scaleform_Render_ScreenToWorld_VectorMult(uint64_t self, uint64_t po, uint64_t pa, float x, float y, float z, float w)
{
    const float value1 = *reinterpret_cast<const float*>(pa);
    const float value2 = *reinterpret_cast<const float*>(pa + 0x4);
    const float value3 = *reinterpret_cast<const float*>(pa + 0x8);
    const float value4 = *reinterpret_cast<const float*>(pa + 0xc);
    *reinterpret_cast<float*>(po) = ((((y * value2) + (x * value1)) + (z * value3)) + (w * value4));
    const float value6 = *reinterpret_cast<const float*>(pa + 0x14);
    const float value7 = *reinterpret_cast<const float*>(pa + 0x18);
    const float value8 = *reinterpret_cast<const float*>(pa + 0x10);
    const float value9 = *reinterpret_cast<const float*>(pa + 0x1c);
    *reinterpret_cast<float*>(po + 0x4) = ((((x * value8) + (y * value6)) + (z * value7)) + (w * value9));
    const float value11 = *reinterpret_cast<const float*>(pa + 0x20);
    const float value12 = *reinterpret_cast<const float*>(pa + 0x24);
    const float value13 = *reinterpret_cast<const float*>(pa + 0x28);
    const float value14 = *reinterpret_cast<const float*>(pa + 0x2c);
    *reinterpret_cast<float*>(po + 0x8) = ((((x * value11) + (y * value12)) + (z * value13)) + (w * value14));
    const float value16 = *reinterpret_cast<const float*>(pa + 0x30);
    const float value17 = *reinterpret_cast<const float*>(pa + 0x34);
    const float value18 = *reinterpret_cast<const float*>(pa + 0x38);
    const float value19 = *reinterpret_cast<const float*>(pa + 0x3c);
    *reinterpret_cast<float*>(po + 0xc) = ((((x * value16) + (y * value17)) + (z * value18)) + (w * value19));
    return;
}
