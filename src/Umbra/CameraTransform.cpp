// Functions of Umbra/CameraTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <float.h>
#include <stdint.h>
#include <immintrin.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"
#include "shared/Vector3.h"

// @f4 0x1428a6e10
extern "C" void Umbra_ImpCameraTransform_operator_assign(void* dst, void* src);

extern "C" void* Umbra_CameraTransform_ctor(void* self, void* src)
{
    void* dst = self;
    void* alignedSrc;
    if (src == nullptr) {
        alignedSrc = nullptr;
    } else {
        alignedSrc = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(src) + 3) & ~static_cast<uintptr_t>(3));
    }
    void* alignedDst = nullptr;
    if (dst != nullptr) {
        alignedDst = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(dst) + 3) & ~static_cast<uintptr_t>(3));
    }
    Umbra_ImpCameraTransform_operator_assign(alignedDst, alignedSrc);
    return dst;
}

// @f4 0x1428a6e50
namespace ns_Umbra_CameraTransform_ctor_Frustum {
namespace Umbra
{
enum MatrixFormat
{
    MF_COLUMN_MAJOR = 0,
    MF_ROW_MAJOR = 1
};

class Matrix4x4
{
 public:
    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    void invert(const Matrix4x4& o);

    float m[4][4];
};

class Frustum
{
 public:
    float left;
    float right;
    float top;
    float bottom;
    float zNear;
    float zFar;
    int type;
};

class ImpCameraTransform;
void Umbra_ImpCameraTransform_ctor(ImpCameraTransform* imp);

class ImpCameraTransform
{
 public:
    ImpCameraTransform()
    {
        Umbra_ImpCameraTransform_ctor(this);
    }

    void setFrustum(const Frustum& frustum)
    {
        m_frustum = frustum;
        m_dirty = true;
    }

    unsigned char m_pad[0x154];
    Matrix4x4 m_worldToCamera;
    Frustum m_frustum;
    MatrixFormat m_format;
    bool m_dirty;
};

class CameraTransform
{
 public:
    CameraTransform(const Matrix4x4& worldToCamera, const Frustum& frustum, MatrixFormat format);

 private:
    ImpCameraTransform* getImp()
    {
        return !this ? 0 : (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    }

    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a6e50 (Umbra::CameraTransform::CameraTransform(const Matrix4x4&, const Frustum&, MatrixFormat))
CameraTransform::CameraTransform(const Matrix4x4& worldToCamera, const Frustum& frustum, MatrixFormat format)
{
    void* mem = !this ? 0 : (void*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    new (mem) ImpCameraTransform;
    getImp()->m_format = format;
    getImp()->setFrustum(frustum);
    ImpCameraTransform* imp = this ? (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    imp->m_worldToCamera = worldToCamera;
    imp->m_worldToCamera.invert(imp->m_worldToCamera);
    imp->m_dirty = true;
}
}
}   // namespace ns_Umbra_CameraTransform_ctor_Frustum

// @f4 0x1428a6fb0
namespace ns_Umbra_CameraTransform_ctor_Vector3 {
namespace Umbra
{
class Matrix4x4;
class Vector3;

enum MatrixFormat
{
    MF_COLUMN_MAJOR = 0,
    MF_ROW_MAJOR = 1
};

class ImpCameraTransform;
void Umbra_ImpCameraTransform_ctor(ImpCameraTransform* imp);

class ImpCameraTransform
{
 public:
    ImpCameraTransform()
    {
        Umbra_ImpCameraTransform_ctor(this);
    }

    unsigned char m_pad[0x1b0];
    MatrixFormat m_format;
};

class CameraTransform
{
 public:
    enum DepthRange
    {
        DEPTHRANGE_ZERO_TO_ONE = 0,
        DEPTHRANGE_MINUS_ONE_TO_ONE = 1
    };

    CameraTransform(const Matrix4x4& worldToClip, const Vector3& position, DepthRange depthRange,
                    MatrixFormat format);

    void set(const Matrix4x4& worldToClip, const Vector3& position, DepthRange depthRange,
                       MatrixFormat format);

 private:
    ImpCameraTransform* getImp()
    {
        return this ? (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    }

    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a6fb0 (Umbra::CameraTransform::CameraTransform(const Matrix4x4&, const Vector3&, DepthRange, MatrixFormat))
CameraTransform::CameraTransform(const Matrix4x4& worldToClip, const Vector3& position, DepthRange depthRange,
                                 MatrixFormat format)
{
    void* mem = !this ? 0 : (void*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    new (mem) ImpCameraTransform;
    getImp()->m_format = format;
    set(worldToClip, position, depthRange, format);
}
}
}   // namespace ns_Umbra_CameraTransform_ctor_Vector3

// @f4 0x1428a7050
namespace ns_Umbra_CameraTransform_ctor_2 {
namespace Umbra
{
class ImpCameraTransform;
void Umbra_ImpCameraTransform_ctor(ImpCameraTransform* imp);

class ImpCameraTransform
{
public:
    ImpCameraTransform()
    {
        Umbra_ImpCameraTransform_ctor(this);
    }
};

class CameraTransform
{
public:
    CameraTransform();

private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a7050 (Umbra::CameraTransform::CameraTransform)
CameraTransform::CameraTransform()
{
    void* mem = this ? (void*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    new (mem) ImpCameraTransform;
}
}
}   // namespace ns_Umbra_CameraTransform_ctor_2

// @f4 0x1428a8b10
extern "C" void Umbra_ImpCameraTransform_operator_assign(void* dst, void* src);

extern "C" void* Umbra_CameraTransform_operator_assign(void* self, void* src)
{
    void* dst = self;
    void* alignedSrc;
    if (src == nullptr) {
        alignedSrc = nullptr;
    } else {
        alignedSrc = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(src) + 3) & ~static_cast<uintptr_t>(3));
    }
    void* alignedDst = nullptr;
    if (dst != nullptr) {
        alignedDst = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(dst) + 3) & ~static_cast<uintptr_t>(3));
    }
    Umbra_ImpCameraTransform_operator_assign(alignedDst, alignedSrc);
    return dst;
}

// @f4 0x1428acf20
namespace ns_Umbra_CameraTransform_get {
void UmbraMatrix4x4Transpose(float (*m)[4]);

namespace Umbra
{
enum MatrixFormat
{
    MF_COLUMN_MAJOR = 0,
    MF_ROW_MAJOR = 1
};

class Matrix4x4
{
 public:
    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

class Vector4
{
 public:
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw)
    {
    }

    float dot(const Vector4& o) const
    {
        return x * o.x + y * o.y + z * o.z + w * o.w;
    }

    float x;
    float y;
    float z;
    float w;
};

class ImpCameraTransform
{
 public:
    void update();

    Matrix4x4 m_cameraToClip;
    unsigned char m_pad40[0x1b4 - 0x40];
    bool m_dirty;
};

class CameraTransform
{
 public:
    enum DepthRange
    {
        DEPTHRANGE_ZERO_TO_ONE = 0,
        DEPTHRANGE_MINUS_ONE_TO_ONE = 1
    };

    void get(Matrix4x4& out, DepthRange depthRange, MatrixFormat format) const;

 private:
    ImpCameraTransform* getImp() const
    {
        return !this ? 0 : (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    }

    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428acf20 (Umbra::CameraTransform::get)
void CameraTransform::get(Matrix4x4& out, DepthRange depthRange, MatrixFormat format) const
{
    ImpCameraTransform* imp = getImp();
    if (imp->m_dirty)
        imp->update();
    out = imp->m_cameraToClip;
    if (depthRange == DEPTHRANGE_MINUS_ONE_TO_ONE)
    {
        const Matrix4x4& m = imp->m_cameraToClip;
        Vector4 row(0.0f, 0.0f, 2.0f, -1.0f);
        for (int j = 0; j < 4; j++)
            out.m[2][j] = Vector4(m.m[0][j], m.m[1][j], m.m[2][j], m.m[3][j]).dot(row);
    }
    if (format == MF_COLUMN_MAJOR)
        UmbraMatrix4x4Transpose(out.m);
}
}
}   // namespace ns_Umbra_CameraTransform_get

// @f4 0x1428aeed0
// A 16-byte record copied into the caller's array.  src: reasoned name
struct CopyRecord {
    uint32_t first;   // +0x00
    uint32_t second;  // +0x04
    uint32_t third;   // +0x08
    uint32_t fourth;  // +0x0C
};

// The inline record block the copy reads from.  src: reasoned name
struct RecordBlock {
    char pad00[0x40];
    CopyRecord records[1];  // +0x40
    char pad14C[0xFC];
    int count;              // +0x14C
};

// Copies the inline record array out of the source block and reports the count.
// src: reasoned name
void Umbra_CameraTransform_getUserClipPlanes(void* block, CopyRecord* out, int* countOut)
{
    uint8_t* base;
    if (block == NULL)
        base = NULL;
    else
        base = reinterpret_cast<uint8_t*>(
            (reinterpret_cast<uintptr_t>(block) + 3) & ~static_cast<uintptr_t>(3));

    RecordBlock* parsed = reinterpret_cast<RecordBlock*>(base);
    *countOut = parsed->count;

    for (int index = 0; index < *countOut; ++index)
        out[index] = parsed->records[index];
}

// @f4 0x1428aefd0
namespace ns_Umbra_CameraTransform_getWorldToCamera {
namespace Umbra
{
class Matrix4x4
{
 public:
    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    float m[4][4];
};

class ImpCameraTransform
{
 public:
    const Matrix4x4& getWorldToCamera() const
    {
        return m_worldToCamera;
    }

 private:
    unsigned char m_header[0x154];
    Matrix4x4 m_worldToCamera;
};

class CameraTransform
{
 public:
    void getWorldToCamera(Matrix4x4& out) const;

 private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428aefd0 (Umbra::CameraTransform::getWorldToCamera)
void CameraTransform::getWorldToCamera(Matrix4x4& out) const
{
    const ImpCameraTransform* imp = !this ? 0 : (const ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    out = imp->getWorldToCamera();
}
}
}   // namespace ns_Umbra_CameraTransform_getWorldToCamera

// @f4 0x1428b8000
namespace ns_Umbra_CameraTransform_set {
void UmbraMatrix4x4Transpose(float (*m)[4]);


struct Camera
{
    float matrix[4][4];             // 0x000
    char pad040[0x140 - 0x40];
    Vector3 position;     // 0x140
    char pad14c[0x150 - 0x14c];
    int projection;                 // 0x150
    char pad154[0x1b4 - 0x154];
    uint8_t dirty;                  // 0x1b4
};


void Umbra_CameraTransform_set(void* storage, const float* matrix, const Vector3* position, int projection,
                   int rowMajor)
{
    Camera* camera = !storage ? 0 : (Camera*)(((uintptr_t)storage + 3) & ~(uintptr_t)3);
    float* dst = &camera->matrix[0][0];
    for (int i = 0; i < 16; i++)
        dst[i] = matrix[i];
    if (rowMajor == 0)
        UmbraMatrix4x4Transpose(camera->matrix);
    if (projection == 1)
    {
        for (int i = 0; i < 4; i++)
            camera->matrix[2][i] = (camera->matrix[3][i] + camera->matrix[2][i]) * 0.5f;
    }
    camera->position = *position;
    camera->projection = projection;
    camera->dirty = 0;
}
}   // namespace ns_Umbra_CameraTransform_set

// @f4 0x1428b8200
// Initialises the transform block from its own contents.  src: reasoned name
extern "C" void Umbra_Matrix4x4_invert(void* block, void* source);

// A 4x4 transform matrix.  src: reasoned name
struct Matrix {
    float m[16];
};

// The object built over an aligned memory block.  src: reasoned name
struct TransformObject {
    uint8_t pad000[0x154];
    Matrix matrix;        // 0x154
    uint8_t pad194[0x1c];
    uint32_t field1b0;    // 0x1b0
    uint8_t ready;        // 0x1b4
};

// Builds the transform object over the memory block from the source matrix.
// src: reasoned name
void TransformObject_Init(void* memory, const Matrix* source)
{
    TransformObject* self;
    if (memory == NULL)
        self = NULL;
    else
        self = (TransformObject*)(((uintptr_t)memory + 3) & ~(uintptr_t)3);

    float* dst = &self->matrix.m[0];
    const float* src = &source->m[0];
    for (int i = 0; i < 16; ++i)
        dst[i] = src[i];

    Umbra_Matrix4x4_invert(&self->matrix, &self->matrix);
    self->ready = 1;
}

// @f4 0x1428b84e0
namespace ns_Umbra_CameraTransform_setFrustum {
namespace Umbra
{
class Frustum
{
 public:
    Frustum(float l, float r, float t, float b, float n, float f, int ty)
        : left(l), right(r), top(t), bottom(b), zNear(n), zFar(f), type(ty)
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
    void setFrustum(const Frustum& frustum)
    {
        m_frustum = frustum;
        m_dirty = true;
    }

    unsigned char m_pad[0x194];
    Frustum m_frustum;
    int m_format;
    bool m_dirty;
};

class CameraTransform
{
 public:
    void setFrustum(float fovY, float aspect, float zNear, float zFar);

 private:
    ImpCameraTransform* getImp()
    {
        return this ? (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    }

    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428b84e0 (Umbra::CameraTransform::setFrustum)
void CameraTransform::setFrustum(float fovY, float aspect, float zNear, float zFar)
{
    float h = tanf(fovY * 0.5f * 3.1415927f / 180.0f) * zNear;
    float w = h * aspect;
    getImp()->setFrustum(Frustum(-w, w, h, -h, zNear, zFar, 0));
}
}
}   // namespace ns_Umbra_CameraTransform_setFrustum

// @f4 0x1428b8680
struct Umbra_CameraTransform_setMatrixFormat_Block
{
    uint8_t unk00[0x1b0];
    int32_t value; // 0x1b0
};

// Reasoned: sets the value of the block kept in 4-byte aligned storage.
void Umbra_CameraTransform_setMatrixFormat(void* storage, int32_t value)
{
    int32_t v = value;
    Umbra_CameraTransform_setMatrixFormat_Block* block = storage == NULL ? NULL : (Umbra_CameraTransform_setMatrixFormat_Block*)(((uintptr_t)storage + 3) & ~(uintptr_t)3);
    block->value = v;
}

// @f4 0x1428b89d0
namespace ns_Umbra_CameraTransform_setUserClipPlanes {
namespace Umbra
{
class Vector4
{
 public:
    float x;
    float y;
    float z;
    float w;
};

class ImpCameraTransform
{
 public:
    void setUserClipPlanes(const Vector4* planes, int count)
    {
        for (int i = 0; i < count; i++)
            m_userPlanes[i] = planes[i];
        m_numUserPlanes = count;
    }

 private:
    unsigned char m_header[0x40];
    Vector4 m_userPlanes[16];
    unsigned char m_pad140[0xc];
    int m_numUserPlanes;
};

class CameraTransform
{
 public:
    void setUserClipPlanes(const Vector4* planes, int count);

 private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428b89d0 (Umbra::CameraTransform::setUserClipPlanes)
void CameraTransform::setUserClipPlanes(const Vector4* planes, int count)
{
    ImpCameraTransform* imp = this ? (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    imp->setUserClipPlanes(planes, count);
}
}
}   // namespace ns_Umbra_CameraTransform_setUserClipPlanes
