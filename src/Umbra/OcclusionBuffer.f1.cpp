// Functions of Umbra/OcclusionBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1428abab0
namespace ns_Umbra_OcclusionBuffer_clear {
void UmbraMatrix4x4SetIdentity(float* matrix);

namespace Umbra
{
    class OcclusionBuffer;

    class Matrix4x4
    {
    public:
        Matrix4x4() { UmbraMatrix4x4SetIdentity(&m[0][0]); }

        float m[4][4];
    };

    // Reasoned: a 4-float vector whose default constructor clears it.
    struct Vector4
    {
        Vector4() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}

        float x;
        float y;
        float z;
        float w;
    };

    // Private state of an OcclusionBuffer, kept 16-byte aligned inside it.
    // The constructor leaves the raw buffers uninitialized.
    class ImpOcclusionBuffer
    {
    public:
        ImpOcclusionBuffer()
        {
            uiUnknown4A0 = 0;
            uiUnknown4A8 = 0;
            kUnknown570 = _mm_setzero_si128();
            uiUnknown590 = 0;
            bUnknown598 = false;
            uiUnknown59C = 0;
        }

        ImpOcclusionBuffer& operator=(const ImpOcclusionBuffer& rhs);

        Matrix4x4 kMatrixA;                     // 000
        Matrix4x4 kMatrixB;                     // 040
        Vector4 kVectors[22];                   // 080
        uint8_t ucBuffer1E0[0x2c0];             // 1E0 not set by the constructor
        uint64_t uiUnknown4A0;                  // 4A0
        uint32_t uiUnknown4A8;                  // 4A8
        uint8_t ucBuffer4AC[0xc4];              // 4AC not set by the constructor
        __m128i kUnknown570;                    // 570
        uint8_t ucBuffer580[0x10];              // 580 not set by the constructor
        uint64_t uiUnknown590;                  // 590
        bool bUnknown598;                       // 598 tested by OcclusionBuffer::combine
        uint32_t uiUnknown59C;                  // 59C
    };
}

// src: name unknown; reasoned role (resets the aligned ImpOcclusionBuffer inside an Umbra::OcclusionBuffer to its default state)
void Umbra_OcclusionBuffer_clear(Umbra::OcclusionBuffer* pBuffer)
{
    Umbra::ImpOcclusionBuffer* pImp;
    if (pBuffer == 0)
        pImp = 0;
    else
        pImp = (Umbra::ImpOcclusionBuffer*)(((uintptr_t)pBuffer + 15) & ~(uintptr_t)15);
    *pImp = Umbra::ImpOcclusionBuffer();
}
}   // namespace ns_Umbra_OcclusionBuffer_clear

// @f4 0x1428ad7c0
struct WorkContext {
    uint8_t pad00[0x598];
    uint8_t initialized;
};

struct WorkConfig {
    uint32_t width;
    uint32_t height;
    uint32_t depth;
    uint32_t stride;
};

int Umbra_ImpOcclusionBuffer_dumpDebugBuffer(void* ctx, void* arg2, const WorkConfig* cfg);

// src: reasoned (aligned context validation and default config dispatch)
int Umbra_OcclusionBuffer_getBuffer(void* ctx, void* arg2, const WorkConfig* cfg) {
    if (ctx) {
        ctx = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(ctx) + 15) & ~static_cast<uintptr_t>(15));
    }
    if (!arg2) {
        return 4;
    }
    if (!static_cast<WorkContext*>(ctx)->initialized) {
        return 5;
    }

    WorkConfig defaultCfg;
    if (!cfg || cfg->stride == 0) {
        defaultCfg.width = 0x40;
        defaultCfg.height = 0x40;
        defaultCfg.stride = 8;
        defaultCfg.depth = 0x40;
        cfg = &defaultCfg;
    }

    return Umbra_ImpOcclusionBuffer_dumpDebugBuffer(ctx, arg2, cfg);
}

// @f4 0x1428b8290
namespace ns_Umbra_OcclusionBuffer_setCameraTransform {
namespace Umbra
{
class ImpCameraTransform;
}

struct RenderStateBlock
{
    RenderStateBlock(const Umbra::ImpCameraTransform* camera, float depth, int width, int height, int flags)
    {
        Umbra_Transformer_ctor_ImpCameraTransform(camera, depth, width, height, flags);
    }

    void Umbra_Transformer_ctor_ImpCameraTransform(const Umbra::ImpCameraTransform* camera, float depth, int width, int height, int flags);
    RenderStateBlock& operator=(const RenderStateBlock& other);

    unsigned char m_data[0x4c0];
    __m128 m_depthScale;
    unsigned char m_pad4d0[0x580 - 0x4d0];
    int m_width;
    int m_height;
    int m_flags;
    unsigned char m_pad58c[4];
};

namespace Umbra
{
class CameraTransform
{
 public:
    const ImpCameraTransform* getImp() const
    {
        return this ? (const ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    }

 private:
    unsigned char m_mem[0x1d0];
};

class ImpOcclusionBuffer
{
 public:
    RenderStateBlock m_transformer;
};

class OcclusionBuffer
{
 public:
    void setCameraTransform(const CameraTransform& camera);

 private:
    unsigned char m_mem[0x5b0];
};
}

namespace Umbra
{
// src: PDB 1.10.155 0x1428b8290 (Umbra::OcclusionBuffer::setCameraTransform)
void OcclusionBuffer::setCameraTransform(const CameraTransform& camera)
{
    ImpOcclusionBuffer* imp = !this ? 0 : (ImpOcclusionBuffer*)(((uintptr_t)this + 15) & ~(uintptr_t)15);
    RenderStateBlock& old = imp->m_transformer;
    float depth;
    _mm_store_ss(&depth, old.m_depthScale);
    int flags = old.m_flags;
    int height = old.m_height;
    RenderStateBlock transformer(camera.getImp(), depth, old.m_width, height, flags);
    imp->m_transformer = transformer;
}
}
}   // namespace ns_Umbra_OcclusionBuffer_setCameraTransform
