// Functions of shared/tesforms/gameplay/BGSCameraShot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/NiTransformData.h"
#include "types/NiCamera.h"
#include "types/NiNode.h"
#include "BSFixedString.h"
#include "types/TESModel.h"

// @f4 0x1404a3100  shared/tesforms/gameplay/BGSCameraShot.cpp:390
namespace ns_BGSCameraShot_InitCamera {
struct RefHandle {
  unsigned handle;
  RefHandle() : handle(0) {}
  RefHandle(const RefHandle &other) : handle(other.handle) {}
  ~RefHandle() { handle = 0; }
  static RefHandle get(TESObjectREFR *ref);
};
extern RefHandle BSUntypedPointerHandle_21_5_hNull;
extern RefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *);
inline RefHandle RefHandle::get(TESObjectREFR *ref) {
  if (ref && !(ref->m_uiRefCount & 0x3ff))
    return BSUntypedPointerHandle_21_5_hNull;
  return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
}
extern void BSFixedString_operator_assign(BSFixedString *, const BSFixedString *);
extern unsigned BSFixedString_QLength(const BSFixedString *);
struct NiRTTI {
  const char *name;
  const NiRTTI *parent;
};
extern NiRTTI NiCamera_ms_RTTI, NiSingleInterpController_ms_RTTI, NiTransformInterpolator_ms_RTTI, NiPathInterpolator_ms_RTTI;
class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  volatile long references;
  bool IsKindOf(const NiRTTI *type) const {
    for (const NiRTTI *it = GetRTTI(); it; it = it->parent)
      if (it == type)
        return true;
    return false;
  }
};
class NiTransformInterpolator : public NiObject {
public:
  char animationState[0x28];
  NiTransformData *m_spData;
  void GetRotData(unsigned &numKeys) const {
    if (m_spData)
      numKeys = m_spData->m_usNumRotKeys;
    else
      numKeys = 0;
  }
};
class NiNode : public NiObject {
public:
  char sceneData[0x118];
  NiObject **children;
  unsigned short capacity, count;
  NiObject *GetAt(unsigned i) const { return count > i ? children[i] : 0; }
};
struct LoadedModel {
  char state[0x20];
  NiNode *node;
};
struct ModelArgs {
  unsigned lodFadeMult, loadLevel;
  unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1,
      performProcess : 1, createFadeNode : 1, loadTextures : 1;
  ~ModelArgs() {}
  ModelArgs()
      : lodFadeMult(0), loadLevel(0), prepareAfterLoad(1), faceGenModel(0),
        useErrorMarker(1), performProcess(1), createFadeNode(0),
        loadTextures(1) {}
};
extern int BSModelDB_Demand_BSResource(const char *, LoadedModel **,
                         const ModelArgs &args = ModelArgs());
struct CameraNodePtr {
  NiNode *ptr;
  void set(NiNode *next) {
    NiNode *old = ptr;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->references);
      ptr = next;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct BGSCameraShotContext {
  char locationState[0x60];
  struct SpringState {
    float position[3], velocity[3], springConstant;
  } TargetOffscreenSpring;
  char otherSprings[0x74];
  RefHandle hAttackerRef, hTargetRef;
  CameraNodePtr spCameraNode;
  NiAVObject* spImagespaceTarget;
  LoadedModel *hCameraHandle;
  BSFixedString PrevCameraModel;
  unsigned eCamUser;
  float fTargetOffscreenBorder, fCameraPosPitch, fCameraPosYaw;
  signed char cCameraHasRotation;
  bool bResetSprings, bReferenceRelative, bSynchronizedAnimActive;
};
extern BGSCameraShotContext *BGSCameraShot_rContext;
struct NiUpdateData {
  float time;
  NiCamera* camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  explicit NiUpdateData(float t)
      : time(t), camera(0), flags(1), renderObjects(0), fadeNodeDepth(0) {}
};
extern void SetPhase(NiNode *, float);
extern void ProcessForwardableRequest(void *, void *);
struct Controller;
struct ControllerMethods {
  void (*other[54])();
  NiObject *(*interpolator)(Controller *, unsigned);
};
struct Controller {
  ControllerMethods *methods;
};
extern Controller *NiObjectNET_GetController(NiNode *, const NiRTTI *);
extern NiObject *NiObject_DynamicCast_BipedAnim_2(const NiRTTI *, NiObject *);
class BGSCameraShot {
  char form[32];
  TESModel model;
  char imageSpace[16];
  struct CAMERA_SHOT_DATA {
    unsigned modes[3], flags;
    char settings[48];
  } Data;

public:
  bool followsPlayback() const { return ((Data.flags >> 5) & 1) != 0; }
  enum CAM_USER { Default, Player, Synchronized };
  void InitCamera(TESObjectREFR *, TESObjectREFR *, float, CAM_USER, float,
                  float);
};
// src: PC_PDB_2019 0x1404a3100
void BGSCameraShot::InitCamera(TESObjectREFR *apAttackerRef,
                               TESObjectREFR *apTargetRef,
                               float afPlaybackTimer, CAM_USER aeCamUser,
                               float afTargetOffscreenBorder,
                               float afTargetOffscreenSpring) {
  if (aeCamUser == Synchronized) {
    BGSCameraShotContext *context = BGSCameraShot_rContext;
    context->bSynchronizedAnimActive = false;
    context->fCameraPosPitch = context->fCameraPosYaw = 0;
  }
  BGSCameraShot_rContext->eCamUser = aeCamUser;
  BGSCameraShot_rContext->fTargetOffscreenBorder = afTargetOffscreenBorder;
  BGSCameraShot_rContext->TargetOffscreenSpring.springConstant = afTargetOffscreenSpring;
  BGSCameraShot_rContext->bReferenceRelative = aeCamUser == Synchronized;
  BGSCameraShot_rContext->hAttackerRef = RefHandle::get(apAttackerRef);
  BGSCameraShot_rContext->hTargetRef = RefHandle::get(apTargetRef);
  BGSCameraShot_rContext->bResetSprings =
      BGSCameraShot_rContext->PrevCameraModel.pData != model.cModel.pData ||
      followsPlayback();
  BSFixedString_operator_assign(&BGSCameraShot_rContext->PrevCameraModel, &model.cModel);
  if (BSFixedString_QLength(&model.cModel) &&
      !BSModelDB_Demand_BSResource(model.GetModel(), &BGSCameraShot_rContext->hCameraHandle))
    BGSCameraShot_rContext->spCameraNode.set(BGSCameraShot_rContext->hCameraHandle->node);
  NiNode *node = BGSCameraShot_rContext->spCameraNode.ptr;
  NiObject *child = node ? node->GetAt(0) : 0;
  if (!(child ? (child->IsKindOf(&NiCamera_ms_RTTI) ? child : 0) : 0))
    BGSCameraShot_rContext->spCameraNode.set(0);
  if (BGSCameraShot_rContext->spCameraNode.ptr) {
    NiUpdateData UpdateData(afPlaybackTimer);
    if (followsPlayback())
      SetPhase(BGSCameraShot_rContext->spCameraNode.ptr, -afPlaybackTimer);
    ProcessForwardableRequest(BGSCameraShot_rContext->spCameraNode.ptr, &UpdateData);
    if (BGSCameraShot_rContext->cCameraHasRotation == -1) {
      Controller *controller =
          NiObjectNET_GetController(BGSCameraShot_rContext->spCameraNode.ptr, &NiSingleInterpController_ms_RTTI);
      if (controller) {
        NiObject *interp = controller->methods->interpolator(controller, 0);
        NiTransformInterpolator *transform =
            interp ? (interp->IsKindOf(&NiTransformInterpolator_ms_RTTI)
                          ? static_cast<NiTransformInterpolator *>(interp)
                          : 0)
                   : 0;
        if (transform) {
          unsigned numKeys;
          transform->GetRotData(numKeys);
          if (numKeys)
            BGSCameraShot_rContext->cCameraHasRotation = 1;
        } else if (NiObject_DynamicCast_BipedAnim_2(&NiPathInterpolator_ms_RTTI, interp))
          BGSCameraShot_rContext->cCameraHasRotation = 1;
        if (BGSCameraShot_rContext->cCameraHasRotation == -1)
          BGSCameraShot_rContext->cCameraHasRotation = 0;
      }
    }
  }
}
}   // namespace ns_BGSCameraShot_InitCamera

// @f4 0x1404a3530  shared/tesforms/gameplay/BGSCameraShot.cpp:484
namespace ns_BGSCameraShot_SetCameraLocation {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : radiusBits(0) {}
  NiBound &operator=(const NiBound &b) {
    center = b.center;
    radius = b.radius;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO, NiPoint3_INFINITY_POINT3;
class BSFixedString {
public:
  BSFixedString(const char *);
  ~BSFixedString();
  const char *entry;
  const char *QString() const;
};
struct CameraTransform {
  char transformState[0xd0];
  NiPoint3 direction;
};
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long references;
  BSFixedString name;
  char sceneState[0xa0 - 0x18];
  NiPoint3 position;
  float scale;
  NiBound worldBound;
  CameraTransform *TESObjectREFR_FindReferenceFor3D();
  void NiObjectNET_SetName_2(const BSFixedString &);
  NiAVObject *NiNode_ctor(unsigned);
  long release() {
    long left = _InterlockedDecrement(&references);
    if (!left)
      DeleteThis();
    return left;
  }
};
struct NiAVObjectRef {
  NiAVObject *node;
  void operator=(NiAVObject *incoming) {
    if (node != incoming) {
      NiAVObject *previous = node;
      if (incoming)
        _InterlockedIncrement(&incoming->references);
      node = incoming;
      if (previous)
        previous->release();
    }
  }
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
int FormatTextBuffer(char *, size_t, const char *, ...);
struct ShotState {
  NiPoint3 position, velocity;
  float time;
  NiPoint3 startDirection, offset;
  char targetState[0xc0 - 0x34];
  NiPoint3 direction;
  NiAVObjectRef follow;
  NiAVObject *location;
  char viewSettings[0x129 - 0xe0];
  bool reset;
};
extern ShotState *BGSCameraShot_rContext;
struct BGSCameraShot {
  char formAndModel[0x60];
  struct CameraShotData {
    unsigned modes[3];
    unsigned flags;
  } Data;
  bool KeepLocation() const { return ((Data.flags >> 6) & 1) != 0; }
  void SetCameraLocation(NiAVObject *apLocation);
};
// src: PC_PDB_2019 0x1404a3530
void BGSCameraShot::SetCameraLocation(NiAVObject *apLocation) {
  bool keep = KeepLocation() ||
              (BGSCameraShot_rContext->location == apLocation && !BGSCameraShot_rContext->reset);
  if (apLocation && (!BGSCameraShot_rContext->location || !keep)) {
    BGSCameraShot_rContext->position.x = apLocation->position.x;
    BGSCameraShot_rContext->position.y = apLocation->position.y;
    BGSCameraShot_rContext->position.z = apLocation->position.z;
    BGSCameraShot_rContext->startDirection = NiPoint3_INFINITY_POINT3;
    BGSCameraShot_rContext->offset = NiPoint3_ZERO;
    CameraTransform *transform = apLocation->TESObjectREFR_FindReferenceFor3D();
    BGSCameraShot_rContext->direction = transform ? transform->direction : NiPoint3_INFINITY_POINT3;
  } else {
    BGSCameraShot_rContext->direction = NiPoint3_INFINITY_POINT3;
  }
  BGSCameraShot_rContext->velocity = NiPoint3_ZERO;
  BGSCameraShot_rContext->location = apLocation;
  if (Data.flags & 1)
    BGSCameraShot_rContext->follow = apLocation;
  else if (apLocation) {
    NiBound nodeBound;
    char nodeName[260];
    FormatTextBuffer(nodeName, sizeof(nodeName), "Don't follow location, '%s'",
                     apLocation->name.QString()
                         ? apLocation->name.QString()
                         : "NO NAME");
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NiAVObject *node = static_cast<NiAVObject *>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140, 16, true));
    BGSCameraShot_rContext->follow = node ? node->NiNode_ctor(0) : 0;
    NiAVObject *namedNode = BGSCameraShot_rContext->follow.node;
    namedNode->NiObjectNET_SetName_2(BSFixedString(nodeName));
    NiAVObject *follow = BGSCameraShot_rContext->follow.node;
    nodeBound.center = apLocation->position;
    follow->worldBound = nodeBound;
    follow->position = apLocation->position;
  }
}
}   // namespace ns_BGSCameraShot_SetCameraLocation

// @f4 0x1404a3e50  shared/tesforms/gameplay/BGSCameraShot.cpp:594
namespace ns_BGSCameraShot_SetCameraTargetRef {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &p) {
    float fw = p.w, fz = p.z, fy = p.y, fx = p.x;
    x = fx;
    y = fy;
    z = fz;
    w = fw;
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 entry[3];
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound() : radiusBits(0) {}
  NiBound &operator=(const NiBound &b) {
    center = b.center;
    radius = b.radius;
    return *this;
  }
};

class BSFixedString {
public:
  BSFixedString(const char *);
  ~BSFixedString();
  const char *pEntry;
};

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  char pad0c[0x70 - 0x0c];
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  NiBound worldBound;
  void NiObjectNET_SetName_2(BSFixedString &&amName);
};
class NiNode : public NiAVObject {
public:
  NiNode *NiNode_ctor(unsigned auiChildCount);
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *p) : m_pObject(p) {
    if (m_pObject)
      _InterlockedIncrement(&m_pObject->m_uiRefCount);
  }
  ~NiPointer() {
    if (m_pObject && !_InterlockedDecrement(&m_pObject->m_uiRefCount))
      m_pObject->DeleteThis();
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

class TESObjectREFR {
public:
  virtual void v00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
  virtual void InitComponent(); virtual void v05(); virtual void v06(); virtual void InitializeData();
  virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
  virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
  virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
  virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
  virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
  virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
  virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
  virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
  virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
  virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
  virtual void IsMagicItem(); virtual void IsWater(); virtual void v32(); virtual void v33();
  virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
  virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
  virtual const char *GetFormEditorID() const;
  char pad08[0xd0 - 0x08];
  NiPoint3 location;
  NiMatrix3 &GetOrientation(NiMatrix3 &arRot) const;
};

class BGSCameraShot {
public:
  char pad00[0xa8];
  void SetCameraTarget(NiAVObject *apTarget);
  void SetCameraTargetRef(TESObjectREFR *apRef);
};

// src: PC_PDB_2019 0x1404a3e50
void BGSCameraShot::SetCameraTargetRef(TESObjectREFR *apRef) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  NiNode *pNode =
      static_cast<NiNode *>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140, 16, true));
  NiPointer<NiNode> spNode(pNode ? pNode->NiNode_ctor(0) : 0);
  NiBound nodeBound;
  NiPoint3 pos;
  pos = apRef->location;
  spNode->NiObjectNET_SetName_2(BSFixedString(apRef->GetFormEditorID()));
  spNode->translate = pos;
  NiMatrix3 refRot;
  apRef->GetOrientation(refRot);
  spNode->rotate = refRot;
  nodeBound.center = pos;
  spNode->worldBound = nodeBound;
  SetCameraTarget(spNode);
}
}   // namespace ns_BGSCameraShot_SetCameraTargetRef

// @f4 0x1404a59c0  bsanimation/BSAnimationGraphManager.h:157
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_GetRagdollPoseAABBFunctor_operator_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager_ForEachAnimationGraph_GetRagdollPoseAABBFunctor(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = RagdollSystemUtils_GetRagdollPoseAABBFunctor_operator_call(context, &container->list.begin()[index]);
    }
}

// @f4 0x1404a5b20  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSCameraShot_99_43_6_ctor {
// The constructor of ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 99 (0x63); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSCameraShot;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSCameraShot, 99, 43, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSCameraShot_99_43_6_ctor

// @f4 0x1404a5ec0
namespace ns_ConcreteObjectFormFactory_BGSCameraShot_99_43_6_dtor {
// The destructor of ConcreteFormFactory<BGSCameraShot, 99>: clears the factory slot of form type 99 (0x63), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSCameraShot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSCameraShot_99_43_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSCameraShot_99_43_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSCameraShot, 99>::ConcreteObjectFormFactory_BGSCameraShot_99_43_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSCameraShot_99_43_6_dtor

// @f4 0x1404a5ef0
namespace ns_BGSCameraShotContext_dtor {


namespace BSModelDB { struct DBTraits {}; }

namespace BSResource {
template <class D> class EntryDB;
template <class D, class DB> struct EntryDBTraits { struct CArgs {}; };
struct EntryBase {};
template <class T, class A> class Entry : public EntryBase {};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T> class EntryQueue {
    unsigned int lock;
    T* head;
    T** tail;
public:
    void Push(T* apEntry);
};
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

namespace BSSpring {
template<class T> struct SpringState { T position, velocity; float time; };
}

namespace BSResource {
template <class T, uint32_t N> class EntryBucketQueue {
public:
    EntryQueue<T> buckets[N];
    volatile uint32_t step;  // CommonLibF4 BSResource_EntryBucketQueue.h:13
    void Push(T* entry, uint32_t delay) {
        delay += step;  // Q14: accumulate the absolute step before wrapping it.
        buckets[delay & (N - 1)].Push(entry);
    }
};
template <class D> class EntryDB {
public:
    uint8_t pad[0x88700];
    EntryBucketQueue<ModelEntry, 512> releaseQueue;
    void Release(ModelEntry* entry) {
        if (EntryDBBaseUtil::ReleaseEntryAction(entry))
            releaseQueue.Push(entry, 511);
    }
};
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource {
template <class T, class DB> class RHandleType {
public:
    T* pEntry;
    ~RHandleType() { if (pEntry) BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(pEntry); }
};
}

class BGSCameraShotContext {
public:
    ~BGSCameraShotContext();
    BSSpring::SpringState<NiPoint3> LocationSpring;
    BSSpring::SpringState<NiPoint3> LocationRadiusSpring;
    BSSpring::SpringState<float> LocationPitchSpring;
    BSSpring::SpringState<NiPoint3> TargetSpring;
    BSSpring::SpringState<NiPoint3> TargetOffscreenSpring;
    BSSpring::SpringState<NiPoint3> TargetRefrPosSpring;
    BSSpring::SpringState<NiPoint3> RotationOffsetSpring;
    NiPoint3A RefrRelativeLocationPos;
    NiPointer<NiAVObject> spLocationNode;
    NiAVObject* pPrevLocationNode;
    NiPointer<NiAVObject> spTargetNode;
    NiAVObject* pPrevTargetNode;
    unsigned int hAttackerRef;
    unsigned int hTargetRef;
    NiPointer<NiNode> spCameraNode;
    NiPointer<NiAVObject> spImagespaceTarget;
    BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > hCameraHandle;
    BSFixedString PrevCameraModel;
    int eCamUser;
    float fTargetOffscreenBorder;
    float fCameraPosPitch;
    float fCameraPosYaw;
    char cCameraHasRotation;
    bool bResetSprings;
    bool bReferenceRelative;
    bool bSynchronizedAnimActive;
    bool bEnableFOVChange;
    NiPoint3 CurrentCameraPos;
};

// src: PC_PDB_2019 0x1404a5ef0
BGSCameraShotContext::~BGSCameraShotContext()
{
}
}   // namespace ns_BGSCameraShotContext_dtor

// @f4 0x1429cf7a0  shared/tesforms/gameplay/BGSCameraShot.cpp:49
namespace ns_init_bCameraShotAllowDeadzone {
// src: PC_PDB_2019 0x1429cf7a0: bCameraShotAllowDeadzone. One definition, two functions: its dynamic initializer 0x1429cf7a0 and its atexit
// destructor 0x142b6b640.
SettingT<GameSettingCollection> bCameraShotAllowDeadzone("bCameraShotAllowDeadzone", true);
}   // namespace ns_init_bCameraShotAllowDeadzone

// @f4 0x1429cf820  shared/tesforms/gameplay/BGSCameraShot.cpp:51
// src: PC_PDB_2019 0x1429cf820: fCameraShotActorRadiusStrength. One definition, two functions: its dynamic initializer 0x1429cf820 and its atexit
// destructor 0x142b6b680.
SettingT<GameSettingCollection> fCameraShotActorRadiusStrength("fCameraShotActorRadiusStrength", 0.8f);

// @f4 0x1429cf890  shared/tesforms/gameplay/BGSCameraShot.cpp:52
namespace ns_init_fCameraShotBaseActorRadiusSpring {
// src: PC_PDB_2019 0x1429cf890: fCameraShotBaseActorRadiusSpring. One definition, two functions: its dynamic initializer 0x1429cf890 and its atexit
// destructor 0x142b6b6c0.
SettingT<GameSettingCollection> fCameraShotBaseActorRadiusSpring("fCameraShotBaseActorRadiusSpring", 1.0f);
}   // namespace ns_init_fCameraShotBaseActorRadiusSpring

// @f4 0x1429cf900  shared/tesforms/gameplay/BGSCameraShot.cpp:54
// src: PC_PDB_2019 0x1429cf900: fCameraShotPitchAdjustDist. One definition, two functions: its dynamic initializer 0x1429cf900 and its atexit
// destructor 0x142b6b700.
SettingT<GameSettingCollection> fCameraShotPitchAdjustDist("fCameraShotPitchAdjustDist", 300.0f);

// @f4 0x1429cf970  shared/tesforms/gameplay/BGSCameraShot.cpp:53
namespace ns_init_fCameraShotPitchAdjustSpring {
// src: PC_PDB_2019 0x1429cf970: fCameraShotPitchAdjustSpring. One definition, two functions: its dynamic initializer 0x1429cf970 and its atexit
// destructor 0x142b6b740.
SettingT<GameSettingCollection> fCameraShotPitchAdjustSpring("fCameraShotPitchAdjustSpring", 1.0f);
}   // namespace ns_init_fCameraShotPitchAdjustSpring

// @f4 0x1429cf9e0  shared/tesforms/gameplay/BGSCameraShot.cpp:56
// src: PC_PDB_2019 0x1429cf9e0: fCameraShotRotationOffsetSpring. One definition, two functions: its dynamic initializer 0x1429cf9e0 and its atexit
// destructor 0x142b6b780.
SettingT<GameSettingCollection> fCameraShotRotationOffsetSpring("fCameraShotRotationOffsetSpring", 10.0f);

// @f4 0x1429cfa50  shared/tesforms/gameplay/BGSCameraShot.cpp:55
namespace ns_init_fCameraShotTargetReferencePosSpring {
// src: PC_PDB_2019 0x1429cfa50: fCameraShotTargetReferencePosSpring. One definition, two functions: its dynamic initializer 0x1429cfa50 and its atexit
// destructor 0x142b6b7c0.
SettingT<GameSettingCollection> fCameraShotTargetReferencePosSpring("fCameraShotTargetReferencePosSpring", 10.0f);
}   // namespace ns_init_fCameraShotTargetReferencePosSpring

// @f4 0x142b6b640
// src: PC_PDB_2019 0x1429cf7a0: bCameraShotAllowDeadzone. One definition, two functions: its dynamic initializer 0x1429cf7a0 and its atexit
// destructor 0x142b6b640.
SettingT<GameSettingCollection> bCameraShotAllowDeadzone("bCameraShotAllowDeadzone", true);

// @f4 0x142b6b680
namespace ns_atexit_fCameraShotActorRadiusStrength {
// src: PC_PDB_2019 0x1429cf820: fCameraShotActorRadiusStrength. One definition, two functions: its dynamic initializer 0x1429cf820 and its atexit
// destructor 0x142b6b680.
SettingT<GameSettingCollection> fCameraShotActorRadiusStrength("fCameraShotActorRadiusStrength", 0.8f);
}   // namespace ns_atexit_fCameraShotActorRadiusStrength

// @f4 0x142b6b6c0
// src: PC_PDB_2019 0x1429cf890: fCameraShotBaseActorRadiusSpring. One definition, two functions: its dynamic initializer 0x1429cf890 and its atexit
// destructor 0x142b6b6c0.
SettingT<GameSettingCollection> fCameraShotBaseActorRadiusSpring("fCameraShotBaseActorRadiusSpring", 1.0f);

// @f4 0x142b6b700
namespace ns_atexit_fCameraShotPitchAdjustDist {
// src: PC_PDB_2019 0x1429cf900: fCameraShotPitchAdjustDist. One definition, two functions: its dynamic initializer 0x1429cf900 and its atexit
// destructor 0x142b6b700.
SettingT<GameSettingCollection> fCameraShotPitchAdjustDist("fCameraShotPitchAdjustDist", 300.0f);
}   // namespace ns_atexit_fCameraShotPitchAdjustDist

// @f4 0x142b6b740
// src: PC_PDB_2019 0x1429cf970: fCameraShotPitchAdjustSpring. One definition, two functions: its dynamic initializer 0x1429cf970 and its atexit
// destructor 0x142b6b740.
SettingT<GameSettingCollection> fCameraShotPitchAdjustSpring("fCameraShotPitchAdjustSpring", 1.0f);

// @f4 0x142b6b780
namespace ns_atexit_fCameraShotRotationOffsetSpring {
// src: PC_PDB_2019 0x1429cf9e0: fCameraShotRotationOffsetSpring. One definition, two functions: its dynamic initializer 0x1429cf9e0 and its atexit
// destructor 0x142b6b780.
SettingT<GameSettingCollection> fCameraShotRotationOffsetSpring("fCameraShotRotationOffsetSpring", 10.0f);
}   // namespace ns_atexit_fCameraShotRotationOffsetSpring

// @f4 0x142b6b7c0
// src: PC_PDB_2019 0x1429cfa50: fCameraShotTargetReferencePosSpring. One definition, two functions: its dynamic initializer 0x1429cfa50 and its atexit
// destructor 0x142b6b7c0.
SettingT<GameSettingCollection> fCameraShotTargetReferencePosSpring("fCameraShotTargetReferencePosSpring", 10.0f);

// @f4 0x142b6b800
namespace ns_atexit_sCameraShotFactory {
// Destroys the global ConcreteFormFactory<BGSCameraShot, 99>: clears the factory slot of form type 99 (0x63), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSCameraShot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSCameraShot (form type 99).
extern ConcreteFormFactory<BGSCameraShot, 99> sCameraShotFactory;

// Destroys the global factory at shutdown.
void atexit_sCameraShotFactory()
{
    sCameraShotFactory.ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sCameraShotFactory
