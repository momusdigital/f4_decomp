// src/f4staging/f4blk_140bf0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x140bf18c0
namespace f4m_140bf18c0 {
class Actor;
class PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;   // PlayerCharacter::pinstanceS

namespace Workshop {
struct ContextData {
    ContextData(const Actor& arActor);
    uint64_t unk00[6];
};
void UpdateItemPanDistance(const ContextData& arContext, bool abNegative, float afAmount);
void UpdateItemHoldDistance(const ContextData& arContext, bool abNegative, float afAmount);
}

class MouseMoveEvent {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int iMouseInputX;   // 38
    int iMouseInputY;   // 3c
};

// WorkshopMenu as seen through its BSInputEventUser base (this = WorkshopMenu + 0x10).
class WorkshopMenuInputUser {
public:
    virtual void HandleEvent(const MouseMoveEvent* apEvent);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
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
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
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
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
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
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint16_t unk418;
    bool bInputAdjustMode;   // 41a (WorkshopMenu + 0x42a)
};

// src: PC_PDB_2019 0x140bf18c0 (WorkshopMenu::HandleEvent(MouseMoveEvent const*))
void WorkshopMenuInputUser::HandleEvent(const MouseMoveEvent* apEvent) {
    if (bInputAdjustMode) {
        Workshop::ContextData kContext(*reinterpret_cast<const Actor*>(DAT_145aa4388));
        float fX = static_cast<float>(apEvent->iMouseInputX);
        Workshop::UpdateItemPanDistance(kContext, fX < 0.0f, fabsf(fX * 0.05f));
        float fY = static_cast<float>(apEvent->iMouseInputY);
        Workshop::UpdateItemHoldDistance(kContext, fY < 0.0f, fabsf(fY * 0.05f));
    }
}
}   // namespace f4m_140bf18c0

// @f4 0x140bf1c60
namespace f4m_140bf1c60 {
extern unsigned short DAT_1458df5dc;         // Workshop::uiCurrentRow
extern unsigned __int64 DAT_145b5b6d8;       // appTimer.uiLastTime
extern float DAT_143783590;                  // fWorkshopAnimTime
extern const char* DAT_1437323c8;            // sWorkshopCanBuildNoMore.uValue.str
extern const char* DAT_143783520[4];         // pAnimVarNames
extern const char DAT_142d29c58[];           // "filter"
extern const char DAT_142d29c60[];           // "UIWorkshopModeMenuVerticalForward"

extern "C" void* FUN_141b41d40(void* pStorage, const char* apString);
extern "C" void FUN_141b41e60(void* pStorage);
extern "C" void FUN_14081d410(void* pHolder, const void* pName, float afValue);
extern "C" void FUN_1420d05e0(void* pObjectInterface, void* pData, const char* pName, const void* pValue, bool bIsDisplayObject);
extern "C" void FUN_1420b9c80(void* pObjectInterface, void* pValue, void* pData);

enum GFxValueType : unsigned int
{
    kUndefined = 0,
    kUInt = 4,
    kDisplayObject = 10,
    kManagedBit = 0x40,
    kTypeMask = 0x8F,
};

struct GFxValue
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

// src: PDB 1.10.155
class IAnimationGraphManagerHolder
{
public:
    bool SetGraphVariable(const BSFixedString& arVariable, float afValue);
};

class WorkshopMenuGeometry;

struct EaseOutInterpolator
{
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
        fStartTime = (float)DAT_145b5b6d8 - afMilliseconds * afStartPercent;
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

class WorkshopMenuGeometry : public IAnimationGraphManagerHolder
{
};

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
    GFxValue MenuObj;                                            // 0x20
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
    const Workshop::WorkshopMenuNode* pnode = Workshop::GetSelectedWorkshopMenuNode(DAT_1458df5dc + 1, uicolumn);
    if (pnode)
    {
        ++DAT_1458df5dc;
        SetItemIsNew(Workshop::GetWorkshopMenuNodeOriginFileIndex(*pnode));

        UpDownGlassAnimationInterpolator.StartInterpolation(0.0f, 1.0f, DAT_143783590, kAnimStartPercent);

        GFxValue value;
        value.pObjectInterface = nullptr;
        value.mValue.UIValue = 2;
        value.Type = kUInt;
        FUN_1420d05e0(MenuObj.pObjectInterface, MenuObj.mValue.pData, DAT_142d29c58, &value,
                      (MenuObj.Type & kTypeMask) == kDisplayObject);
        unsigned int valueType = value.Type;
        if ((unsigned char)(valueType >> 6) & 1)
            FUN_1420b9c80(value.pObjectInterface, &value, value.mValue.pData);

        for (unsigned int i = 0; i < 4; ++i)
        {
            LeftRightGlassAnimationInterpolator[i].StartInterpolation(1.0f, 0.0f, 0.0f, 0.0f);

            // BSFixedString for the animation graph variable, built and released around the set
            void* nameStorage[1];
            WorkshopMenuGeometry* pGeometry = spDisplayGeometry;
            FUN_14081d410(pGeometry, FUN_141b41d40(nameStorage, DAT_143783520[i]), 0.0f);
            FUN_141b41e60(nameStorage);
        }

        LoadDisplay3D(LeftRightGlassAnimationInterpolator[2].Finish == 1.0f ? false : true, true);
        CheckAndSetItemForPlacement();

        if (pnode->ChildA.size == 0 && LastBudget >= 1.0)
            SendHUDMessage::ShowHUDMessage(DAT_1437323c8, nullptr, true, true);
    }

    UIUtils::PlayMenuSound(DAT_142d29c60);
    UpdateRequirements(false);
    UpdateDisplayName();
}
}   // namespace f4m_140bf1c60
