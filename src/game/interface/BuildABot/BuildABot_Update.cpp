#include "Actor.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include <math.h>
#include "BSExtraData.h"
#include "NiPoint3.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "types/BSInputEventQueue.h"
#include "types/BSInputEventReceiver.h"

// Smart pointer of the engine (not in the kit). The assignment reads the old pointer inside the inequality test:
// that order is what makes the resolver body below EQUAL at its own address.
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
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

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The game keeps the resolved pointer in a register across later calls, which cl does only with the resolver's
// body visible. The PDB name is BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

// Not in the kit: the animation graph manager, its intrusive pointer (count at +8, scalar deleting destructor in
// slot 0) and the update record.
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  long iRefCount;
};
template <> class BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> {
public:
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    BSAnimationGraphManager *pobject = pPtr;
    if (pobject && !_InterlockedDecrement(&pobject->iRefCount))
      delete pobject;
  }
  BSAnimationGraphManager *pPtr;
};
typedef BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> AnimGraphManagerPtr;

struct BSAnimationUpdateData {
  float fTimeStep;
  NiPoint3* pPad08;
  IPostAnimationChannelUpdateFunctor* pPad10;
  unsigned char ucFlags[6];
  BSAnimationUpdateData(float afTimeStep) : fTimeStep(afTimeStep), pPad08(0), pPad10(0) {
    ucFlags[0] = 0;
    ucFlags[1] = 0;
    ucFlags[2] = 1;
    ucFlags[3] = 1;
    ucFlags[4] = 1;
    ucFlags[5] = 0;
  }
};
// Q14 stand-in (map gap): the game destroys the load stream with a direct call to 0x140f8f910 (11 bytes, folded; the
// symbol map has no destructor name there, so ~IAnimationStreamRead stays unresolved). The constructor therefore
// stores the mapped vtable of AnimationStreamLoadGame (0x142c897f8) by hand and the destructor calls the address name.
extern void *AnimationStreamLoadGame_vftable[];
class AnimationStreamLoadGame;
extern void AnimationStreamLoadGame_dtor(AnimationStreamLoadGame *self);
class AnimationStreamLoadGame {
public:
  AnimationStreamLoadGame(void *apData) : pVftable(AnimationStreamLoadGame_vftable), pData(apData) {}
  ~AnimationStreamLoadGame() { AnimationStreamLoadGame_dtor(this); }
  void **pVftable;
  void *pData;
};

// The 3D root the reference returns from vtable slot 0x460 (flags at +0x108, scale at +0x118); not in the kit.
class NiAVObject {
public:
  char pad000[0x108];
  unsigned long long uiFlags;
  bool IsSelectiveUpdate() const { return ((uiFlags >> 0x25) & 1) != 0; }
  char pad110[0x8];
  float fScale;
};

// The kit's TESObjectREFR and IAnimationGraphManagerHolder carry no usable virtual list: the slots the game calls.
inline NiAVObject *Get3D(TESObjectREFR *apRef) {
  typedef NiAVObject *(*Fn)(TESObjectREFR *);
  return reinterpret_cast<Fn>((*reinterpret_cast<void **const *>(apRef))[0x460 / 8])(apRef);
}
inline void Update3DPosition(TESObjectREFR *apRef, bool abWarp) {
  typedef void (*Fn)(TESObjectREFR *, bool);
  reinterpret_cast<Fn>((*reinterpret_cast<void **const *>(apRef))[0x280 / 8])(apRef, abWarp);
}
inline bool GetAnimationGraphManager(IAnimationGraphManagerHolder *apHolder, AnimGraphManagerPtr &arOut) {
  typedef bool (*Fn)(IAnimationGraphManagerHolder *, AnimGraphManagerPtr &);
  return reinterpret_cast<Fn>((*reinterpret_cast<void **const *>(apHolder))[0x20 / 8])(apHolder, arOut);
}

class ExtraDataList;
namespace BuildABot {
struct ModTreeNode;
struct ChangeRegistrationForTransformDelta {
  Actor *pRobot;
  bool bRegister;
};
} // namespace BuildABot
struct VisithkbGraphFunctor {
  BuildABot::ChangeRegistrationForTransformDelta *pFunctor;
};
struct NiUpdateData {
  float fTime;
  long long iPad08;
  long long iCount;
  unsigned int FadeNodeDepth;
};
struct SelectedMod {
  char pad00[0x20];
  void **ppMods;
  char pad28[0x8];
  unsigned int uiModCount;
  char pad34[0x48 - 0x34];
  unsigned int uiModIndex;
  unsigned char ucModFlag;
};

// Callees by address name: most are members (BSInputEventQueue::StartInputProcessing, IAnimationGraphManagerHolder,
// Actor::UpdateMagic, AIProcess, ExtraDataList::GetByType) of classes the kit lays out without those members, so the
// object is passed as an explicit first argument (the same rcx the listing loads).
extern void BSInputEventQueue_StartInputProcessing(BSInputEventQueue *self, BSInputEventReceiver &arReceiver);
extern bool IAnimationGraphManagerHolder_HasAnimationGraphManager(const IAnimationGraphManagerHolder *self);
extern void BuildABot_InitializeAnimation(Actor &arRobot);
extern void BuildABot_BuildModTree();
extern void Actor_UpdateMagic(Actor *self, float afDelta);
extern bool AIProcess_AreInitialSubGraphsLoaded(AIProcess *self, const Actor &arActor, int aePriority);
extern void BSAnimationGraphManager_ForEachAnimationGraph_BuildABot(BSAnimationGraphManager *self, VisithkbGraphFunctor &arFunctor);
// PDB: LoadAnimationGraphManager(IAnimationStreamRead &); takes the stand-in above (same object, same register).
extern bool IAnimationGraphManagerHolder_LoadAnimationGraphManager(IAnimationGraphManagerHolder *self, AnimationStreamLoadGame &arReadFrom);
extern bool IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData(IAnimationGraphManagerHolder *self, const BSAnimationUpdateData &arUpdateData);
extern bool BuildABot_InitializeToIdleAnimation(Actor &arActor, bool abInstant);
extern void NiAVObject_Update(NiAVObject *apObject, NiUpdateData *apRequest);
extern unsigned short AIProcess_GetAll3DUpdateFlags(const AIProcess *self);
extern void ImageSpaceEffectVatsTarget_SetOverrideColor(float aRed, float aGreen, float aBlue);
extern bool BuildABot_VATSHighlightUtils_UpdateGeometry(void *apSelectedMod, unsigned char ucModIndex);
extern void BuildABot_VATSHighlightUtils_ClearHighlightedMod();
extern void AIProcess_Update3dModel(AIProcess *self, Actor *apActor, bool abQueueUpdate);
extern bool BuildABot_ModTreeNode_AddNodesFor3DConnectPoints(BuildABot::ModTreeNode &arRoot, NiAVObject *ap3d);
extern BSExtraData *ExtraDataList_GetExtraData(ExtraDataList *self, unsigned char acType);
extern bool BuildABot_UpdateRobotAndModTreeSelection(TESObjectREFR &arRobot, BSExtraData *apObjectInstanceExtra);
extern void BuildABot_UpdateSelectionExcludedMods();
extern void BuildABot_UpdateActorModEffects(Actor &arRobot);
extern void BuildABot_UpdateRobot3D(Actor &arRobot);
extern void BuildABot_PreviewMod(void *apNewMod);

extern bool BuildABot_bEnabled;
extern BSInputEventQueue *BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern BSInputEventReceiver BuildABot_inputHandler;
extern ObjectRefHandle BuildABot_hBuildRobot;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern unsigned __int64 appTimer_uiLastTime;
extern float appTimer_fDelta;
extern float BuildABot_VATSHighlightUtils_fCurrentRemoveFade;
extern bool BuildABot_InitializedAnimation;
extern BuildABot::ModTreeNode *BuildABot_pModRootNode;
extern BuildABot::ModTreeNode *BuildABot_pCurrentModNode;
extern bool BuildABot_bQueueAnimInit;
extern void *BuildABot_AnimLoadFormBuffer_Buffer_pBuffer;
extern char BuildABot_AnimLoadFormBuffer;
extern bool BuildABot_ItemCardUpdateQueued;
extern bool BuildABot_bPhantomMod;
extern bool BuildABot_Inpsect3dConnectPointsForModNodes;
extern BSExtraData *BuildABot_pOriginalObjectInstanceExtra;
extern void *BuildABot_pQueuedPreviewMod;
extern bool BuildABot_QueuedPreviewMod;

// Reference conversion: the game takes the holder base (+0x48) without a null test.
inline IAnimationGraphManagerHolder &AnimHolder(TESObjectREFR &arRef) { return arRef; }
inline Actor *AsActor(TESObjectREFR *apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0; }

namespace BuildABot {
// src: PC_PDB_2019 0x1409e79a0
void Update() {
  if (BuildABot_bEnabled)
    BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BuildABot_inputHandler);
  NiPointer<TESObjectREFR> sprobot;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ObjectRefHandle(BuildABot_hBuildRobot), sprobot);
  if (BuildABot_hBuildRobot.iBits != BSUntypedPointerHandle_21_5_hNull) {
    BuildABot_VATSHighlightUtils_fCurrentRemoveFade = fabsf(sinf((float)appTimer_uiLastTime * 0.001f * 5.0f));
    TESObjectREFR *robot = sprobot.m_pObject;
    if (robot) {
      Actor *actor = AsActor(robot);
      if (!BuildABot_InitializedAnimation) {
        if (IAnimationGraphManagerHolder_HasAnimationGraphManager(&AnimHolder(*robot)) && actor)
          BuildABot_InitializeAnimation(*actor);
      }
      if (!BuildABot_pModRootNode) {
        if (Get3D(robot)) {
          if (Get3D(robot)->IsSelectiveUpdate()) {
            BuildABot_BuildModTree();
            BuildABot_pCurrentModNode = BuildABot_pModRootNode;
          }
        }
      }
      Actor_UpdateMagic(actor, 0.0f);
      if (BuildABot_bQueueAnimInit) {
        if (AIProcess_AreInitialSubGraphsLoaded(actor->pCurrentProcess, *actor, 7)) {
          ChangeRegistrationForTransformDelta moveRegisterFunctor;
          moveRegisterFunctor.pRobot = actor;
          moveRegisterFunctor.bRegister = true;
          VisithkbGraphFunctor hkbgraphVisitor;
          hkbgraphVisitor.pFunctor = &moveRegisterFunctor;
          {
            AnimGraphManagerPtr spmanager;
            if (GetAnimationGraphManager(&AnimHolder(*actor), spmanager))
              BSAnimationGraphManager_ForEachAnimationGraph_BuildABot(spmanager.pPtr, hkbgraphVisitor);
          }
          robot = sprobot.m_pObject;
          if (BuildABot_AnimLoadFormBuffer_Buffer_pBuffer) {
            AnimationStreamLoadGame loadStream(&BuildABot_AnimLoadFormBuffer);
            IAnimationGraphManagerHolder_LoadAnimationGraphManager(&AnimHolder(*robot), loadStream);
          } else {
            BSAnimationUpdateData updateData(appTimer_fDelta);
            IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData(&AnimHolder(*robot), updateData);
            BuildABot_InitializeToIdleAnimation(*actor, true);
            BSAnimationUpdateData updateDataTest(0.0f);
            IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData(&AnimHolder(*robot), updateDataTest);
          }
          Update3DPosition(robot, true);
          BuildABot_bQueueAnimInit = false;
          BuildABot_ItemCardUpdateQueued = true;
        }
      }
      if (Get3D(sprobot.m_pObject)) {
        NiUpdateData request;
        request.fTime = (float)appTimer_uiLastTime * 0.001f;
        request.iPad08 = 0;
        request.iCount = 1;
        request.FadeNodeDepth = 0;
        NiAVObject_Update(Get3D(sprobot.m_pObject), &request);
      }
      BSAnimationUpdateData upd(appTimer_fDelta);
      IAnimationGraphManagerHolder_UpdateAnimationGraphManager_BSAnimationUpdateData(&AnimHolder(*robot), upd);
      Update3DPosition(robot, true);
      if (actor->pCurrentProcess) {
        if (AIProcess_GetAll3DUpdateFlags(actor->pCurrentProcess) == 0 && BuildABot_pCurrentModNode) {
          if (BuildABot_bPhantomMod)
            ImageSpaceEffectVatsTarget_SetOverrideColor(0.5f, 1.0f, 0.5f);
          else
            ImageSpaceEffectVatsTarget_SetOverrideColor(1.0f, 1.0f, 0.5f);
          SelectedMod *sel = reinterpret_cast<SelectedMod *>(BuildABot_pCurrentModNode);
          if (sel) {
            unsigned char ucFlag = sel->ucModFlag;
            BuildABot_VATSHighlightUtils_UpdateGeometry(sel->uiModIndex < sel->uiModCount ? sel->ppMods[sel->uiModIndex] : 0, ucFlag);
          }
        } else if (!BuildABot_pCurrentModNode) {
          BuildABot_VATSHighlightUtils_ClearHighlightedMod();
        }
        AIProcess_Update3dModel(actor->pCurrentProcess, actor, false);
      }
      if (Get3D(actor)) {
        if (1.0f > Get3D(actor)->fScale)
          Get3D(actor)->fScale = 1.0f;
      }
    }
  }
  if (BuildABot_Inpsect3dConnectPointsForModNodes && BuildABot_pModRootNode && sprobot.m_pObject) {
    TESObjectREFR *robot = sprobot.m_pObject;
    bool ok = BuildABot_ModTreeNode_AddNodesFor3DConnectPoints(*BuildABot_pModRootNode, Get3D(robot));
    BuildABot_Inpsect3dConnectPointsForModNodes = false;
    if (ok) {
      Actor *actor = AsActor(robot);
      BSExtraData *extra = BuildABot_pOriginalObjectInstanceExtra;
      if (!extra)
        extra = ExtraDataList_GetExtraData(robot->spExtraList.pPtr, 0x35);
      if (BuildABot_UpdateRobotAndModTreeSelection(*robot, extra) && actor) {
        BuildABot_UpdateSelectionExcludedMods();
        BuildABot_UpdateActorModEffects(*actor);
        BuildABot_UpdateRobot3D(*actor);
      }
    }
  }
  if (BuildABot_QueuedPreviewMod) {
    BuildABot_PreviewMod(BuildABot_pQueuedPreviewMod);
    BuildABot_pQueuedPreviewMod = 0;
    BuildABot_ItemCardUpdateQueued = true;
  }
}
} // namespace BuildABot
