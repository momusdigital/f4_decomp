// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <new>
#include <stdlib.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSReadWriteLock.h"
#include "BSHandleRefObject.h"
#include "shared/NiTArray.h"
#include "shared/NiTNewInterface.h"
#include "shared/NiTObjectArray.h"
#include "types/NiCamera.h"
#include "types/bhkNPCollisionObjectBase.h"
#include "types/TESObjectLAND.h"
#include "types/NiSwitchNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/NiObjectGroup.h"
#include "types/NiControllerManager.h"
#include "types/NiAlphaProperty.h"
#include "types/NiCullingProcess.h"
#include "types/NiRTTI.h"
#include "types/NiProperty.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiTriStrips.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiControllerSequence.h"

// @f4 0x1403ac5d0  shared/tesforms/world/TESObjectCELL.cpp:766
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CELLJobs_PostRenderUpdateJob {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Attach(T* apObject) { m_pObject = apObject; }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {}
    ~BSScrapArray() {
        Clear();
    }

    void Clear() {
        T* pData = static_cast<T*>(QBuffer());
        if (pData) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                pData[i].~T();
            }
            Deallocate();
            size = 0;
        }
    }
};


class NiUpdateData {
public:
    NiUpdateData(float afTime, uint32_t auiFlags)
        : fTime(afTime)
        , pCamera(0)
        , uiFlags(auiFlags)
        , uiUnk14(0)
        , uiUnk18(0)
    {}

    float fTime;
    NiCamera* pCamera;
    uint32_t uiFlags;
    uint32_t uiUnk14;
    uint32_t uiUnk18;
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
};

class NiAVObject : public NiObjectNET {
public:
    virtual void GetRTTI();
    virtual void VFunc03();
    virtual void VFunc04();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void Update(NiUpdateData& arData);
};

class NiControllerSequence {
public:
    void SetPhase(float afPhase, bool abUpdate);
    bool Activate(char acPriority, bool abStartOver, float afWeight, float afEaseInTime, NiControllerSequence* apTimeSyncSeq, bool abTransition);

    void SetSequenceWeight(float afWeight) {
        m_fSeqWeight = afWeight;
        if (m_fSeqWeight < 0.0f) {
            m_fSeqWeight = 0.0f;
        }
    }

    uint64_t unk00[6];
    float m_fSeqWeight;
    uint32_t unk34;
    uint64_t unk38[6];
    uint32_t m_eState;
};

class NiControllerManager : public NiObject {
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
    NiControllerSequence* GetSequenceByName(const BSFixedString& arName);

    bool GetActive() const { return ((m_uFlags >> 3) & 1) != 0; }
    void SetActive(bool abActive) {
        if (abActive) {
            m_uFlags |= 8;
        } else {
            m_uFlags &= static_cast<uint16_t>(~8);
        }
    }

    uint16_t m_uFlags;
};

class Sky {
public:
    static Sky* GetInstance();

    uint64_t unk00[99];
    uint32_t SunSpecularColor_b;
    float fWindSpeed2;
    float fUnk320;
    float fWindSpeed;
};

class hknpBSWorld {
public:
    static void DeferPhysicsCommands(bool abDefer);
};

namespace BSRandom {
    float Float(float afMin, float afMax);
}

namespace CELLJobs {
    struct AnimatedRefJobData {
        NiPointer<NiAVObject> spObject;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
        float fDelta;
        uint32_t uiFlags;
        bool bUpdate;
    };

    void TransUpdateWithParticlesAndMorphs(const AnimatedRefJobData& arData, NiUpdateData& arUpdateData);
    void PostRenderUpdateJob(void* apData);
}

extern CELLJobs::AnimatedRefJobData* CELLJobs_AnimatedRefJobDataA;
extern TESObjectREFR* pPlayer_2;
extern BSFixedString maxStrC;
extern uint32_t S20_TESObjectCELL;
extern BSFixedString minStrC;

extern "C" void atexit_CELLJobs_PostRenderUpdateJob_maxStrC();
extern "C" void atexit_CELLJobs_PostRenderUpdateJob_minStrC();

extern NiCamera* Main_WorldRootCamera();
extern void TESObjectREFR_BeginDeferredTransChangeCallback(BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, uint32_t> >& arCmds);
extern void TESObjectREFR_FinishDeferredTransChangeCallback();
extern bool TESObjectREFR_GetInterior(const TESObjectREFR* apRef);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, TESObjectREFR*& apOut);

// src: PC_PDB_2019 0x1403ac5d0
void CELLJobs::PostRenderUpdateJob(void* apData) {
    uint32_t uiIndex = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apData));
    AnimatedRefJobData& rJobData = CELLJobs_AnimatedRefJobDataA[uiIndex];
    NiAVObject* pObject = rJobData.spObject;
    if (!pObject) {
        return;
    }

    NiUpdateData updateData(rJobData.fDelta, rJobData.uiFlags | 0x100);
    updateData.pCamera = Main_WorldRootCamera();

    if (rJobData.uiFlags != 0 || rJobData.bUpdate) {
        BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, uint32_t> > deferredTransChangeCmdA;
        TESObjectREFR_BeginDeferredTransChangeCallback(deferredTransChangeCmdA);
        hknpBSWorld::DeferPhysicsCommands(true);
        if (rJobData.uiFlags != 0) {
            TransUpdateWithParticlesAndMorphs(rJobData, updateData);
        } else {
            pObject->Update(updateData);
        }
        hknpBSWorld::DeferPhysicsCommands(false);
        TESObjectREFR_FinishDeferredTransChangeCallback();
    }

    if (!TESObjectREFR_GetInterior(pPlayer_2)) {
        NiControllerManager* pManager = NiControllerManager::GetNiControllerManager(pObject);
        if (pManager) {
            if ((S20_TESObjectCELL & 1) == 0) {
                S20_TESObjectCELL |= 1;
                new (&maxStrC) BSFixedString("windMax");
                atexit(atexit_CELLJobs_PostRenderUpdateJob_maxStrC);
            }
            NiControllerSequence* pWindMax = pManager->GetSequenceByName(maxStrC);
            if (pWindMax) {
                if ((S20_TESObjectCELL & 2) == 0) {
                    S20_TESObjectCELL |= 2;
                    new (&minStrC) BSFixedString("windMin");
                    atexit(atexit_CELLJobs_PostRenderUpdateJob_minStrC);
                }
                NiControllerSequence* pWindMin = pManager->GetSequenceByName(minStrC);
                if (pWindMin) {
                    Sky* pSky = Sky::GetInstance();
                    if (pSky) {
                        float fWindSpeed = (pSky->fWindSpeed + pSky->fWindSpeed2) * 0.5f;
                        if (fWindSpeed == 0.0f) {
                            if (pManager->GetActive()) {
                                pManager->SetActive(false);
                            }
                        } else {
                            float fPhase = 0.0f;
                            if (rJobData.hRef.iBits != 0) {
                                TESObjectREFR* pRef = 0;
                                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(rJobData.hRef, pRef);
                                NiPointer<TESObjectREFR> sphRef;
                                sphRef.Attach(pRef);
                                if (sphRef) {
                                    if (sphRef->GetRandomAnim()) {
                                        fPhase = BSRandom::Float(0.0f, 100.0f);
                                    }
                                }
                            }
                            if (!pManager->GetActive()) {
                                pManager->SetActive(true);
                            }
                            if (pWindMin->m_eState == ::NiControllerSequence::INACTIVE) {
                                pWindMin->SetPhase(fPhase, false);
                                pWindMin->Activate(0, false, 1.0f - fWindSpeed, 0.0f, 0, false);
                            }
                            if (pWindMax->m_eState == ::NiControllerSequence::INACTIVE) {
                                pWindMax->SetPhase(fPhase, false);
                                pWindMax->Activate(0, false, fWindSpeed, 0.0f, 0, false);
                            }
                            pWindMin->SetSequenceWeight(1.0f - fWindSpeed);
                            pWindMax->SetSequenceWeight(fWindSpeed);
                        }
                    }
                }
            }
        }
    }

    rJobData.spObject = 0;
}
}   // namespace ns_CELLJobs_PostRenderUpdateJob
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403ba3c0  shared/tesforms/world/TESObjectCELL.cpp:7274
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_EnumReferencesCloseToPointFromInterior {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class DoorTeleportData;
class TESWorldSpace;
typedef bool (*ReferenceVisitor)(TESObjectREFR *, __int64);

class TESObjectCELL {
public:
  char cellData[0xc0];
  BSSpinLock kSpinLock;

private:
  void CellRefLockEnter();

public:
  static bool EnumReferencesCloseToPointFromInterior(TESObjectCELL *,
                                                     const NiPoint3 &, float,
                                                     const NiPoint3 &, float,
                                                     ReferenceVisitor, __int64);
};
extern float TESObjectREFR_GetDistanceFromPoint(const TESObjectREFR *, const NiPoint3 &);
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *);
class DoorTeleportData {
public:
  const NiPoint3 &GetTeleportPosition();
  TESObjectCELL *GetTeleportCell();
};
class TESWorldSpace {
public:
  void EnumReferencesCloseToPoint(const NiPoint3 &, float, const NiPoint3 &,
                                  float, ReferenceVisitor, __int64);
};
struct VisitedCells {
  struct Node {
    Node *next, *prev;
    TESObjectCELL *cell;
  };
  Node *head, *tail;
  unsigned count;
  VisitedCells() {
    count = 0;
    head = 0;
    tail = 0;
  }
  __forceinline void clear() {
    Node *node = head;
    while (node) {
      Node *old = node;
      node = node->next;
      old->cell = 0;
      MemoryManager::Instance().Deallocate(old, false);
    }
    count = 0;
    head = 0;
    tail = 0;
  }
  ~VisitedCells() { clear(); }
  __forceinline void append(TESObjectCELL *cell) {
    Node *node = static_cast<Node *>(
        MemoryManager::Instance().Allocate(sizeof(Node), 0, false));
    node->cell = cell;
    node->next = 0;
    node->prev = tail;
    if (tail)
      tail->next = node;
    else
      head = node;
    ++count;
    tail = node;
  }
};
struct TeleportDoors : BSScrapArrayAllocator, BSTArrayBase {
  ~TeleportDoors() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct BuildTeleportDoorsA {
  const NiPoint3 &origin, &destination;
  float originRadius, destinationRadius;
  float &bestRadius;
  TESWorldSpace *bestWorld;
  NiPoint3 &bestPosition;
  ReferenceVisitor visit;
  __int64 userData;
  bool stopped;
  TeleportDoors &doors;
  VisitedCells &visited;
};
extern int TESObjectCELL_ForEachReference_BuildTeleportDoorsA(TESObjectCELL *, BuildTeleportDoorsA &);
extern VisitedCells checkedcells;
extern NiPoint3 extcoord;
extern unsigned S22_TESObjectCELL;
extern void atexit_TESObjectCELL_EnumReferencesCloseToPointFromInterior_checkedcells();
extern unsigned icallsdeep;
extern TESWorldSpace *pextworld;
extern float fextdoordist;

bool TESObjectCELL::EnumReferencesCloseToPointFromInterior(
    TESObjectCELL *apStartInt, const NiPoint3 &aPoint1, float afRadius1,
    const NiPoint3 &aPoint2, float afRadius2,
    ReferenceVisitor apfnEnumFunc, __int64 aiEnumData) {
  if (apStartInt)
    apStartInt->CellRefLockEnter();
  if (!(S22_TESObjectCELL & 1)) {
    S22_TESObjectCELL |= 1;
    new (&checkedcells) VisitedCells;
    atexit(atexit_TESObjectCELL_EnumReferencesCloseToPointFromInterior_checkedcells);
  }
  if (!(S22_TESObjectCELL & 2)) {
    S22_TESObjectCELL |= 2;
    new (&extcoord) NiPoint3;
  }
  bool stopped = false;
  if (icallsdeep == 0) {
    pextworld = 0;
    fextdoordist = FLT_MAX;
    extcoord = NiPoint3::ZERO;
  }
  if (apStartInt && apfnEnumFunc) {
    ++icallsdeep;
    checkedcells.append(apStartInt);
    TeleportDoors TeleportDoorsA;
    BuildTeleportDoorsA func = {
        aPoint1,        aPoint2,   afRadius1,  afRadius2,
        fextdoordist, pextworld, extcoord, apfnEnumFunc,
        aiEnumData,      false,         TeleportDoorsA,         checkedcells};
    TESObjectCELL_ForEachReference_BuildTeleportDoorsA(apStartInt, func);
    stopped = func.stopped;
    pextworld = func.bestWorld;
    for (unsigned i = 0; i < TeleportDoorsA.size && !stopped; ++i) {
      TESObjectREFR *door = static_cast<TESObjectREFR **>(TeleportDoorsA.data)[i];
      if (!door)
        continue;
      door->IncRefCount();
      float remaining = FLT_MAX;
      if (afRadius1 != FLT_MAX) {
        float distance = afRadius1 - TESObjectREFR_GetDistanceFromPoint(door, aPoint1);
        if (distance < remaining)
          remaining = distance;
      }
      if (afRadius2 != FLT_MAX && afRadius2 != afRadius1) {
        float distance = afRadius2 - TESObjectREFR_GetDistanceFromPoint(door, aPoint2);
        if (distance < remaining)
          remaining = distance;
      }
      DoorTeleportData *teleport = TESObjectREFR_GetTeleport(door);
      const NiPoint3 &arrival = teleport->GetTeleportPosition();
      if (!EnumReferencesCloseToPointFromInterior(
              teleport->GetTeleportCell(), arrival, remaining, aPoint2,
              FLT_MAX, apfnEnumFunc, aiEnumData))
        stopped = true;
      door->DecRefCount();
    }
    --icallsdeep;
  }
  if (!icallsdeep) {
    checkedcells.clear();
    if (!stopped && pextworld) {
      pextworld->EnumReferencesCloseToPoint(
          extcoord, fextdoordist, aPoint2, FLT_MAX, apfnEnumFunc, aiEnumData);
      stopped = true;
    }
  }
  if (apStartInt)
    apStartInt->kSpinLock.Unlock();
  return !stopped;
}
}   // namespace ns_TESObjectCELL_EnumReferencesCloseToPointFromInterior
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1403c8e70  shared/tesforms/world/TESObjectCELL.cpp:6583
namespace ns_TESObjectCELL_lambda_0bbbdb01_operator_call {
class BaseExtraList;
class TESObjectREFR;

struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator+(const NiPoint3 &o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator-(const NiPoint3 &o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    float x, y, z;
};

class TESObjectCELL;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern bool BaseExtraList_HasExtra(BaseExtraList const *self, unsigned char acType);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *self, NiPoint3 const &arPoint);
extern TESObjectLAND *TESObjectCELL_GetLand(TESObjectCELL *self);
extern bool TESObjectLAND_GetLandHeight_NiPoint3(TESObjectLAND *self, NiPoint3 const &coord, float &height);
extern void TESObjectCELL_DetermineCOCPlacement(TESObjectCELL *self, NiPoint3 &aOutPos, NiPoint3 &aOutRot);

extern float fIntHavokWorldSizeSC;
extern bool bDefaultCOCPlacement_uValue_str;
extern const float real_45000000;


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock *lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock() {
        if (lock)
            lock->UnlockRead();
    }
    BSReadWriteLock *lock;
};

class BaseExtraList {
public:
    bool HasExtra(unsigned char acType) const { return BaseExtraList_HasExtra(this, acType); }
};

class ExtraDataList {
public:
    void *vtable;
    BaseExtraList extra;
    char pad[0x20 - 0x8 - sizeof(BaseExtraList)];
    BSReadWriteLock lock;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad[0x1a - 8];
    unsigned char formType;
    char pad2[5];
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc0a();
    virtual void vfunc0b();
    virtual void vfunc0c();
    virtual void vfunc0d();
    virtual void vfunc0e();
    virtual void vfunc0f();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc1a();
    virtual void vfunc1b();
    virtual void vfunc1c();
    virtual void vfunc1d();
    virtual void vfunc1e();
    virtual void vfunc1f();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc2a();
    virtual void vfunc2b();
    virtual void vfunc2c();
    virtual void vfunc2d();
    virtual void vfunc2e();
    virtual void vfunc2f();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc3a();
    virtual void vfunc3b();
    virtual void vfunc3c();
    virtual void vfunc3d();
    virtual void vfunc3e();
    virtual void vfunc3f();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void vfunc49();
    virtual void vfunc4a();
    virtual void vfunc4b();
    virtual void vfunc4c();
    virtual void vfunc4d();
    virtual void vfunc4e();
    virtual void vfunc4f();
    virtual void vfunc50();
    virtual void vfunc51();
    virtual void vfunc52();
    virtual void vfunc53();
    virtual void vfunc54();
    virtual void vfunc55();
    virtual void vfunc56();
    virtual void vfunc57();
    virtual void vfunc58();
    virtual void vfunc59();
    virtual void vfunc5a();
    virtual void vfunc5b();
    virtual void vfunc5c();
    virtual void vfunc5d();
    virtual void vfunc5e();
    virtual void vfunc5f();
    virtual void vfunc60();
    virtual void vfunc61();
    virtual void vfunc62();
    virtual void vfunc63();
    virtual void vfunc64();
    virtual void vfunc65();
    virtual void vfunc66();
    virtual void vfunc67();
    virtual void vfunc68();
    virtual void vfunc69();
    virtual NiPoint3 GetStartingLocation();

    void SetLocationOnReference(const NiPoint3 &arPoint) { TESObjectREFR_SetLocationOnReference(this, arPoint); }

    char pad3[0xd0 - 0x30];
    NiPoint3 location;
    char pad4[0xe0 - 0xdc];
    TESForm *baseForm;
    char pad5[0x100 - 0xe8];
    ExtraDataList *extraList;
};

class EXTERIOR_DATA {
public:
    char pad[0x1c];
    float x;
    float y;
};

class TESObjectCELL {
public:
    TESObjectLAND *GetLand() { return TESObjectCELL_GetLand(this); }
    void DetermineCOCPlacement(NiPoint3 &aOutPos, NiPoint3 &aOutRot) { TESObjectCELL_DetermineCOCPlacement(this, aOutPos, aOutRot); }

    char pad0[0x40];
    unsigned short cellFlags;
    char pad1[0x50 - 0x42];
    EXTERIOR_DATA *data;
    char pad2[0x70 - 0x58];
    TESObjectREFR **objectData;
    unsigned capacity;
    char pad3[4];
    unsigned objectCount;
};

// src: PC_PDB_2019 0x1403c8e70
class lambda_0bbbdb01fe527af4f8a3021ca0316068 {
public:
    TESObjectCELL *cell;
    unsigned &count;
    NiPoint3 &minExtent;
    NiPoint3 &maxExtent;
    void operator()(bool aOnlyCheckStatic) const;
};

void lambda_0bbbdb01fe527af4f8a3021ca0316068::operator()(bool aOnlyCheckStatic) const {
    for (int i = cell->objectCount - 1; i >= 0; --i) {
        TESObjectREFR *ref = cell->objectData[i];
        if (!ref)
            continue;
        ref->IncRefCount();
        TESForm *base = ref->baseForm;
        if (base) {
        unsigned type = base->formType;
        if (type != 0x22 && type != 0x2d && type != 0x2e && (!aOnlyCheckStatic || base->formType == 0x24)) {
        bool outside = false;
        if (count > 0) {
            NiPoint3 &mn = minExtent;
            NiPoint3 &mx = maxExtent;
            NiPoint3 d = (mx + mn) * 0.5f - ref->location;
            if (fabsf(d.x) > fIntHavokWorldSizeSC || fabsf(d.y) > fIntHavokWorldSizeSC || fabsf(d.z) > fIntHavokWorldSizeSC)
                outside = true;
        }
        bool good = true;
        if (fabsf(ref->location.x) > 30000.0f || fabsf(ref->location.y) > 30000.0f || outside) {
            good = false;
            bool hasExtra;
            {
                ExtraDataList *list = ref->extraList;
                BSAutoReadLock guard(&list->lock);
                hasExtra = list->extra.HasExtra(0xe);
            }
            if (hasExtra) {
                ref->SetLocationOnReference(ref->GetStartingLocation());
                if (outside) {
                    NiPoint3 &mn = minExtent;
                    NiPoint3 &mx = maxExtent;
                    NiPoint3 &p = ref->location;
                    NiPoint3 d = (mx + mn) * 0.5f - p;
                    outside = fabsf(d.x) > fIntHavokWorldSizeSC || fabsf(d.y) > fIntHavokWorldSizeSC || fabsf(d.z) > fIntHavokWorldSizeSC;
                }
                good = !(fabsf(ref->location.x) >= 30000.0f) && !(fabsf(ref->location.y) >= 30000.0f) && !outside;
            }
        }
        if (good) {
            minExtent.x = minExtent.x < ref->location.x ? minExtent.x : ref->location.x;
            minExtent.y = minExtent.y < ref->location.y ? minExtent.y : ref->location.y;
            minExtent.z = minExtent.z < ref->location.z ? minExtent.z : ref->location.z;
            maxExtent.x = maxExtent.x > ref->location.x ? maxExtent.x : ref->location.x;
            maxExtent.y = maxExtent.y > ref->location.y ? maxExtent.y : ref->location.y;
            maxExtent.z = maxExtent.z > ref->location.z ? maxExtent.z : ref->location.z;
            ++count;
        } else {
            TESObjectCELL *c = cell;
            float cx;
            float cy;
            if (!(c->cellFlags & 1) && c->data) {
                cx = c->data->x;
                cy = c->data->y;
            } else {
                cx = 0.0f;
                cy = 0.0f;
            }
            NiPoint3 pos;
            pos.x = cx + real_45000000;
            pos.y = cy + real_45000000;
            pos.z = 0.0f;
            NiPoint3 rot;
            if (!(c->cellFlags & 1))
                TESObjectLAND_GetLandHeight_NiPoint3(c->GetLand(), pos, pos.z);
            if (!bDefaultCOCPlacement_uValue_str || (c->cellFlags & 1))
                c->DetermineCOCPlacement(pos, rot);
            ref->SetLocationOnReference(pos);
        }
        }
        }
        ref->DecRefCount();
    }
}
}   // namespace ns_TESObjectCELL_lambda_0bbbdb01_operator_call

// @f4 0x1403cc5c0  shared/tesforms/world/TESObjectCELL.cpp:15473
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_lambda_0693e0c7_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The lambda's call operator is defined below.
// src: PDB 1.10.155 (class, member, method, enumerator and template argument names, bases, virtual slots and
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

class NiAVObject;
class NiNode;
class BSFadeNode;
class BSGeometry;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class PerformOpFunc;
class NiShadeProperty;
class BSShaderProperty;
class TESObjectCELL;
class TESWorldSpace;
struct LOADED_CELL_DATA;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration ENUM_LOD_MULT)
enum ENUM_LOD_MULT
{
    LOD_MULT_NONE = 0,
    LOD_MULT_OBJECTS = 1,
    LOD_MULT_ITEMS = 2,
    LOD_MULT_ACTORS = 3,
    LOD_MULT_TREES = 4,
    LOD_MULT_LANDSCAPE = 5,
    LOD_MULT_DISTANTLOD = 6,
    LOD_MULT_ACTOR_BODY_PART = 7,
    LOD_MULT_RENDEREDMENU = 8,
    LOD_MULT_INVISIBLE = 9,
    LOD_MULT_SKY_CELL = 10,
    LOD_MULT_TOTAL = 11
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignments, the dereference, getPtr, Acquire
// and Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject) apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject) apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, the constructor with its parameter, the destructor)
class BSFixedString
{
public:
    BSFixedString(const char* apData);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};




// src: PDB 1.10.155 (base over the shared NiRefObject, virtual slots 2 to 39 with their parameters; the IsNode
// overload pair in descending slot order)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};

// src: PDB 1.10.155 (members, GetExtraData and its parameter; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    NiExtraData* GetExtraData(const BSFixedString& arName) const;

    // NiObjectNET::SetName(BSFixedString &&) (src: PDB 1.10.155): the shared map has no name at this address.
    void SetName(BSFixedString&& arName);

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};


// src: PDB 1.10.155 (member, GetBit and SetBit and their parameters)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }
    void SetBit(bool abTF, T aMask)
    {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    T Flags;
};


// src: PDB 1.10.155 (members, the default constructor; the size, 0x20)
class NiUpdateData
{
public:
    NiUpdateData(float aTime = 0.0f, unsigned int aFlags = 0)
        : fTime(aTime), pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    float fTime;
    unsigned char unknown004[4];
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
    unsigned char unknown01c[4];
};

// src: PDB 1.10.155 (base, virtual slots 40 to 57 with their parameters, members m_pkParent, m_kWorldBound and
// m_uFlags, Update and its parameter; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    // src: PC_PDB_2019 0x140042a00
    static void* operator new(unsigned __int64 blocksize)
    {
        return MemoryManager::Instance().Allocate(blocksize, 16, true);
    }

    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    void Update(NiUpdateData& arUpdateData);

    NiNode* m_pkParent;
    unsigned char unknown030[0x80];
    NiBound m_kWorldBound;
    unsigned char unknown0c0[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned char unknown110[0x10];
};

// src: PDB 1.10.155 (base, virtual slots 58 to 66 with their parameters (overload pairs in descending slot
// order); the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

// src: PDB 1.10.155 (base over the shared NiRefObject, AttachAlwaysRenderChild and its parameter; the size, 0xc8)
class BSPortalGraph : public NiRefObject
{
public:
    virtual ~BSPortalGraph();

    void AttachAlwaysRenderChild(NiAVObject* pkChild);

private:
    unsigned char unknown010[0xb8];
};

// src: PDB 1.10.155 (base, the constructor, SetLODMultType and its parameter, members fCurrentFade,
// fCurrentDecalFade and fPreviousMaxA; the size, 0x1c0)
class BSFadeNode : public NiNode
{
public:
    BSFadeNode();
    void SetLODMultType(ENUM_LOD_MULT aeType);

    unsigned char unknown140[0x60];
    float fCurrentFade;
    float fCurrentDecalFade;
    unsigned char unknown1a8[0xc];
    float fPreviousMaxA;
    float fCurrentShaderLODLevel;
    float fPreviousShaderLODLevel;
};

// src: PDB 1.10.155 (base, the constructor, members fLeafAmplitudeRefr and fLeafFrequency; the size, 0x1e0)
class BSLeafAnimNode : public BSFadeNode
{
public:
    BSLeafAnimNode();

    float fSqrDistanceToCamera;
    float fLeafAmplitudeRefr;
    float fLeafFrequency;
    float fRunningTime;
    float fPreviousTimer;
    unsigned char unknown1d4[0xc];
};


// src: PDB 1.10.155 (base)
class NiShadeProperty : public NiProperty
{
public:
    virtual ~NiShadeProperty();
    virtual bool SetupGeometry(BSGeometry*);
};

// src: PDB 1.10.155 (base, the nested enumeration EShaderPropertyFlag with its enumerator, member ulFlags,
// GetFlag and its parameter; the size, 0x70)
class BSShaderProperty : public NiShadeProperty
{
public:
    enum EShaderPropertyFlag
    {
        BSSP_FLAG_TREE_ANIM = 0x3d
    };

    bool GetFlag(unsigned int auiFlag) const { return (ulFlags & (1ULL << auiFlag)) != 0; }

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    unsigned char unknown038[0x38];
};

// src: PDB 1.10.155 (base, members kModelBound and spProperties, QShaderProperty; the size, 0x160)
class BSGeometry : public NiAVObject
{
public:
    BSShaderProperty* QShaderProperty() const { return static_cast<BSShaderProperty*>(spProperties[1].getPtr()); }

    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    unsigned char unknown140[0x20];
};

// src: PDB 1.10.155 (base, member fExtraLeafAnimDatas, the static member TagS, QLeafAnimParams and its
// parameters; the size, 0xb0)
class BSPackedCombinedGeomDataExtra : public NiExtraData
{
public:
    void QLeafAnimParams(float& arfRefAmplitude, float& arfFrequency) const
    {
        arfRefAmplitude = fExtraLeafAnimDatas[0];
        arfFrequency = fExtraLeafAnimDatas[1];
    }

    static const BSFixedString TagS;

    unsigned char unknown018[0x88];
    float fExtraLeafAnimDatas[2];
    bool bOwnShapeData;
    unsigned char unknown0a9[0x7];
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base; the member template Add)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    template <class TItem>
    unsigned int Add(TItem aItem);
};

// src: PC_PDB_2019 0x1403cd3c0
template <class T, class TAllocator>
template <class TItem>
unsigned int BSTArray<T, TAllocator>::Add(TItem aItem)
{
    unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    if (uiIndex != (unsigned int)-1)
    {
        TItem aItemCopy(aItem);
        new (static_cast<T*>(this->QBuffer()) + uiIndex) T(aItemCopy);
    }
    return uiIndex;
}

// src: PDB 1.10.155 (class BGSCombinedCellGeometryDB and its nested DBTraits with ArgsType)
class BGSCombinedCellGeometryDB
{
public:
    class Data;

    struct DBTraits
    {
        struct ArgsType;
    };
};

namespace BSResource
{
    template <class TDBTraits>
    class EntryDB;

    // src: PDB 1.10.155 (class template EntryDBTraits with its nested CArgs)
    template <class TDBTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // src: PDB 1.10.155 (class template Entry: the member Data; the size, 0x30)
    template <class TObject, class TArgs>
    class Entry
    {
    public:
        unsigned char unknown000[0x20];
        TObject Data;
        unsigned char unknown028[0x8];
    };

    // src: PDB 1.10.155 (class template RHandleType: the member pEntry and the dereferences)
    template <class TEntry, class TEntryDB>
    class RHandleType
    {
    public:
        TEntry* operator->() const { return pEntry; }

        TEntry* pEntry;
    };
}

// src: PDB 1.10.155 (members PreCombinedA, hCombinedGeometry and spPortalGraph; the size, 0x218)
struct LOADED_CELL_DATA
{
    unsigned char unknown000[0xc0];
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> PreCombinedA;  // c0
    unsigned char unknown0d8[0xb0];
    BSResource::RHandleType<
        BSResource::Entry<BGSCombinedCellGeometryDB::Data *,
                          BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                                    BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >
        hCombinedGeometry;  // 188
    unsigned char unknown190[0x28];
    NiPointer<BSPortalGraph> spPortalGraph;  // 1b8
    unsigned char unknown1c0[0x58];
};

// src: PDB 1.10.155 (base, the size, 0x10)
class TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName();

private:
    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (bases, members sCellFlags, pWorldSpace and pLoadedData; the size, 0xf0)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned char unknown042[0x86];
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;
    unsigned char unknown0d8[0x18];
};

// src: PDB 1.10.155 (base, the size, 0x10)
class TESTexture
{
public:
    virtual ~TESTexture();

private:
    unsigned char unknown008[0x8];
};

// src: PDB 1.10.155 (bases, member spPortalGraph, GetPortalGraph; the size, 0x2d0)
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture
{
public:
    BSPortalGraph* GetPortalGraph();

private:
    unsigned char unknown040[0x120];
    NiPointer<BSPortalGraph> spPortalGraph;
    unsigned char unknown168[0x168];
};

// src: PC_PDB_2019 0x1400431d0
int BSsprintf(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

// src: PC_PDB_2019 0x1401cfac0 (ConfigureFadeNodeRange and its parameters)
void ConfigureFadeNodeRange(BSFadeNode& arNode, float afDistance, bool abUnknown);

// src: PC_PDB_2019: the INI preference setting uGridsToLoad
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

// BSPackedCombinedGeomDataExtra::TagS (src: PDB 1.10.155), a .data string the shared map does not name
extern BSFixedString BSPackedCombinedGeomDataExtra_TagS;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (class TESObjectCELL::BuildCollectedObjectsForRefs::__l136::<lambda_d9f67374fabd858d6f53c7d65ae3d1a3>::()::__l214::<lambda_0693e0c7bda52bb46ecfc4de6ec55248>: its captures in their order)
class lambda_0693e0c7bda52bb46ecfc4de6ec55248
{
public:
    TESObjectCELL* const& __this;
    unsigned int& auiKey;
    unsigned int& uichild;
    NiPointer<BSFadeNode>& ptoproot;
    NiNode*& apAttach;

    BSContainer::ForEachResult operator()(NiAVObject* apObj) const;
};

// src: PDB 1.10.155 0x1403cc5c0
BSContainer::ForEachResult lambda_0693e0c7bda52bb46ecfc4de6ec55248::operator()(NiAVObject* apObj) const
{
    BSGeometry* pGeometry = apObj->IsGeometry();
    BSShaderProperty* pShaderProperty = pGeometry ? pGeometry->QShaderProperty() : 0;  // Q14: the geometry's shader property, or null when there is no geometry, kept for the bytes (the PDB lists no such local); 840 B with it (exact), 838 B without (757 B differ)
    NiPointer<BSFadeNode> spFadeNode;
    if (pShaderProperty &&
        (pShaderProperty->ulFlags & (1ULL << BSShaderProperty::BSSP_FLAG_TREE_ANIM)) > 0)
    {
        spFadeNode = new BSLeafAnimNode;
        float leafAnimParams[2] = { 0.0f, 0.0f };
        if (BSPackedCombinedGeomDataExtra* pExtraData =
                static_cast<BSPackedCombinedGeomDataExtra*>(pGeometry->GetExtraData(BSPackedCombinedGeomDataExtra_TagS)))
            pExtraData->QLeafAnimParams(leafAnimParams[0], leafAnimParams[1]);
        static_cast<BSLeafAnimNode*>(spFadeNode.getPtr())->fLeafAmplitudeRefr = leafAnimParams[0];
        static_cast<BSLeafAnimNode*>(spFadeNode.getPtr())->fLeafFrequency = leafAnimParams[1];
    }
    else
    {
        spFadeNode = new BSFadeNode;
    }

    char pname[260];
    BSsprintf(pname, sizeof(pname), "%08X_%08X_OC_%u", __this->iFormID & 0xffffff, auiKey, uichild++);
    spFadeNode->SetName(BSFixedString(pname));
    spFadeNode->AttachChild(apObj, true);
    spFadeNode->m_uFlags.SetBit(ptoproot->m_uFlags.GetBit(0x1000), 0x1000);
    NiUpdateData ud;
    spFadeNode->Update(ud);
    if (spFadeNode->m_kWorldBound.m_fRadius > 2048.0f)
        spFadeNode->SetLODMultType(LOD_MULT_DISTANTLOD);
    ConfigureFadeNodeRange(*spFadeNode.getPtr(), static_cast<float>(uGridsToLoad.uValue.u), false);
    if (apAttach)
    {
        apAttach->AttachChild(spFadeNode.getPtr(), true);
    }
    else
    {
        BSPortalGraph* apPortalGraph = __this->pLoadedData && __this->pLoadedData->spPortalGraph
                                           ? __this->pLoadedData->spPortalGraph.getPtr()
                                           : !(__this->sCellFlags & 1) && __this->pWorldSpace
                                                 ? __this->pWorldSpace->GetPortalGraph()
                                                 : 0;
        apPortalGraph->AttachAlwaysRenderChild(spFadeNode.getPtr());
    }
    __this->pLoadedData->PreCombinedA.Add(spFadeNode);
    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_lambda_0693e0c7_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
