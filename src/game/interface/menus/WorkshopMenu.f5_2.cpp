// Functions of game/interface/menus/WorkshopMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "types/NiCamera.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "enums/Interface3D.h"
#include "enums/UI_DEPTH_PRIORITY.h"

// @f4 0x140bf3410  game/interface/menus/WorkshopMenu.cpp:2282
namespace ns_WorkshopMenu_LoadDisplay3D {
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool Scaleform_GFx_Value_ObjectInterface_Invoke(ObjectInterface *self, void *data, Value *result,
                   const char *name, const Value *args, size_t argCount,
                   bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_UInt = 4,
    VT_DisplayObject = 10,
    VTC_TypeMask = 0x8f
  };
  union ValueUnion {
    uint32_t UValue;
    void *pData;
  };

  Value(uint32_t value) : pObjectInterface(0), Type(VT_UInt) {
    mValue.UValue = value;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool Invoke(const char *name, Value *result, const Value *args,
              size_t argCount) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, result, name, args,
                         argCount, IsDisplayObject());
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class TESForm {
public:
  char pad00[0x14];
  unsigned formID;
};
class TESBoundObject;

extern void NiNode_DetachAllChildren(NiNode *self);

struct WorkshopMenuGeometry {
  char pad00[0x28];
  NiNode *spRoot;
};

namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
  virtual ~NewInventoryMenuItemLoadTask();
  char pad08[0x28];
  long refCount;
  char pad34[0x9c];
  TESForm *pForm;
  char padd8[0x14];
  unsigned uniqueID;
};
} // namespace nsInventory3DManager
typedef nsInventory3DManager::NewInventoryMenuItemLoadTask LoadTask;

template <class T> class NiPointer {
public:
  ~NiPointer() {
    T *p = ptr;
    if (p) {
      if (_InterlockedDecrement(&p->refCount) == 0)
        delete p;
    }
  }
  T *operator->() const { return ptr; }
  T *ptr;
};

template <class First, class Second> struct BSTTuple {
  First first;
  Second second;
};
typedef BSTTuple<NiPointer<LoadTask>, NiPoint3> LoadEntry;

struct __declspec(align(16)) BaseLoadedInventoryModel {
  BaseLoadedInventoryModel(const BaseLoadedInventoryModel &);
  ~BaseLoadedInventoryModel();
  TESForm *pForm;
  TESBoundObject *pBoundObj;
  NiAVObject *sp3D;
  char pad18[0x28];
};
struct DisplayItemModel : BaseLoadedInventoryModel {
  float fItemRotation;
  unsigned uiUniqueID;
  unsigned short usColumn;
  unsigned short us4a;
  unsigned short usRow;
};
typedef BSTTuple<DisplayItemModel, TESObjectREFR *> DisplayEntry;

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self);

template <class T> class BSTArray {
public:
  BSTArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
  }
  ~BSTArray() {
    Clear();
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
  }
  void Clear() {
    T *items = static_cast<T *>(allocator.data);
    if (items) {
      unsigned count = base.size;
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      allocator.Deallocate();
      base.size = 0;
    }
  }
  struct iterator {
    T *p;
    iterator(T *a) : p(a) {}
    T *operator->() const { return p; }
    T &operator*() const { return *p; }
    iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const T *o) const { return p != o; }
  };
  iterator begin() {
    T *p = static_cast<T *>(allocator.data);
    if (!base.size)
      p = 0;
    return iterator(p);
  }
  T *end() {
    if (!base.size)
      return 0;
    return static_cast<T *>(allocator.data) + base.size;
  }
  T &operator[](unsigned i) { return static_cast<T *>(allocator.data)[i]; }
  unsigned size() const { return base.size; }
  void Remove(unsigned index) {
    if (base.size == 1) {
      T *items = static_cast<T *>(allocator.data);
      if (items) {
        unsigned count = base.size;
        for (unsigned i = 0; i < count; ++i)
          items[i].~T();
        base.size = 0;
      }
    } else {
      (*this)[index].~T();
      base.MoveItems(allocator.data, index, index + 1, base.size - index - 1,
                     sizeof(T));
      --base.size;
    }
  }

  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};

namespace Workshop {
class WorkshopMenuNode {
public:
  char pad00[0x38];
  TESForm *pForm;
};
} // namespace Workshop
using Workshop::WorkshopMenuNode;

class WorkshopMenu;
struct BuildListLambda {
  WorkshopMenu *menu;
  bool *abLeft;
  BSTArray<LoadEntry> *tmploadTaskA;
};
struct PruneLambda {
  PruneLambda(BSTArray<LoadEntry> *a) : tmploadTaskA(a) {}
  BSTArray<LoadEntry> *tmploadTaskA;
};
extern void Workshop_WorkshopMenuNode_VisitSelectedChildren_lambda_433b68d9(WorkshopMenuNode *self, BuildListLambda &fn,
                          unsigned short a, unsigned b, bool c);
extern void BSTArray_ConditionalRemove_nsInventory3DManager(BSTArray<LoadEntry> *self, const PruneLambda &fn,
                          unsigned a);
extern unsigned BSTArray_Add_nsInventory3DManager_NewInventoryMenuItemLoadTask(BSTArray<LoadEntry> *self,
                              const LoadEntry &aValue);
extern void BSTArray_Remove_nsInventory3DManager(BSTArray<LoadEntry> *self, unsigned aiIndex,
                          unsigned aiHowMany);
extern unsigned short Workshop_uiCurrentRow;
struct SelectedLambda;
extern bool WorkshopMenu_lambda_75145c06_operator_call(const SelectedLambda *fn, DisplayEntry entry,
                          unsigned short row);
struct SelectedLambda {
  WorkshopMenu *menu;
  unsigned *uiselectedIndexOffset;
  WorkshopMenuNode **pnode;
};
extern bool Workshop_WorkshopMenuNode_FindLocation(WorkshopMenuNode *self, unsigned aUniqueID,
                          unsigned short &aOUTRow, unsigned short &aOUTColumn);
extern bool Workshop_GetAvailableCount(unsigned &auiTotalAvailable, unsigned auiRow,
                          unsigned auiColumn);
extern void nsWorkshopMenu_Fade3D(NiAVObject *apObj, float aAlpha);
extern WorkshopMenuNode *Workshop_GetSelectedWorkshopMenuNode(unsigned auiRow, unsigned &auiColumn);
extern unsigned Workshop_GetStoredItemCount(const TESForm &arItem);
extern unsigned Workshop_GetWorkshopMenuNodeOriginFileIndex(const WorkshopMenuNode &arNode);

struct SameTask {
  BSTArray<LoadEntry>::iterator &it;
  bool operator()(const LoadEntry &entry) const {
    LoadTask *a = entry.first.ptr;
    LoadTask *b = it->first.ptr;
    return a->pForm == b->pForm && a->uniqueID == b->uniqueID;
  }
};
template <class Array, class Pred>
__forceinline unsigned FindIndex(Array &array, const Pred &pred) {
  unsigned found = 0xffffffff;
  unsigned count = array.size();
  for (unsigned i = 0; i < count && found == 0xffffffff; ++i) {
    if (pred(array[i]))
      found = i;
  }
  return found;
}

__forceinline unsigned FindSelectedIndex(BSTArray<DisplayEntry> &array,
                                         const SelectedLambda &pred) {
  unsigned found = 0xffffffff;
  unsigned count = array.size();
  for (unsigned i = 0; i < count && found == 0xffffffff; ++i) {
    if (WorkshopMenu_lambda_75145c06_operator_call(&pred, array[i], Workshop_uiCurrentRow))
      found = i;
  }
  return found;
}

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned n) : previous(etMemContextS) {
    etMemContextS = n;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};

extern WorkshopMenuNode Workshop_RootNode;
extern float fWorkshopFadeOut3DAlpha_uValue_str;

class WorkshopMenu {
protected:
  void LoadDisplay3D(bool abLeft, bool);
  void SetItemCount(unsigned auiCount);
  void SetPositionRotationAndStoredItemCount(TESBoundObject *pboundObj,
                                             NiAVObject *pobj, unsigned uirow,
                                             unsigned uicolumn,
                                             float afItemRotation);
  void UpdateValidDirectionArrows();

public:

  void *vtbl;
  char pad08[0x18];
  Value menuObj;
  char pad40[0xc0];
  BSTArray<NiPoint3> Item3DPositions[4];
  BSTArray<DisplayEntry> DisplayItemModelsA;
  char pad178[0x178];
  BSTArray<LoadEntry> spLoadTaskA;
  char pad308[8];
  float UpDownGlassCurrent;
  char pad314[0x6c];
  WorkshopMenuGeometry *spDisplayGeometry;
  char pad388[0xa6];
  bool bInEditMode;
};

// src: PC_PDB_2019 0x140bf3410
void WorkshopMenu::LoadDisplay3D(bool abLeft, bool) {
  MemoryContextScope context(0x42);
  NiNode_DetachAllChildren(spDisplayGeometry->spRoot);
  SetItemCount(0);

  BSTArray<LoadEntry> tmploadTaskA;
  BuildListLambda lambda = {this, &abLeft, &tmploadTaskA};
  Workshop_WorkshopMenuNode_VisitSelectedChildren_lambda_433b68d9(&Workshop_RootNode, lambda, 0, 0, true);
  BSTArray_ConditionalRemove_nsInventory3DManager(&spLoadTaskA, PruneLambda(&tmploadTaskA), 0);

  {
  BSTArray<LoadEntry>::iterator it = tmploadTaskA.begin();
  LoadEntry *last = tmploadTaskA.end();
  for (; it != last; ++it) {
    SameTask same = {it};
    unsigned found = FindIndex(spLoadTaskA, same);
    if (found == 0xffffffff)
      BSTArray_Add_nsInventory3DManager_NewInventoryMenuItemLoadTask(&spLoadTaskA, *it);
  }
  }
  tmploadTaskA.Clear();

  for (unsigned uiIndex = 0; uiIndex < DisplayItemModelsA.size(); ++uiIndex) {
    unsigned loadIndex = 0xffffffff;
    for (unsigned j = 0; loadIndex == 0xffffffff && j < spLoadTaskA.size();
         ++j) {
      if (spLoadTaskA[j].first->pForm->formID ==
              DisplayItemModelsA[uiIndex].first.pForm->formID &&
          spLoadTaskA[j].first->uniqueID ==
              DisplayItemModelsA[uiIndex].first.uiUniqueID) {
        loadIndex = j;
        DisplayItemModelsA[uiIndex].first.usRow =
            static_cast<unsigned short>(spLoadTaskA[j].second.x);
        DisplayItemModelsA[uiIndex].first.usColumn =
            static_cast<unsigned short>(spLoadTaskA[j].second.y);

        bool moving = fabsf(UpDownGlassCurrent) > 0.01f;
        unsigned uirow = DisplayItemModelsA[uiIndex].first.usRow;
        if ((moving && DisplayItemModelsA[uiIndex].first.usRow < 3 && uirow > 1) ||
            (!moving && DisplayItemModelsA[uiIndex].first.usRow < 2 && uirow > 0)) {
          if (!(abLeft && uirow == 1 &&
                DisplayItemModelsA[uiIndex].first.usColumn >=
                    Item3DPositions[1].size())) {
            NiAVObject *pobj = DisplayItemModelsA[uiIndex].first.sp3D;
            SetPositionRotationAndStoredItemCount(
                DisplayItemModelsA[uiIndex].first.pBoundObj, pobj, uirow,
                DisplayItemModelsA[uiIndex].first.usColumn,
                DisplayItemModelsA[uiIndex].first.fItemRotation);
            spDisplayGeometry->spRoot->AttachChild(pobj, true);
          }
        }
        if (!bInEditMode) {
          unsigned total = 0;
          unsigned short row = 0;
          unsigned short column = 0;
          float alpha;
          if (Workshop_WorkshopMenuNode_FindLocation(&Workshop_RootNode,
                            DisplayItemModelsA[uiIndex].first.uiUniqueID, row,
                            column) &&
              Workshop_GetAvailableCount(total, row, column) && total <= 0)
            alpha = fWorkshopFadeOut3DAlpha_uValue_str;
          else
            alpha = 1.0f;
          nsWorkshopMenu_Fade3D(DisplayItemModelsA[uiIndex].first.sp3D, alpha);
        }
      }
    }
    if (loadIndex == 0xffffffff) {
      DisplayItemModelsA.Remove(uiIndex);
      --uiIndex;
    } else {
      BSTArray_Remove_nsInventory3DManager(&spLoadTaskA, loadIndex, 1);
    }

    unsigned uiselectedIndexOffset = 0;
    WorkshopMenuNode *pnode =
        Workshop_GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uiselectedIndexOffset);
    SelectedLambda selected = {this, &uiselectedIndexOffset, &pnode};
    unsigned selectedIndex = FindSelectedIndex(DisplayItemModelsA, selected);
    if (selectedIndex != 0xffffffff) {
      unsigned nextOffset;
      WorkshopMenuNode *pnext = Workshop_GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow + 1, nextOffset);
      unsigned stored = (pnode && !pnext && pnode->pForm)
                            ? Workshop_GetStoredItemCount(*pnode->pForm)
                            : 0;
      {
        Value arg(stored);
        menuObj.Invoke("SetItemCount", 0, &arg, 1);
      }
      unsigned isNew = pnode ? Workshop_GetWorkshopMenuNodeOriginFileIndex(*pnode) : 0;
      {
        Value arg(isNew);
        menuObj.Invoke("SetItemIsNew", 0, &arg, 1);
      }
    } else {
      Value arg(0u);
      menuObj.Invoke("SetItemCount", 0, &arg, 1);
    }
  }
  UpdateValidDirectionArrows();
}
}   // namespace ns_WorkshopMenu_LoadDisplay3D

// @f4 0x140bf7630  game/interface/menus/WorkshopMenu.cpp:937
namespace ns_WorkshopMenuGeometry_ctor {
class NiAVObject : public NiRefObject {
public:
  virtual void *GetRTTI() const;
  virtual const NiAVObject *IsNode() const;
  virtual NiAVObject *IsNode();
  virtual NiAVObject *IsSwitchNode();
  virtual NiAVObject *IsFadeNode();
  char sceneData[0x60 - sizeof(NiRefObject)];
  NiPoint3 translation;
  void SetTranslate(float x, float y, float z) {
    translation.x = x;
    translation.y = y;
    translation.z = z;
  }
};
class NiNode : public NiAVObject {
  char nodeData[0x140 - sizeof(NiAVObject)];

public:
  NiNode(unsigned);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 16, true);
  }
};
template <class T> struct NiPointer {
  T *p;
  NiPointer() : p(0) {}
  ~NiPointer() {
    if (p)
      p->DecRefCount();
  }
  void Set(T *next) {
    T *old = p;
    if (old != next) {
      if (next)
        next->IncRefCount();
      p = next;
      if (old)
        old->DecRefCount();
    }
  }
};
class SimpleAnimationGraphManagerHolder {
  char graphData[16];

protected:
  SimpleAnimationGraphManagerHolder();
  virtual ~SimpleAnimationGraphManagerHolder();
};
class BSIntrusiveRefCounted {
public:
  unsigned refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
};
class WorkshopMenuGeometry : public SimpleAnimationGraphManagerHolder,
                             public BSIntrusiveRefCounted {
  NiPointer<NiNode> spdbGlass, spDisplay3DRoot;

public:
  virtual ~WorkshopMenuGeometry();
  WorkshopMenuGeometry();
};
class NiColor {
public:
  float r, g, b;
  NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
};
class NiUpdateData {
public:
  float time;
  NiCamera* camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
struct ModelArgs {
  ModelArgs() throw()
      : iLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true),
        bFaceGenModel(false), bUseErrorMarker(true), bPerformProcess(true),
        bCreateFadeNode(true), bLoadTextures(true) {}
  int iLODFadeMult;
  unsigned uiLoadLevel;
  unsigned char bPrepareAfterLoad : 1;
  unsigned char bFaceGenModel : 1;
  unsigned char bUseErrorMarker : 1;
  unsigned char bPerformProcess : 1;
  unsigned char bCreateFadeNode : 1;
  unsigned char bLoadTextures : 1;
};
namespace Interface3D {
class Renderer {
public:
  char screens[0x53];
  bool bPostAA, bUseFullPremultAlpha;
  char viewInfo[3];
  bool UseLongRangeCamera;
  char targets[0x1c0 - 0x59];
  int iCustomRenderTarget, iCustomSwapTarget;
};
} // namespace Interface3D
extern Interface3D::Renderer *Interface3D_Renderer_Create(class BSFixedString const &astrName,
                                            int aeDepth, float aFOV,
                                            bool aAlwaysRenderWhenEnabled);
extern void Interface3D_Renderer_MainScreen_SetBackgroundMode(void *self, int aeMode);
extern void Interface3D_Renderer_Offscreen_SetRenderTargetSize(void *self, int aeSize);
extern void Interface3D_Renderer_Offscreen_SetDisplayMode(void *self, int aeMode, char const *apScreenGeomName,
                          char const *apScreenMaterialName);
extern void Interface3D_Renderer_Offscreen_SetPostEffect(void *self, int aeEffect);
extern void Interface3D_Renderer_Offscreen_SetDirectionalLight(void *self, float fXYPlaneAngle, float fZAngle,
                          class NiColor aDiffuse, float afDimmerVal);
extern void Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(void *self, char const *apMaskedGeomName,
                          char const *apMaskedMaterialName);
extern void Interface3D_Renderer_Offscreen_Set3D(void *self, class NiAVObject *ap3D);
extern int BSModelDB_Demand(char const *apNameText, void *arResult, void *arArgs);
extern void Interface3D_Renderer_MainScreen_SetScreenAttached3D(void *self, class NiAVObject *apRoot3D);
extern void NiAVObject_Update(NiAVObject *self, class NiUpdateData &arData);
extern bool SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_NiAVObject(SimpleAnimationGraphManagerHolder *self,
                          class NiAVObject &ar3DForInfo, int aePriority);
extern __declspec(thread) unsigned etMemContextS;
extern BSFixedString strWorkshopMenu3D;
extern float fWorkshopMenuItem3DCameraFOV_uValue_str, fWorkshopDirectionalLightXYAngle_uValue_str, fWorkshopDirectionalLightZAngle_uValue_str, fWorkshopDirectionalLIghtDimmer_uValue_str,
    fWorkshopMenuItemGlassPosition_uValue_str;

extern float fWorkshopDirectionalLightColorR_uValue_str, fWorkshopDirectionalLightColorG_uValue_str, fWorkshopDirectionalLightColorB_uValue_str;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned n) : previous(etMemContextS) {
    etMemContextS = n;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x140bf7630
WorkshopMenuGeometry::WorkshopMenuGeometry() {
  MemoryContext context(66);
  spDisplay3DRoot.Set(new NiNode(0));
  Interface3D::Renderer *renderer =
      Interface3D_Renderer_Create(strWorkshopMenu3D, UIDP_3D_UNDER_HUD, fWorkshopMenuItem3DCameraFOV_uValue_str, false);
  if (renderer) {
    Interface3D_Renderer_MainScreen_SetBackgroundMode(renderer, ::Interface3D::BG_LIVE);
    Interface3D_Renderer_Offscreen_SetRenderTargetSize(renderer, ::Interface3D::OM_FULL_FRAME);
    Interface3D_Renderer_Offscreen_SetDisplayMode(renderer, 2, 0, "Materials\\Interface\\HUDGlass.BGEM");
    Interface3D_Renderer_Offscreen_SetPostEffect(renderer, ::Interface3D::PE_NONE);
    renderer->UseLongRangeCamera = true;
    renderer->bPostAA = true;
    renderer->bUseFullPremultAlpha = true;
    Interface3D_Renderer_Offscreen_SetDirectionalLight(renderer, fWorkshopDirectionalLightXYAngle_uValue_str, fWorkshopDirectionalLightZAngle_uValue_str,
                  NiColor(fWorkshopDirectionalLightColorR_uValue_str, fWorkshopDirectionalLightColorG_uValue_str, fWorkshopDirectionalLightColorB_uValue_str),
                  fWorkshopDirectionalLIghtDimmer_uValue_str);
    Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(renderer, 0, "Materials\\Interface\\ModMenuShadow.BGEM");
    renderer->iCustomRenderTarget = 37;
    renderer->iCustomSwapTarget = -1;
    Interface3D_Renderer_Offscreen_Set3D(renderer, spDisplay3DRoot.p);
    ModelArgs dbArgs;
    float ratio = static_cast<float>(BSGraphics_gState_uiBackBufferWidth) / BSGraphics_gState_uiBackBufferHeight;
    if (!(fabsf(1.6f - ratio) > 0.0001f))
      BSModelDB_Demand("Interface/WorkshopMenu/WorkshopMenuGlass16x10.nif",
                    &spdbGlass, &dbArgs);
    else
      BSModelDB_Demand("Interface/WorkshopMenu/WorkshopMenuGlass.nif", &spdbGlass,
                    &dbArgs);
    Interface3D_Renderer_MainScreen_SetScreenAttached3D(renderer, spdbGlass.p->IsFadeNode());
    spdbGlass.p->SetTranslate(0, fWorkshopMenuItemGlassPosition_uValue_str, 0);
    NiUpdateData updateData;
    NiAVObject_Update(spdbGlass.p, updateData);
    if (spdbGlass.p)
      SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_NiAVObject(this, *spdbGlass.p, IO_TASK_PRIORITY_MID);
  }
}
}   // namespace ns_WorkshopMenuGeometry_ctor
