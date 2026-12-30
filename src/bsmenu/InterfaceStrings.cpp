// Functions of bsmenu/InterfaceStrings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/FixedString.h"

// @f4 0x14204a830  bsmenu/InterfaceStrings.cpp:26
namespace ns_InterfaceStrings_QBarterMenu {
extern int S1_InterfaceStrings;
extern unsigned char BarterMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QBarterMenu_BarterMenuStr();

void* InterfaceStrings_QBarterMenu()
{
    if ((S1_InterfaceStrings & 1) == 0)
    {
        S1_InterfaceStrings = S1_InterfaceStrings | 1;
        BSFixedString_ctor_char(BarterMenuStr, "BarterMenu");
        atexit_atonexit(atexit_InterfaceStrings_QBarterMenu_BarterMenuStr);
    }
    return BarterMenuStr;
}
}   // namespace ns_InterfaceStrings_QBarterMenu

// @f4 0x14204a890  bsmenu/InterfaceStrings.cpp:27
namespace ns_InterfaceStrings_QBookMenu {
extern int S2_InterfaceStrings;
extern unsigned char BookMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QBookMenu_BookMenuStr();

void* InterfaceStrings_QBookMenu()
{
    if ((S2_InterfaceStrings & 1) == 0)
    {
        S2_InterfaceStrings = S2_InterfaceStrings | 1;
        BSFixedString_ctor_char(BookMenuStr, "BookMenu");
        atexit_atonexit(atexit_InterfaceStrings_QBookMenu_BookMenuStr);
    }
    return BookMenuStr;
}
}   // namespace ns_InterfaceStrings_QBookMenu

// @f4 0x14204a8f0  bsmenu/InterfaceStrings.cpp:28
namespace ns_InterfaceStrings_QBSOverlayMenu {
extern int S3_InterfaceStrings;
extern unsigned char BSOverlayMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QBSOverlayMenu_BSOverlayMenuStr();

void* InterfaceStrings_QBSOverlayMenu()
{
    if ((S3_InterfaceStrings & 1) == 0)
    {
        S3_InterfaceStrings = S3_InterfaceStrings | 1;
        BSFixedString_ctor_char(BSOverlayMenuStr, "BSOverlayMenu");
        atexit_atonexit(atexit_InterfaceStrings_QBSOverlayMenu_BSOverlayMenuStr);
    }
    return BSOverlayMenuStr;
}
}   // namespace ns_InterfaceStrings_QBSOverlayMenu

// @f4 0x14204a950  bsmenu/InterfaceStrings.cpp:29
namespace ns_InterfaceStrings_QButtonBarMenu {
extern int S4_InterfaceStrings;
extern unsigned char ButtonBarMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QButtonBarMenu_ButtonBarMenuStr();

void* InterfaceStrings_QButtonBarMenu()
{
    if ((S4_InterfaceStrings & 1) == 0)
    {
        S4_InterfaceStrings = S4_InterfaceStrings | 1;
        BSFixedString_ctor_char(ButtonBarMenuStr, "ButtonBarMenu");
        atexit_atonexit(atexit_InterfaceStrings_QButtonBarMenu_ButtonBarMenuStr);
    }
    return ButtonBarMenuStr;
}
}   // namespace ns_InterfaceStrings_QButtonBarMenu

// @f4 0x14204a9b0  bsmenu/InterfaceStrings.cpp:30
namespace ns_InterfaceStrings_QButtonBarWidget {
extern int S5_InterfaceStrings;
extern unsigned char ButtonBarWidgetStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QButtonBarWidget_ButtonBarWidgetStr();

void* InterfaceStrings_QButtonBarWidget()
{
    if ((S5_InterfaceStrings & 1) == 0)
    {
        S5_InterfaceStrings = S5_InterfaceStrings | 1;
        BSFixedString_ctor_char(ButtonBarWidgetStr, "ButtonBarWidget");
        atexit_atonexit(atexit_InterfaceStrings_QButtonBarWidget_ButtonBarWidgetStr);
    }
    return ButtonBarWidgetStr;
}
}   // namespace ns_InterfaceStrings_QButtonBarWidget

// @f4 0x14204aa10  bsmenu/InterfaceStrings.cpp:31
namespace ns_InterfaceStrings_QCloseMenu {
extern int S6_InterfaceStrings;
extern unsigned char CloseMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QCloseMenu_CloseMenuStr();

void* InterfaceStrings_QCloseMenu()
{
    if ((S6_InterfaceStrings & 1) == 0)
    {
        S6_InterfaceStrings = S6_InterfaceStrings | 1;
        BSFixedString_ctor_char(CloseMenuStr, "CloseMenu");
        atexit_atonexit(atexit_InterfaceStrings_QCloseMenu_CloseMenuStr);
    }
    return CloseMenuStr;
}
}   // namespace ns_InterfaceStrings_QCloseMenu

// @f4 0x14204aa70  bsmenu/InterfaceStrings.cpp:32
namespace ns_InterfaceStrings_QClosingAllMenus {
extern int S7_InterfaceStrings;
extern unsigned char ClosingAllMenusStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QClosingAllMenus_ClosingAllMenusStr();

void* InterfaceStrings_QClosingAllMenus()
{
    if ((S7_InterfaceStrings & 1) == 0)
    {
        S7_InterfaceStrings = S7_InterfaceStrings | 1;
        BSFixedString_ctor_char(ClosingAllMenusStr, "ClosingAllMenus");
        atexit_atonexit(atexit_InterfaceStrings_QClosingAllMenus_ClosingAllMenusStr);
    }
    return ClosingAllMenusStr;
}
}   // namespace ns_InterfaceStrings_QClosingAllMenus

// @f4 0x14204aad0  bsmenu/InterfaceStrings.cpp:33
namespace ns_InterfaceStrings_QConsole {
extern int S8_InterfaceStrings;
extern unsigned char ConsoleStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QConsole_ConsoleStr();

void* InterfaceStrings_QConsole()
{
    if ((S8_InterfaceStrings & 1) == 0)
    {
        S8_InterfaceStrings = S8_InterfaceStrings | 1;
        BSFixedString_ctor_char(ConsoleStr, "Console");
        atexit_atonexit(atexit_InterfaceStrings_QConsole_ConsoleStr);
    }
    return ConsoleStr;
}
}   // namespace ns_InterfaceStrings_QConsole

// @f4 0x14204ab30  bsmenu/InterfaceStrings.cpp:34
namespace ns_InterfaceStrings_QConsoleNativeUIMenu {
extern int S9_InterfaceStrings;
extern unsigned char ConsoleNativeUIMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QConsoleNativeUIMenu_ConsoleNativeUIMenuStr();

void* InterfaceStrings_QConsoleNativeUIMenu()
{
    if ((S9_InterfaceStrings & 1) == 0)
    {
        S9_InterfaceStrings = S9_InterfaceStrings | 1;
        BSFixedString_ctor_char(ConsoleNativeUIMenuStr, "ConsoleNativeUIMenu");
        atexit_atonexit(atexit_InterfaceStrings_QConsoleNativeUIMenu_ConsoleNativeUIMenuStr);
    }
    return ConsoleNativeUIMenuStr;
}
}   // namespace ns_InterfaceStrings_QConsoleNativeUIMenu

// @f4 0x14204ab90  bsmenu/InterfaceStrings.cpp:35
namespace ns_InterfaceStrings_QContainerMenu {
extern int S10_InterfaceStrings;
extern unsigned char ContainerMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QContainerMenu_ContainerMenuStr();

void* InterfaceStrings_QContainerMenu()
{
    if ((S10_InterfaceStrings & 1) == 0)
    {
        S10_InterfaceStrings = S10_InterfaceStrings | 1;
        BSFixedString_ctor_char(ContainerMenuStr, "ContainerMenu");
        atexit_atonexit(atexit_InterfaceStrings_QContainerMenu_ContainerMenuStr);
    }
    return ContainerMenuStr;
}
}   // namespace ns_InterfaceStrings_QContainerMenu

// @f4 0x14204abf0  bsmenu/InterfaceStrings.cpp:36
namespace ns_InterfaceStrings_QCookingMenu {
extern int S11_InterfaceStrings;
extern unsigned char CookingMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QCookingMenu_CookingMenuStr();

void* InterfaceStrings_QCookingMenu()
{
    if ((S11_InterfaceStrings & 1) == 0)
    {
        S11_InterfaceStrings = S11_InterfaceStrings | 1;
        BSFixedString_ctor_char(CookingMenuStr, "CookingMenu");
        atexit_atonexit(atexit_InterfaceStrings_QCookingMenu_CookingMenuStr);
    }
    return CookingMenuStr;
}
}   // namespace ns_InterfaceStrings_QCookingMenu

// @f4 0x14204ac50  bsmenu/InterfaceStrings.cpp:37
namespace ns_InterfaceStrings_QCraftingMenu {
extern int S12_InterfaceStrings;
extern unsigned char CraftingMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QCraftingMenu_CraftingMenuStr();

void* InterfaceStrings_QCraftingMenu()
{
    if ((S12_InterfaceStrings & 1) == 0)
    {
        S12_InterfaceStrings = S12_InterfaceStrings | 1;
        BSFixedString_ctor_char(CraftingMenuStr, "CraftingMenu");
        atexit_atonexit(atexit_InterfaceStrings_QCraftingMenu_CraftingMenuStr);
    }
    return CraftingMenuStr;
}
}   // namespace ns_InterfaceStrings_QCraftingMenu

// @f4 0x14204acb0  bsmenu/InterfaceStrings.cpp:38
namespace ns_InterfaceStrings_QCreationClubMenu {
extern int S13_InterfaceStrings;
extern unsigned char CreationClubMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QCreationClubMenu_CreationClubMenuStr();

void* InterfaceStrings_QCreationClubMenu()
{
    if ((S13_InterfaceStrings & 1) == 0)
    {
        S13_InterfaceStrings = S13_InterfaceStrings | 1;
        BSFixedString_ctor_char(CreationClubMenuStr, "CreationClubMenu");
        atexit_atonexit(atexit_InterfaceStrings_QCreationClubMenu_CreationClubMenuStr);
    }
    return CreationClubMenuStr;
}
}   // namespace ns_InterfaceStrings_QCreationClubMenu

// @f4 0x14204ad10  bsmenu/InterfaceStrings.cpp:39
namespace ns_InterfaceStrings_QCreditsMenu {
extern int S14_InterfaceStrings;
extern unsigned char CreditsMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QCreditsMenu_CreditsMenuStr();

void* InterfaceStrings_QCreditsMenu()
{
    if ((S14_InterfaceStrings & 1) == 0)
    {
        S14_InterfaceStrings = S14_InterfaceStrings | 1;
        BSFixedString_ctor_char(CreditsMenuStr, "CreditsMenu");
        atexit_atonexit(atexit_InterfaceStrings_QCreditsMenu_CreditsMenuStr);
    }
    return CreditsMenuStr;
}
}   // namespace ns_InterfaceStrings_QCreditsMenu

// @f4 0x14204ad70  bsmenu/InterfaceStrings.cpp:40
namespace ns_InterfaceStrings_QCursorMenu {
extern int S15_InterfaceStrings;
extern unsigned char CursorMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QCursorMenu_CursorMenuStr();

void* InterfaceStrings_QCursorMenu()
{
    if ((S15_InterfaceStrings & 1) == 0)
    {
        S15_InterfaceStrings = S15_InterfaceStrings | 1;
        BSFixedString_ctor_char(CursorMenuStr, "CursorMenu");
        atexit_atonexit(atexit_InterfaceStrings_QCursorMenu_CursorMenuStr);
    }
    return CursorMenuStr;
}
}   // namespace ns_InterfaceStrings_QCursorMenu

// @f4 0x14204add0  bsmenu/InterfaceStrings.cpp:41
namespace ns_InterfaceStrings_QDebugTextMenu {
extern int S16_InterfaceStrings;
extern unsigned char DebugTextMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QDebugTextMenu_DebugTextMenuStr();

void* InterfaceStrings_QDebugTextMenu()
{
    if ((S16_InterfaceStrings & 1) == 0)
    {
        S16_InterfaceStrings = S16_InterfaceStrings | 1;
        BSFixedString_ctor_char(DebugTextMenuStr, "DebugTextMenu");
        atexit_atonexit(atexit_InterfaceStrings_QDebugTextMenu_DebugTextMenuStr);
    }
    return DebugTextMenuStr;
}
}   // namespace ns_InterfaceStrings_QDebugTextMenu

// @f4 0x14204ae30  bsmenu/InterfaceStrings.cpp:42
namespace ns_InterfaceStrings_QDialogueHideButtons {
extern int S17_InterfaceStrings;
extern unsigned char DialogueHideButtonsStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QDialogueHideButtons_DialogueHideButtonsStr();

void* InterfaceStrings_QDialogueHideButtons()
{
    if ((S17_InterfaceStrings & 1) == 0)
    {
        S17_InterfaceStrings = S17_InterfaceStrings | 1;
        BSFixedString_ctor_char(DialogueHideButtonsStr, "DialogueHideButtons");
        atexit_atonexit(atexit_InterfaceStrings_QDialogueHideButtons_DialogueHideButtonsStr);
    }
    return DialogueHideButtonsStr;
}
}   // namespace ns_InterfaceStrings_QDialogueHideButtons

// @f4 0x14204ae90  bsmenu/InterfaceStrings.cpp:43
namespace ns_InterfaceStrings_QDialogueInDialogueCamera {
extern uint32_t S18_InterfaceStrings;
extern void* DialogueInDialogueCameraStr;
extern void atexit_InterfaceStrings_QDialogueInDialogueCamera_DialogueInDialogueCameraStr();
void BSFixedString_ctor_char(void** str, const char* text);
int atexit_atonexit(void (*func)());

// src: STRING "DialogueInDialogueCamera": returns the lazily constructed cached string.
void** GetDialogueInDialogueCameraString()
{
    if (!(S18_InterfaceStrings & 1)) {
        S18_InterfaceStrings |= 1;
        BSFixedString_ctor_char(&DialogueInDialogueCameraStr, "DialogueInDialogueCamera");
        atexit_atonexit(atexit_InterfaceStrings_QDialogueInDialogueCamera_DialogueInDialogueCameraStr);
    }
    return &DialogueInDialogueCameraStr;
}
}   // namespace ns_InterfaceStrings_QDialogueInDialogueCamera

// @f4 0x14204aef0  bsmenu/InterfaceStrings.cpp:44
namespace ns_InterfaceStrings_QDialogueLookingAtSpeaker {
extern int S19_InterfaceStrings;
extern unsigned char DialogueLookingAtSpeakerStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QDialogueLookingAtSpeaker_DialogueLookingAtSpeakerStr();

void* InterfaceStrings_QDialogueLookingAtSpeaker()
{
    if ((S19_InterfaceStrings & 1) == 0)
    {
        S19_InterfaceStrings = S19_InterfaceStrings | 1;
        BSFixedString_ctor_char(DialogueLookingAtSpeakerStr, "DialogueLookingAtSpeaker");
        atexit_atonexit(atexit_InterfaceStrings_QDialogueLookingAtSpeaker_DialogueLookingAtSpeakerStr);
    }
    return DialogueLookingAtSpeakerStr;
}
}   // namespace ns_InterfaceStrings_QDialogueLookingAtSpeaker

// @f4 0x14204af50  bsmenu/InterfaceStrings.cpp:45
namespace ns_InterfaceStrings_QDialogueMenu {
extern int S20_InterfaceStrings;
extern unsigned char DialogueMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QDialogueMenu_DialogueMenuStr();

void* InterfaceStrings_QDialogueMenu()
{
    if ((S20_InterfaceStrings & 1) == 0)
    {
        S20_InterfaceStrings = S20_InterfaceStrings | 1;
        BSFixedString_ctor_char(DialogueMenuStr, "DialogueMenu");
        atexit_atonexit(atexit_InterfaceStrings_QDialogueMenu_DialogueMenuStr);
    }
    return DialogueMenuStr;
}
}   // namespace ns_InterfaceStrings_QDialogueMenu

// @f4 0x14204afb0  bsmenu/InterfaceStrings.cpp:46
namespace ns_InterfaceStrings_QDialogueSetButtonText {
extern int S21_InterfaceStrings;
extern unsigned char DialogueSetButtonTextStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QDialogueSetButtonText_DialogueSetButtonTextStr();

void* InterfaceStrings_QDialogueSetButtonText()
{
    if ((S21_InterfaceStrings & 1) == 0)
    {
        S21_InterfaceStrings = S21_InterfaceStrings | 1;
        BSFixedString_ctor_char(DialogueSetButtonTextStr, "DialogueSetButtonText");
        atexit_atonexit(atexit_InterfaceStrings_QDialogueSetButtonText_DialogueSetButtonTextStr);
    }
    return DialogueSetButtonTextStr;
}
}   // namespace ns_InterfaceStrings_QDialogueSetButtonText

// @f4 0x14204b010  bsmenu/InterfaceStrings.cpp:47
namespace ns_InterfaceStrings_QDialogueShowButtons {
extern int S22_InterfaceStrings;
extern unsigned char DialogueShowButtonsStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QDialogueShowButtons_DialogueShowButtonsStr();

void* InterfaceStrings_QDialogueShowButtons()
{
    if ((S22_InterfaceStrings & 1) == 0)
    {
        S22_InterfaceStrings = S22_InterfaceStrings | 1;
        BSFixedString_ctor_char(DialogueShowButtonsStr, "DialogueShowButtons");
        atexit_atonexit(atexit_InterfaceStrings_QDialogueShowButtons_DialogueShowButtonsStr);
    }
    return DialogueShowButtonsStr;
}
}   // namespace ns_InterfaceStrings_QDialogueShowButtons

// @f4 0x14204b070  bsmenu/InterfaceStrings.cpp:48
namespace ns_InterfaceStrings_QDialogueShowSpeechChallenge {
extern int S23_InterfaceStrings;
extern unsigned char DialogueShowSpeechChallengeStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QDialogueShowSpeechChallenge_DialogueShowSpeechChallengeStr();

void* InterfaceStrings_QDialogueShowSpeechChallenge()
{
    if ((S23_InterfaceStrings & 1) == 0)
    {
        S23_InterfaceStrings = S23_InterfaceStrings | 1;
        BSFixedString_ctor_char(DialogueShowSpeechChallengeStr, "DialogueShowSpeechChallenge");
        atexit_atonexit(atexit_InterfaceStrings_QDialogueShowSpeechChallenge_DialogueShowSpeechChallengeStr);
    }
    return DialogueShowSpeechChallengeStr;
}
}   // namespace ns_InterfaceStrings_QDialogueShowSpeechChallenge

// @f4 0x14204b0d0  bsmenu/InterfaceStrings.cpp:49
namespace ns_InterfaceStrings_QExamineConfirmMenu {
extern uint32_t S24_InterfaceStrings;
extern FixedString ExamineConfirmMenuStr;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_InterfaceStrings_QExamineConfirmMenu_ExamineConfirmMenuStr();

// The menu name, built on first use and released at exit.
const FixedString* InterfaceStrings_QExamineConfirmMenu()
{
    if (!(S24_InterfaceStrings & 1))
    {
        S24_InterfaceStrings |= 1;
        BSFixedString_ctor_char(&ExamineConfirmMenuStr, "ExamineConfirmMenu");
        atexit_atonexit(atexit_InterfaceStrings_QExamineConfirmMenu_ExamineConfirmMenuStr);
    }
    return &ExamineConfirmMenuStr;
}
}   // namespace ns_InterfaceStrings_QExamineConfirmMenu

// @f4 0x14204b130  bsmenu/InterfaceStrings.cpp:50
namespace ns_InterfaceStrings_QExamineMenu {
extern int S25_InterfaceStrings;
extern unsigned char ExamineMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QExamineMenu_ExamineMenuStr();

void* InterfaceStrings_QExamineMenu()
{
    if ((S25_InterfaceStrings & 1) == 0)
    {
        S25_InterfaceStrings = S25_InterfaceStrings | 1;
        BSFixedString_ctor_char(ExamineMenuStr, "ExamineMenu");
        atexit_atonexit(atexit_InterfaceStrings_QExamineMenu_ExamineMenuStr);
    }
    return ExamineMenuStr;
}
}   // namespace ns_InterfaceStrings_QExamineMenu

// @f4 0x14204b190  bsmenu/InterfaceStrings.cpp:51
namespace ns_InterfaceStrings_QExamineMenuItem3D {
extern int S26_InterfaceStrings;
extern unsigned char ExamineMenuItem3DStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QExamineMenuItem3D_ExamineMenuItem3DStr();

void* InterfaceStrings_QExamineMenuItem3D()
{
    if ((S26_InterfaceStrings & 1) == 0)
    {
        S26_InterfaceStrings = S26_InterfaceStrings | 1;
        BSFixedString_ctor_char(ExamineMenuItem3DStr, "ExamineMenuItem3D");
        atexit_atonexit(atexit_InterfaceStrings_QExamineMenuItem3D_ExamineMenuItem3DStr);
    }
    return ExamineMenuItem3DStr;
}
}   // namespace ns_InterfaceStrings_QExamineMenuItem3D

// @f4 0x14204b1f0  bsmenu/InterfaceStrings.cpp:52
namespace ns_InterfaceStrings_QFaderMenu {
extern int S27_InterfaceStrings;
extern unsigned char FaderMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QFaderMenu_FaderMenuStr();

void* InterfaceStrings_QFaderMenu()
{
    if ((S27_InterfaceStrings & 1) == 0)
    {
        S27_InterfaceStrings = S27_InterfaceStrings | 1;
        BSFixedString_ctor_char(FaderMenuStr, "FaderMenu");
        atexit_atonexit(atexit_InterfaceStrings_QFaderMenu_FaderMenuStr);
    }
    return FaderMenuStr;
}
}   // namespace ns_InterfaceStrings_QFaderMenu

// @f4 0x14204b250  bsmenu/InterfaceStrings.cpp:53
namespace ns_InterfaceStrings_QFavoritesMenu {
extern uint32_t S28_InterfaceStrings;
extern FixedString FavoritesMenuStr;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_InterfaceStrings_QFavoritesMenu_FavoritesMenuStr();

// The "FavoritesMenu" name, built on first use and released at exit.
const FixedString* InterfaceStrings_QFavoritesMenu()
{
    if (!(S28_InterfaceStrings & 1))
    {
        S28_InterfaceStrings |= 1;
        BSFixedString_ctor_char(&FavoritesMenuStr, "FavoritesMenu");
        atexit_atonexit(atexit_InterfaceStrings_QFavoritesMenu_FavoritesMenuStr);
    }
    return &FavoritesMenuStr;
}
}   // namespace ns_InterfaceStrings_QFavoritesMenu

// @f4 0x14204b2b0  bsmenu/InterfaceStrings.cpp:54
namespace ns_InterfaceStrings_QFlatScreenModel {
extern int S29_InterfaceStrings;
extern unsigned char FlatScreenModelStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QFlatScreenModel_FlatScreenModelStr();

void* InterfaceStrings_QFlatScreenModel()
{
    if ((S29_InterfaceStrings & 1) == 0)
    {
        S29_InterfaceStrings = S29_InterfaceStrings | 1;
        BSFixedString_ctor_char(FlatScreenModelStr, "FlatScreenModel");
        atexit_atonexit(atexit_InterfaceStrings_QFlatScreenModel_FlatScreenModelStr);
    }
    return FlatScreenModelStr;
}
}   // namespace ns_InterfaceStrings_QFlatScreenModel

// @f4 0x14204b310  bsmenu/InterfaceStrings.cpp:55
namespace ns_InterfaceStrings_QFloatingQuestMarkers {
extern int S30_InterfaceStrings;
extern unsigned char FloatingQuestMarkersStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QFloatingQuestMarkers_FloatingQuestMarkersStr();

void* InterfaceStrings_QFloatingQuestMarkers()
{
    if ((S30_InterfaceStrings & 1) == 0)
    {
        S30_InterfaceStrings = S30_InterfaceStrings | 1;
        BSFixedString_ctor_char(FloatingQuestMarkersStr, "FloatingQuestMarkers");
        atexit_atonexit(atexit_InterfaceStrings_QFloatingQuestMarkers_FloatingQuestMarkersStr);
    }
    return FloatingQuestMarkersStr;
}
}   // namespace ns_InterfaceStrings_QFloatingQuestMarkers

// @f4 0x14204b370  bsmenu/InterfaceStrings.cpp:56
namespace ns_InterfaceStrings_QGenericMenu {
extern int S31_InterfaceStrings;
extern unsigned char GenericMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QGenericMenu_GenericMenuStr();

void* InterfaceStrings_QGenericMenu()
{
    if ((S31_InterfaceStrings & 1) == 0)
    {
        S31_InterfaceStrings = S31_InterfaceStrings | 1;
        BSFixedString_ctor_char(GenericMenuStr, "GenericMenu");
        atexit_atonexit(atexit_InterfaceStrings_QGenericMenu_GenericMenuStr);
    }
    return GenericMenuStr;
}
}   // namespace ns_InterfaceStrings_QGenericMenu

// @f4 0x14204b3d0  bsmenu/InterfaceStrings.cpp:57
namespace ns_InterfaceStrings_QGraphWidget {
extern int S32_InterfaceStrings;
extern unsigned char GraphWidgetStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QGraphWidget_GraphWidgetStr();

void* InterfaceStrings_QGraphWidget()
{
    if ((S32_InterfaceStrings & 1) == 0)
    {
        S32_InterfaceStrings = S32_InterfaceStrings | 1;
        BSFixedString_ctor_char(GraphWidgetStr, "GraphWidget");
        atexit_atonexit(atexit_InterfaceStrings_QGraphWidget_GraphWidgetStr);
    }
    return GraphWidgetStr;
}
}   // namespace ns_InterfaceStrings_QGraphWidget

// @f4 0x14204b430  bsmenu/InterfaceStrings.cpp:58
namespace ns_InterfaceStrings_QHUDCamData {
extern const char str_HUDCamData[];     // "HUDCamData"
extern unsigned char HUDCamDataStr[]; // the lazily constructed HUDCamData string
extern unsigned S33_InterfaceStrings;        // one-bit initialization guard

extern "C" {
    void __fastcall BSFixedString_ctor_char(void* string, const char* value); // BSFixedString::BSFixedString
    int __cdecl atexit_atonexit(void (__cdecl* callback)());          // register an atexit callback
    void __cdecl atexit_InterfaceStrings_QHUDCamData_HUDCamDataStr();                                   // destructor for the static string
}

// InterfaceStrings::QHUDCamData  // src: PDB 1.10.155
extern "C" unsigned char* InterfaceStrings_QHUDCamData()
{
    unsigned int guard = S33_InterfaceStrings;
    if ((guard & 1) == 0)
    {
        S33_InterfaceStrings = guard | 1;
        BSFixedString_ctor_char(HUDCamDataStr, str_HUDCamData);
        atexit_atonexit(atexit_InterfaceStrings_QHUDCamData_HUDCamDataStr);
    }
    return HUDCamDataStr;
}
}   // namespace ns_InterfaceStrings_QHUDCamData

// @f4 0x14204b490  bsmenu/InterfaceStrings.cpp:60
namespace ns_InterfaceStrings_QHUDScreenModel {
extern int S35_InterfaceStrings;
extern unsigned char HUDScreenModelStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QHUDScreenModel_HUDScreenModelStr();

void* InterfaceStrings_QHUDScreenModel()
{
    if ((S35_InterfaceStrings & 1) == 0)
    {
        S35_InterfaceStrings = S35_InterfaceStrings | 1;
        BSFixedString_ctor_char(HUDScreenModelStr, "HUDScreenModel");
        atexit_atonexit(atexit_InterfaceStrings_QHUDScreenModel_HUDScreenModelStr);
    }
    return HUDScreenModelStr;
}
}   // namespace ns_InterfaceStrings_QHUDScreenModel

// @f4 0x14204b4f0  bsmenu/InterfaceStrings.cpp:59
namespace ns_InterfaceStrings_QHUDMenu {
extern int S34_InterfaceStrings;
extern unsigned char HUDMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QHUDMenu_HUDMenuStr();

void* InterfaceStrings_QHUDMenu()
{
    if ((S34_InterfaceStrings & 1) == 0)
    {
        S34_InterfaceStrings = S34_InterfaceStrings | 1;
        BSFixedString_ctor_char(HUDMenuStr, "HUDMenu");
        atexit_atonexit(atexit_InterfaceStrings_QHUDMenu_HUDMenuStr);
    }
    return HUDMenuStr;
}
}   // namespace ns_InterfaceStrings_QHUDMenu

// @f4 0x14204b550  bsmenu/InterfaceStrings.cpp:61
namespace ns_InterfaceStrings_QInventoryMenu {
extern int S36_InterfaceStrings;
extern unsigned char InventoryMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QInventoryMenu_InventoryMenuStr();

void* InterfaceStrings_QInventoryMenu()
{
    if ((S36_InterfaceStrings & 1) == 0)
    {
        S36_InterfaceStrings = S36_InterfaceStrings | 1;
        BSFixedString_ctor_char(InventoryMenuStr, "InventoryMenu");
        atexit_atonexit(atexit_InterfaceStrings_QInventoryMenu_InventoryMenuStr);
    }
    return InventoryMenuStr;
}
}   // namespace ns_InterfaceStrings_QInventoryMenu

// @f4 0x14204b5b0  bsmenu/InterfaceStrings.cpp:62
namespace ns_InterfaceStrings_QJournalSetttingsSaved {

extern FixedString JournalSetttingsSavedStr;
extern uint32_t S37_InterfaceStrings;
void atexit_InterfaceStrings_QJournalSetttingsSaved_JournalSetttingsSavedStr();
int atexit_atonexit(void (*cleanup)());
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);

const FixedString* InterfaceStrings_QJournalSetttingsSaved()
{
    if (!(S37_InterfaceStrings & 1))
    {
        S37_InterfaceStrings |= 1;
        BSFixedString_ctor_char(&JournalSetttingsSavedStr, "JournalSetttingsSaved");
        atexit_atonexit(atexit_InterfaceStrings_QJournalSetttingsSaved_JournalSetttingsSavedStr);
    }
    return &JournalSetttingsSavedStr;
}
}   // namespace ns_InterfaceStrings_QJournalSetttingsSaved

// @f4 0x14204b610  bsmenu/InterfaceStrings.cpp:63
namespace ns_InterfaceStrings_QKinectMenu {
extern int S38_InterfaceStrings;
extern unsigned char KinectMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QKinectMenu_KinectMenuStr();

void* InterfaceStrings_QKinectMenu()
{
    if ((S38_InterfaceStrings & 1) == 0)
    {
        S38_InterfaceStrings = S38_InterfaceStrings | 1;
        BSFixedString_ctor_char(KinectMenuStr, "KinectMenu");
        atexit_atonexit(atexit_InterfaceStrings_QKinectMenu_KinectMenuStr);
    }
    return KinectMenuStr;
}
}   // namespace ns_InterfaceStrings_QKinectMenu

// @f4 0x14204b670  bsmenu/InterfaceStrings.cpp:64
namespace ns_InterfaceStrings_QLevelUpMenu {
extern int S39_InterfaceStrings;
extern unsigned char LevelUpMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QLevelUpMenu_LevelUpMenuStr();

void* InterfaceStrings_QLevelUpMenu()
{
    if ((S39_InterfaceStrings & 1) == 0)
    {
        S39_InterfaceStrings = S39_InterfaceStrings | 1;
        BSFixedString_ctor_char(LevelUpMenuStr, "LevelUpMenu");
        atexit_atonexit(atexit_InterfaceStrings_QLevelUpMenu_LevelUpMenuStr);
    }
    return LevelUpMenuStr;
}
}   // namespace ns_InterfaceStrings_QLevelUpMenu

// @f4 0x14204b6d0  bsmenu/InterfaceStrings.cpp:65
namespace ns_InterfaceStrings_QLoadingMenu {
extern int S40_InterfaceStrings;
extern unsigned char LoadingMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QLoadingMenu_LoadingMenuStr();

void* InterfaceStrings_QLoadingMenu()
{
    if ((S40_InterfaceStrings & 1) == 0)
    {
        S40_InterfaceStrings = S40_InterfaceStrings | 1;
        BSFixedString_ctor_char(LoadingMenuStr, "LoadingMenu");
        atexit_atonexit(atexit_InterfaceStrings_QLoadingMenu_LoadingMenuStr);
    }
    return LoadingMenuStr;
}
}   // namespace ns_InterfaceStrings_QLoadingMenu

// @f4 0x14204b730  bsmenu/InterfaceStrings.cpp:66
namespace ns_InterfaceStrings_QLoadingMenuFadeIn {
extern int S41_InterfaceStrings;
extern unsigned char LoadingMenuFadeInStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QLoadingMenuFadeIn_LoadingMenuFadeInStr();

void* InterfaceStrings_QLoadingMenuFadeIn()
{
    if ((S41_InterfaceStrings & 1) == 0)
    {
        S41_InterfaceStrings = S41_InterfaceStrings | 1;
        BSFixedString_ctor_char(LoadingMenuFadeInStr, "LoadingMenuFadeIn");
        atexit_atonexit(atexit_InterfaceStrings_QLoadingMenuFadeIn_LoadingMenuFadeInStr);
    }
    return LoadingMenuFadeInStr;
}
}   // namespace ns_InterfaceStrings_QLoadingMenuFadeIn

// @f4 0x14204b790  bsmenu/InterfaceStrings.cpp:67
namespace ns_InterfaceStrings_QLoadingMenuNewLocation {
extern int S42_InterfaceStrings;
extern unsigned char LoadingMenuNewLocationStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QLoadingMenuNewLocation_LoadingMenuNewLocationStr();

void* InterfaceStrings_QLoadingMenuNewLocation()
{
    if ((S42_InterfaceStrings & 1) == 0)
    {
        S42_InterfaceStrings = S42_InterfaceStrings | 1;
        BSFixedString_ctor_char(LoadingMenuNewLocationStr, "LoadingMenuNewLocation");
        atexit_atonexit(atexit_InterfaceStrings_QLoadingMenuNewLocation_LoadingMenuNewLocationStr);
    }
    return LoadingMenuNewLocationStr;
}
}   // namespace ns_InterfaceStrings_QLoadingMenuNewLocation

// @f4 0x14204b7f0  bsmenu/InterfaceStrings.cpp:68
namespace ns_InterfaceStrings_QLockpickingMenu {

extern FixedString LockpickingMenuStr;
extern uint32_t S43_InterfaceStrings;
void atexit_InterfaceStrings_QLockpickingMenu_LockpickingMenuStr();
int atexit_atonexit(void (*cleanup)());
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);

const FixedString* InterfaceStrings_QLockpickingMenu()
{
    if (!(S43_InterfaceStrings & 1))
    {
        S43_InterfaceStrings |= 1;
        BSFixedString_ctor_char(&LockpickingMenuStr, "LockpickingMenu");
        atexit_atonexit(atexit_InterfaceStrings_QLockpickingMenu_LockpickingMenuStr);
    }
    return &LockpickingMenuStr;
}
}   // namespace ns_InterfaceStrings_QLockpickingMenu

// @f4 0x14204b850  bsmenu/InterfaceStrings.cpp:69
namespace ns_InterfaceStrings_QLockpickingMenu3D {
extern int S44_InterfaceStrings;
extern unsigned char LockpickingMenu3DStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QLockpickingMenu3D_LockpickingMenu3DStr();

void* InterfaceStrings_QLockpickingMenu3D()
{
    if ((S44_InterfaceStrings & 1) == 0)
    {
        S44_InterfaceStrings = S44_InterfaceStrings | 1;
        BSFixedString_ctor_char(LockpickingMenu3DStr, "LockpickingMenu3D");
        atexit_atonexit(atexit_InterfaceStrings_QLockpickingMenu3D_LockpickingMenu3DStr);
    }
    return LockpickingMenu3DStr;
}
}   // namespace ns_InterfaceStrings_QLockpickingMenu3D

// @f4 0x14204b8b0  bsmenu/InterfaceStrings.cpp:70
namespace ns_InterfaceStrings_QLooksMenu {
extern int S45_InterfaceStrings;
extern unsigned char LooksMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QLooksMenu_LooksMenuStr();

void* InterfaceStrings_QLooksMenu()
{
    if ((S45_InterfaceStrings & 1) == 0)
    {
        S45_InterfaceStrings = S45_InterfaceStrings | 1;
        BSFixedString_ctor_char(LooksMenuStr, "LooksMenu");
        atexit_atonexit(atexit_InterfaceStrings_QLooksMenu_LooksMenuStr);
    }
    return LooksMenuStr;
}
}   // namespace ns_InterfaceStrings_QLooksMenu

// @f4 0x14204b910  bsmenu/InterfaceStrings.cpp:71
namespace ns_InterfaceStrings_QMagicMenu {
extern int S46_InterfaceStrings;
extern unsigned char MagicMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QMagicMenu_MagicMenuStr();

void* InterfaceStrings_QMagicMenu()
{
    if ((S46_InterfaceStrings & 1) == 0)
    {
        S46_InterfaceStrings = S46_InterfaceStrings | 1;
        BSFixedString_ctor_char(MagicMenuStr, "MagicMenu");
        atexit_atonexit(atexit_InterfaceStrings_QMagicMenu_MagicMenuStr);
    }
    return MagicMenuStr;
}
}   // namespace ns_InterfaceStrings_QMagicMenu

// @f4 0x14204b970  bsmenu/InterfaceStrings.cpp:72
namespace ns_InterfaceStrings_QMainMenu {
extern int S47_InterfaceStrings;
extern unsigned char MainMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QMainMenu_MainMenuStr();

void* InterfaceStrings_QMainMenu()
{
    if ((S47_InterfaceStrings & 1) == 0)
    {
        S47_InterfaceStrings = S47_InterfaceStrings | 1;
        BSFixedString_ctor_char(MainMenuStr, "MainMenu");
        atexit_atonexit(atexit_InterfaceStrings_QMainMenu_MainMenuStr);
    }
    return MainMenuStr;
}
}   // namespace ns_InterfaceStrings_QMainMenu

// @f4 0x14204b9d0  bsmenu/InterfaceStrings.cpp:73
namespace ns_InterfaceStrings_QMapMenu {
extern int S48_InterfaceStrings;
extern unsigned char MapMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QMapMenu_MapMenuStr();

void* InterfaceStrings_QMapMenu()
{
    if ((S48_InterfaceStrings & 1) == 0)
    {
        S48_InterfaceStrings = S48_InterfaceStrings | 1;
        BSFixedString_ctor_char(MapMenuStr, "MapMenu");
        atexit_atonexit(atexit_InterfaceStrings_QMapMenu_MapMenuStr);
    }
    return MapMenuStr;
}
}   // namespace ns_InterfaceStrings_QMapMenu

// @f4 0x14204ba30  bsmenu/InterfaceStrings.cpp:74
namespace ns_InterfaceStrings_QMenuTextureDegradeEvent {
extern int S49_InterfaceStrings;
extern unsigned char MenuTextureDegradeEventStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QMenuTextureDegradeEvent_MenuTextureDegradeEventStr();

void* InterfaceStrings_QMenuTextureDegradeEvent()
{
    if ((S49_InterfaceStrings & 1) == 0)
    {
        S49_InterfaceStrings = S49_InterfaceStrings | 1;
        BSFixedString_ctor_char(MenuTextureDegradeEventStr, "MenuTextureDegradeEvent");
        atexit_atonexit(atexit_InterfaceStrings_QMenuTextureDegradeEvent_MenuTextureDegradeEventStr);
    }
    return MenuTextureDegradeEventStr;
}
}   // namespace ns_InterfaceStrings_QMenuTextureDegradeEvent

// @f4 0x14204ba90  bsmenu/InterfaceStrings.cpp:75
namespace ns_InterfaceStrings_QMessageBoxMenu {
extern int S50_InterfaceStrings;
extern unsigned char MessageBoxMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QMessageBoxMenu_MessageBoxMenuStr();

void* InterfaceStrings_QMessageBoxMenu()
{
    if ((S50_InterfaceStrings & 1) == 0)
    {
        S50_InterfaceStrings = S50_InterfaceStrings | 1;
        BSFixedString_ctor_char(MessageBoxMenuStr, "MessageBoxMenu");
        atexit_atonexit(atexit_InterfaceStrings_QMessageBoxMenu_MessageBoxMenuStr);
    }
    return MessageBoxMenuStr;
}
}   // namespace ns_InterfaceStrings_QMessageBoxMenu

// @f4 0x14204baf0  bsmenu/InterfaceStrings.cpp:76
namespace ns_InterfaceStrings_QMultiActivateMenu {
extern int S51_InterfaceStrings;
extern unsigned char MultiActivateMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QMultiActivateMenu_MultiActivateMenuStr();

void* InterfaceStrings_QMultiActivateMenu()
{
    if ((S51_InterfaceStrings & 1) == 0)
    {
        S51_InterfaceStrings = S51_InterfaceStrings | 1;
        BSFixedString_ctor_char(MultiActivateMenuStr, "MultiActivateMenu");
        atexit_atonexit(atexit_InterfaceStrings_QMultiActivateMenu_MultiActivateMenuStr);
    }
    return MultiActivateMenuStr;
}
}   // namespace ns_InterfaceStrings_QMultiActivateMenu

// @f4 0x14204bb50  bsmenu/InterfaceStrings.cpp:77
namespace ns_InterfaceStrings_QNoMenu {
extern int S52_InterfaceStrings;
extern unsigned char NoMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QNoMenu_NoMenuStr();

void* InterfaceStrings_QNoMenu()
{
    if ((S52_InterfaceStrings & 1) == 0)
    {
        S52_InterfaceStrings = S52_InterfaceStrings | 1;
        BSFixedString_ctor_char(NoMenuStr, "NoMenu");
        atexit_atonexit(atexit_InterfaceStrings_QNoMenu_NoMenuStr);
    }
    return NoMenuStr;
}
}   // namespace ns_InterfaceStrings_QNoMenu

// @f4 0x14204bbb0  bsmenu/InterfaceStrings.cpp:78
namespace ns_InterfaceStrings_QOnPipboyOpening {
extern int S53_InterfaceStrings;
extern unsigned char OnPipboyOpeningStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QOnPipboyOpening_OnPipboyOpeningStr();

void* InterfaceStrings_QOnPipboyOpening()
{
    if ((S53_InterfaceStrings & 1) == 0)
    {
        S53_InterfaceStrings = S53_InterfaceStrings | 1;
        BSFixedString_ctor_char(OnPipboyOpeningStr, "OnPipboyOpening");
        atexit_atonexit(atexit_InterfaceStrings_QOnPipboyOpening_OnPipboyOpeningStr);
    }
    return OnPipboyOpeningStr;
}
}   // namespace ns_InterfaceStrings_QOnPipboyOpening

// @f4 0x14204bc10  bsmenu/InterfaceStrings.cpp:79
namespace ns_InterfaceStrings_QPauseMenu {
extern int S54_InterfaceStrings;
extern unsigned char PauseMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QPauseMenu_PauseMenuStr();

void* InterfaceStrings_QPauseMenu()
{
    if ((S54_InterfaceStrings & 1) == 0)
    {
        S54_InterfaceStrings = S54_InterfaceStrings | 1;
        BSFixedString_ctor_char(PauseMenuStr, "PauseMenu");
        atexit_atonexit(atexit_InterfaceStrings_QPauseMenu_PauseMenuStr);
    }
    return PauseMenuStr;
}
}   // namespace ns_InterfaceStrings_QPauseMenu

// @f4 0x14204bc70  bsmenu/InterfaceStrings.cpp:80
namespace ns_InterfaceStrings_QPauseMenuBackOutFromLoadGame {
extern int S55_InterfaceStrings;
extern unsigned char PauseMenuBackOutFromLoadGameStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QPauseMenuBackOutFromLoadGame_PauseMenuBackOutFromLoadGameStr();

void* InterfaceStrings_QPauseMenuBackOutFromLoadGame()
{
    if ((S55_InterfaceStrings & 1) == 0)
    {
        S55_InterfaceStrings = S55_InterfaceStrings | 1;
        BSFixedString_ctor_char(PauseMenuBackOutFromLoadGameStr, "PauseMenuBackOutFromLoadGame");
        atexit_atonexit(atexit_InterfaceStrings_QPauseMenuBackOutFromLoadGame_PauseMenuBackOutFromLoadGameStr);
    }
    return PauseMenuBackOutFromLoadGameStr;
}
}   // namespace ns_InterfaceStrings_QPauseMenuBackOutFromLoadGame

// @f4 0x14204bcd0  bsmenu/InterfaceStrings.cpp:81
namespace ns_InterfaceStrings_QPipboyHolotapeMenu {
extern int S56_InterfaceStrings;
extern unsigned char PipboyHolotapeMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QPipboyHolotapeMenu_PipboyHolotapeMenuStr();

void* InterfaceStrings_QPipboyHolotapeMenu()
{
    if ((S56_InterfaceStrings & 1) == 0)
    {
        S56_InterfaceStrings = S56_InterfaceStrings | 1;
        BSFixedString_ctor_char(PipboyHolotapeMenuStr, "PipboyHolotapeMenu");
        atexit_atonexit(atexit_InterfaceStrings_QPipboyHolotapeMenu_PipboyHolotapeMenuStr);
    }
    return PipboyHolotapeMenuStr;
}
}   // namespace ns_InterfaceStrings_QPipboyHolotapeMenu

// @f4 0x14204bd30  bsmenu/InterfaceStrings.cpp:82
namespace ns_InterfaceStrings_QPipboyMenu {
extern int S57_InterfaceStrings;
extern unsigned char PipboyMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QPipboyMenu_PipboyMenuStr();

void* InterfaceStrings_QPipboyMenu()
{
    if ((S57_InterfaceStrings & 1) == 0)
    {
        S57_InterfaceStrings = S57_InterfaceStrings | 1;
        BSFixedString_ctor_char(PipboyMenuStr, "PipboyMenu");
        atexit_atonexit(atexit_InterfaceStrings_QPipboyMenu_PipboyMenuStr);
    }
    return PipboyMenuStr;
}
}   // namespace ns_InterfaceStrings_QPipboyMenu

// @f4 0x14204bd90  bsmenu/InterfaceStrings.cpp:83
namespace ns_InterfaceStrings_QPipboyOpeningSequenceMenu {
extern int S58_InterfaceStrings;
extern unsigned char PipboyOpeningSequenceMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QPipboyOpeningSequenceMenu_PipboyOpeningSequenceMenuStr();

void* InterfaceStrings_QPipboyOpeningSequenceMenu()
{
    if ((S58_InterfaceStrings & 1) == 0)
    {
        S58_InterfaceStrings = S58_InterfaceStrings | 1;
        BSFixedString_ctor_char(PipboyOpeningSequenceMenuStr, "PipboyOpeningSequenceMenu");
        atexit_atonexit(atexit_InterfaceStrings_QPipboyOpeningSequenceMenu_PipboyOpeningSequenceMenuStr);
    }
    return PipboyOpeningSequenceMenuStr;
}
}   // namespace ns_InterfaceStrings_QPipboyOpeningSequenceMenu

// @f4 0x14204bdf0  bsmenu/InterfaceStrings.cpp:84
namespace ns_InterfaceStrings_QPlayBinkMenu {
extern int S59_InterfaceStrings;
extern unsigned char PlayBinkMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QPlayBinkMenu_PlayBinkMenuStr();

void* InterfaceStrings_QPlayBinkMenu()
{
    if ((S59_InterfaceStrings & 1) == 0)
    {
        S59_InterfaceStrings = S59_InterfaceStrings | 1;
        BSFixedString_ctor_char(PlayBinkMenuStr, "PlayBinkMenu");
        atexit_atonexit(atexit_InterfaceStrings_QPlayBinkMenu_PlayBinkMenuStr);
    }
    return PlayBinkMenuStr;
}
}   // namespace ns_InterfaceStrings_QPlayBinkMenu

// @f4 0x14204be50  bsmenu/InterfaceStrings.cpp:85
namespace ns_InterfaceStrings_QPowerArmorHUDMenu {
extern int S60_InterfaceStrings;
extern unsigned char PowerArmorHUDMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QPowerArmorHUDMenu_PowerArmorHUDMenuStr();

void* InterfaceStrings_QPowerArmorHUDMenu()
{
    if ((S60_InterfaceStrings & 1) == 0)
    {
        S60_InterfaceStrings = S60_InterfaceStrings | 1;
        BSFixedString_ctor_char(PowerArmorHUDMenuStr, "PowerArmorHUDMenu");
        atexit_atonexit(atexit_InterfaceStrings_QPowerArmorHUDMenu_PowerArmorHUDMenuStr);
    }
    return PowerArmorHUDMenuStr;
}
}   // namespace ns_InterfaceStrings_QPowerArmorHUDMenu

// @f4 0x14204beb0  bsmenu/InterfaceStrings.cpp:86
namespace ns_InterfaceStrings_QPowerArmorModMenu {
extern int S61_InterfaceStrings;
extern unsigned char PowerArmorModMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QPowerArmorModMenu_PowerArmorModMenuStr();

void* InterfaceStrings_QPowerArmorModMenu()
{
    if ((S61_InterfaceStrings & 1) == 0)
    {
        S61_InterfaceStrings = S61_InterfaceStrings | 1;
        BSFixedString_ctor_char(PowerArmorModMenuStr, "PowerArmorModMenu");
        atexit_atonexit(atexit_InterfaceStrings_QPowerArmorModMenu_PowerArmorModMenuStr);
    }
    return PowerArmorModMenuStr;
}
}   // namespace ns_InterfaceStrings_QPowerArmorModMenu

// @f4 0x14204bf10  bsmenu/InterfaceStrings.cpp:87
namespace ns_InterfaceStrings_QPreviousMod {
extern uint32_t S62_InterfaceStrings;
extern void* PreviousModStr;
extern void atexit_InterfaceStrings_QPreviousMod_PreviousModStr();
void BSFixedString_ctor_char(void** str, const char* text);
int atexit_atonexit(void (*func)());

// src: STRING "PreviousMod": returns the lazily constructed cached string.
void** GetPreviousModString()
{
    if (!(S62_InterfaceStrings & 1)) {
        S62_InterfaceStrings |= 1;
        BSFixedString_ctor_char(&PreviousModStr, "PreviousMod");
        atexit_atonexit(atexit_InterfaceStrings_QPreviousMod_PreviousModStr);
    }
    return &PreviousModStr;
}
}   // namespace ns_InterfaceStrings_QPreviousMod

// @f4 0x14204bf70  bsmenu/InterfaceStrings.cpp:88
namespace ns_InterfaceStrings_QPreviousSelect {
extern int S63_InterfaceStrings;
extern unsigned char PreviousSelectStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QPreviousSelect_PreviousSelectStr();

void* InterfaceStrings_QPreviousSelect()
{
    if ((S63_InterfaceStrings & 1) == 0)
    {
        S63_InterfaceStrings = S63_InterfaceStrings | 1;
        BSFixedString_ctor_char(PreviousSelectStr, "PreviousSelect");
        atexit_atonexit(atexit_InterfaceStrings_QPreviousSelect_PreviousSelectStr);
    }
    return PreviousSelectStr;
}
}   // namespace ns_InterfaceStrings_QPreviousSelect

// @f4 0x14204bfd0  bsmenu/InterfaceStrings.cpp:89
namespace ns_InterfaceStrings_QPromptMenu {
extern int S64_InterfaceStrings;
extern unsigned char PromptMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QPromptMenu_PromptMenuStr();

void* InterfaceStrings_QPromptMenu()
{
    if ((S64_InterfaceStrings & 1) == 0)
    {
        S64_InterfaceStrings = S64_InterfaceStrings | 1;
        BSFixedString_ctor_char(PromptMenuStr, "PromptMenu");
        atexit_atonexit(atexit_InterfaceStrings_QPromptMenu_PromptMenuStr);
    }
    return PromptMenuStr;
}
}   // namespace ns_InterfaceStrings_QPromptMenu

// @f4 0x14204c030  bsmenu/InterfaceStrings.cpp:90
namespace ns_InterfaceStrings_QQuantityData {
extern int S65_InterfaceStrings;
extern unsigned char QuantityDataStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QQuantityData_QuantityDataStr();

void* InterfaceStrings_QQuantityData()
{
    if ((S65_InterfaceStrings & 1) == 0)
    {
        S65_InterfaceStrings = S65_InterfaceStrings | 1;
        BSFixedString_ctor_char(QuantityDataStr, "QuantityData");
        atexit_atonexit(atexit_InterfaceStrings_QQuantityData_QuantityDataStr);
    }
    return QuantityDataStr;
}
}   // namespace ns_InterfaceStrings_QQuantityData

// @f4 0x14204c090  bsmenu/InterfaceStrings.cpp:91
namespace ns_InterfaceStrings_QQuantityMenu {
extern int S66_InterfaceStrings;
extern unsigned char QuantityMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QQuantityMenu_QuantityMenuStr();

void* InterfaceStrings_QQuantityMenu()
{
    if ((S66_InterfaceStrings & 1) == 0)
    {
        S66_InterfaceStrings = S66_InterfaceStrings | 1;
        BSFixedString_ctor_char(QuantityMenuStr, "QuantityMenu");
        atexit_atonexit(atexit_InterfaceStrings_QQuantityMenu_QuantityMenuStr);
    }
    return QuantityMenuStr;
}
}   // namespace ns_InterfaceStrings_QQuantityMenu

// @f4 0x14204c0f0  bsmenu/InterfaceStrings.cpp:92
namespace ns_InterfaceStrings_QRaceSexMenu {
extern int S67_InterfaceStrings;
extern unsigned char RaceSexMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QRaceSexMenu_RaceSexMenuStr();

void* InterfaceStrings_QRaceSexMenu()
{
    if ((S67_InterfaceStrings & 1) == 0)
    {
        S67_InterfaceStrings = S67_InterfaceStrings | 1;
        BSFixedString_ctor_char(RaceSexMenuStr, "RaceSexMenu");
        atexit_atonexit(atexit_InterfaceStrings_QRaceSexMenu_RaceSexMenuStr);
    }
    return RaceSexMenuStr;
}
}   // namespace ns_InterfaceStrings_QRaceSexMenu

// @f4 0x14204c150  bsmenu/InterfaceStrings.cpp:93
namespace ns_InterfaceStrings_QRefreshMenu {
extern int S68_InterfaceStrings;
extern unsigned char RefreshMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QRefreshMenu_RefreshMenuStr();

void* InterfaceStrings_QRefreshMenu()
{
    if ((S68_InterfaceStrings & 1) == 0)
    {
        S68_InterfaceStrings = S68_InterfaceStrings | 1;
        BSFixedString_ctor_char(RefreshMenuStr, "RefreshMenu");
        atexit_atonexit(atexit_InterfaceStrings_QRefreshMenu_RefreshMenuStr);
    }
    return RefreshMenuStr;
}
}   // namespace ns_InterfaceStrings_QRefreshMenu

// @f4 0x14204c1b0  bsmenu/InterfaceStrings.cpp:94
namespace ns_InterfaceStrings_QScopeMenu {
extern int S69_InterfaceStrings;
extern unsigned char ScopeMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QScopeMenu_ScopeMenuStr();

void* InterfaceStrings_QScopeMenu()
{
    if ((S69_InterfaceStrings & 1) == 0)
    {
        S69_InterfaceStrings = S69_InterfaceStrings | 1;
        BSFixedString_ctor_char(ScopeMenuStr, "ScopeMenu");
        atexit_atonexit(atexit_InterfaceStrings_QScopeMenu_ScopeMenuStr);
    }
    return ScopeMenuStr;
}
}   // namespace ns_InterfaceStrings_QScopeMenu

// @f4 0x14204c210  bsmenu/InterfaceStrings.cpp:95
namespace ns_InterfaceStrings_QShowJournal {

extern FixedString ShowJournalStr;
extern uint32_t S70_InterfaceStrings;
void atexit_InterfaceStrings_QShowJournal_ShowJournalStr();
int atexit_atonexit(void (*cleanup)());
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);

const FixedString* InterfaceStrings_QShowJournal()
{
    if (!(S70_InterfaceStrings & 1))
    {
        S70_InterfaceStrings |= 1;
        BSFixedString_ctor_char(&ShowJournalStr, "ShowJournal");
        atexit_atonexit(atexit_InterfaceStrings_QShowJournal_ShowJournalStr);
    }
    return &ShowJournalStr;
}
}   // namespace ns_InterfaceStrings_QShowJournal

// @f4 0x14204c270  bsmenu/InterfaceStrings.cpp:96
namespace ns_InterfaceStrings_QSitWaitMenu {
extern int S71_InterfaceStrings;
extern unsigned char SitWaitMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QSitWaitMenu_SitWaitMenuStr();

void* InterfaceStrings_QSitWaitMenu()
{
    if ((S71_InterfaceStrings & 1) == 0)
    {
        S71_InterfaceStrings = S71_InterfaceStrings | 1;
        BSFixedString_ctor_char(SitWaitMenuStr, "SitWaitMenu");
        atexit_atonexit(atexit_InterfaceStrings_QSitWaitMenu_SitWaitMenuStr);
    }
    return SitWaitMenuStr;
}
}   // namespace ns_InterfaceStrings_QSitWaitMenu

// @f4 0x14204c2d0  bsmenu/InterfaceStrings.cpp:97
namespace ns_InterfaceStrings_QSleepWaitMenu {
extern int S72_InterfaceStrings;
extern unsigned char SleepWaitMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QSleepWaitMenu_SleepWaitMenuStr();

void* InterfaceStrings_QSleepWaitMenu()
{
    if ((S72_InterfaceStrings & 1) == 0)
    {
        S72_InterfaceStrings = S72_InterfaceStrings | 1;
        BSFixedString_ctor_char(SleepWaitMenuStr, "SleepWaitMenu");
        atexit_atonexit(atexit_InterfaceStrings_QSleepWaitMenu_SleepWaitMenuStr);
    }
    return SleepWaitMenuStr;
}
}   // namespace ns_InterfaceStrings_QSleepWaitMenu

// @f4 0x14204c330  bsmenu/InterfaceStrings.cpp:98
extern int S73_InterfaceStrings;
extern unsigned char SoundMenuCancelStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QSoundMenuCancel_SoundMenuCancelStr();

void* InterfaceStrings_QSoundMenuCancel()
{
    if ((S73_InterfaceStrings & 1) == 0)
    {
        S73_InterfaceStrings = S73_InterfaceStrings | 1;
        BSFixedString_ctor_char(SoundMenuCancelStr, "SoundMenuCancel");
        atexit_atonexit(atexit_InterfaceStrings_QSoundMenuCancel_SoundMenuCancelStr);
    }
    return SoundMenuCancelStr;
}

// @f4 0x14204c390  bsmenu/InterfaceStrings.cpp:99
namespace ns_InterfaceStrings_QSoundMenuOK {
extern int S74_InterfaceStrings;
extern unsigned char SoundMenuOKStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QSoundMenuOK_SoundMenuOKStr();

void* InterfaceStrings_QSoundMenuOK()
{
    if ((S74_InterfaceStrings & 1) == 0)
    {
        S74_InterfaceStrings = S74_InterfaceStrings | 1;
        BSFixedString_ctor_char(SoundMenuOKStr, "SoundMenuOK");
        atexit_atonexit(atexit_InterfaceStrings_QSoundMenuOK_SoundMenuOKStr);
    }
    return SoundMenuOKStr;
}
}   // namespace ns_InterfaceStrings_QSoundMenuOK

// @f4 0x14204c3f0  bsmenu/InterfaceStrings.cpp:100
namespace ns_InterfaceStrings_QSPECIALMenu {
extern int S75_InterfaceStrings;
extern unsigned char SPECIALMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QSPECIALMenu_SPECIALMenuStr();

void* InterfaceStrings_QSPECIALMenu()
{
    if ((S75_InterfaceStrings & 1) == 0)
    {
        S75_InterfaceStrings = S75_InterfaceStrings | 1;
        BSFixedString_ctor_char(SPECIALMenuStr, "SPECIALMenu");
        atexit_atonexit(atexit_InterfaceStrings_QSPECIALMenu_SPECIALMenuStr);
    }
    return SPECIALMenuStr;
}
}   // namespace ns_InterfaceStrings_QSPECIALMenu

// @f4 0x14204c450  bsmenu/InterfaceStrings.cpp:101
namespace ns_InterfaceStrings_QStatsMenu {
extern int S76_InterfaceStrings;
extern unsigned char StatsMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QStatsMenu_StatsMenuStr();

void* InterfaceStrings_QStatsMenu()
{
    if ((S76_InterfaceStrings & 1) == 0)
    {
        S76_InterfaceStrings = S76_InterfaceStrings | 1;
        BSFixedString_ctor_char(StatsMenuStr, "StatsMenu");
        atexit_atonexit(atexit_InterfaceStrings_QStatsMenu_StatsMenuStr);
    }
    return StatsMenuStr;
}
}   // namespace ns_InterfaceStrings_QStatsMenu

// @f4 0x14204c4b0  bsmenu/InterfaceStrings.cpp:102
namespace ns_InterfaceStrings_QStreamingInstallMenu {
extern int S77_InterfaceStrings;
extern unsigned char StreamingInstallMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QStreamingInstallMenu_StreamingInstallMenuStr();

void* InterfaceStrings_QStreamingInstallMenu()
{
    if ((S77_InterfaceStrings & 1) == 0)
    {
        S77_InterfaceStrings = S77_InterfaceStrings | 1;
        BSFixedString_ctor_char(StreamingInstallMenuStr, "StreamingInstallMenu");
        atexit_atonexit(atexit_InterfaceStrings_QStreamingInstallMenu_StreamingInstallMenuStr);
    }
    return StreamingInstallMenuStr;
}
}   // namespace ns_InterfaceStrings_QStreamingInstallMenu

// @f4 0x14204c510  bsmenu/InterfaceStrings.cpp:103
namespace ns_InterfaceStrings_QTerminalHolotapeMenu {
extern int S78_InterfaceStrings;
extern unsigned char TerminalHolotapeMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QTerminalHolotapeMenu_TerminalHolotapeMenuStr();

void* InterfaceStrings_QTerminalHolotapeMenu()
{
    if ((S78_InterfaceStrings & 1) == 0)
    {
        S78_InterfaceStrings = S78_InterfaceStrings | 1;
        BSFixedString_ctor_char(TerminalHolotapeMenuStr, "TerminalHolotapeMenu");
        atexit_atonexit(atexit_InterfaceStrings_QTerminalHolotapeMenu_TerminalHolotapeMenuStr);
    }
    return TerminalHolotapeMenuStr;
}
}   // namespace ns_InterfaceStrings_QTerminalHolotapeMenu

// @f4 0x14204c570  bsmenu/InterfaceStrings.cpp:104
namespace ns_InterfaceStrings_QTerminalMenu {
extern int S79_InterfaceStrings;
extern unsigned char TerminalMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QTerminalMenu_TerminalMenuStr();

void* InterfaceStrings_QTerminalMenu()
{
    if ((S79_InterfaceStrings & 1) == 0)
    {
        S79_InterfaceStrings = S79_InterfaceStrings | 1;
        BSFixedString_ctor_char(TerminalMenuStr, "TerminalMenu");
        atexit_atonexit(atexit_InterfaceStrings_QTerminalMenu_TerminalMenuStr);
    }
    return TerminalMenuStr;
}
}   // namespace ns_InterfaceStrings_QTerminalMenu

// @f4 0x14204c5d0  bsmenu/InterfaceStrings.cpp:105
namespace ns_InterfaceStrings_QTerminalRenderOverride {
extern int S80_InterfaceStrings;
extern unsigned char TerminalRenderOverrideStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QTerminalRenderOverride_TerminalRenderOverrideStr();

void* InterfaceStrings_QTerminalRenderOverride()
{
    if ((S80_InterfaceStrings & 1) == 0)
    {
        S80_InterfaceStrings = S80_InterfaceStrings | 1;
        BSFixedString_ctor_char(TerminalRenderOverrideStr, "TerminalRenderOverride");
        atexit_atonexit(atexit_InterfaceStrings_QTerminalRenderOverride_TerminalRenderOverrideStr);
    }
    return TerminalRenderOverrideStr;
}
}   // namespace ns_InterfaceStrings_QTerminalRenderOverride

// @f4 0x14204c630  bsmenu/InterfaceStrings.cpp:106
namespace ns_InterfaceStrings_QTextureWidget {
extern int S81_InterfaceStrings;
extern unsigned char TextureWidgetStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QTextureWidget_TextureWidgetStr();

void* InterfaceStrings_QTextureWidget()
{
    if ((S81_InterfaceStrings & 1) == 0)
    {
        S81_InterfaceStrings = S81_InterfaceStrings | 1;
        BSFixedString_ctor_char(TextureWidgetStr, "TextureWidget");
        atexit_atonexit(atexit_InterfaceStrings_QTextureWidget_TextureWidgetStr);
    }
    return TextureWidgetStr;
}
}   // namespace ns_InterfaceStrings_QTextureWidget

// @f4 0x14204c690  bsmenu/InterfaceStrings.cpp:107
namespace ns_InterfaceStrings_QTextWidget {
extern int S82_InterfaceStrings;
extern unsigned char TextWidgetStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QTextWidget_TextWidgetStr();

void* InterfaceStrings_QTextWidget()
{
    if ((S82_InterfaceStrings & 1) == 0)
    {
        S82_InterfaceStrings = S82_InterfaceStrings | 1;
        BSFixedString_ctor_char(TextWidgetStr, "TextWidget");
        atexit_atonexit(atexit_InterfaceStrings_QTextWidget_TextWidgetStr);
    }
    return TextWidgetStr;
}
}   // namespace ns_InterfaceStrings_QTextWidget

// @f4 0x14204c6f0  bsmenu/InterfaceStrings.cpp:108
namespace ns_InterfaceStrings_QTitleSequenceMenu {
extern int S83_InterfaceStrings;
extern unsigned char TitleSequenceMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QTitleSequenceMenu_TitleSequenceMenuStr();

void* InterfaceStrings_QTitleSequenceMenu()
{
    if ((S83_InterfaceStrings & 1) == 0)
    {
        S83_InterfaceStrings = S83_InterfaceStrings | 1;
        BSFixedString_ctor_char(TitleSequenceMenuStr, "TitleSequenceMenu");
        atexit_atonexit(atexit_InterfaceStrings_QTitleSequenceMenu_TitleSequenceMenuStr);
    }
    return TitleSequenceMenuStr;
}
}   // namespace ns_InterfaceStrings_QTitleSequenceMenu

// @f4 0x14204c750  bsmenu/InterfaceStrings.cpp:109
namespace ns_InterfaceStrings_QTopMenu {
extern int S84_InterfaceStrings;
extern unsigned char TopMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QTopMenu_TopMenuStr();

void* InterfaceStrings_QTopMenu()
{
    if ((S84_InterfaceStrings & 1) == 0)
    {
        S84_InterfaceStrings = S84_InterfaceStrings | 1;
        BSFixedString_ctor_char(TopMenuStr, "TopMenu");
        atexit_atonexit(atexit_InterfaceStrings_QTopMenu_TopMenuStr);
    }
    return TopMenuStr;
}
}   // namespace ns_InterfaceStrings_QTopMenu

// @f4 0x14204c7b0  bsmenu/InterfaceStrings.cpp:110
namespace ns_InterfaceStrings_QTutorialMenu {
// Lazily builds the static "TutorialMenu" name string and returns it.
// src: string "TutorialMenu"
extern unsigned int S85_InterfaceStrings;
extern void* TutorialMenuStr;
extern "C" void atexit_InterfaceStrings_QTutorialMenu_TutorialMenuStr();
void BSFixedString_ctor_char(void** str, const char* text);
int atexit_atonexit(void (*fn)());

void** InterfaceStrings_QTutorialMenu()
{
    if (!(S85_InterfaceStrings & 1)) {
        S85_InterfaceStrings |= 1;
        BSFixedString_ctor_char(&TutorialMenuStr, "TutorialMenu");
        atexit_atonexit(atexit_InterfaceStrings_QTutorialMenu_TutorialMenuStr);
    }
    return &TutorialMenuStr;
}
}   // namespace ns_InterfaceStrings_QTutorialMenu

// @f4 0x14204c810  bsmenu/InterfaceStrings.cpp:111
namespace ns_InterfaceStrings_QTweenMenu {
extern int S86_InterfaceStrings;
extern unsigned char TweenMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QTweenMenu_TweenMenuStr();

void* InterfaceStrings_QTweenMenu()
{
    if ((S86_InterfaceStrings & 1) == 0)
    {
        S86_InterfaceStrings = S86_InterfaceStrings | 1;
        BSFixedString_ctor_char(TweenMenuStr, "TweenMenu");
        atexit_atonexit(atexit_InterfaceStrings_QTweenMenu_TweenMenuStr);
    }
    return TweenMenuStr;
}
}   // namespace ns_InterfaceStrings_QTweenMenu

// @f4 0x14204c870  bsmenu/InterfaceStrings.cpp:112
namespace ns_InterfaceStrings_QVATSMenu {
extern int S87_InterfaceStrings;
extern unsigned char VATSMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QVATSMenu_VATSMenuStr();

void* InterfaceStrings_QVATSMenu()
{
    if ((S87_InterfaceStrings & 1) == 0)
    {
        S87_InterfaceStrings = S87_InterfaceStrings | 1;
        BSFixedString_ctor_char(VATSMenuStr, "VATSMenu");
        atexit_atonexit(atexit_InterfaceStrings_QVATSMenu_VATSMenuStr);
    }
    return VATSMenuStr;
}
}   // namespace ns_InterfaceStrings_QVATSMenu

// @f4 0x14204c8d0  bsmenu/InterfaceStrings.cpp:113
namespace ns_InterfaceStrings_QVertibirdMenu {
extern int S88_InterfaceStrings;
extern unsigned char VertibirdMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QVertibirdMenu_VertibirdMenuStr();

void* InterfaceStrings_QVertibirdMenu()
{
    if ((S88_InterfaceStrings & 1) == 0)
    {
        S88_InterfaceStrings = S88_InterfaceStrings | 1;
        BSFixedString_ctor_char(VertibirdMenuStr, "VertibirdMenu");
        atexit_atonexit(atexit_InterfaceStrings_QVertibirdMenu_VertibirdMenuStr);
    }
    return VertibirdMenuStr;
}
}   // namespace ns_InterfaceStrings_QVertibirdMenu

// @f4 0x14204c930  bsmenu/InterfaceStrings.cpp:114
namespace ns_InterfaceStrings_QVignetteMenu {
extern int S89_InterfaceStrings;
extern unsigned char VignetteMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QVignetteMenu_VignetteMenuStr();

void* InterfaceStrings_QVignetteMenu()
{
    if ((S89_InterfaceStrings & 1) == 0)
    {
        S89_InterfaceStrings = S89_InterfaceStrings | 1;
        BSFixedString_ctor_char(VignetteMenuStr, "VignetteMenu");
        atexit_atonexit(atexit_InterfaceStrings_QVignetteMenu_VignetteMenuStr);
    }
    return VignetteMenuStr;
}
}   // namespace ns_InterfaceStrings_QVignetteMenu

// @f4 0x14204c990  bsmenu/InterfaceStrings.cpp:115
namespace ns_InterfaceStrings_QVoiceHolotape {

extern FixedString VoiceHolotapeStr;
extern uint32_t S90_InterfaceStrings;

void BSFixedString_ctor_char(FixedString* destination, const char* text);
void atexit_InterfaceStrings_QVoiceHolotape_VoiceHolotapeStr();
int atexit_atonexit(void (*cleanup)());
FixedString* InterfaceStrings_QVoiceHolotape()
{
    if (!(S90_InterfaceStrings & 1u))
    {
        S90_InterfaceStrings |= 1u;
        BSFixedString_ctor_char(&VoiceHolotapeStr, "VoiceHolotape");
        atexit_atonexit(atexit_InterfaceStrings_QVoiceHolotape_VoiceHolotapeStr);
    }
    return &VoiceHolotapeStr;
}
}   // namespace ns_InterfaceStrings_QVoiceHolotape

// @f4 0x14204c9f0  bsmenu/InterfaceStrings.cpp:116
namespace ns_InterfaceStrings_QWorkshop_CaravanMenu {
extern int S91_InterfaceStrings;
extern unsigned char Workshop_CaravanMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QWorkshop_CaravanMenu_Workshop_CaravanMenuStr();

void* InterfaceStrings_QWorkshop_CaravanMenu()
{
    if ((S91_InterfaceStrings & 1) == 0)
    {
        S91_InterfaceStrings = S91_InterfaceStrings | 1;
        BSFixedString_ctor_char(Workshop_CaravanMenuStr, "Workshop_CaravanMenu");
        atexit_atonexit(atexit_InterfaceStrings_QWorkshop_CaravanMenu_Workshop_CaravanMenuStr);
    }
    return Workshop_CaravanMenuStr;
}
}   // namespace ns_InterfaceStrings_QWorkshop_CaravanMenu

// @f4 0x14204ca50  bsmenu/InterfaceStrings.cpp:117
namespace ns_InterfaceStrings_QWorkshopMenu {
extern int S92_InterfaceStrings;
extern unsigned char WorkshopMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QWorkshopMenu_WorkshopMenuStr();

void* InterfaceStrings_QWorkshopMenu()
{
    if ((S92_InterfaceStrings & 1) == 0)
    {
        S92_InterfaceStrings = S92_InterfaceStrings | 1;
        BSFixedString_ctor_char(WorkshopMenuStr, "WorkshopMenu");
        atexit_atonexit(atexit_InterfaceStrings_QWorkshopMenu_WorkshopMenuStr);
    }
    return WorkshopMenuStr;
}
}   // namespace ns_InterfaceStrings_QWorkshopMenu

// @f4 0x14204cab0  bsmenu/InterfaceStrings.cpp:118
namespace ns_InterfaceStrings_QBackgroundScreenModel {
extern int S93_InterfaceStrings;
extern unsigned char BackgroundScreenModelStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_InterfaceStrings_QBackgroundScreenModel_BackgroundScreenModelStr();

void* InterfaceStrings_QBackgroundScreenModel()
{
    if ((S93_InterfaceStrings & 1) == 0)
    {
        S93_InterfaceStrings = S93_InterfaceStrings | 1;
        BSFixedString_ctor_char(BackgroundScreenModelStr, "BackgroundScreenModel");
        atexit_atonexit(atexit_InterfaceStrings_QBackgroundScreenModel_BackgroundScreenModelStr);
    }
    return BackgroundScreenModelStr;
}
}   // namespace ns_InterfaceStrings_QBackgroundScreenModel

// @f4 0x142c00ad0
namespace ns_atexit_InterfaceStrings_QBSOverlayMenu_BSOverlayMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSOverlayMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QBSOverlayMenu_BSOverlayMenuStr() { BSFixedString_dtor(&BSOverlayMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QBSOverlayMenu_BSOverlayMenuStr

// @f4 0x142c00ae0
namespace ns_atexit_InterfaceStrings_QBackgroundScreenModel_BackgroundScreenModelStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BackgroundScreenModelStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QBackgroundScreenModel_BackgroundScreenModelStr() { BSFixedString_dtor(&BackgroundScreenModelStr); }
}   // namespace ns_atexit_InterfaceStrings_QBackgroundScreenModel_BackgroundScreenModelStr

// @f4 0x142c00af0
namespace ns_atexit_InterfaceStrings_QBarterMenu_BarterMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BarterMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QBarterMenu_BarterMenuStr() { BSFixedString_dtor(&BarterMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QBarterMenu_BarterMenuStr

// @f4 0x142c00b00
namespace ns_atexit_InterfaceStrings_QBookMenu_BookMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BookMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QBookMenu_BookMenuStr() { BSFixedString_dtor(&BookMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QBookMenu_BookMenuStr

// @f4 0x142c00b10
namespace ns_atexit_InterfaceStrings_QButtonBarMenu_ButtonBarMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ButtonBarMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QButtonBarMenu_ButtonBarMenuStr() { BSFixedString_dtor(&ButtonBarMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QButtonBarMenu_ButtonBarMenuStr

// @f4 0x142c00b20
namespace ns_atexit_InterfaceStrings_QButtonBarWidget_ButtonBarWidgetStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ButtonBarWidgetStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QButtonBarWidget_ButtonBarWidgetStr() { BSFixedString_dtor(&ButtonBarWidgetStr); }
}   // namespace ns_atexit_InterfaceStrings_QButtonBarWidget_ButtonBarWidgetStr

// @f4 0x142c00b30
namespace ns_atexit_InterfaceStrings_QCloseMenu_CloseMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CloseMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QCloseMenu_CloseMenuStr() { BSFixedString_dtor(&CloseMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QCloseMenu_CloseMenuStr

// @f4 0x142c00b40
namespace ns_atexit_InterfaceStrings_QClosingAllMenus_ClosingAllMenusStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ClosingAllMenusStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QClosingAllMenus_ClosingAllMenusStr() { BSFixedString_dtor(&ClosingAllMenusStr); }
}   // namespace ns_atexit_InterfaceStrings_QClosingAllMenus_ClosingAllMenusStr

// @f4 0x142c00b50
namespace ns_atexit_InterfaceStrings_QConsoleNativeUIMenu_ConsoleNativeUIMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConsoleNativeUIMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QConsoleNativeUIMenu_ConsoleNativeUIMenuStr() { BSFixedString_dtor(&ConsoleNativeUIMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QConsoleNativeUIMenu_ConsoleNativeUIMenuStr

// @f4 0x142c00b60
namespace ns_atexit_InterfaceStrings_QConsole_ConsoleStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConsoleStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QConsole_ConsoleStr() { BSFixedString_dtor(&ConsoleStr); }
}   // namespace ns_atexit_InterfaceStrings_QConsole_ConsoleStr

// @f4 0x142c00b70
namespace ns_atexit_InterfaceStrings_QContainerMenu_ContainerMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ContainerMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QContainerMenu_ContainerMenuStr() { BSFixedString_dtor(&ContainerMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QContainerMenu_ContainerMenuStr

// @f4 0x142c00b80
namespace ns_atexit_InterfaceStrings_QCookingMenu_CookingMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CookingMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QCookingMenu_CookingMenuStr() { BSFixedString_dtor(&CookingMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QCookingMenu_CookingMenuStr

// @f4 0x142c00b90
namespace ns_atexit_InterfaceStrings_QCraftingMenu_CraftingMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CraftingMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QCraftingMenu_CraftingMenuStr() { BSFixedString_dtor(&CraftingMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QCraftingMenu_CraftingMenuStr

// @f4 0x142c00ba0
namespace ns_atexit_InterfaceStrings_QCreationClubMenu_CreationClubMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CreationClubMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QCreationClubMenu_CreationClubMenuStr() { BSFixedString_dtor(&CreationClubMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QCreationClubMenu_CreationClubMenuStr

// @f4 0x142c00bb0
namespace ns_atexit_InterfaceStrings_QCreditsMenu_CreditsMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CreditsMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QCreditsMenu_CreditsMenuStr() { BSFixedString_dtor(&CreditsMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QCreditsMenu_CreditsMenuStr

// @f4 0x142c00bc0
namespace ns_atexit_InterfaceStrings_QCursorMenu_CursorMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CursorMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QCursorMenu_CursorMenuStr() { BSFixedString_dtor(&CursorMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QCursorMenu_CursorMenuStr

// @f4 0x142c00bd0
namespace ns_atexit_InterfaceStrings_QDebugTextMenu_DebugTextMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DebugTextMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QDebugTextMenu_DebugTextMenuStr() { BSFixedString_dtor(&DebugTextMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QDebugTextMenu_DebugTextMenuStr

// @f4 0x142c00be0
namespace ns_atexit_InterfaceStrings_QDialogueHideButtons_DialogueHideButtonsStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueHideButtonsStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QDialogueHideButtons_DialogueHideButtonsStr() { BSFixedString_dtor(&DialogueHideButtonsStr); }
}   // namespace ns_atexit_InterfaceStrings_QDialogueHideButtons_DialogueHideButtonsStr

// @f4 0x142c00bf0
namespace ns_atexit_InterfaceStrings_QDialogueInDialogueCamera_DialogueInDialogueCameraStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueInDialogueCameraStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QDialogueInDialogueCamera_DialogueInDialogueCameraStr() { BSFixedString_dtor(&DialogueInDialogueCameraStr); }
}   // namespace ns_atexit_InterfaceStrings_QDialogueInDialogueCamera_DialogueInDialogueCameraStr

// @f4 0x142c00c00
namespace ns_atexit_InterfaceStrings_QDialogueLookingAtSpeaker_DialogueLookingAtSpeakerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueLookingAtSpeakerStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QDialogueLookingAtSpeaker_DialogueLookingAtSpeakerStr() { BSFixedString_dtor(&DialogueLookingAtSpeakerStr); }
}   // namespace ns_atexit_InterfaceStrings_QDialogueLookingAtSpeaker_DialogueLookingAtSpeakerStr

// @f4 0x142c00c10
namespace ns_atexit_InterfaceStrings_QDialogueMenu_DialogueMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QDialogueMenu_DialogueMenuStr() { BSFixedString_dtor(&DialogueMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QDialogueMenu_DialogueMenuStr

// @f4 0x142c00c20
namespace ns_atexit_InterfaceStrings_QDialogueSetButtonText_DialogueSetButtonTextStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueSetButtonTextStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QDialogueSetButtonText_DialogueSetButtonTextStr() { BSFixedString_dtor(&DialogueSetButtonTextStr); }
}   // namespace ns_atexit_InterfaceStrings_QDialogueSetButtonText_DialogueSetButtonTextStr

// @f4 0x142c00c30
namespace ns_atexit_InterfaceStrings_QDialogueShowButtons_DialogueShowButtonsStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueShowButtonsStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QDialogueShowButtons_DialogueShowButtonsStr() { BSFixedString_dtor(&DialogueShowButtonsStr); }
}   // namespace ns_atexit_InterfaceStrings_QDialogueShowButtons_DialogueShowButtonsStr

// @f4 0x142c00c40
namespace ns_atexit_InterfaceStrings_QDialogueShowSpeechChallenge_DialogueShowSpeechChallengeStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DialogueShowSpeechChallengeStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QDialogueShowSpeechChallenge_DialogueShowSpeechChallengeStr() { BSFixedString_dtor(&DialogueShowSpeechChallengeStr); }
}   // namespace ns_atexit_InterfaceStrings_QDialogueShowSpeechChallenge_DialogueShowSpeechChallengeStr

// @f4 0x142c00c50
namespace ns_atexit_InterfaceStrings_QExamineConfirmMenu_ExamineConfirmMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ExamineConfirmMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QExamineConfirmMenu_ExamineConfirmMenuStr() { BSFixedString_dtor(&ExamineConfirmMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QExamineConfirmMenu_ExamineConfirmMenuStr

// @f4 0x142c00c60
namespace ns_atexit_InterfaceStrings_QExamineMenuItem3D_ExamineMenuItem3DStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ExamineMenuItem3DStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QExamineMenuItem3D_ExamineMenuItem3DStr() { BSFixedString_dtor(&ExamineMenuItem3DStr); }
}   // namespace ns_atexit_InterfaceStrings_QExamineMenuItem3D_ExamineMenuItem3DStr

// @f4 0x142c00c70
namespace ns_atexit_InterfaceStrings_QExamineMenu_ExamineMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ExamineMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QExamineMenu_ExamineMenuStr() { BSFixedString_dtor(&ExamineMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QExamineMenu_ExamineMenuStr

// @f4 0x142c00c80
namespace ns_atexit_InterfaceStrings_QFaderMenu_FaderMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FaderMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QFaderMenu_FaderMenuStr() { BSFixedString_dtor(&FaderMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QFaderMenu_FaderMenuStr

// @f4 0x142c00c90
namespace ns_atexit_InterfaceStrings_QFavoritesMenu_FavoritesMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FavoritesMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QFavoritesMenu_FavoritesMenuStr() { BSFixedString_dtor(&FavoritesMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QFavoritesMenu_FavoritesMenuStr

// @f4 0x142c00ca0
namespace ns_atexit_InterfaceStrings_QFlatScreenModel_FlatScreenModelStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlatScreenModelStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QFlatScreenModel_FlatScreenModelStr() { BSFixedString_dtor(&FlatScreenModelStr); }
}   // namespace ns_atexit_InterfaceStrings_QFlatScreenModel_FlatScreenModelStr

// @f4 0x142c00cb0
namespace ns_atexit_InterfaceStrings_QFloatingQuestMarkers_FloatingQuestMarkersStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FloatingQuestMarkersStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QFloatingQuestMarkers_FloatingQuestMarkersStr() { BSFixedString_dtor(&FloatingQuestMarkersStr); }
}   // namespace ns_atexit_InterfaceStrings_QFloatingQuestMarkers_FloatingQuestMarkersStr

// @f4 0x142c00cc0
namespace ns_atexit_InterfaceStrings_QGenericMenu_GenericMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GenericMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QGenericMenu_GenericMenuStr() { BSFixedString_dtor(&GenericMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QGenericMenu_GenericMenuStr

// @f4 0x142c00cd0
namespace ns_atexit_InterfaceStrings_QGraphWidget_GraphWidgetStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GraphWidgetStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QGraphWidget_GraphWidgetStr() { BSFixedString_dtor(&GraphWidgetStr); }
}   // namespace ns_atexit_InterfaceStrings_QGraphWidget_GraphWidgetStr

// @f4 0x142c00ce0
namespace ns_atexit_InterfaceStrings_QHUDCamData_HUDCamDataStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDCamDataStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QHUDCamData_HUDCamDataStr() { BSFixedString_dtor(&HUDCamDataStr); }
}   // namespace ns_atexit_InterfaceStrings_QHUDCamData_HUDCamDataStr

// @f4 0x142c00cf0
namespace ns_atexit_InterfaceStrings_QHUDMenu_HUDMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QHUDMenu_HUDMenuStr() { BSFixedString_dtor(&HUDMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QHUDMenu_HUDMenuStr

// @f4 0x142c00d00
namespace ns_atexit_InterfaceStrings_QHUDScreenModel_HUDScreenModelStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDScreenModelStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QHUDScreenModel_HUDScreenModelStr() { BSFixedString_dtor(&HUDScreenModelStr); }
}   // namespace ns_atexit_InterfaceStrings_QHUDScreenModel_HUDScreenModelStr

// @f4 0x142c00d10
namespace ns_atexit_InterfaceStrings_QInventoryMenu_InventoryMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InventoryMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QInventoryMenu_InventoryMenuStr() { BSFixedString_dtor(&InventoryMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QInventoryMenu_InventoryMenuStr

// @f4 0x142c00d20
namespace ns_atexit_InterfaceStrings_QJournalSetttingsSaved_JournalSetttingsSavedStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JournalSetttingsSavedStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QJournalSetttingsSaved_JournalSetttingsSavedStr() { BSFixedString_dtor(&JournalSetttingsSavedStr); }
}   // namespace ns_atexit_InterfaceStrings_QJournalSetttingsSaved_JournalSetttingsSavedStr

// @f4 0x142c00d30
namespace ns_atexit_InterfaceStrings_QKinectMenu_KinectMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KinectMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QKinectMenu_KinectMenuStr() { BSFixedString_dtor(&KinectMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QKinectMenu_KinectMenuStr

// @f4 0x142c00d40
namespace ns_atexit_InterfaceStrings_QLevelUpMenu_LevelUpMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LevelUpMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QLevelUpMenu_LevelUpMenuStr() { BSFixedString_dtor(&LevelUpMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QLevelUpMenu_LevelUpMenuStr

// @f4 0x142c00d50
namespace ns_atexit_InterfaceStrings_QLoadingMenuFadeIn_LoadingMenuFadeInStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadingMenuFadeInStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QLoadingMenuFadeIn_LoadingMenuFadeInStr() { BSFixedString_dtor(&LoadingMenuFadeInStr); }
}   // namespace ns_atexit_InterfaceStrings_QLoadingMenuFadeIn_LoadingMenuFadeInStr

// @f4 0x142c00d60
namespace ns_atexit_InterfaceStrings_QLoadingMenuNewLocation_LoadingMenuNewLocationStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadingMenuNewLocationStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QLoadingMenuNewLocation_LoadingMenuNewLocationStr() { BSFixedString_dtor(&LoadingMenuNewLocationStr); }
}   // namespace ns_atexit_InterfaceStrings_QLoadingMenuNewLocation_LoadingMenuNewLocationStr

// @f4 0x142c00d70
namespace ns_atexit_InterfaceStrings_QLoadingMenu_LoadingMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadingMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QLoadingMenu_LoadingMenuStr() { BSFixedString_dtor(&LoadingMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QLoadingMenu_LoadingMenuStr

// @f4 0x142c00d80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LockpickingMenu3DStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QLockpickingMenu3D_LockpickingMenu3DStr() { BSFixedString_dtor(&LockpickingMenu3DStr); }

// @f4 0x142c00d90
namespace ns_atexit_InterfaceStrings_QLockpickingMenu_LockpickingMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LockpickingMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QLockpickingMenu_LockpickingMenuStr() { BSFixedString_dtor(&LockpickingMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QLockpickingMenu_LockpickingMenuStr

// @f4 0x142c00da0
namespace ns_atexit_InterfaceStrings_QLooksMenu_LooksMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LooksMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QLooksMenu_LooksMenuStr() { BSFixedString_dtor(&LooksMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QLooksMenu_LooksMenuStr

// @f4 0x142c00db0
namespace ns_atexit_InterfaceStrings_QMagicMenu_MagicMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QMagicMenu_MagicMenuStr() { BSFixedString_dtor(&MagicMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QMagicMenu_MagicMenuStr

// @f4 0x142c00dc0
namespace ns_atexit_InterfaceStrings_QMainMenu_MainMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QMainMenu_MainMenuStr() { BSFixedString_dtor(&MainMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QMainMenu_MainMenuStr

// @f4 0x142c00dd0
namespace ns_atexit_InterfaceStrings_QMapMenu_MapMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MapMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QMapMenu_MapMenuStr() { BSFixedString_dtor(&MapMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QMapMenu_MapMenuStr

// @f4 0x142c00de0
namespace ns_atexit_InterfaceStrings_QMenuTextureDegradeEvent_MenuTextureDegradeEventStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MenuTextureDegradeEventStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QMenuTextureDegradeEvent_MenuTextureDegradeEventStr() { BSFixedString_dtor(&MenuTextureDegradeEventStr); }
}   // namespace ns_atexit_InterfaceStrings_QMenuTextureDegradeEvent_MenuTextureDegradeEventStr

// @f4 0x142c00df0
namespace ns_atexit_InterfaceStrings_QMessageBoxMenu_MessageBoxMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MessageBoxMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QMessageBoxMenu_MessageBoxMenuStr() { BSFixedString_dtor(&MessageBoxMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QMessageBoxMenu_MessageBoxMenuStr

// @f4 0x142c00e00
namespace ns_atexit_InterfaceStrings_QMultiActivateMenu_MultiActivateMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MultiActivateMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QMultiActivateMenu_MultiActivateMenuStr() { BSFixedString_dtor(&MultiActivateMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QMultiActivateMenu_MultiActivateMenuStr

// @f4 0x142c00e10
namespace ns_atexit_InterfaceStrings_QNoMenu_NoMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QNoMenu_NoMenuStr() { BSFixedString_dtor(&NoMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QNoMenu_NoMenuStr

// @f4 0x142c00e20
namespace ns_atexit_InterfaceStrings_QOnPipboyOpening_OnPipboyOpeningStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnPipboyOpeningStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QOnPipboyOpening_OnPipboyOpeningStr() { BSFixedString_dtor(&OnPipboyOpeningStr); }
}   // namespace ns_atexit_InterfaceStrings_QOnPipboyOpening_OnPipboyOpeningStr

// @f4 0x142c00e30
namespace ns_atexit_InterfaceStrings_QPauseMenuBackOutFromLoadGame_PauseMenuBackOutFromLoadGameStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PauseMenuBackOutFromLoadGameStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QPauseMenuBackOutFromLoadGame_PauseMenuBackOutFromLoadGameStr() { BSFixedString_dtor(&PauseMenuBackOutFromLoadGameStr); }
}   // namespace ns_atexit_InterfaceStrings_QPauseMenuBackOutFromLoadGame_PauseMenuBackOutFromLoadGameStr

// @f4 0x142c00e40
namespace ns_atexit_InterfaceStrings_QPauseMenu_PauseMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PauseMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QPauseMenu_PauseMenuStr() { BSFixedString_dtor(&PauseMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QPauseMenu_PauseMenuStr

// @f4 0x142c00e50
namespace ns_atexit_InterfaceStrings_QPipboyHolotapeMenu_PipboyHolotapeMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyHolotapeMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QPipboyHolotapeMenu_PipboyHolotapeMenuStr() { BSFixedString_dtor(&PipboyHolotapeMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QPipboyHolotapeMenu_PipboyHolotapeMenuStr

// @f4 0x142c00e60
namespace ns_atexit_InterfaceStrings_QPipboyMenu_PipboyMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QPipboyMenu_PipboyMenuStr() { BSFixedString_dtor(&PipboyMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QPipboyMenu_PipboyMenuStr

// @f4 0x142c00e70
namespace ns_atexit_InterfaceStrings_QPipboyOpeningSequenceMenu_PipboyOpeningSequenceMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyOpeningSequenceMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QPipboyOpeningSequenceMenu_PipboyOpeningSequenceMenuStr() { BSFixedString_dtor(&PipboyOpeningSequenceMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QPipboyOpeningSequenceMenu_PipboyOpeningSequenceMenuStr

// @f4 0x142c00e80
namespace ns_atexit_InterfaceStrings_QPlayBinkMenu_PlayBinkMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayBinkMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QPlayBinkMenu_PlayBinkMenuStr() { BSFixedString_dtor(&PlayBinkMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QPlayBinkMenu_PlayBinkMenuStr

// @f4 0x142c00e90
namespace ns_atexit_InterfaceStrings_QPowerArmorHUDMenu_PowerArmorHUDMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorHUDMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QPowerArmorHUDMenu_PowerArmorHUDMenuStr() { BSFixedString_dtor(&PowerArmorHUDMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QPowerArmorHUDMenu_PowerArmorHUDMenuStr

// @f4 0x142c00ea0
namespace ns_atexit_InterfaceStrings_QPowerArmorModMenu_PowerArmorModMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorModMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QPowerArmorModMenu_PowerArmorModMenuStr() { BSFixedString_dtor(&PowerArmorModMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QPowerArmorModMenu_PowerArmorModMenuStr

// @f4 0x142c00eb0
namespace ns_atexit_InterfaceStrings_QPreviousMod_PreviousModStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PreviousModStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QPreviousMod_PreviousModStr() { BSFixedString_dtor(&PreviousModStr); }
}   // namespace ns_atexit_InterfaceStrings_QPreviousMod_PreviousModStr

// @f4 0x142c00ec0
namespace ns_atexit_InterfaceStrings_QPreviousSelect_PreviousSelectStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PreviousSelectStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QPreviousSelect_PreviousSelectStr() { BSFixedString_dtor(&PreviousSelectStr); }
}   // namespace ns_atexit_InterfaceStrings_QPreviousSelect_PreviousSelectStr

// @f4 0x142c00ed0
namespace ns_atexit_InterfaceStrings_QPromptMenu_PromptMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PromptMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QPromptMenu_PromptMenuStr() { BSFixedString_dtor(&PromptMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QPromptMenu_PromptMenuStr

// @f4 0x142c00ee0
namespace ns_atexit_InterfaceStrings_QQuantityData_QuantityDataStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuantityDataStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QQuantityData_QuantityDataStr() { BSFixedString_dtor(&QuantityDataStr); }
}   // namespace ns_atexit_InterfaceStrings_QQuantityData_QuantityDataStr

// @f4 0x142c00ef0
namespace ns_atexit_InterfaceStrings_QQuantityMenu_QuantityMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuantityMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QQuantityMenu_QuantityMenuStr() { BSFixedString_dtor(&QuantityMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QQuantityMenu_QuantityMenuStr

// @f4 0x142c00f00
namespace ns_atexit_InterfaceStrings_QRaceSexMenu_RaceSexMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RaceSexMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QRaceSexMenu_RaceSexMenuStr() { BSFixedString_dtor(&RaceSexMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QRaceSexMenu_RaceSexMenuStr

// @f4 0x142c00f10
namespace ns_atexit_InterfaceStrings_QRefreshMenu_RefreshMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RefreshMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QRefreshMenu_RefreshMenuStr() { BSFixedString_dtor(&RefreshMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QRefreshMenu_RefreshMenuStr

// @f4 0x142c00f20
namespace ns_atexit_InterfaceStrings_QSPECIALMenu_SPECIALMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SPECIALMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QSPECIALMenu_SPECIALMenuStr() { BSFixedString_dtor(&SPECIALMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QSPECIALMenu_SPECIALMenuStr

// @f4 0x142c00f30
namespace ns_atexit_InterfaceStrings_QScopeMenu_ScopeMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ScopeMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QScopeMenu_ScopeMenuStr() { BSFixedString_dtor(&ScopeMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QScopeMenu_ScopeMenuStr

// @f4 0x142c00f40
namespace ns_atexit_InterfaceStrings_QShowJournal_ShowJournalStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ShowJournalStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QShowJournal_ShowJournalStr() { BSFixedString_dtor(&ShowJournalStr); }
}   // namespace ns_atexit_InterfaceStrings_QShowJournal_ShowJournalStr

// @f4 0x142c00f50
namespace ns_atexit_InterfaceStrings_QSitWaitMenu_SitWaitMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SitWaitMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QSitWaitMenu_SitWaitMenuStr() { BSFixedString_dtor(&SitWaitMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QSitWaitMenu_SitWaitMenuStr

// @f4 0x142c00f60
namespace ns_atexit_InterfaceStrings_QSleepWaitMenu_SleepWaitMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SleepWaitMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QSleepWaitMenu_SleepWaitMenuStr() { BSFixedString_dtor(&SleepWaitMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QSleepWaitMenu_SleepWaitMenuStr

// @f4 0x142c00f70
namespace ns_atexit_InterfaceStrings_QSoundMenuCancel_SoundMenuCancelStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SoundMenuCancelStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QSoundMenuCancel_SoundMenuCancelStr() { BSFixedString_dtor(&SoundMenuCancelStr); }
}   // namespace ns_atexit_InterfaceStrings_QSoundMenuCancel_SoundMenuCancelStr

// @f4 0x142c00f80
namespace ns_atexit_InterfaceStrings_QSoundMenuOK_SoundMenuOKStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SoundMenuOKStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QSoundMenuOK_SoundMenuOKStr() { BSFixedString_dtor(&SoundMenuOKStr); }
}   // namespace ns_atexit_InterfaceStrings_QSoundMenuOK_SoundMenuOKStr

// @f4 0x142c00f90
namespace ns_atexit_InterfaceStrings_QStatsMenu_StatsMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StatsMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QStatsMenu_StatsMenuStr() { BSFixedString_dtor(&StatsMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QStatsMenu_StatsMenuStr

// @f4 0x142c00fa0
namespace ns_atexit_InterfaceStrings_QStreamingInstallMenu_StreamingInstallMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StreamingInstallMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QStreamingInstallMenu_StreamingInstallMenuStr() { BSFixedString_dtor(&StreamingInstallMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QStreamingInstallMenu_StreamingInstallMenuStr

// @f4 0x142c00fb0
namespace ns_atexit_InterfaceStrings_QTerminalHolotapeMenu_TerminalHolotapeMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalHolotapeMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QTerminalHolotapeMenu_TerminalHolotapeMenuStr() { BSFixedString_dtor(&TerminalHolotapeMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QTerminalHolotapeMenu_TerminalHolotapeMenuStr

// @f4 0x142c00fc0
namespace ns_atexit_InterfaceStrings_QTerminalMenu_TerminalMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QTerminalMenu_TerminalMenuStr() { BSFixedString_dtor(&TerminalMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QTerminalMenu_TerminalMenuStr

// @f4 0x142c00fd0
namespace ns_atexit_InterfaceStrings_QTerminalRenderOverride_TerminalRenderOverrideStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalRenderOverrideStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QTerminalRenderOverride_TerminalRenderOverrideStr() { BSFixedString_dtor(&TerminalRenderOverrideStr); }
}   // namespace ns_atexit_InterfaceStrings_QTerminalRenderOverride_TerminalRenderOverrideStr

// @f4 0x142c00fe0
namespace ns_atexit_InterfaceStrings_QTextWidget_TextWidgetStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TextWidgetStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QTextWidget_TextWidgetStr() { BSFixedString_dtor(&TextWidgetStr); }
}   // namespace ns_atexit_InterfaceStrings_QTextWidget_TextWidgetStr

// @f4 0x142c00ff0
namespace ns_atexit_InterfaceStrings_QTextureWidget_TextureWidgetStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TextureWidgetStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QTextureWidget_TextureWidgetStr() { BSFixedString_dtor(&TextureWidgetStr); }
}   // namespace ns_atexit_InterfaceStrings_QTextureWidget_TextureWidgetStr

// @f4 0x142c01000
namespace ns_atexit_InterfaceStrings_QTitleSequenceMenu_TitleSequenceMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TitleSequenceMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QTitleSequenceMenu_TitleSequenceMenuStr() { BSFixedString_dtor(&TitleSequenceMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QTitleSequenceMenu_TitleSequenceMenuStr

// @f4 0x142c01010
namespace ns_atexit_InterfaceStrings_QTopMenu_TopMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TopMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QTopMenu_TopMenuStr() { BSFixedString_dtor(&TopMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QTopMenu_TopMenuStr

// @f4 0x142c01020
namespace ns_atexit_InterfaceStrings_QTutorialMenu_TutorialMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TutorialMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QTutorialMenu_TutorialMenuStr() { BSFixedString_dtor(&TutorialMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QTutorialMenu_TutorialMenuStr

// @f4 0x142c01030
namespace ns_atexit_InterfaceStrings_QTweenMenu_TweenMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TweenMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QTweenMenu_TweenMenuStr() { BSFixedString_dtor(&TweenMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QTweenMenu_TweenMenuStr

// @f4 0x142c01040
namespace ns_atexit_InterfaceStrings_QVATSMenu_VATSMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QVATSMenu_VATSMenuStr() { BSFixedString_dtor(&VATSMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QVATSMenu_VATSMenuStr

// @f4 0x142c01050
namespace ns_atexit_InterfaceStrings_QVertibirdMenu_VertibirdMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VertibirdMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QVertibirdMenu_VertibirdMenuStr() { BSFixedString_dtor(&VertibirdMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QVertibirdMenu_VertibirdMenuStr

// @f4 0x142c01060
namespace ns_atexit_InterfaceStrings_QVignetteMenu_VignetteMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VignetteMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QVignetteMenu_VignetteMenuStr() { BSFixedString_dtor(&VignetteMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QVignetteMenu_VignetteMenuStr

// @f4 0x142c01070
namespace ns_atexit_InterfaceStrings_QVoiceHolotape_VoiceHolotapeStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VoiceHolotapeStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QVoiceHolotape_VoiceHolotapeStr() { BSFixedString_dtor(&VoiceHolotapeStr); }
}   // namespace ns_atexit_InterfaceStrings_QVoiceHolotape_VoiceHolotapeStr

// @f4 0x142c01080
namespace ns_atexit_InterfaceStrings_QWorkshopMenu_WorkshopMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QWorkshopMenu_WorkshopMenuStr() { BSFixedString_dtor(&WorkshopMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QWorkshopMenu_WorkshopMenuStr

// @f4 0x142c01090
namespace ns_atexit_InterfaceStrings_QWorkshop_CaravanMenu_Workshop_CaravanMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_CaravanMenuStr;
void BSFixedString_dtor(void *object);

void atexit_InterfaceStrings_QWorkshop_CaravanMenu_Workshop_CaravanMenuStr() { BSFixedString_dtor(&Workshop_CaravanMenuStr); }
}   // namespace ns_atexit_InterfaceStrings_QWorkshop_CaravanMenu_Workshop_CaravanMenuStr
