#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include "NiPoint3.h"

#include "NiPoint2.h"
#include "TESObjectREFR.h"
#include "Workshop_WorkshopMenuNode.h"
#include "NiRefObject.h"

class BSFadeNode;
class NiRTTI;
class NiNode;
class NiSwitchNode;
class NiCamera;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    NiObject *Clone();
};
class NiAVObject : public NiObject {
public:
    char objectState[0x108 - 0x10];
    unsigned __int64 m_uFlags;
};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
public:
    char fadeData[0x1a0 - 0x110];
    float fCurrentFade;
    void DetermineMeshLODLevel(float);
};
extern bool BSFadeNode_bFadeEnabled, BSFadeNode_bDrawFadingEnabled, BSFadeNode_bMeshLODEnabled;
extern unsigned BSFadeNode_iFadeEnableCounter;
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
        T *p = rhs.ptr;
        if (p)
            p->IncRefCount();
        ptr = p;
    }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
// The created-form check takes the form itself.
extern bool TESForm_IsCreated(const TESForm *);
class TESBoundObject : public TESForm {};
class BGSModelMaterialSwap {
public:
    void SwapMaterials(NiAVObject *) const;
};
class TESModel {
public:
    struct Methods {
        void *base[9];
        BGSModelMaterialSwap *(*asMaterialSwap)(TESModel *);
    } *methods;
};
// The reference dispatches these three operations through its primary virtual table.
struct ReferenceMethods {
    void *base[134];
    NiAVObject *(*Load3D)(TESObjectREFR *, bool);
    void *modelMethods[9];
    TESModel *(*GetTESModel)(TESObjectREFR *);
    void *referenceMethods[25];
    void (*SetObjectReference)(TESObjectREFR *, TESBoundObject *);
};
static inline ReferenceMethods *ReferenceTable(TESObjectREFR *ref) {
    return *reinterpret_cast<ReferenceMethods **>(ref);
}
class AlchemyItem : public TESBoundObject {};
class BGSCreatedObjectManager {
public:
    void IncrementRef(AlchemyItem *);
};
extern BGSCreatedObjectManager *BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
struct CreatedFormPtr {
    TESForm *ptr;
    CreatedFormPtr(const CreatedFormPtr &rhs) : ptr(rhs.ptr) {
        TESForm *form = rhs.ptr;
        if (form && TESForm_IsCreated(form) && form->cFormType == 48)
            BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager->IncrementRef(static_cast<AlchemyItem *>(form));
    }
};
struct BaseLoadedInventoryModel {
    CreatedFormPtr spItemBase;
    TESBoundObject *pModelObj;
    NiPointer<NiAVObject> spModel;
    NiPoint2 PanMinima, PanMaxima;
    float fInitialDistance, fBoundRadius, HorizontalBound, VerticalBound, VerticalBoundOffset;
    BaseLoadedInventoryModel(TESForm *, TESBoundObject *, NiPointer<NiAVObject> &, float);
    ~BaseLoadedInventoryModel();
};
static const float initialRotation = 0.0f;
struct __declspec(align(16)) DisplayItemModel : BaseLoadedInventoryModel {
    float itemRotation;
    unsigned uniqueIndex;
    unsigned short column, index, row;
    DisplayItemModel(TESForm *form, TESBoundObject *object, NiPointer<NiAVObject> &model, float radius, unsigned id,
                     unsigned short c, unsigned short i, unsigned short r)
        : BaseLoadedInventoryModel(form, object, model, radius), itemRotation(initialRotation), uniqueIndex(id),
          column(c), index(i), row(r) {}
};
template <class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A &a, const B &b) : first(a), second(b) {}
};
template <class T> class MenuArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
    T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
namespace nsInventory3DManager {
class NewInventoryMenuItemLoadTask {
public:
    virtual ~NewInventoryMenuItemLoadTask();
    char taskState[0x28];
    long refCount;
    char modelRequests[0xd0 - 0x34];
    TESBoundObject *pFormToLoad;
    TESBoundObject *pBound;
    TESObjectREFR *pTempRef;
    float fAlpha;
    unsigned uiUniqueIndex;
    void DecRefCount() {
        if (!_InterlockedDecrement(&refCount))
            delete this;
    }
    void IncRefCount() { _InterlockedIncrement(&refCount); }
};
} // namespace nsInventory3DManager
class NiUpdateData {
public:
    float fTime;
    NiCamera *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
struct NodeMethods {
    void *inherited[58];
    void (*AttachChild)(NiNode *, NiAVObject *, bool);
};
struct WorkshopMenuGeometry {
    char geometry[0x28];
    NiNode *spDisplay3DRoot;
};
typedef BSTTuple<DisplayItemModel, TESObjectREFR *> DisplayEntry;
typedef BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3> LoadEntry;
// Add receives the display array and a reference to its new tuple.
extern unsigned BSTArray_Add_DisplayItemModel(MenuArray<DisplayEntry> *, const DisplayEntry &);
namespace Workshop {
bool GetAvailableCount(unsigned &, unsigned, unsigned);
}
namespace nsWorkshopMenu {
void Fade3D(NiAVObject *, float);
}
// Update receives the display root as its scene object.
extern void NiAVObject_Update(NiAVObject *, NiUpdateData &);
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);
extern Workshop::WorkshopMenuNode Workshop_RootNode;
extern float fWorkshopFadeOut3DAlpha_uValue_str;
struct GlassInterpolator {
    unsigned curve;
    float start, end, duration, time;
    bool finished;
};
class WorkshopMenu {
    char baseMenu[0x100];
    MenuArray<NiPoint3> Item3DPositions[4];
    MenuArray<DisplayEntry> DisplayItemModelsA;
    char inventoryAndCache[0x2f0 - 0x178];
    MenuArray<LoadEntry> spLoadTaskA;
    GlassInterpolator UpDownGlassAnimationInterpolator;
    GlassInterpolator LeftRightGlassAnimationInterpolator[4];
    WorkshopMenuGeometry *spDisplayGeometry;
    char menuState[0x42e - 0x388];
    bool bInEditMode;

protected:
    void SetPositionRotationAndStoredItemCount(TESBoundObject *, NiAVObject *, unsigned, unsigned, float);
    void FinishItemLoadTask(unsigned);
};

// src: PC_PDB_2019 0x140bf4fc0
void WorkshopMenu::FinishItemLoadTask(unsigned uiIndex) {
    NiPointer<NiAVObject> spnewModel;
    TESBoundObject *object = spLoadTaskA[uiIndex].first.ptr->pFormToLoad;
    TESObjectREFR *ref = spLoadTaskA[uiIndex].first.ptr->pTempRef;
    ReferenceTable(ref)->SetObjectReference(ref, object);
    NiAVObject *model = ReferenceTable(ref)->Load3D(ref, false);
    spnewModel = model ? static_cast<NiAVObject *>(model->Clone()) : 0;
    if (spnewModel.ptr) {
        BSFadeNode *fade = spnewModel.ptr->IsFadeNode();
        if (fade) {
            fade->m_uFlags |= 0x8000;
            fade->fCurrentFade = 1.0f;
            BSFadeNode_bFadeEnabled = false;
            BSFadeNode_bDrawFadingEnabled = false;
            BSFadeNode_iFadeEnableCounter = 0;
            BSFadeNode_bMeshLODEnabled = false;
            fade->DetermineMeshLODLevel(0.0f);
        }
        TESModel *base = ReferenceTable(ref)->GetTESModel(ref);
        if (base) {
            BGSModelMaterialSwap *swap = base->methods->asMaterialSwap(base);
            if (swap)
                swap->SwapMaterials(spnewModel.ptr);
        }
        unsigned next = DisplayItemModelsA.size;
        unsigned itemID = spLoadTaskA[uiIndex].first.ptr->uiUniqueIndex;
        unsigned short itemRow = static_cast<unsigned short>(spLoadTaskA[uiIndex].second.x);
        unsigned short itemIndex = static_cast<unsigned short>(spLoadTaskA[uiIndex].second.z);
        unsigned short itemColumn = static_cast<unsigned short>(spLoadTaskA[uiIndex].second.y);
        DisplayEntry item(
            DisplayItemModel(object, object, spnewModel, 1.0f, itemID, itemColumn, itemIndex, itemRow), ref);
        BSTArray_Add_DisplayItemModel(&DisplayItemModelsA, item);
        DisplayItemModel &added = DisplayItemModelsA[next].first;
        NiAVObject *node = added.spModel.ptr;
        NiUpdateData updateData;
        unsigned row = added.row, column = added.column;
        bool moving = fabsf(UpDownGlassAnimationInterpolator.end) > 0.01f;
        if ((moving && static_cast<unsigned short>(row) < 3 && row > 1 ||
             !moving && static_cast<unsigned short>(row) < 2 && row > 0) &&
            column < Item3DPositions[row].size) {
            SetPositionRotationAndStoredItemCount(object, node, row, column, initialRotation);
            NiNode *root = spDisplayGeometry->spDisplay3DRoot;
            NodeMethods *methods = *reinterpret_cast<NodeMethods **>(root);
            methods->AttachChild(root, node, true);
        }
        if (!bInEditMode) {
            float alpha = 1.0f;
            unsigned total = 0;
            unsigned short row = 0, column = 0;
            if (Workshop_RootNode.FindLocation(DisplayItemModelsA[next].first.uniqueIndex, row, column) &&
                Workshop::GetAvailableCount(total, row, column) && total <= 0u)
                alpha = fWorkshopFadeOut3DAlpha_uValue_str;
            nsWorkshopMenu::Fade3D(DisplayItemModelsA[next].first.spModel.ptr, alpha);
        }
        NiAVObject_Update(spDisplayGeometry->spDisplay3DRoot, updateData);
    } else {
        char buf[256];
        BSsprintf_char_uint64(buf, sizeof(buf), "Failed to load 3D for workshop object %08X",
                      object ? object->GetFormID() : 0);
    }
    spLoadTaskA[uiIndex].first = 0;
}
