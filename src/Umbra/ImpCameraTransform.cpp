// Functions of Umbra/ImpCameraTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <xmmintrin.h>
#include <float.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1428a77d0
namespace ns_Umbra_ImpCameraTransform_ctor {
void UmbraMatrix4x4SetIdentity(float* m);

namespace Umbra
{
class Vector3
{
 public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class Vector4
{
 public:
    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    Matrix4x4()
    {
        UmbraMatrix4x4SetIdentity(&m[0][0]);
    }

    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = (float*)m;
        const float* s = (const float*)o.m;
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

enum MatrixFormat
{
    MF_COLUMN_MAJOR = 0,
    MF_ROW_MAJOR = 1
};

class Frustum
{
 public:
    Frustum() : left(0.0f), right(0.0f), top(0.0f), bottom(0.0f), zNear(0.0f), zFar(0.0f), type(0)
    {
    }

    float left;
    float right;
    float top;
    float bottom;
    float zNear;
    float zFar;
    int type;
};

class ImpCameraTransform
{
 public:
    ImpCameraTransform();

 private:
    Matrix4x4 m_cameraToClip;
    Vector4 m_userPlanes[16];
    Vector3 m_position;
    int m_numUserPlanes;
    int m_depthRange;
    Matrix4x4 m_worldToCamera;
    Frustum m_frustum;
    MatrixFormat m_format;
    bool m_dirty;
};

// src: PDB 1.10.155 0x1428a77d0 (Umbra::ImpCameraTransform::ImpCameraTransform)
ImpCameraTransform::ImpCameraTransform()
    : m_numUserPlanes(0), m_depthRange(0), m_format(MF_COLUMN_MAJOR), m_dirty(false)
{
}
}
}   // namespace ns_Umbra_ImpCameraTransform_ctor

// @f4 0x1428a8b90
namespace ns_Umbra_ImpCameraTransform_operator_assign {
void UmbraMatrix4x4SetIdentity(float* m);

namespace Umbra
{
class Vector3
{
 public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }

    float x;
    float y;
    float z;
};

class Vector4
{
 public:
    Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Matrix4x4
{
 public:
    Matrix4x4()
    {
        UmbraMatrix4x4SetIdentity(&m[0][0]);
    }

    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = (float*)m;
        const float* s = (const float*)o.m;
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

class ImpCameraTransform
{
 public:
    ImpCameraTransform& operator=(const ImpCameraTransform& other);

 private:
    Matrix4x4 m_cameraToClip;
    Vector4 m_userPlanes[16];
    Vector3 m_position;
    int m_numUserPlanes;
    int m_depthRange;
    Matrix4x4 m_worldToCamera;
    Vector3 m_dof;
    Vector3 m_up;
    float m_near;
    float m_far;
    bool m_valid;
};

// src: PDB 1.10.155 0x1428a8b90 (Umbra::ImpCameraTransform::operator=)
ImpCameraTransform& ImpCameraTransform::operator=(const ImpCameraTransform& other)
{
    m_cameraToClip = other.m_cameraToClip;
    for (int i = 0; i < 16; i++)
        m_userPlanes[i] = other.m_userPlanes[i];
    m_position = other.m_position;
    m_numUserPlanes = other.m_numUserPlanes;
    m_depthRange = other.m_depthRange;
    m_worldToCamera = other.m_worldToCamera;
    m_dof = other.m_dof;
    m_up = other.m_up;
    m_near = other.m_near;
    m_far = other.m_far;
    m_valid = other.m_valid;
    return *this;
}
}
}   // namespace ns_Umbra_ImpCameraTransform_operator_assign
