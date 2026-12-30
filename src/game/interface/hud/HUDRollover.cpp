// Functions of game/interface/hud/HUDRollover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OptionalEventValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "shared/BSGFxDisplayObject.h"
#include "BSTEventSource.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/BSFixedStringCS.h"
#include "types/ShowRolloverParameters.h"
#include "types/ApplyColorUpdateEvent.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140ab19d0  game/interface/hud/HUDRollover.cpp:101
namespace ns_HUDRollover_ShowRollover {
struct ShowRolloverParameters;
struct HUDRollover;

struct ShowRolloverParameters
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    unsigned char m10;
    uint8_t pad11[0x7];
    unsigned char ActivateButtonEnabled;
    unsigned char SecondaryButtonEnabled;
    unsigned char Holotape;
    unsigned char Legendary;
    unsigned char TaggedForSearch;
};

struct HUDRollover
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0xef];
    unsigned char mf8;
    uint8_t padf9[0x7];
    unsigned char m100;
    uint8_t pad101[0x17f];
    unsigned char m280;
    uint8_t pad281[0xaf];
    unsigned char m330;
    uint8_t pad331[0xaf];
    unsigned char m3e0;
    uint8_t pad3e1[0x97];
    unsigned char m478;
    void ShowRollover(ShowRolloverParameters* arRolloverParams);
};

extern unsigned char str_PLAY[];
void HUDComponentBase_EnableWidgetDisplay(void*, void*);
void ButtonHintData_SetButtonText(void*, void*);
void ButtonHintData_SetButtonDisabled(void*, bool);
void ButtonHintData_SetButtonVisible(void*, unsigned char);
void UIUtils_SetText(void*, void*, int, bool);
void* BSFixedString_QString(void*);
uint32_t BSFixedString_QLength(void*);
void* BSFixedStringCS_ctor_char(void*, void*);
void BSFixedStringCS_dtor(void*);
void BSGFxObject_Invoke(void*, const char*, int);
void* BSGFxDisplayObjectScopedUpdate_ctor(void*, void*);
void BSGFxDisplayObjectScopedUpdate_dtor(void*);
void BSGFxDisplayObjectScopedUpdate_SetVisible(void*, unsigned char);

void HUDRollover::ShowRollover(ShowRolloverParameters* arRolloverParams)
{
    HUDComponentBase_EnableWidgetDisplay(this, arRolloverParams);
    uint32_t result2 = BSFixedString_QLength(&arRolloverParams->m8);
    {
        __int64 tmp;
        unsigned char tmp2[464];
        if (result2 == 0)
        {
            ButtonHintData_SetButtonVisible(&m3e0, 0);
        }
        else
        {
            void* result4 = BSFixedString_QString(&arRolloverParams->m8);
            ButtonHintData_SetButtonVisible(&m3e0, 1);
            void* result6 = BSFixedStringCS_ctor_char(&tmp, result4);
            ButtonHintData_SetButtonText(&m3e0, result6);
            BSFixedStringCS_dtor(&tmp);
            ButtonHintData_SetButtonDisabled(&m3e0, (arRolloverParams->ActivateButtonEnabled == 0));
        }
        uint32_t result10 = BSFixedString_QLength(arRolloverParams);
        if (result10 == 0)
        {
            BSGFxDisplayObjectScopedUpdate_ctor(tmp2, &mf8);
            BSGFxDisplayObjectScopedUpdate_SetVisible(tmp2, 0);
        }
        else
        {
            void* result13 = BSFixedString_QString(arRolloverParams);
            BSGFxDisplayObjectScopedUpdate_ctor(tmp2, &mf8);
            BSGFxDisplayObjectScopedUpdate_SetVisible(tmp2, 1);
            UIUtils_SetText(&m100, result13, 0, true);
        }
        BSGFxDisplayObjectScopedUpdate_dtor(tmp2);
        uint32_t result18 = BSFixedString_QLength(&arRolloverParams->m10);
        if (result18 != 0)
        {
            void* result19 = BSFixedString_QString(&arRolloverParams->m10);
            ButtonHintData_SetButtonVisible(&m478, 1);
            void* result21 = BSFixedStringCS_ctor_char(&tmp, result19);
            ButtonHintData_SetButtonText(&m478, result21);
            BSFixedStringCS_dtor(&tmp);
            ButtonHintData_SetButtonDisabled(&m478, (arRolloverParams->SecondaryButtonEnabled == 0));
        }
        else
        {
            if (arRolloverParams->Holotape != 0)
            {
                ButtonHintData_SetButtonVisible(&m478, 1);
                void* result26 = BSFixedStringCS_ctor_char(&tmp, str_PLAY);
                ButtonHintData_SetButtonText(&m478, result26);
                BSFixedStringCS_dtor(&tmp);
                ButtonHintData_SetButtonDisabled(&m478, (arRolloverParams->ActivateButtonEnabled == 0));
            }
            else
            {
                ButtonHintData_SetButtonVisible(&m478, 0);
            }
        }
        uint8_t value35 = arRolloverParams->Legendary;
        BSGFxDisplayObjectScopedUpdate_ctor(tmp2, &m280);
        BSGFxDisplayObjectScopedUpdate_SetVisible(tmp2, value35);
        BSGFxDisplayObjectScopedUpdate_dtor(tmp2);
        uint8_t value39 = arRolloverParams->TaggedForSearch;
        BSGFxDisplayObjectScopedUpdate_ctor(tmp2, &m330);
        BSGFxDisplayObjectScopedUpdate_SetVisible(tmp2, value39);
        BSGFxDisplayObjectScopedUpdate_dtor(tmp2);
    }
    BSGFxObject_Invoke(&m8, "AdjustRolloverPositions", 0);
}
}   // namespace ns_HUDRollover_ShowRollover

// @f4 0x140ab1c30  game/interface/hud/HUDRollover.cpp:178
namespace ns_HUDRollover_HideRollover {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it
void BSGFxDisplayObjectScopedUpdate_SetVisible(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. A panel: its display at +0xf8 and two parts at +0x3e0 and +0x478.
struct HUDRollover {
    char unk000[0xf8];
    char display[8];   // 0F8
    char unk100[0x2e0];
    char first[8];     // 3E0
    char unk3E8[0x90];
    char second[8];    // 478
    void HideRollover();
};

void ButtonHintData_SetButtonVisible(void* part, bool shown);  // shows or hides a part
void HUDComponentBase_DisableWidgetDisplay(HUDRollover* panel);      // finishes hiding the panel

// src: reasoned name. Hides the panel's display (through a temporary view) and both parts, then finishes hiding it.
void HUDRollover::HideRollover()
{
    {
        DisplayObjectView view;
        BSGFxDisplayObjectScopedUpdate_ctor(&view, display);
        BSGFxDisplayObjectScopedUpdate_SetVisible(&view, false);
        BSGFxDisplayObjectScopedUpdate_dtor(&view);
    }
    ButtonHintData_SetButtonVisible(first, false);
    ButtonHintData_SetButtonVisible(second, false);
    HUDComponentBase_DisableWidgetDisplay(this);
}
}   // namespace ns_HUDRollover_HideRollover

// @f4 0x140ab1ca0  game/interface/hud/HUDRollover.cpp:43
namespace ns_HUDRollover_ShowActivateButton {
struct HUDRollover;
struct Local8;

struct ButtonHintData
{
	char data[0x8];
};

struct HUDRollover
{
	char pad00[0x3e0];
	ButtonHintData ActivateButton;
    void ShowActivateButton(unsigned __int64 auiArg1);
};

struct Local8
{
	char pad00[0x8];
};

void ButtonHintData_SetButtonVisible(void*, unsigned char);
unsigned __int64 BSFixedStringCS_ctor_char(void*, unsigned __int64);
void ButtonHintData_SetButtonText(void*, unsigned __int64);
void BSFixedStringCS_dtor(void*);

void HUDRollover::ShowActivateButton(unsigned __int64 apText)
{
	Local8 kLocal8;
	ButtonHintData_SetButtonVisible(&ActivateButton, 1);
	unsigned __int64 r1 = BSFixedStringCS_ctor_char(&kLocal8, apText);
	ButtonHintData_SetButtonText(&ActivateButton, r1);
	BSFixedStringCS_dtor(&kLocal8);
}
}   // namespace ns_HUDRollover_ShowActivateButton

// @f4 0x140ab1d20  game/interface/hud/HUDRollover.cpp:85
namespace ns_HUDRollover_ShowSecondaryButton {
struct HUDRollover;
struct Local8;

struct ButtonHintData
{
	char data[0x8];
};

struct HUDRollover
{
	char pad00[0x478];
	ButtonHintData SecondaryButton;
    void ShowSecondaryButton(unsigned __int64 auiArg1);
};

struct Local8
{
	char pad00[0x8];
};

void ButtonHintData_SetButtonVisible(void*, unsigned char);
unsigned __int64 BSFixedStringCS_ctor_char(void*, unsigned __int64);
void ButtonHintData_SetButtonText(void*, unsigned __int64);
void BSFixedStringCS_dtor(void*);

void HUDRollover::ShowSecondaryButton(unsigned __int64 apText)
{
	Local8 kLocal8;
	ButtonHintData_SetButtonVisible(&SecondaryButton, 1);
	unsigned __int64 r1 = BSFixedStringCS_ctor_char(&kLocal8, apText);
	ButtonHintData_SetButtonText(&SecondaryButton, r1);
	BSFixedStringCS_dtor(&kLocal8);
}
}   // namespace ns_HUDRollover_ShowSecondaryButton

// @f4 0x140ab1da0  game/interface/hud/HUDRollover.cpp:73
namespace ns_HUDRollover_SetLegendaryIconVisible {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it

void BSGFxDisplayObjectScopedUpdate_SetVisible(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. An object with a display member at +0x280.
struct HUDRollover {
    char unk000[0x280];
    char member[8];  // 280
    void SetLegendaryIconVisible(bool visible);
};

// src: reasoned name (one instance of a template). Shows or hides the display member through a temporary view.
void HUDRollover::SetLegendaryIconVisible(bool abVisible)
{
    DisplayObjectView displayUpdater;
    BSGFxDisplayObjectScopedUpdate_ctor(&displayUpdater, member);
    BSGFxDisplayObjectScopedUpdate_SetVisible(&displayUpdater, abVisible);
    BSGFxDisplayObjectScopedUpdate_dtor(&displayUpdater);
}
}   // namespace ns_HUDRollover_SetLegendaryIconVisible

// @f4 0x140ab1df0  game/interface/hud/HUDRollover.cpp:79
namespace ns_HUDRollover_SetTaggedForSearchIconVisible {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it

void BSGFxDisplayObjectScopedUpdate_SetVisible(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. An object with a display member at +0x330.
struct HUDRollover {
    char unk000[0x330];
    char member[8];  // 330
    void SetTaggedForSearchIconVisible(bool visible);
};

// src: reasoned name (one instance of a template). Shows or hides the display member through a temporary view.
void HUDRollover::SetTaggedForSearchIconVisible(bool abVisible)
{
    DisplayObjectView displayUpdater;
    BSGFxDisplayObjectScopedUpdate_ctor(&displayUpdater, member);
    BSGFxDisplayObjectScopedUpdate_SetVisible(&displayUpdater, abVisible);
    BSGFxDisplayObjectScopedUpdate_dtor(&displayUpdater);
}
}   // namespace ns_HUDRollover_SetTaggedForSearchIconVisible

// @f4 0x140ab1e80  game/interface/hud/HUDRollover.cpp:59
namespace ns_HUDRollover_ShowRolloverNoun {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it
void BSGFxDisplayObjectScopedUpdate_SetVisible(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. A panel: its display at +0xf8 and the text it shows at +0x100.
struct HUDRollover {
    char unk000[0xf8];
    char display[8];  // 0F8
    char text[8];     // 100
    void ShowRolloverNoun(const void* source);
};

void UIUtils_SetText(void* text, const void* source, void* extra, bool update);  // sets the text

// src: reasoned name. Shows the panel's display and, while the view is held, sets its text from the source.
void HUDRollover::ShowRolloverNoun(const void* apText)
{
    DisplayObjectView displayUpdater;
    BSGFxDisplayObjectScopedUpdate_ctor(&displayUpdater, display);
    BSGFxDisplayObjectScopedUpdate_SetVisible(&displayUpdater, true);
    UIUtils_SetText(text, apText, 0, true);
    BSGFxDisplayObjectScopedUpdate_dtor(&displayUpdater);
}
}   // namespace ns_HUDRollover_ShowRolloverNoun

// @f4 0x140ab1ef0  game/interface/hud/HUDRollover.cpp:67
namespace ns_HUDRollover_HideRolloverNoun {
// src: reasoned name. A temporary view of a display object, built from a member (0x1d0 bytes on the stack).
struct DisplayObjectView {
    char unk[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(DisplayObjectView* view, void* member);  // builds the view
void BSGFxDisplayObjectScopedUpdate_dtor(DisplayObjectView* view);                // destroys it

void BSGFxDisplayObjectScopedUpdate_SetVisible(DisplayObjectView* view, bool visible);  // shows or hides it

// src: reasoned name. An object with a display member at +0xf8.
struct HUDRollover {
    char unk000[0xf8];
    char member[8];  // F8
    void HideRolloverNoun();
};

// src: reasoned name. Hides the display member through a temporary view.
void HUDRollover::HideRolloverNoun()
{
    DisplayObjectView displayUpdater;
    BSGFxDisplayObjectScopedUpdate_ctor(&displayUpdater, member);
    BSGFxDisplayObjectScopedUpdate_SetVisible(&displayUpdater, false);
    BSGFxDisplayObjectScopedUpdate_dtor(&displayUpdater);
}
}   // namespace ns_HUDRollover_HideRolloverNoun

// @f4 0x140ab1f30  game/interface/hud/HUDRollover.cpp:190
namespace ns_HUDRollover_RefreshRolloverIconsFromMappings {
struct Object
{
    const char* data;
    uint32_t lock;
};


extern "C" {
extern Object UserEvents_QActivate_ActivateStr;
extern uint32_t UserEvents_QActivate_local_static_guard;
extern Object UserEvents_QReadyWeapon_ReadyWeaponStr;
extern uint32_t UserEvents_QReadyWeapon_local_static_guard;
extern uint8_t atexit_UserEvents_QActivate_ActivateStr;
extern uint8_t atexit_UserEvents_QReadyWeapon_ReadyWeaponStr;
extern char str_Activate;
extern char str_ReadyWeapon;
}

void BSFixedString_ctor_char(Object* str, const char* text);
void atexit_atonexit(void* pool);
void BSFixedStringCS_ctor(BSFixedStringCS* list);
void BSFixedStringCS_dtor(BSFixedStringCS* list);
void UIUtils_GetAllButtonsForUserEvent(Object* name, BSFixedStringCS* first, BSFixedStringCS* second);
void ButtonHintData_SetButtonIcons(void* target, BSFixedStringCS* first, BSFixedStringCS* second, BSFixedStringCS* third);

void HUDRollover_RefreshRolloverIconsFromMappings(uint64_t* owner)
{
    BSFixedStringCS list1;
    BSFixedStringCS CurrPCKey;

    BSFixedStringCS_ctor(&CurrPCKey);
    BSFixedStringCS_ctor(&list1);

    uint32_t flags = UserEvents_QActivate_local_static_guard;
    if (!(flags & 1))
    {
        UserEvents_QActivate_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&UserEvents_QActivate_ActivateStr, &str_Activate);
        atexit_atonexit(&atexit_UserEvents_QActivate_ActivateStr);
    }

    UIUtils_GetAllButtonsForUserEvent(&UserEvents_QActivate_ActivateStr, &CurrPCKey, &list1);
    ButtonHintData_SetButtonIcons(&owner[0x3e0 / 8], &CurrPCKey, &list1, &list1);

    flags = UserEvents_QReadyWeapon_local_static_guard;
    if (!(flags & 1))
    {
        UserEvents_QReadyWeapon_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&UserEvents_QReadyWeapon_ReadyWeaponStr, &str_ReadyWeapon);
        atexit_atonexit(&atexit_UserEvents_QReadyWeapon_ReadyWeaponStr);
    }

    UIUtils_GetAllButtonsForUserEvent(&UserEvents_QReadyWeapon_ReadyWeaponStr, &CurrPCKey, &list1);
    ButtonHintData_SetButtonIcons(&owner[0x478 / 8], &CurrPCKey, &list1, &list1);

    BSFixedStringCS_dtor(&list1);
    BSFixedStringCS_dtor(&CurrPCKey);
}
}   // namespace ns_HUDRollover_RefreshRolloverIconsFromMappings

// @f4 0x140ab2050  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRollover_lambda_d48d8aa4_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRollover_lambda_d48d8aa4_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDRollover_lambda_d48d8aa4_operator_call

// @f4 0x140ab20d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDRollover_lambda_ff59eef2_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDRollover_lambda_ff59eef2_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDRollover_lambda_ff59eef2_operator_call

// @f4 0x140ab2160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRollover_lambda_6c2884a3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRollover_lambda_6c2884a3_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDRollover_lambda_6c2884a3_operator_call

// @f4 0x140ab21b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRollover_lambda_6c2884a3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDRollover_lambda_6c2884a3_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDRollover_lambda_6c2884a3_helper_func_cdecl

// @f4 0x140ab2230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRollover_lambda_bcb04618_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDRollover_lambda_bcb04618_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDRollover_lambda_bcb04618_operator_call

// @f4 0x140ab2250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDRollover_lambda_bcb04618_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDRollover_lambda_bcb04618_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDRollover_lambda_bcb04618_helper_func_cdecl

// @f4 0x140ab2380  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HUDRolloverStateEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_HUDRolloverStateEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDRolloverStateEvent_ArrayEqualFunctor

// @f4 0x140ab23d0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDRolloverStateEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDRolloverStateEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDRolloverStateEvent

// @f4 0x140ab2420  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_MultiActivateUseRolloverEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_MultiActivateUseRolloverEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_MultiActivateUseRolloverEvent_ArrayEqualFunctor

// @f4 0x140ab2470  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_MultiActivateUseRolloverEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab24c0  bscore/bstarrayalg.h:197
namespace ns_Find_HUDRolloverStateEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDRolloverStateEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDRolloverStateEvent_ArrayEqualFunctor

// @f4 0x140ab2510  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDRolloverStateEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HUDRolloverStateEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDRolloverStateEvent

// @f4 0x140ab2560  bscore/bstarrayalg.h:197
namespace ns_Find_MultiActivateUseRolloverEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_MultiActivateUseRolloverEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_MultiActivateUseRolloverEvent_ArrayEqualFunctor

// @f4 0x140ab25b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_MultiActivateUseRolloverEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_MultiActivateUseRolloverEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_MultiActivateUseRolloverEvent

// @f4 0x140ab2600  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDRolloverStateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverStateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDRolloverStateEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDRolloverStateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent = BSTGlobalEvent_EventSource_ctor_HUDRolloverStateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDRolloverStateEvent

// @f4 0x140ab2630  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_MultiActivateUseRolloverEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent;
void* BSTGlobalEvent_EventSource_ctor_MultiActivateUseRolloverEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_MultiActivateUseRolloverEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent = BSTGlobalEvent_EventSource_ctor_MultiActivateUseRolloverEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_MultiActivateUseRolloverEvent, apArg1);
    }
}

// @f4 0x140ab2660  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDRolloverStateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverStateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent;
void* BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDRolloverStateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent = BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDRolloverStateEvent

// @f4 0x140ab2690  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_MultiActivateUseRolloverEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_MultiActivateUseRolloverEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;
void* BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_MultiActivateUseRolloverEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent = BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_MultiActivateUseRolloverEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab26c0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDRolloverStateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverStateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDRolloverStateEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDRolloverStateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent = BSTGlobalEvent_EventSource_ctor_HUDRolloverStateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDRolloverStateEvent

// @f4 0x140ab26f0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_MultiActivateUseRolloverEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent;
void* BSTGlobalEvent_EventSource_ctor_MultiActivateUseRolloverEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_MultiActivateUseRolloverEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent = BSTGlobalEvent_EventSource_ctor_MultiActivateUseRolloverEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_MultiActivateUseRolloverEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab2720  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDRolloverStateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverStateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent;
void* BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_HUDRolloverStateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent = BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDRolloverStateEvent

// @f4 0x140ab2750  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_MultiActivateUseRolloverEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_MultiActivateUseRolloverEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;
void* BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_MultiActivateUseRolloverEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent = BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_MultiActivateUseRolloverEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_MultiActivateUseRolloverEvent

// @f4 0x140ab2780  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HUDRolloverStateEvent_ArrayEqualFunctor {
struct ListedObject;

// BSTArray<ListedObject*>.
struct ObjectPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    static const uint32_t NOT_FOUND = 0xffffffff;

    ListedObject** items() const { return (ListedObject**)data; }

    bool IsInArray_HUDRolloverStateEvent(ListedObject* const& object) const;
};

// Returns whether object is in the array.
bool ObjectPointerArray::IsInArray_HUDRolloverStateEvent(ListedObject* const& arValue) const
{
    uint32_t index = NOT_FOUND;
    for (uint32_t i = 0; i < size && index == NOT_FOUND; ++i)
    {
        if (items()[i] == arValue)
            index = i;
    }
    return index != NOT_FOUND;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDRolloverStateEvent_ArrayEqualFunctor

// @f4 0x140ab27e0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDRolloverStateEvent {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDRolloverStateEvent

// @f4 0x140ab2840  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_MultiActivateUseRolloverEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent* a, const BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent*& arValue, BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_MultiActivateUseRolloverEvent_ArrayEqualFunctor

// @f4 0x140ab28a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
struct PointerArray
{
    void** entries;
    size_t capacity;
    uint32_t count;
};

bool IsInArray_MultiActivateUseRolloverEvent(const PointerArray* arArray, void* const& arValue)
{
    const uint32_t count = arArray->count;
    int32_t match = -1;
    uint32_t index = 0;
    if (count)
    {
        do
        {
            if (match != -1)
                break;
            if (arArray->entries[index] == arValue)
                match = index;
            ++index;
        } while (index < count);
    }
    return match != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab2900  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDRolloverStateEvent_ArrayEqualFunctor {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDRolloverStateEvent>*, BSTEventSink<HUDRolloverStateEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDRolloverStateEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDRolloverStateEvent* a, const BSTEventSinkHUDRolloverStateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDRolloverStateEventPtrArray& arArray, BSTEventSinkHUDRolloverStateEvent*& arValue, BSTEventSinkHUDRolloverStateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHUDRolloverStateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HUDRolloverStateEvent_ArrayEqualFunctor

// @f4 0x140ab2960  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDRolloverStateEvent {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHUDRolloverStateEventPtrArray& arArray, BSTEventSinkHUDRolloverStateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHUDRolloverStateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDRolloverStateEvent

// @f4 0x140ab29c0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_MultiActivateUseRolloverEvent_ArrayEqualFunctor {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTEventSink<MultiActivateUseRolloverEvent>*>: tells whether two items are the same.
struct BSTEventSinkMultiActivateUseRolloverEventEqualFunctor {
    bool operator()(const BSTEventSinkMultiActivateUseRolloverEvent* a, const BSTEventSinkMultiActivateUseRolloverEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMultiActivateUseRolloverEventPtrArray& arArray, BSTEventSinkMultiActivateUseRolloverEvent*& arValue, BSTEventSinkMultiActivateUseRolloverEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMultiActivateUseRolloverEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_MultiActivateUseRolloverEvent_ArrayEqualFunctor

// @f4 0x140ab2a20  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_MultiActivateUseRolloverEvent {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMultiActivateUseRolloverEventPtrArray& arArray, BSTEventSinkMultiActivateUseRolloverEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMultiActivateUseRolloverEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_MultiActivateUseRolloverEvent

// @f4 0x140ab2a80  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDRolloverStateEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverStateEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_HUDRolloverStateEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDRolloverStateEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_HUDRolloverStateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverStateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDRolloverStateEvent

// @f4 0x140ab2ad0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_MultiActivateUseRolloverEvent;
Owner* BSTGlobalEvent_EventSource_ctor_MultiActivateUseRolloverEvent(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_MultiActivateUseRolloverEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent = BSTGlobalEvent_EventSource_ctor_MultiActivateUseRolloverEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_MultiActivateUseRolloverEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab2c00  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDRolloverStateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_HUDRolloverStateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_HUDRolloverStateEvent

// @f4 0x140ab2c20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_MultiActivateUseRolloverEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab2c40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ab2c60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_MultiActivateUseRolloverEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_MultiActivateUseRolloverEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_MultiActivateUseRolloverEvent

// @f4 0x140ab2ce0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AB2CE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2CE0();
};

// Starts unlocked with empty lists.
LockedLists140AB2CE0::LockedLists140AB2CE0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_ctor

// @f4 0x140ab2d50  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AB2D50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2D50();
};

// Starts unlocked with empty lists.
LockedLists140AB2D50::LockedLists140AB2D50() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_ctor

// @f4 0x140ab2dc0  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDRolloverStateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AB2DC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2DC0();
};

// Starts unlocked with empty lists.
LockedLists140AB2DC0::LockedLists140AB2DC0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HUDRolloverStateEvent_ctor

// @f4 0x140ab2e30  bscore/bstevent.h:126
namespace ns_BSTEventSource_MultiActivateUseRolloverEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AB2E30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AB2E30();
};

// Starts unlocked with empty lists.
LockedLists140AB2E30::LockedLists140AB2E30() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MultiActivateUseRolloverEvent_ctor

// @f4 0x140ab2ea0  bscore/BSTOptional.h:142
namespace ns_BSTOptional_ShowRolloverParameters_ctor_HUDRollover {
// src: reasoned name. An optional value with its flag at +0x28.
struct OptionalCopiedF28 {
    char value[0x28];  // 00
    bool present;       // 28
};

void ShowRolloverParameters_ctor_HUDRollover(OptionalCopiedF28* optional, const OptionalCopiedF28* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedF28* BSTOptional_ShowRolloverParameters_ctor_HUDRollover(OptionalCopiedF28* optional, const OptionalCopiedF28* arRHS)
{
    optional->present = false;
    if (arRHS->present) {
        ShowRolloverParameters_ctor_HUDRollover(optional, arRHS);
        optional->present = true;
    }
    return optional;
}
}   // namespace ns_BSTOptional_ShowRolloverParameters_ctor_HUDRollover

// @f4 0x140ab30b0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_HUDRolloverStateEvent_ctor {
// vtable of BSTValueEventSink<HUDRolloverStateEvent> (src: RTTI)
extern const void* const BSTValueEventSink_HUDRolloverStateEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_HUDRolloverStateEvent_vftable) {}
};

// BSTValueEventSink<HUDRolloverStateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDRolloverStateEvent {
public: // members
    BSTValueEventSink_HUDRolloverStateEvent();

    SinkVtableSlot vtable;
    uint8_t value[40];
    SinkFlag hasValue;
    uint8_t pad31[7];
    SinkFlag pending;
    uint8_t pad39[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverStateEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverStateEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_HUDRolloverStateEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_HUDRolloverStateEvent_RegisterSink(void* source, BSTValueEventSink_HUDRolloverStateEvent* sink);
void BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_Notify(void* source, BSTValueEventSink_HUDRolloverStateEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDRolloverStateEvent> (registers with the value event source)
BSTValueEventSink_HUDRolloverStateEvent::BSTValueEventSink_HUDRolloverStateEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverStateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent = source;
    }
    BSTEventSource_HUDRolloverStateEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDRolloverStateEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_HUDRolloverStateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDRolloverStateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_HUDRolloverStateEvent_ctor

// @f4 0x140ab3160  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_ctor {
// vtable of BSTValueEventSink<MultiActivateUseRolloverEvent> (src: RTTI)
extern const void* const BSTValueEventSink_MultiActivateUseRolloverEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_MultiActivateUseRolloverEvent_vftable) {}
};

// BSTValueEventSink<MultiActivateUseRolloverEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_MultiActivateUseRolloverEvent {
public: // members
    BSTValueEventSink_MultiActivateUseRolloverEvent();

    SinkVtableSlot vtable;
    uint8_t value[4];
    SinkFlag hasValue;
    uint8_t pad0d[3];
    SinkFlag pending;
    uint8_t pad11[3];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_MultiActivateUseRolloverEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_MultiActivateUseRolloverEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_MultiActivateUseRolloverEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_MultiActivateUseRolloverEvent_RegisterSink(void* source, BSTValueEventSink_MultiActivateUseRolloverEvent* sink);
void BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_Notify(void* source, BSTValueEventSink_MultiActivateUseRolloverEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<MultiActivateUseRolloverEvent> (registers with the value event source)
BSTValueEventSink_MultiActivateUseRolloverEvent::BSTValueEventSink_MultiActivateUseRolloverEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_MultiActivateUseRolloverEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent = source;
    }
    BSTEventSource_MultiActivateUseRolloverEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_MultiActivateUseRolloverEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_MultiActivateUseRolloverEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_MultiActivateUseRolloverEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_ctor

// @f4 0x140ab34f0
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDRolloverStateEvent {
// src: reasoned name. An optional 0x28-byte value (flag at +0x28) followed by a byte at +0x30.
struct OptionalWithByte_28_30 {
    char value[0x28];      // 00
    bool present;           // 28
    char unk29[0x7];  // 29
    uint8_t trailing;       // 30
};

void ShowRolloverParameters_ctor_HUDRollover(OptionalWithByte_28_30* optional, const OptionalWithByte_28_30* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_28_30* BSTValueEventSink_BSTEventValueData_ctor_HUDRolloverStateEvent(OptionalWithByte_28_30* optional, const OptionalWithByte_28_30* other)
{
    optional->present = false;
    if (other->present) {
        ShowRolloverParameters_ctor_HUDRollover(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDRolloverStateEvent

// @f4 0x140ab3550
namespace ns_ShowRolloverParameters_ctor_HUDRollover {
void BSFixedString_ctor_2(void* string, const void* other);  // the string's copy constructor


// src: reasoned name (the record's copy constructor, written out). Copy-constructs the three strings and copies the rest member by
// member; returns this.
ShowRolloverParameters* ShowRolloverParameters_ctor_HUDRollover(ShowRolloverParameters* record, const ShowRolloverParameters& other)
{
    BSFixedString_ctor_2(&record->RolloverNoun, &other.RolloverNoun);
    BSFixedString_ctor_2(&record->ActivateButtonText, &other.ActivateButtonText);
    BSFixedString_ctor_2(&record->ActivateButtonTextSecondary, &other.ActivateButtonTextSecondary);
    record->ActivateButtonEnabled = other.ActivateButtonEnabled;
    record->SecondaryButtonEnabled = other.SecondaryButtonEnabled;
    record->Holotape = other.Holotape;
    record->Legendary = other.Legendary;
    record->TaggedForSearch = other.TaggedForSearch;
    record->InputContextOverride = other.InputContextOverride;
    return record;
}
}   // namespace ns_ShowRolloverParameters_ctor_HUDRollover

// @f4 0x140ab35c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDRolloverStateEvent {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HUDRolloverStateEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::BSTArray_dtor_HUDRolloverStateEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HUDRolloverStateEvent

// @f4 0x140ab3600  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_MultiActivateUseRolloverEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_MultiActivateUseRolloverEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab3640  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDRolloverStateEventPtrArray::BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ab3680  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_MultiActivateUseRolloverEvent {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_MultiActivateUseRolloverEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMultiActivateUseRolloverEventPtrArray::BSTArray_dtor_BSTEventSink_MultiActivateUseRolloverEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_MultiActivateUseRolloverEvent

// @f4 0x140ab3720
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_dtor

// @f4 0x140ab37c0
namespace ns_BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_dtor

// @f4 0x140ab3860
namespace ns_BSTEventSource_HUDRolloverStateEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_HUDRolloverStateEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_HUDRolloverStateEvent_dtor

// @f4 0x140ab3900
namespace ns_BSTEventSource_MultiActivateUseRolloverEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MultiActivateUseRolloverEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MultiActivateUseRolloverEvent_dtor

// @f4 0x140ab39a0  bscore/BSTOptional.h:178
namespace ns_BSTOptional_ShowRolloverParameters_dtor {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct OptionalThreeStringsF28 {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void BSTOptional_ShowRolloverParameters_dtor(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->third);
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_ShowRolloverParameters_dtor

// @f4 0x140ab3b20  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_dtor {
// BSTValueEventSink<MultiActivateUseRolloverEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_MultiActivateUseRolloverEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<MultiActivateUseRolloverEvent> and of its base BSTEventSink<MultiActivateUseRolloverEvent> (src: RTTI)
extern const void* const BSTValueEventSink_MultiActivateUseRolloverEvent_vftable[];
extern const void* const BSTEventSink_MultiActivateUseRolloverEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;
// BSTEventSource<MultiActivateUseRolloverEvent>::UnregisterSink
void BSTEventSource_MultiActivateUseRolloverEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<MultiActivateUseRolloverEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_MultiActivateUseRolloverEvent(BSTValueEventSink_MultiActivateUseRolloverEvent* sink)
{
    sink->vtable = BSTValueEventSink_MultiActivateUseRolloverEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent) {
        BSTEventSource_MultiActivateUseRolloverEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_MultiActivateUseRolloverEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_dtor

// @f4 0x140ab3b70
namespace ns_BSTGlobalEvent_EventSource_dtor_HUDRolloverStateEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_HUDRolloverStateEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_HUDRolloverStateEvent()
{
    BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_HUDRolloverStateEvent

// @f4 0x140ab3ba0
namespace ns_BSTGlobalEvent_EventSource_dtor_MultiActivateUseRolloverEvent {
namespace BSTGlobalEvent
{
// Event sent when singleton data managers shut down.  src: RTTI
struct KillSDMEvent;
}

// Receiver of events of type Event.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class KillSDMListener;

extern KillSDMListener* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent;

// Registers the listener as the single instance; clears the instance on destruction.
struct ListenerSingleton
{
    ~ListenerSingleton() { BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent = 0; }
};

struct BSSpinLock;

void BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_dtor(BSSpinLock* data) throw();

// Listener state torn down by its own routine.
struct BSSpinLock
{
    ~BSSpinLock() { BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_dtor(this); }

    uint8_t bytes[0x10];
};

// Singleton listener for the shutdown event.
class KillSDMListener : public ListenerSingleton, public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    void BSTGlobalEvent_EventSource_dtor_MultiActivateUseRolloverEvent();

    void* unk08;        // 0x08
    BSSpinLock data;  // 0x10
};

// Destructor: tears down the listener state and the sink, then clears the instance pointer.
void KillSDMListener::BSTGlobalEvent_EventSource_dtor_MultiActivateUseRolloverEvent()
{
    this->KillSDMListener::~KillSDMListener();
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_MultiActivateUseRolloverEvent

// @f4 0x140ab3bd0
namespace ns_BSTGlobalEvent_EventSource_HUDRolloverStateEvent_dtor {
void BSTEventSource_HUDRolloverStateEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent;

void BSTGlobalEvent_EventSource_HUDRolloverStateEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_HUDRolloverStateEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDRolloverStateEvent_dtor

// @f4 0x140ab3c00
void BSTEventSource_MultiActivateUseRolloverEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;

void BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_MultiActivateUseRolloverEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent = nullptr;
}

// @f4 0x140ab3c30
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDRolloverStateEvent {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct OptionalThreeStringsF28 {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void BSTValueEventSink_BSTEventValueData_dtor_HUDRolloverStateEvent(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->third);
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDRolloverStateEvent

// @f4 0x140ab3c80
namespace ns_HUDRollover_dtor {
namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *) throw();
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  bool IsManagedValue() const throw() { return ((Type >> 6) & 1) != 0; }
  ~Value() throw() {
    if (IsManagedValue()) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform


class BSGFxShaderFXTarget {
public:
  virtual ~BSGFxShaderFXTarget() throw();
  char state[0xa8];
};

class ButtonHintBar : public BSGFxShaderFXTarget {
public:
  Scaleform::GFx::Value ButtonHintBarArgs;
  char state[0x10];
};

class ButtonHintData {
public:
  ~ButtonHintData() throw();
  char state[0x98];
};

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw() {}
};
template <class T> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<T> *apSink) throw();
  char state[0x58];
};
template <class T> class BSTGlobalEventSource {
public:
  char header[0x10];
  BSTEventSource<T> source;
};
template <class T> BSTGlobalEventSource<T> *GetGlobalEventSource() throw();

template <class T> class BSTOptional {
public:
  T value;
  bool bHasValue;
  __forceinline ~BSTOptional() throw() {
    if (bHasValue)
      bHasValue = false;
  }
};

template <class T> class BSTValueEventSink : public BSTEventSink<T> {
public:
  BSTOptional<typename T::value_type> optionalValue;
  bool eventReceived;
  unsigned dataLock[2];
  __forceinline ~BSTValueEventSink() throw() {
    if (BSTGlobalEventSource<T> *psource = GetGlobalEventSource<T>())
      psource->source.UnregisterSink(this);
  }
};

class HUDRolloverStateEvent {
public:
  typedef char value_type[0x34];
};
struct HUDRolloverIsCrime {
  typedef bool value_type;
};
class ControlsRemappedEvent {
public:
  typedef bool value_type;
};
class MultiActivateUseRolloverEvent {
public:
  typedef unsigned value_type;
};

template <> BSTValueEventSink<HUDRolloverStateEvent>::~BSTValueEventSink() throw();

extern BSTGlobalEventSource<MultiActivateUseRolloverEvent> *BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;
extern BSTGlobalEventSource<ControlsRemappedEvent> *BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;
extern BSTGlobalEventSource<HUDRolloverIsCrime> *BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime;
template <> inline BSTGlobalEventSource<MultiActivateUseRolloverEvent> *GetGlobalEventSource() throw() { return BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent; }
template <> inline BSTGlobalEventSource<ControlsRemappedEvent> *GetGlobalEventSource() throw() { return BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent; }
template <> inline BSTGlobalEventSource<HUDRolloverIsCrime> *GetGlobalEventSource() throw() { return BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverIsCrime; }

class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
  virtual ~HUDComponentBase() throw();
  char state[0xa0];
};

class HUDRollover : public HUDComponentBase {
public:
  BSGFxShaderFXTarget RolloverName_tf;                                        // 0f8
  ButtonHintBar ButtonHintbar_mc;                                             // 1a8
  BSGFxShaderFXTarget LegendaryIcon_mc;                                       // 280
  BSGFxShaderFXTarget TaggedForSearchIcon_mc;                                 // 330
  ButtonHintData ActivateButton;                                              // 3e0
  ButtonHintData SecondaryButton;                                             // 478
  BSTValueEventSink<HUDRolloverStateEvent> CurrentRolloverState;              // 510
  BSTValueEventSink<HUDRolloverIsCrime> RolloverIsCrime;                      // 558
  BSTValueEventSink<ControlsRemappedEvent> ControllerRemappedEvent;           // 570
  BSTValueEventSink<MultiActivateUseRolloverEvent> MultiActivateUseRollover;  // 588
};

template <class T> struct Owner {
  ~Owner() throw() {}
  T member;
};
// src: PC_PDB_2019 0x140ab3c80
template struct Owner<HUDRollover>;
}   // namespace ns_HUDRollover_dtor

// @f4 0x140ab3e10
namespace ns_ShowRolloverParameters_dtor {

void BSFixedString_dtor(void* part);  // destroys one part

// src: reasoned name (one instance of a destructor, written out as a free function). Destroys the three parts, last first.
void ShowRolloverParameters_dtor(ShowRolloverParameters* record)
{
    BSFixedString_dtor(&record->ActivateButtonTextSecondary);
    BSFixedString_dtor(&record->ActivateButtonText);
    BSFixedString_dtor(&record->RolloverNoun);
}
}   // namespace ns_ShowRolloverParameters_dtor

// @f4 0x140ab3e40  bscore/BSTOptional.h:200
namespace ns_BSTOptional_ShowRolloverParameters_operator_assign {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t ShowRolloverParameters_ctor_HUDRollover();
uint64_t ShowRolloverParameters_operator_assign();

uint64_t BSTOptional_ShowRolloverParameters_operator_assign(uint64_t self, uint64_t arRHS)
{
    uint64_t result;
    if (!(arRHS == self)) {
        const uint8_t value141 = *reinterpret_cast<const uint8_t*>(arRHS + 0x28);
        if (!(value141 == 0)) {
            const uint8_t value201 = *reinterpret_cast<const uint8_t*>(self + 0x28);
            if (!(value201 == 0)) {
                ShowRolloverParameters_operator_assign();
            } else {
                ShowRolloverParameters_ctor_HUDRollover();
                *reinterpret_cast<uint8_t*>(self + 0x28) = 1;
            }
        } else {
            const uint8_t value581 = *reinterpret_cast<const uint8_t*>(self + 0x28);
            if (!(value581 == 0)) {
                BSFixedString_dtor((self + 16));
                BSFixedString_dtor(self + 0x8);
                BSFixedString_dtor(self);
                *reinterpret_cast<uint8_t*>(self + 0x28) = 0;
            }
        }
    }
    result = self;
    return result;
}
}   // namespace ns_BSTOptional_ShowRolloverParameters_operator_assign

// @f4 0x140ab3ee0
namespace ns_ShowRolloverParameters_operator_assign {
void BSFixedString_operator_assign(void* string, const void* other);  // the string's assignment

// src: reasoned name. A record of three BSFixedStrings, five flag bytes and a word.
struct ThreeStringRecord {
    void* first;     // 00 (a BSFixedString)
    void* second;    // 08 (a BSFixedString)
    void* third;     // 10 (a BSFixedString)
    uint8_t flag18;  // 18
    uint8_t flag19;  // 19
    uint8_t flag1a;  // 1a
    uint8_t flag1b;  // 1b
    uint8_t flag1c;  // 1c
    char pad1d[3];   // 1d
    uint32_t word20; // 20
};

// src: reasoned name (the record's copy assignment, written out). Assigns the three strings and copies the rest member by
// member; returns this.
ThreeStringRecord* ShowRolloverParameters_operator_assign(ThreeStringRecord* record, const ThreeStringRecord* other)
{
    BSFixedString_operator_assign(&record->first, &other->first);
    BSFixedString_operator_assign(&record->second, &other->second);
    BSFixedString_operator_assign(&record->third, &other->third);
    record->flag18 = other->flag18;
    record->flag19 = other->flag19;
    record->flag1a = other->flag1a;
    record->flag1b = other->flag1b;
    record->flag1c = other->flag1c;
    record->word20 = other->word20;
    return record;
}
}   // namespace ns_ShowRolloverParameters_operator_assign

// @f4 0x140ab4040
namespace ns_BSTEventSink_HUDRolloverStateEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDRolloverStateEvent;

// src: RTTI (BSTEventSink<HUDRolloverStateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDRolloverStateEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDRolloverStateEvent>::BSTEventSink_HUDRolloverStateEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDRolloverStateEvent_scalar_deleting_dtor

// @f4 0x140ab4090
namespace ns_BSTEventSink_MultiActivateUseRolloverEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MultiActivateUseRolloverEvent;

// src: RTTI (BSTEventSink<MultiActivateUseRolloverEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_MultiActivateUseRolloverEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<MultiActivateUseRolloverEvent>::BSTEventSink_MultiActivateUseRolloverEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_MultiActivateUseRolloverEvent_scalar_deleting_dtor

// @f4 0x140ab40e0
namespace ns_BSTValueEventSink_HUDRolloverStateEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSink_HUDRolloverStateEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSink_HUDRolloverStateEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSink_HUDRolloverStateEvent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTValueEventSink_HUDRolloverStateEvent_scalar_deleting_dtor

// @f4 0x140ab4140
namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (MultiActivateUseRolloverEvent): the event; its value is four bytes.
class MultiActivateUseRolloverEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<MultiActivateUseRolloverEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;  // the event's value source

void BSTEventSource_MultiActivateUseRolloverEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<MultiActivateUseRolloverEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent) {
        BSTEventSource_MultiActivateUseRolloverEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<MultiActivateUseRolloverEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<MultiActivateUseRolloverEvent>* BSTValueEventSink_MultiActivateUseRolloverEvent_scalar_deleting_dtor(BSTValueEventSink<MultiActivateUseRolloverEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<MultiActivateUseRolloverEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_scalar_deleting_dtor

// @f4 0x140ab41d0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDRolloverStateEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDRolloverStateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDRolloverStateEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDRolloverStateEvent

// @f4 0x140ab4240
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
class RolloverEventSource;
class RolloverEventListeners;
class MemoryManager;

extern RolloverEventSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_dtor(RolloverEventListeners* listeners);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* pointer, bool aligned);

// src: RTTI (MultiActivateUseRolloverEvent source) and the clearing of its global registration.
RolloverEventSource* DestroyMultiActivateRolloverSource(RolloverEventSource* source, uint32_t flags)
{
    unsigned char* storage = reinterpret_cast<unsigned char*>(source);
    BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_dtor(reinterpret_cast<RolloverEventListeners*>(storage + 0x10));
    *reinterpret_cast<const void* const**>(storage) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent = nullptr;

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, source, false);
    }
    return source;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab42b0
namespace ns_BSTGlobalEvent_EventSource_HUDRolloverStateEvent_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_HUDRolloverStateEvent_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_HUDRolloverStateEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_HUDRolloverStateEvent_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_HUDRolloverStateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDRolloverStateEvent_scalar_deleting_dtor

// @f4 0x140ab4320
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_MultiActivateUseRolloverEvent {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_MultiActivateUseRolloverEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfMultiActivateUseRolloverEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfMultiActivateUseRolloverEvent(void* object, uint32_t flags) {
    BSTEventSource_MultiActivateUseRolloverEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_MultiActivateUseRolloverEvent

// @f4 0x140ab4390
namespace ns_HUDRollover_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDRollover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDRollover_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDRollover_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_HUDRollover_scalar_deleting_dtor

// @f4 0x140ab43f0
namespace ns_ShowRolloverParameters_scalar_deleting_dtor {
struct ShowRolloverParameters;

struct ShowRolloverParameters
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* ShowRolloverParameters_scalar_deleting_dtor(ShowRolloverParameters* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m10);
    BSFixedString_dtor(&apArg1->m8);
    BSFixedString_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ShowRolloverParameters_scalar_deleting_dtor

// @f4 0x140ab4460  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HUDRolloverStateEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_HUDRolloverStateEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_HUDRolloverStateEvent

// @f4 0x140ab44c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_MultiActivateUseRolloverEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab4520  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_Add

// @f4 0x140ab4580  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_MultiActivateUseRolloverEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_MultiActivateUseRolloverEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_MultiActivateUseRolloverEvent

// @f4 0x140ab45e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDRolloverStateEvent {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDRolloverStateEvent

// @f4 0x140ab4620  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab4660  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDRolloverStateEvent {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDRolloverStateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDRolloverStateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDRolloverStateEvent

// @f4 0x140ab46a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_MultiActivateUseRolloverEvent {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMultiActivateUseRolloverEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMultiActivateUseRolloverEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_MultiActivateUseRolloverEvent

// @f4 0x140ab46e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HUDRolloverStateEvent {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HUDRolloverStateEvent

// @f4 0x140ab4710  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab4740  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDRolloverStateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HUDRolloverStateEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140ab4770  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_MultiActivateUseRolloverEvent {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMultiActivateUseRolloverEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_MultiActivateUseRolloverEvent

// @f4 0x140ab47a0  bscore/BSTOptional.h:187
namespace ns_BSTOptional_ShowRolloverParameters_ClearValue {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct OptionalThreeStringsF28 {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void BSTOptional_ShowRolloverParameters_ClearValue(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->third);
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_ShowRolloverParameters_ClearValue

// @f4 0x140ab48c0  bscore/BSTOptional.h:348
namespace ns_BSTOptional_ShowRolloverParameters_Create {
// src: reasoned name. An optional value constructed in place, with its flag at +0x28.
struct OptionalPlacedF28 {
    char value[0x28];  // 00
    bool present;       // 28
};

void ShowRolloverParameters_ctor_HUDRollover(OptionalPlacedF28* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_ShowRolloverParameters_Create(OptionalPlacedF28* optional)
{
    if (optional) {
        ShowRolloverParameters_ctor_HUDRollover(optional);
    }
    optional->present = true;
}
}   // namespace ns_BSTOptional_ShowRolloverParameters_Create

// @f4 0x140ab4980  bscore/BSTOptional.h:368
namespace ns_BSTOptional_ShowRolloverParameters_DestructValue {
// src: reasoned name. An optional value of three BSFixedStrings (flag at +0x28).
struct OptionalThreeStrings {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases the three
// strings (last first) and marks the optional empty.
void BSTOptional_ShowRolloverParameters_DestructValue(OptionalThreeStrings* optional)
{
    BSFixedString_dtor(&optional->third);
    BSFixedString_dtor(&optional->second);
    BSFixedString_dtor(&optional->first);
    optional->present = false;
}
}   // namespace ns_BSTOptional_ShowRolloverParameters_DestructValue

// @f4 0x140ab49c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDRolloverStateEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDRolloverStateEvent

// @f4 0x140ab49f0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab4a20  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDRolloverStateEvent {
// BSTGlobalEvent::EventSource<HUDRolloverStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceHUDRolloverStateEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDRolloverStateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDRolloverStateEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent_global->~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDRolloverStateEvent

// @f4 0x140ab4a50  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_MultiActivateUseRolloverEvent {
// BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent_global->~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab4a80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDRolloverStateEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDRolloverStateEvent

// @f4 0x140ab4ab0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab4ae0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDRolloverStateEvent {
// BSTGlobalEvent::EventSource<HUDRolloverStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceHUDRolloverStateEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>>>
struct BSTGlobalEvent_EventSourceHUDRolloverStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDRolloverStateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent_global->~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDRolloverStateEvent

// @f4 0x140ab4b10  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_MultiActivateUseRolloverEvent {
// BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>>>
struct BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent_global->~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_MultiActivateUseRolloverEvent

// @f4 0x140ab4b40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDRolloverStateEvent {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDRolloverStateEvent

// @f4 0x140ab4b70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_MultiActivateUseRolloverEvent {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab4ba0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_HUDRolloverStateEvent {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDRolloverStateEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDRolloverStateEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HUDRolloverStateEvent

// @f4 0x140ab4bd0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_MultiActivateUseRolloverEvent {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMultiActivateUseRolloverEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkMultiActivateUseRolloverEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_MultiActivateUseRolloverEvent

// @f4 0x140ab4c00  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDRolloverStateEvent_Notify

// @f4 0x140ab4f00  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_MultiActivateUseRolloverEvent_Notify

// @f4 0x140ab5240  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_HUDRolloverStateEvent_OnEventReceived {
// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class ShowRolloverParameters
{
public:
    static void* operator new(size_t, void* where) { return where; }
    ShowRolloverParameters(const ShowRolloverParameters& other) throw();
    ShowRolloverParameters& operator=(const ShowRolloverParameters& other) throw();
    ~ShowRolloverParameters() throw()
    {
    }

    BSFixedString first;        // 0x00
    BSFixedString second;       // 0x08
    BSFixedString third;        // 0x10
    char pad18[0x10];
};

struct BSTOptional_ShowRolloverParameters
{
    ShowRolloverParameters& Value() { return *(ShowRolloverParameters*)buffer; }

    void Assign(const BSTOptional_ShowRolloverParameters& other)
    {
        if (&other == this)
            return;
        if (other.hasValue)
        {
            if (hasValue)
                Value() = *(const ShowRolloverParameters*)other.buffer;
            else
            {
                new (buffer) ShowRolloverParameters(*(const ShowRolloverParameters*)other.buffer);
                hasValue = true;
            }
        }
        else if (hasValue)
        {
            Value().~ShowRolloverParameters();
            hasValue = false;
        }
    }

    char buffer[0x28];
    bool hasValue;              // 0x28
    char pad29[7];
};

class BSTValueEventSink_HUDRolloverStateEvent
{
public:
    virtual void Unk00();
    void OnEventReceived(const BSTOptional_ShowRolloverParameters& arRHS);

    BSTOptional_ShowRolloverParameters value;   // 0x08
    bool changed;                               // 0x38
    char pad39[7];
    BSSpinLock DataLock;                        // 0x40
};

// src: PC_PDB_2019 0x140ab5240
void BSTValueEventSink_HUDRolloverStateEvent::OnEventReceived(const BSTOptional_ShowRolloverParameters& arRHS)
{
    BSAutoLock lock(&DataLock);
    value.Assign(arRHS);
    changed = true;
}
}   // namespace ns_BSTValueEventSink_HUDRolloverStateEvent_OnEventReceived

// @f4 0x140ab5300  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (MultiActivateUseRolloverEvent): the event; its value is four bytes.
class MultiActivateUseRolloverEvent {
public:
    uint32_t value;
};

// src: reasoned name (BSTValueEventSink<MultiActivateUseRolloverEvent>, called from its ProcessEvent at 0x140ab53b0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_MultiActivateUseRolloverEvent_OnEventReceived(ValueEventSinkFields<MultiActivateUseRolloverEvent>* sink, const OptionalEventValue<MultiActivateUseRolloverEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_MultiActivateUseRolloverEvent_OnEventReceived

// @f4 0x140ab53a0  bscore/BSTValueEvent.h:210
void BSTValueEventSink_HUDRolloverStateEvent_OnEventReceived();

int BSTValueEventSink_HUDRolloverStateEvent_ProcessEvent()
{
    BSTValueEventSink_HUDRolloverStateEvent_OnEventReceived();
    return 0;
}

// @f4 0x140ab53b0  bscore/BSTValueEvent.h:210
// BSTValueEventSink_MultiActivateUseRolloverEvent_ProcessEvent: 16 bytes.
// src: disasm analysis
extern "C" void BSTValueEventSink_MultiActivateUseRolloverEvent_OnEventReceived(void);

int BSTValueEventSink_MultiActivateUseRolloverEvent_ProcessEvent(void)
{
    BSTValueEventSink_MultiActivateUseRolloverEvent_OnEventReceived();
    return 0;
}

// @f4 0x140ab53c0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDRolloverStateEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent_HUDRolloverStateEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDRolloverStateEvent

// @f4 0x140ab5400  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_MultiActivateUseRolloverEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class MultiActivateUseRolloverEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_MultiActivateUseRolloverEvent

// @f4 0x140ab5440  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDRolloverStateEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDRolloverStateEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDRolloverStateEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ProcessEvent

// @f4 0x140ab5480  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class MultiActivateUseRolloverEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ProcessEvent

// @f4 0x140ab56f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDRolloverStateEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_HUDRolloverStateEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_HUDRolloverStateEvent_RegisterSink

// @f4 0x140ab58a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_MultiActivateUseRolloverEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_MultiActivateUseRolloverEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_MultiActivateUseRolloverEvent_RegisterSink

// @f4 0x140ab5a50  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDRolloverStateEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140ab5ab0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_MultiActivateUseRolloverEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140ab5b10  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDRolloverStateEvent {
void BSTArray_RemoveFast_BSTEventSink_HUDRolloverStateEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDRolloverStateEvent

// @f4 0x140ab5b70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_MultiActivateUseRolloverEvent {
void BSTArray_RemoveFast_BSTEventSink_MultiActivateUseRolloverEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_MultiActivateUseRolloverEvent

// @f4 0x140ab5bd0  bscore/BSTOptional.h:242
namespace ns_BSTOptional_ShowRolloverParameters_SetValue {
// src: reasoned name. An optional value with its flag at +0x28.
struct OptionalAssignedF28 {
    char value[0x28];  // 00
    bool present;       // 28
};

void ShowRolloverParameters_operator_assign(OptionalAssignedF28* optional, const void* value);  // assigns over the held value
void ShowRolloverParameters_ctor_HUDRollover(OptionalAssignedF28* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_ShowRolloverParameters_SetValue(OptionalAssignedF28* optional, const void* arValue)
{
    if (optional->present) {
        ShowRolloverParameters_operator_assign(optional, arValue);
    } else {
        ShowRolloverParameters_ctor_HUDRollover(optional, arValue);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_ShowRolloverParameters_SetValue

// @f4 0x140ab5c10  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDRolloverStateEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_BSTEventSink_HUDRolloverStateEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_HUDRolloverStateEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSTEventSink_HUDRolloverStateEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_HUDRolloverStateEvent_UnregisterSink

// @f4 0x140ab5db0  bscore/bstevent.h:166
namespace ns_BSTEventSource_MultiActivateUseRolloverEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_MultiActivateUseRolloverEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_MultiActivateUseRolloverEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_MultiActivateUseRolloverEvent_UnregisterSink

// @f4 0x142a81410  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRollover {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRollover();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRollover() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRollover);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRollover

// @f4 0x142a81440  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDRollover()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a81450  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a814a0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRollover;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRollover()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRollover);
}

// @f4 0x142a814b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRollover {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRollover;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRollover()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRollover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRollover

// @f4 0x142a814c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDRollover[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDRollover()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDRollover, 0);
}

// @f4 0x142bcaf80
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRollover {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRollover()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDRollover

// @f4 0x142bcafe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRollover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRollover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDRollover

// @f4 0x142bcaff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRollover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRollover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDRollover
