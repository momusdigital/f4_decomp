// src: PC_PDB_2019 0x140217df0
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include <stddef.h>
#include "NiPointer.h"
#include "Workshop_ContextData.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/HandleManager.h"
#include "BSTEventSource.h"
#include "types/BGSKeyword.h"
#include "types/ExtraDataList.h"
#include "types/PlayerCamera.h"
#include "types/BSInputEnableLayer.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

struct RefHandleEntry
{
    unsigned bits;
    BSHandleRefObject* object;
};
extern RefHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup is an inline template in the game's headers: this unit sees its body and calls the kept copy.
// src: PC_PDB_2019 0x14000ab60
// @f4-second-body 0x14000ab60
template<> bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<TESObjectREFR>& result)
{
    if (handle.iBits)
    {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned generation = handle.iBits & 0x3e00000;
        RefHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        result = static_cast<TESObjectREFR*>(entry.object);
        if (!(entry.bits & 0x4000000) || (entry.bits & 0x3e00000) != generation ||
            (result->m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    return result != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

class PlayerCharacter : public Actor {
public:
    char unkActorEnd[0xb1c - sizeof(Actor)];
    ObjectRefHandle hWorkshopTarget;   // 0xb1c
};
static_assert(offsetof(PlayerCharacter, hWorkshopTarget) == 0xb1c, "PlayerCharacter::hWorkshopTarget");
extern NiPointer<PlayerCharacter> pPlayer;   // 0x145aa4388


struct ExtraDataVisitor {
    bool* pbFound;
};

namespace Workshop {
    struct WorkshopModeEvent {
        WorkshopModeEvent(TESObjectREFR* apWorkshop, bool abStart) : spWorkshop(apWorkshop), Start(abStart) {}
        NiPointer<TESObjectREFR> spWorkshop;
        bool Start;
    };
}
template<> class BSTEventSource<Workshop::WorkshopModeEvent> {
public:
    void Notify(const Workshop::WorkshopModeEvent& arEvent);   // 0x1402478c0
};
namespace Workshop {
    template<class T> BSTEventSource<T>& QSource();             // 0x14022a520
}

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // BSUntypedPointerHandle<21,5>::hNull
extern bool Workshop_bActiveEdit;
extern bool Workshop_ExitSignaled;
extern bool Workshop_AllowReentryOnExit;
extern bool Workshop_bEditMode;
extern ObjectRefHandle Workshop_hPlacementItem;
extern bool BSShaderManager_St_bEffectShaderVATSHighlight;
extern NiPoint3 Workshop_PlacementItemTranslLS;
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern ObjectRefHandle Workshop_hCurrentPowerConnection;
extern uint32_t Workshop_CurrentPowerConnectionType;
extern ObjectRefHandle Workshop_hFirstPowerConnection;
extern uint32_t Workshop_FirstPowerConnectionType;
extern ObjectRefHandle Workshop_hLastPlacedSplineMarker;
extern uint32_t Workshop_LastPlacedSplineConnectionType;
// The placement Z rotation, a float: Workshop::RecenterPlacementRef (0x1401f4e50) reads it with a float load and adds
// the context's angle. The symbols have no entry for it. Reset here with 0.0f.
extern float Workshop_fItemZRotation;
extern bool Workshop_bDropMode;
extern bool Workshop_bSnapMode;
extern BSInputEnableLayer* Workshop_spInputLayer;
extern bool Workshop_bEnabled;
extern bool Workshop_ExpandActiveEditRequested;
extern BGSKeyword* Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Setting fWorkshopShaderSolidBurstAmount;
extern Setting fWorkshopShaderOutlineBurstAmount;
extern Setting bWorkshopShaderOutlineByDefault;
extern float ImageSpaceEffectVatsTarget_fBurstAmount;
extern Setting bWorkshopForceGreenDefaultShader;
extern Setting fWireConnectEffectColorR;
extern Setting fWireConnectEffectColorG;
extern Setting fWireConnectEffectColorB;
extern bool Workshop_bFirstPerson;
extern BSTArray<void*, BSTArrayHeapAllocator> Workshop_MovingStackedItemsA;
extern BSTArray<void*, BSTArrayHeapAllocator> Workshop_MovingStackedWiresA;

class ImageSpaceEffectVatsTarget {
public:
    static void SetOverrideColor(float afRed, float afGreen, float afBlue);   // 0x1428340f0
};
void ImageSpaceEffectVatsTarget_ClearOverrideColor_();
class VatsEffectControl {
public:
    static void Disable(bool abImmediate);   // 0x1401e82a0
};
class WorkshopMenu {
public:
    static void HideWorkshopMenu(bool abAllowReentry);   // 0x140befd70
};
// Stand-in for ExtraDataList::ForEachLinkedRefChild<lambda>(lambda&, BGSKeyword*): the lambda captures one bool by
// reference; its generated name cannot be written here, so the capture block is a named struct.
void VisitWorkshopExtraData_ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9(ExtraDataList* apList, ExtraDataVisitor* apVisitor, BGSKeyword* apKeyword);

namespace Workshop {
    namespace { void RemovePhysicsForScrappableWorkshopReferences(); }
    void CancelActiveEdit(const ContextData& arContext);                 // 0x14020b6e0
    void DestroyCurrentItem(const ContextData& arContext, bool abFlag);  // 0x14020cce0
    void DestroySharedWorkshopContainer();                               // 0x14020e1f0
    void DropUnsupportedItems(const ContextData& arContext);             // 0x14020fc00
    void ProcessExitWorkshop(const ContextData& arContext, bool aAllowReentry);
}

void Workshop::ProcessExitWorkshop(const ContextData& arContext, bool aAllowReentry)
{
    RemovePhysicsForScrappableWorkshopReferences();

    Workshop_ExitSignaled = false;
    Workshop_AllowReentryOnExit = false;
    bool bResetSelection = !Workshop_bActiveEdit && Workshop_bEditMode;

    CancelActiveEdit(arContext);
    if (bResetSelection) {
        Workshop_hPlacementItem.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
    }
    BSShaderManager_St_bEffectShaderVATSHighlight = true;
    DestroyCurrentItem(arContext, false);

    Workshop_PlacementItemTranslLS.x = NiPoint3::ZERO.x;
    Workshop_PlacementItemTranslLS.z = NiPoint3::ZERO.z;
    Workshop_hPlacementItem.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
    Workshop_PlacementItemTranslLS.y = 300.0f;
    Workshop_hCurrentPowerConnection.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
    Workshop_CurrentPowerConnectionType = 0;
    Workshop_hFirstPowerConnection.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
    Workshop_FirstPowerConnectionType = 0;
    Workshop_hLastPlacedSplineMarker.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
    Workshop_LastPlacedSplineConnectionType = 0;
    Workshop_fItemZRotation = 0.0f;
    Workshop_bDropMode = false;
    Workshop_bSnapMode = false;

    NiPointer<TESObjectREFR> spworkshop;
    ObjectRefHandleManager::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
    Workshop_hCurrentWorkshop.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;

    VatsEffectControl::Disable(true);
    DestroySharedWorkshopContainer();

    BSInputEnableLayer* pLayer = Workshop_spInputLayer;
    if (pLayer) {
        Workshop_spInputLayer = 0;
        if (pLayer->DecRef() == 0) {
            MemoryManager::Instance().Deallocate(pLayer, false);
        }
    }

    bool bWasThirdPerson = Workshop_bEnabled;
    Workshop_bEditMode = true;
    Workshop_bEnabled = false;
    WorkshopMenu::HideWorkshopMenu(aAllowReentry);
    Workshop_ExpandActiveEditRequested = false;

    if (spworkshop) {
        bool bFound = false;
        if (Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm) {
            ExtraDataList* pList = spworkshop->spExtraList.pPtr;
            ExtraDataVisitor kVisitor = { &bFound };
            VisitWorkshopExtraData_ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9(pList, &kVisitor, Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm);
        }
    }

    BSTSingletonSDMBase_pinstanceS_PlayerCamera->SetAllowAutoVanityMode(true);
    // highlight for the current workshop selection
    int32_t iMode = 6;
    if (pPlayer->hWorkshopTarget.iBits != BSUntypedPointerHandle_21_5_hNull.iBits) {
        iMode = 1;
    }
    ImageSpaceEffectVatsTarget_fBurstAmount = bWorkshopShaderOutlineByDefault.uValue.b ? fWorkshopShaderOutlineBurstAmount.uValue.f : fWorkshopShaderSolidBurstAmount.uValue.f;
    switch (iMode) {
    case 1:
        ImageSpaceEffectVatsTarget_fBurstAmount = bWorkshopShaderOutlineByDefault.uValue.b ? fWorkshopShaderSolidBurstAmount.uValue.f : fWorkshopShaderOutlineBurstAmount.uValue.f;
    case 0:
        if (bWorkshopForceGreenDefaultShader.uValue.b) {
            ImageSpaceEffectVatsTarget::SetOverrideColor(0.49f, 0.99f, 0.42f);
            break;
        }
        ImageSpaceEffectVatsTarget_ClearOverrideColor_();
        break;
    case 2:
        ImageSpaceEffectVatsTarget::SetOverrideColor(fWireConnectEffectColorR.Float(), fWireConnectEffectColorG.Float(), fWireConnectEffectColorB.Float());
        break;
    case 4:
        ImageSpaceEffectVatsTarget::SetOverrideColor(fWireConnectEffectColorR.Float() - 0.1f, fWireConnectEffectColorG.Float() - 0.1f, fWireConnectEffectColorB.Float() - 0.1f);
        break;
    case 3:
        ImageSpaceEffectVatsTarget::SetOverrideColor(0.93f, 0.337f, 0.2157f);
        break;
    case 5:
        ImageSpaceEffectVatsTarget::SetOverrideColor(1.0f, 0.843f, 0.0f);
        break;
    default:
        ImageSpaceEffectVatsTarget_ClearOverrideColor_();
        break;
    }
    DropUnsupportedItems(arContext);
    if (bWasThirdPerson && !Workshop_bFirstPerson) {
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->Force3rdPerson();
    }

    if (Workshop_MovingStackedItemsA.data) {
        Workshop_MovingStackedItemsA.Deallocate();
        Workshop_MovingStackedItemsA.size = 0;
    }
    if (Workshop_MovingStackedWiresA.data) {
        Workshop_MovingStackedWiresA.Deallocate();
        Workshop_MovingStackedWiresA.size = 0;
    }

    QSource<WorkshopModeEvent>().Notify(WorkshopModeEvent(spworkshop, false));
}
