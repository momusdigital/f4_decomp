// Functions of bsshader/ShadowSceneNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include "BSTArray.h"
#include <immintrin.h>
#include "shared/Point3.h"
#include "types/BSShaderPropertyLightData.h"

// @f4 0x142812cc0  bsshader/ShadowSceneNode.cpp:3478
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3 operator-() const
    {
        return NiPoint3(-x, -y, -z);
    }

    NiPoint3 operator+(const NiPoint3& other) const
    {
        return NiPoint3(x + other.x, y + other.y, z + other.z);
    }

    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 operator*(float scale) const
    {
        return NiPoint3(x * scale, y * scale, z * scale);
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    float Unitize()
    {
        const float length = sqrtf(x * x + y * y + z * z);
        if (length > 1e-6f) {
            const float recip = 1.0f / length;
            x *= recip;
            y *= recip;
            z *= recip;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

struct NiColor
{
    float r;
    float g;
    float b;

    NiColor(float red = 0.0f, float green = 0.0f, float blue = 0.0f)
        : r(red), g(green), b(blue) {}

    NiColor operator*(float scale) const
    {
        NiColor scaled(*this);
        scaled.r *= scale;
        scaled.g *= scale;
        scaled.b *= scale;
        return scaled;
    }
};

struct NiLight
{
    char objectHeader[0xa0];
    NiPoint3 position;
    char transformData[0x5c];
    uint8_t flags;
    char dynamicEffectData[0x23];
    NiColor diffuse;
    float radius;
    char specularData[0x8];
    float dimmer;
    char lightData[0x28];
    NiPoint3 direction;

    float AverageBrightness() const
    {
        NiColor scaled = diffuse * dimmer;
        return (scaled.r + scaled.g + scaled.b) / 3.0f;
    }

    NiPoint3 ReverseDirection() const
    {
        NiPoint3 reverse = -direction;
        reverse.Unitize();
        return reverse;
    }
};

struct BSLight
{
    char header[0xb8];
    NiLight* light;
};

// Scratch tables for light weights, normalized weights, and offsets.
extern float pfatten[100];
extern float pfscale[100];
extern NiPoint3 plightVecA[100];
extern uint32_t S107;
extern NiPoint3 NiPoint3_ZERO;

struct ShadowSceneNode
{
    char header[0x158];
    BSLight** lights;
    char lightListData[0x8];
    uint16_t lightCount;
    char sceneData[0x8e];
    BSLight* sunLight;
    char shadowData[0x18];
    NiPoint3 shadowTarget;

    void ComputeAverageLightPos(const NiPoint3& origin, const NiPoint3& facing);
};

void ShadowSceneNode::ComputeAverageLightPos(const NiPoint3& origin, const NiPoint3& facing)
{
    NiPoint3 offset = NiPoint3_ZERO;
    uint32_t count = 0;
    const NiLight* sun = sunLight->light;
    if (sun->AverageBrightness() > 0.4) {
        offset = sun->ReverseDirection();
        offset *= 1000.0f;
    } else {
        if ((S107 & 1) == 0)
            S107 |= 1;
        float baseExtent = NiPoint3_ZERO.x > NiPoint3_ZERO.y ? NiPoint3_ZERO.x : NiPoint3_ZERO.y;
        if (!(baseExtent > NiPoint3_ZERO.z))
            baseExtent = NiPoint3_ZERO.z;

        int32_t significant = 0;
        float totalWeight = 0.0f;
        const uint16_t maxLights = lightCount;
        uint16_t index = 0;
        for (BSLight* entry = maxLights != 0 ? lights[0] : 0;
             entry != 0;
             entry = (++index < maxLights) ? lights[index] : 0) {
            if (count >= 100)
                break;
            const NiLight* light = entry->light;
            if (light->flags & 1)
                continue;
            NiPoint3 delta = light->position - origin;
            NiPoint3 direction = delta;
            const float distance = direction.Unitize();
            float alignment = direction.Dot(facing);
            if (!(alignment >= 0.0f))
                alignment = 0.0f;
            const float brightness = light->AverageBrightness();
            float falloff = 1.0f - (distance - baseExtent) / light->radius;
            if (!(falloff >= 0.0f))
                falloff = 0.0f;
            else if (falloff > 1.0f)
                falloff = 1.0f;
            const float weight = falloff * alignment * brightness;
            pfatten[count] = weight;
            pfscale[count] = weight;
            if (weight > 0.01f)
                ++significant;
            totalWeight += weight;
            plightVecA[count] = delta;
            ++count;
        }

        if (significant > 0) {
            for (uint32_t i = 0; i < count; ++i) {
                const float share = pfscale[i] / totalWeight;
                if (share > 0.0f) {
                    offset += plightVecA[i] * share;
                }
            }
            if (count == 0) {
                shadowTarget = NiPoint3_ZERO;
                return;
            }
        } else {
            offset = sunLight->light->ReverseDirection();
            offset *= 1000.0f;
        }
    }
    shadowTarget = origin + offset;
}

// @f4 0x1428140d0  bsshader/ShadowSceneNode.cpp:2251
namespace ns_BoundLightRadiusTest {
struct Float4
{
    float x;
    float y;
    float z;
    float w;
};

extern uint8_t NiDirectionalLight_ms_RTTI;
extern __m128 DirectX_g_XMInfinity;

class NiLight
{
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void* GetRTTI();

    uint8_t unk08[0x98];
    Float4 m_kWorld_m_Translate;
    uint8_t unkb0[0x88];
    float m_kSpec_r;
};

static inline bool DistanceWithin(const Float4* bound, const Float4* offset, float radius, NiLight* light)
{
    __m128 constant = DirectX_g_XMInfinity;
    __m128 center = _mm_load_ps(&light->m_kWorld_m_Translate.x);
    __m128 delta = _mm_sub_ps(center, _mm_load_ps(&bound->x));
    delta = _mm_sub_ps(delta, _mm_load_ps(&offset->x));
    __m128 squared = _mm_mul_ps(delta, delta);
    __m128 temp = _mm_shuffle_ps(squared, squared, 0x66);
    squared = _mm_add_ss(squared, temp);
    temp = _mm_shuffle_ps(temp, temp, 0x55);
    squared = _mm_add_ss(squared, temp);
    squared = _mm_shuffle_ps(squared, squared, 0x00);
    __m128 root = _mm_sqrt_ps(squared);
    __m128 different = _mm_cmpneq_ps(constant, root);
    __m128 distance = _mm_and_ps(different, root);
    float d = _mm_cvtss_f32(distance) - radius;
    return d < light->m_kSpec_r;
}

// src: PC_PDB_2019 0x1428140d0
bool BoundLightRadiusTest(const Float4* aBoundCenter, float aBoundRadius, const Float4* aLightingOffset, NiLight* apLight)
{
    bool equal = apLight->GetRTTI() == &NiDirectionalLight_ms_RTTI;
    if (!equal)
        equal = DistanceWithin(aBoundCenter, aLightingOffset, aBoundRadius, apLight);
    return equal;
}
}   // namespace ns_BoundLightRadiusTest

// @f4 0x1428160a0  bsshader/ShadowSceneNode.cpp:2272
namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingT_1 {
struct __declspec(align(16)) SceneVector {
  float x, y, z;
  SceneVector(float a, float b, float c) : x(a), y(b), z(c) {}
  SceneVector(const Point3 &point) : x(point.x), y(point.y), z(point.z) {}
  SceneVector(__m128 value) { _mm_store_ps(&x, value); }
  operator __m128() const { return _mm_load_ps(&x); }
};
struct SceneType;
extern SceneType NiDirectionalLight_ms_RTTI;
extern const __m128 DirectX_g_XMInfinity;
struct LightBase { virtual void destroy() = 0; };
struct NiLight : LightBase {
  virtual void release() = 0;
  virtual SceneType *type() const = 0;
  char transformState[0x98];
  __m128 position;
  char lightState[0x88];
  float m_kSpec_r;
};
struct BSLight {
  virtual void destroy() = 0;
  virtual void release() = 0;
  virtual void update() = 0;
  virtual bool disabled() const = 0;
  void retain() { _InterlockedIncrement(&m_uiRefCount); }
  void drop() {
    long count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      release();
  }
  long m_uiRefCount;
  char lightState[0xb8 - 0xc];
  NiLight *spLight;
};
template <class T> struct LightIterator {
  T *current;
  LightIterator(T *value) : current(value) {}

  LightIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const LightIterator &other) const {
    return current != other.current;
  }
  T operator*() const { return *current; }
};
template <class T> struct SceneList : BSTArrayHeapAllocator, BSTArrayBase {
  typedef LightIterator<T> iterator;
  T *entries() const { return static_cast<T *>(data); }
  bool empty() const { return size == 0; }
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
};
typedef SceneList<BSLight *> LightList;
// src: Public fade-node layout identifies the world bound and light list.
struct BSFadeNode {
  char nodeState[0xb0];
  Point3 center;
  float m_kWorldBound_m_fRadius;
  char renderState[0x108 - 0xc0];
  unsigned __int64 m_uFlags;
  char lightingState[0x140 - 0x110];
  BSShaderPropertyLightData kLightData;
};
struct ShadowSceneNode {
  char nodeState[0x158];
  LightList lights;
  char viewState[0x300 - 0x158 - sizeof(LightList)];
  Point3 origin;
};
struct BSMultiBoundRoom {
  char nodeState[0x198];
  LightList lights;
};
struct BSPortalSharedNode {
  char nodeState[0x140];
  LightList lights;
};
extern void BSShaderPropertyLightData_FenceAllLights(BSShaderPropertyLightData *);
extern void BSShaderPropertyLightData_RemoveFencedLights(BSShaderPropertyLightData *, BSFadeNode *);
extern bool BSDynamicObjectQueryManager_QEnabled();
extern bool BSDynamicObjectQueryManager_QActive();
extern void BSDynamicObjectQueryManager_RemoveFencedLights(BSFadeNode *);
extern void AddFadeNodeHelper_1(BSLight *, BSFadeNode *);

static inline float lightDistance(__m128 delta) {
  __m128 square = _mm_mul_ps(delta, delta);
  __m128 zy = _mm_shuffle_ps(square, square, 0x66);
  square = _mm_add_ss(square, zy);
  zy = _mm_shuffle_ps(zy, zy, 0x55);
  __m128 sum = _mm_add_ss(square, zy);
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
}

static inline bool inLightRange(const NiLight *light,
                                const SceneVector &center,
                                const SceneVector &origin, float radius) {
  bool inRange = light->type() == &NiDirectionalLight_ms_RTTI;
  if (!inRange) {
    SceneVector delta(_mm_sub_ps(_mm_sub_ps(light->position, center), origin));
    inRange = lightDistance(delta) - radius < light->m_kSpec_r;
  }
  return inRange;
}

bool ShadowSceneNode_UpdateQueuedObjectLightingT_1(BSFadeNode *apFadeNode, ShadowSceneNode *apSceneNode, BSMultiBoundRoom *apRoom,
                   BSPortalSharedNode *apPortal) {
  if (apFadeNode) {
    BSShaderPropertyLightData_FenceAllLights(&apFadeNode->kLightData);
    SceneVector boundCenter(apFadeNode->center);
    float m_kWorldBound_m_fRadius = apFadeNode->m_kWorldBound_m_fRadius;
    SceneVector lightingOffset(apSceneNode->origin.x, apSceneNode->origin.y, apSceneNode->origin.z);
    if (apRoom) {
      for (BSLight *entry : apRoom->lights) {
        if (entry && !entry->disabled()) {
          NiLight *light = entry->spLight;
          if (inLightRange(light, boundCenter, lightingOffset, m_kWorldBound_m_fRadius))
            AddFadeNodeHelper_1(entry, apFadeNode);
        }
      }
    } else if (apPortal) {
      for (BSLight *entry : apPortal->lights) {
        if (entry && !entry->disabled()) {
          NiLight *light = entry->spLight;
          if (inLightRange(light, boundCenter, lightingOffset, m_kWorldBound_m_fRadius))
            AddFadeNodeHelper_1(entry, apFadeNode);
        }
      }
    } else {
      for (BSLight *entry : apSceneNode->lights) {
        if (entry) {
          entry->retain();
          if (!entry->disabled()) {
            NiLight *light = entry->spLight;
            if (inLightRange(light, boundCenter, lightingOffset, m_kWorldBound_m_fRadius))
              AddFadeNodeHelper_1(entry, apFadeNode);
          }
          entry->drop();
        }
      }
    }
    if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive())
      BSDynamicObjectQueryManager_RemoveFencedLights(apFadeNode);
    else
      BSShaderPropertyLightData_RemoveFencedLights(&apFadeNode->kLightData, apFadeNode);
    apFadeNode->m_uFlags |= 0x40000000;
  }
  return true;
}
}   // namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingT_1

// @f4 0x142816460  bsshader/ShadowSceneNode.cpp:2272
namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingT_0 {
struct __declspec(align(16)) SceneVector {
  float x, y, z;
  SceneVector(float a, float b, float c) : x(a), y(b), z(c) {}
  SceneVector(const Point3 &point) : x(point.x), y(point.y), z(point.z) {}
  SceneVector(__m128 value) { _mm_store_ps(&x, value); }
  operator __m128() const { return _mm_load_ps(&x); }
};
struct SceneType;
extern SceneType NiDirectionalLight_ms_RTTI;
extern const __m128 DirectX_g_XMInfinity;
struct LightBase { virtual void destroy() = 0; };
struct NiLight : LightBase {
  virtual void release() = 0;
  virtual SceneType *type() const = 0;
  char transformState[0x98];
  __m128 position;
  char lightState[0x88];
  float m_kSpec_r;
};
struct BSLight {
  virtual void destroy() = 0;
  virtual void release() = 0;
  virtual void update() = 0;
  virtual bool disabled() const = 0;
  void retain() { _InterlockedIncrement(&m_uiRefCount); }
  void drop() {
    long count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      release();
  }
  long m_uiRefCount;
  char lightState[0xb8 - 0xc];
  NiLight *spLight;
};
template <class T> struct LightIterator {
  T *current;
  LightIterator(T *value) : current(value) {}

  LightIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const LightIterator &other) const {
    return current != other.current;
  }
  T operator*() const { return *current; }
};
template <class T> struct SceneList : BSTArrayHeapAllocator, BSTArrayBase {
  typedef LightIterator<T> iterator;
  T *entries() const { return static_cast<T *>(data); }
  bool empty() const { return size == 0; }
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
};
typedef SceneList<BSLight *> LightList;
// src: Public fade-node layout identifies the world bound and light list.
struct BSFadeNode {
  char nodeState[0xb0];
  Point3 center;
  float m_kWorldBound_m_fRadius;
  char renderState[0x108 - 0xc0];
  unsigned __int64 m_uFlags;
  char lightingState[0x140 - 0x110];
  BSShaderPropertyLightData kLightData;
};
struct ShadowSceneNode {
  char nodeState[0x158];
  LightList lights;
  char viewState[0x300 - 0x158 - sizeof(LightList)];
  Point3 origin;
};
struct BSMultiBoundRoom {
  char nodeState[0x198];
  LightList lights;
};
struct BSPortalSharedNode {
  char nodeState[0x140];
  LightList lights;
};
extern void BSShaderPropertyLightData_FenceAllLights(BSShaderPropertyLightData *);
extern void BSShaderPropertyLightData_RemoveFencedLights(BSShaderPropertyLightData *, BSFadeNode *);
extern bool BSDynamicObjectQueryManager_QEnabled();
extern bool BSDynamicObjectQueryManager_QActive();
extern void BSDynamicObjectQueryManager_RemoveFencedLights(BSFadeNode *);
extern void AddFadeNodeHelper_0(BSLight *, BSFadeNode *);

static inline float lightDistance(__m128 delta) {
  __m128 square = _mm_mul_ps(delta, delta);
  __m128 zy = _mm_shuffle_ps(square, square, 0x66);
  square = _mm_add_ss(square, zy);
  zy = _mm_shuffle_ps(zy, zy, 0x55);
  __m128 sum = _mm_add_ss(square, zy);
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
}

static inline bool inLightRange(const NiLight *light,
                                const SceneVector &center,
                                const SceneVector &origin, float radius) {
  bool inRange = light->type() == &NiDirectionalLight_ms_RTTI;
  if (!inRange) {
    SceneVector delta(_mm_sub_ps(_mm_sub_ps(light->position, center), origin));
    inRange = lightDistance(delta) - radius < light->m_kSpec_r;
  }
  return inRange;
}

bool ShadowSceneNode_UpdateQueuedObjectLightingT_0(BSFadeNode *apFadeNode, ShadowSceneNode *apSceneNode, BSMultiBoundRoom *apRoom,
                   BSPortalSharedNode *apPortal) {
  if (apFadeNode) {
    BSShaderPropertyLightData_FenceAllLights(&apFadeNode->kLightData);
    SceneVector boundCenter(apFadeNode->center);
    float m_kWorldBound_m_fRadius = apFadeNode->m_kWorldBound_m_fRadius;
    SceneVector lightingOffset(apSceneNode->origin.x, apSceneNode->origin.y, apSceneNode->origin.z);
    if (apRoom) {
      for (BSLight *entry : apRoom->lights) {
        if (entry && !entry->disabled()) {
          NiLight *light = entry->spLight;
          if (inLightRange(light, boundCenter, lightingOffset, m_kWorldBound_m_fRadius))
            AddFadeNodeHelper_0(entry, apFadeNode);
        }
      }
    } else if (apPortal) {
      for (BSLight *entry : apPortal->lights) {
        if (entry && !entry->disabled()) {
          NiLight *light = entry->spLight;
          if (inLightRange(light, boundCenter, lightingOffset, m_kWorldBound_m_fRadius))
            AddFadeNodeHelper_0(entry, apFadeNode);
        }
      }
    } else {
      for (BSLight *entry : apSceneNode->lights) {
        if (entry) {
          entry->retain();
          if (!entry->disabled()) {
            NiLight *light = entry->spLight;
            if (inLightRange(light, boundCenter, lightingOffset, m_kWorldBound_m_fRadius))
              AddFadeNodeHelper_0(entry, apFadeNode);
          }
          entry->drop();
        }
      }
    }
    if (BSDynamicObjectQueryManager_QEnabled() && BSDynamicObjectQueryManager_QActive())
      BSDynamicObjectQueryManager_RemoveFencedLights(apFadeNode);
    else
      BSShaderPropertyLightData_RemoveFencedLights(&apFadeNode->kLightData, apFadeNode);
    apFadeNode->m_uFlags |= 0x40000000;
  }
  return true;
}
}   // namespace ns_ShadowSceneNode_UpdateQueuedObjectLightingT_0
