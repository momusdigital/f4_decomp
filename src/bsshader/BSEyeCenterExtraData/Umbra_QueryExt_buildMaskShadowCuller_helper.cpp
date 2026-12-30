#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <string.h>
#include <new>
#include <xmmintrin.h>

struct FrustumMatrix;
struct Plane;

struct Vector4
{
    Vector4() : x(0.f), y(0.f), z(0.f), w(0.f) {}
    float x, y, z, w;
};

void UmbraMatrix4x4SetIdentity(float* m);
void ExtractCameraFrustumPlanes(const FrustumMatrix& matrix, Plane* planes, bool* ok);

class Transformer
{
public:
    void init(Vector4* planes, int numPlanes);

    __m128 m_worldToClipRows[4];
    __m128 m_clipToWorldRows[4];
    __m128 m_planes[22];
    __m128 m_planeMasks[22];
    __m128 m_edges[22];
    float m_cameraPos[3];
    float m_nearDistance;
    __m128 m_boundsMin;
    __m128 m_boundsMax;
    __m128 m_frustumData[11];
    int m_viewportWidth;
    int m_viewportHeight;
    int m_transformFlags;
    int m_planeCount;
};

namespace Umbra {

typedef __m128 SIMDRegister;

template<class Impl, class Storage>
Impl* implementation(Storage* storage)
{
    if (!storage)
        return 0;
    const uintptr_t mask = __alignof(Impl) - 1;
    return reinterpret_cast<Impl*>((reinterpret_cast<uintptr_t>(storage) + mask) & ~mask);
}

template<class T> inline const T& min2(const T& a, const T& b) { return (a <= b) ? a : b; }
template<class T> inline const T& max2(const T& a, const T& b) { return (a >= b) ? a : b; }

class Vector3
{
public:
    Vector3() {}
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector3(const Vector3& o)
    {
        const float vx = o.x;
        const float vy = o.y;
        const float vz = o.z;
        x = vx;
        y = vy;
        z = vz;
    }
    Vector3 operator+(const Vector3& o) const { return Vector3(x + o.x, y + o.y, z + o.z); }
    Vector3 operator-(const Vector3& o) const { return Vector3(x - o.x, y - o.y, z - o.z); }
    Vector3 operator-() const { return Vector3(-x, -y, -z); }
    Vector3 operator*(float s) const { return Vector3(x * s, y * s, z * s); }
    float length() const { return sqrtf(x * x + y * y + z * z); }
    float x, y, z;
};

inline float dot(const Vector3& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vector3 normalize(const Vector3& v)
{
    float s = 1.0f / v.length();
    return Vector3(v.x * s, v.y * s, v.z * s);
}
inline Vector3 min(const Vector3& a, const Vector3& b) { return Vector3(min2(a.x, b.x), min2(a.y, b.y), min2(a.z, b.z)); }
inline Vector3 max(const Vector3& a, const Vector3& b) { return Vector3(max2(a.x, b.x), max2(a.y, b.y), max2(a.z, b.z)); }

class Vector4
{
public:
    Vector4() : x(0.f), y(0.f), z(0.f), w(0.f) {}
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
    Vector4(const Vector4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Vector4 operator-() const { return Vector4(-x, -y, -z, -w); }
    Vector3 xyz() const { return Vector3(x, y, z); }
    float x, y, z, w;
};

class Matrix4x4
{
public:
    Matrix4x4() { UmbraMatrix4x4SetIdentity(&m[0][0]); }
    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* dst = &m[0][0];
        const float* src = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            dst[i] = src[i];
        return *this;
    }
    Vector3 transformDivByW(const Vector3& v) const
    {
        double w = 1.0 / (double)(v.x * m[3][0] + v.y * m[3][1] + v.z * m[3][2] + m[3][3]);
        return Vector3((float)((v.x * m[0][0] + v.y * m[0][1] + v.z * m[0][2] + m[0][3]) * w),
                       (float)((v.x * m[1][0] + v.y * m[1][1] + v.z * m[1][2] + m[1][3]) * w),
                       (float)((v.x * m[2][0] + v.y * m[2][1] + v.z * m[2][2] + m[2][3]) * w));
    }
    float m[4][4];
};

class AABB
{
public:
    AABB() : mn(FLT_MAX, FLT_MAX, FLT_MAX), mx(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    void set(const Vector3& lower, const Vector3& upper) { mn = lower; mx = upper; }
    bool isOK() const { return mn.x <= mx.x && mn.y <= mx.y && mn.z <= mx.z; }
    Vector3 mn;
    Vector3 mx;
};

class ImpCameraTransform
{
public:
    ImpCameraTransform();
    void update();
    const Matrix4x4& getWorldToClip()
    {
        if (m_dirty)
            update();
        return m_worldToClip;
    }

    Matrix4x4 m_worldToClip;
    Matrix4x4 m_cameraToWorld;
    Matrix4x4 m_projection;
    Matrix4x4 m_worldToCamera;
    Matrix4x4 m_clipToWorld;
    Vector3 m_position;
    float m_positionW;
    int m_projectionType;
    Matrix4x4 m_cameraToWorldInput;
    float m_frustumLeft;
    float m_frustumRight;
    float m_frustumTop;
    float m_frustumBottom;
    float m_nearPlane;
    float m_farPlane;
    int m_properties;
    int m_matrixFormat;
    bool m_dirty;
};

class CameraTransform
{
public:
    CameraTransform() { new (implementation<ImpCameraTransform>(this)) ImpCameraTransform(); }
    unsigned int m_mem[128];
};

class Transformer
{
public:
    SIMDRegister m_rows[89];
};

class ImpTome
{
public:
    unsigned int m_magic;
    unsigned int m_version;
    unsigned int m_size;
    unsigned int m_hash;
    unsigned int m_flags;
    AABB m_bounds;
    unsigned int m_treeBits;
    unsigned int m_objectDataOffset;
    unsigned int m_userIDOffset;
    unsigned int m_tileSize;
    unsigned int m_tileCount;
    int m_numObjects;
};

struct QueryState
{
    const ImpTome* root;
};

class Query
{
public:
    enum ErrorCode
    {
        ERROR_OK = 0,
        ERROR_INVALID_INPUT = 3,
        ERROR_NO_TOME = 6,
        ERROR_NO_OUTPUT_BUFFER = 7
    };
    enum DebugFlags
    {
        DEBUGFLAG_VIEW_FRUSTUM = 0x20
    };
};

struct StackAlloc
{
    StackAlloc* parent;
    void* begin;
    void* end;
    void* current;
    size_t available;
};

class QueryContext
{
public:
    QueryContext(QueryState* state, unsigned int flags);
    ~QueryContext();
    void visualizeFrustum(const Transformer& transformer, Vector4 color);

    QueryState* state;
    StackAlloc allocator;
    int queryStatus;
    Query::ErrorCode error;
    unsigned int flags;
    void* mappedTome;
    int tomeIndex;
    int tomeGeneration;
    int firstTag;
    int nextTag;
    unsigned int savedMxcsr;
    void* debugRenderer;
    void* scratchData;
};

class ImpOcclusionBuffer
{
public:
    Matrix4x4 m_worldToClip;
    SIMDRegister m_tiles[70];
    Vector3 m_cameraPos;
    float m_nearDistance;
    SIMDRegister m_depthData[14];
    const void* m_buffer;
    bool m_valid;
    float m_farDepth;
};

class OcclusionBuffer;
class IndexList;

struct ImpIndexList
{
    int* m_list;
};

class ImpVisibility
{
public:
    IndexList* m_objects;
    IndexList* m_clusters;
    OcclusionBuffer* m_outputBuffer;
    void* m_outputClusters;
    void* m_outputGates;
    void* m_outputVolumes;
    const unsigned int* m_objectVisibility;
};

class Visibility;

struct ObjectMask
{
    unsigned int m_words[0x72c];
    void clear(int numObjects)
    {
        memset(m_words, 0, ((numObjects + 31) >> 5) * sizeof(unsigned int));
    }
    void setBit(int index)
    {
        m_words[index >> 5] |= 1 << (index & 31);
    }
};

class ReceiverMaskCuller
{
public:
    void addAABB(const Vector3& mn, const Vector3& mx);

    Matrix4x4 m_worldToLight;
    Matrix4x4 m_lightToGrid;
    Matrix4x4 m_worldToGrid;
    SIMDRegister m_gridScale;
    SIMDRegister m_gridMax;
    SIMDRegister m_depthScale;
    unsigned short m_depth[0x4000];
    SIMDRegister m_farPlaneMask;
    SIMDRegister m_farPlane;
    ::Transformer m_volume;
    Vector3 m_cameraPos;
    Vector3 m_lightDir;
    bool m_useDepth;
    bool m_hasFarPlane;
    bool m_useObjectMask;
    int m_flags;
    int m_numCascades;
    Transformer m_cascades[8];
    ObjectMask m_objectMask;
};

class ShadowUtils
{
public:
    static void getWorldToLightMatrix(Matrix4x4& out, const Matrix4x4& worldToClip, const Vector3& lightDir);
    static void getLightSpaceAABB(AABB& out, const Matrix4x4& worldToLight, const Vector4* const planes, const AABB& bounds);
    static void getShadowClipPlanes(const Vector3& lightDir, Vector4* const frustumPlanes, Vector4* const clipPlanes, int& numClipPlanes);
};

class QueryExt : public Query
{
public:
    ErrorCode queryShadowCullerInternal(ReceiverMaskCuller* culler, const Visibility* visibility, const CameraTransform* camera,
                                        const Vector3& lightDir, const AABB* receivers, int numReceivers, const float* maxDistance,
                                        int flags, const CameraTransform* cascades, int numCascades);
};

} // namespace Umbra

bool Umbra_ImpShadowCuller_initCascades(Umbra::ReceiverMaskCuller* culler, const Umbra::CameraTransform* cascades, int numCascades);
Umbra::Matrix4x4* Umbra_Matrix4x4_invert(Umbra::Matrix4x4& out, const Umbra::Matrix4x4& in);
void Umbra_ShadowUtils_getOrthoProjection_Vector3(Umbra::Matrix4x4& out, const Umbra::AABB& bounds, const Umbra::Vector3& eye);
Umbra::Matrix4x4 Umbra_operator_mul_Matrix4x4(const Umbra::Matrix4x4& a, const Umbra::Matrix4x4& b);
void Umbra_Transformer_ctor_ImpCameraTransform(Umbra::Transformer* transformer, const Umbra::ImpCameraTransform* camera, float nearDepth, int a, int b, int c);
void Umbra_ReceiverMaskCuller_init(Umbra::ReceiverMaskCuller* culler, const Umbra::Vector3& bounds, const Umbra::Matrix4x4& worldToClip,
                   const Umbra::Matrix4x4& clipToWorld, const Umbra::Matrix4x4& worldToLight,
                   const Umbra::ImpOcclusionBuffer* buffer, float farDepth);
int Umbra_IndexList_getSize(const Umbra::IndexList* list);

namespace Umbra {

// src: reasoned from Umbra::QueryExt shadow-culler callers (0x1428aa810, 0x1428aa8e0) and Umbra::ReceiverMaskCuller / Umbra::ShadowUtils callees.
Query::ErrorCode QueryExt::queryShadowCullerInternal(ReceiverMaskCuller* culler, const Visibility* visibility,
                                                     const CameraTransform* camera, const Vector3& lightDir,
                                                     const AABB* receivers, int numReceivers, const float* maxDistance,
                                                     int flags, const CameraTransform* cascades, int numCascades)
{
    QueryContext context(implementation<QueryState>(this), 0);
    ErrorCode err = ERROR_OK;
    do
    {
        if (!context.state->root)
        {
            err = ERROR_NO_TOME;
            break;
        }
        if ((unsigned int)numCascades <= 8 && (cascades || numCascades <= 0) && Umbra_ImpShadowCuller_initCascades(culler, cascades, numCascades))
        {
            if (flags & DEBUGFLAG_VIEW_FRUSTUM)
            {
                for (int i = 0; i < culler->m_numCascades; i++)
                    context.visualizeFrustum(culler->m_cascades[i], Vector4(1.f, 1.f, 0.f, 1.f));
            }

            culler->m_flags = flags;
            culler->m_lightDir = lightDir;

            const ImpVisibility* vis = implementation<const ImpVisibility>(visibility);
            Matrix4x4 worldToClip;
            Matrix4x4 clipToWorld;
            float maxDist = maxDistance ? *maxDistance : FLT_MAX;
            Vector3 cameraPos;
            if (vis)
            {
                if (!vis->m_outputBuffer)
                {
                    err = ERROR_NO_OUTPUT_BUFFER;
                    break;
                }
                const ImpOcclusionBuffer* buffer = implementation<const ImpOcclusionBuffer>(vis->m_outputBuffer);
                if (!buffer->m_valid)
                {
                    err = ERROR_NO_OUTPUT_BUFFER;
                    break;
                }
                if (!buffer->m_buffer)
                {
                    err = ERROR_NO_OUTPUT_BUFFER;
                    break;
                }
                worldToClip = buffer->m_worldToClip;
                cameraPos = buffer->m_cameraPos;
                Umbra_Matrix4x4_invert(clipToWorld, worldToClip);
                Vector3 farPoint = clipToWorld.transformDivByW(Vector3(0.f, 0.f, buffer->m_farDepth));
                Vector3 toFar = farPoint - cameraPos;
                float farDist = sqrtf(toFar.x * toFar.x + toFar.y * toFar.y + toFar.z * toFar.z);
                maxDist = min2(farDist, maxDist);
            }
            else
            {
                worldToClip = implementation<ImpCameraTransform>(camera)->getWorldToClip();
                cameraPos = implementation<ImpCameraTransform>(camera)->m_position;
                Umbra_Matrix4x4_invert(clipToWorld, worldToClip);
            }

            Vector3 dir = normalize(lightDir);
            Matrix4x4 worldToLight;
            AABB lightBounds;
            bool planesOk = true;
            Vector4 planes[6];
            ExtractCameraFrustumPlanes(reinterpret_cast<const FrustumMatrix&>(worldToClip), reinterpret_cast<Plane*>(planes), &planesOk);

            float farDepth = 1.0f;
            if (maxDist < FLT_MAX)
            {
                if (!planesOk)
                    planes[1] = -planes[0];
                Vector3 farNormal = planes[1].xyz();
                Vector3 farPoint = cameraPos + (-farNormal) * maxDist;
                planes[1].w = -dot(farNormal, farPoint);
                culler->m_hasFarPlane = true;

                Vector3 viewDir = planes[0].xyz();
                double lenSq = viewDir.x * viewDir.x + viewDir.y * viewDir.y + viewDir.z * viewDir.z;
                if (lenSq != 0.0)
                {
                    double scale = 1.0 / sqrt(lenSq);
                    viewDir.x = (float)(viewDir.x * scale);
                    viewDir.y = (float)(viewDir.y * scale);
                    viewDir.z = (float)(viewDir.z * scale);
                }
                farDepth = worldToClip.transformDivByW(cameraPos + viewDir * maxDist).z;
            }
            else if (!planesOk)
            {
                err = ERROR_INVALID_INPUT;
                break;
            }

            ::Vector4 clipPlanes[16];
            int numClipPlanes = 0;
            ShadowUtils::getShadowClipPlanes(dir, planes, reinterpret_cast<Vector4*>(clipPlanes), numClipPlanes);
            culler->m_volume.init(clipPlanes, numClipPlanes);
            culler->m_farPlane = _mm_load_ps(&planes[1].x);
            culler->m_farPlaneMask = _mm_cmplt_ps(_mm_setzero_ps(), _mm_load_ps(&planes[1].x));
            culler->m_cameraPos = cameraPos;

            if (!vis)
                return ERROR_OK;

            AABB sceneBounds;
            Vector3 mn = context.state->root->m_bounds.mn;
            Vector3 mx = context.state->root->m_bounds.mx;
            for (int i = 0; i < numReceivers; i++)
            {
                mn = min(mn, receivers[i].mn);
                mx = max(mx, receivers[i].mx);
            }
            sceneBounds.set(mn, mx);
            if (!sceneBounds.isOK())
                return ERROR_OK;

            Matrix4x4 lightMatrix;
            Matrix4x4 lightProjection;
            ShadowUtils::getWorldToLightMatrix(worldToLight, worldToClip, lightDir);
            ShadowUtils::getLightSpaceAABB(lightBounds, worldToLight, planes, sceneBounds);
            if (lightBounds.mn.x >= lightBounds.mx.x || lightBounds.mn.y >= lightBounds.mx.y || lightBounds.mn.z >= lightBounds.mx.z)
                return ERROR_OK;
            Umbra_ShadowUtils_getOrthoProjection_Vector3(lightProjection, lightBounds, lightBounds.mx);
            lightMatrix = Umbra_operator_mul_Matrix4x4(worldToLight, lightProjection);

            if (flags & DEBUGFLAG_VIEW_FRUSTUM)
            {
                CameraTransform lightCamera;
                ImpCameraTransform* imp = implementation<ImpCameraTransform>(&lightCamera);
                imp->m_matrixFormat = 1;
                imp->m_worldToClip = lightMatrix;
                for (int j = 0; j < 4; j++)
                    imp->m_worldToClip.m[2][j] = (imp->m_worldToClip.m[2][j] + imp->m_worldToClip.m[3][j]) * 0.5f;
                imp->m_position = Vector3(0.f, 0.f, 0.f);
                imp->m_dirty = false;
                imp->m_projectionType = 1;
                Transformer transformer;
                Umbra_Transformer_ctor_ImpCameraTransform(&transformer, imp, 0.f, 0, 1, 0);
                context.visualizeFrustum(transformer, Vector4(1.f, 0.f, 1.f, 1.f));
            }

            Umbra_ReceiverMaskCuller_init(culler, Vector3(), worldToClip, clipToWorld, lightMatrix,
                          implementation<const ImpOcclusionBuffer>(vis->m_outputBuffer), farDepth);
            culler->m_useDepth = true;
            for (int i = 0; i < numReceivers; i++)
                culler->addAABB(receivers[i].mn, receivers[i].mx);

            if (vis->m_objectVisibility)
            {
                const ImpTome* tome = context.state->root;
                if (!(culler->m_useObjectMask = (tome->m_numObjects <= 0xe580)))
                    return ERROR_OK;
                unsigned int* mask = culler->m_objectMask.m_words;
                memcpy(mask, vis->m_objectVisibility, ((tome->m_numObjects + 31) >> 5) * sizeof(unsigned int));
            }
            else if (vis->m_objects)
            {
                const ImpTome* tome = context.state->root;
                if (!(culler->m_useObjectMask = (tome->m_numObjects <= 0xe580)))
                    return ERROR_OK;
                culler->m_objectMask.clear(tome->m_numObjects);
                const int* list = implementation<ImpIndexList>(vis->m_objects)->m_list;
                int count = Umbra_IndexList_getSize(vis->m_objects);
                for (int i = 0; i < count; i++)
                    culler->m_objectMask.setBit(list[i]);
            }
            return ERROR_OK;
        }
        err = ERROR_INVALID_INPUT;
    } while (0);
    return err;
}

} // namespace Umbra
