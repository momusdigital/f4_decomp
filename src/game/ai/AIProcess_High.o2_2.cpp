// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSFaceGenAnimationData.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "types/NiNode.h"
#include "NiAVObject.h"
#include "types/BSFaceGenNiNode.h"
#include "types/HighProcessData.h"
#include "types/MiddleLowProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "NiPoint2.h"

// @f4 0x140e6ce20  game/ai/AIProcess_High.cpp:7458
namespace ns_AIProcess_PendingActorHeadData_PostProcess {
class Actor;
class TESObjectREFR;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  unsigned int QRefCount() const { return m_uiRefCount; }
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.iHandleEntryBits & 0x4000000) ||
          (rEntry.iHandleEntryBits & 0x3e00000) != uiAge ||
          (spSmartPointerOut->QRefCount() >> 11) != uiIndex) {
        spSmartPointerOut = 0;
      }
    } else
      spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
  }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void referenceSlot74();
    virtual void referenceSlot75();
    virtual void referenceSlot76();
    virtual void referenceSlot77();
    virtual void referenceSlot78();
    virtual void referenceSlot79();
    virtual void referenceSlot80();
    virtual void referenceSlot81();
    virtual void referenceSlot82();
    virtual void referenceSlot83();
    virtual void referenceSlot84();
    virtual void referenceSlot85();
    virtual void referenceSlot86();
    virtual void referenceSlot87();
    virtual void referenceSlot88();
    virtual void referenceSlot89();
    virtual void referenceSlot90();
    virtual void referenceSlot91();
    virtual void referenceSlot92();
    virtual void referenceSlot93();
    virtual void referenceSlot94();
    virtual void referenceSlot95();
    virtual void referenceSlot96();
    virtual void referenceSlot97();
    virtual void referenceSlot98();
    virtual void referenceSlot99();
    virtual void referenceSlot100();
    virtual void referenceSlot101();
    virtual void referenceSlot102();
    virtual void referenceSlot103();
    virtual void referenceSlot104();
    virtual void referenceSlot105();
    virtual void referenceSlot106();
    virtual void referenceSlot107();
    virtual void referenceSlot108();
    virtual void referenceSlot109();
    virtual void referenceSlot110();
    virtual void referenceSlot111();
    virtual void referenceSlot112();
    virtual void referenceSlot113();
    virtual void referenceSlot114();
    virtual void referenceSlot115();
    virtual void referenceSlot116();
    virtual void referenceSlot117();
    virtual void referenceSlot118();
    virtual void referenceSlot119();
    virtual void referenceSlot120();
    virtual void referenceSlot121();
    virtual void referenceSlot122();
    virtual void referenceSlot123();
    virtual void referenceSlot124();
    virtual void referenceSlot125();
    virtual void referenceSlot126();
    virtual void referenceSlot127();
    virtual void referenceSlot128();
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual void referenceSlot130();
    virtual void referenceSlot131();
    virtual void referenceSlot132();
    virtual void referenceSlot133();
    virtual void referenceSlot134();
    virtual void referenceSlot135();
    virtual void referenceSlot136();
    virtual void referenceSlot137();
    virtual void referenceSlot138();
    virtual void referenceSlot139();
    virtual NiAVObject* Get3D() const;
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x300 - 0x30];
    class AIProcess* pCurrentProcess;
};
class BSFaceGenPendingHeadData {
public:
    virtual void PostProcess();
    char queuedTask[0x60 - 8];
    class TESNPC* pNPC;
    ObjectRefHandle hActor;
    void* hFaceGenGeom;
    BSFaceGenNiNode* spFaceNode;
    bool bChargen, bPrepareForShaders, bCreated, bCustomizationPending, bForceBake, bUpdateBodyTint;
    void Attach(TESObjectREFR*);
};
class AIProcess {
public:
    class PendingActorHeadData : public BSFaceGenPendingHeadData {
    public:
        unsigned short usUpdateFlags;
        virtual void PostProcess() throw();
    };
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    BSFaceGenAnimationData* GetFaceAnimationData(Actor&);
    unsigned short GetAll3DUpdateFlags() const;
    void ClearAll3DUpdateFlags();
    void SetFaceSkinnedNode(BSFaceGenNiNode*);
    void ClearFaceAnimationData();
    void ResetEyeTracking(Actor*);
private:
    void DoUpdate3dModel(Actor*, unsigned short);
};
extern NiPoint2 PlayerEyeSwapUV;
extern const unsigned EyeTrackingService_uiInvalidEyeHandleC;
namespace EyeTrackingService { void RemoveEyeTarget(unsigned&, NiPoint2*); }
namespace BSClothUtils { bool RemoveClothFromWorld(NiAVObject&); }


// src: PC_PDB_2019 0x140e6ce20
void AIProcess::PendingActorHeadData::PostProcess() throw() {
    ObjectRefHandle actorHandle = hActor;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(actorHandle, spref);
    Actor* actor = 0;
    if (spref) actor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
    if (actor && actor->pCurrentProcess) {
        AIProcess* process = actor->pCurrentProcess;
        if (spFaceNode) {
            BSFaceGenAnimationData* anim = spFaceNode->spAnimationData;
            if (anim) anim->CopyDataForCharGen(process->GetFaceAnimationData(*actor));
        }
        usUpdateFlags |= process->GetAll3DUpdateFlags();
        usUpdateFlags &= ~0xc;
        process->ClearAll3DUpdateFlags();
        process->DoUpdate3dModel(actor, usUpdateFlags & 0x20);
        if (process->pHigh && process->pHigh->uiEyeTrackHandle != EyeTrackingService_uiInvalidEyeHandleC) {
            EyeTrackingService::RemoveEyeTarget(process->pHigh->uiEyeTrackHandle, &PlayerEyeSwapUV);
            process->pHigh->uiEyeTrackHandle = EyeTrackingService_uiInvalidEyeHandleC;
        }
        NiPointer<NiAVObject> root = actor->Get3D();
        if (root && root->IsNode()) {
            BSFaceGenNiNode* face = actor->GetFaceNodeSkinned();
            if (face && face->m_pkParent) {
                process->SetFaceSkinnedNode(0);
                BSClothUtils::RemoveClothFromWorld(*face);
                face->m_pkParent->DetachChild(face);
            }
        }
        process->ClearFaceAnimationData();
        Attach(spref);
        process->ResetEyeTracking(actor);
        process->DoUpdate3dModel(actor, usUpdateFlags & 0x113);
        if (process->pHigh)
            process->pHigh->bFaceGenLoadPending = false;
    }
}
}   // namespace ns_AIProcess_PendingActorHeadData_PostProcess
