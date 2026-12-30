#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include "Workshop_ContextData.h"
#include "Workshop_ExtraData.h"
#include "Workshop_WorkshopMenuNode.h"
#include "shared/HandleManager.h"
#include "NiAVObject.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTArrayConstIterator.h"
#include "types/BaseExtraList.h"
#include "types/BGSListForm.h"
#include "types/TaskQueueInterface.h"




class ExtraDataList {
public:
    void SetBendableSplineInfo(const float* sagMultiplier, const float* minSlack,
                               const NiPoint3* offset, const bool* invert);

    uint8_t referenceCountState[8];
    BaseExtraList list;
    BSReadWriteLock lock;
};

enum ITEM_REMOVE_REASON : int { kRemoveItem = 0 };

// Q14: Call member functions not declared on the shared TESObjectREFR/Actor headers using the x64 calling convention.
extern "C" int TESObjectREFR_GetInventoryCount_(const TESObjectREFR* reference, bool includeQuestItems, bool includeEquipped);
extern "C" void TESObjectREFR_RemoveAllItems_(TESObjectREFR* reference, TESObjectREFR* destination, ITEM_REMOVE_REASON reason);
extern "C" void Actor_SetProcessMe_(Actor* actor, bool process, bool update);
extern "C" void Actor_SetGhost_(Actor* actor, bool ghost);
extern "C" void Actor_SetUnconscious_(Actor* actor, bool unconscious);

void* ResolveExtraOrBaseReferenceData(const void* reference);

inline Actor* AsActor(TESObjectREFR* reference) {
    return reference->cFormType == 0x41 ? static_cast<Actor*>(reference) : nullptr;
}

class TESBoundObject : public TESForm {};


template <class T>
class BSScrapArray;
template <class A, class B>
struct BSTTuple;

class BGSConstructibleObject : public TESForm {
public:
    bool RefHasRequiredItems(TESObjectREFR& reference,
                             BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >* items,
                             bool allowPartial) const;

    uint8_t requirements[0x40];
    TESForm* createdObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
    unsigned int flags;
    BSHandleRefObject* reference;
};
extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    typedef ObjectRefHandle Handle;

    static bool GetSmartPointer(const ObjectRefHandle& handle, NiPointer<T>& pointer) {
        const unsigned indexMask = 0x1fffff;
        const unsigned ageMask = 0x3e00000;
        const unsigned activeMask = 0x4000000;
        if (handle.iBits) {
            unsigned int index = handle.iBits & indexMask;
            unsigned int age = handle.iBits & ageMask;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            pointer = static_cast<T*>(entry.reference);
            if (!(entry.flags & activeMask) || (entry.flags & ageMask) != age ||
                (pointer->m_uiRefCount >> 11) != index) {
                pointer = 0;
            }
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }

    static bool GetSmartPointer(ObjectRefHandle& handle, NiPointer<T>& pointer) {
        const unsigned indexMask = 0x1fffff;
        const unsigned ageMask = 0x3e00000;
        const unsigned activeMask = 0x4000000;
        if (handle.iBits) {
            unsigned int index = handle.iBits & indexMask;
            unsigned int age = handle.iBits & ageMask;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            pointer = static_cast<T*>(entry.reference);
            if (!(entry.flags & activeMask) || (entry.flags & ageMask) != age ||
                (pointer->m_uiRefCount >> 11) != index) {
                handle.iBits = 0;
                pointer = 0;
            }
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<typename Manager::Object> {
public:
    typedef typename Manager::Handle Handle;

    explicit BSPointerHandleSmartPointer(Handle& handle) { Manager::GetSmartPointer(handle, *this); }
    explicit BSPointerHandleSmartPointer(const Handle& handle) { Manager::GetSmartPointer(handle, *this); }
};

typedef BSPointerHandleSmartPointer<ObjectRefHandleManager> ObjectRefHandleSmartPointer;

class PlayerCharacter : public Actor {
public:
    static bool IsGodMode();

    uint8_t playerState[0xb1c - sizeof(Actor)];
    uint32_t workshopTargetHandle;
};
static_assert(sizeof(Actor) == 0x490, "Actor layout");

class VatsEffectControl {
public:
    static void Disable(bool disable);
};


class ImageSpaceEffectVatsTarget {
public:
    static void SetOverrideColor(float red, float green, float blue);
};

extern NiPointer<PlayerCharacter> pPlayer;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern SettingT<INISettingCollection> fWorkshopSplineMinSlack;
extern SettingT<INISettingCollection> fWireConnectEffectColorR;  // fWireConnectEffectColorR
extern SettingT<INISettingCollection> fWireConnectEffectColorG;  // fWireConnectEffectColorG
extern SettingT<INISettingCollection> fWireConnectEffectColorB;  // fWireConnectEffectColorB
extern SettingT<INISettingCollection> bWorkshopForceGreenDefaultShader;  // bWorkshopForceGreenDefaultShader
extern SettingT<INISettingCollection> bWorkshopShaderOutlineByDefault;  // bWorkshopShaderOutlineByDefault
extern SettingT<INISettingCollection> fWorkshopShaderOutlineBurstAmount;  // fWorkshopShaderOutlineBurstAmount
extern SettingT<INISettingCollection> fWorkshopShaderSolidBurstAmount;  // fWorkshopShaderSolidBurstAmount
extern float ImageSpaceEffectVatsTarget_fBurstAmount;
extern void ImageSpaceEffectVatsTarget_ClearOverrideColor();  // Clears the shader override color.

inline const Workshop::ExtraData* GetWorkshopExtraData(const TESObjectREFR& ref) {
    ExtraDataList& extra = *ref.spExtraList.pPtr;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(extra.lock);
    const uint8_t kWorkshopExtraData = 0xbf;
    return static_cast<Workshop::ExtraData*>(extra.list.GetExtraData(kWorkshopExtraData));
}


template <class T, class A>
inline BSTArrayConstIterator<T> begin(const BSTArray<T, A>& arr) {
    return BSTArrayConstIterator<T>(arr.size == 0 ? nullptr : static_cast<const T*>(arr.data));
}

template <class T, class A>
inline BSTArrayConstIterator<T> end(const BSTArray<T, A>& arr) {
    return BSTArrayConstIterator<T>(arr.size == 0 ? nullptr : static_cast<const T*>(arr.data) + arr.size);
}

namespace Workshop {
struct DeletedItemInfo {
    uint32_t baseFormID;
};

inline unsigned int FindDeletedCreatedObject(const ExtraData& data, unsigned int formID) {
    unsigned int index = 0;
    for (DeletedItemInfo* item : data.DeletedItemA) {
        if (item->baseFormID == formID) {
            return index;
        }
        ++index;
    }
    return UINT32_MAX;
}

enum HighlightMode {
    kDefaultHighlight,
    kInverseOutlineHighlight,
    kWireHighlight,
    kInvalidHighlight,
    kDimmedWireHighlight,
    kBlockedHighlight
};

extern void DestroyCurrentItem(const ContextData& context, bool placeItem);
extern WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int depth, unsigned int& index);
extern bool FreeBuild();
extern void InitializePlacementReference(const ContextData& context, TESBoundObject& base);
extern void SetFurnitureUsed(TESObjectREFR& reference, bool inUse);
extern bool IsMannequin(const TESObjectREFR* reference);
extern void HighlightPowerConnections(TESObjectCELL* cell);
void CreateNewReference(const ContextData& arContext, bool abWire);
}

extern void SetVATShaderColor(Workshop::HighlightMode mode);
extern ObjectRefHandle Workshop_hPlacementItem;  // current placement reference
extern ObjectRefHandle Workshop_hCurrentWorkshop;  // active workshop reference
extern ObjectRefHandle Workshop_hSharedWorkshopContainer;  // shared workshop inventory
extern unsigned short Workshop_uiCurrentRow;   // selected menu depth
extern unsigned int Workshop_uiCurrentFormListIndex;     // selected list item
extern Workshop::WorkshopMenuNode Workshop_WireNode;
extern TESForm* pSplineEndpointMarker;  // wire connector marker
extern TESForm* Workshop_WorkshopSplineObject_pForm;  // workshop wire base
extern NiPoint3 Workshop_PlacementItemTranslLS;

namespace Workshop {
inline ObjectRefHandle QSharedWorkshopContainer() { return Workshop_hSharedWorkshopContainer; }
}

static void SetPlacementHighlightMode(Workshop::HighlightMode mode) {
    if (pPlayer->workshopTargetHandle != BSUntypedPointerHandle_21_5_hNull) {
        mode = Workshop::kInverseOutlineHighlight;
    }
    const bool outline = bWorkshopShaderOutlineByDefault.uValue.b;
    const float solidBurst = fWorkshopShaderSolidBurstAmount.uValue.f;
    const float outlineBurst = fWorkshopShaderOutlineBurstAmount.uValue.f;
    ImageSpaceEffectVatsTarget_fBurstAmount = outline ? outlineBurst : solidBurst;
    switch (mode) {
    case Workshop::kInverseOutlineHighlight:
        ImageSpaceEffectVatsTarget_fBurstAmount = outline ? solidBurst : outlineBurst;
        // Fall through to the default highlight color.
    case Workshop::kDefaultHighlight:
        if (!bWorkshopForceGreenDefaultShader.uValue.b) {
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
            break;
        }
        ImageSpaceEffectVatsTarget::SetOverrideColor(0.49f, 0.99f, 0.42f);
        break;
    case Workshop::kWireHighlight:
        ImageSpaceEffectVatsTarget::SetOverrideColor(
            fWireConnectEffectColorR.uValue.f, fWireConnectEffectColorG.uValue.f, fWireConnectEffectColorB.uValue.f);
        break;
    case Workshop::kDimmedWireHighlight:
        ImageSpaceEffectVatsTarget::SetOverrideColor(
            fWireConnectEffectColorR.uValue.f - 0.1f, fWireConnectEffectColorG.uValue.f - 0.1f, fWireConnectEffectColorB.uValue.f - 0.1f);
        break;
    case Workshop::kInvalidHighlight:
        ImageSpaceEffectVatsTarget::SetOverrideColor(0.93f, 0.337f, 0.2157f);
        break;
    case Workshop::kBlockedHighlight:
        ImageSpaceEffectVatsTarget::SetOverrideColor(1.0f, 0.843f, 0.0f);
        break;
    default:
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
        break;
    }
}

// src: PC_PDB_2019 0x1402071b0
void Workshop::CreateNewReference(const ContextData& arContext, bool abWire) {
    ObjectRefHandleSmartPointer spoldItem(Workshop_hPlacementItem);
    TESBoundObject* previousBase;
    if (spoldItem) {
        TESBoundObject* oldBase = AsActor(spoldItem)
                                      ? static_cast<TESBoundObject*>(ResolveExtraOrBaseReferenceData(spoldItem))
                                      : spoldItem->data.pObjectReference;
        previousBase = oldBase;
    } else {
        previousBase = nullptr;
    }
    DestroyCurrentItem(arContext, false);

    unsigned int uicolumn = 0;
    WorkshopMenuNode* menuNode;
    if (abWire) {
        menuNode = &Workshop_WireNode;
    } else {
        menuNode = GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
    }
    BGSConstructibleObject* recipe = menuNode ? menuNode->pRecipe : nullptr;
    TESForm* selectedForm = (menuNode && menuNode->pForm) ? menuNode->pForm : nullptr;
    if (selectedForm == pSplineEndpointMarker) {
        selectedForm = Workshop_WorkshopSplineObject_pForm;
    }
    if (!recipe) {
        return;
    }

    ObjectRefHandleSmartPointer spworkshop(Workshop_hCurrentWorkshop);
    const ExtraData* workshopData = spworkshop ? GetWorkshopExtraData(*spworkshop) : nullptr;
    // Q14: Combine the free-build state with wire mode after checking both build permissions.
    const bool freePlacement = (PlayerCharacter::IsGodMode() || FreeBuild()) | abWire;

    bool hasStoredItem;
    if (workshopData) {
        hasStoredItem = FindDeletedCreatedObject(*workshopData, recipe->createdObject->GetFormID()) != UINT32_MAX ||
                        (selectedForm && workshopData->FindDeletedItem(selectedForm->GetFormID()) != UINT32_MAX);
    } else {
        hasStoredItem = false;
    }

    ObjectRefHandleSmartPointer spworkshopsharedcont(QSharedWorkshopContainer());
    if (!hasStoredItem && !freePlacement &&
        (!spworkshopsharedcont || !recipe->RefHasRequiredItems(*spworkshopsharedcont, nullptr, false))) {
        return;
    }

    TESForm* base = menuNode->pForm;
    if (!base) {
        base = recipe->createdObject;
        if (base->cFormType == 0x5e) {
            Workshop_uiCurrentFormListIndex = 0;
            base = static_cast<BGSListForm*>(base)->GetItemAtIndex(0);
        }
    }
    const bool placingWire = base == pSplineEndpointMarker;
    if (placingWire) {
        base = Workshop_WorkshopSplineObject_pForm;
    }
    if (!base) {
        return;
    }
    if (base != previousBase) {
        Workshop_PlacementItemTranslLS = NiPoint3::ZERO;
        Workshop_PlacementItemTranslLS.y = 300.0f;
    }
    InitializePlacementReference(arContext, *static_cast<TESBoundObject*>(base));
    VatsEffectControl::Disable(true);

    ObjectRefHandleSmartPointer spref(Workshop_hPlacementItem);
    SetFurnitureUsed(*spref, true);
    if (Actor* actor = AsActor(spref)) {
        if (!IsMannequin(spref)) {
            Actor_SetProcessMe_(actor, false, false);
        }
        Actor_SetGhost_(actor, true);
        Actor_SetUnconscious_(actor, true);
    } else if (TESObjectREFR_GetInventoryCount_(spref, true, false) > 0) {
        TESObjectREFR_RemoveAllItems_(spref, nullptr, kRemoveItem);
    }

    if (placingWire) {
        const int kSplineChanged = static_cast<int>(0x80000000u);
        spref->AddChange(kSplineChanged);
        float fthickness = 1.5f;
        float fslack = fWorkshopSplineMinSlack.Float();
        spref->spExtraList.pPtr->SetBendableSplineInfo(&fthickness, &fslack, nullptr, nullptr);
        TaskQueueInterface_pInstance->QueueRebuildBendableSpline(*spref, true, nullptr);

        SetPlacementHighlightMode(kWireHighlight);
        HighlightPowerConnections(spref->pParentCell);
    } else {
        SetVATShaderColor(kDefaultHighlight);
    }
}
