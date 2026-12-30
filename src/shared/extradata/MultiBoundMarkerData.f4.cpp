// Functions of shared/extradata/MultiBoundMarkerData in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <math.h>
#include "NiMatrix3.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include <windows.h>
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"

// @f4 0x1400deec0  shared/extradata/MultiBoundMarkerData.cpp:159
namespace ns_MultiBoundMarkerData_CreateMultiBoundForRef {
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
};
struct NiMatrix3 {
  NiPoint4 m_pEntry[3];
  NiMatrix3 &operator=(const NiMatrix3 &other) {
    for (int i = 0; i < 3; ++i) {
      const NiPoint4 &source = other.m_pEntry[i];
      m_pEntry[i].Set(source.x, source.y, source.z, source.w);
    }
    return *this;
  }
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(1.0f) {}
};
extern __declspec(thread) unsigned etMemContextS;
struct AutoMemContext {
  unsigned previous;
  explicit AutoMemContext(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~AutoMemContext() { etMemContextS = previous; }
};

extern NiMatrix3 NiMatrix3_IDENTITY;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class BSMultiBoundShape : public NiRefObject {
public:
  unsigned kCullResult;
  virtual void GetRTTI();
  virtual void Slot3();
  virtual void Slot4();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual void IsTriShape();
  virtual void IsDynamicTriShape();
  virtual void IsSegmentedTriShape();
  virtual void IsSubIndexTriShape();
  virtual void IsNiGeometry();
  virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape();
  virtual void IsParticlesGeom();
  virtual void IsParticleSystem();
  virtual void IsLinesGeom();
  virtual void IsLight();
  virtual void IsBhkNiCollisionObject();
  virtual void IsBhkBlendCollisionObject();
  virtual void IsBhkRigidBody();
  virtual void IsBhkLimitedHingeConstraint();
  virtual void IsbhkNPCollisionObject();
  virtual void CreateClone();
  virtual void LoadBinary();
  virtual void LinkObject();
  virtual void RegisterStreamables();
  virtual void SaveBinary();
  virtual void IsEqual();
  virtual void ProcessClone();
  virtual void PostLinkObject();
  virtual void StreamCanSkip();
  virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize();
  virtual void GetGroup();
  virtual void SetGroup();
  virtual void IsNiControllerManager();
  virtual void QType();
  virtual void QMultiBoundRadius();
  virtual void Slot42();
  virtual void Slot43();
  virtual void WithinFrustum();
  virtual void CompletelyWithinFrustum();
  virtual void GetNiBound();
  virtual void GetPointWithin();
  virtual void SetCenter(const NiPoint3A &);
  virtual bool MoveToWorld(const NiTransform &);
};
class BSMultiBoundAABB : public BSMultiBoundShape {
public:
  NiPoint3A Center, HalfExtents;
  static void *operator new(size_t);
  BSMultiBoundAABB();
};
class BSMultiBoundOBB : public BSMultiBoundAABB {
public:
  NiMatrix3 Axis;
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 16, true);
  }
  BSMultiBoundOBB();
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T &shape) {
    T *old = m_pObject;
    if (old != &shape) {
      shape.IncRefCount();
      m_pObject = &shape;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *old = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class BSMultiBound : public NiRefObject {
public:
  unsigned int iLastRenderPassState;
  NiPointer<BSMultiBoundShape> spShape;
  BSMultiBound();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct OBJ_REFR {
  NiPoint3A Angle, Location;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refState[0xc0 - 0x30];
  OBJ_REFR data;
  const NiPoint3 &GetMultiBoundHalfExtent();
  void GetTransform(NiTransform &) const;
};
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
static inline float Absolute(float v) { return v < 0.0f ? -v : v; }
class MultiBoundMarkerData {
public:
  static BSMultiBound *CreateMultiBoundForRef(RefHandle);
  NiPoint3 HalfExtents;
};
// src: PC_PDB_2019 0x1400deec0
BSMultiBound *MultiBoundMarkerData::CreateMultiBoundForRef(RefHandle ahRef) {
  AutoMemContext context(0x68);
  NiPointer<TESObjectREFR> spref;
  RefManager::GetSmartPointer(ahRef, spref);
  BSMultiBound *bound = 0;
  if (spref.m_pObject) {
    BSMultiBoundShape *shape;
    const NiPoint3 &angle = spref.m_pObject->data.Angle;
    if (!(Absolute(angle.x) >= 0.01f || Absolute(angle.y) >= 0.01f ||
          Absolute(angle.z) >= 0.01f)) {
      BSMultiBoundAABB *aabb = new BSMultiBoundAABB;
      aabb->HalfExtents = spref.m_pObject->GetMultiBoundHalfExtent();
      aabb->SetCenter(spref.m_pObject->data.Location);
      shape = aabb;
    } else {
      BSMultiBoundOBB *obb = new BSMultiBoundOBB;
      obb->HalfExtents = spref.m_pObject->GetMultiBoundHalfExtent();
      obb->Axis = NiMatrix3_IDENTITY;
      NiTransform ktransf;
      spref.m_pObject->GetTransform(ktransf);
      obb->MoveToWorld(ktransf);
      shape = obb;
    }
    bound = new BSMultiBound;
    bound->spShape = *shape;
  }
  return bound;
}
}   // namespace ns_MultiBoundMarkerData_CreateMultiBoundForRef

// @f4 0x1400df500  shared/extradata/MultiBoundMarkerData.cpp:253
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MultiBoundMarkerData_MultiBoundIntersectsCell {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400df500 Shared/ExtraData/MultiBoundMarkerData.cpp
typedef BSUntypedPointerHandle<21,5> RefBits;
// A nontrivial copy makes a by-value handle indirect in the original ABI.
template<> class BSPointerHandle<TESObjectREFR, RefBits> : public RefBits
{
public:
    BSPointerHandle(const BSPointerHandle& other) : RefBits(other) {}
};
typedef BSPointerHandle<TESObjectREFR, RefBits> RefHandle;
// Library L0582 (KKdevo), checked against the retained non-const lookup at 0x14000ab60.
template<class H> class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        unsigned iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<RefBits> {};
extern "C" HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T,RefBits>&, NiPointer<T>&);
};
template<class T,class M>
bool BSPointerHandleManagerInterface<T,M>::GetSmartPointer(BSPointerHandle<T,RefBits>& handle,NiPointer<T>& result)
{
    const unsigned bits = handle.iBits;
    if (bits)
    {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        const HandleManager::Entry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        result = static_cast<T*>(entry.spPointer.operator->());
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != age ||
            (result->BSHandleRefObject::GetRefCount() >> 11) != index)
        {
            handle.iBits = 0;
            result = 0;
        }
    }
    else
        result = 0;
    return result != 0;
}

class TES
{
public:
    static bool LineVsRect(const tagRECT&, const NiPoint3&, const NiPoint3&, NiPoint3&);
};
extern "C" TESBoundObject *pBoundMarker, *pRoomMarker;
extern "C" const NiPoint3& TESObjectREFR_GetMultiBoundHalfExtent(TESObjectREFR*); // GetMultiBoundHalfExtent
extern "C" NiMatrix3& TESObjectREFR_GetOrientation(const TESObjectREFR*, NiMatrix3&); // GetOrientation

class MultiBoundMarkerData
{
    NiPoint3 HalfExtents;
public:
    static bool MultiBoundIntersectsCell(RefHandle ahRef, int aiCellX, int aiCellY);
};
static_assert(sizeof(RefHandle)==4 && sizeof(TESObjectREFR)==272 && sizeof(NiMatrix3)==48, "Reference geometry");
static __forceinline NiPoint3 axis(const NiPoint4& row, float extent)
{
    return NiPoint3(row.v.x,row.v.y,row.v.z)*extent;
}
bool MultiBoundMarkerData::MultiBoundIntersectsCell(RefHandle ahRef, int aiCellX, int aiCellY)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef,spref);
    if (!spref || (spref->data.pObjectReference != pBoundMarker && spref->data.pObjectReference != pRoomMarker))
        return false;

    RECT cellrect;
    cellrect.left = aiCellX * 4096;
    cellrect.bottom = aiCellY * 4096;
    cellrect.right = cellrect.left + 4096;
    cellrect.top = cellrect.bottom + 4096;
    const NiPoint3 extent = TESObjectREFR_GetMultiBoundHalfExtent(spref);
    const NiPoint3 center = spref->data.Location;
    NiMatrix3 rot;
    TESObjectREFR_GetOrientation(spref,rot);
    const NiPoint3 x = axis(rot.m_pEntry[0],extent.x);
    const NiPoint3 y = axis(rot.m_pEntry[1],extent.y);
    const NiPoint3 z = axis(rot.m_pEntry[2],extent.z);
    NiPoint3 boundverts[8];
    boundverts[0] = center+x+y+z;
    boundverts[1] = center+x+y-z;
    boundverts[2] = center+x-y+z;
    boundverts[3] = center+x-y-z;
    boundverts[4] = center-x+y+z;
    boundverts[5] = center-x+y-z;
    boundverts[6] = center-x-y+z;
    boundverts[7] = center-x-y-z;

    char vertconn[8][4] = {
        {0,1,2,4}, {3,1,2,7}, {5,1,4,7}, {6,2,4,7}
    };
    NiPoint3 ignore;
    for (int i=0; i<4; ++i)
    {
        const NiPoint3 startpt = boundverts[vertconn[i][0]];
        for (int j=1; j<4; ++j)
        {
            const NiPoint3 endpt = boundverts[vertconn[i][j]];
            if (TES::LineVsRect(cellrect,startpt,endpt,ignore))
                return true;
        }
    }
    return false;
}
}   // namespace ns_MultiBoundMarkerData_MultiBoundIntersectsCell
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
