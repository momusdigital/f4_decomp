// Functions of shared/tesforms/world/TESObjectREFR_Sync in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "NiAVObject.h"
#include "types/NiCloningProcess.h"
#include "NiObjectNET.h"
#include "types/NiUpdateData.h"
#include "types/bhkNPCollisionObject.h"

// @f4 0x140487670  shared/tesforms/world/TESObjectREFR_Sync.cpp:180
namespace ns_TESObjectREFRSync_REFRSyncController_CreateClone {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};


class NiTimeController : public NiObject {
public:
    NiTimeController();
    void CopyMembers(NiTimeController* apDest, NiCloningProcess& arCloneData);

    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    NiObjectNET* pUnknown38;
    NiTimeController* pUnknown40;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T>
class BSPointerHandle {
public:
    BSPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};


struct NiTransform {
    NiTransform() : m_fScale(1.0f) {}
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace TESObjectREFRSync {
    class REFRSyncController : public NiTimeController {
    public:
        void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
        void operator delete(void* apMemory);

        REFRSyncController() {}
        virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

        void CopyMembers(REFRSyncController* apDest, NiCloningProcess& arCloneData) {
            ScopedMemoryContext kScope(0x74);
            NiTimeController::CopyMembers(apDest, arCloneData);
        }

        BSPointerHandle<TESObjectREFR> hTarget;            // +0x48
        BSPointerHandle<TESObjectREFR> hSource;            // +0x4C
        NiPointer<NiAVObject> spSourceObject;              // +0x50
        NiPointer<bhkNPCollisionObject> spSource;          // +0x58
        NiTransform ExtraTrans;                            // +0x60
        bool bSyncTranslation;                             // +0xA0
        void* pUnknownA8;
    };

    // src: PC_PDB_2019 0x140487670
    NiObject* REFRSyncController::CreateClone(NiCloningProcess& arCloneData)
    {
        ScopedMemoryContext kScope(0x74);
        REFRSyncController* pClone = new REFRSyncController;
        CopyMembers(pClone, arCloneData);
        return pClone;
    }
}
}   // namespace ns_TESObjectREFRSync_REFRSyncController_CreateClone

// @f4 0x1404877b0  shared/tesforms/world/TESObjectREFR_Sync.cpp:115
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFRSync_REFRSyncController_Update {
#define NIPOINT3COPY_SPECIAL_MEMBERS
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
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
  T *m_pObject;
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The mutable handle lookup clears a stale handle as well as the output pointer.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

static __forceinline void setRow(NiPoint4 &row, float x, float y, float z, float w) {
  row.v.x = x;
  row.v.y = y;
  row.v.z = z;
  row.v.w = w;
}
static __forceinline void assignRow(NiPoint4 &row, const NiPoint4 &in) {
  setRow(row, in.v.x, in.v.y, in.v.z, in.v.w);
}
static __forceinline void assignRotation(NiMatrix3 &dest, const NiMatrix3 &source) {
  for (int i = 0; i < 3; ++i)
    assignRow(dest.m_pEntry[i], source.m_pEntry[i]);
}
static __forceinline void assignTransform(NiTransform &dest, const NiTransform &source) {
  assignRotation(dest.m_Rotate, source.m_Rotate);
  dest.m_Translate = source.m_Translate;
  dest.m_fScale = source.m_fScale;
}
// Both setters receive the resolved reference as their first argument.
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *, const NiPoint3 &);
extern void TESObjectREFR_SetAngleOnReferenceZ(TESObjectREFR *, float);
// The reference exposes this query through virtual slot 88.
static inline bool canUpdate(TESObjectREFR *ref) {
  typedef bool (*Query)(TESObjectREFR *);
  return (*reinterpret_cast<Query **>(ref))[0x58](ref);
}
static __forceinline NiTransform worldWithoutScale(const NiTransform &world) {
  NiTransform trans;
  trans.m_fScale = 1.0f;
  trans.m_Translate = world.m_Translate;
  for (int i = 0; i < 3; ++i) {
    NiPoint4 &row = trans.m_Rotate.m_pEntry[i];
    const NiPoint4 &source = world.m_Rotate.m_pEntry[i];
    row.v.y = source.v.y;
    row.v.x = source.v.x;
    row.v.w = source.v.w;
    row.v.z = source.v.z;
  }
  return trans;
}
class NiAVObject : public NiRefObject {
public:
  char objectState[0x20];
  NiTransform local, world;
};
extern const __m128 DirectX_g_XMMask3, DirectX_g_XMMaskW, vHk2BSScaleSC_TESObjectREFR_Sync;

class NiTimeController : public NiRefObject {
public:
  char controllerState[0x28];
  NiAVObject *target;
  NiTimeController *nextController;
  virtual void Update(NiUpdateData &);
};
namespace TESObjectREFRSync {
class REFRSyncController : public NiTimeController {
public:
  ObjectRefHandle hTarget, hSource;
  NiPointer<NiAVObject> spSourceObject;
  NiPointer<bhkNPCollisionObject> spSource;
  NiTransform ExtraTrans;
  bool bSyncTranslation;
  virtual void Update(NiUpdateData &);
};
} // namespace TESObjectREFRSync

// src: PC_PDB_2019 0x1404877b0
void TESObjectREFRSync::REFRSyncController::Update(NiUpdateData &arUpdateData) {
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hTarget, spref);
  NiPointer<TESObjectREFR> spsource;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hSource, spsource);
  TESObjectREFR *ref = spref.m_pObject;
  if (ref && canUpdate(ref)) {
    NiAVObject *object = target;
    // This update assumes a collision source or scene object supplies the transform.
    NiTransform newTrans;
    newTrans.m_fScale = 1.0f;
    if (spSource.m_pObject) {
      NiTransform rbTrans;
      rbTrans.m_fScale = 1.0f;
      hkTransformf hktrans;
      spSource.m_pObject->GetTransform(hktrans);
      *reinterpret_cast<__m128 *>(&rbTrans.m_Rotate.m_pEntry[0]) =
          _mm_and_ps(hktrans.getRotation().getColumn<0>().m_quad, DirectX_g_XMMask3);
      *reinterpret_cast<__m128 *>(&rbTrans.m_Rotate.m_pEntry[1]) =
          _mm_and_ps(hktrans.getRotation().getColumn<1>().m_quad, DirectX_g_XMMask3);
      *reinterpret_cast<__m128 *>(&rbTrans.m_Rotate.m_pEntry[2]) =
          _mm_and_ps(hktrans.getRotation().getColumn<2>().m_quad, DirectX_g_XMMask3);
      __m128 *pos = reinterpret_cast<__m128 *>(&rbTrans.m_Translate);
      const __m128i converted = _mm_or_si128(
          _mm_castps_si128(_mm_and_ps(*pos, DirectX_g_XMMaskW)),
          _mm_castps_si128(_mm_mul_ps(hktrans.getTranslation().m_quad, vHk2BSScaleSC_TESObjectREFR_Sync)));
      *pos = _mm_load_ps(reinterpret_cast<const float *>(&converted));
      assignTransform(newTrans, rbTrans * ExtraTrans);
    } else if (spSourceObject.m_pObject) {
      const NiTransform &world = spSourceObject.m_pObject->world;
      assignTransform(newTrans, worldWithoutScale(world) * ExtraTrans);
    }
    if (bSyncTranslation)
      object->local.m_Translate = newTrans.m_Translate;
    assignRotation(object->local.m_Rotate, newTrans.m_Rotate);
    TESObjectREFR_SetLocationOnReference(ref, newTrans.m_Translate);
    NiPoint3 rot;
    newTrans.m_Rotate.ToEulerAnglesXYZ(rot.x, rot.y, rot.z);
    TESObjectREFR_SetAngleOnReferenceZ(ref, rot.z);
  }
}
}   // namespace ns_TESObjectREFRSync_REFRSyncController_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
