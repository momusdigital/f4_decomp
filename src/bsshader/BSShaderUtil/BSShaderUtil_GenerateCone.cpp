#include "NiPoint2.h"
#include "NiPointer.h"
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <math.h>
#include <new>

inline void *operator new[](size_t size) {
  return MemoryManager::Instance().Allocate(size, 0, false);
}
inline void operator delete[](void *mem) {
  MemoryManager::Instance().Deallocate(mem, false);
}

extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint3 NiPoint3_UNIT_X;

class NiColorA {
public:
  float r, g, b, a;
  NiColorA() : r(0), g(0), b(0), a(0) {}
  NiColorA &operator=(const NiColorA &c) {
    r = c.r;
    g = c.g;
    b = c.b;
    a = c.a;
    return *this;
  }
};

class NiBound {
public:
  NiPoint3 center;
  union {
    float fRadius;
    int iRadius;
  };
  void ComputeFromData(int quantity, const NiPoint3 *points);
  NiBound() : center(NiPoint3_ZERO), iRadius(0) {}
  void SetCenterAndRadius(const NiPoint3 &c, float r) {
    center = c;
    fRadius = r;
  }
};

class BSTriShape;
struct NiProperty;
struct NiPropertyMethods {
  void *destructor;
  void (*deleteThis)(NiProperty *);
  void *inherited[40];
  void (*attach)(NiProperty *, BSTriShape *);
};
struct NiObjectNET {
  const NiPropertyMethods *methods;
  long refCount;
  unsigned IncRefCount() { return _InterlockedIncrement(&refCount); }
  const char *name;
  struct NiTimeController *controllers;
  struct NiExtraDataContainer *extra;
};
struct NiProperty : NiObjectNET {
  unsigned DecRefCount() {
    long *pCount = &refCount;
    unsigned count = _InterlockedDecrement(pCount);
    if (!count)
      methods->deleteThis(this);
    return count;
  }
};
class BSShaderProperty : public NiProperty {
public:
  void SetFlag(unsigned int flag, bool enable);
};
class BSEffectShaderProperty : public BSShaderProperty {};
template <class T, class Owner> struct NiTFlags {
  T flags;
  void SetField(T value, T mask, unsigned shift) {
    flags = (flags & ~mask) | ((value << shift) & mask);
  }
  void SetBit(bool enable, T mask) {
    if (enable)
      flags |= mask;
    else
      flags &= ~mask;
  }
  explicit NiTFlags(T value) : flags(value) {}
  NiTFlags &operator=(const NiTFlags &rhs) {
    flags = rhs.flags;
    return *this;
  }
};
struct NiAlphaProperty : NiProperty {
  NiTFlags<unsigned short, NiProperty> flags;
  signed char threshold;
  void SetAlphaBlending(bool enable) {
    flags.SetBit(enable, 1);
  }
  void SetSourceBlendMode(unsigned short mode) {
    flags.SetField(mode, 0x1e, 1);
  }
  void SetDestBlendMode(unsigned short mode) {
    flags.SetField(mode, 0x1e0, 5);
  }
};
extern const NiPropertyMethods NiAlphaProperty_vftable;
extern void NiObjectNET_ctor(NiProperty *);
extern BSEffectShaderProperty *BSEffectShaderProperty_ctor(void *);

struct BSTriShapeMethods {
  void *inherited[42];
  void (*attach)(BSTriShape *, NiProperty *);
};
class BSGeometry {};
class BSTriShape : public BSGeometry {
public:
  const BSTriShapeMethods *methods;
  char geometryData[0x118];
  NiBound bound;
  NiPointer<NiProperty> properties[2];
  void SetEffect(NiProperty *property) {
    if (property)
      property->methods->attach(property, this);
    properties[1] = property;
  }
};
namespace BSGraphics { namespace Utility {
BSTriShape *CreateTriShape(unsigned, unsigned short *, unsigned,
                           NiPoint3 *, NiPoint2 *, NiColorA *, NiPoint3 *,
                           NiPoint3 *, NiPoint3 *, NiColorA *, NiColorA *,
                           unsigned char *, NiColorA *, NiColorA *, float *, bool);
}}

enum ConeFace { NearCap, FarCap, SideA, SideB };
static inline int ConeIndex(ConeFace face, const int &segments, const int &segment, const int &corner) {
  int triangle = segment + face * segments;
  return triangle * 3 + corner;
}

class BSShaderUtil {
public:
  static BSGeometry *GenerateCone(float afRadiusNear, float afRadiusFar,
                                  float afLength, unsigned short aiSegments,
                                  NiColorA akConeColor, bool abWireframe);
};
// src: PC_PDB_2019 0x14281ef00
BSGeometry *BSShaderUtil::GenerateCone(float afRadiusNear, float afRadiusFar,
                                       float afLength,
                                       unsigned short aiSegments,
                                       NiColorA akConeColor, bool abWireframe) {
  unsigned short segments = (15 < aiSegments) ? 15 : aiSegments;
  unsigned short triangles = segments * 4;
  unsigned short *indices = new unsigned short[triangles * 3];
  int vertices = segments * 2 + 2;
  NiPoint3 *points = new NiPoint3[vertices];
  NiColorA *colors = new NiColorA[vertices];
  float step = 6.2831855f / segments;
  points[0] = NiPoint3_ZERO;
  points[segments + 1] = NiPoint3_UNIT_X * afLength;
  for (unsigned short i = 1; i < segments + 1; i++) {
    float angle = i * step;
    points[i] = NiPoint3(0, cosf(angle) * afRadiusNear, sinf(angle) * afRadiusNear);
    points[i + 1 + segments] = NiPoint3(afLength, cosf(angle) * afRadiusFar, sinf(angle) * afRadiusFar);
    colors[i] = akConeColor;
    colors[(size_t)segments + 1 + i] = akConeColor;
  }

  unsigned short previous = segments;
  for (unsigned short j = 0; j < segments; j++) {
    unsigned short current = j + 1;
    indices[ConeIndex(NearCap, segments, j, 0)] = 0;
    indices[ConeIndex(NearCap, segments, j, 2)] = previous;
    indices[ConeIndex(NearCap, segments, j, 1)] = current;
    indices[ConeIndex(FarCap, segments, j, 0)] = segments + 1;
    indices[ConeIndex(FarCap, segments, j, 1)] = previous + segments + 1;
    indices[ConeIndex(FarCap, segments, j, 2)] = current + segments + 1;
    indices[ConeIndex(SideA, segments, j, 0)] = current;
    indices[ConeIndex(SideA, segments, j, 2)] = previous;
    indices[ConeIndex(SideA, segments, j, 1)] = current + segments + 1;
    indices[ConeIndex(SideB, segments, j, 0)] = previous;
    indices[ConeIndex(SideB, segments, j, 1)] = current + segments + 1;
    indices[ConeIndex(SideB, segments, j, 2)] = previous + segments + 1;
    previous = current;
  }

  BSTriShape *mesh = BSGraphics::Utility::CreateTriShape(
      triangles, indices, vertices, points, 0, 0, 0, 0, 0, colors, 0, 0, 0, 0, 0, false);
  NiBound frustumbound;
  frustumbound.ComputeFromData(segments * 2, points);
  mesh->bound.SetCenterAndRadius(frustumbound.center, frustumbound.fRadius);
  delete[] points;
  delete[] colors;
  delete[] indices;

  NiAlphaProperty *alpha = static_cast<NiAlphaProperty *>(
      MemoryManager::Instance().Allocate(sizeof(NiAlphaProperty), 0, false));
  if (alpha) {
    NiObjectNET_ctor(alpha);
    alpha->methods = &NiAlphaProperty_vftable;
    alpha->flags = NiTFlags<unsigned short, NiProperty>(0xec);
    alpha->threshold = 0;
  } else {
    alpha = 0;
  }
  alpha->SetAlphaBlending(true);
  alpha->SetSourceBlendMode(6);
  alpha->SetDestBlendMode(7);
  mesh->methods->attach(mesh, alpha);

  void *storage = MemoryManager::Instance().Allocate(0x88, 0, false);
  BSEffectShaderProperty *property = storage ? BSEffectShaderProperty_ctor(storage) : 0;
  property->SetFlag(3, true);
  property->SetFlag(31, true);
  property->SetFlag(32, false);
  if (abWireframe)
    property->SetFlag(48, true);
  mesh->SetEffect(property);
  return mesh;
}
