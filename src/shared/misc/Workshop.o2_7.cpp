// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "havok_base.h"
#include "types/ImageSpaceEffectVatsTarget.h"
#include "enums/UserEvents.h"

// @f4 0x1401ef130  shared/misc/Workshop.cpp:15531
struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    volatile long count;
};

struct VisitTarget;
struct Item;
struct VisitFilter;

struct Reference
{
    uint64_t objectPrefix[4];
    HandleRefCount handle;
    uint64_t referenceState[26];
    VisitTarget* target;
};

struct ReferencePointer
{
    Reference* object;

    void Release()
    {
        if (object)
        {
            HandleRefCount& handle = object->handle;
            if (!(_InterlockedDecrement(&handle.count) & 0x3ff))
            {
                handle.DeleteThis();
            }
        }
    }
};

struct VisitContext
{
    Item* item;
    uint32_t* result;
};

extern uint32_t Workshop_hCurrentWorkshop;
extern VisitFilter* Workshop_WorkshopItemKeyword_pForm;

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, Reference*& reference);
void ExtraDataList_ForEachLinkedRefChild_lambda_f7600202(VisitTarget* target, VisitContext* context, VisitFilter* filter);

uint32_t Workshop_GetObjectCount(Item* item)
{
    uint32_t result = 0;
    ReferencePointer resolved = {0};
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, resolved.object);
    ReferencePointer found = resolved;
    if (found.object)
    {
        VisitContext context = {item, &result};
        ExtraDataList_ForEachLinkedRefChild_lambda_f7600202(found.object->target, &context, Workshop_WorkshopItemKeyword_pForm);
    }
    const uint32_t value = result;
    found.Release();
    return value;
}

// @f4 0x1401ef1d0  shared/misc/Workshop.cpp:15309
extern uint8_t Workshop_bEnabled;
extern bool Workshop_ExitSignaled;
extern bool Workshop_AllowReentryOnExit;

void Workshop_StartWorkshop(void*);

void Workshop_ToggleWorkshopMode(void*, void* object)
{
    if (Workshop_bEnabled == 0) {
        Workshop_StartWorkshop(object);
        return;
    }
    Workshop_ExitSignaled = true;
    Workshop_AllowReentryOnExit = true;
}

// @f4 0x1401ef200  shared/misc/Workshop.cpp:15323
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern uint32_t* Workshop_spInputLayer;

void BSInputEnableManager_EnableUserEvent(void* target, uint32_t value, int mode, uint8_t flag, int priority);

void Workshop_SetWorkshopAdjustInputMode(uint8_t enable)
{
    uint8_t disabled = (enable == 0);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *Workshop_spInputLayer, 1, disabled, UserEvents::SENDER_MENU);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *Workshop_spInputLayer, 2, disabled, UserEvents::SENDER_MENU);
}

// @f4 0x1401ef270  shared/misc/Workshop.cpp:15331
extern uint8_t Workshop_bEnabled;

uint32_t Workshop_QEnabled()
{
    return Workshop_bEnabled;
}

// @f4 0x1401ef280  shared/misc/Workshop.cpp:16513
extern unsigned char kReferenceEventSink[];
extern unsigned char kReferenceEventSink_at_8[];
extern unsigned char kReferenceEventSink_at_10[];
extern unsigned char kReferenceEventSink_at_18[];
extern unsigned char kReferenceEventSink_at_20[];
void TESHarvestEvent_RegisterSink(void*);
void Workshop_InitItemRecipeMaps();
void LocationLinked_RegisterSink(void*);
void TESObjectREFR_Events_RegisterForDestructionStageChanged(void*);
void TESObjectREFR_Events_RegisterForOpenCloseEvent(void*);
void Bleedout_RegisterSink(void*);

void Workshop_InitSDM()
{
    TESObjectREFR_Events_RegisterForOpenCloseEvent(kReferenceEventSink);
    TESObjectREFR_Events_RegisterForDestructionStageChanged(kReferenceEventSink_at_8);
    TESHarvestEvent_RegisterSink(kReferenceEventSink_at_10);
    LocationLinked_RegisterSink(kReferenceEventSink_at_18);
    Workshop_InitItemRecipeMaps();
    Bleedout_RegisterSink(kReferenceEventSink_at_20);
}

// @f4 0x1401ef2d0  shared/misc/Workshop.cpp:16527
namespace ns_Workshop_KillSDM {
// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    uint8_t unk000[0xB1C];
    uint32_t uiGrabbedHandle;  // B1C
};

extern TESObjectREFR* pPlayer_2;       // the player
extern const uint32_t BSUntypedPointerHandle_21_5_hNull;       // the invalid handle
extern hkReferencedObject* Workshop_spSharedScrappableNPSystemData;  // the workshop's placement shape
extern float ImageSpaceEffectVatsTarget_fBurstAmount;                // the highlight's fade value

extern Setting fWireConnectEffectColorR;  // highlight colour red
extern Setting fWireConnectEffectColorG;  // highlight colour green
extern Setting fWireConnectEffectColorB;  // highlight colour blue
extern Setting bWorkshopForceGreenDefaultShader;  // a bool: use the placement colour
extern Setting bWorkshopShaderOutlineByDefault;  // a bool: fade direction
extern Setting fWorkshopShaderOutlineBurstAmount;  // fade value A
extern Setting fWorkshopShaderSolidBurstAmount;  // fade value B


namespace Workshop {
    // src: PC_PDB_2019 (class and member names)
    class PlacementItemData {
    public:
        void Clear();
    };

    void KillSDM();
}

// Workshop helpers (unnamed in the shared symbol map)
void Workshop_RemovePhysicsForScrappableWorkshopReferences();
void ImageSpaceEffectVatsTarget_ClearOverrideColor();
void TESObjectREFR_Events_UnregisterForOpenCloseEvent(void* apObject);
void TESObjectREFR_Events_UnregisterForDestructionStageChanged(void* apObject);
void TESHarvestEvent_UnregisterSink(void* apObject);
void LocationLinked_UnregisterSink(void* apObject);
void Bleedout_UnregisterSink(void* apObject);

extern char kReferenceEventSink[8];
extern char kReferenceEventSink_at_8[8];
extern char kReferenceEventSink_at_10[8];
extern char kReferenceEventSink_at_18[8];
extern char kReferenceEventSink_at_20[8];
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;

enum HighlightMode {
    kHighlight_Placement,
    kHighlight_Grabbed,
    kHighlight_Invalid,
    kHighlight_Selected,
    kHighlight_Faded,
    kHighlight_Scrap,
    kHighlight_None
};

// src: PC_PDB_2019 0x1401ef2d0
void Workshop::KillSDM()
{
    Workshop_RemovePhysicsForScrappableWorkshopReferences();
    const bool bHasShape = Workshop_spSharedScrappableNPSystemData != nullptr;
    if (bHasShape) {
        Workshop_spSharedScrappableNPSystemData->removeReference();
    }
    Workshop_spSharedScrappableNPSystemData = nullptr;
    const HighlightMode aeMode = pPlayer_2->uiGrabbedHandle != BSUntypedPointerHandle_21_5_hNull ? kHighlight_Grabbed : kHighlight_None;
    ImageSpaceEffectVatsTarget_fBurstAmount = bWorkshopShaderOutlineByDefault.uValue.b ? fWorkshopShaderOutlineBurstAmount.uValue.f : fWorkshopShaderSolidBurstAmount.uValue.f;
    switch (aeMode) {
    case kHighlight_Grabbed:
        ImageSpaceEffectVatsTarget_fBurstAmount = bWorkshopShaderOutlineByDefault.uValue.b ? fWorkshopShaderSolidBurstAmount.uValue.f : fWorkshopShaderOutlineBurstAmount.uValue.f;
    case kHighlight_Placement:
        if (bWorkshopForceGreenDefaultShader.uValue.b) {
            ImageSpaceEffectVatsTarget::SetOverrideColor(0.49f, 0.99f, 0.42f);
            break;
        }
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
        break;
    case kHighlight_Invalid:
        ImageSpaceEffectVatsTarget::SetOverrideColor(fWireConnectEffectColorR.uValue.f, fWireConnectEffectColorG.uValue.f,
                                                     fWireConnectEffectColorB.uValue.f);
        break;
    case kHighlight_Faded:
        ImageSpaceEffectVatsTarget::SetOverrideColor(fWireConnectEffectColorR.uValue.f - 0.1f, fWireConnectEffectColorG.uValue.f - 0.1f,
                                                     fWireConnectEffectColorB.uValue.f - 0.1f);
        break;
    case kHighlight_Selected:
        ImageSpaceEffectVatsTarget::SetOverrideColor(0.93f, 0.337f, 0.2157f);
        break;
    case kHighlight_Scrap:
        ImageSpaceEffectVatsTarget::SetOverrideColor(1.0f, 0.843f, 0.0f);
        break;
    default:
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
        break;
    }
    TESObjectREFR_Events_UnregisterForOpenCloseEvent(kReferenceEventSink);
    TESObjectREFR_Events_UnregisterForDestructionStageChanged(kReferenceEventSink_at_8);
    TESHarvestEvent_UnregisterSink(kReferenceEventSink_at_10);
    LocationLinked_UnregisterSink(kReferenceEventSink_at_18);
    Bleedout_UnregisterSink(kReferenceEventSink_at_20);
    Workshop_CurrentPlacementItemData.Clear();
}
}   // namespace ns_Workshop_KillSDM
