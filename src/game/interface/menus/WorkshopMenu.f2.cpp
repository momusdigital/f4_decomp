// Functions of game/interface/menus/WorkshopMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include "BSFixedString.h"
#include "IAnimationGraphManagerHolder.h"
#include "Actor.h"
#include "types/MouseMoveEvent.h"
#include "types/WorkshopMenuGeometry.h"
#include "types/EaseOutInterpolator.h"
#include "enums/BSContainer.h"

// @f4 0x140bf18c0  game/interface/menus/WorkshopMenu.cpp:1625
namespace ns_WorkshopMenu_HandleEvent_MouseMoveEvent {
class PlayerCharacter;
extern PlayerCharacter* pPlayer_2;   // PlayerCharacter::pinstanceS

namespace Workshop {
struct ContextData {
    ContextData(const Actor& arActor);
    uint64_t unk00[6];
};
void UpdateItemPanDistance(const ContextData& arContext, bool abNegative, float afAmount);
void UpdateItemHoldDistance(const ContextData& arContext, bool abNegative, float afAmount);
}


// WorkshopMenu as seen through its BSInputEventUser base (this = WorkshopMenu + 0x10).
class WorkshopMenu {
public:
    virtual void HandleEvent(const MouseMoveEvent* apEvent);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pFilterHolder;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t DisplayItemModelsA_pBuffer;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t IconBG_CachedColorFXInfosA_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t IconBG_CachedBackgroundFXInfosA_pBuffer;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t IconBG_CachedQuadsLock;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t _3DModelManager_LoadedModelsA_pBuffer;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t _3DModelManager_PreviousInput;
    uint64_t _3DModelManager_spLoadTask;
    uint64_t _3DModelManager_pTempRef;
    uint64_t _3DModelManager_spOriginalExtra;
    uint64_t _3DModelManager_str3DRendererName;
    uint64_t _3DModelManager_QueuedDisplayItem_pObject;
    uint64_t _3DModelManager_QueuedDisplayItem_spStackData;
    uint64_t unk288;
    uint64_t _3DModelManager_pItemBase;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t _3DModelManager_DisableRendererUsers_pTerminator;
    uint64_t unk2c0;
    uint64_t _3DModelManager_DisableRendererUsers_pTable;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t spLoadTaskA_pBuffer;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t spDisplayGeometry;
    uint64_t DPadInput;
    uint64_t unk390;
    uint64_t IncludeList_SourceFiles;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t IncludeList_ArrayOfForms_pBuffer;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t IncludeList_pScriptAddedTempFormA;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t ExcludeList_SourceFiles;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t ExcludeList_ArrayOfForms_pBuffer;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t ExcludeList_pScriptAddedTempFormA;
    uint16_t unk418;
    bool bInputAdjustMode;   // 41a (WorkshopMenu + 0x42a)
};

// src: PC_PDB_2019 0x140bf18c0 (WorkshopMenu::HandleEvent(MouseMoveEvent const*))
void WorkshopMenu::HandleEvent(const MouseMoveEvent* apEvent) {
    if (bInputAdjustMode) {
        Workshop::ContextData workshopContext(*reinterpret_cast<const Actor*>(pPlayer_2));
        float fX = static_cast<float>(apEvent->iMouseInputX);
        Workshop::UpdateItemPanDistance(workshopContext, fX < 0.0f, fabsf(fX * 0.05f));
        float fY = static_cast<float>(apEvent->iMouseInputY);
        Workshop::UpdateItemHoldDistance(workshopContext, fY < 0.0f, fabsf(fY * 0.05f));
    }
}
}   // namespace ns_WorkshopMenu_HandleEvent_MouseMoveEvent

// @f4 0x140bf1c60  game/interface/menus/WorkshopMenu.cpp:2571
namespace ns_WorkshopMenu_DPadUp {
extern unsigned short Workshop_uiCurrentRow;         // Workshop::uiCurrentRow
extern unsigned __int64 appTimer_uiLastTime;       // appTimer.uiLastTime
extern float fWorkshopAnimTime_uValue_str;                  // fWorkshopAnimTime
extern const char* sWorkshopCanBuildNoMore_uValue_str;            // sWorkshopCanBuildNoMore.uValue.str
extern const char* pAnimVarNames[4];         // pAnimVarNames
extern const char str_filter[];           // "filter"
extern const char str_UIWorkshopModeMenuVerticalForward[];           // "UIWorkshopModeMenuVerticalForward"

extern "C" void* BSFixedString_ctor_char(void* pStorage, const char* apString);
extern "C" void BSFixedString_dtor(void* pStorage);
extern "C" void IAnimationGraphManagerHolder_SetGraphVariable_float(void* pHolder, const void* pName, float afValue);
extern "C" void Scaleform_GFx_Value_ObjectInterface_SetMember(void* pObjectInterface, void* pData, const char* pName, const void* pValue, bool bIsDisplayObject);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* pObjectInterface, void* pValue, void* pData);

enum GFxValueType : unsigned int
{
    kUndefined = 0,
    kUInt = 4,
    kDisplayObject = 10,
    kManagedBit = 0x40,
    kTypeMask = 0x8F,
};

struct Value
{
    void* pObjectInterface;  // 0x00
    unsigned int Type;       // 0x08
    unsigned int pad0C;      // 0x0C
    union
    {
        unsigned int UIValue;
        void* pData;
    } mValue;                // 0x10
};




struct GetCurrentPositionFunctor
{
};

// BSTInterpolator<float,EaseOutInterpolator,GetCurrentPositionFunctor>  src: PDB 1.10.155
struct FloatAnimationInterpolator
{
    // Begins the interpolation afStartPercent into its duration, so the clock is wound back that far.
    // src: PDB 1.10.155
    void StartInterpolation(float aStart, float aFinish, float afMilliseconds, float afStartPercent)
    {
        Start = aStart;
        Finish = aFinish;
        fStartTime = (float)appTimer_uiLastTime - afMilliseconds * afStartPercent;
        fDuration = afMilliseconds;
        bFinished = false;
    }

    EaseOutInterpolator Interpolate;        // 0x00
    GetCurrentPositionFunctor GetCurr;      // 0x01
    float Start;                            // 0x04
    float Finish;                           // 0x08
    float fDuration;                        // 0x0C
    float fStartTime;                       // 0x10
    bool bFinished;                         // 0x14
};

namespace Workshop
{
    class WorkshopMenu;

    // BSTArray<Workshop::WorkshopMenuNode *,BSTArrayHeapAllocator>  src: PDB 1.10.155
    struct WorkshopMenuNodeArray : BSTArrayHeapAllocator, BSTArrayBase
    {
    };

    // src: PDB 1.10.155
    class WorkshopMenuNode
    {
    public:
        void* pFilterKeyword;          // 0x00
        WorkshopMenuNode* pParent;     // 0x08
        WorkshopMenuNodeArray ChildA;  // 0x10
    };

    bool CanNavigate();
    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& auiColumn);
    unsigned int GetWorkshopMenuNodeOriginFileIndex(const WorkshopMenuNode& arNode);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessageText, const char* apSoundName, bool aCanBeThrottled, bool aIsWarningMessage);
}

namespace UIUtils
{
    void PlayMenuSound(const char* apSound);
}


// The up/down glass animation starts at the beginning of its duration.
static const float kAnimStartPercent = 0.0f;

// src: PC_PDB_2019 0x140bf1c60
class WorkshopMenu
{
public:
    void DPadUp();
    void CheckAndSetItemForPlacement();
    void UpdateDisplayName();

protected:
    void SetItemIsNew(unsigned int aiIndex);
    void LoadDisplay3D(bool abStart, bool abReset);
    void UpdateRequirements(bool abUpdate);

    // IMenu / GameMenuBase and the workshop members, at the offsets of the class layout
    char pad00[0x20];                                            // 0x00
    Value MenuObj;                                            // 0x20
    char pad38[0x2D0];                                           // 0x38
    FloatAnimationInterpolator UpDownGlassAnimationInterpolator;  // 0x308
    FloatAnimationInterpolator LeftRightGlassAnimationInterpolator[4];  // 0x320
    WorkshopMenuGeometry* spDisplayGeometry;                      // 0x380
    char pad388[0x98];                                            // 0x388
    double LastBudget;                                            // 0x420
};

// src: PC_PDB_2019 0x140bf1c60
void WorkshopMenu::DPadUp()
{
    if (!Workshop::CanNavigate())
        return;

    unsigned int uicolumn = 0;
    const Workshop::WorkshopMenuNode* pnode = Workshop::GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow + 1, uicolumn);
    if (pnode)
    {
        ++Workshop_uiCurrentRow;
        SetItemIsNew(Workshop::GetWorkshopMenuNodeOriginFileIndex(*pnode));

        UpDownGlassAnimationInterpolator.StartInterpolation(0.0f, 1.0f, fWorkshopAnimTime_uValue_str, kAnimStartPercent);

        Value value;
        value.pObjectInterface = nullptr;
        value.mValue.UIValue = 2;
        value.Type = kUInt;
        Scaleform_GFx_Value_ObjectInterface_SetMember(MenuObj.pObjectInterface, MenuObj.mValue.pData, str_filter, &value,
                      (MenuObj.Type & kTypeMask) == kDisplayObject);
        unsigned int valueType = value.Type;
        if ((unsigned char)(valueType >> 6) & 1)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.pObjectInterface, &value, value.mValue.pData);

        for (unsigned int i = 0; i < 4; ++i)
        {
            LeftRightGlassAnimationInterpolator[i].StartInterpolation(1.0f, 0.0f, 0.0f, 0.0f);

            // BSFixedString for the animation graph variable, built and released around the set
            void* nameStorage[1];
            WorkshopMenuGeometry* pGeometry = spDisplayGeometry;
            IAnimationGraphManagerHolder_SetGraphVariable_float(pGeometry, BSFixedString_ctor_char(nameStorage, pAnimVarNames[i]), 0.0f);
            BSFixedString_dtor(nameStorage);
        }

        LoadDisplay3D(LeftRightGlassAnimationInterpolator[2].Finish == 1.0f ? false : true, true);
        CheckAndSetItemForPlacement();

        if (pnode->ChildA.size == 0 && LastBudget >= 1.0)
            SendHUDMessage::ShowHUDMessage(sWorkshopCanBuildNoMore_uValue_str, nullptr, true, true);
    }

    UIUtils::PlayMenuSound(str_UIWorkshopModeMenuVerticalForward);
    UpdateRequirements(false);
    UpdateDisplayName();
}
}   // namespace ns_WorkshopMenu_DPadUp

// @f4 0x140bf5d80  game/interface/menus/WorkshopMenu.cpp:2754
namespace ns_WorkshopMenu_ConvertToPlacedRowColumn {
namespace Workshop
{
	class WorkshopMenuNode;
	WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& auiIndex);
}

extern unsigned short Workshop_uiCurrentRow;

class GetCurrentPositionFunctor;
class EaseOutInterpolator;

template <class T, class Interp, class Functor> class BSTInterpolator
{
public:
	T Start;
	T End;
	T Current;
	T Elapsed;
	T Duration;
	T Delay;
};

class WorkshopMenu
{
public:
	void ConvertToPlacedRowColumn(unsigned short auiRow, unsigned short auiCurrentColum, unsigned short& auiPlacedRow, unsigned short& auiPlacedColumn);

	char unk000[0x308];   // GameMenuBase and event sink bases, Item3DPositions .. spLoadTaskA
	BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> UpDownGlassAnimationInterpolator;     // 308
	BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor> LeftRightGlassAnimationInterpolator[4];  // 320
};

// src: PC_PDB_2019 0x140bf5d80
void WorkshopMenu::ConvertToPlacedRowColumn(unsigned short auiRow, unsigned short auiCurrentColum, unsigned short& auiPlacedRow, unsigned short& auiPlacedColumn)
{
	auiPlacedRow = (fabsf(UpDownGlassAnimationInterpolator.Current - 1.0f) <= 0.01f ? 2 : 1) - Workshop_uiCurrentRow + auiRow;
	unsigned int uiselectedIndexOffset = 0;
	Workshop::GetSelectedWorkshopMenuNode(auiRow, uiselectedIndexOffset);
	unsigned short uiColumns = (auiRow == Workshop_uiCurrentRow && LeftRightGlassAnimationInterpolator[auiPlacedRow].Duration != 0.0f && fabsf(LeftRightGlassAnimationInterpolator[auiPlacedRow].Current) > 0.01f) ? 6 : 5;
	auiPlacedColumn = uiColumns - uiselectedIndexOffset + auiCurrentColum;
}
}   // namespace ns_WorkshopMenu_ConvertToPlacedRowColumn

// @f4 0x140bf7e60  game/interface/menus/WorkshopMenu.cpp:818
namespace ns_WorkshopMenu_lambda_09f6a210_operator_call {
// src: PC_PDB_2019 0x140bf7e60

extern const float real_3f800000;
extern const float real_3c23d70a;
extern const uint16_t Workshop_uiCurrentRow;

struct MenuRowRecord
{
    float x;
    char pad0[4];
    float y;
    char pad1[12];
};

struct WorkshopDisplayState
{
    char pad0[0x310];
    float anchor;
    char pad1[0x14];
    MenuRowRecord rows[1];
};

struct ContextData
{
    char pad0[0x40];
    uint32_t formId;
};

struct BaseLoadedInventoryModel
{
    char pad0[0x44];
    uint32_t formId;
    uint16_t column;
    char pad1[2];
    uint16_t row;

    ~BaseLoadedInventoryModel();
};

struct RowPredicate
{
    WorkshopDisplayState* state;
    uint16_t* firstValue;
    ContextData** context;
};

void* Workshop_GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& auiOut);

bool WorkshopMenu_lambda_09f6a210_operator_call(RowPredicate* self, BaseLoadedInventoryModel* aDisplayItem, uint16_t auiRow)
{
    WorkshopDisplayState* state = self->state;
    uint16_t first = *self->firstValue;

    float diff = state->anchor - real_3f800000;
    uint16_t index = (uint16_t)((!(fabsf(diff) > real_3c23d70a) ? 2u : 1u)
                                - Workshop_uiCurrentRow + (uint32_t)auiRow);

    unsigned int auiOut = 0;
    Workshop_GetSelectedWorkshopMenuNode(auiRow, auiOut);

    uint16_t expected;
    if (auiRow == Workshop_uiCurrentRow)
    {
        if (state->rows[index].y != 0.0f)
        {
            if (fabsf(state->rows[index].x) > real_3c23d70a)
            {
                expected = 6;
            }
            else
            {
                expected = 5;
            }
        }
        else
        {
            expected = 5;
        }
    }
    else
    {
        expected = 5;
    }

    bool result;
    if (aDisplayItem->row == index &&
        aDisplayItem->column == (uint16_t)(expected - (uint16_t)auiOut + first) &&
        aDisplayItem->formId == (*self->context)->formId)
    {
        result = true;
    }
    else
    {
        result = false;
    }

    aDisplayItem->~BaseLoadedInventoryModel();
    return result;
}
}   // namespace ns_WorkshopMenu_lambda_09f6a210_operator_call

// @f4 0x140bf7f90  game/interface/menus/WorkshopMenu.cpp:825
namespace ns_WorkshopMenu_lambda_1292e8de_operator_call {
struct TESForm {
  char formFields[0x1a];
  unsigned char formType;
};
struct FormManager;
extern bool TESForm_IsCreated(TESForm *);
extern FormManager *BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;
extern void BGSCreatedObjectManager_IncrementRef(FormManager *, TESForm *);
struct SceneObject {
  void *methods;
  long references;
};
struct DisplayItem {
  TESForm *form;
  void *model;
  SceneObject *scene;
  void *geometry;
  void *controller;
  float translation[3], scale, tilt, unused, rotation;
  unsigned id;
  unsigned short column, index, row;
};
struct DisplaySlot : DisplayItem {
  void *displayState;
  void *itemData;
};
struct ItemDisplay {
  char menu[0x160];
  DisplaySlot *items;
  char settings[0x1a8];
  float scroll;
};
struct DisplayVisitor {
  ItemDisplay *display;
  unsigned *selected;
};
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);
extern void WorkshopMenu_SetPositionRotationAndStoredItemCount(ItemDisplay *, void *, SceneObject *, unsigned,
                          unsigned, float);
extern void BaseLoadedInventoryModel_dtor(DisplayItem *);
extern float TWOPI_WorkshopMenu, fWorkshopRotateSpeed_uValue_str, appTimer_fDelta;
int WorkshopMenu_lambda_1292e8de_operator_call(DisplayVisitor *visit, const DisplayItem &aItem) {
  char tmp[260] = "\0";
  BSsprintf_char_uint64(tmp, sizeof(tmp), "Row%u_%02u", (unsigned)aItem.row,
                (unsigned)aItem.column);
  bool shifted = fabsf(visit->display->scroll) > 0.01f;
  unsigned row = aItem.row;
  if (((shifted && row < 3) || (!shifted && row < 2)) &&
      ((shifted && row > 1) || (!shifted && row > 0))) {
    unsigned selected = *visit->selected;
    if (selected != ~0u && visit->display->items[selected].id == aItem.id) {
      DisplayItem item;
      const DisplayItem &o = visit->display->items[selected];

      item.form = o.form;
      TESForm *sourceForm = o.form;
      if (sourceForm && TESForm_IsCreated(sourceForm) &&
          sourceForm->formType == 0x30)
        BGSCreatedObjectManager_IncrementRef(BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager, sourceForm);
      item.model = o.model;
      item.scene = o.scene;
      SceneObject *instance = o.scene;
      if (instance)
        _InterlockedIncrement(&instance->references);
      item.scene = instance;
      item.geometry = o.geometry;
      item.controller = o.controller;
      item.translation[0] = o.translation[0];
      item.translation[1] = o.translation[1];
      item.translation[2] = o.translation[2];
      item.scale = o.scale;
      item.tilt = o.tilt;
      item.rotation = o.rotation;
      item.id = o.id;
      item.column = o.column;
      item.index = o.index;
      item.row = o.row;

      float period = TWOPI_WorkshopMenu;
      float &rotation = visit->display->items[*visit->selected].rotation;
      rotation += appTimer_fDelta * fWorkshopRotateSpeed_uValue_str;
      item.rotation = rotation;
      if (period >= 0) {
        if (item.rotation > period)
          item.rotation = fmodf(item.rotation, period);
        else if (item.rotation < 0)
          item.rotation = fmodf(item.rotation, period) + period;
      }
      WorkshopMenu_SetPositionRotationAndStoredItemCount(visit->display, item.model, item.scene, item.row,
                    item.column, item.rotation);
      BaseLoadedInventoryModel_dtor(&item);
    } else
      WorkshopMenu_SetPositionRotationAndStoredItemCount(visit->display, aItem.model, aItem.scene, aItem.row,
                    aItem.column, aItem.rotation);
  }
  return BSContainer::Continue;
}
}   // namespace ns_WorkshopMenu_lambda_1292e8de_operator_call

// @f4 0x140bf9460  game/interface/menus/WorkshopMenu.cpp:2294
namespace ns_WorkshopMenu_lambda_433b68d9_operator_call {
class TESForm;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace nsInventory3DManager
{
    class NewInventoryMenuItemLoadTask;
}

template <class T> class NiPointer;
template <class T1, class T2> struct BSTTuple;
template <class T, class Allocator> class BSTArray;

typedef BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>, BSTArrayHeapAllocator> LoadTaskArray;

namespace Workshop
{
    class WorkshopMenuNode;

    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiSelectedIndex);
    bool GetAvailableCount(unsigned int& aruiTotal, unsigned int auiRow, unsigned int auiColumn);
}

struct GlassAnimationInterpolator
{
    char Interpolate;
    char GetCurr;
    float Start;
    float Finish;
    float fDuration;
    float fStartTime;
    bool bFinished;
};

extern float real_3f800000;
extern unsigned short Workshop_uiCurrentRow;

struct lambda_433b68d9b9a2d8f3d384ee7d2f831cca;

class WorkshopMenu
{
    friend struct lambda_433b68d9b9a2d8f3d384ee7d2f831cca;

public:
    char pad000[0x308];
    GlassAnimationInterpolator UpDownGlassAnimationInterpolator;

protected:
    void AddLoadTask(LoadTaskArray& arLoadTaskA, TESForm* apForm, unsigned short auiRow, unsigned int auiPos,
                     unsigned int auiAvailableCount, unsigned int auiUnadjustedColumn, unsigned int auiUniqueIndex);
};

struct lambda_433b68d9b9a2d8f3d384ee7d2f831cca
{
    WorkshopMenu* pThis;
    bool& bFlag;
    LoadTaskArray& arLoadTaskA;

    BSContainer::ForEachResult operator()(TESForm* apForm, unsigned short auiRow, unsigned short auiColumn,
                                          unsigned int auiUniqueIndex, unsigned int) const;
};

// src: PC_PDB_2019 0x140bf9460
BSContainer::ForEachResult lambda_433b68d9b9a2d8f3d384ee7d2f831cca::operator()(
    TESForm* apForm, unsigned short auiRow, unsigned short auiColumn, unsigned int auiUniqueIndex, unsigned int) const
{
    unsigned int uiselectedIndexOffset = 0;
    Workshop::GetSelectedWorkshopMenuNode(auiRow, uiselectedIndexOffset);
    unsigned int uitotal = 0;

    const GlassAnimationInterpolator& rGlass = pThis->UpDownGlassAnimationInterpolator;
    unsigned int uiRowOffset = (rGlass.fStartTime != 0.0f && rGlass.Finish != real_3f800000) ? 1 : 2;
    unsigned short usRow = static_cast<unsigned short>(uiRowOffset - Workshop_uiCurrentRow + auiRow);
    unsigned int uiPos = auiColumn - uiselectedIndexOffset + ((auiRow == Workshop_uiCurrentRow) ? (bFlag ? 5 : 6) : 5);
    pThis->AddLoadTask(arLoadTaskA, apForm, usRow, uiPos,
                       !Workshop::GetAvailableCount(uitotal, auiRow, auiColumn) ? 1 : uitotal, auiColumn, auiUniqueIndex);
    return BSContainer::kContinue;
}
}   // namespace ns_WorkshopMenu_lambda_433b68d9_operator_call

// @f4 0x140bf9720  game/interface/menus/WorkshopMenu.cpp:2384
namespace ns_WorkshopMenu_lambda_75145c06_operator_call {
class BaseLoadedInventoryModel;
void BaseLoadedInventoryModel_dtor(BaseLoadedInventoryModel* apModel) throw(); // BaseLoadedInventoryModel::~BaseLoadedInventoryModel
// Workshop::GetSelectedWorkshopMenuNode: the selected node of a menu row, and its index in the row.
void* Workshop_GetSelectedWorkshopMenuNode(uint32_t auiRow, uint32_t* apIndex) throw();

extern uint16_t Workshop_uiCurrentRow; // the workshop menu row currently selected

// An entry shown in the workshop menu (a loaded inventory model entry).
class BaseLoadedInventoryModel {
public:
    ~BaseLoadedInventoryModel() { BaseLoadedInventoryModel_dtor(this); }

    uint8_t unk00[0x44];
    uint32_t uiFormID; // 44
    uint16_t uiColumn; // 48
    uint16_t unk4A;
    uint16_t uiRow;    // 4C
};

class TESForm {
public:
    uint8_t unk00[0x40];
    uint32_t uiID; // 40
};

// Scroll state of one menu row.
struct WorkshopMenuRow {
    float fScrollSpeed; // 00
    uint32_t unk04;
    float fScrollTarget; // 08
    uint8_t unk0C[0x18 - 0x0C];
};

class WorkshopMenu {
public:
    uint8_t unk000[0x310];
    float fRowScale;            // 310
    uint8_t unk314[0x328 - 0x314];
    WorkshopMenuRow kRows[8];   // 328
};

// The captures of the lambda in WorkshopMenu.cpp that tests whether an entry is the one at a row's selection.
class WorkshopMenuEntryTest {
public:
    bool WorkshopMenu_lambda_75145c06_operator_call(BaseLoadedInventoryModel aDisplayItem, uint16_t auiRow) const;

    WorkshopMenu* pMenu;          // this of the enclosing function
    const uint16_t* puiFirstEntry; // captured by reference
    TESForm* const* ppForm;       // captured by reference
};

// src: PC_PDB_2019 0x140bf9720
// True when the entry sits at the selected position of the given row and holds the captured form.
bool WorkshopMenuEntryTest::WorkshopMenu_lambda_75145c06_operator_call(BaseLoadedInventoryModel aDisplayItem, uint16_t auiRow) const
{
    WorkshopMenu* pWorkshopMenu = pMenu;
    uint16_t uiFirstEntry = *puiFirstEntry;
    // The menu's first visible row: one, or two at full scale.
    uint16_t uiFirstRow = fabsf(pWorkshopMenu->fRowScale - 1.0f) <= 0.01f ? 2 : 1;
    uint16_t uiMenuRow = uiFirstRow - Workshop_uiCurrentRow + auiRow;
    uint32_t uiSelectedIndex = 0;
    Workshop_GetSelectedWorkshopMenuNode(auiRow, &uiSelectedIndex);
    uint16_t uiCenter = auiRow == Workshop_uiCurrentRow && pWorkshopMenu->kRows[uiMenuRow].fScrollTarget != 0.0f
                                && fabsf(pWorkshopMenu->kRows[uiMenuRow].fScrollSpeed) > 0.01f
                            ? 6
                            : 5;
    return aDisplayItem.uiRow == uiMenuRow
        && aDisplayItem.uiColumn == (uint16_t)(uiCenter - uiSelectedIndex + uiFirstEntry)
        && aDisplayItem.uiFormID == (*ppForm)->uiID;
}
}   // namespace ns_WorkshopMenu_lambda_75145c06_operator_call

// @f4 0x140bff3a0  bsmenu/bstinterpolator.h:80
float EaseOutInterpolator_operator_call(uint8_t *self,float a1)
{
    float v1;
    float v2;

    v1 = (float)cosf((3.1415927f - a1 * 3.1415927f) * 0.5f);
    v2 = 1.0f;
    if ((v1 <= 1.0f) && (v2 = 0.0f, 0.0f <= v1)) {
        v2 = v1;
    }
    return v2;
}
