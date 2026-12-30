#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "BSPointerHandle.h"
#include "NiMatrix3.h"
#include "TESObjectREFR.h"

extern const NiPoint3 NiPoint3_ZERO;
extern const float fCombatAreaHoldPositionMinimumRadius_uValue_str, fCombatAreaHoldPositionMinimumHeight_uValue_str;
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType, CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;
namespace CombatMathUtilities {
struct Shape {
  unsigned short usID;
  unsigned char ucType, Flags;
  Shape(unsigned char type) : usID(0), ucType(type), Flags(0) {}
};

struct Sphere : Shape {
  NiPoint3 Center;
  float fRadius;
  Sphere(const NiPoint3 &p, float radius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), Center(p), fRadius(radius) {}
};

struct Box : Shape {
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
  Box(const NiMatrix3 &orientation, const NiPoint3 &center, float x, float y, float z)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType), Orientation(orientation), Center(center), HalfExtents(x, y, z) {}
};

struct GenericShape {
  unsigned char pBuffer[160];
  GenericShape() { pBuffer[offsetof(Shape, ucType)] = 255; }
  template <class S> void set(const S &shape) { memcpy_s(pBuffer, sizeof(pBuffer), &shape, sizeof(shape)); }
};
} // namespace CombatMathUtilities

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
extern const Handle BSUntypedPointerHandle_21_5_hNull;
class BGSPrimitive {
public:
  virtual ~BGSPrimitive();
  enum PRIMITIVE_TYPE { kBox = 1, kSphere = 2 };
  PRIMITIVE_TYPE eType;
  NiPoint3 Radii;
};
class ExtraDataList {
public:
  BGSPrimitive *GetPrimitive() const;
};
// GetHandle takes this before the handle return buffer. The shared base omits the member.
class AreaReference : public TESObjectREFR {
public:
  Handle TESObjectREFR_GetHandle();
};
// The reference is the first argument for both member calls.
extern NiMatrix3 &TESObjectREFR_GetOrientation(const TESObjectREFR *, NiMatrix3 &);
extern TESForm *TESObjectREFR_GetSpace(const TESObjectREFR *);
// CreateHandle takes the reference after the hidden result pointer.
extern Handle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *);
template <class T> class NiPointer {
public:
  T *m_pObject;

  explicit NiPointer(const Handle &ref);
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *obj) {
    if (m_pObject != obj) {
      T *old = m_pObject;
      if (obj)
        obj->IncRefCount();
      m_pObject = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};
struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle entry stores the base pointer of the reference that supplies GetHandle.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle &aHandle, NiPointer<AreaReference> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<AreaReference *>(entry.object);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

template <class T> NiPointer<T>::NiPointer(const Handle &ref) : m_pObject(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ref, *this); }
static inline Handle handleFor(TESObjectREFR *ref) {
  if (ref && !(ref->m_uiRefCount & 0x3ff))
    return BSUntypedPointerHandle_21_5_hNull;
  return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
}
struct WorldLocation {
  NiPoint3 position;
  TESForm *space;
  WorldLocation() : position(NiPoint3_ZERO), space(0) {}
};
class IAIWorldLocation {
public:
  struct Methods {
    void *locationMethods[11];
    float (*radius)(const IAIWorldLocation *);
    void *targetMethods[4];
    bool (*worldLocation)(const IAIWorldLocation *, WorldLocation &);
    void *update;
    Handle (IAIWorldLocation::*reference)() const;
  };
  Methods *methods;
};
struct CombatAreaHoldPosition {
  struct Area {
    CombatMathUtilities::GenericShape Shape;
    TESForm *pSpace;
    Handle hRef;
    Area(const IAIWorldLocation *apWorldLocation);
  };
};
static inline float minimumExtent(float value, float minimum) { return value > minimum ? value : minimum; }
// src: PC_PDB_2019 0x140ffc6f0
CombatAreaHoldPosition::Area::Area(const IAIWorldLocation *apWorldLocation) : pSpace(0) {
  if (!apWorldLocation)
    return;
  WorldLocation worldLoc;

  NiPointer<AreaReference> spref((apWorldLocation->*apWorldLocation->methods->reference)());
  BGSPrimitive *primitive = spref ? spref->spExtraList.pPtr->GetPrimitive() : 0;
  if (primitive) {
    switch (primitive->eType) {
    case BGSPrimitive::kBox: {
      NiMatrix3 orientation;
      Shape.set(CombatMathUtilities::Box(TESObjectREFR_GetOrientation(spref, orientation), spref->data.Location,
                                         minimumExtent(primitive->Radii.x, fCombatAreaHoldPositionMinimumRadius_uValue_str),
                                         minimumExtent(primitive->Radii.y, fCombatAreaHoldPositionMinimumRadius_uValue_str),
                                         minimumExtent(primitive->Radii.z, fCombatAreaHoldPositionMinimumHeight_uValue_str)));
      break;
    }
    case BGSPrimitive::kSphere:
      Shape.set(CombatMathUtilities::Sphere(spref->data.Location,
                                            minimumExtent(primitive->Radii.x, fCombatAreaHoldPositionMinimumRadius_uValue_str)));
      break;
    }
    pSpace = TESObjectREFR_GetSpace(spref);
    hRef = spref->TESObjectREFR_GetHandle();
  } else if (apWorldLocation->methods->worldLocation(apWorldLocation, worldLoc)) {
    Shape.set(CombatMathUtilities::Sphere(
        worldLoc.position, minimumExtent(apWorldLocation->methods->radius(apWorldLocation), fCombatAreaHoldPositionMinimumRadius_uValue_str)));
    pSpace = worldLoc.space;
    hRef = handleFor(spref);
  }
}
