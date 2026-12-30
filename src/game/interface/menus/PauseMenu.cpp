// Functions of game/interface/menus/PauseMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <windows.h>
#include "MemoryManager.h"
#include <string.h>
#include <stdint.h>
#include "shared/AllocatorStub.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSTSingletonImplicit.h"
#include "types/IMenu.h"
#include "types/BSInputDeviceManager.h"
#include "types/StartMenuBase.h"
#include "shared/Form.h"
#include "enums/BSContainer.h"
#include "enums/DifficultyLevel.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/UserEvents.h"
#include "shared/BGSSaveLoadManager.h"

// @f4 0x140b7e5c0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* PauseMenu_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140b7e5e0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool PauseMenu_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::PauseMenu_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140b7e620  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* PauseMenu_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140b7e630  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PauseMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PauseMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PauseMenu_lambda_3917b636_operator_call

// @f4 0x140b7e680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PauseMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PauseMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PauseMenu_lambda_4b841932_operator_call

// @f4 0x140b7ec60  game/interface/menus/PauseMenu.cpp:268
namespace ns_PauseMenu_dtor {
struct PauseMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct BSGFxShaderFXTarget;
struct Object11;
struct Object12;

struct PauseMenu
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x1e8];
    unsigned char m200;
    uint8_t pad201[0x27];
    Object12* pHelpTopicList__Myptr;
    Object11* pHelpPanelBrackets__Myptr;
    BSGFxShaderFXTarget* pHelpListBrackets__Myptr;
    Object9* pHelpText__Myptr;
    Object8* pHelpTitleText__Myptr;
    Object7* pHelpScrollUp__Myptr;
    Object6* pHelpScrollDown__Myptr;
    unsigned char RumbleLock;
    unsigned char HideScreen3D;
    unsigned char ModMenuShaderWasEnabled;
    unsigned char VATSWasEnabled;
    unsigned char VATSDepthTestMask;
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18;
    uint8_t pad20[0x190];
    int m1b0;
};

struct Object3
{
    uint8_t pad0[0x220];
    Object4* m220;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object5
{
    void* m0;
    volatile unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
};

struct Object6
{
    virtual void* vf0(int);
};

struct Object7
{
    virtual void* vf0(int);
};

struct Object8
{
    virtual void* vf0(int);
};

struct Object9
{
    virtual void* vf0(int);
};

struct BSGFxShaderFXTarget
{
    virtual void* vf0(int);
};

struct Object11
{
    virtual void* vf0(int);
};

struct Object12
{
    virtual void* vf0(int);
};

extern Object2* ImageSpaceManager_pInstance;
extern int BSGraphics_gState_TaaDisableCounter;
extern unsigned char PauseMenu_vftable_SWFToCodeFunctionHandler[];
extern unsigned char PauseMenu_vftable_BSInputEventUser[];
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern void* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;

void* VatsEffectControl_Enable(int, int);
void* BackgroundScreenModel_Hide(void*);
void* HUDMode_QPauseMode();
void* SendHUDMessage_PopHudMode(void*);
void StartMenuBase_dtor(void*);
void* PlayerCamera_SetAllowAutoVanityMode(void*, unsigned char);
void* Inventory3DManager_SetAllRenderingDisabled(int);
void* UISaveLoadManager_Shutdown(void*);
void* Rumble_AutoRumblePause_dtor(void*);
void* ControlMap_PopInputContext(void*, int);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, Object5*, void*);

void PauseMenu_dtor(PauseMenu* apThis)
{
    apThis->m0 = PauseMenu_vftable_SWFToCodeFunctionHandler;
    apThis->m10 = PauseMenu_vftable_BSInputEventUser;
    Inventory3DManager_SetAllRenderingDisabled(0);
    BackgroundScreenModel_Hide(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel);
    if (apThis->VATSWasEnabled != 0)
    {
        VatsEffectControl_Enable(0, apThis->VATSDepthTestMask);
    }
    if (apThis->ModMenuShaderWasEnabled != 0)
    {
        ImageSpaceManager_pInstance->m18->m220->m8 = 1;
    }
    --ImageSpaceManager_pInstance->m1b0;
    --BSGraphics_gState_TaaDisableCounter;
    PlayerCamera_SetAllowAutoVanityMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 1);
    if (BSTSingletonSDMBase_pinstanceS_UISaveLoadManager != 0)
    {
        UISaveLoadManager_Shutdown(BSTSingletonSDMBase_pinstanceS_UISaveLoadManager);
    }
    void* result6 = HUDMode_QPauseMode();
    SendHUDMessage_PopHudMode(result6);
    Object5* sub = (Object5*)&apThis->m200;
    uint8_t flags = (uint8_t)(sub->m8 >> 6);
    if ((flags & 1) != 0)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(sub->m0, sub, sub->m10);
        sub->m0 = 0;
    }
    sub->m8 = 0;
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_PAUSEMENU);
    Rumble_AutoRumblePause_dtor(&apThis->RumbleLock);
    if (apThis->pHelpScrollDown__Myptr != 0)
    {
        apThis->pHelpScrollDown__Myptr->vf0(1);
    }
    if (apThis->pHelpScrollUp__Myptr != 0)
    {
        apThis->pHelpScrollUp__Myptr->vf0(1);
    }
    if (apThis->pHelpTitleText__Myptr != 0)
    {
        apThis->pHelpTitleText__Myptr->vf0(1);
    }
    if (apThis->pHelpText__Myptr != 0)
    {
        apThis->pHelpText__Myptr->vf0(1);
    }
    if (apThis->pHelpListBrackets__Myptr != 0)
    {
        apThis->pHelpListBrackets__Myptr->vf0(1);
    }
    if (apThis->pHelpPanelBrackets__Myptr != 0)
    {
        apThis->pHelpPanelBrackets__Myptr->vf0(1);
    }
    if (apThis->pHelpTopicList__Myptr != 0)
    {
        apThis->pHelpTopicList__Myptr->vf0(1);
    }
    StartMenuBase_dtor(apThis);
}
}   // namespace ns_PauseMenu_dtor

// @f4 0x140b7f560  game/interface/menus/PauseMenu.cpp:304
namespace ns_PauseMenu_AdvanceMovie {
// src: reasoned name unknown; kept as the placeholder.

struct PauseMenu
{
    uint8_t unk00[0x265];
    uint8_t quitToMainMenu;  // +0x265
    uint8_t quitToDesktop;   // +0x266
};

void StartMenuBase_AdvanceMovie(PauseMenu* menu);
void BGSSaveLoadManager_QueueSaveLoadTask(void* manager, int mode);
void* InterfaceStrings_QMainMenu();
void* InterfaceStrings_QPauseMenu();
void BSUIMessageData_SendUIStringMessage(void* queue, int type, const void* arg);
void BSFixedString_ctor_char(void* str, const char* text);
int atexit_atonexit(void (*fn)());
void atexit_QQuitToDesktop_QuitToDesktopStr();

extern uint8_t nsPauseMenu_QueueSurvivalForceSave;
extern void* pSaveLoadManager;
extern uint32_t QQuitToDesktop_local_static_guard;   // init guard for the string below
extern void* QQuitToDesktop_QuitToDesktopStr;      // "QuitToDesktop" fixed string

void PauseMenu_AdvanceMovie(PauseMenu* menu)
{
    StartMenuBase_AdvanceMovie(menu);
    if (nsPauseMenu_QueueSurvivalForceSave) {
        BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager, BGSSaveLoadManager::QUEUED_FORCE_SAVE);
        nsPauseMenu_QueueSurvivalForceSave = 0;
    }
    if (menu->quitToMainMenu)
        BSUIMessageData_SendUIStringMessage(InterfaceStrings_QPauseMenu(), UIMT_USER_EVENT, InterfaceStrings_QMainMenu());
    if (menu->quitToDesktop) {
        uint32_t guard = QQuitToDesktop_local_static_guard;
        if (!(guard & 1)) {
            QQuitToDesktop_local_static_guard = guard | 1;
            BSFixedString_ctor_char(&QQuitToDesktop_QuitToDesktopStr, "QuitToDesktop");
            atexit_atonexit(atexit_QQuitToDesktop_QuitToDesktopStr);
        }
        BSUIMessageData_SendUIStringMessage(InterfaceStrings_QPauseMenu(), UIMT_USER_EVENT, &QQuitToDesktop_QuitToDesktopStr);
    }
}
}   // namespace ns_PauseMenu_AdvanceMovie

// @f4 0x140b7f630  game/interface/menus/PauseMenu.cpp:579
void StartMenuBase_MapCodeObjectFunctions(void*);
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void PauseMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PopulateHelpTopics", 0x35);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "RequestHelpTitle", 0x36);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "RequestHelpText", 0x37);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "DoQuicksave", 0x38);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onQuitToDesktopPress", 0x39);
    StartMenuBase_MapCodeObjectFunctions(apArg1);
}

// @f4 0x140b7f6c0  game/interface/menus/PauseMenu.cpp:592
namespace ns_PauseMenu_Call {

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Array = 9,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }

    __forceinline void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Hide = 3,
    kMessage_UserEvent = 6,
};

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The message queue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// A message that carries a string.  src: PC_PDB_2019 (class name)
class BSUIMessageData {
public:
    // src: PC_PDB_2019 (bound name)
    static void SendUIStringMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, const BSFixedString& text);
};

namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QPauseMenu();
    const BSFixedString& QMainMenu();
}
// src: PC_PDB_2019 (bound name)
const BSFixedString& QQuitToDesktop();

namespace Workshop {
    // src: PC_PDB_2019 (bound name)
    void ForceCloseWorkshop();
}

// Saves and loads games.  src: PC_PDB_2019 (class name)
class BGSSaveLoadManager {
public:
    // A task the manager runs on its own thread.  src: PC_PDB_2019 (enum name)
    enum QUEUED_TASK {
        kQuickSave = 8,  // src: reasoned (the pause menu queues it, then closes)
    };
    // src: PC_PDB_2019 (bound names)
    bool IsSavingAllowed() const;
    void QueueSaveLoadTask(QUEUED_TASK task);
};
// The save/load manager singleton.  src: reasoned
extern BGSSaveLoadManager* pSaveLoadManager;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};


// The menu the main menu and the pause menu share.  src: PC_PDB_2019 (class name)
class StartMenuBase : public IMenu {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void DoLoadGame(int index);
protected:
    // src: PC_PDB_2019 (bound name)
    void OnSaveLoadPress(Scaleform::GFx::Value& entry, unsigned char kind, bool confirmed);
};

// The pause menu.  src: PC_PDB_2019 (class name)
class PauseMenu : public StartMenuBase {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void DoLoadGame(int index);
protected:
    // src: PC_PDB_2019 (bound names)
    void DoSaveGame(int index);
    void PopulateHelpTopics(Scaleform::GFx::Value& topics);
    void GetHelpTitle(unsigned int index, Scaleform::GFx::Value* result);
    void GetHelpText(unsigned int index, Scaleform::GFx::Value* result);
};

// Handles a call from the pause menu's movie: the base menu's calls first, then the pause menu's own (close, quit,
// save, load, help pages, quick save, and whether the game is paused).
// src: PC_PDB_2019 0x140b7f6c0
void PauseMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    StartMenuBase::Call(params);
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0: {
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue->AddMessage(InterfaceStrings::QPauseMenu(), kMessage_Hide);
        }
        break;
    case 15:
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QPauseMenu(), kMessage_UserEvent, InterfaceStrings::QMainMenu());
        break;
    case 57:
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QPauseMenu(), kMessage_UserEvent, QQuitToDesktop());
        break;
    case 6:
    case 8:
        if (params.ArgCount == 2 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Array
            && params.pArgs[1].GetType() == Scaleform::GFx::Value::VT_UInt) {
            OnSaveLoadPress(params.pArgs[0], static_cast<unsigned char>(params.pArgs[1].GetUInt()), false);
        }
        break;
    case 9:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Int) {
            DoSaveGame(params.pArgs[0].GetInt());
        }
        break;
    case 11:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Int) {
            Workshop::ForceCloseWorkshop();
            DoLoadGame(params.pArgs[0].GetInt());
        }
        break;
    case 53:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Array) {
            PopulateHelpTopics(params.pArgs[0]);
        }
        break;
    case 54:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_UInt) {
            GetHelpTitle(params.pArgs[0].GetUInt(), params.pRetVal);
        }
        break;
    case 55:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_UInt) {
            GetHelpText(params.pArgs[0].GetUInt(), params.pRetVal);
        }
        break;
    case 56:
        if (pSaveLoadManager && pSaveLoadManager->IsSavingAllowed()) {
            pSaveLoadManager->QueueSaveLoadTask(BGSSaveLoadManager::kQuickSave);
        }
        {
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue->AddMessage(InterfaceStrings::QPauseMenu(), kMessage_Hide);
        }
        break;
    case 42:
        params.pRetVal->SetBoolean(true);
        break;
    }
}
}   // namespace ns_PauseMenu_Call

// @f4 0x140b7fce0  game/interface/menus/PauseMenu.cpp:687
namespace ns_PauseMenu_CheckIfSaveLoadPossible {
extern void* pSaveLoadManager;
extern void* pPlayer_2;
extern uint8_t bStroud_uValue_str;
extern uint32_t StartMenuBase_DLC_DataVersion;
extern uint8_t TESTrackedEvents_strSurvivalDenied;
extern __declspec(thread) uint32_t etMemContextS;

bool BGSSaveLoadManager_IsSavingAllowed(void*) throw();
int PlayerCharacter_GetDifficultyLevel(void*) throw();
bool BGSSaveLoadManager_IsLoadingAllowed(void*) throw();
bool BGSSaveLoadManager_HasSaveGames(void*) throw();
void MiscStatManager_QueryStat(void*, uint32_t*) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, uint64_t) throw();
void Scaleform_GFx_Value_ObjectInterface_Invoke(void*, uint64_t, void*, const char*, void*, uint64_t, bool) throw();
void Scaleform_GFx_Value_ObjectInterface_SetMember(void*, uint64_t, const char*, void*, bool) throw();

struct Value
{
    void* pObjectInterface;
    uint32_t type;
    union
    {
        uint64_t u64;
        bool BValue;
    } mValue;
    uint64_t pad_18;

    Value() throw() : pObjectInterface(0), type(0) {}
    Value(bool b) throw() : pObjectInterface(0), type(2) { mValue.BValue = b; }

    bool IsManagedValue() const throw()
    {
        return ((type >> 6) & 1) != 0;
    }

    void ReleaseManagedValue() throw()
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.u64);
        pObjectInterface = 0;
    }

    void Destroy() throw()
    {
        if (IsManagedValue())
        {
            ReleaseManagedValue();
        }
        type = 0;
    }

    void SetBoolean(bool b) throw()
    {
        if (IsManagedValue())
        {
            ReleaseManagedValue();
        }
        type = 2;
        mValue.BValue = b;
    }

    bool IsDisplayObject() const throw()
    {
        return (type & 0x8f) == 0xa;
    }

    void Invoke(const char* name, void* presult, const Value* pargs, uint64_t nargs) throw()
    {
        Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.u64, presult, name, (void*)pargs, nargs, IsDisplayObject());
    }

    void SetMember(const char* name, const Value& val) throw()
    {
        Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.u64, name, (void*)&val, IsDisplayObject());
    }
};

static inline void DestroyArray(Value* arr, int count) throw()
{
    Value* p = arr + count;
    int i = count - 1;
    do
    {
        --p;
        p->Destroy();
        --i;
    } while (i >= 0);
}

struct TlsGuard
{
    uint32_t prev;
    TlsGuard(uint32_t val) throw() : prev(etMemContextS) { etMemContextS = val; }
    ~TlsGuard() throw() { etMemContextS = prev; }
};

struct PauseMenu
{
    uint8_t pad[0x20];
    Value movie;

    void PauseMenu_CheckIfSaveLoadPossible();
};

void PauseMenu::PauseMenu_CheckIfSaveLoadPossible()
{
    Value params[2];
    params[0].SetBoolean(!BGSSaveLoadManager_IsSavingAllowed(pSaveLoadManager) || PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6);
    params[1].SetBoolean(!BGSSaveLoadManager_IsLoadingAllowed(pSaveLoadManager) || !BGSSaveLoadManager_HasSaveGames(pSaveLoadManager));

    {
        TlsGuard guard(0x42);

        movie.Invoke("afterSaveLoadCheck", 0, params, 2);

        if (bStroud_uValue_str != 0 && StartMenuBase_DLC_DataVersion >= 1)
        {
            uint32_t isurvivalDenied = 0;
            MiscStatManager_QueryStat(&TESTrackedEvents_strSurvivalDenied, &isurvivalDenied);
            Value val(isurvivalDenied == 0);
            movie.SetMember("isSurvivalAvailable", val);
            val.Destroy();
        }
    }

    DestroyArray(params, 2);
}
}   // namespace ns_PauseMenu_CheckIfSaveLoadPossible

// @f4 0x140b7fef0  game/interface/menus/PauseMenu.cpp:727
namespace ns_PauseMenu_DoLoadGame {
void UISaveLoadManager_LoadSavedGame(char*, uint32_t);
void IMenu_SetMenuCanBeVisible(char*, uint32_t);
extern char* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PauseMenu_DoLoadGame(char* self, int aiSaveIndex)
{
    *((self + 0x261)) = 0x0;
    IMenu_SetMenuCanBeVisible(self, 0);
    char* value2 = BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
    UISaveLoadManager_LoadSavedGame(value2, aiSaveIndex);
}
}   // namespace ns_PauseMenu_DoLoadGame

// @f4 0x140b7ff20  game/interface/menus/PauseMenu.cpp:707
namespace ns_PauseMenu_DoSaveGame {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
void UISaveLoadManager_SaveNewGame(unsigned __int64);
void UISaveLoadManager_OverwriteSave(unsigned __int64, unsigned int);
unsigned __int64 InterfaceStrings_QPauseMenu();
void UIMessageQueue_AddMessage(unsigned __int64, unsigned __int64, unsigned int);

void PauseMenu_DoSaveGame(void*, int aiSaveIndex)
{
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
	if (!(unsigned int)aiSaveIndex)
	{
	UISaveLoadManager_SaveNewGame(v0);
	}
	else
	{
	UISaveLoadManager_OverwriteSave(v0, (unsigned int)aiSaveIndex - 1);
	}
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
	unsigned __int64 pauseMenu = InterfaceStrings_QPauseMenu();
	UIMessageQueue_AddMessage(v1, pauseMenu, UIMT_HIDE);
}
}   // namespace ns_PauseMenu_DoSaveGame

// @f4 0x140b7ff70  game/interface/menus/PauseMenu.cpp:768
namespace ns_PauseMenu_QuitToMainMenu {
// Prints a shutdown banner.  src: STRING "SHUTDOWN CLEAN"
extern "C" void Main_SendUptimeEvent(const char* message);

// Runs the object's shutdown step.  src: reasoned name
extern "C" void IMenu_SetMenuCanBeVisible(void* object, uint32_t flags);

// Tests whether the streaming manager can flush its data.  src: reasoned name
extern "C" bool BGSSaveLoadManager_IsSavingAllowed(void* manager);

// Asks the streaming manager to flush the given flags.  src: reasoned name
extern "C" void BGSSaveLoadManager_QueueSaveLoadTask(void* manager, uint32_t flags);

// Returns the current thread token passed to the queue operation.  src: reasoned name
extern "C" void* InterfaceStrings_QPauseMenu();

// Queues work on the asynchronous task object.  src: reasoned name
extern "C" void UIMessageQueue_AddMessage(void* task, void* token, uint32_t priority);

// The shutdown banner string.  src: STRING "SHUTDOWN CLEAN"
extern "C" uint8_t bSaveGameOnQuitToMainMenu_uValue_str[];
extern "C" uint8_t StartMenuBase_QuittingToMainMenu[];
extern "C" uint8_t Main_bGameSystemsShouldUpdate[];
extern "C" uint8_t* pSaveLoadManager;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern "C" uint8_t* appMain;

// The object being shut down: a completion byte at 0x261.  src: reasoned name
struct ShutdownTarget {
    char pad00[0x261];
    uint8_t field261;  // 0x261
};

// Records the clean-shutdown banner, stops the object and flushes the streaming manager.  src: reasoned name
void PerformCleanShutdown(ShutdownTarget* self)
{
    Main_SendUptimeEvent("SHUTDOWN CLEAN");

    Main_bGameSystemsShouldUpdate[0] = 0;
    self->field261 = 0;
    IMenu_SetMenuCanBeVisible(self, 0);

    if (bSaveGameOnQuitToMainMenu_uValue_str[0] != 0 && pSaveLoadManager != NULL && BGSSaveLoadManager_IsSavingAllowed(pSaveLoadManager))
    {
        BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager, BGSSaveLoadManager::QUEUED_SAVE_AND_QUIT);
        void* task = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        void* token = InterfaceStrings_QPauseMenu();
        UIMessageQueue_AddMessage(task, token, UIMT_HIDE);
        StartMenuBase_QuittingToMainMenu[0] = 1;
        return;
    }

    appMain[0x25] = 1;
    StartMenuBase_QuittingToMainMenu[0] = 1;
}
}   // namespace ns_PauseMenu_QuitToMainMenu

// @f4 0x140b80290  game/interface/menus/PauseMenu.cpp:808
namespace ns_PauseMenu_PopulateHelpTopics {

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

namespace nsPauseMenu {
    class PopulateHelpFunctor {
    public:
        void* unk00;
        void* unk08;
        uint32_t unk10;

        BSContainer::ForEachResult operator()(TESForm* form);
    };
}

struct FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    TESForm** begin() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<TESForm**>(data);
    }
    TESForm** end() {
        if (size == 0) {
            return nullptr;
        }
        return reinterpret_cast<TESForm**>(data) + size;
    }
};

struct FormList {
    uint8_t pad00[0x20];
    FormArray forms;
};

class BGSDefaultObjectManager {
public:
    uint8_t pad00[0x20];
    FormList* objects[1];
};


extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern "C" bool BSInputDeviceManager_IsGamepadConnected(void*);

struct Value {
    uint64_t pad00;
    uint32_t flags08;
};

struct PauseMenu {
    uint8_t pad00[0x40];
    void* pUIMovie;
    void PopulateHelpTopics(Value* arg);
};

void PauseMenu::PopulateHelpTopics(Value* arHelpList) {
    int32_t objIdx = BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) ? 0xE5 : 0xE4;
    FormList* list = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[objIdx];
    if (list && (arHelpList->flags08 & 0x8F) == 9) {
        nsPauseMenu::PopulateHelpFunctor func;
        func.unk00 = pUIMovie;
        func.unk08 = arHelpList;
        func.unk10 = 0;
        TESForm** it = list->forms.begin();
        TESForm** end = list->forms.end();
        for (; it != end; ++it) {
            if (func(*it) == BSContainer::kAbort) {
                break;
            }
        }
    }
}
}   // namespace ns_PauseMenu_PopulateHelpTopics

// @f4 0x140b80350  game/interface/menus/PauseMenu.cpp:820
namespace ns_PauseMenu_GetHelpTitle {
namespace Scaleform { namespace GFx {
class Value {
public:
    enum ValueType { VT_String = 0x06 };
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* data) throw();
    };
    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion { double number; const char* pString; void* pData; } mValue;
    uint64_t DataAux;
};
} }

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager* mgr);

class TESFullName {
public:
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3();
    virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7();
    virtual const char* GetTitle();
};

class TESForm {
public:
    char pad00[0x20];
    TESFullName title;
};

class BGSListForm {
public:
    TESForm* GetItemAtFormListIndex(uint32_t auiIndex);
};

class BGSDefaultObjectManager {
public:
    char pad00[0x20];
    BGSListForm* lists[1];
    static BGSDefaultObjectManager& QInstance();
};



class PauseMenu : public StartMenuBase {
protected:
    void GetHelpTitle(uint32_t auiIndex, Scaleform::GFx::Value* apReturnVal);
};

// src: PC_PDB_2019 0x140b80350
void PauseMenu::GetHelpTitle(uint32_t auiIndex, Scaleform::GFx::Value* apReturnVal)
{
    int index = (BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) ? 1 : 0) + 0xe4;
    BGSListForm* list = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().lists[index];
    if (!list)
        return;
    TESForm* form = list->GetItemAtFormListIndex(auiIndex);
    if (!form)
        return;
    const char* text = form->title.GetTitle();
    if (apReturnVal->IsManagedValue()) {
        apReturnVal->pObjectInterface->ObjectRelease(apReturnVal, apReturnVal->mValue.pData);
        apReturnVal->pObjectInterface = 0;
    }
    apReturnVal->Type = Scaleform::GFx::Value::VT_String;
    apReturnVal->mValue.pString = text;
}
}   // namespace ns_PauseMenu_GetHelpTitle

// @f4 0x140b803f0  game/interface/menus/PauseMenu.cpp:834
struct Movie;
struct ListForm;

struct DefaultObjects
{
    uint8_t pad0[0x20];
    ListForm* items[1];
};

struct PauseMenu
{
    uint8_t pad0[0x40];
    Movie* movie;
    void GetHelpText(unsigned int auiIndex, void* apReturnVal);
};

extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
bool BSInputDeviceManager_IsGamepadConnected(void*);
DefaultObjects* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
Form* BGSListForm_GetItemAtFormListIndex(ListForm*, unsigned int);
void BSFixedString_ctor(void*);
unsigned int BGSMessage_GetConvertedDescription(Form*, void*);
const char* BSFixedString_QString(void*);
void UIUtils_CreateManagedString(Movie*, void*, const char*);
void BSFixedString_dtor(void*) throw();

void PauseMenu::GetHelpText(unsigned int auiIndex, void* apReturnVal)
{
    int idx = BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) ? 0xe5 : 0xe4;
    uint8_t* mgr = (uint8_t*)BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    ListForm* list = *(ListForm**)(mgr + (int64_t)idx * 8 + 0x20);
    if (list)
    {
        Form* form = BGSListForm_GetItemAtFormListIndex(list, auiIndex);
        if (form)
        {
            void* messtext[1];
            BSFixedString_ctor(messtext);
            BGSMessage_GetConvertedDescription(form, messtext);
            Movie* m = movie;
            UIUtils_CreateManagedString(m, apReturnVal, BSFixedString_QString(messtext));
            BSFixedString_dtor(messtext);
        }
    }
}

// @f4 0x140b804a0  game/interface/menus/PauseMenu.cpp:861
namespace ns_SetToSurvivalConfirm {
struct TBO_InstanceData
{
    virtual void unk00(int flags) = 0;

    long uiRefCount;
};

struct LocalState
{
    uint64_t unk00;
    TBO_InstanceData* ref;
};

struct HugeObject;

typedef void (*BigVtableFunc)(HugeObject*, LocalState*);

struct HugeObject
{
    BigVtableFunc* unk00;
};

struct TargetObject
{
    virtual void unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual void ReadSetting();
    virtual bool Open(bool flag);
    virtual void Close();
    virtual void ReadSettingsFromProfile();
    virtual void WriteSettings();

    char buffer[0x104];
};

extern "C" HugeObject* pPlayer_2;
extern "C" uint8_t nsPauseMenu_QueueSurvivalForceSave;
extern "C" TargetObject* SettingT_INIPrefSettingCollection_pCollection;

extern "C" void PlayerCharacter_SetDifficultyLevel(HugeObject*, uint32_t, uint32_t, uint8_t);
extern "C" void BGSObjectInstance_ctor_TESForm(LocalState*, uint32_t, uint32_t);
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void* InterfaceStrings_QRefreshMenu();
extern "C" void* InterfaceStrings_QPauseMenu();
extern "C" void BSUIMessageData_SendUIStringMessage(void*, uint32_t, void*);

void SetToSurvivalConfirm(uint8_t acButtonPressed)
{
    if (acButtonPressed == 1)
    {
        PlayerCharacter_SetDifficultyLevel(pPlayer_2, DIFFICULTY_TRUE_SURVIVAL, 0, acButtonPressed);

        LocalState local;
        BGSObjectInstance_ctor_TESForm(&local, 0, 0);
        pPlayer_2->unk00[0x960 / 8](pPlayer_2, &local);

        TBO_InstanceData* ref = local.ref;
        if (ref != 0 && _InterlockedDecrement(&ref->uiRefCount) == 0)
            ref->unk00(1);

        nsPauseMenu_QueueSurvivalForceSave = 1;

        void* firstResult = InterfaceStrings_QRefreshMenu();
        BSUIMessageData_SendUIStringMessage(InterfaceStrings_QPauseMenu(), UIMT_UPDATE, firstResult);
    }

    SettingT_INIPrefSettingCollection_InitCollection();
    TargetObject* oldObj = SettingT_INIPrefSettingCollection_pCollection;
    SettingT_INIPrefSettingCollection_InitCollection();
    char* source = &oldObj->buffer[0];
    TargetObject* newObj = SettingT_INIPrefSettingCollection_pCollection;

    if (source != 0)
    {
        char* destination = &newObj->buffer[0];
        if (source != destination)
            strcpy_s(destination, 0x104, source);
    }
    else
    {
        newObj->buffer[0] = 0;
    }

    if (!newObj->Open(true))
        return;

    newObj->WriteSettings();
    return newObj->Close();
}
}   // namespace ns_SetToSurvivalConfirm

// @f4 0x140b805a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PauseMenu_lambda_e13a1ee2_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PauseMenu_lambda_e13a1ee2_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PauseMenu_lambda_e13a1ee2_operator_call

// @f4 0x140b80620  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PauseMenu_lambda_18b7d32f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PauseMenu_lambda_18b7d32f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PauseMenu_lambda_18b7d32f_operator_call

// @f4 0x140b806a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PauseMenu_lambda_b2b5d316_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PauseMenu_lambda_b2b5d316_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PauseMenu_lambda_b2b5d316_operator_call

// @f4 0x140b80720  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PauseMenu_lambda_915b11d6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool PauseMenu_lambda_915b11d6_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PauseMenu_lambda_915b11d6_operator_call

// @f4 0x140b807a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PauseMenu_lambda_72221f39_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool PauseMenu_lambda_72221f39_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PauseMenu_lambda_72221f39_operator_call

// @f4 0x140b80830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PauseMenu_lambda_2bb5805a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PauseMenu_lambda_2bb5805a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PauseMenu_lambda_2bb5805a_operator_call

// @f4 0x140b80850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PauseMenu_lambda_2bb5805a_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PauseMenu_lambda_2bb5805a_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PauseMenu_lambda_2bb5805a_helper_func_cdecl

// @f4 0x140b808a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PauseMenu_lambda_34ce40a1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PauseMenu_lambda_34ce40a1_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PauseMenu_lambda_34ce40a1_operator_call

// @f4 0x140b808f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PauseMenu_lambda_34ce40a1_helper_func_cdecl {
// Streamed resource entry; the load state is in bits 28-30 of a word other threads update.
struct ResourceEntry
{
    uint8_t pad00[0xc];
    volatile uint32_t stateFlags;  // 0x0c

    uint32_t GetState() const { return stateFlags & 0x70000000; }
};

struct ResourceQueue;

// Resource manager; its pending queue is at 0x100.
struct ResourceManager
{
    uint8_t pad000[0x100];
    uint8_t pendingQueue[8];  // 0x100
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* queue, ResourceEntry* entry);

// Visitor: requeues entries whose state is 1 or 2; always continues.
bool PauseMenu_lambda_34ce40a1_helper_func_cdecl(ResourceEntry** aHandle)
{
    ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    ResourceEntry* entry = *aHandle;
    uint32_t state = entry->GetState();
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pendingQueue, entry);
        state = entry->GetState();  // re-read after queuing
    }
    return true;
}
}   // namespace ns_PauseMenu_lambda_34ce40a1_helper_func_cdecl

// @f4 0x140b80950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PauseMenu_lambda_c2b34ffc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PauseMenu_lambda_c2b34ffc_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PauseMenu_lambda_c2b34ffc_operator_call

// @f4 0x140b809a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PauseMenu_lambda_c2b34ffc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PauseMenu_lambda_c2b34ffc_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PauseMenu_lambda_c2b34ffc_helper_func_cdecl

// @f4 0x140b80a00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PauseMenu_lambda_b5c3790d_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool PauseMenu_lambda_b5c3790d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PauseMenu_lambda_b5c3790d_operator_call

// @f4 0x140b80a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PauseMenu_lambda_b5c3790d_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PauseMenu_lambda_b5c3790d_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PauseMenu_lambda_b5c3790d_helper_func_cdecl

// @f4 0x140b80a50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PauseMenu_lambda_213a5019_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool PauseMenu_lambda_213a5019_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PauseMenu_lambda_213a5019_operator_call

// @f4 0x140b80a70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PauseMenu_lambda_213a5019_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PauseMenu_lambda_213a5019_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PauseMenu_lambda_213a5019_helper_func_cdecl

// @f4 0x140b80c70  shared/tesforms/gameplay/BGSListForm.h:64
namespace ns_BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor {
struct Entry;
struct Visitor;

uint32_t nsPauseMenu_PopulateHelpFunctor_operator_call(Visitor* visitor, Entry* entry);

struct BGSListForm
{
    void BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor(Visitor* visitor);

    uint8_t               unk00[0x20];
    BSTArrayHeapAllocator entries;    // 0x20, Entry*
    BSTArrayBase          entryCount; // 0x30
};

// Hands each entry to the visitor in turn, stopping at the first one it rejects.
void BGSListForm::BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor(Visitor* arFunc)
{
    Entry** it = entryCount.size == 0 ? NULL : (Entry**)entries.data;
    Entry** end = entryCount.size == 0 ? NULL : (Entry**)entries.data + entryCount.size;
    for (; it != end; ++it)
    {
        if (!nsPauseMenu_PopulateHelpFunctor_operator_call(arFunc, *it))
        {
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_nsPauseMenu_PopulateHelpFunctor

// @f4 0x140b80cf0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_25 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_25(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_25

// @f4 0x140b80db0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_33 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_33(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_33

// @f4 0x140b80e70  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_43 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_43(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_43

// @f4 0x140b80f30  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_45 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_45(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_45

// @f4 0x140b80ff0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_48 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_48(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_48

// @f4 0x140b810b0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_55 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_55(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_55

// @f4 0x140b81180  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_PauseMenu_g_pPauseMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PauseMenu creator with the UI, creating the UI on first use.  src: STRING "PauseMenu"
Registration* TMenuFactory_PauseMenu_g_pPauseMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PauseMenu", TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_PauseMenu_g_pPauseMenuNameA_ctor

// @f4 0x140b81210  bsmenu/BSUIMessageData.h:38
namespace ns_BSUIMessageData_ctor {
void BSFixedString_ctor(char*);
void UIMessage_ctor(char*);
extern char BSUIMessageData_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSUIMessageData_ctor(char* self)
{
    UIMessage_ctor(self);
    *reinterpret_cast<char**>((self + 0x18)) = 0;
    *reinterpret_cast<char**>(self) = BSUIMessageData_vftable;
    BSFixedString_ctor((self + 0x20));
    *reinterpret_cast<uint32_t*>((self + 0x28)) = 0x0;
    return self;
}
}   // namespace ns_BSUIMessageData_ctor

// @f4 0x140b81310  bsmenu/BSUIMessageData.h:39
namespace ns_BSUIMessageData_dtor {
struct BSUIMessageData;
struct Type1_18;

class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct BSUIMessageData
{
	void** pVtable;
	char pad08[0x10];
	Type1_18* pString;
	BSFixedString FixedString;
};

struct Type1_18
{
	unsigned __int64 u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSUIMessageData_vftable[];
extern void* IUIMessageData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void UIMessage_dtor(BSUIMessageData*);

void BSUIMessageData_dtor(BSUIMessageData* apThis)
{
	Type1_18* p182 = apThis->pString;
	apThis->pVtable = BSUIMessageData_vftable;
	if (p182)
	{
	unsigned __int64 v1 = p182->u0;
	if (v1)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v1, false);
	p182->u0 = 0;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(p182, false);
	}
	apThis->FixedString.~BSFixedString();
	apThis->pVtable = IUIMessageData_vftable;
	UIMessage_dtor(apThis);
}
}   // namespace ns_BSUIMessageData_dtor

// @f4 0x140b81450  game/interface/menus/PauseMenu.cpp:881
namespace ns_ExitSurvivalModeCallback_operator_call {
// The game-side manager reached through a global.  src: reasoned name
struct PlayerCharacter {
    virtual void m0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void m5();
    virtual void m6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void m50();
    virtual void m51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void m76();
    virtual void m77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void m112();
    virtual void m113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void m139();
    virtual void m140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void m161();
    virtual void m162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void m179();
    virtual void m180();
    virtual void m181();
    virtual void m182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual void IsInCombat();
    virtual void UpdateCombat();
    virtual void StopCombat();
    virtual void GetUsesAttackPercents();
    virtual void GetPowerAttackPercent();
    virtual void WeaponSwingCallBack();
    virtual void SetActorStartingPosition();
    virtual void SetLifeState();
    virtual void HasBeenAttacked();
    virtual void SetBeenAttacked();
    virtual void UseSkill();
    virtual void IsAtPoint();
    virtual void IsInFaction();
    virtual void HasPerkEntries();
    virtual void ForEachPerkEntry();
    virtual void ApplyPerksFromBase();
    virtual void StartPowerAttackCoolDown();
    virtual void IsPowerAttackCoolingDown();
    virtual void HandleHealthDamage();
    virtual void QSpeakingDone();
    virtual void SetSpeakingDone();
    virtual void CalculateLOSLocation();
    virtual void CreateMovementController();
    virtual void ShouldPivotToFaceCamera();
    virtual void GetSpeakingAnimArchType();
    virtual void KillImpl();
    virtual void DoReparentWeapon();
    virtual void DrinkPotion();
    virtual void CheckCast();
    virtual void CheckTempModifiers();
    virtual void SetLastRiddenMount();
    virtual void QLastRiddenMount();
    virtual void CalculateCachedOwnerIsUndead();
    virtual void CalculateCachedOwnerIsNPC();
    virtual void SetSneaking();
    virtual void ResetHavokPhysics();
    virtual void ShouldDoCharacterUpdate();
    virtual void GetAnimationCanBeInterpolated();
    virtual void GetResponseString();
    virtual void ModifyMovementData();
    virtual void UpdateCombatControllerSettings();
    virtual void UpdateFadeSettings();
    virtual void ComputeMotionFeedbackSpeedAndDirection();
    virtual void UpdateFeedbackGraphSpeedAndDirection();
    virtual void UpdateActor3DPosition();
    virtual void PrecacheData();
    virtual void Call(void* arg);   // +0x960
};

// A refcounted engine object with a releasing virtual slot.  src: reasoned name
struct TBO_InstanceData {
    virtual void Release(int arg);
};

// The 16-byte smart pointer built on the stack.  src: reasoned name
struct Local {
    void* field0;         // +0x00
    TBO_InstanceData* field8;   // +0x08
};

// The INI preference collection singleton.  src: RTTI
struct INIPrefSettingCollection {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual bool Check(bool flag);   // +0x28
    virtual void Commit();           // +0x30
    virtual void s7();
    virtual void Prepare();          // +0x40

    char m_name[0x104];              // +0x08
};

extern "C" PlayerCharacter* pPlayer_2;
extern "C" char TESTrackedEvents_strSurvivalDenied[];
extern "C" INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;

extern "C" void* SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void PlayerCharacter_SetDifficultyLevel(void* manager, int id, int unk, bool flag);
extern "C" void MiscStatManager_SetVal(void* data, int value);
extern "C" void* InterfaceStrings_QRefreshMenu();
extern "C" void* InterfaceStrings_QPauseMenu();
extern "C" void BSUIMessageData_SendUIStringMessage(void* first, int second, void* third);
extern "C" void BGSObjectInstance_ctor_TESForm(void* out, void* a, void* b);

// Leaves survival mode: refreshes the menus, applies the INI name and commits.
// src: reasoned name
void ExitSurvivalModeCallback_operator_call(void* self, bool acButtonPressed)
{
    if (acButtonPressed == true) {
        PlayerCharacter_SetDifficultyLevel(pPlayer_2, *((int*)((char*)self + 0x10)), 0, acButtonPressed);
        MiscStatManager_SetVal(TESTrackedEvents_strSurvivalDenied, 1);

        void* first = InterfaceStrings_QRefreshMenu();
        void* second = InterfaceStrings_QPauseMenu();
        BSUIMessageData_SendUIStringMessage(second, UIMT_UPDATE, first);

        Local local;
        BGSObjectInstance_ctor_TESForm(&local, 0, 0);
        pPlayer_2->Call(&local);

        TBO_InstanceData* ref = local.field8;
        if (ref != NULL) {
            if (_InterlockedDecrement((long*)((char*)ref + 8)) == 0)
                ref->Release(1);
        }
    }

    SettingT_INIPrefSettingCollection_InitCollection();
    INIPrefSettingCollection* a = SettingT_INIPrefSettingCollection_pCollection;
    SettingT_INIPrefSettingCollection_InitCollection();
    char* src = a->m_name;
    INIPrefSettingCollection* ini = SettingT_INIPrefSettingCollection_pCollection;
    if (src != NULL) {
        if (src != ini->m_name)
            strcpy_s(ini->m_name, 0x104, src);
    } else {
        ini->m_name[0] = 0;
    }

    if (ini->Check(true)) {
        ini->Prepare();
        ini->Commit();
    }
}
}   // namespace ns_ExitSurvivalModeCallback_operator_call

// @f4 0x140b81550  game/interface/menus/PauseMenu.cpp:152
namespace ns_NoExitSaveQuitConfirmCallBack_operator_call {
uint64_t InterfaceStrings_QMainMenu();
uint64_t InterfaceStrings_QPauseMenu();
uint64_t BSUIMessageData_SendUIStringMessage(uint64_t, uint32_t, uint64_t);

extern uint8_t bQuitConfirmed;

void NoExitSaveQuitConfirmCallBack_operator_call(uint64_t arg1, uint64_t acButtonPressed)
{
    if (!(static_cast<uint8_t>(acButtonPressed) != 0)) {
        bQuitConfirmed = 1;
        const uint64_t callResult201 = InterfaceStrings_QMainMenu();
        const uint64_t callResult281 = InterfaceStrings_QPauseMenu();
        BSUIMessageData_SendUIStringMessage(callResult281, UIMT_USER_EVENT, callResult201);
    } else {
        const uint8_t value581 = bQuitConfirmed;
        bQuitConfirmed = static_cast<uint8_t>((static_cast<uint8_t>(acButtonPressed) == 1) ? 0 : static_cast<uint32_t>(value581));
    }
}
}   // namespace ns_NoExitSaveQuitConfirmCallBack_operator_call

// @f4 0x140b815b0  game/interface/menus/PauseMenu.cpp:172
extern int QQuitToDesktop_local_static_guard;
extern unsigned char bQuitConfirmed;
extern unsigned char QQuitToDesktop_QuitToDesktopStr[];
void* BSFixedString_ctor_char(void*, const char*);
void* InterfaceStrings_QPauseMenu();
int BSUIMessageData_SendUIStringMessage(void*, int, void*);
void* atexit_atonexit(void (*)());
void atexit_QQuitToDesktop_QuitToDesktopStr();

void NoExitSaveQuitToDesktopConfirmCallBack_operator_call(void* apArg1, unsigned char apArg2)
{
    if (apArg2 == 0)
    {
        bQuitConfirmed = 1;
        if ((QQuitToDesktop_local_static_guard & 1) == 0)
        {
            QQuitToDesktop_local_static_guard = QQuitToDesktop_local_static_guard | 1;
            BSFixedString_ctor_char(QQuitToDesktop_QuitToDesktopStr, "QuitToDesktop");
            atexit_atonexit(atexit_QQuitToDesktop_QuitToDesktopStr);
        }
        void* result3 = InterfaceStrings_QPauseMenu();
        BSUIMessageData_SendUIStringMessage(result3, UIMT_USER_EVENT, QQuitToDesktop_QuitToDesktopStr); return;
    }
    bQuitConfirmed = (apArg2 == 1 ? 0 : bQuitConfirmed);
}

// @f4 0x140b81630  game/interface/menus/PauseMenu.cpp:93
namespace ns_nsPauseMenu_PopulateHelpFunctor_operator_call {
namespace detail {
template <class Char, bool Flag>
class BSFixedString {
public:
    const Char* data;
};
}

struct MenuMovie;

struct Value {
    void* objectInterface;
    uint32_t type;
    union {
        const char* stringValue;
        uint32_t uintValue;
        uint64_t mValue;
    };
    uint64_t DataAux;

    bool IsManaged() const { return (type >> 6) & 1; }
    Value() : objectInterface(0), type(0) {}
    explicit Value(const char* text) : objectInterface(0), type(6) { stringValue = text; }
    explicit Value(uint32_t number) : objectInterface(0), type(4) { uintValue = number; }
};
struct ValueArray {
    void* arrayInterface;
    uint64_t field_08;
    uint64_t arrayData;
};

struct ListEntry {
    uint8_t field_00[0x70];
    detail::BSFixedString<char, true> text;
};

struct ListBuilder {
    MenuMovie* movie;
    ValueArray* items;
    uint32_t nextIndex;
};

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);
void Scaleform_GFx_Movie_CreateObject(MenuMovie* movie, Value* result, const char* className, const Value* args, uint32_t argCount);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* objectInterface, uint64_t data, const char* name, const Value* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, Value* value, uint64_t data);
void Scaleform_GFx_Value_ObjectInterface_PushBack(void* arrayInterface, uint64_t arrayData, const Value* value);

int nsPauseMenu_PopulateHelpFunctor_operator_call(ListBuilder* builder, ListEntry* apForm)
{
    Value newTopic;
    Scaleform_GFx_Movie_CreateObject(builder->movie, &newTopic, 0, 0, 0);

    {
        Value value(GetTextAfterLocalizationId(apForm->text));
        Scaleform_GFx_Value_ObjectInterface_SetMember(newTopic.objectInterface, newTopic.mValue, "text", &value, (newTopic.type & 0x8f) == 0xa);
        if (value.IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.mValue);
        }
    }
    {
        Value value(builder->nextIndex++);
        Scaleform_GFx_Value_ObjectInterface_SetMember(newTopic.objectInterface, newTopic.mValue, "index", &value, (newTopic.type & 0x8f) == 0xa);
        if (value.IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.mValue);
        }
    }

    Scaleform_GFx_Value_ObjectInterface_PushBack(builder->items->arrayInterface, builder->items->arrayData, &newTopic);
    if (newTopic.IsManaged()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(newTopic.objectInterface, &newTopic, newTopic.mValue);
    }
    return BSContainer::Continue;
}
}   // namespace ns_nsPauseMenu_PopulateHelpFunctor_operator_call

// @f4 0x140b81770  game/interface/menus/PauseMenu.cpp:121
namespace ns_nsPauseMenu_UserDisengagedCallback_operator_call {
struct Result0;

struct Result0
{
	char pad00[0xe4];
	unsigned char ue4;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
Result0* BSSystemUtility_QInstance();
unsigned __int64 InterfaceStrings_QPauseMenu();
unsigned char UI_GetMenuOpen_BSFixedString(unsigned __int64, unsigned __int64);
void PauseMenu_TogglePauseMenu();
unsigned __int64 InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringMessage(unsigned __int64, unsigned int, unsigned __int64);

void nsPauseMenu_UserDisengagedCallback_operator_call()
{
	Result0* instance = BSSystemUtility_QInstance();
	instance->ue4 = 0;
	Result0* v0 = instance;
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 pauseMenu = InterfaceStrings_QPauseMenu();
	unsigned __int64 v2 = pauseMenu;
	unsigned __int64 v3 = v2;
	unsigned char bSFixedString = UI_GetMenuOpen_BSFixedString(v1, v3);
	if (!(unsigned char)bSFixedString)
	{
	PauseMenu_TogglePauseMenu();
	}
	unsigned __int64 mainMenu = InterfaceStrings_QMainMenu();
	unsigned __int64 v4 = mainMenu;
	unsigned __int64 v5 = v4;
	unsigned __int64 pauseMenu2 = InterfaceStrings_QPauseMenu();
	BSUIMessageData_SendUIStringMessage(pauseMenu2, UIMT_USER_EVENT, v4);
}
}   // namespace ns_nsPauseMenu_UserDisengagedCallback_operator_call

// @f4 0x140b817d0
namespace ns_BSUIMessageData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSUIMessageData;

void BSUIMessageData_dtor(BSUIMessageData* object);  // BSUIMessageData's destructor

// src: RTTI (slot 0 of BSUIMessageData's vtable, .?AVBSUIMessageData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSUIMessageData* object, unsigned int flags)
{
    BSUIMessageData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSUIMessageData_scalar_deleting_dtor

// @f4 0x140b81830
namespace ns_ExitSurvivalModeCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVExitSurvivalModeCallback@?A0x938425d2@@; in an anonymous namespace in the original)
class ExitSurvivalModeCallback : public IMessageBoxCallback {
public:
    virtual ~ExitSurvivalModeCallback() {}
};

// src: RTTI (slot 0 of ExitSurvivalModeCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ExitSurvivalModeCallback* object, unsigned int flags)
{
    object->ExitSurvivalModeCallback::~ExitSurvivalModeCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ExitSurvivalModeCallback_scalar_deleting_dtor

// @f4 0x140b81880
namespace ns_NoExitSaveQuitConfirmCallBack_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVNoExitSaveQuitConfirmCallBack@?A0x938425d2@@; in an anonymous namespace in the original)
class NoExitSaveQuitConfirmCallBack : public IMessageBoxCallback {
public:
    virtual ~NoExitSaveQuitConfirmCallBack() {}
};

// src: RTTI (slot 0 of NoExitSaveQuitConfirmCallBack's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NoExitSaveQuitConfirmCallBack* object, unsigned int flags)
{
    object->NoExitSaveQuitConfirmCallBack::~NoExitSaveQuitConfirmCallBack();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NoExitSaveQuitConfirmCallBack_scalar_deleting_dtor

// @f4 0x140b818d0
namespace ns_NoExitSaveQuitToDesktopConfirmCallBack_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVNoExitSaveQuitToDesktopConfirmCallBack@?A0x938425d2@@; in an anonymous namespace in the original)
class NoExitSaveQuitToDesktopConfirmCallBack : public IMessageBoxCallback {
public:
    virtual ~NoExitSaveQuitToDesktopConfirmCallBack() {}
};

// src: RTTI (slot 0 of NoExitSaveQuitToDesktopConfirmCallBack's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NoExitSaveQuitToDesktopConfirmCallBack* object, unsigned int flags)
{
    object->NoExitSaveQuitToDesktopConfirmCallBack::~NoExitSaveQuitToDesktopConfirmCallBack();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NoExitSaveQuitToDesktopConfirmCallBack_scalar_deleting_dtor

// @f4 0x140b81920
namespace ns_PauseMenu_scalar_deleting_dtor {
extern "C" void PauseMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct PauseMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *PauseMenu_scalar_deleting_dtor(unsigned int flag);
};

void *PauseMenu::PauseMenu_scalar_deleting_dtor(unsigned int flag)
{
    PauseMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_PauseMenu_scalar_deleting_dtor

// @f4 0x140b81960
namespace ns_nsPauseMenu_UserDisengagedCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVUserDisengagedCallback@nsPauseMenu@@)
namespace nsPauseMenu {
    class UserDisengagedCallback : public IMessageBoxCallback {
    public:
        virtual ~UserDisengagedCallback() {}
    };
}

// src: RTTI (slot 0 of nsPauseMenu::UserDisengagedCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsPauseMenu::UserDisengagedCallback* object, unsigned int flags)
{
    object->nsPauseMenu::UserDisengagedCallback::~UserDisengagedCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsPauseMenu_UserDisengagedCallback_scalar_deleting_dtor

// @f4 0x140b81b10  game/interface/menus/PauseMenu.cpp:76
namespace ns_QQuitToDesktop {
extern char QQuitToDesktop_QuitToDesktopStr;
extern uint32_t QQuitToDesktop_local_static_guard;
extern char atexit_QQuitToDesktop_QuitToDesktopStr_address;
extern void BSFixedString_ctor_char(void*, const char*);
extern void atexit_atonexit(void*);

void* QQuitToDesktop()
{
    uint32_t fl = QQuitToDesktop_local_static_guard;
    if ((fl & 1) == 0) {
        fl |= 1;
        QQuitToDesktop_local_static_guard = fl;
        BSFixedString_ctor_char(&QQuitToDesktop_QuitToDesktopStr, "QuitToDesktop");
        atexit_atonexit(&atexit_QQuitToDesktop_QuitToDesktopStr_address);
    }
    return &QQuitToDesktop_QuitToDesktopStr;
}
}   // namespace ns_QQuitToDesktop

// @f4 0x140b81bc0  game/ai/PlayerCharacter.h:966
void PlayerCharacter_TogglePlayingTimeFreezing(uint64_t self, uint8_t freeze)
{
    const uint8_t value101 = *reinterpret_cast<const uint8_t*>(self + 0xe02);
    if (!((value101 & 0x20) != 0)) {
        const uint64_t callResult251 = GetTickCount64();
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(self + 0xc08);
        *reinterpret_cast<uint64_t*>(self + 0xc10) = (*reinterpret_cast<const uint64_t*>(self + 0xc10) + (callResult251 - value311));
    }
    const uint8_t value451 = *reinterpret_cast<const uint8_t*>(self + 0xe02);
    if (!((value451 & 0x20) != 0)) {
        const uint64_t callResult541 = GetTickCount64();
        *reinterpret_cast<uint64_t*>(self + 0xc08) = callResult541;
    }
    *reinterpret_cast<uint8_t*>(self + 0xe02) = (*reinterpret_cast<const uint8_t*>(self + 0xe02) & 0xdf);
    *reinterpret_cast<uint8_t*>(self + 0xe02) = (*reinterpret_cast<const uint8_t*>(self + 0xe02) | static_cast<uint8_t>(((((static_cast<uint64_t>(static_cast<uint32_t>(freeze)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(static_cast<uint32_t>(freeze)) & 1)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(freeze)) & 0xffffffffffffff00ULL) | (static_cast<uint8_t>(static_cast<uint32_t>(freeze)) & 1))) << 5))));
    const uint8_t value891 = *reinterpret_cast<const uint8_t*>(self + 0xe02);
    if (!((value891 & 0x20) != 0)) {
        const uint64_t callResult981 = GetTickCount64();
        *reinterpret_cast<uint64_t*>(self + 0xc08) = callResult981;
    }
}

// @f4 0x142a868c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu

// @f4 0x142a868f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PauseMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a86900  bsresource/BSResourceEntryDB.h:534
// A row-major 3x4 transform matrix: three rows of four floats, with the
// rotation in the first three columns and the translation in the fourth.
// src: reasoned name (48 bytes read and copied as twelve floats by its users)
struct Matrix34 {
    union {
        float m[3][4];
        uint64_t words[6];   // the same storage as two floats per 64-bit word
    };
};

// The shared transform that this engine path resets.
extern "C" Matrix34 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the matrix to the identity transform.
void init_Scaleform_Render_Matrix3x4_float_Identity_PauseMenu()
{
    Scaleform_Render_Matrix3x4_float_Identity.words[0] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.words[1] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.words[2] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.words[3] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.words[4] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.words[5] = 0;
    Scaleform_Render_Matrix3x4_float_Identity.m[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.m[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.m[2][2] = 1.0f;
}

// @f4 0x142a86950  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu

// @f4 0x142a86960  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu

// @f4 0x142a86970  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu

// @f4 0x142a86980  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu

// @f4 0x142a86990  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu

// @f4 0x142a869a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PauseMenu {
extern float DEG_1_PauseMenu;
extern float DEG_15_PauseMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PauseMenu()
{
    DEG_15_PauseMenu = DEG_1_PauseMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PauseMenu

// @f4 0x142a869c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PauseMenu {
extern float DEG_TO_RAD_PauseMenu;
extern float DEG_1_PauseMenu;

void init_DEG_1_PauseMenu()
{
    DEG_1_PauseMenu = DEG_TO_RAD_PauseMenu;
}
}   // namespace ns_init_DEG_1_PauseMenu

// @f4 0x142a869e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PauseMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PauseMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PauseMenu, 0);
}

// @f4 0x142a869f0  game/interface/menus/PauseMenu.cpp:84
namespace ns_init_nsPauseMenu_TogglePauseFS {
class BSFixedString;

extern BSFixedString TogglePauseFS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_nsPauseMenu_TogglePauseFS();

// src: The initializer's string literal supplies the name.
void InitializeTogglePauseFSFixedString()
{
    BSFixedString_ctor_char(&TogglePauseFS, "TogglePauseFS");
    atexit_atonexit(atexit_nsPauseMenu_TogglePauseFS);
}
}   // namespace ns_init_nsPauseMenu_TogglePauseFS

// @f4 0x142a86a80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PauseMenu {
extern float fHk2BSScaleSC_PauseMenu;
extern float fBS2HkScaleSC_PauseMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PauseMenu()
{
    fBS2HkScaleSC_PauseMenu = 1.0f / fHk2BSScaleSC_PauseMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PauseMenu

// @f4 0x142a86b10  bspathfinding/MovementDefines.h:247
extern float DEG_15_PauseMenu;
extern float fMaxAngleToConsiderForwardC_PauseMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PauseMenu()
{
    fMaxAngleToConsiderForwardC_PauseMenu = DEG_15_PauseMenu;
}

// @f4 0x142a86b30  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PauseMenu {
extern float DEG_1_PauseMenu;
extern float fSmallAngleS_PauseMenu;

void init_Movement_Constants_fSmallAngleS_PauseMenu()
{
    fSmallAngleS_PauseMenu = DEG_1_PauseMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PauseMenu

// @f4 0x142a86b50  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PauseMenu {
extern float DEG_1_PauseMenu;
extern float fSmallAngleSpeedS_PauseMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PauseMenu()
{
    fSmallAngleSpeedS_PauseMenu = DEG_1_PauseMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PauseMenu

// @f4 0x142a86b70  game/interface/menus/PauseMenu.cpp:74
namespace ns_init_g_PauseMenuFactory {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu();

void init_g_PauseMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "PauseMenu", TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_PauseMenuFactory

// @f4 0x142a86bb0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PauseMenu {
extern float fBS2HkScaleSC_PauseMenu;
extern float vBS2HkScaleSC_PauseMenu;
extern float vBS2HkScaleSC_m128_f32_1_PauseMenu;
extern float vBS2HkScaleSC_m128_f32_2_PauseMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PauseMenu()
{
    vBS2HkScaleSC_PauseMenu = fBS2HkScaleSC_PauseMenu;
    vBS2HkScaleSC_m128_f32_1_PauseMenu = fBS2HkScaleSC_PauseMenu;
    vBS2HkScaleSC_m128_f32_2_PauseMenu = fBS2HkScaleSC_PauseMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PauseMenu

// @f4 0x142a86be0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PauseMenu {
extern float fHk2BSScaleSC_PauseMenu;
extern float vHk2BSScaleSC_PauseMenu;
extern float vHk2BSScaleSC_m128_f32_1_PauseMenu;
extern float vHk2BSScaleSC_m128_f32_2_PauseMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PauseMenu()
{
    vHk2BSScaleSC_PauseMenu = fHk2BSScaleSC_PauseMenu;
    vHk2BSScaleSC_m128_f32_1_PauseMenu = fHk2BSScaleSC_PauseMenu;
    vHk2BSScaleSC_m128_f32_2_PauseMenu = fHk2BSScaleSC_PauseMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PauseMenu

// @f4 0x142bce3e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PauseMenu

// @f4 0x142bce440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PauseMenu

// @f4 0x142bce450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PauseMenu

// @f4 0x142bce460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PauseMenu

// @f4 0x142bce470
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PauseMenu

// @f4 0x142bce480
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PauseMenu

// @f4 0x142bce490
namespace ns_atexit_QQuitToDesktop_QuitToDesktopStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QQuitToDesktop_QuitToDesktopStr;
void BSFixedString_dtor(void *object);

void atexit_QQuitToDesktop_QuitToDesktopStr() { BSFixedString_dtor(&QQuitToDesktop_QuitToDesktopStr); }
}   // namespace ns_atexit_QQuitToDesktop_QuitToDesktopStr

// @f4 0x142bce4a0
namespace ns_atexit_nsPauseMenu_TogglePauseFS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TogglePauseFS;
void BSFixedString_dtor(void *object);

void atexit_nsPauseMenu_TogglePauseFS() { BSFixedString_dtor(&TogglePauseFS); }
}   // namespace ns_atexit_nsPauseMenu_TogglePauseFS
