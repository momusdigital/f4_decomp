// Functions of Umbra/ImpReceiverMaskBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <algorithm>

// @f4 0x1428a8e60
namespace ns_Umbra_ImpReceiverMaskBuffer_operator_assign {
namespace Umbra
{
class ImpCameraTransform
{
 public:
    ImpCameraTransform& operator=(const ImpCameraTransform& other)
    {
        return Umbra_ImpCameraTransform_operator_assign(other);
    }

    ImpCameraTransform& Umbra_ImpCameraTransform_operator_assign(const ImpCameraTransform& other);
};

class CameraTransform
{
 public:
    CameraTransform& operator=(const CameraTransform& other)
    {
        const ImpCameraTransform* source = !&other ? 0 : (const ImpCameraTransform*)(((uintptr_t)&other + 3) & ~(uintptr_t)3);
        ImpCameraTransform* imp = !this ? 0 : (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
        *imp = *source;
        return *this;
    }

 private:
    unsigned char m_mem[0x1d0];
};

class ImpReceiverMaskBuffer
{
 public:
    ImpReceiverMaskBuffer& operator=(const ImpReceiverMaskBuffer& other);

 private:
    unsigned short m_mask[0x4000];
    CameraTransform m_camera;
};

// src: PDB 1.10.155 0x1428a8e60 (Umbra::ImpReceiverMaskBuffer::operator=)
ImpReceiverMaskBuffer& ImpReceiverMaskBuffer::operator=(const ImpReceiverMaskBuffer& other)
{
    for (int i = 0; i < 0x4000; i++)
        m_mask[i] = other.m_mask[i];
    m_camera = other.m_camera;
    return *this;
}
}
}   // namespace ns_Umbra_ImpReceiverMaskBuffer_operator_assign

// @f4 0x1428aefa0
int Umbra_ImpReceiverMaskBuffer_getWidth(void* self) { return 128; }

// @f4 0x1428af2b0
namespace ns_Umbra_ImpReceiverMaskBuffer_init {
namespace Umbra
{
    struct Matrix4x4 { float m[16]; };
    struct Vector3 { float x, y, z; };
    struct Vector4 { float x, y, z, w; };
    struct Frustum
    {
        float left, right, top, bottom, nearPlane, farPlane; // order from setFrustum
        int uiUnknown18; // meaning unknown
    };

    // Member names inferred from the camera constructors and setters.
    struct ImpCameraTransform
    {
        Matrix4x4 worldToClip;
        Vector4 clipPlanes[16];
        Vector3 position;
        int clipPlaneCount;
        int depthRange;
        Matrix4x4 worldToCamera;
        Frustum frustum;
        int matrixFormat;
        bool hasFrustum;
    };
}

// src: reasoned; copies a buffer and initializes its camera from a world-to-clip matrix.
void CopyBufferAndSetCameraMatrix(unsigned char* destination, const void* source, const Umbra::Matrix4x4& matrix)
{
    const size_t bufferSize = 0x8000;
    memcpy(destination, source, bufferSize);

    const Umbra::Vector3 origin = { 0.0f, 0.0f, 0.0f };
    unsigned char* storage = destination + bufferSize;
    Umbra::ImpCameraTransform* camera = storage ?
        reinterpret_cast<Umbra::ImpCameraTransform*>((uintptr_t(storage) + 3) & ~uintptr_t(3)) : 0;
    for (int i = 0; i < 16; ++i)
        camera->worldToClip.m[i] = matrix.m[i];
    camera->position = origin;
    camera->hasFrustum = false;
    camera->depthRange = 0;
}
}   // namespace ns_Umbra_ImpReceiverMaskBuffer_init
