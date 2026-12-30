// Functions of shared/water/TESWater in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPointer.h"
#include "BSFixedString.h"
#include "types/TESWaterForm.h"
#include "types/BSWaterShaderMaterial.h"
#include "types/TESWaterDisplacement.h"

// @f4 0x1407ddf30  shared/water/TESWater.cpp:2317
struct WaterPosition {
  float x, y, z;
  WaterPosition(float x, float y, float z) : x(x), y(y), z(z) {}
  WaterPosition(const WaterPosition &p) : x(p.x), y(p.y), z(p.z) {}
  WaterPosition &operator=(const WaterPosition &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct PlayerWaterReference {
  char referenceData[0xd0];
  WaterPosition position;
};
extern PlayerWaterReference *pPlayer_2;
extern WaterPosition TESWaterDisplacement_vLastValidPosition;
struct WaterUV {
  float u, v;
  WaterUV() {}
  WaterUV(float a, float b) : u(a), v(b) {}
  WaterUV &operator=(const WaterUV &rhs) {
    u = rhs.u;
    v = rhs.v;
    return *this;
  }
};
extern WaterUV ImageSpaceEffectWaterDisplacement_fTextureOffset;
extern float TESWaterSystem_fWadingWaterQuadSize_uValue_str;

struct WaterUpdateData {
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  WaterUpdateData()
      : time(0), camera(0), flags(0x200), renderObjects(0), fadeNodeDepth(0) {}
};
struct WaterSurfaceNode;
struct WaterSurfaceMethods {
  void *sceneMethods[45];
  void (*SetAppCulled)(WaterSurfaceNode *, bool);
};
struct WaterSurfaceNode {
  WaterSurfaceMethods *methods;
  char sceneData[0x60 - 8];
  WaterPosition translation;
};
extern void NiAVObject_Update(WaterSurfaceNode *, WaterUpdateData &);
struct WaterSurface {
  char surfaceData[0x20];
  float elevation;
  unsigned material;
  unsigned char flags;
  WaterSurfaceNode *node;
};
struct WaterSystem {
  char waterState[0x60];
  WaterSurface **surfaces;
  unsigned capacity;
  unsigned allocatorState;
  unsigned count;
  char reflectionState[0xcc - 0x74];
  float distance;
};

// src: Reasoned from the player position, water surface height and shader
// texture offset.
void TESWaterSystem_UpdateWaterDisplacementGeometry(WaterSystem *water) {
  bool moved = false;
  WaterPosition current = pPlayer_2->position;
  WaterPosition previous = TESWaterDisplacement_vLastValidPosition;
  WaterUV delta(current.x - previous.x, current.y - previous.y);
  if (fabsf(delta.u) > 4.0f || fabsf(delta.v) > 4.0f) {
    moved = true;
    current.x = floorf(current.x * 0.25f) * 4.0f;
    current.y = floorf(current.y * 0.25f) * 4.0f;
    TESWaterDisplacement_vLastValidPosition = current;
  }
  for (unsigned i = 0; i < water->count; ++i) {
    WaterSurface *surface = water->surfaces[i];
    if (water->distance < 10.0f && (surface->flags & 1)) {
      surface->node->methods->SetAppCulled(surface->node, false);
      surface->flags &= 0xfe;
    }
    if (moved) {
      surface->node->translation =
          WaterPosition(current.x, current.y, surface->elevation);
      WaterUpdateData update;
      NiAVObject_Update(surface->node, update);
      float halfWidth = TESWaterSystem_fWadingWaterQuadSize_uValue_str * 0.5f;
      float minimum = -halfWidth;
      float inverseWidth = 1.0f / (halfWidth - minimum);
      WaterUV uv;
      // Texture V increases in the opposite direction from world Y.
      float normalizedV = ((current.y - previous.y) - minimum) * inverseWidth;
      normalizedV *= -1.0f;
      normalizedV += 0.5f;
      uv.v = normalizedV;
      float normalizedU = ((current.x - previous.x) - minimum) * inverseWidth;
      uv.u = normalizedU - 0.5f;
      ImageSpaceEffectWaterDisplacement_fTextureOffset = uv;
    } else {
      ImageSpaceEffectWaterDisplacement_fTextureOffset.u = ImageSpaceEffectWaterDisplacement_fTextureOffset.v = 0;
    }
  }
}

// @f4 0x1407dfdd0  shared/water/TESWater.cpp:872
namespace ns_TESWaterSystem_FindWaterReflection {
struct NiPlane {
    float x, y, z;
    float constant;
};

class TESWaterReflections {
public:
    unsigned int unk00;
    unsigned int unk04;
    unsigned int m_uiRefCount;
    unsigned int unk0C;
    unsigned int unk10;
    NiPlane plane;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int aIndex) const { return static_cast<T*>(this->data)[aIndex]; }
};

class TESWaterSystem {
public:
    void* unk00;
    BSFixedString* pTag;
    void* unk10;
    void* WaterObjects_pBuffer;
    void* unk20;
    void* unk28;
    BSTArray<TESWaterReflections*, BSTArrayHeapAllocator> reflections;

    TESWaterReflections* FindWaterReflection(const NiPlane& arPlane);
};

// src: PC_PDB_2019 0x1407dfdd0
TESWaterReflections* TESWaterSystem::FindWaterReflection(const NiPlane& arPlane)
{
    struct Index { unsigned int i; } c = { 0 };
    for (; c.i < reflections.size; ++c.i) {
        const NiPlane& p = reflections[c.i]->plane;
        if (fabsf(p.x - arPlane.x) < 0.01f && fabsf(p.y - arPlane.y) < 0.01f && fabsf(p.z - arPlane.z) < 0.01f
            && fabsf(p.constant - arPlane.constant) <= 0.01f) {
            return reflections[c.i];
        }
    }
    return 0;
}
}   // namespace ns_TESWaterSystem_FindWaterReflection

// @f4 0x1407dff90  shared/water/TESWater.cpp:922
namespace ns_TESWaterSystem_FindWaterDisplacement {



template <class T> struct HeapPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class TESWaterSystem {
public:
    TESWaterDisplacement* FindWaterDisplacement(float afHeight, const TESWaterForm* apWaterType);

    const void* const* vtable;                                       // +0x00
    BSFixedString* pTag;                                                      // +0x08
    int iAccumulationCount;                                          // +0x10
    int iGlobalGetWaterGeometryCount;                                // +0x14
    HeapPointerArray<NiPointer<void> > WaterObjects;                 // +0x18
    HeapPointerArray<NiPointer<void> > WaterReflections;             // +0x30
    HeapPointerArray<NiPointer<void> > WaterNormals;                 // +0x48
    HeapPointerArray<NiPointer<TESWaterDisplacement> > WaterDisplacements; // +0x60
};


// Returns the displacement made for this water type at (nearly) this height, if there is one.
TESWaterDisplacement* TESWaterSystem::FindWaterDisplacement(float afHeight, const TESWaterForm* apWaterType)
// src: PC_PDB_2019 0x1407dff90
{
    for (uint32_t i = 0; i < WaterDisplacements.size; ++i) {
        TESWaterDisplacement* displacement = WaterDisplacements[i];
        if (displacement->pWaterType == apWaterType && fabsf(displacement->fHeight - afHeight) <= 0.01f) {
            return WaterDisplacements[i];
        }
    }
    return 0;
}
}   // namespace ns_TESWaterSystem_FindWaterDisplacement

// @f4 0x1407e0a20  shared/water/TESWater.cpp:2486
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

void BSVisit_TraverseScenegraphGeometries_DoFadeWaterRipples(__int64, __int64);

void TESWaterSystem_ToggleWaterRipples(__int64 self, unsigned char abEnable, float afFadeAmount)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1009;
    unsigned char v1010;
    unsigned int v1011;
    float v1012;
    __int64 v1013;
    float v1014;
    float v_lh1;
    unsigned int v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1037;
    __int64 v1038;
    __int64 v1052;
    __int64 v1053;
    unsigned char v1054;
    __int64 v1068;
    __int64 v1069;
    __int64 t7;
    unsigned char t10;
    __int64 t13;
    int t15;
    unsigned char t18;
    __int64 t21;
    int t23;
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (unsigned int)((unsigned char)(abEnable));
    v1011 = (unsigned int)((unsigned int)(v1009));
    v1012 = (float)((float)(afFadeAmount));
    v1013 = (__int64)((__int64)(self));
    v1014 = (float)((float)0);
    v_lh1 = (float)0;
    if ((unsigned char)(abEnable) != (unsigned char)0) {
        if (!(v1012 <= v1014)) {
            *(unsigned char*)((char*)((__int64)(self)) + 191) = (unsigned char)((unsigned char)1);
            goto LocalL;
        }
    }
    if ((unsigned char)*(unsigned char*)((char*)((__int64)(self)) + 191) == (unsigned char)(v1011)) goto LCopy;
    *(unsigned char*)((char*)((__int64)(self)) + 191) = (unsigned char)((unsigned char)(v1011));
    v1012 = (float)(v1014);
    LocalL:;
    v1015 = (unsigned int)((unsigned int)(v1009));
    if ((unsigned int)*(int*)((char*)((__int64)(self)) + 40) > v1011) {
        do {
            v1016 = (__int64)(*(__int64*)((char*)(v1013) + 24));
            v1017 = (unsigned int)(v1015);
            v1018 = (__int64)(*(__int64*)((char*)(v1016) + (v1017)*8));
            if (v1018 != (__int64)0) {
                v1019 = (__int64)(*(__int64*)((char*)(v1018) + 40));
                v1011 = (unsigned int)(v1011 | (unsigned int)1);
                if (v1019 != (__int64)0) {
                    t7 = (__int64)((__int64)&*(int*)((char*)(v1019) + 8));
                    _InterlockedIncrement((long*)(t7));
                }
                *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1019);
                v1020 = (__int64)((__int64)&lframe + (__int64)8);
            } else {
                v1011 = (unsigned int)(v1011 | (unsigned int)2);
                *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1009);
                v1020 = (__int64)((__int64)&lframe);
            }
            v1021 = (__int64)(*(__int64*)((char*)(v1020)));
            t10 = (unsigned char)((unsigned char)(v1011) & (unsigned char)2);
            if (t10 != (unsigned char)0) {
                v1022 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
                v1011 = (unsigned int)(v1011 & (unsigned int)(-3));
                if (v1022 != (__int64)0) {
                    t13 = (__int64)((__int64)&*(int*)((char*)(v1022) + 8));
                    t15 = (int)_InterlockedDecrement((long*)(t13));
                    if (t15 == (int)0) {
                        v1023 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
                        (*(__int64*)((char*)(v1023)));
                        ((vc0*)(v1023))->s1();
                    }
                }
            }
            t18 = (unsigned char)((unsigned char)(v1011) & (unsigned char)1);
            if (t18 != (unsigned char)0) {
                v1037 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
                v1011 = (unsigned int)(v1011 & (unsigned int)(-2));
                if (v1037 != (__int64)0) {
                    t21 = (__int64)((__int64)&*(int*)((char*)(v1037) + 8));
                    t23 = (int)_InterlockedDecrement((long*)(t21));
                    if (t23 == (int)0) {
                        v1038 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
                        (*(__int64*)((char*)(v1038)));
                        ((vc1*)(v1038))->s1();
                    }
                }
            }
            if (v1021 != (__int64)0) {
                v1052 = (__int64)(*(__int64*)((char*)(v1021)));
                v1053 = (__int64)(v1021);
                v1054 = (unsigned char)((unsigned char)(v1010) == (unsigned char)0);
                ((void (*)(__int64, unsigned char))(*(__int64*)((char*)(v1052) + 360)))((__int64)(v1053), (unsigned char)(v1054));
                v1068 = (__int64)((__int64)&v_lh1);
                v1069 = (__int64)(v1021);
                v_lh1 = (float)(v1012);
                BSVisit_TraverseScenegraphGeometries_DoFadeWaterRipples((__int64)(v1069), (__int64)(v1068));
            }
            v1015 = (unsigned int)(v1015 + (unsigned int)1);
        } while (v1015 < (unsigned int)*(int*)((char*)(v1013) + 40));
    }
    LCopy:;
    return;
}
