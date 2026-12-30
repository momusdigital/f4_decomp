// Functions of Umbra/ShadowUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x142918c90
namespace ns_Umbra_ShadowUtils_getAABB_Vector3 {
namespace Umbra {
class Vector3 {
public:
  float x, y, z;

  Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};

class Vector4 {
public:
  float x, y, z, w;
};

class Matrix4x4 {
public:
  Vector4 rows[4];

  Vector3 project(const Vector3 &v) const {
    const double invW = 1.0 /
        (rows[3].x * v.x + rows[3].y * v.y + rows[3].z * v.z + rows[3].w);
    return Vector3(
        static_cast<float>((rows[0].x * v.x + rows[0].y * v.y + rows[0].z * v.z + rows[0].w) * invW),
        static_cast<float>((rows[1].x * v.x + rows[1].y * v.y + rows[1].z * v.z + rows[1].w) * invW),
        static_cast<float>((rows[2].x * v.x + rows[2].y * v.y + rows[2].z * v.z + rows[2].w) * invW));
  }
};

class AABB {
public:
  Vector3 low, high;
};

static inline const float &smaller(const float &a, const float &b) {
  return a <= b ? a : b;
}
static inline const float &larger(const float &a, const float &b) {
  return a >= b ? a : b;
}

static inline void grow(Vector3 &low, Vector3 &high, Vector3 p) {
  const float x = smaller(p.x, low.x);
  const float y = smaller(p.y, low.y);
  low.z = smaller(p.z, low.z);
  low.x = x;
  low.y = y;

  high = Vector3(larger(p.x, high.x), larger(p.y, high.y), larger(p.z, high.z));
}

class ShadowUtils {
public:
  static void getAABB(AABB &bounds, const Matrix4x4 &matrix, const Vector3 *points, int count);
};

// src: PDB 1.10.155
void ShadowUtils::getAABB(AABB &bounds, const Matrix4x4 &matrix,
                          const Vector3 *points, int count) {
  Vector3 low(FLT_MAX, FLT_MAX, FLT_MAX);
  Vector3 high(-FLT_MAX, -FLT_MAX, -FLT_MAX);
  for (int i = 0; i < count; ++i) {
    grow(low, high, matrix.project(points[i]));
  }
  bounds.low.x = low.x;
  bounds.high.x = high.x;
  bounds.low.y = low.y;
  bounds.high.y = high.y;
  bounds.low.z = low.z;
  bounds.high.z = high.z;
}

} // namespace Umbra
}   // namespace ns_Umbra_ShadowUtils_getAABB_Vector3

// @f4 0x142918f40
namespace ns_Umbra_ShadowUtils_getCameraDof {
namespace Umbra
{
class Vector3
{
 public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    Vector3& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    float x;
    float y;
    float z;
};

class Matrix4x4
{
 public:
    float m[4][4];
};

class ShadowUtils
{
 public:
    static Vector3 getCameraDof(const Matrix4x4& cameraToWorld);
};

// src: PDB 1.10.155 0x142918f40 (Umbra::ShadowUtils::getCameraDof)
Vector3 ShadowUtils::getCameraDof(const Matrix4x4& cameraToWorld)
{
    Vector3 dof(cameraToWorld.m[2][0], cameraToWorld.m[2][1], cameraToWorld.m[2][2]);
    dof *= 1.0f / dof.length();
    return dof;
}
}
}   // namespace ns_Umbra_ShadowUtils_getCameraDof

// @f4 0x142918fd0
namespace ns_Umbra_ShadowUtils_getClipPlanes {
struct Normal {
    float x, y, z;
    float length() const {
        return sqrtf(x * x + y * y + z * z);
    }
};
static float dot(Normal a, const Normal &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
struct Plane {
    float x, y, z, w;
    Plane() {}
    Plane(const Plane &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    Plane(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Plane operator+(const Plane &b) const {
        Plane v = *this;
        v.x += b.x;
        v.y += b.y;
        v.z += b.z;
        v.w += b.w;
        return v;
    }
    Plane operator-(const Plane &b) const {
        Plane v = *this;
        v.x -= b.x;
        v.y -= b.y;
        v.z -= b.z;
        v.w -= b.w;
        return v;
    }
    Normal getNormal() const {
        Normal n = {x, y, z};
        return n;
    }
    float length() const {
        return sqrtf(x * x + y * y + z * z);
    }
    void normalize() {
        float inverse = 1.0f / length();
        Plane scaled = Plane(inverse * x, inverse * y, inverse * z, inverse * w);
        *this = scaled;
    }
};

struct FrustumMatrix {
    float m[16];
    Plane row(unsigned n) const {
        Plane v;
        v.x = m[n * 4 + 0];
        v.y = m[n * 4 + 1];
        v.z = m[n * 4 + 2];
        v.w = m[n * 4 + 3];
        return v;
    }
};
// src: reasoned from the six frustum planes extracted by the camera setup caller
void ExtractCameraFrustumPlanes(const FrustumMatrix &matrix, Plane *planes, bool *hasFarPlane) {
    const Plane last = matrix.row(3);
    planes[0] = matrix.row(2);
    planes[1] = last - matrix.row(2);
    planes[2] = last - matrix.row(0);
    planes[3] = matrix.row(0) + last;
    planes[4] = last - matrix.row(1);
    planes[5] = matrix.row(1) + last;

    const Normal farNormal = planes[1].getNormal();
    *hasFarPlane = farNormal.length() > 0.0f && dot(planes[0].getNormal(), farNormal) < 0.0f;
    for (unsigned i = 0; i < 6; ++i)
        planes[i].normalize();
}
}   // namespace ns_Umbra_ShadowUtils_getClipPlanes

// @f4 0x142919450
struct FrustumPoint {
    float x, y, z;
    FrustumPoint(const FrustumPoint &v) : x(v.x), y(v.y), z(v.z) {}
    FrustumPoint(float px, float py, float pz) : x(px), y(py), z(pz) {}
    FrustumPoint cross(FrustumPoint rhs) const {
        return FrustumPoint(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }
    float dot(const FrustumPoint &rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
    FrustumPoint operator*(float scale) const {
        return FrustumPoint(x * scale, y * scale, z * scale);
    }
    FrustumPoint operator+(const FrustumPoint &rhs) const {
        return FrustumPoint(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    FrustumPoint operator/(float divisor) const {
        return *this * (1.0f / divisor);
    }
    FrustumPoint operator-() const {
        return FrustumPoint(-x, -y, -z);
    }
};

struct FrustumPlane {
    float x, y, z, constant;
    FrustumPlane(const FrustumPlane &v) : x(v.x), y(v.y), z(v.z), constant(v.constant) {}
    FrustumPoint normal() const {
        return FrustumPoint(x, y, z);
    }
};

static void swapCorners(FrustumPoint &left, FrustumPoint &right) {
    const FrustumPoint saved = left;
    left = right;
    right = saved;
}

// src: reasoned from the intersections of the six frustum planes
void ComputeFrustumCorners(FrustumPoint *corners, const FrustumPlane *planes) {
    for (int corner = 0; corner < 8; ++corner) {
        const FrustumPlane a = planes[corner >> 2];
        const FrustumPlane b = planes[2 + ((corner >> 1) & 1)];
        const FrustumPlane c = planes[4 + (corner & 1)];
        const FrustumPoint bc = b.normal().cross(c.normal());
        const FrustumPoint ca = c.normal().cross(a.normal());
        const FrustumPoint ab = a.normal().cross(b.normal());
        const FrustumPoint weightedAB = ab * c.constant;
        corners[corner] = -(weightedAB + (bc * a.constant + ca * b.constant))
            / a.normal().dot(bc);
    }
    swapCorners(corners[0], corners[1]);
    swapCorners(corners[4], corners[5]);
}

// @f4 0x14291a080
struct Vector {
    float x;
    float y;
    float z;
};
void Umbra_ShadowUtils_getOrthoProjection_float(void* object, float ax, float bx, float ay, float by, float az, float bz);

// Runs Umbra_ShadowUtils_getOrthoProjection_float with the components of both vectors interleaved.
void Umbra_ShadowUtils_getOrthoProjection_Vector3(void* object, const Vector& a, const Vector& b)
{
    Umbra_ShadowUtils_getOrthoProjection_float(object, a.x, b.x, a.y, b.y, a.z, b.z);
}

// @f4 0x14291a0c0
namespace ns_Umbra_ShadowUtils_getOrthoProjection_float {
namespace Umbra
{

class Vector4
{
public:
    float x;
    float y;
    float z;
    float w;

    Vector4(float inX, float inY, float inZ, float inW)
        : x(inX), y(inY), z(inZ), w(inW)
    {
    }
};

class Matrix4x4
{
public:
    float m[4][4];

    void setColumn(int col, const Vector4& v)
    {
        m[0][col] = v.x;
        m[1][col] = v.y;
        m[2][col] = v.z;
        m[3][col] = v.w;
    }
};

class ShadowUtils
{
public:
    static void getOrthoProjectionMatrix(Matrix4x4& out, float minX, float maxX, float minY, float maxY, float minZ, float maxZ);
};

// Orthographic projection matrix mapping [minX,maxX] x [minY,maxY] x [minZ,maxZ] to [-1,1] x [-1,1] x [0,1].
// src: reasoned name (Umbra::ShadowUtils sibling between getCameraDof at 0x142918f40 and getWorldToLightMatrix at 0x14291ad80)
void ShadowUtils::getOrthoProjectionMatrix(Matrix4x4& out, float minX, float maxX, float minY, float maxY, float minZ, float maxZ)
{
    float scaleZ = 1.0f / (maxZ - minZ);
    out.setColumn(0, Vector4(-2.0f / (minX - maxX), 0.0f, 0.0f, 0.0f));
    out.setColumn(1, Vector4(0.0f, -2.0f / (minY - maxY), 0.0f, 0.0f));
    out.setColumn(2, Vector4(0.0f, 0.0f, scaleZ, 0.0f));
    out.setColumn(3, Vector4(maxX * 2.0f / (minX - maxX) + 1.0f, maxY * 2.0f / (minY - maxY) + 1.0f, -(scaleZ * minZ), 1.0f));
}

} // namespace Umbra
}   // namespace ns_Umbra_ShadowUtils_getOrthoProjection_float

// @f4 0x14291b200
namespace ns_Umbra_ShadowUtils_normalizePlaneEquation {
// Reference: saved FNV plane normalization; vector value/assignment helpers from locally matched quaternion family. Target has no near-zero guard.
extern float sqrtf_2(float);
struct Vector3 {float x,y,z;Vector3(float a,float b,float c):x(a),y(b),z(c){}Vector3(const Vector3& b):x(b.x),y(b.y),z(b.z){}Vector3& operator=(const Vector3& b){x=b.x;y=b.y;z=b.z;return *this;}Vector3 operator*(float s)const{return Vector3(s*x,s*y,s*z);}};
struct Plane {Vector3 normal;float w;Plane& Umbra_ShadowUtils_normalizePlaneEquation(const Plane&);};
Plane& Plane::Umbra_ShadowUtils_normalizePlaneEquation(const Plane& input){Vector3 value(input.normal);float scale=1.0f/sqrtf_2(value.y*value.y+value.x*value.x+value.z*value.z);value=value*scale;normal=value;w=scale*input.w;return *this;}
}   // namespace ns_Umbra_ShadowUtils_normalizePlaneEquation
