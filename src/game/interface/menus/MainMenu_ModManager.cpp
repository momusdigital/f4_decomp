// Functions of game/interface/menus/MainMenu_ModManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSSimpleList.h"
#include <functional>
#include <new>
#include "BSScrapArray.h"
#include <vector>
#include <stdint.h>
#include <memory>
#include <type_traits>
#include <intrin.h>
#include "shared/CopyableBlock.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/Interface.h"
#include "shared/RefStub.h"
#include "shared/SearchValue.h"
#include "shared/SourceStruct.h"
#include "shared/Thunk.h"
#include "shared/stbi__context.h"
#include "shared/stbi__png.h"
#include "shared/stbi_io_callbacks.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSFixedString.h"
#include "shared/ArrayEqualFunctor.h"
#include "BSScaleformExternalTexture.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "types/BSInputDeviceManager.h"
#include "types/ControlMap.h"
#include "types/MessageMenuManager.h"
#include "types/stbi__zhuffman.h"
#include "types/stbi__zbuf.h"
#include "types/stbi__pngchunk.h"
#include "enums/BSContainer.h"
#include "enums/BSGraphics.h"
#include "enums/BSPlatform.h"
#include "enums/BSPlatform_BizInt.h"
#include "enums/ModManager.h"
#include "enums/WARNING_TYPES.h"

// @f4 0x140b5f400  bsmain/BSModelDB.h:365
namespace ns_MainMenu_ModManager_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* MainMenu_ModManager_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_MainMenu_ModManager_lambda_3763db3e_ctor

// @f4 0x140b5f420  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool MainMenu_ModManager_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::MainMenu_ModManager_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140b5f460  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MainMenu_ModManager_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* MainMenu_ModManager_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}
}   // namespace ns_MainMenu_ModManager_lambda_3917b636_ctor

// @f4 0x140b5f470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MainMenu_ModManager_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool MainMenu_ModManager_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_MainMenu_ModManager_lambda_3917b636_operator_call

// @f4 0x140b5f4c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MainMenu_ModManager_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MainMenu_ModManager_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_MainMenu_ModManager_lambda_4b841932_operator_call

// @f4 0x140b5fae0  game/interface/menus/MainMenu_ModManager.cpp:4444

void StartMenuBase_ModManager_MapCodeObjectFunctions(SWFToCodeFunctionHandler* handler)
{
    handler->MapCodeMethodToASFunction("InitModManager", 67);
    handler->MapCodeMethodToASFunction("FollowMod", 68);
    handler->MapCodeMethodToASFunction("UnfollowMod", 69);
    handler->MapCodeMethodToASFunction("RateMod", 70);
    handler->MapCodeMethodToASFunction("DownloadMod", 72);
    handler->MapCodeMethodToASFunction("UpdateMod", 73);
    handler->MapCodeMethodToASFunction("DeleteMod", 74);
    handler->MapCodeMethodToASFunction("DeleteModFromLibrary", 75);
    handler->MapCodeMethodToASFunction("onDisabledLibraryPress", 76);
    handler->MapCodeMethodToASFunction("onBlacklistLibraryPress", 77);
    handler->MapCodeMethodToASFunction("ReportMod", 71);
    handler->MapCodeMethodToASFunction("InstallMod", 78);
    handler->MapCodeMethodToASFunction("UninstallMod", 79);
    handler->MapCodeMethodToASFunction("InstallMod_NonBnet", 80);
    handler->MapCodeMethodToASFunction("UninstallMod_NonBnet", 81);
    handler->MapCodeMethodToASFunction("searchForMods", 82);
    handler->MapCodeMethodToASFunction("onInitEULAAccepted", 84);
    handler->MapCodeMethodToASFunction("StartCategoryRefresh", 85);
    handler->MapCodeMethodToASFunction("populateDetails", 86);
    handler->MapCodeMethodToASFunction("confirmCloseManager", 90);
    handler->MapCodeMethodToASFunction("attemptCloseManager", 91);
    handler->MapCodeMethodToASFunction("LoadThumbnail", 92);
    handler->MapCodeMethodToASFunction("UnregisterImage", 93);
    handler->MapCodeMethodToASFunction("onDisplayImage", 94);
    handler->MapCodeMethodToASFunction("DeleteAllMods", 87);
    handler->MapCodeMethodToASFunction("DisableAllMods", 88);
    handler->MapCodeMethodToASFunction("UnlinkFromThirdParty", 89);
    handler->MapCodeMethodToASFunction("onLibraryReorderComplete", 95);
}

// @f4 0x140b5fd40  game/interface/menus/MainMenu_ModManager.cpp:4480
namespace ns_StartMenuBase_ModManager_Call {
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool Scaleform_GFx_Value_operator_eq(const Value *self, const Value &other);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_String = 6,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  union ValueUnion {
    bool BValue;
    int IValue;
    double NValue;
    const char *pString;
    const char **pStringManaged;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsBool() const { return (Type & VTC_TypeMask) == VT_Boolean; }
  bool IsString() const { return (Type & VTC_TypeMask) == VT_String; }
  bool GetBool() const { return mValue.BValue; }
  int GetInt() const { return mValue.IValue; }
  double GetNumber() const { return mValue.NValue; }
  const char *GetString() const {
    return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
  }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  __forceinline void SetBoolean(bool b) {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Boolean;
    mValue.BValue = b;
  }
  bool operator==(const Value &other) const { return Scaleform_GFx_Value_operator_eq(this, other); }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};

class FunctionHandler {
public:
  struct Params {
    Value *retVal;
    void *movie;
    Value *self;
    Value *argsWithThisRef;
    Value *args;
    unsigned argCount;
    void *userData;
  };
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class IMessageBoxCallback;

struct VirtualKeyboardInfo {
  const char *text;
  void (*done)(void *, const char *);
  void *reserved0;
  void *reserved1;
  unsigned maxLength;
  unsigned type;
  bool flagA;
  bool flagB;
  VirtualKeyboardInfo()
      : text(0), done(0), reserved0(0), reserved1(0), maxLength(0x40), type(0),
        flagA(false), flagB(false) {}
};

class BSVirtualKeyboardDevice {
public:
  virtual void Initialize();
  virtual void Poll();
  virtual void Shutdown();
  virtual void IsConnected();
  virtual void Unk04();
  virtual void ClearInputState();
  virtual void Open(VirtualKeyboardInfo &info);
};

extern void MessageMenuManager_CreateOKMessage(MessageMenuManager *self, const char *apHeaderText,
                          const char *apBodyText,
                          IMessageBoxCallback *apCallback, int aWarningContext,
                          bool aEnsureUnique);
extern void ControlMap_SetTextEntryMode(ControlMap *self, bool abAllow);
extern BSVirtualKeyboardDevice *BSInputDeviceManager_QVkeyboard(BSInputDeviceManager *self);
extern void ModManager_ShowSpinnerText(const char *astrText);
extern bool ModManager_AttemptToCloseManager(Value &arMenuObj);
extern void ModManager_VirtualKeyboardDone(void *, const char *);

extern void ModManager_StartInitModManager(Value &, Value &, Value &);
extern void ModManager_FollowMod(Value &);
extern void ModManager_UnfollowMod(Value &);
extern void ModManager_RateMod(Value &, float);
extern void ModManager_StartModDownload(Value &);
extern void ModManager_UpdateMod(Value &);
extern void ModManager_DeleteMod(Value &);
extern void ModManager_DeleteModFromLibrary(Value &);
extern void ModManager_ReportMod(Value &);
extern void ModManager_InstallMod(Value &);
extern void ModManager_UninstallMod(Value &);
extern void ModManager_InstallMod_NonBNet(Value &);
extern void ModManager_UninstallMod_NonBNet(Value &);
extern void ModManager_SearchForMods(const char *);
extern void ModManager_AttemptLogin(const char *, const char *, bool);
extern void ModManager_EnterEulaScreen();
extern void ModManager_AcceptLegalDocument(int);
extern void ModManager_CreateQuickAccount(Value &, bool, bool);
extern void ModManager_StartCategoryRefresh(unsigned);
extern void ModManager_PopulateDetailedInfo(Value &);
extern void ModManager_ConfirmCloseManager();
extern void ModManager_LoadThumbnail(Value &);
extern void ModManager_UnregisterImage(Value &);
extern void ModManager_OnDisplayImage(Value &);
extern void ModManager_DeleteAllMods();
extern void ModManager_DisableAllMods();
extern void ModManager_SetLoadedPlugins(bool);

extern bool bEnableBNetPlatform_uValue_str;
extern unsigned ModManager_QueuedActions;
extern MessageMenuManager *BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern ControlMap *BSTSingletonSDMBase_pinstanceS_ControlMap;
extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern Value ModManager_LoginObj;
extern Value ModManager_ManagerObj;
extern const char str_empty[];

class IMenu {
public:
  virtual void Unk00();
  char pad08[0x18];
  Value menuObj;
  char pad40[0x228 - 0x40];
};

class StartMenuBase : public IMenu {
protected:
  void ModManager_Call(const Scaleform::GFx::FunctionHandler::Params &params);
};

// src: PC_PDB_2019 0x140b5fd40
void StartMenuBase::ModManager_Call(
    const Scaleform::GFx::FunctionHandler::Params &params) {
  switch ((int)(uintptr_t)params.userData) {
  case 31: {
    bool flag = bEnableBNetPlatform_uValue_str;
    params.retVal->SetBoolean(flag);
    break;
  }
  case 67:
    ModManager_StartInitModManager(params.args[0], params.args[1], params.args[2]);
    break;
  case 68:
    ModManager_FollowMod(params.args[0]);
    break;
  case 69:
    ModManager_UnfollowMod(params.args[0]);
    break;
  case 70:
    ModManager_RateMod(params.args[0], (float)params.args[1].GetNumber());
    break;
  case 72:
    ModManager_StartModDownload(params.args[0]);
    break;
  case 73:
    ModManager_UpdateMod(params.args[0]);
    break;
  case 74:
    ModManager_DeleteMod(params.args[0]);
    break;
  case 75:
    ModManager_DeleteModFromLibrary(params.args[0]);
    break;
  case 76:
    MessageMenuManager_CreateOKMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, "$CantInstallMod_Dependency", 0,
                  WARN_MENUS, false);
    break;
  case 77:
    MessageMenuManager_CreateOKMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, "$CantInstallMod_Invalid", 0,
                  WARN_MENUS, false);
    break;
  case 71:
    ModManager_ReportMod(params.args[0]);
    break;
  case 78:
    ModManager_InstallMod(params.args[0]);
    break;
  case 79:
    ModManager_UninstallMod(params.args[0]);
    break;
  case 80:
    ModManager_InstallMod_NonBNet(params.args[0]);
    break;
  case 81:
    ModManager_UninstallMod_NonBNet(params.args[0]);
    break;
  case 82:
    ModManager_SearchForMods(params.args[0].GetString());
    break;
  case 48:
    if (params.args[params.argCount - 1] == ModManager_LoginObj ||
        params.args[params.argCount - 1] == ModManager_ManagerObj) {
      ControlMap_SetTextEntryMode(BSTSingletonSDMBase_pinstanceS_ControlMap, true);
      VirtualKeyboardInfo info;
      if (params.argCount >= 1 && params.args[0].IsString())
        info.text = params.args[0].GetString();
      if (params.argCount >= 2 && params.args[1].IsBool())
        info.flagB = params.args[1].GetBool();
      info.maxLength = 0x40;
      info.done = ModManager_VirtualKeyboardDone;
      info.type = 0x15e;
      BSInputDeviceManager_QVkeyboard(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->Open(info);
    }
    break;
  case 49:
    if (params.args[0] == ModManager_LoginObj)
      ControlMap_SetTextEntryMode(BSTSingletonSDMBase_pinstanceS_ControlMap, false);
    break;
  case 46:
    if (params.args[2] == ModManager_LoginObj)
      ModManager_AttemptLogin(params.args[0].GetString(), params.args[1].GetString(), false);
    break;
  case 47:
    if (params.args[0] == ModManager_LoginObj)
      ModManager_EnterEulaScreen();
    break;
  case 84:
    ModManager_ShowSpinnerText("$Waiting for data...");
    ModManager_QueuedActions |= 2;
    break;
  case 51:
    if (params.args[1] == ModManager_LoginObj)
      ModManager_AcceptLegalDocument(params.args[0].GetInt());
    break;
  case 50:
    if (params.args[3] == ModManager_LoginObj)
      ModManager_CreateQuickAccount(params.args[0], params.args[1].GetBool(), params.args[2].GetBool());
    break;
  case 85:
    ModManager_StartCategoryRefresh(params.args[0].GetInt());
    break;
  case 86:
    ModManager_PopulateDetailedInfo(params.args[0]);
    break;
  case 90:
    ModManager_ConfirmCloseManager();
    break;
  case 91: {
    bool closed = ModManager_AttemptToCloseManager(menuObj);
    params.retVal->SetBoolean(closed);
    break;
  }
  case 92:
    ModManager_LoadThumbnail(params.args[0]);
    break;
  case 93:
    ModManager_UnregisterImage(params.args[0]);
    break;
  case 94:
    ModManager_OnDisplayImage(params.args[0]);
    break;
  case 87:
    ModManager_DeleteAllMods();
    break;
  case 88:
    ModManager_DisableAllMods();
    break;
  case 95:
    ModManager_SetLoadedPlugins(false);
    break;
  case 42:
    params.retVal->SetBoolean(false);
    break;
  }
}
}   // namespace ns_StartMenuBase_ModManager_Call

// @f4 0x140b60360  game/interface/menus/MainMenu_ModManager.cpp:4685
namespace ns_StartMenuBase_UpdateModManager {
struct Value;
void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* interface, Value* value, void* data) throw();

struct Value {
    bool Managed() const throw() { return (type >> 6) & 1; }
    Value(const Value& other) throw() : interface(0), type(other.type), data(other.data), auxiliary(other.auxiliary)
    {
        if (Managed()) {
            interface = other.interface;
            Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(interface, this, data);
        }
    }
    void* interface;
    uint32_t type;
    void* data;
    void* auxiliary;
};

struct StartMenuBase {
    char pad00[0x20];
    Value MenuObj;

    void StartMenuBase_UpdateModManager();
};

extern uint32_t ModManager_ManagerObj_Type;
extern bool ModManager_IsDownloadingEULA;
extern uint64_t appTimer_uiLastTime;
extern float real_3a83126f;
extern float fEULATimeOutSeconds_uValue_str;
extern float ModManager_EULATimeStamp;

void ModManager_HandleAsyncCallbackResults() throw();
void ModManager_HandleQueuedActions(Value* value) throw();
void ModManager_ReturnToLoginAfterFailure(uint32_t a, uint32_t b) throw();

void StartMenuBase::StartMenuBase_UpdateModManager()
{
    if ((ModManager_ManagerObj_Type & 0x8f) != 10)
        return;
    ModManager_HandleAsyncCallbackResults();
    {
        Value copy(MenuObj);
        ModManager_HandleQueuedActions(&copy);
    }
    if (!ModManager_IsDownloadingEULA)
        return;
    float elapsed = (float)appTimer_uiLastTime * real_3a83126f - ModManager_EULATimeStamp;
    if (elapsed >= fEULATimeOutSeconds_uValue_str) {
        ModManager_IsDownloadingEULA = false;
        ModManager_EULATimeStamp = 0.0f;
        ModManager_ReturnToLoginAfterFailure(BSPlatform::BNET_CANNOT_CONNECT, ModManager::ART_GET_LEGAL_DOCS);
    }
}
}   // namespace ns_StartMenuBase_UpdateModManager

// @f4 0x140b60440  game/interface/menus/MainMenu_ModManager.cpp:4714
namespace ns_StartMenuBase_UpdateModManager_RenderLock {
// src: reasoned name

void ModManager_ProcessPendingImageLoads();
void* ModManager_CleanUpTextureData();

void* StartMenuBase_UpdateModManager_RenderLock()
{
    ModManager_ProcessPendingImageLoads();
    return ModManager_CleanUpTextureData();
}
}   // namespace ns_StartMenuBase_UpdateModManager_RenderLock

// @f4 0x140b60460  game/interface/menus/MainMenu_ModManager.cpp:4721
namespace ns_StartMenuBase_ShouldUpdateModManager {
extern uint32_t ModManager_ManagerObj_Type;

bool StartMenuBase_ShouldUpdateModManager()
{
    return (ModManager_ManagerObj_Type & 143) == 10;
}
}   // namespace ns_StartMenuBase_ShouldUpdateModManager

// @f4 0x140b60480  game/interface/menus/MainMenu_ModManager.cpp:4726
namespace ns_StartMenuBase_AttemptCloseModManager {
void ModManager_AttemptToCloseManager(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StartMenuBase_AttemptCloseModManager(char* self)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x28));
    uint32_t value2 = value1 & 0x8f;
    if (value2 == 0xA) {
        ModManager_AttemptToCloseManager((self + 0x20));
    }
}
}   // namespace ns_StartMenuBase_AttemptCloseModManager

// @f4 0x140b604a0  game/interface/menus/MainMenu_ModManager.cpp:4732
namespace ns_StartMenuBase_HasModPluginOrderChanged {
extern uint8_t ModManager_ChangedPluginOrder;

int StartMenuBase_HasModPluginOrderChanged() { return ModManager_ChangedPluginOrder; }
}   // namespace ns_StartMenuBase_HasModPluginOrderChanged

// @f4 0x140b604b0  sdk/stb/stb_image.h:1054
namespace ns_stbi_load_from_memory_MainMenu_ModManager {
uint8_t* stbi_load_flip_MainMenu_ModManager(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_flip

// stbi__start_mem: reads from a memory buffer.
inline void StartMem(stbi__context* s, const uint8_t* buffer, int len)
{
    s->io.read = 0;
    s->read_from_callbacks = 0;
    s->img_buffer = s->img_buffer_original = (uint8_t*)buffer;
    s->img_buffer_end = (uint8_t*)buffer + len;
}

// stbi_load_from_memory
uint8_t* stbi_load_from_memory_MainMenu_ModManager(const uint8_t* buffer, int len, int* x, int* y, int* comp, int req_comp)
{
    stbi__context s;
    StartMem(&s, buffer, len);
    return stbi_load_flip_MainMenu_ModManager(&s, x, y, comp, req_comp);
}
}   // namespace ns_stbi_load_from_memory_MainMenu_ModManager

// @f4 0x140b60520  sdk/stb/stb_image.h:908
namespace ns_stbi_image_free_MainMenu_ModManager {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// stbi_image_free: releases an image returned by the loader (STBI_FREE is the game heap).  src: stb_image (public domain library)
void stbi_image_free_MainMenu_ModManager(void* retval_from_stbi_load)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, retval_from_stbi_load, false);
}
}   // namespace ns_stbi_image_free_MainMenu_ModManager

// @f4 0x140b60570  sdk/stb/stb_image.h:3832
namespace ns_stbi_zlib_decode_malloc_guesssize_headerflag_MainMenu_ModManager {
// src: PC_PDB_2019 0x140b60570

extern "C" {
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer;
}

class MemoryManager {
    friend char* stbi_zlib_decode_malloc_guesssize_headerflag(const char* buffer, int len, int initial_size, int* outlen, int parse_header);
protected:
    static void UpdateInitState(char* mgr, uint32_t* state);
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* ptr, bool aligned);
};

struct stbi_zbuf {
    const char* zbuffer;     // +0x00
    const char* zbuffer_end; // +0x08
    uint64_t unk10;          // +0x10
    char* zout;              // +0x18
    char* zout_start;        // +0x20
    char* zout_end;          // +0x28
    int z_expandable;        // +0x30
    uint8_t unk34[0xfcc];    // total 0x1000
};

extern int stbi_parse_zlib_MainMenu_ModManager(stbi_zbuf* a, int parse_header);

char* stbi_zlib_decode_malloc_guesssize_headerflag(const char* buffer, int len, int initial_size, int* outlen, int parse_header)
{
    stbi_zbuf a;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    char* p = static_cast<char*>(reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Allocate(initial_size, 0, false));
    if (!p) {
        return 0;
    }
    a.zbuffer = buffer;
    a.zbuffer_end = buffer + len;
    a.zout_start = p;
    a.zout = p;
    a.zout_end = p + initial_size;
    a.z_expandable = 1;
    if (stbi_parse_zlib_MainMenu_ModManager(&a, parse_header)) {
        if (outlen) {
            *outlen = static_cast<int>(a.zout - a.zout_start);
        }
        return a.zout_start;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Deallocate(a.zout_start, false);
    return 0;
}
}   // namespace ns_stbi_zlib_decode_malloc_guesssize_headerflag_MainMenu_ModManager

// @f4 0x140b60680  sdk/stb/stb_image.h:1200
namespace ns_stbi_refill_buffer_MainMenu_ModManager {
// stbi__refill_buffer: reads the next block from the callbacks; at end of input, supplies a single zero byte.
void stbi_refill_buffer_MainMenu_ModManager(stbi__context* s)
{
    int n = (s->io.read)(s->io_user_data, (char*)s->buffer_start, s->buflen);
    if (n == 0)
    {
        s->read_from_callbacks = 0;
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + 1;
        *s->img_buffer = 0;
    }
    else
    {
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + n;
    }
}
}   // namespace ns_stbi_refill_buffer_MainMenu_ModManager

// @f4 0x140b60740  sdk/stb/stb_image.h:4488
namespace ns_stbi_png_test_MainMenu_ModManager {
int stbi_check_png_header_MainMenu_ModManager(stbi__context* s);  // stbi__check_png_header

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
int stbi_png_test_MainMenu_ModManager(stbi__context* s)
{
    int r = stbi_check_png_header_MainMenu_ModManager(s);
    Rewind(s);
    return r;
}
}   // namespace ns_stbi_png_test_MainMenu_ModManager

// @f4 0x140b60770  sdk/stb/stb_image.h:4481
namespace ns_stbi_png_load_MainMenu_ModManager {
uint8_t* stbi_do_png_MainMenu_ModManager(stbi__png* p, int* x, int* y, int* comp, int req_comp);  // stbi__do_png

// stbi__png_load
uint8_t* stbi_png_load_MainMenu_ModManager(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return stbi_do_png_MainMenu_ModManager(&p, x, y, comp, req_comp);
}
}   // namespace ns_stbi_png_load_MainMenu_ModManager

// @f4 0x140b607b0  sdk/stb/stb_image.h:888
namespace ns_stbi_malloc_MainMenu_ModManager {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// stbi__malloc: allocates from the game heap (STBI_MALLOC).  src: stb_image (public domain library)
void* stbi_malloc_MainMenu_ModManager(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}
}   // namespace ns_stbi_malloc_MainMenu_ModManager

// @f4 0x140b60800  sdk/stb/stb_image.h:928
namespace ns_stbi_load_main_MainMenu_ModManager {
extern const char* stbi_g_failure_reason_MainMenu_ModManager;  // stbi__g_failure_reason

int stbi_check_png_header_MainMenu_ModManager(stbi__context* s);                                                       // stbi__check_png_header
uint8_t* stbi_do_png_MainMenu_ModManager(stbi__png* p, int* x, int* y, int* comp, int req_comp);             // stbi__do_png

// stbi__rewind: back to the start of the input.
inline void Rewind(stbi__context* s)
{
    s->img_buffer = s->img_buffer_original;
}

// stbi__png_test: whether the input starts with a PNG signature (the input is rewound either way).
inline int PngTest(stbi__context* s)
{
    int r = stbi_check_png_header_MainMenu_ModManager(s);
    Rewind(s);
    return r;
}

// stbi__png_load
inline uint8_t* PngLoad(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    stbi__png p;
    p.s = s;
    return stbi_do_png_MainMenu_ModManager(&p, x, y, comp, req_comp);
}

// stbi__load_main (PNG only): decodes the image, or fails with "unknown image type".
uint8_t* stbi_load_main_MainMenu_ModManager(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    if (PngTest(s))
        return PngLoad(s, x, y, comp, req_comp);
    stbi_g_failure_reason_MainMenu_ModManager = "unknown image type";
    return 0;
}
}   // namespace ns_stbi_load_main_MainMenu_ModManager

// @f4 0x140b60890  sdk/stb/stb_image.h:968
namespace ns_stbi_load_flip_MainMenu_ModManager {
extern int stbi_vertically_flip_on_load_MainMenu_ModManager;  // stbi__vertically_flip_on_load

uint8_t* stbi_load_main_MainMenu_ModManager(stbi__context* s, int* x, int* y, int* comp, int req_comp);  // stbi__load_main

// stbi__load_flip: loads the image, flipping it vertically when that option is set.
uint8_t* stbi_load_flip_MainMenu_ModManager(stbi__context* s, int* x, int* y, int* comp, int req_comp)
{
    uint8_t* result = stbi_load_main_MainMenu_ModManager(s, x, y, comp, req_comp);

    if (stbi_vertically_flip_on_load_MainMenu_ModManager && result != 0)
    {
        int w = *x, h = *y;
        int depth = req_comp ? req_comp : *comp;
        int row, col, z;
        uint8_t temp;

        for (row = 0; row < (h >> 1); row++)
        {
            for (col = 0; col < w; col++)
            {
                for (z = 0; z < depth; z++)
                {
                    temp = result[(row * w + col) * depth + z];
                    result[(row * w + col) * depth + z] = result[((h - row - 1) * w + col) * depth + z];
                    result[((h - row - 1) * w + col) * depth + z] = temp;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_stbi_load_flip_MainMenu_ModManager

// @f4 0x140b60980  sdk/stb/stb_image.h:1216
namespace ns_stbi_get8_MainMenu_ModManager {
void stbi_refill_buffer_MainMenu_ModManager(stbi__context* s);  // stbi__refill_buffer

// stbi__get8: the next input byte, or 0 past the end.
uint8_t stbi_get8_MainMenu_ModManager(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        stbi_refill_buffer_MainMenu_ModManager(s);
        return *s->img_buffer++;
    }
    return 0;
}
}   // namespace ns_stbi_get8_MainMenu_ModManager

// @f4 0x140b609e0  sdk/stb/stb_image.h:1239
namespace ns_stbi_skip_MainMenu_ModManager {
// stbi__skip: skips n input bytes (to the end when n is negative).
void stbi_skip_MainMenu_ModManager(stbi__context* s, int n)
{
    if (n < 0)
    {
        s->img_buffer = s->img_buffer_end;
        return;
    }
    if (s->io.read)
    {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n)
        {
            s->img_buffer = s->img_buffer_end;
            (s->io.skip)(s->io_user_data, n - blen);
            return;
        }
    }
    s->img_buffer += n;
}
}   // namespace ns_stbi_skip_MainMenu_ModManager

// @f4 0x140b60a40  sdk/stb/stb_image.h:1256
namespace ns_stbi_getn_MainMenu_ModManager {
// stbi__getn: reads n bytes into buffer; returns whether all of them were available.
int stbi_getn_MainMenu_ModManager(stbi__context* s, uint8_t* buffer, int n)
{
    if (s->io.read)
    {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n)
        {
            int res, count;
            memcpy(buffer, s->img_buffer, blen);
            count = (s->io.read)(s->io_user_data, (char*)buffer + blen, n - blen);
            res = (count == (n - blen));
            s->img_buffer = s->img_buffer_end;
            return res;
        }
    }
    if (s->img_buffer + n <= s->img_buffer_end)
    {
        memcpy(buffer, s->img_buffer, n);
        s->img_buffer += n;
        return 1;
    }
    else
        return 0;
}
}   // namespace ns_stbi_getn_MainMenu_ModManager

// @f4 0x140b60b10  sdk/stb/stb_image.h:1280
namespace ns_stbi_get16be_MainMenu_ModManager {
void stbi_refill_buffer_MainMenu_ModManager(stbi__context* s);  // stbi__refill_buffer

// stbi__get8 (stbi_inline): the next input byte, or 0 past the end.
__forceinline uint8_t Get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        stbi_refill_buffer_MainMenu_ModManager(s);
        return *s->img_buffer++;
    }
    return 0;
}

// stbi__get16be: a big-endian 16-bit value.
int stbi_get16be_MainMenu_ModManager(stbi__context* s)
{
    int z = Get8(s);
    return (z << 8) + Get8(s);
}
}   // namespace ns_stbi_get16be_MainMenu_ModManager

// @f4 0x140b60bd0  sdk/stb/stb_image.h:1286
namespace ns_stbi_get32be_MainMenu_ModManager {
struct stbi__context;

int stbi_get16be_MainMenu_ModManager(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.  src: stb_image (public domain library)
uint32_t stbi_get32be_MainMenu_ModManager(stbi__context* s)
{
    uint32_t z = stbi_get16be_MainMenu_ModManager(s);
    return (z << 16) + stbi_get16be_MainMenu_ModManager(s);
}
}   // namespace ns_stbi_get32be_MainMenu_ModManager

// @f4 0x140b60c30  sdk/stb/stb_image.h:1323
namespace ns_stbi_convert_format_MainMenu_ModManager {
// src: stb_image (public domain / MIT, Sean Barrett), convert_format: converts
// an 8-bit image between 1-4 channels, using the game's memory manager.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern const char* stbi_g_failure_reason_MainMenu_ModManager;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

static inline void* stbi_malloc(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

static inline void stbi_free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

static inline uint8_t compute_y(int r, int g, int b)
{
    return (uint8_t)(((r * 77) + (g * 150) + (29 * b)) >> 8);
}

uint8_t* convert_format(uint8_t* data, int img_n, int req_comp, unsigned int x, unsigned int y)
{
    int i, j;
    uint8_t* good;

    if (req_comp == img_n)
        return data;

    good = (uint8_t*)stbi_malloc(req_comp * x * y);
    if (good == 0) {
        stbi_free(data);
        stbi_g_failure_reason_MainMenu_ModManager = "outofmem";
        return 0;
    }

    for (j = 0; j < (int)y; ++j) {
        uint8_t* src = data + j * x * img_n;
        uint8_t* dest = good + j * x * req_comp;

        switch (img_n * 8 + req_comp) {
        case 1 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 2) dest[0] = src[0], dest[1] = 255;
            break;
        case 1 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 3) dest[0] = dest[1] = dest[2] = src[0];
            break;
        case 1 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 1, dest += 4) dest[0] = dest[1] = dest[2] = src[0], dest[3] = 255;
            break;
        case 2 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 1) dest[0] = src[0];
            break;
        case 2 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 3) dest[0] = dest[1] = dest[2] = src[0];
            break;
        case 2 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 2, dest += 4) dest[0] = dest[1] = dest[2] = src[0], dest[3] = src[1];
            break;
        case 3 * 8 + 4:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 4) dest[0] = src[0], dest[1] = src[1], dest[2] = src[2], dest[3] = 255;
            break;
        case 3 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 1) dest[0] = compute_y(src[0], src[1], src[2]);
            break;
        case 3 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 3, dest += 2) dest[0] = compute_y(src[0], src[1], src[2]), dest[1] = 255;
            break;
        case 4 * 8 + 1:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 1) dest[0] = compute_y(src[0], src[1], src[2]);
            break;
        case 4 * 8 + 2:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 2) dest[0] = compute_y(src[0], src[1], src[2]), dest[1] = src[3];
            break;
        case 4 * 8 + 3:
            for (i = x - 1; i >= 0; --i, src += 4, dest += 3) dest[0] = src[0], dest[1] = src[1], dest[2] = src[2];
            break;
        default:
            break;
        }
    }

    stbi_free(data);
    return good;
}
}   // namespace ns_stbi_convert_format_MainMenu_ModManager

// @f4 0x140b611a0  sdk/stb/stb_image.h:3473
namespace ns_stbi_zbuild_huffman_MainMenu_ModManager {

// stb_image zlib decoder state.  src: stb_image

extern const char* stbi_g_failure_reason_MainMenu_ModManager;  // stbi__g_failure_reason

// stbi__bitreverse16 (stbi_inline)
static inline int BitReverse16(int n)
{
    n = ((n & 0xAAAA) >> 1) | ((n & 0x5555) << 1);
    n = ((n & 0xCCCC) >> 2) | ((n & 0x3333) << 2);
    n = ((n & 0xF0F0) >> 4) | ((n & 0x0F0F) << 4);
    n = ((n & 0xFF00) >> 8) | ((n & 0x00FF) << 8);
    return n;
}

// stbi__bit_reverse (stbi_inline)
static inline int BitReverse(int v, int bits)
{
    return BitReverse16(v) >> (16 - bits);
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason_MainMenu_ModManager = reason;
    return 0;
}

// stbi__zbuild_huffman: builds the canonical Huffman table (and the 9-bit fast table) from code lengths.
int stbi_zbuild_huffman_MainMenu_ModManager(stbi__zhuffman* z, uint8_t* sizelist, int num)
{
    int i, k = 0;
    int code, next_code[16], sizes[17];

    // memset(sizes, 0, sizeof(sizes)) in stb; split in two so it is expanded inline here.
    memset(sizes, 0, 32);
    memset(sizes + 8, 0, 36);
    memset(z->fast, 0, sizeof(z->fast));
    for (i = 0; i < num; ++i)
        ++sizes[sizelist[i]];
    sizes[0] = 0;
    for (i = 1; i < 16; ++i)
        if (sizes[i] > (1 << i))
            return Fail("bad sizes");
    code = 0;
    for (i = 1; i < 16; ++i)
    {
        next_code[i] = code;
        z->firstcode[i] = (uint16_t)code;
        z->firstsymbol[i] = (uint16_t)k;
        code = (code + sizes[i]);
        if (sizes[i])
            if (code - 1 >= (1 << i))
                return Fail("bad codelengths");
        z->maxcode[i] = code << (16 - i);
        code <<= 1;
        k += sizes[i];
    }
    z->maxcode[16] = 0x10000;
    for (i = 0; i < num; ++i)
    {
        int s = sizelist[i];
        if (s)
        {
            int c = next_code[s] - z->firstcode[s] + z->firstsymbol[s];
            uint16_t fastv = (uint16_t)((s << 9) | i);
            z->size[c] = (uint8_t)s;
            z->value[c] = (uint16_t)i;
            if (s <= 9)
            {
                int j = BitReverse(next_code[s], s);
                while (j < (1 << 9))
                {
                    z->fast[j] = fastv;
                    j += (1 << s);
                }
            }
            ++next_code[s];
        }
    }
    return 1;
}
}   // namespace ns_stbi_zbuild_huffman_MainMenu_ModManager

// @f4 0x140b61500  sdk/stb/stb_image.h:3565
namespace ns_stbi_zhuffman_decode_slowpath_MainMenu_ModManager {


// stbi__bitreverse16 (stbi_inline)
__forceinline int BitReverse16(int n)
{
    n = ((n & 0xAAAA) >> 1) | ((n & 0x5555) << 1);
    n = ((n & 0xCCCC) >> 2) | ((n & 0x3333) << 2);
    n = ((n & 0xF0F0) >> 4) | ((n & 0x0F0F) << 4);
    n = ((n & 0xFF00) >> 8) | ((n & 0x00FF) << 8);
    return n;
}

// stbi__bit_reverse (stbi_inline)
__forceinline int BitReverse(int v, int bits)
{
    return BitReverse16(v) >> (16 - bits);
}

// stbi__zhuffman_decode_slowpath: decodes a code longer than the fast table covers.
int stbi_zhuffman_decode_slowpath_MainMenu_ModManager(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s, k;
    k = BitReverse(a->code_buffer, 16);
    for (s = 9 + 1;; ++s)
        if (k < z->maxcode[s])
            break;
    if (s == 16)
        return -1;
    b = (k >> (16 - s)) - z->firstcode[s] + z->firstsymbol[s];
    a->code_buffer >>= s;
    a->num_bits -= s;
    return z->value[b];
}
}   // namespace ns_stbi_zhuffman_decode_slowpath_MainMenu_ModManager

// @f4 0x140b61670  sdk/stb/stb_image.h:3597
namespace ns_stbi_zexpand_MainMenu_ModManager {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const char* stbi_g_failure_reason_MainMenu_ModManager;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Reallocate_uint(MemoryManager* manager, void* memory, size_t size, uint32_t alignment, bool aligned);

// Resizes a game-heap block, setting the heap up first if needed (STBI_REALLOC).
inline void* GameHeapRealloc(void* memory, size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Reallocate_uint(&MemoryManager_Instance_cbuffer, memory, size, 0, false);
}


// stbi__zexpand: makes room for n more output bytes, doubling the buffer as needed.
int stbi_zexpand_MainMenu_ModManager(stbi__zbuf* z, char* zout, int n)
{
    char* q;
    int cur, limit;
    z->zout = zout;
    if (!z->z_expandable)
    {
        stbi_g_failure_reason_MainMenu_ModManager = "output buffer limit";
        return 0;
    }
    cur = (int)(z->zout - z->zout_start);
    limit = (int)(z->zout_end - z->zout_start);
    while (cur + n > limit)
        limit *= 2;
    q = (char*)GameHeapRealloc(z->zout_start, limit);
    if (q == 0)
    {
        stbi_g_failure_reason_MainMenu_ModManager = "outofmem";
        return 0;
    }
    z->zout_start = q;
    z->zout = q + cur;
    z->zout_end = q + limit;
    return 1;
}
}   // namespace ns_stbi_zexpand_MainMenu_ModManager

// @f4 0x140b61770  sdk/stb/stb_image.h:3629
namespace ns_stbi_parse_huffman_block_MainMenu_ModManager {


extern const char* stbi_g_failure_reason_MainMenu_ModManager;  // stbi__g_failure_reason
extern int stbi_zlength_base_MainMenu_ModManager[31];      // stbi__zlength_base
extern int stbi_zlength_extra_MainMenu_ModManager[31];      // stbi__zlength_extra
extern int stbi_zdist_base_MainMenu_ModManager[32];      // stbi__zdist_base
extern int stbi_zdist_extra_MainMenu_ModManager[32];      // stbi__zdist_extra

int stbi_zhuffman_decode_slowpath_MainMenu_ModManager(stbi__zbuf* a, stbi__zhuffman* z);   // stbi__zhuffman_decode_slowpath
int stbi_zexpand_MainMenu_ModManager(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

// stbi__zget8 (stbi_inline)
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline)
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// stbi__zhuffman_decode (stbi_inline)
__forceinline int ZHuffmanDecode(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s;
    if (a->num_bits < 16)
        FillBits(a);
    b = z->fast[a->code_buffer & ((1 << 9) - 1)];
    if (b)
    {
        s = b >> 9;
        a->code_buffer >>= s;
        a->num_bits -= s;
        return b & 511;
    }
    return stbi_zhuffman_decode_slowpath_MainMenu_ModManager(a, z);
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason_MainMenu_ModManager = reason;
    return 0;
}

// stbi__parse_huffman_block: decodes one Huffman-coded deflate block into the output.
int stbi_parse_huffman_block_MainMenu_ModManager(stbi__zbuf* a)
{
    char* zout = a->zout;
    for (;;)
    {
        int z = ZHuffmanDecode(a, &a->z_length);
        if (z < 256)
        {
            if (z < 0)
                return Fail("bad huffman code");
            if (zout >= a->zout_end)
            {
                if (!stbi_zexpand_MainMenu_ModManager(a, zout, 1))
                    return 0;
                zout = a->zout;
            }
            *zout++ = (char)z;
        }
        else
        {
            uint8_t* p;
            int len, dist;
            if (z == 256)
            {
                a->zout = zout;
                return 1;
            }
            z -= 257;
            len = stbi_zlength_base_MainMenu_ModManager[z];
            if (stbi_zlength_extra_MainMenu_ModManager[z])
                len += ZReceive(a, stbi_zlength_extra_MainMenu_ModManager[z]);
            z = ZHuffmanDecode(a, &a->z_distance);
            if (z < 0)
                return Fail("bad huffman code");
            dist = stbi_zdist_base_MainMenu_ModManager[z];
            if (stbi_zdist_extra_MainMenu_ModManager[z])
                dist += ZReceive(a, stbi_zdist_extra_MainMenu_ModManager[z]);
            if (zout - a->zout_start < dist)
                return Fail("bad dist");
            if (zout + len > a->zout_end)
            {
                if (!stbi_zexpand_MainMenu_ModManager(a, zout, len))
                    return 0;
                zout = a->zout;
            }
            p = (uint8_t*)(zout - dist);
            if (dist == 1)
            {
                uint8_t v = *p;
                if (len)
                {
                    do
                        *zout++ = v;
                    while (--len);
                }
            }
            else
            {
                if (len)
                {
                    do
                        *zout++ = *p++;
                    while (--len);
                }
            }
        }
    }
}
}   // namespace ns_stbi_parse_huffman_block_MainMenu_ModManager

// @f4 0x140b61a90  sdk/stb/stb_image.h:3671
#pragma push_macro("STBI__ZFAST_BITS")
#pragma push_macro("STBI__ZFAST_MASK")
#pragma push_macro("stbi__err")
namespace ns_stbi_compute_huffman_codes_MainMenu_ModManager {
// stb_image's zlib decoder: reads the dynamic Huffman code lengths of a deflate block.
// src: the "bad codelengths" string in the executable; this is stb_image's stbi__compute_huffman_codes.

typedef unsigned char stbi_uc;
typedef unsigned short stbi__uint16;

#define STBI__ZFAST_BITS 9
#define STBI__ZFAST_MASK ((1 << STBI__ZFAST_BITS) - 1)



extern const char* stbi_g_failure_reason_MainMenu_ModManager;  // stbi__g_failure_reason
// length_dezigzag: { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 }
extern stbi_uc length_dezigzag_MainMenu_ModManager[19];

int stbi_zbuild_huffman_MainMenu_ModManager(stbi__zhuffman* z, stbi_uc* sizelist, int num);  // stbi__zbuild_huffman
int stbi_zhuffman_decode_slowpath_MainMenu_ModManager(stbi__zbuf* a, stbi__zhuffman* z);               // stbi__zhuffman_decode_slowpath

static int stbi__err(const char* str)
{
    stbi_g_failure_reason_MainMenu_ModManager = str;
    return 0;
}

#define stbi__err(x, y) stbi__err(x)

__forceinline static stbi_uc stbi__zget8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end) return 0;
    return *z->zbuffer++;
}

static void stbi__fill_bits(stbi__zbuf* z)
{
    do {
        z->code_buffer |= (unsigned int)stbi__zget8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

__forceinline static unsigned int stbi__zreceive(stbi__zbuf* z, int n)
{
    unsigned int k;
    if (z->num_bits < n) stbi__fill_bits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

__forceinline static int stbi__zhuffman_decode(stbi__zbuf* a, stbi__zhuffman* z)
{
    int b, s;
    if (a->num_bits < 16) stbi__fill_bits(a);
    b = z->fast[a->code_buffer & STBI__ZFAST_MASK];
    if (b) {
        s = b >> 9;
        a->code_buffer >>= s;
        a->num_bits -= s;
        return b & 511;
    }
    return stbi_zhuffman_decode_slowpath_MainMenu_ModManager(a, z);
}

int stbi_compute_huffman_codes_MainMenu_ModManager(stbi__zbuf* a)
{
    stbi__zhuffman z_codelength;
    stbi_uc lencodes[286 + 32 + 137];  // padding for maximum single op
    stbi_uc codelength_sizes[19];
    int i, n;

    int hlit = stbi__zreceive(a, 5) + 257;
    int hdist = stbi__zreceive(a, 5) + 1;
    int hclen = stbi__zreceive(a, 4) + 4;

    memset(codelength_sizes, 0, sizeof(codelength_sizes));
    for (i = 0; i < hclen; ++i) {
        int s = stbi__zreceive(a, 3);
        codelength_sizes[length_dezigzag_MainMenu_ModManager[i]] = (stbi_uc)s;
    }
    if (!stbi_zbuild_huffman_MainMenu_ModManager(&z_codelength, codelength_sizes, 19)) return 0;

    n = 0;
    while (n < hlit + hdist) {
        int c = stbi__zhuffman_decode(a, &z_codelength);
        if (c >= 19 || c < 0) return stbi__err("bad codelengths", "Corrupt PNG");
        if (c < 16)
            lencodes[n++] = (stbi_uc)c;
        else if (c == 16) {
            c = stbi__zreceive(a, 2) + 3;
            memset(lencodes + n, lencodes[n - 1], c);
            n += c;
        } else if (c == 17) {
            c = stbi__zreceive(a, 3) + 3;
            memset(lencodes + n, 0, c);
            n += c;
        } else {
            c = stbi__zreceive(a, 7) + 11;
            memset(lencodes + n, 0, c);
            n += c;
        }
    }
    if (n != hlit + hdist) return stbi__err("bad codelengths", "Corrupt PNG");
    if (!stbi_zbuild_huffman_MainMenu_ModManager(&a->z_length, lencodes, hlit)) return 0;
    if (!stbi_zbuild_huffman_MainMenu_ModManager(&a->z_distance, lencodes + hlit, hdist)) return 0;
    return 1;
}
}   // namespace ns_stbi_compute_huffman_codes_MainMenu_ModManager
#pragma pop_macro("STBI__ZFAST_BITS")
#pragma pop_macro("STBI__ZFAST_MASK")
#pragma pop_macro("stbi__err")

// @f4 0x140b61ec0  sdk/stb/stb_image.h:3717
namespace ns_stbi_parse_uncomperssed_block_MainMenu_ModManager {

extern const char* stbi_g_failure_reason_MainMenu_ModManager;  // stbi__g_failure_reason

int stbi_zexpand_MainMenu_ModManager(stbi__zbuf* z, char* zout, int n);  // stbi__zexpand

// stbi__zget8 (stbi_inline): the next compressed byte, or 0 past the end.
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits: tops the bit buffer up to more than 24 bits.
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline): takes the next n bits.
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason_MainMenu_ModManager = reason;
    return 0;
}

// stbi__parse_uncompressed_block: copies a stored deflate block to the output.
int stbi_parse_uncomperssed_block_MainMenu_ModManager(stbi__zbuf* a)
{
    uint8_t header[4];
    int len, nlen, k;
    if (a->num_bits & 7)
        ZReceive(a, a->num_bits & 7);
    k = 0;
    while (a->num_bits > 0)
    {
        header[k++] = (uint8_t)(a->code_buffer & 255);
        a->code_buffer >>= 8;
        a->num_bits -= 8;
    }
    while (k < 4)
        header[k++] = ZGet8(a);
    len = header[1] * 256 + header[0];
    nlen = header[3] * 256 + header[2];
    if (nlen != (len ^ 0xffff))
        return Fail("zlib corrupt");
    if (a->zbuffer + len > a->zbuffer_end)
        return Fail("read past buffer");
    if (a->zout + len > a->zout_end)
        if (!stbi_zexpand_MainMenu_ModManager(a, a->zout, len))
            return 0;
    memcpy(a->zout, a->zbuffer, len);
    a->zbuffer += len;
    a->zout += len;
    return 1;
}
}   // namespace ns_stbi_parse_uncomperssed_block_MainMenu_ModManager

// @f4 0x140b62040  sdk/stb/stb_image.h:3746
namespace ns_stbi_parse_zlib_header_MainMenu_ModManager {

extern const char* stbi_g_failure_reason_MainMenu_ModManager;  // stbi__g_failure_reason

// stbi__zget8: the next compressed byte, or 0 past the end.
inline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// Records why decoding failed and returns 0.
inline int Fail(const char* reason)
{
    stbi_g_failure_reason_MainMenu_ModManager = reason;
    return 0;
}

// stbi__parse_zlib_header: checks the CMF/FLG pair of a zlib stream.
int stbi_parse_zlib_header_MainMenu_ModManager(stbi__zbuf* a)
{
    int cmf = ZGet8(a);
    int cm = cmf & 15;
    int flg = ZGet8(a);
    if ((cmf * 256 + flg) % 31 != 0)
        return Fail("bad zlib header");
    if (flg & 32)
        return Fail("no preset dict");
    if (cm != 8)
        return Fail("bad compression");
    return 1;
}
}   // namespace ns_stbi_parse_zlib_header_MainMenu_ModManager

// @f4 0x140b620f0  sdk/stb/stb_image.h:3761
namespace ns_stbi_init_zdefaults_MainMenu_ModManager {
extern uint8_t stbi_zdefault_length_MainMenu_ModManager[288];  // stbi__zdefault_length
extern uint8_t stbi_zdefault_distance_MainMenu_ModManager[32];   // stbi__zdefault_distance

// stbi__init_zdefaults: code lengths of the fixed deflate Huffman tables.  src: stb_image (public domain library)
void stbi_init_zdefaults_MainMenu_ModManager()
{
    int i;
    for (i = 0; i <= 143; ++i) stbi_zdefault_length_MainMenu_ModManager[i] = 8;
    for (; i <= 255; ++i) stbi_zdefault_length_MainMenu_ModManager[i] = 9;
    for (; i <= 279; ++i) stbi_zdefault_length_MainMenu_ModManager[i] = 7;
    for (; i <= 287; ++i) stbi_zdefault_length_MainMenu_ModManager[i] = 8;

    for (i = 0; i <= 31; ++i) stbi_zdefault_distance_MainMenu_ModManager[i] = 5;
}
}   // namespace ns_stbi_init_zdefaults_MainMenu_ModManager

// @f4 0x140b621b0  sdk/stb/stb_image.h:3772
namespace ns_stbi_parse_zlib_MainMenu_ModManager {


extern uint8_t stbi_zdefault_length_MainMenu_ModManager[288];  // stbi__zdefault_length
extern uint8_t stbi_zdefault_distance_MainMenu_ModManager[32];   // stbi__zdefault_distance

int stbi_parse_zlib_header_MainMenu_ModManager(stbi__zbuf* a);                                         // stbi__parse_zlib_header
int stbi_parse_uncomperssed_block_MainMenu_ModManager(stbi__zbuf* a);                                         // stbi__parse_uncompressed_block
void stbi_init_zdefaults_MainMenu_ModManager();                                                     // stbi__init_zdefaults
int stbi_zbuild_huffman_MainMenu_ModManager(stbi__zhuffman* z, uint8_t* sizelist, int num);        // stbi__zbuild_huffman
int stbi_compute_huffman_codes_MainMenu_ModManager(stbi__zbuf* a);                                         // stbi__compute_huffman_codes
int stbi_parse_huffman_block_MainMenu_ModManager(stbi__zbuf* a);                                         // stbi__parse_huffman_block

// stbi__zget8 (stbi_inline)
__forceinline uint8_t ZGet8(stbi__zbuf* z)
{
    if (z->zbuffer >= z->zbuffer_end)
        return 0;
    return *z->zbuffer++;
}

// stbi__fill_bits
static void FillBits(stbi__zbuf* z)
{
    do
    {
        z->code_buffer |= (uint32_t)ZGet8(z) << z->num_bits;
        z->num_bits += 8;
    } while (z->num_bits <= 24);
}

// stbi__zreceive (stbi_inline)
__forceinline uint32_t ZReceive(stbi__zbuf* z, int n)
{
    uint32_t k;
    if (z->num_bits < n)
        FillBits(z);
    k = z->code_buffer & ((1 << n) - 1);
    z->code_buffer >>= n;
    z->num_bits -= n;
    return k;
}

// stbi__parse_zlib: inflates every deflate block of the stream.
int stbi_parse_zlib_MainMenu_ModManager(stbi__zbuf* a, int parse_header)
{
    int final, type;
    if (parse_header)
        if (!stbi_parse_zlib_header_MainMenu_ModManager(a))
            return 0;
    a->num_bits = 0;
    a->code_buffer = 0;
    do
    {
        final = ZReceive(a, 1);
        type = ZReceive(a, 2);
        if (type == 0)
        {
            if (!stbi_parse_uncomperssed_block_MainMenu_ModManager(a))
                return 0;
        }
        else if (type == 3)
        {
            return 0;
        }
        else
        {
            if (type == 1)
            {
                if (!stbi_zdefault_distance_MainMenu_ModManager[31])
                    stbi_init_zdefaults_MainMenu_ModManager();
                if (!stbi_zbuild_huffman_MainMenu_ModManager(&a->z_length, stbi_zdefault_length_MainMenu_ModManager, 288))
                    return 0;
                if (!stbi_zbuild_huffman_MainMenu_ModManager(&a->z_distance, stbi_zdefault_distance_MainMenu_ModManager, 32))
                    return 0;
            }
            else
            {
                if (!stbi_compute_huffman_codes_MainMenu_ModManager(a))
                    return 0;
            }
            if (!stbi_parse_huffman_block_MainMenu_ModManager(a))
                return 0;
        }
    } while (!final);
    return 1;
}
}   // namespace ns_stbi_parse_zlib_MainMenu_ModManager

// @f4 0x140b62340  sdk/stb/stb_image.h:3904
namespace ns_stbi_get_chunk_header_MainMenu_ModManager {


int stbi_get16be_MainMenu_ModManager(stbi__context* s);  // stbi__get16be

// stbi__get32be: a big-endian 32-bit value.
static uint32_t Get32be(stbi__context* s)
{
    uint32_t z = stbi_get16be_MainMenu_ModManager(s);
    return (z << 16) + stbi_get16be_MainMenu_ModManager(s);
}

// stbi__get_chunk_header: reads a chunk's length and type.
stbi__pngchunk stbi_get_chunk_header_MainMenu_ModManager(stbi__context* s)
{
    stbi__pngchunk c;
    c.length = Get32be(s);
    c.type = Get32be(s);
    return c;
}
}   // namespace ns_stbi_get_chunk_header_MainMenu_ModManager

// @f4 0x140b623a0  sdk/stb/stb_image.h:3912
namespace ns_stbi_check_png_header_MainMenu_ModManager {

extern const char* stbi_g_failure_reason_MainMenu_ModManager;          // stbi__g_failure_reason
extern const uint8_t png_sig_MainMenu_ModManager[8];     // png_sig: 137 80 78 71 13 10 26 10

// stbi__refill_buffer: reads the next block from the callbacks; at end of input, supplies a single zero byte.
static void RefillBuffer(stbi__context* s)
{
    int n = (s->io.read)(s->io_user_data, (char*)s->buffer_start, s->buflen);
    if (n == 0)
    {
        s->read_from_callbacks = 0;
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + 1;
        *s->img_buffer = 0;
    }
    else
    {
        s->img_buffer = s->buffer_start;
        s->img_buffer_end = s->buffer_start + n;
    }
}

// stbi__get8: the next input byte, or 0 past the end.
inline uint8_t Get8(stbi__context* s)
{
    if (s->img_buffer < s->img_buffer_end)
        return *s->img_buffer++;
    if (s->read_from_callbacks)
    {
        RefillBuffer(s);
        return *s->img_buffer++;
    }
    return 0;
}

// stbi__check_png_header: verifies the eight-byte PNG signature.
int stbi_check_png_header_MainMenu_ModManager(stbi__context* s)
{
    for (int i = 0; i < 8; ++i)
    {
        if (Get8(s) != png_sig_MainMenu_ModManager[i])
        {
            stbi_g_failure_reason_MainMenu_ModManager = "bad png sig";
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_stbi_check_png_header_MainMenu_ModManager

// @f4 0x140b624a0  sdk/stb/stb_image.h:3948
namespace ns_stbi_paeth_MainMenu_ModManager {
// stbi__paeth: the PNG Paeth predictor.  src: stb_image (public domain library)
int stbi_paeth_MainMenu_ModManager(int a, int b, int c)
{
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if (pa <= pb && pa <= pc)
        return a;
    if (pb <= pc)
        return b;
    return c;
}
}   // namespace ns_stbi_paeth_MainMenu_ModManager

// @f4 0x140b62510  sdk/stb/stb_image.h:3962
namespace ns_stbi_create_png_image_raw_MainMenu_ModManager {
// src: PC_PDB_2019 0x140b62510 (stb_image, included by Game/Interface/Menus/MainMenu_ModManager.cpp)
typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;

extern const char* stbi_g_failure_reason_MainMenu_ModManager;   // stbi__g_failure_reason



enum {
    STBI__F_none = 0,
    STBI__F_sub = 1,
    STBI__F_up = 2,
    STBI__F_avg = 3,
    STBI__F_paeth = 4,
    STBI__F_avg_first,
    STBI__F_paeth_first
};

extern stbi_uc first_row_filter_MainMenu_ModManager[5];   // src: reasoned (stb_image first_row_filter)
extern stbi_uc stbi_depth_scale_table_MainMenu_ModManager[9];   // src: reasoned (stb_image stbi__depth_scale_table)

static inline int stbi__err(const char* str)
{
    stbi_g_failure_reason_MainMenu_ModManager = str;
    return 0;
}

static inline void* stbi__malloc(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

static int stbi__paeth(int a, int b, int c)
{
    int p = a + b - c;
    int pa = abs(p - a);
    int pb = abs(p - b);
    int pc = abs(p - c);
    if (pa <= pb && pa <= pc) return a;
    if (pb <= pc) return b;
    return c;
}

int stbi_create_png_image_raw_MainMenu_ModManager(stbi__png* a, stbi_uc* raw, stbi__uint32 raw_len, int out_n, stbi__uint32 x, stbi__uint32 y, int depth, int color)
{
    stbi__context* s = a->s;
    stbi__uint32 i, j, stride = x * out_n;
    stbi__uint32 img_len, img_width_bytes;
    int k;
    int img_n = s->img_n;

    a->out = (stbi_uc*)stbi__malloc(x * y * out_n);
    if (!a->out) return stbi__err("outofmem");

    img_width_bytes = (((img_n * x * depth) + 7) >> 3);
    img_len = (img_width_bytes + 1) * y;
    if (s->img_x == x && s->img_y == y) {
        if (raw_len != img_len) return stbi__err("not enough pixels");
    } else {
        if (raw_len < img_len) return stbi__err("not enough pixels");
    }

    for (j = 0; j < y; ++j) {
        stbi_uc* cur = a->out + stride * j;
        stbi_uc* prior = cur - stride;
        int filter = *raw++;
        int filter_bytes = img_n;
        int width = x;
        if (filter > 4)
            return stbi__err("invalid filter");

        if (depth < 8) {
            cur += x * out_n - img_width_bytes;
            filter_bytes = 1;
            width = img_width_bytes;
        }

        if (j == 0) filter = first_row_filter_MainMenu_ModManager[filter];

        for (k = 0; k < filter_bytes; ++k) {
            switch (filter) {
            case STBI__F_none: cur[k] = raw[k]; break;
            case STBI__F_sub: cur[k] = raw[k]; break;
            case STBI__F_up: cur[k] = (stbi_uc)((raw[k] + prior[k]) & 255); break;
            case STBI__F_avg: cur[k] = (stbi_uc)((raw[k] + (prior[k] >> 1)) & 255); break;
            case STBI__F_paeth: cur[k] = (stbi_uc)((raw[k] + stbi__paeth(0, prior[k], 0)) & 255); break;
            case STBI__F_avg_first: cur[k] = raw[k]; break;
            case STBI__F_paeth_first: cur[k] = raw[k]; break;
            }
        }

        if (depth == 8) {
            if (img_n != out_n)
                cur[img_n] = 255;
            raw += img_n;
            cur += out_n;
            prior += out_n;
        } else {
            raw += 1;
            cur += 1;
            prior += 1;
        }

        if (depth < 8 || img_n == out_n) {
            int nk = (width - 1) * img_n;
            switch (filter) {
            case STBI__F_none: memcpy(cur, raw, nk); break;
            case STBI__F_sub:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + cur[k - filter_bytes]) & 255);
                break;
            case STBI__F_up:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + prior[k]) & 255);
                break;
            case STBI__F_avg:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + ((prior[k] + cur[k - filter_bytes]) >> 1)) & 255);
                break;
            case STBI__F_paeth:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - filter_bytes], prior[k], prior[k - filter_bytes])) & 255);
                break;
            case STBI__F_avg_first:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + (cur[k - filter_bytes] >> 1)) & 255);
                break;
            case STBI__F_paeth_first:
                for (k = 0; k < nk; ++k)
                    cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - filter_bytes], 0, 0)) & 255);
                break;
            }
            raw += nk;
        } else {
            switch (filter) {
            case STBI__F_none:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = raw[k];
                break;
            case STBI__F_sub:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + cur[k - out_n]) & 255);
                break;
            case STBI__F_up:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + prior[k]) & 255);
                break;
            case STBI__F_avg:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + ((prior[k] + cur[k - out_n]) >> 1)) & 255);
                break;
            case STBI__F_paeth:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - out_n], prior[k], prior[k - out_n])) & 255);
                break;
            case STBI__F_avg_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + (cur[k - out_n] >> 1)) & 255);
                break;
            case STBI__F_paeth_first:
                for (i = x - 1; i >= 1; --i, cur[img_n] = 255, raw += img_n, cur += out_n, prior += out_n)
                    for (k = 0; k < img_n; ++k)
                        cur[k] = (stbi_uc)((raw[k] + stbi__paeth(cur[k - out_n], 0, 0)) & 255);
                break;
            }
        }
    }

    if (depth < 8) {
        for (j = 0; j < y; ++j) {
            stbi_uc* cur = a->out + stride * j;
            stbi_uc* in = a->out + stride * j + x * out_n - img_width_bytes;
            stbi_uc scale = (color == 0) ? stbi_depth_scale_table_MainMenu_ModManager[depth] : 1;

            if (depth == 4) {
                for (k = x * img_n; k >= 2; k -= 2, ++in) {
                    *cur++ = scale * ((*in >> 4));
                    *cur++ = scale * ((*in) & 0x0f);
                }
                if (k > 0) *cur++ = scale * ((*in >> 4));
            } else if (depth == 2) {
                for (k = x * img_n; k >= 4; k -= 4, ++in) {
                    *cur++ = scale * ((*in >> 6));
                    *cur++ = scale * ((*in >> 4) & 0x03);
                    *cur++ = scale * ((*in >> 2) & 0x03);
                    *cur++ = scale * ((*in) & 0x03);
                }
                if (k > 0) *cur++ = scale * ((*in >> 6));
                if (k > 1) *cur++ = scale * ((*in >> 4) & 0x03);
                if (k > 2) *cur++ = scale * ((*in >> 2) & 0x03);
            } else if (depth == 1) {
                for (k = x * img_n; k >= 8; k -= 8, ++in) {
                    *cur++ = scale * ((*in >> 7));
                    *cur++ = scale * ((*in >> 6) & 0x01);
                    *cur++ = scale * ((*in >> 5) & 0x01);
                    *cur++ = scale * ((*in >> 4) & 0x01);
                    *cur++ = scale * ((*in >> 3) & 0x01);
                    *cur++ = scale * ((*in >> 2) & 0x01);
                    *cur++ = scale * ((*in >> 1) & 0x01);
                    *cur++ = scale * ((*in) & 0x01);
                }
                if (k > 0) *cur++ = scale * ((*in >> 7));
                if (k > 1) *cur++ = scale * ((*in >> 6) & 0x01);
                if (k > 2) *cur++ = scale * ((*in >> 5) & 0x01);
                if (k > 3) *cur++ = scale * ((*in >> 4) & 0x01);
                if (k > 4) *cur++ = scale * ((*in >> 3) & 0x01);
                if (k > 5) *cur++ = scale * ((*in >> 2) & 0x01);
                if (k > 6) *cur++ = scale * ((*in >> 1) & 0x01);
            }
            if (img_n != out_n) {
                int q;
                cur = a->out + stride * j;
                if (img_n == 1) {
                    for (q = x - 1; q >= 0; --q) {
                        cur[q * 2 + 1] = 255;
                        cur[q * 2 + 0] = cur[q];
                    }
                } else {
                    for (q = x - 1; q >= 0; --q) {
                        cur[q * 4 + 3] = 255;
                        cur[q * 4 + 2] = cur[q * 3 + 2];
                        cur[q * 4 + 1] = cur[q * 3 + 1];
                        cur[q * 4 + 0] = cur[q * 3 + 0];
                    }
                }
            }
        }
    }

    return 1;
}
}   // namespace ns_stbi_create_png_image_raw_MainMenu_ModManager

// @f4 0x140b63250  sdk/stb/stb_image.h:4140
namespace ns_stbi_create_png_image_MainMenu_ModManager {
struct ImageHeader {
    unsigned int width;
    unsigned int height;
    int bitsPerPixel;
};

struct Image {
    ImageHeader* header;
    uint8_t field_08[16];
    uint8_t* pixels;
};

struct HeapManager;

extern int MemoryManager_Instance_uiinitFence;
extern HeapManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(HeapManager* heap, int* initState);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, unsigned int alignment, bool flag);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, int alignment);
int stbi_create_png_image_raw_MainMenu_ModManager(Image* image, uint8_t* source, int remaining, int elementSize, int columns, int rows, int param5, int param6);

static inline void* AllocMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

static inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Interlaced image: decode seven passes and scatter each into the full-size buffer.
int stbi_create_png_image_MainMenu_ModManager(Image* a, uint8_t* image_data, int image_data_len, int out_n, int depth, int color, int interlaced)
{
    if (interlaced == 0)
        return stbi_create_png_image_raw_MainMenu_ModManager(a, image_data, image_data_len, out_n, a->header->width, a->header->height, depth, color);

    size_t totalSize = a->header->height * a->header->width * out_n;
    uint8_t* buffer = static_cast<uint8_t*>(AllocMemory(totalSize));

    for (int pass = 0; pass < 7; ++pass) {
        const int xorig[7] = { 0, 4, 0, 2, 0, 1, 0 };
        const int yorig[7] = { 0, 0, 4, 0, 2, 0, 1 };
        const int xspc[7] = { 8, 8, 4, 4, 2, 2, 1 };
        const int yspc[7] = { 8, 8, 8, 4, 4, 2, 2 };

        int columns = (a->header->width - xorig[pass] + xspc[pass] - 1) / xspc[pass];
        int rows = (a->header->height - yorig[pass] + yspc[pass] - 1) / yspc[pass];
        if (columns && rows) {
            unsigned int passSize = (((a->header->bitsPerPixel * columns * depth + 7) >> 3) + 1) * rows;
            if (!stbi_create_png_image_raw_MainMenu_ModManager(a, image_data, image_data_len, out_n, columns, rows, depth, color)) {
                FreeMemory(buffer);
                return 0;
            }

            for (int row = 0; row < rows; ++row) {
                for (int column = 0; column < columns; ++column) {
                    memcpy(
                        buffer + (row * yspc[pass] + yorig[pass]) * a->header->width * out_n + (column * xspc[pass] + xorig[pass]) * out_n,
                        a->pixels + (row * columns + column) * out_n,
                        out_n);
                }
            }

            FreeMemory(a->pixels);
            image_data += passSize;
            image_data_len -= passSize;
        }
    }
    a->pixels = buffer;
    return 1;
}
}   // namespace ns_stbi_create_png_image_MainMenu_ModManager

// @f4 0x140b63600  sdk/stb/stb_image.h:4182
namespace ns_stbi_compute_transparency_MainMenu_ModManager {
// stbi__compute_transparency: clears alpha where the pixel equals the tRNS colour tc.
int stbi_compute_transparency_MainMenu_ModManager(stbi__png* z, uint8_t tc[3], int out_n)
{
    stbi__context* s = z->s;
    uint32_t i, pixel_count = s->img_x * s->img_y;
    uint8_t* p = z->out;

    if (out_n == 2)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            p[1] = (p[0] == tc[0] ? 0 : 255);
            p += 2;
        }
    }
    else
    {
        for (i = 0; i < pixel_count; ++i)
        {
            if (p[0] == tc[0] && p[1] == tc[1] && p[2] == tc[2])
                p[3] = 0;
            p += 4;
        }
    }
    return 1;
}
}   // namespace ns_stbi_compute_transparency_MainMenu_ModManager

// @f4 0x140b63680  sdk/stb/stb_image.h:4207
namespace ns_stbi_expand_png_palette_MainMenu_ModManager {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const char* stbi_g_failure_reason_MainMenu_ModManager;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Allocates from the game heap, setting the heap up first if needed (STBI_MALLOC).
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Returns memory to the game heap, setting the heap up first if needed (STBI_FREE).
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}



// stbi__expand_png_palette: replaces the palette indices in out with 3- or 4-byte palette colours.
int stbi_expand_png_palette_MainMenu_ModManager(stbi__png* a, uint8_t* palette, int len, int pal_img_n)
{
    uint32_t i, pixel_count = a->s->img_x * a->s->img_y;
    uint8_t *p, *temp_out, *orig = a->out;

    p = (uint8_t*)GameHeapAlloc(pixel_count * pal_img_n);
    if (p == 0)
    {
        stbi_g_failure_reason_MainMenu_ModManager = "outofmem";
        return 0;
    }

    temp_out = p;

    if (pal_img_n == 3)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            int n = orig[i] * 4;
            p[0] = palette[n];
            p[1] = palette[n + 1];
            p[2] = palette[n + 2];
            p += 3;
        }
    }
    else
    {
        for (i = 0; i < pixel_count; ++i)
        {
            int n = orig[i] * 4;
            p[0] = palette[n];
            p[1] = palette[n + 1];
            p[2] = palette[n + 2];
            p[3] = palette[n + 3];
            p += 4;
        }
    }
    GameHeapFree(a->out);
    a->out = temp_out;

    (void)len;

    return 1;
}
}   // namespace ns_stbi_expand_png_palette_MainMenu_ModManager

// @f4 0x140b637f0  sdk/stb/stb_image.h:4257
namespace ns_stbi_de_iphone_MainMenu_ModManager {
extern int stbi_unpremultiply_on_load_MainMenu_ModManager;  // stbi__unpremultiply_on_load

// stbi__de_iphone: turns Apple's BGR(A) PNGs into RGB(A), unpremultiplying alpha when asked.
void stbi_de_iphone_MainMenu_ModManager(stbi__png* z)
{
    stbi__context* s = z->s;
    uint32_t i, pixel_count = s->img_x * s->img_y;
    uint8_t* p = z->out;

    if (s->img_out_n == 3)
    {
        for (i = 0; i < pixel_count; ++i)
        {
            uint8_t t = p[0];
            p[0] = p[2];
            p[2] = t;
            p += 3;
        }
    }
    else
    {
        if (stbi_unpremultiply_on_load_MainMenu_ModManager)
        {
            for (i = 0; i < pixel_count; ++i)
            {
                uint8_t a = p[3];
                uint8_t t = p[0];
                if (a)
                {
                    p[0] = p[2] * 255 / a;
                    p[1] = p[1] * 255 / a;
                    p[2] = t * 255 / a;
                }
                else
                {
                    p[0] = p[2];
                    p[2] = t;
                }
                p += 4;
            }
        }
        else
        {
            for (i = 0; i < pixel_count; ++i)
            {
                uint8_t t = p[0];
                p[0] = p[2];
                p[2] = t;
                p += 4;
            }
        }
    }
}
}   // namespace ns_stbi_de_iphone_MainMenu_ModManager

// @f4 0x140b638c0  sdk/stb/stb_image.h:4301
namespace ns_stbi_parse_png_file_MainMenu_ModManager {
// PNG header and chunk parser from the image loader.
// src: stb_image (public domain), stbi__parse_png_file

typedef unsigned char stbi_uc;
typedef unsigned int stbi__uint32;




extern const char *stbi_g_failure_reason_MainMenu_ModManager;
extern int stbi_de_iphone_flag_MainMenu_ModManager;
extern const unsigned char stbi_depth_scale_table_MainMenu_ModManager[9];
extern char str_XXXX_PNG_chunk_not_known_2[];

void stbi_refill_buffer_MainMenu_ModManager(stbi__context *s);
unsigned int stbi_get16be_MainMenu_ModManager(stbi__context *s);
int stbi_getn_MainMenu_ModManager(stbi__context *s, stbi_uc *out, int len);
void stbi_skip_MainMenu_ModManager(stbi__context *s, int n);
int stbi_check_png_header_MainMenu_ModManager(stbi__context *s);
void *stbi_zlib_decode_malloc_guesssize_headerflag_MainMenu_ModManager(void *data, int len, int raw_len, int *out_len, int flag);
int stbi_create_png_image_MainMenu_ModManager(stbi__png *z, stbi_uc *expanded, stbi__uint32 raw_len, int out_n, int depth, int color, int interlace);
int stbi_compute_transparency_MainMenu_ModManager(stbi__png *z, stbi_uc *tc, int out_n);
int stbi_de_iphone_MainMenu_ModManager(stbi__png *z);
int stbi_expand_png_palette_MainMenu_ModManager(stbi__png *z, stbi_uc *palette, stbi__uint32 pal_len, int out_n);
void *ourRealloc(void *p, unsigned int size);
void ourFree_BGSProcedureRange(void *p);

static inline stbi__uint32 stbi__get16be(stbi__context *s)
{
    return stbi_get16be_MainMenu_ModManager(s);
}

static inline stbi__uint32 stbi__get32be(stbi__context *s)
{
    stbi__uint32 z = stbi__get16be(s);
    return (z << 16) + stbi__get16be(s);
}

static inline stbi__pngchunk stbi__get_chunk_header(stbi__context *s)
{
    stbi__pngchunk c;
    c.length = stbi__get32be(s);
    c.type = stbi__get32be(s);
    return c;
}

static inline void stbi__skip_local(stbi__context *s, int n)
{
    if (n < 0) {
        s->img_buffer = s->img_buffer_end;
        return;
    }
    if (s->io.read) {
        int blen = (int)(s->img_buffer_end - s->img_buffer);
        if (blen < n) {
            s->img_buffer = s->img_buffer_end;
            ((void (*)(void *, int))s->io.skip)(s->io_user_data, n - blen);
            return;
        }
    }
    s->img_buffer += n;
}

static inline int stbi__err(const char *str, const char *detail)
{
    stbi_g_failure_reason_MainMenu_ModManager = str;
    return 0;
}

int stbi_parse_png_file_MainMenu_ModManager(stbi__png *z, int scan, int req_comp)
{
    stbi_uc palette[1024], pal_img_n = 0;
    stbi_uc has_trans = 0, tc[3];
    stbi__uint32 ioff = 0, idata_limit = 0, i, pal_len = 0;
    int first = 1, k, interlace = 0, color = 0, depth = 0, is_iphone = 0;
    stbi__context *s = z->s;

    z->expanded = 0;
    z->idata = 0;
    z->out = 0;

    if (!stbi_check_png_header_MainMenu_ModManager(s)) return 0;

    if (scan == 1) return 1;

    for (;;) {
        stbi__pngchunk c = stbi__get_chunk_header(s);
        switch (c.type) {
        case 0x43674249u: // CgBI
            is_iphone = 1;
            stbi__skip_local(s, c.length);
            break;
        case 0x49484452u: { // IHDR
            int comp, filter;
            if (!first) return stbi__err("multiple IHDR", "Corrupt PNG");
            first = 0;
            if (c.length != 13) return stbi__err("bad IHDR len", "Corrupt PNG");
            s->img_x = stbi__get32be(s);
            if (s->img_x > (1u << 24)) return stbi__err("too large", "Very large image (corrupt?)");
            s->img_y = stbi__get32be(s);
            if (s->img_y > (1u << 24)) return stbi__err("too large", "Very large image (corrupt?)");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer_MainMenu_ModManager(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                depth = value;
            }
            if (depth != 1 && depth != 2 && depth != 4 && depth != 8)
                return stbi__err("1/2/4/8-bit only", "PNG not supported: 1/2/4/8-bit only");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer_MainMenu_ModManager(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                color = value;
            }
            if (color > 6) return stbi__err("bad ctype", "Corrupt PNG");
            if (color == 3) pal_img_n = 3;
            else if (color & 1) return stbi__err("bad ctype", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer_MainMenu_ModManager(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                comp = value;
            }
            if (comp) return stbi__err("bad comp method", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer_MainMenu_ModManager(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                filter = value;
            }
            if (filter) return stbi__err("bad filter method", "Corrupt PNG");
            {
                stbi_uc value;
                if (s->img_buffer < s->img_buffer_end) {
                    value = *s->img_buffer++;
                } else if (s->read_from_callbacks) {
                    stbi_refill_buffer_MainMenu_ModManager(s);
                    value = *s->img_buffer++;
                } else {
                    value = 0;
                }
                interlace = value;
            }
            if (interlace > 1) return stbi__err("bad interlace method", "Corrupt PNG");
            if (!s->img_x || !s->img_y) return stbi__err("0-pixel image", "Corrupt PNG");
            if (!pal_img_n) {
                s->img_n = (color & 2 ? 3 : 1) + (color & 4 ? 1 : 0);
                if ((1u << 30) / s->img_x / s->img_n < s->img_y)
                    return stbi__err("too large", "Image too large to decode");
                if (scan == 2) return 1;
            } else {
                s->img_n = 1;
                if ((1u << 30) / s->img_x / 4 < s->img_y)
                    return stbi__err("too large", "Corrupt PNG");
            }
            break;
        }
        case 0x504c5445u: { // PLTE
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (c.length > 256 * 3) return stbi__err("invalid PLTE", "Corrupt PNG");
            pal_len = c.length / 3;
            if (pal_len * 3 != c.length) return stbi__err("invalid PLTE", "Corrupt PNG");
            for (i = 0; i < pal_len; ++i) {
                stbi_uc *p = palette + i * 4;
                stbi_uc *greenInput, *blueInput;
                {
                    stbi_uc value;
                    if (s->img_buffer < s->img_buffer_end) {
                        value = *s->img_buffer++;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer_MainMenu_ModManager(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    greenInput = s->img_buffer;
                    p[0] = value;
                }
                {
                    stbi_uc value;
                    if (greenInput < s->img_buffer_end) {
                        value = *greenInput;
                        s->img_buffer = greenInput + 1;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer_MainMenu_ModManager(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    blueInput = s->img_buffer;
                    p[1] = value;
                }
                {
                    stbi_uc value;
                    if (blueInput < s->img_buffer_end) {
                        value = *blueInput;
                        s->img_buffer = blueInput + 1;
                    } else if (s->read_from_callbacks) {
                        stbi_refill_buffer_MainMenu_ModManager(s);
                        value = *s->img_buffer++;
                    } else {
                        value = 0;
                    }
                    p[2] = value;
                }
                p[3] = 255;
            }
            break;
        }
        case 0x74524e53u: { // tRNS
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (z->idata) return stbi__err("tRNS after IDAT", "Corrupt PNG");
            if (pal_img_n) {
                if (scan == 2) { s->img_n = 4; return 1; }
                if (pal_len == 0) return stbi__err("tRNS before PLTE", "Corrupt PNG");
                if (c.length > pal_len) return stbi__err("bad tRNS len", "Corrupt PNG");
                pal_img_n = 4;
                for (i = 0; i < c.length; ++i)
                    {
                        stbi_uc value;
                        if (s->img_buffer < s->img_buffer_end) {
                            value = *s->img_buffer++;
                        } else if (s->read_from_callbacks) {
                            stbi_refill_buffer_MainMenu_ModManager(s);
                            value = *s->img_buffer++;
                        } else {
                            value = 0;
                        }
                        palette[i * 4 + 3] = value;
                    }
            } else {
                if (!(s->img_n & 1)) return stbi__err("tRNS with alpha", "Corrupt PNG");
                if (c.length != (stbi__uint32)s->img_n * 2)
                    return stbi__err("bad tRNS len", "Corrupt PNG");
                has_trans = 1;
                for (k = 0; k < s->img_n; ++k)
                    tc[k] = (stbi_uc)(stbi_get16be_MainMenu_ModManager(s) & 255) * stbi_depth_scale_table_MainMenu_ModManager[depth];
            }
            break;
        }
        case 0x49444154u: { // IDAT
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (pal_img_n && !pal_len) return stbi__err("no PLTE", "Corrupt PNG");
            if (scan == 2) { s->img_n = pal_img_n; return 1; }
            if ((int)(ioff + c.length) < (int)ioff) return 0;
            if (ioff + c.length > idata_limit) {
                stbi_uc *p;
                if (idata_limit == 0) idata_limit = c.length > 4096 ? c.length : 4096;
                while (ioff + c.length > idata_limit)
                    idata_limit *= 2;
                p = (stbi_uc *)ourRealloc(z->idata, idata_limit);
                if (p == 0) return stbi__err("outofmem", "Out of memory");
                z->idata = p;
            }
            if (!stbi_getn_MainMenu_ModManager(s, z->idata + ioff, c.length))
                return stbi__err("outofdata", "Corrupt PNG");
            ioff += c.length;
            break;
        }
        case 0x49454e44u: { // IEND
            stbi__uint32 raw_len, bpl;
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if (scan != 0) return 1;
            if (z->idata == 0) return stbi__err("no IDAT", "Corrupt PNG");
            bpl = (s->img_x * depth + 7) / 8;
            raw_len = bpl * s->img_y * s->img_n + s->img_y;
            z->expanded = (stbi_uc *)stbi_zlib_decode_malloc_guesssize_headerflag_MainMenu_ModManager(z->idata, ioff, raw_len, (int *)&raw_len, !is_iphone);
            if (z->expanded == 0) return 0;
            ourFree_BGSProcedureRange(z->idata);
            z->idata = 0;
            if ((req_comp == s->img_n + 1 && req_comp != 3 && !pal_img_n) || has_trans)
                s->img_out_n = s->img_n + 1;
            else
                s->img_out_n = s->img_n;
            if (!stbi_create_png_image_MainMenu_ModManager(z, z->expanded, raw_len, s->img_out_n, depth, color, interlace))
                return 0;
            if (has_trans)
                if (!stbi_compute_transparency_MainMenu_ModManager(z, tc, s->img_out_n)) return 0;
            if (is_iphone && stbi_de_iphone_flag_MainMenu_ModManager && s->img_out_n > 2)
                stbi_de_iphone_MainMenu_ModManager(z);
            if (pal_img_n) {
                s->img_n = pal_img_n;
                s->img_out_n = pal_img_n;
                if (req_comp >= 3) s->img_out_n = req_comp;
                if (!stbi_expand_png_palette_MainMenu_ModManager(z, palette, pal_len, s->img_out_n))
                    return 0;
            }
            ourFree_BGSProcedureRange(z->expanded);
            z->expanded = 0;
            return 1;
        }
        default:
            if (first) return stbi__err("first not IHDR", "Corrupt PNG");
            if ((c.type & (1u << 29)) == 0) {
                str_XXXX_PNG_chunk_not_known_2[0] = (char)(c.type >> 24);
                str_XXXX_PNG_chunk_not_known_2[1] = (char)(c.type >> 16);
                str_XXXX_PNG_chunk_not_known_2[2] = (char)(c.type >> 8);
                str_XXXX_PNG_chunk_not_known_2[3] = (char)(c.type >> 0);
                return stbi__err(str_XXXX_PNG_chunk_not_known_2, "PNG not supported: unknown PNG chunk type");
            }
            stbi_skip_MainMenu_ModManager(s, c.length);
            break;
        }
        stbi__get32be(s);
    }
}
}   // namespace ns_stbi_parse_png_file_MainMenu_ModManager

// @f4 0x140b642d0  sdk/stb/stb_image.h:4458
namespace ns_stbi_do_png_MainMenu_ModManager {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const char* stbi_g_failure_reason_MainMenu_ModManager;  // stbi__g_failure_reason

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed (STBI_FREE).
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}



enum
{
    STBI__SCAN_load = 0
};

int stbi_parse_png_file_MainMenu_ModManager(stbi__png* z, int scan, int req_comp);                                          // stbi__parse_png_file
uint8_t* stbi_convert_format_MainMenu_ModManager(uint8_t* data, int img_n, int req_comp, uint32_t x, uint32_t y);           // stbi__convert_format

// stbi__do_png: decodes the PNG, converting it to req_comp channels when asked.
uint8_t* stbi_do_png_MainMenu_ModManager(stbi__png* p, int* x, int* y, int* n, int req_comp)
{
    uint8_t* result = 0;
    if (req_comp < 0 || req_comp > 4)
    {
        stbi_g_failure_reason_MainMenu_ModManager = "bad req_comp";
        return 0;
    }
    if (stbi_parse_png_file_MainMenu_ModManager(p, STBI__SCAN_load, req_comp))
    {
        result = p->out;
        p->out = 0;
        if (req_comp && req_comp != p->s->img_out_n)
        {
            result = stbi_convert_format_MainMenu_ModManager(result, p->s->img_out_n, req_comp, p->s->img_x, p->s->img_y);
            p->s->img_out_n = req_comp;
            if (result == 0)
                return result;
        }
        *x = p->s->img_x;
        *y = p->s->img_y;
        if (n)
            *n = p->s->img_out_n;
    }
    GameHeapFree(p->out);
    p->out = 0;
    GameHeapFree(p->expanded);
    p->expanded = 0;
    GameHeapFree(p->idata);
    p->idata = 0;

    return result;
}
}   // namespace ns_stbi_do_png_MainMenu_ModManager

// @f4 0x140b64460  game/interface/menus/MainMenu_ModManager.cpp:96
namespace ns_ModManagerPluginUtility_GetManifestFilepath {
struct Value;

struct ObjectInterface
{
    bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* object, const char* name, Value* value, bool isDisplayObject) const throw();
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* object) throw();
};

struct Value
{
    ObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        void* object;
        int32_t intValue;
        const char* string;
        const char** managedString;
    };
    uint64_t dataAux;

    Value() : objectInterface(0), type(0)
    {
    }

    ~Value()
    {
        if (IsManaged())
        {
            objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    bool IsManaged() const
    {
        return (type & 0x40) != 0;
    }

    uint32_t GetType() const
    {
        return type & 0x8F;
    }

    bool IsDisplayObject() const
    {
        return GetType() == 10;
    }

    int32_t GetInt() const
    {
        return intValue;
    }

    const char* GetString() const
    {
        return IsManaged() ? *managedString : string;
    }

    bool GetMember(const char* name, Value* value) const
    {
        return objectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(object, name, value, IsDisplayObject());
    }
};

struct ManifestMembers
{
    Value contentId;
    Value version;
};

struct BSFixedString
{
    const void* entry;

    BSFixedString& BSFixedString_operator_shl(const char* text) throw();
};

struct ManifestPathString
{
    char buffer[0x104];
    char* data;
    uint16_t size;
    uint16_t capacity;

    ManifestPathString() : data(0), size(0), capacity(0)
    {
    }

    void BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(const char* format, ...) throw();

    const char* c_str() const
    {
        return data ? data : "";
    }
};

struct BSGameDataSystemUtility
{
    void** vtable;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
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
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t pcCacheDrivePartitionPrefixesA;
    uint64_t unk440;
    uint32_t uiAttributes;
    char dataPath[0x104];
};

BSGameDataSystemUtility* BSGameDataSystemUtility_QInstance() throw();

extern const char* sModsDownloadDirectory_uValue_str;

// Builds the manifest path of a Creation Club entry from its contentId and version members.
void ModManagerPluginUtility_GetManifestFilepath(const Value* arModDataObj, BSFixedString& arManifestFile)
{
    ManifestPathString strmanifestFilename;
    ManifestMembers contentIdVal;
    const char* id = 0;
    int32_t number = 0;
    bool found = false;
    if (arModDataObj->GetMember("contentId", &contentIdVal.contentId) && arModDataObj->GetMember("localVersion", &contentIdVal.version) && contentIdVal.version.GetType() == 3)
    {
        number = contentIdVal.version.GetInt();
        id = contentIdVal.contentId.GetString();
        found = true;
    }
    else if (arModDataObj->GetMember("contentId", &contentIdVal.contentId) && arModDataObj->GetMember("version", &contentIdVal.version) && contentIdVal.version.GetType() == 3)
    {
        number = contentIdVal.version.GetInt();
        id = contentIdVal.contentId.GetString();
        found = true;
    }
    if (found)
    {
        const char* prefix = sModsDownloadDirectory_uValue_str;
        const char* dataPath = BSGameDataSystemUtility_QInstance()->dataPath;
        strmanifestFilename.BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF("%s%s/%s-%d.manifest", dataPath, prefix, id, number);
    }
    arManifestFile.BSFixedString_operator_shl(strmanifestFilename.c_str());
}
}   // namespace ns_ModManagerPluginUtility_GetManifestFilepath

// @f4 0x140b64c80  game/interface/menus/MainMenu_ModManager.cpp:230
namespace ns_ModManagerPluginUtility_GetNumberOfModsInDataFolder {
// src: PC_PDB_2019 0x140b64c80
// unsigned int ModManagerPluginUtility::GetNumberOfModsInDataFolder() (Game/Interface/Menus/MainMenu_ModManager.cpp):
// counts the loaded files that are neither DLC masters nor Creation Club files, minus the game master.

// src: PC_PDB_2019 (TESFile, reduced)
class TESFile
{
public:
    char unk00[0x70];
    char cFileName[260];   // 70
};

// src: PC_PDB_2019 (TESDataHandler, reduced)
class TESDataHandler
{
public:
    char unk000[0xfb0];
    BSSimpleList<TESFile*> listFiles;   // fb0
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (BSGameDataSystemUtility)
class BSGameDataSystemUtility
{
public:
    static bool IsDLCMasterOrCCFile(const char* apFileName);
};

// src: PC_PDB_2019 (ModManagerPluginUtility)
class ModManagerPluginUtility
{
public:
    static unsigned int GetNumberOfModsInDataFolder();
};

unsigned int ModManagerPluginUtility::GetNumberOfModsInDataFolder()
{
    unsigned int count = 0;
    for (BSSimpleList<TESFile*>* node = &BSTSingletonSDMBase_pinstanceS_TESDataHandler->listFiles; node; node = node->m_pkNext) {
        if (!node->m_pkNext && !node->m_item)
            break;
        if (!BSGameDataSystemUtility::IsDLCMasterOrCCFile(node->m_item->cFileName))
            ++count;
    }
    if (count)
        --count;
    return count;
}
}   // namespace ns_ModManagerPluginUtility_GetNumberOfModsInDataFolder

// @f4 0x140b64cf0  game/interface/menus/MainMenu_ModManager.cpp:516
namespace ns_ModManager_CanInstallPlugin {
// src: modding community
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arString) const { return pString == arString.pString; }

    const char* pString;
};

// src: PC_PDB_2019 (layout: listMasters at +0x338)
class TESFile {
public:
    bool HasAllMasters() const;

    char unk000[0x338];
    BSSimpleList<char*> listMasters;
};

// The names of the plugins already installed (a BSTArray<BSFixedString>: data, then the count at +0x10).
extern BSFixedString* ModManager_BlacklistedPluginFiles;
extern uint32_t ModManager_BlacklistedPluginFiles_iSize;

inline int FindInstalledPlugin(const BSFixedString& arName) {
    int index = -1;
    for (uint32_t i = 0; i < ModManager_BlacklistedPluginFiles_iSize && index == -1; ++i) {
        if (ModManager_BlacklistedPluginFiles[i] == arName)
            index = i;
    }
    return index;
}

namespace ModManager {

// A plugin can be installed when all its masters are present and none of them is already installed.
// src: PC_PDB_2019 0x140b64cf0
bool CanInstallPlugin(TESFile* apPluginFile) {
    if (!apPluginFile || !apPluginFile->HasAllMasters())
        return false;
    BSSimpleList<char*>* pNode = &apPluginFile->listMasters;
    if (pNode) {
        while (pNode->m_pkNext || pNode->m_item) {
            if (FindInstalledPlugin(BSFixedString(pNode->m_item)) != -1)
                return false;
            pNode = pNode->m_pkNext;
            if (!pNode)
                break;
        }
        return true;
    }
    return true;
}

}
}   // namespace ns_ModManager_CanInstallPlugin

// @f4 0x140b64dc0  game/interface/menus/MainMenu_ModManager.cpp:1103
namespace ns_ModManager_StartInitModManager {
class Value;

// The interface a managed value calls to hold or release its data.
class ObjectInterface {
public:
    void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
};

// A user-interface value: an interface, a type whose bit 6 marks managed data, the data and one more field.
class Value {
public:
    bool IsManaged() const
    {
        return ((type >> 6) & 1) != 0;
    }

    Value& operator=(const Value& other)
    {
        if (this != &other) {
            if (IsManaged()) {
                objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, data);
                objectInterface = nullptr;
            }
            type = other.type;
            data = other.data;
            unk18 = other.unk18;
            if (other.IsManaged()) {
                objectInterface = other.objectInterface;
                objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, data);
            }
        }
        return *this;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* data;
    uint64_t unk18;
};

struct BSBethesdaPlatform {
    uint64_t unk00;
    uint16_t unk08;
    bool unk0A;
};

extern BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
void BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(BSBethesdaPlatform* object, uint32_t mode);
void BSPlatform_BSBethesdaPlatform_Initialize(BSBethesdaPlatform* object, void* unknown1, void* unknown2);

extern Value ModManager_ManagerObj;
extern Value ModManager_LoginObj;
extern Value ModManager_LibraryPluginArray;
extern uint32_t ModManager_ModDataInitState;
extern uint32_t ModManager_QueuedActions;

void ModManager_ShowSpinnerText(const char* text);

// Stores the three values, clears the counter and starts with the initializing text.
void ModManager_StartInitModManager(const Value& arManagerObj, const Value& arLoginObj, const Value& arPluginArray)
{
    BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(BSTSingletonSDMBase_pinstanceS_BSPlatform, BSPlatform::BizInt::OpenModsMenu);
    if (!BSTSingletonSDMBase_pinstanceS_BSPlatform->unk0A) {
        BSPlatform_BSBethesdaPlatform_Initialize(BSTSingletonSDMBase_pinstanceS_BSPlatform, nullptr, nullptr);
    }
    ModManager_ManagerObj = arManagerObj;
    ModManager_LoginObj = arLoginObj;
    ModManager_LibraryPluginArray = arPluginArray;
    ModManager_ModDataInitState = 0;
    ModManager_ShowSpinnerText("$Initializing...");
    ModManager_QueuedActions |= 1;
}
}   // namespace ns_ModManager_StartInitModManager

// @f4 0x140b65730  game/interface/menus/MainMenu_ModManager.cpp:1281
namespace ns_ModManager_onLoginSuccess {

extern uint32_t ModManager_QueuedActions;

void ModManager_ShowSpinnerText(const char*);

void ModManager_onLoginSuccess()
{
    ModManager_ShowSpinnerText("$Waiting for data...");
    ModManager_QueuedActions |= 2;
}
}   // namespace ns_ModManager_onLoginSuccess

// @f4 0x140b65b40  game/interface/menus/MainMenu_ModManager.cpp:1330
namespace ns_ModManager_onInitEULAAccepted {

extern uint32_t ModManager_QueuedActions;

void ModManager_ShowSpinnerText(const char*);

void ModManager_onInitEULAAccepted()
{
    ModManager_ShowSpinnerText("$Waiting for data...");
    ModManager_QueuedActions |= 2;
}
}   // namespace ns_ModManager_onInitEULAAccepted

// @f4 0x140b67a20  game/interface/menus/MainMenu_ModManager.cpp:1083
namespace ns_ModManager_InitModsStagingFolders {
class BSString;

// Fixed-size text buffer that formats into itself.
struct PathString {
	char buffer[0x104];
	char* data;
	uint16_t size;
	uint16_t capacity;

	PathString() : data(0), size(0), capacity(0) {}

	void BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(const char* format, ...) throw();

	const char* c_str() const { return data ? data : ""; }
};

struct DataSystem {
	uint8_t unk000[0x44c];
	char dataPath[0x104]; // 44c
};

DataSystem* BSGameDataSystemUtility_QInstance() throw();
void BSSystemDir_MakeDir(const char* path);
void BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSString* string, const char* format, ...);

extern const char* sModsDownloadDirectory_uValue_str;
extern BSString ModManager_strCKMDownloadFolder;

void ModManager_InitModsStagingFolders()
{
	const char* prefix = sModsDownloadDirectory_uValue_str;
	PathString strPath;
	strPath.BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF("%s%s", BSGameDataSystemUtility_QInstance()->dataPath, prefix);
	BSSystemDir_MakeDir(strPath.c_str());
	strPath.BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF("%sdata", BSGameDataSystemUtility_QInstance()->dataPath);
	BSSystemDir_MakeDir(strPath.c_str());
	prefix = sModsDownloadDirectory_uValue_str;
	BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&ModManager_strCKMDownloadFolder, "%s%s/", BSGameDataSystemUtility_QInstance()->dataPath, prefix);
}
}   // namespace ns_ModManager_InitModsStagingFolders

// @f4 0x140b67af0  game/interface/menus/MainMenu_ModManager.cpp:819
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_StringStringBnetCallbackFn {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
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

}  // namespace GFx
}  // namespace Scaleform


// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT& operator=(const C* string)
    {
        Set(string, 0);
        return *this;
    }
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, size_t length);
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request whose answer is two strings.  src: reasoned (the strings at +0x20 and +0x30)
    struct StringStringRequest : AsyncModRequest {
        BSString first;    // +20
        BSString second;   // +30
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // src: PC_PDB_2019 (bound name)
    void StringStringBnetCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const char* apString1, const char* apString2);
}

// Stores Bethesda.net's answer of two strings in the pending request it belongs to.  src: PC_PDB_2019 0x140b67af0
void ModManager::StringStringBnetCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const char* apString1, const char* apString2)
{
    ModManager_AsyncLogLock.LockForRead();
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < ModManager_AsyncRequestLog.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (ModManager_AsyncRequestLog[i]->handle == aRequestID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        StringStringRequest* request = static_cast<StringStringRequest*>(ModManager_AsyncRequestLog[index]);
        request->result = aeResult;
        request->first = apString1;
        request->second = apString2;
    }
    ModManager_AsyncLogLock.UnlockRead();
}
}   // namespace ns_ModManager_StringStringBnetCallbackFn
#pragma pop_macro("SF_INLINE")

// @f4 0x140b67bc0  game/interface/menus/MainMenu_ModManager.cpp:1799
namespace ns_ModManager_AddDataEntries {
namespace Scaleform { namespace GFx {
struct Value {
    struct ObjectInterface {
        bool GetMember(void* object, const char* member, Value* out, bool displayObject) throw();
        void ObjectRelease(Value* value, void* object) throw();
        bool PushBack(void* array, const Value* value) throw();
    };

    ObjectInterface* interface;
    uint32_t type;
    union {
        void* object;
        int32_t integer;
    } data;
    uint64_t valueStorage;
    Value() throw() : interface(0), type(0) {}
    ~Value() throw() {
        bool owned = (type >> 6) & 1;
        if (owned)
            interface->ObjectRelease(this, data.object);
    }
};
}}
using Scaleform::GFx::Value;

struct Entry {
    char unknown00[0x48];
    const char* name;
    char unknown50[0x158 - 0x50];
};

void ModManager_AddModInfoToMap(Entry* entry) throw();
bool BSPlatform_BSUserContent_IsDownloadable(Entry* entry) throw();

extern Value::ObjectInterface* ModManager_ModsDataMap;
extern uint32_t ModManager_ModsDataMap_Type;
extern void* ModManager_ModsDataMap_mValue_IValue;

struct EntryList {
    Entry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    Entry* begin() { return size == 0 ? 0 : data; }
};

void ModManager_AddDataEntries(EntryList* arSearchResults, Value* arEntryArray)
{
    for (Entry* it = arSearchResults->begin(); it != (arSearchResults->size == 0 ? 0 : arSearchResults->data + arSearchResults->size); ++it) {
        ModManager_AddModInfoToMap(it);
        Value newObject;
        if (BSPlatform_BSUserContent_IsDownloadable(it)) {
            const char* name = it->name;
            if (!name)
                name = "";
            if (ModManager_ModsDataMap->GetMember(ModManager_ModsDataMap_mValue_IValue, name, &newObject, (ModManager_ModsDataMap_Type & 0x8f) == 10))
                arEntryArray->interface->PushBack(arEntryArray->data.object, &newObject);
        }
    }
}
}   // namespace ns_ModManager_AddDataEntries

// @f4 0x140b687d0  game/interface/menus/MainMenu_ModManager.cpp:1897
namespace ns_ModManager_AddModDataToPluginArray {
// Generic value record: object handle, type word with flags, and a data word.
struct Value {
    void* obj;              // +0x00
    unsigned int Type;      // +0x08 (low 5 bits: kind, bit 6: refcounted)
    unsigned int pad;       // +0x0c
    void* data;             // +0x10
    char tail[8];           // +0x18
};

extern Value ModManager_LibraryPluginArray;

static inline bool IsObjectKind(unsigned int t) { return (t & 0x8f) == 0xa; }
static inline bool IsRefcounted(unsigned int t) { return ((t >> 6) & 1) != 0; }

unsigned int Scaleform_GFx_Value_ObjectInterface_GetArraySize(void* obj, void* data);
void Scaleform_GFx_Value_ObjectInterface_GetElement(void* obj, void* data, unsigned int index, Value* out);
void Scaleform_GFx_Value_ObjectInterface_GetMember(void* obj, void* data, const char* name, Value* out, bool isObject);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* obj, void* data, const char* name, Value* in, bool isObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* obj, Value* value, void* data);

// Walks a generic array; for each element whose filename matches, stores the source value into its dataObj member.
void ModManager_AddModDataToPluginArray(const char* astrPluginName, Value* arModDataObj)
{
    unsigned int count;
    if ((ModManager_LibraryPluginArray.Type & 0x8f) == 9)
        count = Scaleform_GFx_Value_ObjectInterface_GetArraySize(ModManager_LibraryPluginArray.obj, ModManager_LibraryPluginArray.data);
    else
        count = 0;

    for (unsigned int i = 0; i < count; ++i) {
        Value pluginObj;
        Value currentText;
        Value tempVal;
        pluginObj.obj = nullptr; pluginObj.Type = 0;
        currentText.obj = nullptr; currentText.Type = 0;
        tempVal.obj = nullptr; tempVal.Type = 0;

        Scaleform_GFx_Value_ObjectInterface_GetElement(ModManager_LibraryPluginArray.obj, ModManager_LibraryPluginArray.data, i, &pluginObj);
        Scaleform_GFx_Value_ObjectInterface_GetMember(pluginObj.obj, pluginObj.data, "filename", &currentText, IsObjectKind(pluginObj.Type));
        void* fieldData = IsRefcounted(currentText.Type) ? *static_cast<void**>(currentText.data) : currentText.data;
        if (_stricmp(astrPluginName, static_cast<const char*>(fieldData)) == 0) {
            Scaleform_GFx_Value_ObjectInterface_GetMember(arModDataObj->obj, arModDataObj->data, "text", &tempVal, IsObjectKind(arModDataObj->Type));
            Scaleform_GFx_Value_ObjectInterface_SetMember(pluginObj.obj, pluginObj.data, "text", &tempVal, IsObjectKind(pluginObj.Type));
            Scaleform_GFx_Value_ObjectInterface_SetMember(pluginObj.obj, pluginObj.data, "dataObj", arModDataObj, IsObjectKind(pluginObj.Type));
        }
        if (IsRefcounted(tempVal.Type)) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(tempVal.obj, &tempVal, tempVal.data);
            tempVal.obj = nullptr;
        }
        bool fieldRef = IsRefcounted(currentText.Type);
        tempVal.Type = 0;
        if (fieldRef) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(currentText.obj, &currentText, currentText.data);
            currentText.obj = nullptr;
        }
        bool elemRef = IsRefcounted(pluginObj.Type);
        currentText.Type = 0;
        if (elemRef) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pluginObj.obj, &pluginObj, pluginObj.data);
            pluginObj.obj = nullptr;
        }
    }
}

}   // namespace ns_ModManager_AddModDataToPluginArray

// @f4 0x140b69ed0  game/interface/menus/MainMenu_ModManager.cpp:3589
namespace ns_ModManager_InstallMod {

extern void* ModManager_ManagerObj;
extern uint32_t ModManager_ManagerObj_Type;
extern void* ModManager_ManagerObj_mValue_IValue;

uint8_t ModManager_InstallMod_NoUpdate(void*);
void ModManager_SetLoadedPlugins(bool);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, int, const char*, void*, int64_t, bool);

void ModManager_InstallMod(void* arModEntry)
{
    if (ModManager_InstallMod_NoUpdate(arModEntry) != 0) {
        Scaleform_GFx_Value_ObjectInterface_Invoke(ModManager_ManagerObj, ModManager_ManagerObj_mValue_IValue, 0, "onDataObjectChange", arModEntry, 1, (ModManager_ManagerObj_Type & 143) == 10);
        ModManager_SetLoadedPlugins(true);
    }
}
}   // namespace ns_ModManager_InstallMod

// @f4 0x140b6a380  game/interface/menus/MainMenu_ModManager.cpp:3631
namespace ns_ModManager_UninstallMod {
extern void* ModManager_ManagerObj;
extern uint32_t ModManager_ManagerObj_Type;
extern void* ModManager_ManagerObj_mValue_IValue;

void ModManager_UninstallMod_NoUpdate(void*);
void ModManager_SetLoadedPlugins(bool);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, int, const char*, void*, uint64_t, bool);

void ModManager_UninstallMod(void* arModEntry)
{
    ModManager_UninstallMod_NoUpdate(arModEntry);
    Scaleform_GFx_Value_ObjectInterface_Invoke(ModManager_ManagerObj, ModManager_ManagerObj_mValue_IValue, 0, "onDataObjectChange", arModEntry, 1, (ModManager_ManagerObj_Type & 143) == 10);
    ModManager_SetLoadedPlugins(true);
}
}   // namespace ns_ModManager_UninstallMod

// @f4 0x140b6a680  game/interface/menus/MainMenu_ModManager.cpp:3655
namespace ns_ModManager_UninstallMod_NonBNet {
// A loaded value: the tag word at +8 carries the pointer/reference bit 0x40,
// the payload is at +0x10.  src: reasoned name
struct LoadedValue {
    void* object;    // +0x00
    uint32_t type;   // +0x08
    char pad0c[4];   // +0x0c
    void* payload;   // +0x10
    void* extra;     // +0x18
};

// The object whose loaded state is being refreshed.  src: reasoned name
struct Value {
    void* resource;   // +0x00
    uint32_t flags;   // +0x08
    char pad0c[4];    // +0x0c
    void* argument;   // +0x10
};

// The manager that owns the named-entry table used by the string lookup.
// src: reasoned name
struct AssetManager {
    char pad00[0xfb0];
    void* entries;  // +0xfb0
};

extern "C" AssetManager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

extern "C" void Scaleform_GFx_Value_ObjectInterface_GetMember(void* resource, void* argument, const char* name,
                              LoadedValue* value, bool flag);
extern "C" void* TESDataHandler_GetListFile(AssetManager* manager, const char* name);
extern "C" void TESFile_SetChecked(void* entry, bool flag);
extern "C" void ModManager_SetLoadedPlugins(bool flag);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* object, LoadedValue* value, void* payload);

// Loads the named value for the holder, clears the matching table entry and
// releases the temporary value.  src: reasoned name
extern "C" void ModManager_UninstallMod_NonBNet(Value* arModEntry)
{
    LoadedValue pluginNameVal;
    pluginNameVal.object = NULL;
    pluginNameVal.type = 0;

    bool flag = (arModEntry->flags & 0x8f) == 0xa;
    Scaleform_GFx_Value_ObjectInterface_GetMember(arModEntry->resource, arModEntry->argument, "filename", &pluginNameVal, flag);

    unsigned char indirect = (unsigned char)(pluginNameVal.type >> 6);
    const char* name;
    if ((indirect & 1) != 0)
        name = *(const char**)pluginNameVal.payload;
    else
        name = (const char*)pluginNameVal.payload;

    void* entry = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, name);
    if (entry != NULL)
        TESFile_SetChecked(entry, false);

    ModManager_SetLoadedPlugins(true);

    indirect = (unsigned char)(pluginNameVal.type >> 6);
    if ((indirect & 1) != 0)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pluginNameVal.object, &pluginNameVal, pluginNameVal.payload);
}
}   // namespace ns_ModManager_UninstallMod_NonBNet

// @f4 0x140b6a720  game/interface/menus/MainMenu_ModManager.cpp:2191
namespace ns_ModManager_SearchForMods {
struct TextStorage
{
    char* pString; // +0x0
    uint32_t lenMax; // +0x8
    uint32_t padC; // +0xc
};

struct CategoriesStorage
{
    void* data; // +0x0
    uint32_t capacity; // +0x8
    uint32_t padC; // +0xc
    uint32_t size; // +0x10
    uint32_t pad14; // +0x14
};

struct SearchParamsStorage
{
    int iPage; // +0x0
    int iCount; // +0x4
    int searchOrder; // +0x8
    uint32_t padC; // +0xc
    TextStorage sSearchText; // +0x10
    TextStorage sSearchAuthor; // +0x20
    CategoriesStorage Categories; // +0x30
};

struct ValueStorage
{
    void* pObject; // +0x0
    int type; // +0x8
    uint32_t padC; // +0xc
    uint64_t mValue; // +0x10
    uint64_t dataAux; // +0x18
};

struct FuncStorage
{
    volatile char* pString; // +0x0
    uint32_t lenMax; // +0x8
    uint32_t padC; // +0xc
    void* unused10; // +0x10
    void* funcPtr; // +0x18
};

struct AsyncRequest
{
    uint8_t pad0[0x20];
    int32_t field20; // +0x20
};

struct MovieHolder
{
    void* pad0; // +0x0
    volatile void* movie; // +0x8
};

extern int uiDefaultNumSearchResults_uValue_str;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char ModManager_AsyncLogLock[];
extern unsigned char str_empty[];
extern unsigned char std_Func_impl_vftable_Callable_fun_BSTArray_BSUserContent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern void* ModManager_ModsCategoryArray;
extern void* ModManager_ModsCategoryArray_mValue_IValue;
extern MovieHolder* volatile ModManager_ManagerObj;

void BSReadWriteLock_LockForWrite(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int);
int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(void*, const char*, ...);
void UIUtils_CreateManagedString(void*, void*, const char*);
bool Scaleform_GFx_Value_ObjectInterface_GetElement(void*, void*, unsigned int, void*);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void*, uint64_t, const char*, void*, bool) throw();
extern "C" void* operator_new(int);
void* ModManager_CategorySearchRequest_ctor(void*, int, uint64_t, const char*);
void ModManager_AddAsyncRequest_NoCreate(AsyncRequest*);
void ModManager_SearchContentCallbackFn();
uint64_t BSPlatform_BSBethesdaPlatform_SearchContentAsync(void*, void*, void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* BSTArray_dtor_CreationClubMenu(void*);
void BSReadWriteLock_UnlockWrite(void*);

static inline void FreeMemoryBlock(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

static inline void DestroyValue(ValueStorage* value)
{
    if ((((uint8_t)((unsigned int)value->type >> 6)) & 1) != 0)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value->pObject, value, (void*)value->mValue);
        value->pObject = 0;
    }
    value->type = 0;
}

void ModManager_SearchForMods(const char* astrSearchText)
{
    BSReadWriteLock_LockForWrite(ModManager_AsyncLogLock);
    SearchParamsStorage searchParams;
    searchParams.iPage = 1;
    searchParams.iCount = 500;
    searchParams.searchOrder = 0;
    searchParams.sSearchText.pString = 0;
    searchParams.sSearchText.lenMax = 0;
    searchParams.sSearchAuthor.pString = 0;
    searchParams.sSearchAuthor.lenMax = 0;
    BSTArrayHeapAllocator_ctor(&searchParams.Categories);
    BSTArrayBase_ctor((uint8_t*)&searchParams.Categories + 0x10);
    searchParams.iPage = 1;
    searchParams.iCount = uiDefaultNumSearchResults_uValue_str > 0 ? uiDefaultNumSearchResults_uValue_str : 1;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&searchParams.sSearchText, (void*)astrSearchText, 0);

    ValueStorage categoryObj;
    ValueStorage categoryTitle;
    FuncStorage strCategoryTitle;
    categoryObj.pObject = 0;
    categoryObj.type = 0;
    categoryTitle.pObject = 0;
    categoryTitle.type = 0;
    strCategoryTitle.pString = 0;
    strCategoryTitle.lenMax = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&strCategoryTitle, "$$ResultsFor '%s'", astrSearchText);
    MovieHolder* holder = (&ModManager_ManagerObj)[0];
    void* strPtr = (void*)strCategoryTitle.pString;
    void* movie = (void*)(&holder->movie)[0];
    UIUtils_CreateManagedString(movie, &categoryTitle, strPtr != 0 ? (const char*)strPtr : (const char*)str_empty);
    Scaleform_GFx_Value_ObjectInterface_GetElement(ModManager_ModsCategoryArray, ModManager_ModsCategoryArray_mValue_IValue, 1, &categoryObj);
    Scaleform_GFx_Value_ObjectInterface_SetMember(categoryObj.pObject, categoryObj.mValue, "text", &categoryTitle, (categoryObj.type & 0x8f) == 10);

    strCategoryTitle.pString = (char*)std_Func_impl_vftable_Callable_fun_BSTArray_BSUserContent;
    *(void**)&strCategoryTitle.lenMax = (void*)&ModManager_SearchContentCallbackFn;
    strCategoryTitle.funcPtr = &strCategoryTitle;
    uint64_t requestId = BSPlatform_BSBethesdaPlatform_SearchContentAsync(BSTSingletonSDMBase_pinstanceS_BSPlatform, &searchParams, &strCategoryTitle);
    AsyncRequest* pRequest;
    if (requestId == (uint64_t)-1)
    {
        pRequest = 0;
    }
    else
    {
        void* mem = operator_new(0x40);
        if (mem != 0)
        {
            pRequest = (AsyncRequest*)ModManager_CategorySearchRequest_ctor(mem, ModManager::ART_CATEGORY_REFRESH, requestId, 0);
        }
        else
        {
            pRequest = 0;
        }
        ModManager_AddAsyncRequest_NoCreate(pRequest);
    }
    pRequest->field20 = 1;

    if (strPtr != 0)
    {
        FreeMemoryBlock(strPtr);
    }
    DestroyValue(&categoryTitle);
    DestroyValue(&categoryObj);
    BSTArray_dtor_CreationClubMenu(&searchParams.Categories);
    if (searchParams.sSearchAuthor.pString != 0)
    {
        FreeMemoryBlock(searchParams.sSearchAuthor.pString);
        searchParams.sSearchAuthor.pString = 0;
    }
    if (searchParams.sSearchText.pString != 0)
    {
        FreeMemoryBlock(searchParams.sSearchText.pString);
        searchParams.sSearchText.pString = 0;
    }
    BSReadWriteLock_UnlockWrite(ModManager_AsyncLogLock);
}
}   // namespace ns_ModManager_SearchForMods

// @f4 0x140b6af60  game/interface/menus/MainMenu_ModManager.cpp:3792
namespace ns_ModManager_DoDeleteModFromLibrary {
// Handles the "uninstall" request for a downloaded creation: when the creation is
// still listed it is handed to the mod service, otherwise its archive folder is
// searched for the plugin, the plugin and its archives are removed and the load
// order is refreshed.

struct Movie;
struct Value;
struct ObjectInterface { void* methods; Movie* movie; };
bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface*, void*, const char*, Value*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface*, Value*, void*);

struct Value {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    Value() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    const char* String() const { return IsManaged() ? *data.managedString : data.string; }
    bool Get(const char* member, Value& result) const {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Clear() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
};

class FixedStringBuffer260 {
public:
    char inlineBuffer[260];
    char* text;
    uint16_t length;
    uint16_t capacity;
    FixedStringBuffer260() : text(0), length(0), capacity(0) {}
    const char* Get() const { return text ? text : ""; }
    void Release() { text = 0; }
};
int FormatFixedString260(FixedStringBuffer260*, const char*, ...);
int FormatTextBuffer(char*, size_t, const char*, ...);

struct FileFinder {
    char pattern[260];
    void* handle;
    uint32_t attributes;
    uint32_t creationTime[2];
    uint32_t accessTime[2];
    uint32_t writeTime[2];
    uint32_t sizeHigh;
    uint32_t sizeLow;
    uint32_t reserved[2];
    char name[260];
    char alternateName[14];
    uint32_t entryCount;
    int32_t status;
    void* owner;
};
void BSSystemDir_ctor(FileFinder*, const char*);
int BSSystemDir_NextEntry(FileFinder*, bool*);
void BSSystemDir_dtor(FileFinder*);

struct SearchContext {
    char* pluginName;
    bool* found;
    Value* filename;
    FixedStringBuffer260* folder;
};
int MainMenu_ModManager_lambda_9caea990_operator_call(SearchContext*, const char*);

struct UserPaths {
    char settings[0x44c];
    char documents[260];
};
UserPaths* BSGameDataSystemUtility_QInstance();
inline const char* Documents() { return BSGameDataSystemUtility_QInstance()->documents; }

void BSFixedString_ctor_char(BSFixedString*, const char*);
void BSFixedString_operator_shl(BSFixedString*, const char*);
void BSFixedString_dtor(BSFixedString*);

struct DataHandler;
struct ModFile;
extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
ModFile* TESDataHandler_GetListFile(DataHandler*, const char*);
void TESFile_SetChecked(ModFile*, bool);
void TESFile_CloseTES(ModFile*, bool);
void TESDataHandler_RemoveListFile(DataHandler*, ModFile*);
void TESDataHandler_CloseRegisteredArchive(DataHandler*, BSFixedString*);

struct ModService;
extern ModService* BSTSingletonSDMBase_pinstanceS_BSPlatform;
bool BSPlatform_BSBethesdaPlatform_IsLoggedIn(ModService*, bool);

extern bool ModManager_ChangedPluginOrder;
extern Value ModManager_ModsDataMap;
extern Value ModManager_BlacklistedMods;
extern const char* sModsDownloadDirectory_uValue_str;
extern const char* const TESDataHandler_pMainArchiveSuffixC[2];

void ModManager_DoDeleteMod(Value*);
void ModManagerPluginUtility_DeleteFilesUsingManifest(const char*);
void BSSystemFile_DeleteFileA(const char*);
void FilePathUtilities_SplitExt(const char*, FixedStringBuffer260*, FixedStringBuffer260*);
void ModManager_FixModDependencies();
void ModManager_SetLoadedPlugins(bool);

void ModManager_DoDeleteModFromLibrary(Value* args) {
    ModManager_ChangedPluginOrder = true;
    Value dataObjVal;
    Value contentIdVal;
    Value modDataObj;
    if (args->Get("dataObj", dataObjVal) && dataObjVal.Get("contentId", contentIdVal) &&
        (ModManager_ModsDataMap.Get(contentIdVal.String(), modDataObj) || ModManager_BlacklistedMods.Get(contentIdVal.String(), modDataObj)) &&
        BSPlatform_BSBethesdaPlatform_IsLoggedIn(BSTSingletonSDMBase_pinstanceS_BSPlatform, true)) {
        ModManager_DoDeleteMod(&modDataObj);
    } else {
        Value filenameVal;
        FixedStringBuffer260 strfoundManifest;
        bool foundManifest = false;
        char strcontentId[260];
        memset(strcontentId, 0, sizeof(strcontentId));
        args->Get("filename", filenameVal);
        const char* modsFolder = sModsDownloadDirectory_uValue_str;
        FixedStringBuffer260 strPath;
        FormatFixedString260(&strPath, "%s%s", BSGameDataSystemUtility_QInstance()->documents, modsFolder);

        {
        SearchContext context = { strcontentId, &foundManifest, &filenameVal, &strfoundManifest };
        const char* directory = strPath.Get();
        int result = 1;
        FileFinder finder;
        BSSystemDir_ctor(&finder, directory);
        if (finder.status == 0) {
            bool done = false;
            while (result == 1 && !done && finder.status == 0) {
                if (BSSystemDir_NextEntry(&finder, &done) == 0 && !done && (finder.attributes & 0x2a0)) {
                    char entryPath[260];
                    FormatTextBuffer(entryPath, sizeof(entryPath), "%s/%s", directory, finder.name);
                    result = MainMenu_ModManager_lambda_9caea990_operator_call(&context, entryPath);
                }
            }
        }
        BSSystemDir_dtor(&finder);
        }

        if (foundManifest) {
            ModManagerPluginUtility_DeleteFilesUsingManifest(strfoundManifest.Get());
            BSSystemFile_DeleteFileA(strfoundManifest.Get());
        } else {
            ModFile* file = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, filenameVal.String());
            if (file) {
                TESFile_SetChecked(file, false);
                TESFile_CloseTES(file, true);
                TESDataHandler_RemoveListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, file);
            }
            ModManager_FixModDependencies();
            FormatFixedString260(&strPath, "%sdata/%s", BSGameDataSystemUtility_QInstance()->documents, filenameVal.String());
            BSSystemFile_DeleteFileA(strPath.Get());

            FixedStringBuffer260 baseName;
            FixedStringBuffer260 fileExt;
            FilePathUtilities_SplitExt(filenameVal.String(), &baseName, &fileExt);
            FixedStringBuffer260 archiveName;
            FormatFixedString260(&archiveName, "%s%s", baseName.Get(), TESDataHandler_pMainArchiveSuffixC[0]);
            BSFixedString archive;
            BSFixedString_ctor_char(&archive, archiveName.Get());
            TESDataHandler_CloseRegisteredArchive(BSTSingletonSDMBase_pinstanceS_TESDataHandler, &archive);
            FormatFixedString260(&archiveName, "%s%s", baseName.Get(), TESDataHandler_pMainArchiveSuffixC[1]);
            BSFixedString_operator_shl(&archive, archiveName.Get());
            TESDataHandler_CloseRegisteredArchive(BSTSingletonSDMBase_pinstanceS_TESDataHandler, &archive);
            FormatFixedString260(&strPath, "%sdata/%s%s", Documents(), baseName.Get(), TESDataHandler_pMainArchiveSuffixC[0]);
            BSSystemFile_DeleteFileA(strPath.Get());
            FormatFixedString260(&strPath, "%sdata/%s%s", Documents(), baseName.Get(), TESDataHandler_pMainArchiveSuffixC[1]);
            BSSystemFile_DeleteFileA(strPath.Get());
            BSFixedString_dtor(&archive);
        }
        ModManager_SetLoadedPlugins(true);
        strPath.Release();
        strfoundManifest.Release();
        filenameVal.Clear();
    }
    modDataObj.Clear();
    contentIdVal.Clear();
    dataObjVal.Clear();
}
}   // namespace ns_ModManager_DoDeleteModFromLibrary

// @f4 0x140b6be60  game/interface/menus/MainMenu_ModManager.cpp:2266
#pragma push_macro("LocalEulaArray")
#pragma push_macro("LocalObjectInterface")
#pragma push_macro("LocalValue")
namespace ns_ModManager_EnterEulaScreen {
// addr: 0x140b6be60
// src: RTTI, PC_PDB_2019 0x140b6be60

#define LocalValue Value
#define LocalObjectInterface ObjectInterface
#define LocalEulaArray EulaArray

namespace Scaleform {
namespace GFx {
class LocalValue {
public:
    class LocalObjectInterface {
    public:
        bool Invoke(void* data, LocalValue* result, const char* name, const LocalValue* args, size_t argCount, bool isDisplayObject);
    };

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool Invoke(const char* name) { return pObjectInterface->Invoke(pData, 0, name, 0, 0, IsDisplayObject()); }

    LocalObjectInterface* pObjectInterface;
    uint32_t Type;
    void* pData;
};
}
}

// BSTArrayBase::SetAllocSize
bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

extern uint32_t ModManager_LegalDocsA_iSize;
extern Scaleform::GFx::LocalValue ModManager_LoginObj;

struct LocalEulaArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    void AddZeros(uint32_t n)
    {
        uint32_t newSize = base.size + n;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        if (BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newSize, 1)) {
            char* text = static_cast<char*>(alloc.data) + base.size;
            for (uint32_t i = 0; i < n; ++i)
                new (&text[i]) char();
            base.size += n;
        }
    }
};
extern LocalEulaArray ModManager_DocsAcceptedA;

namespace ModManager {
void EnterEulaScreen();
}

void ModManager::EnterEulaScreen()
{
    if (ModManager_DocsAcceptedA.alloc.data) {
        ModManager_DocsAcceptedA.alloc.Deallocate();
        ModManager_DocsAcceptedA.base.size = 0;
    }
    ModManager_DocsAcceptedA.AddZeros(ModManager_LegalDocsA_iSize);
    ModManager_LoginObj.Invoke("onEULAPopulated");
}
}   // namespace ns_ModManager_EnterEulaScreen
#pragma pop_macro("LocalEulaArray")
#pragma pop_macro("LocalObjectInterface")
#pragma pop_macro("LocalValue")

// @f4 0x140b6cfa0  game/interface/menus/MainMenu_ModManager.cpp:1768
namespace ns_ModManager_IsPluginBlacklisted {
const char* BSFixedString_QString(void* name);

extern void** ModManager_BlacklistedPluginFiles;
extern uint32_t ModManager_BlacklistedPluginFiles_iSize;
struct Range {
    void** last;
    void** first;
    Range(void** data, uint32_t size) : last(0), first(size == 0 ? 0 : data)
    {
        if (size)
            last = data + size;
    }
};

bool ModManager_IsPluginBlacklisted(const char* aPluginFileName)
{
    Range r(ModManager_BlacklistedPluginFiles, ModManager_BlacklistedPluginFiles_iSize);
    void** it = r.first;
    bool found = false;
    for (; it != r.last; ++it) {
        found = strcmp(BSFixedString_QString(it), aPluginFileName) == 0;
        if (found)
            break;
    }
    return found;
}
}   // namespace ns_ModManager_IsPluginBlacklisted

// @f4 0x140b6d900  game/interface/menus/MainMenu_ModManager.cpp:4141
namespace ns_ModManager_OnDisplayImage {
struct MovieValue {
    void* objectInterface;
    uint32_t type;
    union {
        bool boolean;
        const char* string;
    } data;
};

struct Value {
    void* movie;
    uint32_t flags;
    uint32_t unk0c;
    void* root;
};

struct DownloadedTextureData {
    uint8_t unk00[0x18];
    uint32_t _Usage;
    uint32_t _UserCount;
    uint32_t id;
};

extern int ModManager_DownloadedTextureData_AgeCounter_S;

void Scaleform_GFx_Value_ObjectInterface_GetMember(void* movie, void* root, const char* name, MovieValue* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, MovieValue* value, const char* data);
DownloadedTextureData* ModManager_GetDownloadedTexture(const char* name);

void ModManager_OnDisplayImage(Value* arDataObj)
{
    MovieValue imageNameVal;
    imageNameVal.objectInterface = 0;
    imageNameVal.type = 0;
    Scaleform_GFx_Value_ObjectInterface_GetMember(arDataObj->movie, arDataObj->root, "imageTextureName", &imageNameVal, (arDataObj->flags & 0x8F) == 0xA);

    if ((imageNameVal.type & 0x8F) == 6)
    {
        const char* name;
        if ((uint8_t)(imageNameVal.type >> 6) & 1)
            name = *(const char**)imageNameVal.data.string;
        else
            name = imageNameVal.data.string;

        DownloadedTextureData* entry = ModManager_GetDownloadedTexture(name);
        if (entry != 0)
        {
            entry->_Usage = 0;
            entry->id = ModManager_DownloadedTextureData_AgeCounter_S;
            ++ModManager_DownloadedTextureData_AgeCounter_S;
        }
    }

    if ((uint8_t)(imageNameVal.type >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(imageNameVal.objectInterface, &imageNameVal, imageNameVal.data.string);
}
}   // namespace ns_ModManager_OnDisplayImage

// @f4 0x140b6d9b0  game/interface/menus/MainMenu_ModManager.cpp:4157
namespace ns_ModManager_GetFreeDownloadedTexture {
struct DownloadedTextureData
{
    char pad00[0x18];
    int state;              // 0x18
    int pad1c;
    uint32_t priority;      // 0x20
    uint32_t pad24;
};

extern DownloadedTextureData* ModManager_DownloadedTexturesA;

DownloadedTextureData* ModManager_DownloadedTextureData_GetBestDataToUse(DownloadedTextureData* previous, DownloadedTextureData* candidate);
void ModManager_DownloadedTextureData_FreeTexture(DownloadedTextureData* slot);

DownloadedTextureData* ModManager_GetFreeDownloadedTexture()
{
    DownloadedTextureData* slots = ModManager_DownloadedTexturesA;
    DownloadedTextureData* found = 0;
    uint32_t best = 0;
    for (uint32_t i = 0; i < 0x7d; ++i)
    {
        found = ModManager_DownloadedTextureData_GetBestDataToUse(found, &slots[i]);
        if (found && found->state == 3)
            break;
        if (slots[best].state == 2 && slots[best].priority > slots[i].priority)
            best = i;
    }
    if (!found)
        found = &slots[best];
    if (found)
        ModManager_DownloadedTextureData_FreeTexture(found);
    return found;
}
}   // namespace ns_ModManager_GetFreeDownloadedTexture

// @f4 0x140b6da70  game/interface/menus/MainMenu_ModManager.cpp:4193
namespace ns_ModManager_GetDownloadedTexture {
struct DownloadedTextureData {
    uint8_t data[0x28];
};

extern DownloadedTextureData* ModManager_DownloadedTexturesA;
const char* BSScaleformExternalTexture_GetTextureName(DownloadedTextureData* entry);
extern "C" __declspec(dllimport) int __stdcall _stricmp(const char* str1, const char* str2);

static inline bool IsEmpty(const char* s)
{
    return !s || !*s;
}

DownloadedTextureData* ModManager_GetDownloadedTexture(const char* astrTextureName)
{
    DownloadedTextureData* result = nullptr;
    for (uint32_t i = 0; !result && i < 0x7d; ++i) {
        DownloadedTextureData* entry = &ModManager_DownloadedTexturesA[i];
        if ((!IsEmpty(BSScaleformExternalTexture_GetTextureName(entry)) && _stricmp(BSScaleformExternalTexture_GetTextureName(entry), astrTextureName) == 0) ||
            (IsEmpty(BSScaleformExternalTexture_GetTextureName(entry)) && (!astrTextureName || !*astrTextureName)))
        {
            result = &ModManager_DownloadedTexturesA[i];
        }
    }
    return result;
}
}   // namespace ns_ModManager_GetDownloadedTexture

// @f4 0x140b6db30  game/interface/menus/MainMenu_ModManager.cpp:4204
namespace ns_ModManager_ProcessPendingImageLoads {
struct ImageReceiver;
struct ImageDownloadRequest { char unk00[0x3c]; int state; };
extern BSTArrayHeapAllocator ModManager_PendingImageLoads;
extern unsigned int ModManager_PendingImageLoads_iSize;
extern BSReadWriteLock ModManager_LoadImageLock;
void LoadDownloadedPngTexture(ImageDownloadRequest*, ImageReceiver*);
namespace ModManager
{
class DownloadedTextureData { public: char unk00[0x18]; int unk18; int unk1c; };
DownloadedTextureData* GetFreeDownloadedTexture();
// src: PC_PDB_2019 0x140b6db30
void ProcessPendingImageLoads()
{
    ModManager_LoadImageLock.LockForWrite();
    ImageDownloadRequest** data = (ImageDownloadRequest**)ModManager_PendingImageLoads.data;
    ImageDownloadRequest** it = data;
    unsigned int n = ModManager_PendingImageLoads_iSize;
    if (n == 0)
        it = 0;
    ImageDownloadRequest** end = 0;
    if (n)
        end = data + n;
    for (; it != end; ++it)
    {
        ImageDownloadRequest* req = *it;
        DownloadedTextureData* tex = GetFreeDownloadedTexture();
        if (tex)
        {
            LoadDownloadedPngTexture(req, (ImageReceiver*)tex);
            ++tex->unk1c;
            tex->unk18 = 1;
            req->state = 2;
        }
        else
            req->state = 3;
    }
    if (ModManager_PendingImageLoads.data)
    {
        ModManager_PendingImageLoads.Deallocate();
        ModManager_PendingImageLoads_iSize = 0;
    }
    ModManager_LoadImageLock.UnlockWrite();
}
}
}   // namespace ns_ModManager_ProcessPendingImageLoads

// @f4 0x140b6dc10  game/interface/menus/MainMenu_ModManager.cpp:4335
namespace ns_ModManager_CleanUpTextureData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct CellSlot {
    uint8_t unk00[0x28];
};

void ModManager_DownloadedTextureData_FreeTexture(CellSlot* slot);
void BSScaleformExternalTexture_dtor(CellSlot* slot);

extern CellSlot* ModManager_DownloadedTexturesA;
extern int32_t ModManager_NumFramesBeforeImageRelease;
struct GridFlags {
    bool IsLoaded() const { return ((bits >> 4) & 1) != 0; }

    uint32_t bits;
};

extern GridFlags ModManager_QueuedActions;
extern uint32_t ModManager_DownloadedTextureData_AgeCounter_S;

// Releases one reference to the cell grid; the last one destroys it.
void ModManager_CleanUpTextureData() {
    if (!ModManager_QueuedActions.IsLoaded()) {
        return;
    }
    if (ModManager_NumFramesBeforeImageRelease == 0) {
    ModManager_DownloadedTextureData_AgeCounter_S = 0;
    for (int32_t i = 0; i < 125; ++i) {
        ModManager_DownloadedTextureData_FreeTexture(&ModManager_DownloadedTexturesA[i]);
    }
    CellSlot* slots = ModManager_DownloadedTexturesA;
    if (slots) {
        int64_t* cookie = reinterpret_cast<int64_t*>(slots) - 1;
        int32_t count = static_cast<int32_t>(*cookie);
        CellSlot* slot = slots + count;
        while (--count >= 0) {
            --slot;
            BSScaleformExternalTexture_dtor(slot);
        }
        GetMemoryManager().Deallocate(cookie, false);
    }
    ModManager_QueuedActions.bits &= ~0x10u;
    ModManager_DownloadedTexturesA = 0;
    } else {
        --ModManager_NumFramesBeforeImageRelease;
    }
}
}   // namespace ns_ModManager_CleanUpTextureData

// @f4 0x140b6dd10  game/interface/menus/MainMenu_ModManager.cpp:4268
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_AttemptToCloseManager {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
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

}  // namespace GFx
}  // namespace Scaleform

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The menu's movie root, its queued actions, and three states of the menu.  src: reasoned
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern uint32_t ModManager_QueuedActions;
    extern bool ModManager_ChangedPluginOrder;
    extern bool ModManager_DeletingMod;
    extern bool Main_bGameDataLoaded;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void CloseModManager();
    bool AttemptToCloseManager(Scaleform::GFx::Value& arMenuObj);
}

// Closes the menu, unless it is still waiting for data: then the close is queued for later.
// src: PC_PDB_2019 0x140b6dd10
bool ModManager::AttemptToCloseManager(Scaleform::GFx::Value& arMenuObj)
{
    if ((Main_bGameDataLoaded || !ModManager_ChangedPluginOrder) && !ModManager_DeletingMod) {
        ModManager_ManagerObj.Invoke("BackToLogin", 0, 0, 0);
        arMenuObj.Invoke("onCancelPress", 0, 0, 0);
        CloseModManager();
        return true;
    }
    ShowSpinnerText("$Waiting for data...");
    ModManager_QueuedActions |= 4;
    return false;
}
}   // namespace ns_ModManager_AttemptToCloseManager
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6e190  game/interface/menus/MainMenu_ModManager.cpp:3980
namespace ns_ModManager_DeleteAllMods {
struct Result1;

struct Result1
{
	void** pVtable;
	unsigned int u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern char str_empty[];
extern char str_DeleteAllMods_Confirm[];
extern void* ModManager_DeleteAllMods_ConfirmCallback_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void MessageMenuManager_CreateYesNoMessage(unsigned __int64, void*, void*, Result1*, unsigned int, unsigned char, unsigned char);

void ModManager_DeleteAllMods()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = ModManager_DeleteAllMods_ConfirmCallback_vftable;
	}
	MessageMenuManager_CreateYesNoMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, str_DeleteAllMods_Confirm, r1, WARN_MENUS, 1, 0);
}
}   // namespace ns_ModManager_DeleteAllMods

// @f4 0x140b6e470  game/interface/menus/MainMenu_ModManager.cpp:4012
namespace ns_ModManager_LoadPNGIntoScaleformTexture {
// src: reasoned name from the downloaded image name and encoded payload.
struct ImageDownloadRequest {
    const void* vtable;
    uintptr_t reservedRequestHeader1;
    uintptr_t reservedRequestHeader2;
    uintptr_t reservedRequestHeader3;
    const char* name;
    uintptr_t reservedRequestHeader4;
    unsigned char* data;
    int size;
};

struct ImageReceiver;
struct TextureRenderer;
struct RendererTexture;

// src: reasoned name from the renderer texture stored in this object.
struct NiTexture {
    const void* vtable;
    uintptr_t reservedTextureHeader1;
    uintptr_t reservedTextureHeader2;
    uintptr_t reservedTextureHeader3;
    uintptr_t reservedTextureHeader4;
    uintptr_t reservedTextureHeader5;
    uintptr_t reservedTextureHeader6;
    RendererTexture* pRendererTexture;
};

// src: reasoned names from the decoder's memory stream and PNG work buffers.
struct ImageCallbacks {
    int (*read)(void*, char*, int);
    void (*skip)(void*, int);
    int (*eof)(void*);
};

struct ImageDecodeContext {
    unsigned int width;
    unsigned int height;
    int inputComponents;
    int outputComponents;
    ImageCallbacks callbacks;
    void* callbackUserData;
    int readFromCallbacks;
    int bufferLength;
    unsigned char callbackBuffer[128];
    const unsigned char* next;
    const unsigned char* end;
    const unsigned char* start;
};

struct PngDecodeState {
    ImageDecodeContext* context;
    unsigned char* compressed;
    unsigned char* expanded;
    unsigned char* pixels;
};

// src: reasoned name from the aligned allocation holding the pixel copy.
typedef unsigned char* AlignedPixelBuffer;

// src: reasoned name from the BSFixedString constructor and destructor.
typedef const char* FixedStringStorage;

// src: RTTI.
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern int stbi_vertically_flip_on_load_MainMenu_ModManager;
extern const char* stbi_g_failure_reason_MainMenu_ModManager;
extern const char str_empty[];
extern const char str_unknown_image_type[];
extern TextureRenderer BSGraphics_gRenderer;

int stbi_check_png_header_MainMenu_ModManager(ImageDecodeContext* context);
int stbi_parse_png_file_MainMenu_ModManager(PngDecodeState* png, int scan, int requestedComponents);
void MemoryManager_AutoScrapBuffer_ctor_uint64(AlignedPixelBuffer* buffer, size_t size, int alignment);
void MemoryManager_AutoScrapBuffer_dtor(AlignedPixelBuffer* buffer);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
FixedStringStorage* BSFixedString_ctor_char(FixedStringStorage* name, const char* text);
void BSFixedString_dtor(FixedStringStorage* name);
NiTexture* NiTexture_CreateEmpty(const FixedStringStorage* name, void* source, bool dynamic);
RendererTexture* BSGraphics_Renderer_CreateTextureFromBuffer(TextureRenderer* renderer, int width, int height, const void* pixels,
                              bool generateMipmaps, bool renderTarget, int mipLevels, int format, bool dynamic);
void BSScaleformExternalTexture_SetTexture(ImageReceiver* receiver, NiTexture* texture);
void BSScaleformExternalTexture_QGamebryoTexture(ImageReceiver* receiver);

// src: reasoned name from the decoder's row count and pixel component count.
struct DecodedImageInfo {
    int height;
    int components;
};

// src: reasoned name from decoding an in-memory PNG and passing the texture to the receiver.
void LoadDownloadedPngTexture(ImageDownloadRequest* request, ImageReceiver* apDestData) {
    if (!request || !apDestData) {
        return;
    }

    int width = 0;
    ImageDecodeContext context;
    const unsigned char* data = request->data;
    context.start = data;
    DecodedImageInfo info;
    info.height = 0;
    info.components = 0;
    context.callbacks.read = nullptr;
    context.readFromCallbacks = 0;
    context.end = data + request->size;
    context.next = data;

    const int isPng = stbi_check_png_header_MainMenu_ModManager(&context);
    context.next = context.start;
    unsigned char* pixels = nullptr;
    if (isPng) {
        PngDecodeState png;
        png.context = &context;
        unsigned char* unusedPixels;
        if (stbi_parse_png_file_MainMenu_ModManager(&png, 0, 0)) {
            pixels = png.pixels;
            unusedPixels = nullptr;
            width = png.context->width;
            int& components = info.components;
            components = png.context->outputComponents;
            info.height = png.context->height;
        } else {
            unusedPixels = png.pixels;
        }

        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, unusedPixels, false);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, png.expanded, false);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, png.compressed, false);
    } else {
        stbi_g_failure_reason_MainMenu_ModManager = str_unknown_image_type;
    }

    const int height = info.height;
    const int components = info.components;

    if (stbi_vertically_flip_on_load_MainMenu_ModManager && pixels) {
        const int halfHeight = height >> 1;
        for (int row = 0; row < halfHeight; ++row) {
            for (int column = 0; column < width; ++column) {
                for (int channel = 0; channel < components; ++channel) {
                    const ptrdiff_t bottom =
                        ((static_cast<ptrdiff_t>(height) - row - 1) * width + column) * components + channel;
                    const ptrdiff_t top = (static_cast<ptrdiff_t>(row) * width + column) * components + channel;
                    const unsigned char sample = pixels[top];
                    pixels[top] = pixels[bottom];
                    pixels[bottom] = sample;
                }
            }
        }
    }

    const size_t size = components * height * width;
    AlignedPixelBuffer imageBuffer;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&imageBuffer, size, 8);
    memcpy_s(imageBuffer, size, pixels, size);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pixels, false);

    NiTexture* texture;
    {
        FixedStringStorage name;
        const char* textureName = request->name ? request->name : str_empty;
        texture = NiTexture_CreateEmpty(BSFixedString_ctor_char(&name, textureName), nullptr, false);
        BSFixedString_dtor(&name);
    }

    const int rgbaComponents = 4;
    const int rgba8UnormFormat = 28;
    if (components == rgbaComponents) {
        texture->pRendererTexture =
            BSGraphics_Renderer_CreateTextureFromBuffer(&BSGraphics_gRenderer, width, height, imageBuffer, false, false, BSGraphics::USAGE_DEFAULT, rgba8UnormFormat, false);
    }

    BSScaleformExternalTexture_SetTexture(apDestData, texture);
    BSScaleformExternalTexture_QGamebryoTexture(apDestData);

    void* encodedData = request->data;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, encodedData, false);
    MemoryManager_AutoScrapBuffer_dtor(&imageBuffer);
}
}   // namespace ns_ModManager_LoadPNGIntoScaleformTexture

// @f4 0x140b6e8c0  game/interface/menus/MainMenu_ModManager.cpp:741
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_AddAsyncRequest_NoCreate {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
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

}  // namespace GFx
}  // namespace Scaleform

// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    bool IsWritingThread();
    bool IsLocked() const { return (lockValue & 0x0FFFFFFF) != 0; }
    uint32_t threadID;
    volatile int lockValue;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name)
    struct AsyncModRequest;

    // The pending requests, the requests added while the list is being walked, and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> ModManager_PendingRequests;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // src: PC_PDB_2019 (bound name)
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
}

// Adds a request to the pending list; when this thread already holds the list's lock for writing, the request waits
// in the second list.  src: PC_PDB_2019 0x140b54a80
void ModManager::AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest)
{
    if (ModManager_AsyncLogLock.IsLocked() && ModManager_AsyncLogLock.IsWritingThread()) {
        ModManager_PendingRequests.Add(apAddRequest);
    } else {
        ModManager_AsyncLogLock.LockForWrite();
        ModManager_AsyncRequestLog.Add(apAddRequest);
        ModManager_AsyncLogLock.UnlockWrite();
    }
}
}   // namespace ns_ModManager_AddAsyncRequest_NoCreate
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6e9c0  game/interface/menus/MainMenu_ModManager.cpp:755
namespace ns_ModManager_AddAsyncRequest {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void* operator_new(size_t size);

struct Text {
    Text() : data(0), size(0), capacity(0) {}
    char* data;
    uint16_t size;
    uint16_t capacity;
};

namespace ModManager {

// Base of the mod manager's requests; the vtable names are src: RTTI.
struct AsyncModRequest {
    AsyncModRequest(uint64_t id, int kind, void* callback) : unk08(id), kind(kind), unk14(0x145), unk18(callback) {}
    virtual void Unk00();
    void* operator new(size_t size) throw() { return operator_new(size); }
    void* operator new(size_t, void* where) throw() { return where; }
    uint64_t unk08;
    int kind;
    int unk14;
    void* unk18;
};

struct DownloadModRequest : AsyncModRequest {
    DownloadModRequest(uint64_t id, int kind, void* callback) : AsyncModRequest(id, kind, callback) {}
    virtual void Unk00();
    Text unk20;
};

struct GetIntRequest : AsyncModRequest {
    GetIntRequest(uint64_t id, int kind, void* callback) : AsyncModRequest(id, kind, callback) {}
    virtual void Unk00();
    int unk20;
};

struct StringStringRequest : AsyncModRequest {
    StringStringRequest(uint64_t id, int kind, void* callback) : AsyncModRequest(id, kind, callback) {}
    virtual void Unk00();
    Text unk20;
    Text unk30;
};

}

struct Request;

Request* ModManager_CategorySearchRequest_ctor(void* memory, int kind, uint64_t id, void* callback);
Request* ModManager_GetDetailsRequest_ctor(void* memory, int kind, uint64_t id, void* callback);
struct Pending {
    Pending(void* callback) : unk00(0), flags(6), callback(callback) {}
    void* unk00;
    int flags;
    void* callback;
};

Request* ModManager_SavedGFxValueRequest_ctor(void* memory, int kind, uint64_t id, Pending* pending, void* extra);
void ModManager_AddAsyncRequest_NoCreate(Request* request);

Request* ModManager_AddAsyncRequest(int aType, uint64_t aID, void* aAffectedContent)
{
    if (aID == (uint64_t)-1)
        return 0;
    Request* request;
    switch ((uint32_t)aType) {
    case 11:
        request = (Request*)new ModManager::DownloadModRequest(aID, aType, aAffectedContent);
        break;
    case 15:
        {
            void* memory = operator_new(0x40);
            request = memory ? ModManager_CategorySearchRequest_ctor(memory, aType, aID, aAffectedContent) : 0;
        }
        break;
    case 16:
    case 17:
        {
            void* memory = operator_new(0x180);
            request = memory ? ModManager_GetDetailsRequest_ctor(memory, aType, aID, aAffectedContent) : 0;
        }
        break;
    case 14:
        {
            void* memory = operator_new(0x40);
            if (memory) {
                Pending pending(aAffectedContent);
                request = ModManager_SavedGFxValueRequest_ctor(memory, aType, aID, &pending, 0);
            } else {
                request = 0;
            }
        }
        break;
    case 22:
        request = (Request*)new ModManager::GetIntRequest(aID, aType, aAffectedContent);
        break;
    case 24:
        request = (Request*)new ModManager::StringStringRequest(aID, aType, aAffectedContent);
        break;
    default:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
            request = (Request*)new (memory) ModManager::AsyncModRequest(aID, aType, aAffectedContent);
        }
        break;
    }
    ModManager_AddAsyncRequest_NoCreate(request);
    return request;
}
}   // namespace ns_ModManager_AddAsyncRequest

// @f4 0x140b6ed40  game/interface/menus/MainMenu_ModManager.cpp:810
namespace ns_ModManager_StandardBnetCallbackFn {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
    uint8_t unknown010[4];
    uint32_t index;
};

extern uint32_t ModManager_AsyncRequestLog_iSize;
extern Entry** ModManager_AsyncRequestLog;
extern unsigned char ModManager_AsyncLogLock[];

void BSReadWriteLock_LockForRead(void* object);
void BSReadWriteLock_UnlockRead(void* object);

void ModManager_StandardBnetCallbackFn(uint32_t aeResult, void* aRequestID)
{
    BSReadWriteLock_LockForRead(&ModManager_AsyncLogLock);
    uint32_t count = ModManager_AsyncRequestLog_iSize;
    uint32_t found = -1;
    uint32_t i = 0;
    if (count != 0)
    {
        Entry** entries = ModManager_AsyncRequestLog;
        Entry** it = entries;
        do
        {
            if (found != -1)
                break;
            Entry* entry = *it;
            if (entry->value == aRequestID)
                found = i;
            ++i;
            ++it;
        } while (i < count);
        if (found != -1)
        {
            Entry* result = entries[found];
            result->index = aeResult;
        }
    }
    BSReadWriteLock_UnlockRead(&ModManager_AsyncLogLock);
}
}   // namespace ns_ModManager_StandardBnetCallbackFn

// @f4 0x140b6ee70  game/interface/menus/MainMenu_ModManager.cpp:845
namespace ns_ModManager_SearchContentCallbackFn {

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    uint32_t uiSize;

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDest) const;
};

namespace BSPlatform
{
    enum BNetResult { BNET_RESULT_OK };
    class BSUserContent
    {
    public:
        uint64_t uiID;
    };
}

struct SearchContentRequest
{
    void* pVTable;
    uint64_t uiRequestID;
    uint32_t eType;
    BSPlatform::BNetResult eResult;
    const char* pKey;
    const char* pText;
    BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> ContentList;
};

extern BSReadWriteLock ModManager_AsyncLogLock;
extern SearchContentRequest** ModManager_AsyncRequestLog;
extern uint32_t ModManager_AsyncRequestLog_iSize;

class ModManager
{
public:
    static void SearchContentCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>& arContentList);
};

static inline uint32_t FindRequest(uint64_t aRequestID)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < ModManager_AsyncRequestLog_iSize && index == (uint32_t)-1; ++i)
    {
        if (ModManager_AsyncRequestLog[i]->uiRequestID == aRequestID)
            index = i;
    }
    return index;
}

// src: PC_PDB_2019 0x140b6ee70
void ModManager::SearchContentCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID, const BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>& arContentList)
{
    ModManager_AsyncLogLock.LockForRead();
    uint32_t index = FindRequest(aRequestID);
    if (index != (uint32_t)-1)
    {
        arContentList.CopyTo(ModManager_AsyncRequestLog[index]->ContentList);
        ModManager_AsyncRequestLog[index]->eResult = aeResult;
    }
    ModManager_AsyncLogLock.UnlockRead();
}
}   // namespace ns_ModManager_SearchContentCallbackFn

// @f4 0x140b6ef20  game/interface/menus/MainMenu_ModManager.cpp:857
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_GetUGCCallbackFn {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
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

}  // namespace GFx
}  // namespace Scaleform


// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    // src: PC_PDB_2019 (bound name)
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& destination) const;
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};
    // A mod's details from Bethesda.net.  src: PC_PDB_2019 (class name)
    class BSUserContent {
    public:
        // src: PC_PDB_2019 (bound name)
        BSUserContent& operator=(const BSUserContent& other);
        uint64_t pad00[0x2c];
    };
    // A legal document from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x40 bytes)
    class BSLegalDocument {
    public:
        uint64_t pad00[8];
    };
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a mod's details for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetDetailsRequest : AsyncModRequest {
        BSPlatform::BSUserContent details;   // +20
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // src: PC_PDB_2019 (bound name)
    void GetUGCCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const BSPlatform::BSUserContent& arContent);
}

// Stores a mod's details from Bethesda.net in the pending request they belong to.  src: PC_PDB_2019 0x140b6ef20
void ModManager::GetUGCCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID, const BSPlatform::BSUserContent& arContent)
{
    ModManager_AsyncLogLock.LockForRead();
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < ModManager_AsyncRequestLog.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (ModManager_AsyncRequestLog[i]->handle == aRequestID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        static_cast<GetDetailsRequest*>(ModManager_AsyncRequestLog[index])->details = arContent;
        ModManager_AsyncRequestLog[index]->result = aeResult;
    }
    ModManager_AsyncLogLock.UnlockRead();
}
}   // namespace ns_ModManager_GetUGCCallbackFn
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6efd0  game/interface/menus/MainMenu_ModManager.cpp:869
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_GetLegalDocsCallbackFn {

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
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

}  // namespace GFx
}  // namespace Scaleform


// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    // src: PC_PDB_2019 (bound name)
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& destination) const;
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};
    // A mod's details from Bethesda.net.  src: PC_PDB_2019 (class name)
    class BSUserContent {
    public:
        // src: PC_PDB_2019 (bound name)
        BSUserContent& operator=(const BSUserContent& other);
        uint64_t pad00[0x2c];
    };
    // A legal document from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x40 bytes)
    class BSLegalDocument {
    public:
        uint64_t pad00[8];
    };
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a mod's details for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetDetailsRequest : AsyncModRequest {
        BSPlatform::BSUserContent details;   // +20
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // The legal documents shown on the EULA screen.  src: reasoned
    extern BSTArray<BSPlatform::BSLegalDocument> ModManager_LegalDocsA;

    // src: PC_PDB_2019 (bound name)
    void GetLegalDocsCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID,
                                const BSTArray<BSPlatform::BSLegalDocument>& arDocumentList);
}

// Keeps the legal documents from Bethesda.net and marks their pending request answered.  src: PC_PDB_2019 0x140b6efd0
void ModManager::GetLegalDocsCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID,
                                        const BSTArray<BSPlatform::BSLegalDocument>& arDocumentList)
{
    ModManager_AsyncLogLock.LockForRead();
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < ModManager_AsyncRequestLog.size; ++i) {
        if (index != (uint32_t)-1) {
            break;
        }
        if (ModManager_AsyncRequestLog[i]->handle == aRequestID) {
            index = i;
        }
    }
    if (index != (uint32_t)-1) {
        if (arDocumentList.size) {
            arDocumentList.CopyTo(ModManager_LegalDocsA);
        }
        ModManager_AsyncRequestLog[index]->result = aeResult;
    }
    ModManager_AsyncLogLock.UnlockRead();
}
}   // namespace ns_ModManager_GetLegalDocsCallbackFn
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6f670  game/interface/menus/MainMenu_ModManager.cpp:4046
namespace ns_ModManager_ShowDetailsPageError {
struct CCManager
{
    uint8_t pad0[0x8];
    void* movie;
};

struct BSString
{
    void* m0;
    uint32_t m8;
};

struct GFxValue
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern CCManager* volatile ModManager_ManagerObj;
extern int ModManager_ManagerObj_Type;
extern void* ModManager_ManagerObj_mValue_IValue;
extern unsigned char str_empty[];
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* str, const char* src, int len);
void UIUtils_CreateManagedString(void* movie, void* value, const char* str);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void* self, void* a, void* b, const char* name, void* value, int64_t count, uint8_t flag);
void MemoryManager_Deallocate(void* mgr, void* ptr, int flag);
void MemoryManager_UpdateInitState(void* mgr, void* ptr);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* obj, void* value, void* data);

void ModManager_ShowDetailsPageError(const char* astrErrorText, int aErrorType, int aErrorResult)
{
    BSString errorText;
    GFxValue errorTextVal;
    errorTextVal.m0 = 0;
    (&errorTextVal.m8)[0] = 0;
    errorText.m0 = 0;
    errorText.m8 = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&errorText, astrErrorText, 0);

    const char* text = (const char*)errorText.m0;
    UIUtils_CreateManagedString(ModManager_ManagerObj->movie, &errorTextVal,
                  text ? text : (const char*)str_empty);

    uint8_t flag = (uint8_t)((ModManager_ManagerObj_Type & 0x8f) == 0xa);
    Scaleform_GFx_Value_ObjectInterface_Invoke(ModManager_ManagerObj, ModManager_ManagerObj_mValue_IValue, 0, "ShowDetailsPageError", &errorTextVal, 1, flag);

    if (text != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)text, 0);
    }
    if ((uint8_t)(errorTextVal.m8 >> 6) & 1)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(errorTextVal.m0, &errorTextVal, (&errorTextVal.m10)[0]);
    }
}
}   // namespace ns_ModManager_ShowDetailsPageError

// @f4 0x140b6f770  game/interface/menus/MainMenu_ModManager.cpp:1126
namespace ns_ModManager_DoLinkedLogin {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern "C" void BSPlatform_BSBethesdaPlatform_Logout(void* self);
extern "C" void ModManager_ShowSpinnerText(const char* text);
extern "C" void* BSSystemUtility_QInstance();
extern "C" void ModManager_SteamAuthLoginCallback();
extern "C" void BSSystemUtility_AuthenticateUser(void* self);

extern "C" void ModManager_DoLinkedLogin()
{
    BSPlatform_BSBethesdaPlatform_Logout(BSTSingletonSDMBase_pinstanceS_BSPlatform);
    ModManager_ShowSpinnerText("$Logging you in...");
    void* obj = BSSystemUtility_QInstance();
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8) = &ModManager_SteamAuthLoginCallback;
    void* obj2 = BSSystemUtility_QInstance();
    BSSystemUtility_AuthenticateUser(obj2);
}
}   // namespace ns_ModManager_DoLinkedLogin

// @f4 0x140b6f7e0  game/interface/menus/MainMenu_ModManager.cpp:1530
namespace ns_MainMenu_ModManager_lambda_a4f87ba9_operator_call {
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        void ObjectRelease(Value* value, void* data);
    };

    enum ValueType
    {
        VT_Undefined = 0,
        VT_DisplayObject = 0x0a,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(0), type(VT_Undefined) {}
    ~Value()
    {
        if (static_cast<bool>((type >> 6) & 1))
            pObjectInterface->ObjectRelease(this, pData);
    }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(pData, name, value, (type & VTC_TypeMask) == VT_DisplayObject);
    }

private:
    ObjectInterface* pObjectInterface;
    unsigned int type;
    void* pData;
    void* pNext;
};
} }

namespace BSPlatform {
enum BNetResult : int;

class BSUserContent
{
public:
    BSUserContent();
    ~BSUserContent();

private:
    uint64_t contentData[0x158 / sizeof(uint64_t)];
};

class BSBethesdaPlatform
{
public:
    uint64_t GetUGCAsync(const char* name, std::function<void(BNetResult, uint64_t, const BSUserContent&)> callback);
};
}

void* AllocateDefaultAlignedBytes(size_t size);

namespace ModManager {
struct __declspec(novtable) AsyncModRequest
{
    AsyncModRequest(uint64_t requestID, unsigned int requestType, unsigned int requestFlags)
        : requestID(requestID), requestType(requestType), requestFlags(requestFlags), context(0) {}

    virtual ~AsyncModRequest();

    uint64_t requestID;
    unsigned int requestType;
    unsigned int requestFlags;
    void* context;
};

struct GetDetailsRequest : AsyncModRequest
{
    static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory);

    __forceinline GetDetailsRequest(uint64_t requestID) : AsyncModRequest(requestID, 0x10, 0x145) {}
    virtual ~GetDetailsRequest();

    BSPlatform::BSUserContent userContent;
    int manifestVersion;
};

void AddAsyncRequest_NoCreate(AsyncModRequest* request);
void GetUGCCallbackFn(BSPlatform::BNetResult result, uint64_t requestID, const BSPlatform::BSUserContent& content);
}

extern "C" BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern "C" Scaleform::GFx::Value ModManager_ModsDataMap;
extern "C" Scaleform::GFx::Value ModManager_BlacklistedMods;
extern "C" const char str_manifest[];

inline void CopyManifestPart(char* destination, const char* source, const size_t& length)
{
    strncpy_s(destination, length + 1, source, length);
}

struct ManifestVisitor
{
    char (&nameBuffer)[260];
    bool& foundManifest;
};

// src: PC_PDB_2019 0x140b6f7e0
extern "C" int MainMenu_ModManager_lambda_a4f87ba9_operator_call(const ManifestVisitor* captures, const char* apFilePath)
{
    Scaleform::GFx::Value modDataObj;
    const char* name = strrchr(apFilePath, '/') + 1;
    const char* dash = strchr(apFilePath, '-');
    const char* extension = strrchr(apFilePath, '.');
    memset(captures->nameBuffer, 0, sizeof(captures->nameBuffer));

    if (dash && extension && _stricmp(extension, str_manifest) == 0)
    {
        const size_t nameLength = dash - name;
        CopyManifestPart(captures->nameBuffer, name, nameLength);
        if (!ModManager_ModsDataMap.GetMember(captures->nameBuffer, &modDataObj) &&
            !ModManager_BlacklistedMods.GetMember(captures->nameBuffer, &modDataObj))
        {
            const uint64_t requestID = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetUGCAsync(captures->nameBuffer, ModManager::GetUGCCallbackFn);
            if (requestID != UINT64_MAX)
            {
                ModManager::GetDetailsRequest* request = new ModManager::GetDetailsRequest(requestID);
                ModManager::AddAsyncRequest_NoCreate(request);
                if (request != 0)
                {
                    memset(captures->nameBuffer, 0, sizeof(captures->nameBuffer));
                    CopyManifestPart(captures->nameBuffer, 1 + dash, (extension - (dash + 1)));
                    request->manifestVersion = atoi(captures->nameBuffer);
                }
            }
            captures->foundManifest = true;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_MainMenu_ModManager_lambda_a4f87ba9_operator_call

// @f4 0x140b6fa20  game/interface/menus/MainMenu_ModManager.cpp:1564
namespace ns_MainMenu_ModManager_lambda_9e1d48c8_operator_call {
// Deletes a Creation Kit module file when the given path ends in ".ckm".
void BSSystemFile_DeleteFileA(const char* path);

int MainMenu_ModManager_lambda_9e1d48c8_operator_call(void* owner, const char* apFilePath) {
    const char* extension = strrchr(apFilePath, '.');
    if (extension != nullptr && _stricmp(extension, ".ckm") == 0) {
        BSSystemFile_DeleteFileA(apFilePath);
    }
    return BSContainer::Continue;
}
}   // namespace ns_MainMenu_ModManager_lambda_9e1d48c8_operator_call

// @f4 0x140b6fa70  game/interface/menus/MainMenu_ModManager.cpp:1571
namespace ns_MainMenu_ModManager_lambda_9e1d48c8_helper_func_cdecl {
void BSSystemFile_DeleteFileA(char*);
extern void* imp_strrchr;
extern void* imp_stricmp;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MainMenu_ModManager_lambda_9e1d48c8_helper_func_cdecl(char* apFilePath)
{
    char* result1 = reinterpret_cast<char* (*)(char*, uint32_t)>(imp_strrchr)(apFilePath, 0x2E);
    if (result1 != 0) {
        uint32_t result2 = reinterpret_cast<uint32_t (*)(char*, const char*)>(imp_stricmp)(result1, ".ckm");
        if (result2 == 0) {
            BSSystemFile_DeleteFileA(apFilePath);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_MainMenu_ModManager_lambda_9e1d48c8_helper_func_cdecl

// @f4 0x140b70360  game/interface/menus/MainMenu_ModManager.cpp:2516
namespace ns_ModManager_LinkAccount {
void* BSSystemUtility_QInstance();
void ModManager_SteamAuthLinkCallback();
void BSSystemUtility_AuthenticateUser(void* object);

struct Object
{
    uint8_t unknown000[0xa8];
    void* handler;
};

void ModManager_LinkAccount()
{
    Object* first = static_cast<Object*>(BSSystemUtility_QInstance());
    first->handler = ModManager_SteamAuthLinkCallback;
    Object* second = static_cast<Object*>(BSSystemUtility_QInstance());
    BSSystemUtility_AuthenticateUser(second);
}
}   // namespace ns_ModManager_LinkAccount

// @f4 0x140b75000  bscore/bstarrayalg.h:137
namespace ns_ClearArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator {
// ClearArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class AsyncModRequest
{
public:
    virtual ~AsyncModRequest();
};

struct ItemArray
{
    AsyncModRequest** begin() { return base.size == 0 ? 0 : static_cast<AsyncModRequest**>(allocator.data); }
    AsyncModRequest** end() { return base.size == 0 ? 0 : static_cast<AsyncModRequest**>(allocator.data) + base.size; }

    void ClearArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator(bool abFreeMemory)
{
    for (AsyncModRequest* item : *this)
        delete item;
    if (allocator.data)
    {
        if (abFreeMemory)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_ClearArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator

// @f4 0x140b75530  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_MainMenu_ModManager {
template<class Char, int MaxLength, class Policy>
class BSStringT {
    Char* data;
    unsigned short length, capacity;
public:
    BSStringT() : data(0), length(0), capacity(0) {}
    void Set(const Char*, size_t);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<>
template<>
// src: PC_PDB_2019 0x140b75530
void BSTArray<String, BSScrapArrayAllocator>::ConstructItems<const char*>(
    unsigned aiStartIndex, unsigned aiCount, const char* aP0)
{
    String* next = static_cast<String*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        if (next) {
            new (next) String;
            next->Set(aP0, 0);
        }
}
}   // namespace ns_BSTArray_ConstructItems_MainMenu_ModManager

// @f4 0x140b75720  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_e175790a {
struct Entry
{
    uint8_t unknown000[8];
    void* value;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

int Find_lambda_e175790a(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint64_t index = aiStartIndex; aiStartIndex < count; ++aiStartIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = arArray->entries[index];
        if (entry->value == arValue->value)
            found = (int)aiStartIndex;
    }
    return found;
}
}   // namespace ns_Find_lambda_e175790a

// @f4 0x140b75770  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ModManager_DownloadImageRequest_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140b757c0  bscore/bstarrayalg.h:220
namespace ns_Find_ModManager_DownloadImageRequest_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_ModManager_DownloadImageRequest_BSTArray(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ModManager_DownloadImageRequest_BSTArray

// @f4 0x140b75810  bscore/bstarrayalg.h:197
namespace ns_Find_BSStringT_char_1_DynamicMemoryManagementPol_ArrayEqualFunctor {
template<class Char, int Max> class DynamicMemoryManagementPol {};
template<class Char, int Max, template<class, int> class Policy>
class BSStringT : public Policy<Char, Max> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    const Char* c_str() const { return pString ? pString : ""; }

    int StrCmp(const BSStringT& arString, bool abIgnoreCase) const {
        const Char* rhs = arString.c_str();
        const Char* lhs = c_str();
        int result = 0;
        if (rhs)
            result = abIgnoreCase ? _stricmp(lhs, rhs) : strcmp(lhs, rhs);
        else if (pString)
            result = 1;
        return result;
    }

    bool operator==(const BSStringT& other) const {
        return !StrCmp(other, true);
    }
};


template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

template<class T, class Functor, class Allocator, class Value>
// src: PC_PDB_2019 0x140b75810
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, const Functor& arFunctor)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
typedef ArrayEqualFunctor<BSString, BSString> StringEqual;
template unsigned Find<BSString, StringEqual, BSTArrayHeapAllocator, BSString>(
    const BSTArray<BSString, BSTArrayHeapAllocator>&, const BSString&, unsigned, const StringEqual&);
}   // namespace ns_Find_BSStringT_char_1_DynamicMemoryManagementPol_ArrayEqualFunctor

// @f4 0x140b758b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSStringT_char_1_DynamicMemoryManagementPol_BSTArray {
template<class Char, int Max> class DynamicMemoryManagementPol {};
template<class Char, int Max, template<class, int> class Policy>
class BSStringT : public Policy<Char, Max> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    const Char* c_str() const { return pString ? pString : ""; }

    int StrCmp(const BSStringT& arString, bool abIgnoreCase) const {
        const Char* rhs = arString.c_str();
        const Char* lhs = c_str();
        int result = 0;
        if (rhs)
            result = abIgnoreCase ? _stricmp(lhs, rhs) : strcmp(lhs, rhs);
        else if (pString)
            result = 1;
        return result;
    }

    bool operator==(const BSStringT& other) const {
        return !StrCmp(other, true);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template<class T, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue);

template<>
// src: PC_PDB_2019 0x140b758b0
unsigned Find<BSString, BSTArrayHeapAllocator, BSString>(const BSTArray<BSString, BSTArrayHeapAllocator>& arArray, const BSString& arValue)
{
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = 0; i < size && found == ~0u; ++i) {
        if (arArray[i] == arValue)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_BSStringT_char_1_DynamicMemoryManagementPol_BSTArray

// @f4 0x140b75950  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ModManager {
class AsyncModRequest
{
public:
    virtual void* Destroy(uint32_t flags);
};

struct PointerArray
{
    AsyncModRequest** data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    AsyncModRequest** begin() { return base.size == 0 ? 0 : data; }
    AsyncModRequest** end() { return base.size == 0 ? 0 : data + base.size; }
};

int BSTArray_ForEach_ModManager(PointerArray* array)
{
    AsyncModRequest** it = array->begin();
    AsyncModRequest** last = array->end();
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->Destroy(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_ModManager

// @f4 0x140b759b0  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_62b8d407 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int MainMenu_ModManager_lambda_62b8d407_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_62b8d407(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = MainMenu_ModManager_lambda_62b8d407_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_62b8d407

// @f4 0x140b75a20  bssystem/BSSystemDir.h:94
namespace ns_BSSystemDir_ForEachFile_lambda_9a1c741b {
struct DirEntryIter {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int MainMenu_ModManager_lambda_9a1c741b_operator_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries(const char* apPath, void* arFunctor, bool abRecurse) {
    int result = 1;
    DirEntryIter systemDir;
    BSSystemDir_ctor(&systemDir, apPath);
    if (systemDir.errorCode == 0) {
        bool bcompleted = false;
        while (result == 1 && !bcompleted && systemDir.errorCode == 0) {
            if (BSSystemDir_NextEntry(&systemDir, &bcompleted) == 0 && !bcompleted) {
                uint32_t attrs = systemDir.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && abRecurse) {
                    if (_stricmp(systemDir.entryName, ".") != 0 && _stricmp(systemDir.entryName, "..") != 0) {
                        DirPathBuf subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(apPath, systemDir.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries(subPath, arFunctor, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", apPath, systemDir.entryName);
                    result = MainMenu_ModManager_lambda_9a1c741b_operator_call(arFunctor, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&systemDir);
    return result;
}
}   // namespace ns_BSSystemDir_ForEachFile_lambda_9a1c741b

// @f4 0x140b75bd0  bssystem/BSSystemDir.h:94
namespace ns_BSSystemDir_ForEachFile_lambda_9caea990 {
struct DirEntryIter {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int MainMenu_ModManager_lambda_9caea990_operator_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries(const char* apPath, void* arFunctor, bool abRecurse) {
    int result = 1;
    DirEntryIter systemDir;
    BSSystemDir_ctor(&systemDir, apPath);
    if (systemDir.errorCode == 0) {
        bool bcompleted = false;
        while (result == 1 && !bcompleted && systemDir.errorCode == 0) {
            if (BSSystemDir_NextEntry(&systemDir, &bcompleted) == 0 && !bcompleted) {
                uint32_t attrs = systemDir.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && abRecurse) {
                    if (_stricmp(systemDir.entryName, ".") != 0 && _stricmp(systemDir.entryName, "..") != 0) {
                        DirPathBuf subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(apPath, systemDir.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries(subPath, arFunctor, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", apPath, systemDir.entryName);
                    result = MainMenu_ModManager_lambda_9caea990_operator_call(arFunctor, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&systemDir);
    return result;
}
}   // namespace ns_BSSystemDir_ForEachFile_lambda_9caea990

// @f4 0x140b75d80  bssystem/BSSystemDir.h:94
namespace ns_BSSystemDir_ForEachFile_lambda_9e1d48c8 {
extern "C" char str_empty;
extern "C" char str_empty_2;
extern "C" char str_empty_31;

struct Functor
{
    void* unk00;
};

struct Object
{
    char path[260];
    uint32_t unk104;
    void* handle;
    uint32_t attributes;
    uint8_t unk114[0x28];
    char fileName[260];
    uint8_t unk240[0x10];
    bool firstFile;
    uint32_t lastError;
    uint64_t entryPos;
};

struct PathBuffer
{
    char data[260];
    uint32_t unk104;
    const char* ptr;
    uint32_t length;
};

void BSSystemDir_ctor(Object* dir, const char* path);
int BSSystemDir_NextEntry(Object* dir, bool& completed);
bool FilePathUtilities_Join(const char* path, const char* name, PathBuffer& result);
void BSSystemDir_dtor(Object* dir);
int BSSystemFile_DeleteFileA(const char* path);
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

// src: PC_PDB_2019 0x140b75d80
int BSSystemDir_ForEachFile_lambda_9e1d48c8(const char* apPath, Functor arFunctor, bool abRecurse)
{
    int result = 1;
    Object systemDir;
    BSSystemDir_ctor(&systemDir, apPath);
    if (systemDir.lastError == 0)
    {
        bool bcompleted = false;
        while (!bcompleted && systemDir.lastError == 0)
        {
            PathBuffer fullPath;
            int error = BSSystemDir_NextEntry(&systemDir, bcompleted);
            if (error == 0 && !bcompleted)
            {
                uint32_t attributes = systemDir.attributes;
                if (((uint8_t)(attributes >> 4) & 1) != 0 && abRecurse)
                {
                    if (_stricmp(systemDir.fileName, &str_empty_2) != 0 &&
                        _stricmp(systemDir.fileName, &str_empty_31) != 0)
                    {
                        fullPath.ptr = 0;
                        fullPath.length = 0;
                        FilePathUtilities_Join(apPath, systemDir.fileName, fullPath);
                        const char* target = fullPath.ptr != 0 ? fullPath.ptr : &str_empty;
                        result = BSSystemDir_ForEachFile_lambda_9e1d48c8(target, arFunctor, true);
                    }
                }
                else if ((attributes & 0x2a0) != 0)
                {
                    FormatTextBuffer(fullPath.data, 0x104, "%s/%s", apPath, systemDir.fileName);
                    char* dot = strrchr(fullPath.data, '.');
                    if (dot != 0 && _stricmp(dot, ".ckm") == 0)
                        BSSystemFile_DeleteFileA(fullPath.data);
                    result = 1;
                }
            }
            if (result == 1)
                continue;
            break;
        }
    }
    BSSystemDir_dtor(&systemDir);
    return result;
}
}   // namespace ns_BSSystemDir_ForEachFile_lambda_9e1d48c8

// @f4 0x140b75f30  bssystem/BSSystemDir.h:94
namespace ns_BSSystemDir_ForEachFile_lambda_a4f87ba9 {
struct DirEntryIter {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int MainMenu_ModManager_lambda_a4f87ba9_operator_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries(const char* apPath, void* arFunctor, bool abRecurse) {
    int result = 1;
    DirEntryIter systemDir;
    BSSystemDir_ctor(&systemDir, apPath);
    if (systemDir.errorCode == 0) {
        bool bcompleted = false;
        while (result == 1 && !bcompleted && systemDir.errorCode == 0) {
            if (BSSystemDir_NextEntry(&systemDir, &bcompleted) == 0 && !bcompleted) {
                uint32_t attrs = systemDir.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && abRecurse) {
                    if (_stricmp(systemDir.entryName, ".") != 0 && _stricmp(systemDir.entryName, "..") != 0) {
                        DirPathBuf subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(apPath, systemDir.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries(subPath, arFunctor, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", apPath, systemDir.entryName);
                    result = MainMenu_ModManager_lambda_a4f87ba9_operator_call(arFunctor, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&systemDir);
    return result;
}
}   // namespace ns_BSSystemDir_ForEachFile_lambda_a4f87ba9

// @f4 0x140b760e0  bssystem/BSSystemDir.h:94
namespace ns_BSSystemDir_ForEachFile_lambda_aab07fd1 {
struct DirEntryIter {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int MainMenu_ModManager_lambda_aab07fd1_operator_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries(const char* apPath, void* arFunctor, bool abRecurse) {
    int result = 1;
    DirEntryIter systemDir;
    BSSystemDir_ctor(&systemDir, apPath);
    if (systemDir.errorCode == 0) {
        bool bcompleted = false;
        while (result == 1 && !bcompleted && systemDir.errorCode == 0) {
            if (BSSystemDir_NextEntry(&systemDir, &bcompleted) == 0 && !bcompleted) {
                uint32_t attrs = systemDir.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && abRecurse) {
                    if (_stricmp(systemDir.entryName, ".") != 0 && _stricmp(systemDir.entryName, "..") != 0) {
                        DirPathBuf subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(apPath, systemDir.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries(subPath, arFunctor, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", apPath, systemDir.entryName);
                    result = MainMenu_ModManager_lambda_aab07fd1_operator_call(arFunctor, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&systemDir);
    return result;
}
}   // namespace ns_BSSystemDir_ForEachFile_lambda_aab07fd1

// @f4 0x140b76290  bssystem/BSSystemDir.h:94
namespace ns_BSSystemDir_ForEachFile_lambda_e7ce949c {
struct DirEntryIter {
    uint64_t stateStorage[34];
    uint32_t fileAttributes;
    uint32_t metadataFields[10];
    char entryName[0x104];
    uint32_t tailFields[5];
    uint32_t errorCode;
    uint32_t alignTail;
};

struct DirPathBuf {
    char inlineChars[0x108];
    const char* dataPtr;
    uint32_t length;
};

extern void BSSystemDir_ctor(DirEntryIter* self, const char* path);
extern uint32_t BSSystemDir_NextEntry(DirEntryIter* self, bool* outDone);
extern void BSSystemDir_dtor(DirEntryIter* self);
extern void FilePathUtilities_Join(const char* dir, const char* sub, DirPathBuf* outPath);
extern int FormatTextBuffer(char* dst, size_t dstSize, const char* fmt, ...);
extern int MainMenu_ModManager_lambda_e7ce949c_operator_call(void* ctx, const char* path);

static inline bool TestFileAttrBit(uint32_t attrs, uint32_t bit) {
    return ((attrs >> bit) & 1u) != 0;
}

// src: reasoned name (recursive directory entry walker with per-file callback)
int WalkDirectoryEntries(const char* apPath, void* arFunctor, bool abRecurse) {
    int result = 1;
    DirEntryIter systemDir;
    BSSystemDir_ctor(&systemDir, apPath);
    if (systemDir.errorCode == 0) {
        bool bcompleted = false;
        while (result == 1 && !bcompleted && systemDir.errorCode == 0) {
            if (BSSystemDir_NextEntry(&systemDir, &bcompleted) == 0 && !bcompleted) {
                uint32_t attrs = systemDir.fileAttributes;
                if (TestFileAttrBit(attrs, 4) && abRecurse) {
                    if (_stricmp(systemDir.entryName, ".") != 0 && _stricmp(systemDir.entryName, "..") != 0) {
                        DirPathBuf subBuf;
                        subBuf.dataPtr = 0;
                        subBuf.length = 0;
                        FilePathUtilities_Join(apPath, systemDir.entryName, &subBuf);
                        const char* subPath = subBuf.dataPtr ? subBuf.dataPtr : "";
                        result = WalkDirectoryEntries(subPath, arFunctor, true);
                    }
                } else if ((attrs & 0x2a0) != 0) {
                    char fullPath[0x104];
                    FormatTextBuffer(fullPath, 0x104, "%s/%s", apPath, systemDir.entryName);
                    result = MainMenu_ModManager_lambda_e7ce949c_operator_call(arFunctor, fullPath);
                }
            }
        }
    }
    BSSystemDir_dtor(&systemDir);
    return result;
}
}   // namespace ns_BSSystemDir_ForEachFile_lambda_e7ce949c

// @f4 0x140b76440  VC/xmemory0:22
namespace ns_std_Allocate_Callable_fun_BSTArray_BSUserContent {
// std_Allocate_Callable_fun_BSTArray_BSUserContent: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Callable_fun_BSTArray_BSUserContent(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Callable_fun_BSTArray_BSUserContent

// @f4 0x140b764b0  VC/xmemory0:22
namespace ns_std_Allocate_Callable_fun_BNetResult_BSUserContent {
// std_Allocate_Callable_fun_BNetResult_BSUserContent: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Callable_fun_BNetResult_BSUserContent(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Callable_fun_BNetResult_BSUserContent

// @f4 0x140b76760  bscore/BSTArray.inl:43
namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_ctor

// @f4 0x140b76780  bscore/BSTArray.inl:43
namespace ns_BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_ctor

// @f4 0x140b767a0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSStringT_char_1_DynamicMemoryManagementPol_uint {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_ctor_BSStringT_char_1_DynamicMemoryManagementPol_uint

// @f4 0x140b76800  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_ctor

// @f4 0x140b76820  bscore/BSTArray.inl:102
namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_ctor_MainMenu_ModManager {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A heap string (BSStringT<char>).  src: PC_PDB_2019 (layout)
struct Unknown_String {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace BSPlatform {
namespace BSUserContent {

// The release notes of a piece of user content.  src: PC_PDB_2019 (layout)
class ReleaseNote {
public:
    Unknown_String sDescription;
    Unknown_String sVersionName;
    Unknown_String sPublished;
    Unknown_String sUpdated;
    Unknown_String sId;
    int iVersion;
};

}
}

// A BSTArray<BSPlatform::BSUserContent::ReleaseNote> on the heap allocator.  src: PC_PDB_2019 0x140b76820
class Unknown {
public:
    // The copy constructor.  src: PC_PDB_2019 0x140b76820
    Unknown* BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_ctor(const Unknown& aCopy);

    // ConstructItems: copy-constructs count items at index.  src: PC_PDB_2019 0x140b753a0
    void BSTArray_ConstructItems_ReleaseNote(uint32_t index, uint32_t count, const BSPlatform::BSUserContent::ReleaseNote& item);

    const BSPlatform::BSUserContent::ReleaseNote* begin() const
    {
        const BSPlatform::BSUserContent::ReleaseNote* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const BSPlatform::BSUserContent::ReleaseNote*>(allocator.data);
        }
        return first;
    }
    const BSPlatform::BSUserContent::ReleaseNote* end() const
    {
        const BSPlatform::BSUserContent::ReleaseNote* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSPlatform::BSUserContent::ReleaseNote*>(allocator.data) + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSPlatform::BSUserContent::ReleaseNote));
    }

    void Add(const BSPlatform::BSUserContent::ReleaseNote& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSPlatform::BSUserContent::ReleaseNote));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            BSTArray_ConstructItems_ReleaseNote(index, 1, item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_ctor(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    const BSPlatform::BSUserContent::ReleaseNote* item = aCopy.begin();
    const BSPlatform::BSUserContent::ReleaseNote* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_ctor_MainMenu_ModManager

// @f4 0x140b76910  bscore/BSTArray.inl:102
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor_MainMenu_ModManager {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown;

void BSTArrayHeapAllocator_ctor(Unknown* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown {
public:
    Unknown(const Unknown& other);

    Unknown_Iterator<const uint32_t> begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return Unknown_Iterator<const uint32_t>(first);
    }
    Unknown_Iterator<const uint32_t> end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return Unknown_Iterator<const uint32_t>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    void Push(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies another array: reserves its count, then adds its items one by one.
Unknown::Unknown(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&base);
    Reserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Push(item);
    }
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor_MainMenu_ModManager

// @f4 0x140b76a00  bscore/BSTArray.inl:102
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_MainMenu_ModManager {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown;

void BSTArrayHeapAllocator_ctor(Unknown* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown {
public:
    Unknown(const Unknown& other);

    Unknown_Iterator<const uint32_t> begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return Unknown_Iterator<const uint32_t>(first);
    }
    Unknown_Iterator<const uint32_t> end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return Unknown_Iterator<const uint32_t>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    void Push(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies another array: reserves its count, then adds its items one by one.
Unknown::Unknown(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&base);
    Reserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Push(item);
    }
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_MainMenu_ModManager

// @f4 0x140b76af0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_uint {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct LocalBSTArray {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" LocalBSTArray* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_uint(LocalBSTArray* self, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->size, &functor, aiReserveSize, 4);
    return self;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_uint

// @f4 0x140b76d20
namespace ns_BSPlatform_BSUserContent_ctor_MainMenu_ModManager {
struct CreationText {

  char *data;
  unsigned short length, capacity;
  void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char *value, unsigned length);
  CreationText(const CreationText &other) throw()
      : data(0), length(0), capacity(0) {
    BSStringT_char_1_DynamicMemoryManagementPol_Set(other.data ? other.data : "", 0);
  }
};

struct CreationFileList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_ctor(const CreationFileList &other);
  CreationFileList(const CreationFileList &other) throw() {
    BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_ctor(other);
  }
};
struct CreationCategoryList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_ctor_BSStringT_char_1_CreationClubMenu(const CreationCategoryList &other);
  CreationCategoryList(const CreationCategoryList &other) throw() {
    BSTArray_ctor_BSStringT_char_1_CreationClubMenu(other);
  }
};

struct CreationImageList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor(const CreationImageList &other);
  CreationImageList(const CreationImageList &other) throw() {
    BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor(other);
  }
};
struct CreationAttachmentList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_MainMenu_ModManager(const CreationAttachmentList &other);
  CreationAttachmentList(const CreationAttachmentList &other) throw() {
    BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_MainMenu_ModManager(other);
  }
};
struct CreationVersionList {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  void BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_ctor(const CreationVersionList &other);
  CreationVersionList(const CreationVersionList &other) throw() {
    BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_ctor(other);
  }
};

struct ReleaseInfo {
  CreationText version;
  unsigned __int64 published;
};
struct CreationEntry {
  unsigned char type;
  CreationText title;
  CreationText description;
  CreationText author;
  CreationText identifier;
  CreationText thumbnail;
  unsigned category;
  unsigned revision;
  bool enabled;
  bool available;
  bool featured;
  CreationText platform;
  unsigned rating;
  unsigned ratingCount;
  unsigned price;
  unsigned __int64 contentId;
  unsigned credits;
  unsigned size;
  unsigned downloads;
  unsigned endorsements;
  unsigned major;
  unsigned minor;
  unsigned patch;
  ReleaseInfo release;
  CreationFileList files;
  CreationImageList images;
  CreationCategoryList categories;
  CreationCategoryList tags;
  CreationAttachmentList attachments;
  CreationVersionList versions;
  CreationEntry(const CreationEntry &);
};
// src: REASONED, creation catalog entry with version and publication metadata.
CreationEntry::CreationEntry(const CreationEntry &other)
    : type(other.type), title(other.title), description(other.description),
      author(other.author), identifier(other.identifier),
      thumbnail(other.thumbnail), category(other.category),
      revision(other.revision), enabled(other.enabled),
      available(other.available), featured(other.featured),
      platform(other.platform), rating(other.rating),
      ratingCount(other.ratingCount), price(other.price),
      contentId(other.contentId), credits(other.credits), size(other.size),
      downloads(other.downloads), endorsements(other.endorsements),
      major(other.major), minor(other.minor), patch(other.patch),
      release(other.release), files(other.files), images(other.images),
      categories(other.categories), tags(other.tags),
      attachments(other.attachments), versions(other.versions) {}
}   // namespace ns_BSPlatform_BSUserContent_ctor_MainMenu_ModManager

// @f4 0x140b76f90  game/interface/menus/MainMenu_ModManager.cpp:649
namespace ns_ModManager_CategorySearchRequest_ctor {
struct ArrayHeap;
struct ArrayCount;
struct Query;
struct Callback;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// src: RTTI ModManager::CategorySearchRequest
extern void* ModManager_CategorySearchRequest_vftable[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// The base request: query, category, request code and callback.  src: reasoned name
struct Request {
    void** vtable;
    Query* query;
    int category;
    uint32_t code;
    Callback* callback;
    Request(int c, Query* q, Callback* cb) : query(q), category(c), code(0x145), callback(cb) {}
};

// src: RTTI ModManager::CategorySearchRequest
struct CategorySearchRequestHead : Request {
    CategorySearchRequestHead(int c, Query* q, Callback* cb) : Request(c, q, cb) { vtable = ModManager_CategorySearchRequest_vftable; }
};

// src: RTTI ModManager::CategorySearchRequest
struct CategorySearchRequest : CategorySearchRequestHead {
    uint32_t page;
    Array results;

    CategorySearchRequest(int category, Query* query, Callback* callback);
};

CategorySearchRequest::CategorySearchRequest(int aType, Query* aID, Callback* aAffectedContent)
    : CategorySearchRequestHead(aType, aID, aAffectedContent), page(0)
{
}
}   // namespace ns_ModManager_CategorySearchRequest_ctor

// @f4 0x140b77080  game/interface/menus/MainMenu_ModManager.cpp:3749
namespace ns_ModManager_DeleteMod_ConfirmCallback_ctor {
extern void* ModManager_DeleteMod_ConfirmCallback_vftable[];

void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* first, void* second, void* third);

struct Value
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0C;
    void* unk10;
    void* unk18;
};

struct DeleteMod_ConfirmCallback
{
    void* vptr;
    uint32_t unk08;
    uint32_t unk0C;
    Value handle;
};

DeleteMod_ConfirmCallback* ModManager_DeleteMod_ConfirmCallback_ctor(DeleteMod_ConfirmCallback* self, Value* aDeleteMod)
{
    self->unk08 = 0;
    (&self->vptr)[0] = ModManager_DeleteMod_ConfirmCallback_vftable;
    Value* handle = &self->handle;
    handle->unk00 = 0;
    handle->flags = aDeleteMod->flags;
    (&handle->unk10)[0] = aDeleteMod->unk10;
    handle->unk18 = aDeleteMod->unk18;
    if ((uint8_t)(aDeleteMod->flags >> 6) & 1)
    {
        void* object = aDeleteMod->unk00;
        handle->unk00 = object;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(object, handle, handle->unk10);
    }
    return self;
}
}   // namespace ns_ModManager_DeleteMod_ConfirmCallback_ctor

// @f4 0x140b77150  game/interface/menus/MainMenu_ModManager.cpp:394
namespace ns_ModManager_DownloadedTextureData_ctor {

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE {
            kFreed = 3,
        };

        // src: PC_PDB_2019 (bound name)
        DownloadedTextureData();

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };
}

// An empty texture slot, not used by anything.  src: PC_PDB_2019 0x140b77150
ModManager::DownloadedTextureData::DownloadedTextureData() : _Usage(kFreed), _UserCount(0), _CurrAge(0)
{
}
}   // namespace ns_ModManager_DownloadedTextureData_ctor

// @f4 0x140b77180  game/interface/menus/MainMenu_ModManager.cpp:668
namespace ns_ModManager_GetDependencyRequest_ctor {
struct GetDependencyRequest;

struct Member20_Object
{
	char data[0x160];
};

struct BSUserContent
{
	char data[0x8];
};

struct GetDependencyRequest
{
	void** pVtable;
	unsigned __int64 _ID;
	unsigned int _Type;
	unsigned int _Result;
	unsigned __int64 _AffectedContentID;
	Member20_Object _ContentUGC;
	BSUserContent _DependentMod;
};

extern void* ModManager_GetDetailsRequest_vftable[];
extern void* ModManager_GetDependencyRequest_vftable[];
void BSPlatform_BSUserContent_ctor(void*);
void BSPlatform_BSUserContent_ctor_MainMenu_ModManager(void*, unsigned __int64);
void BSPlatform_BSUserContent_dtor(unsigned __int64);

GetDependencyRequest* ModManager_GetDependencyRequest_ctor(GetDependencyRequest* apThis, unsigned int aType, unsigned __int64 aID, unsigned __int64 dependentMod, unsigned __int64 aAffectedContent)
{
	apThis->_ID = aID;
	apThis->_AffectedContentID = aAffectedContent;
	apThis->_Type = (unsigned int)aType;
	apThis->_Result = BSPlatform::BNET_NONE;
	apThis->pVtable = ModManager_GetDetailsRequest_vftable;
	BSPlatform_BSUserContent_ctor(&apThis->_ContentUGC);
	apThis->pVtable = ModManager_GetDependencyRequest_vftable;
	BSPlatform_BSUserContent_ctor_MainMenu_ModManager(&apThis->_DependentMod, dependentMod);
	BSPlatform_BSUserContent_dtor(dependentMod);
	return apThis;
}
}   // namespace ns_ModManager_GetDependencyRequest_ctor

// @f4 0x140b771f0  game/interface/menus/MainMenu_ModManager.cpp:659
namespace ns_ModManager_GetDetailsRequest_ctor {
void BSPlatform_BSUserContent_ctor(char*);
extern char ModManager_GetDetailsRequest_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ModManager_GetDetailsRequest_ctor(char* self, uint32_t aType, char* aID, char* aAffectedContent)
{
    *reinterpret_cast<char**>((self + 0x8)) = aID;
    *reinterpret_cast<uint32_t*>((self + 0x10)) = aType;
    *reinterpret_cast<uint32_t*>((self + 0x14)) = 0x145;
    *reinterpret_cast<char**>((self + 0x18)) = aAffectedContent;
    *reinterpret_cast<char**>(self) = ModManager_GetDetailsRequest_vftable;
    BSPlatform_BSUserContent_ctor((self + 0x20));
    return self;
}
}   // namespace ns_ModManager_GetDetailsRequest_ctor

// @f4 0x140b77270
namespace ns_BSPlatform_BSUserContent_ReleaseNote_ctor_MainMenu_ModManager {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, const char* str, uint32_t flags);
extern "C" const char str_empty;

struct Src {
    uint8_t unk00[0x50];
    uint32_t unk50;
};

struct ReleaseNote {
    uint8_t unk00[0x50];
    uint32_t iVersion;
};

extern "C" ReleaseNote* BSPlatform_BSUserContent_ReleaseNote_ctor(ReleaseNote* self, Src* src)
{
    const char* empty = &str_empty;

    *reinterpret_cast<void**>(self) = nullptr;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8) = 0;
    const char* s0 = *reinterpret_cast<const char**>(src);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, s0 != nullptr ? s0 : empty, 0);

    uint8_t* p10 = reinterpret_cast<uint8_t*>(self) + 0x10;
    *reinterpret_cast<void**>(p10) = nullptr;
    *reinterpret_cast<uint32_t*>(p10 + 8) = 0;
    const char* s1 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x10);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(p10, s1 != nullptr ? s1 : empty, 0);

    uint8_t* p20 = reinterpret_cast<uint8_t*>(self) + 0x20;
    *reinterpret_cast<void**>(p20) = nullptr;
    *reinterpret_cast<uint32_t*>(p20 + 8) = 0;
    const char* s2 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x20);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(p20, s2 != nullptr ? s2 : empty, 0);

    uint8_t* p30 = reinterpret_cast<uint8_t*>(self) + 0x30;
    *reinterpret_cast<void**>(p30) = nullptr;
    *reinterpret_cast<uint32_t*>(p30 + 8) = 0;
    const char* s3 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x30);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(p30, s3 != nullptr ? s3 : empty, 0);

    uint8_t* p40 = reinterpret_cast<uint8_t*>(self) + 0x40;
    *reinterpret_cast<void**>(p40) = nullptr;
    *reinterpret_cast<uint32_t*>(p40 + 8) = 0;
    const char* s4 = *reinterpret_cast<const char**>(reinterpret_cast<uint8_t*>(src) + 0x40);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(p40, s4 != nullptr ? s4 : empty, 0);

    self->iVersion = src->unk50;
    return self;
}
}   // namespace ns_BSPlatform_BSUserContent_ReleaseNote_ctor_MainMenu_ModManager

// @f4 0x140b77350  game/interface/menus/MainMenu_ModManager.cpp:2018
namespace ns_ModManager_ReportMod_CategoryCallback_ctor {
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectAddRef(Value* val, void* pobj);
    };

    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue())
            AcquireManagedValue(src);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union ValueUnion { double NValue; void* pData; const char* pString; } mValue;
    uint64_t DataAux;
};
}}

struct CallbackRefCount
{
    CallbackRefCount() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

namespace ModManager {
class ReportMod_CategoryCallback : public CallbackRefCount
{
public:
    ReportMod_CategoryCallback(const Scaleform::GFx::Value& aReportMod);
    virtual ~ReportMod_CategoryCallback();

    Scaleform::GFx::Value kReportMod;
};

// src: PC_PDB_2019 0x140b77350
ReportMod_CategoryCallback::ReportMod_CategoryCallback(const Scaleform::GFx::Value& aReportMod) : kReportMod(aReportMod)
{
}
}
}   // namespace ns_ModManager_ReportMod_CategoryCallback_ctor

// @f4 0x140b773b0  game/interface/menus/MainMenu_ModManager.cpp:2039
namespace ns_ModManager_ReportMod_ConfirmCallback_ctor {
// ModManager::ReportMod_ConfirmCallback's constructor: the intrusive reference count is zeroed,
// then the derived vtable is installed and the Scaleform value argument is copied, taking a managed
// reference through its object interface when the value is a managed type.
// src: RTTI (??_7ReportMod_ConfirmCallback@ModManager@@6B@)

struct Value;

// Scaleform object interface of a managed value.
struct ObjectInterface {
    void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);   // add a reference to the managed object
};

// Scaleform value: object interface, type tag, payload, auxiliary data.
struct Value {
    Value(const Value& src)
        : objectInterface(0), type(src.type), data(src.data), dataAux(src.dataAux)
    {
        if (src.IsManaged()) {
            objectInterface = src.objectInterface;
            objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, data.pData);
        }
    }

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    ObjectInterface* objectInterface;   // 00
    uint32_t type;                               // 08
    union {
        void* pData;
        double number;
        int32_t int32;
        uint32_t uint32;
        bool boolean;
        const char* string;
    } data;                                      // 10
    uint64_t dataAux;                            // 18
};

// Intrusive reference count.
struct RefCounted {
    RefCounted() : refCount(0) {}

    uint32_t refCount;   // 00
};

// Reference-counted message-box callback base; the count sits after the vtable pointer.
struct MessageBoxCallback : public RefCounted {
    virtual void Run(uint8_t button) = 0;
};

namespace ModManager {

struct ReportMod_ConfirmCallback : public MessageBoxCallback {
    ReportMod_ConfirmCallback(const Value& a_value);
    virtual void Run(uint8_t button);

    Value value;   // 10
};

ReportMod_ConfirmCallback::ReportMod_ConfirmCallback(const Value& aReportMod) : value(aReportMod) {}


}
}   // namespace ns_ModManager_ReportMod_ConfirmCallback_ctor

// @f4 0x140b774f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_dtor

// @f4 0x140b77530  bscore/BSTArray.inl:155
namespace ns_BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_dtor {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ModManager_DownloadImageRequestPtrArray::BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_dtor

// @f4 0x140b77570  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_dtor {
extern void BSPlatform_BSUserContent_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPlatform_BSUserContent_dtor(data);
                data += 0x158;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_dtor

// @f4 0x140b775e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_dtor {
extern void BSPlatform_BSUserContent_ReleaseNote_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPlatform_BSUserContent_ReleaseNote_dtor(data);
                data += 0x58;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_dtor

// @f4 0x140b77650  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_dtor {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPlatform_BNetPlatformArray::BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_dtor

// @f4 0x140b77690  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_dtor {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPlatform_BSUserContent_DLCArray::BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_dtor

// @f4 0x140b777a0  VC/functional:516
struct Callable
{
    virtual void Copy();
    virtual void Move();
    virtual void Invoke();
    virtual void TargetType();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionStorage
{
    void* inlineStorage[3];
    Callable* callable;
};

void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSTArray_MainMenu_ModManager(FunctionStorage* storage)
{
    Callable* callable = storage->callable;
    if (callable)
    {
        callable->DeleteThis(callable != reinterpret_cast<Callable*>(storage->inlineStorage));
        storage->callable = 0;
    }
}

// @f4 0x140b777d0  VC/functional:516
namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSUserContent_MainMenu_ModManager {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSUserContent_MainMenu_ModManager(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BSPlatform_BNetResult_uint64_BSUserContent_MainMenu_ModManager

// @f4 0x140b77820  VC/functional:637
namespace ns_std_function_dtor_BSTArray_BSUserContent {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSTArray_BSUserContent();
};

void ObjectStub::std_function_dtor_BSTArray_BSUserContent()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSTArray_BSUserContent

// @f4 0x140b77870  VC/functional:637
namespace ns_std_function_dtor_BSPlatform_BSUserContent {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSPlatform_BSUserContent();
};

void ObjectStub::std_function_dtor_BSPlatform_BSUserContent()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BSPlatform_BSUserContent

// @f4 0x140b778d0
namespace ns_BSPlatform_BSUserContent_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BSUserContent;
struct Object2;

struct BSUserContent
{
    ~BSUserContent();
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    void* m38; // +0x38
    uint8_t pad40[0x8];
    void* m48; // +0x48
    uint8_t pad50[0x18];
    void* m68; // +0x68
    uint8_t pad70[0x40];
    void* mb0; // +0xb0
    uint8_t padb8[0x10];
    unsigned char mc8; // +0xc8
    uint8_t padc9[0x17];
    void* me0; // +0xe0
    uint8_t pade8[0x8];
    int mf0; // +0xf0
    uint8_t padf4[0x4];
    unsigned char mf8; // +0xf8
    uint8_t padf9[0x17];
    unsigned char m110; // +0x110
    uint8_t pad111[0x17];
    void* m128; // +0x128
    uint8_t pad130[0x8];
    int m138; // +0x138
    uint8_t pad13c[0x4];
    unsigned char m140; // +0x140
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTArray_dtor_CreationClubMenu(void*);
void* BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_dtor(void*);
void* BSPlatform_BSUserContent_ReleaseNote_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

// src: PC_PDB_2019 0x140b778d0
BSUserContent::~BSUserContent()
{
    Object2* sub = (Object2*)&this->m140;
    void* value9 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value7 = sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            void* cur = value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                BSPlatform_BSUserContent_ReleaseNote_dtor(cur);
                cur = (uint8_t*)cur + 0x58;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value9 = value7;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    if (this->m128 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->m128);
        this->m138 = 0;
    }
    BSTArrayBase_dtor(&this->m138);
    BSTArrayHeapAllocator_dtor(&this->m128);
    BSTArray_dtor_CreationClubMenu(&this->m110);
    BSTArray_dtor_CreationClubMenu(&this->mf8);
    if (this->me0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->me0);
        this->mf0 = 0;
    }
    BSTArrayBase_dtor(&this->mf0);
    BSTArrayHeapAllocator_dtor(&this->me0);
    BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_dtor(&this->mc8);
    void* value25 = this->mb0;
    if (this->mb0 != 0)
    {
        void* value23 = this->mb0;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value21 = this->mb0;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value23 = value21;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value23, 0);
        this->mb0 = 0;
        value25 = value23;
    }
    void* value30 = this->m68;
    if (this->m68 != 0)
    {
        void* value28 = this->m68;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value26 = this->m68;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value28 = value26;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value28, 0);
        this->m68 = 0;
        value30 = value28;
    }
    void* value35 = this->m48;
    if (this->m48 != 0)
    {
        void* value33 = this->m48;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value31 = this->m48;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value33 = value31;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value33, 0);
        this->m48 = 0;
        value35 = value33;
    }
    void* value40 = this->m38;
    if (this->m38 != 0)
    {
        void* value38 = this->m38;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value36 = this->m38;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value38 = value36;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value38, 0);
        this->m38 = 0;
        value40 = value38;
    }
    void* value45 = this->m28;
    if (this->m28 != 0)
    {
        void* value43 = this->m28;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value41 = this->m28;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value43 = value41;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value43, 0);
        this->m28 = 0;
        value45 = value43;
    }
    void* value50 = this->m18;
    if (this->m18 != 0)
    {
        void* value48 = this->m18;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value46 = this->m18;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value48 = value46;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value48, 0);
        this->m18 = 0;
        value50 = value48;
    }
    void* value55 = this->m8;
    if (this->m8 != 0)
    {
        void* value53 = this->m8;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value51 = this->m8;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value53 = value51;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value53, 0);
        this->m8 = 0;
        value55 = value53;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_dtor

// @f4 0x140b77b80  game/interface/menus/MainMenu_ModManager.cpp:650
namespace ns_ModManager_CategorySearchRequest_dtor {
void BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_dtor(void* member);
extern char ModManager_CategorySearchRequest_vftable[];
extern char ModManager_AsyncModRequest_vftable[];

// src: reasoned name (a destructor body written out: stores its own vtable ModManager_CategorySearchRequest_vftable, destroys the member at offset 0x28
// with BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_dtor, then restores the base vtable ModManager_AsyncModRequest_vftable).
void ModManager_CategorySearchRequest_dtor(void** object)
{
    object[0] = ModManager_CategorySearchRequest_vftable;
    BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_dtor(reinterpret_cast<char*>(object) + 0x28);
    object[0] = ModManager_AsyncModRequest_vftable;
}
}   // namespace ns_ModManager_CategorySearchRequest_dtor

// @f4 0x140b77bd0
namespace ns_ModManager_DeleteLibraryMod_ConfirmCallback_dtor {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at IMessageBoxCallback_vftable)
extern const void* IMessageBoxCallback_vftable;

struct Value;

// Scaleform-style object interface: releases a managed value's payload.
struct ObjectInterface
{
	void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct Value
{
	ObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct DeleteLibraryMod_ConfirmCallback
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	Value m_value;   // 10

	void ModManager_DeleteLibraryMod_ConfirmCallback_dtor();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void DeleteLibraryMod_ConfirmCallback::ModManager_DeleteLibraryMod_ConfirmCallback_dtor()
{
	m_value.Clear();
	m_vtable = &IMessageBoxCallback_vftable;
}
}   // namespace ns_ModManager_DeleteLibraryMod_ConfirmCallback_dtor

// @f4 0x140b77c20
namespace ns_ModManager_DeleteMod_ConfirmCallback_dtor {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at IMessageBoxCallback_vftable)
extern const void* IMessageBoxCallback_vftable;

struct Value;

// Scaleform-style object interface: releases a managed value's payload.
struct ObjectInterface
{
	void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct Value
{
	ObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct DeleteMod_ConfirmCallback
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	Value m_value;   // 10

	void ModManager_DeleteMod_ConfirmCallback_dtor();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void DeleteMod_ConfirmCallback::ModManager_DeleteMod_ConfirmCallback_dtor()
{
	m_value.Clear();
	m_vtable = &IMessageBoxCallback_vftable;
}
}   // namespace ns_ModManager_DeleteMod_ConfirmCallback_dtor

// @f4 0x140b77c70  game/interface/menus/MainMenu_ModManager.cpp:690
namespace ns_ModManager_DownloadImageRequest_dtor {
extern uint8_t ModManager_AsyncModRequest_vftable[];
extern uint8_t ModManager_DownloadImageRequest_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void ModManager_DownloadImageRequest_dtor(uint64_t *self)

{
  int64_t value1;

  *self = (uint64_t)ModManager_DownloadImageRequest_vftable;
  value1 = self[4];
  if (value1 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    self[4] = 0;
    *self = (uint64_t)ModManager_AsyncModRequest_vftable;
    return;
  }
  *self = (uint64_t)ModManager_AsyncModRequest_vftable;
  return;
}
}   // namespace ns_ModManager_DownloadImageRequest_dtor

// @f4 0x140b77cf0  game/interface/menus/MainMenu_ModManager.cpp:640
namespace ns_ModManager_DownloadModRequest_dtor {
extern uint8_t ModManager_AsyncModRequest_vftable[];
extern uint8_t ModManager_DownloadModRequest_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void ModManager_DownloadModRequest_dtor(uint64_t *self)

{
  int64_t value1;

  *self = (uint64_t)ModManager_DownloadModRequest_vftable;
  value1 = self[4];
  if (value1 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    self[4] = 0;
    *self = (uint64_t)ModManager_AsyncModRequest_vftable;
    return;
  }
  *self = (uint64_t)ModManager_AsyncModRequest_vftable;
  return;
}
}   // namespace ns_ModManager_DownloadModRequest_dtor

// @f4 0x140b77d80  game/interface/menus/MainMenu_ModManager.cpp:669
namespace ns_ModManager_GetDependencyRequest_dtor {
uint64_t BSPlatform_BSUserContent_dtor(uint64_t);

extern unsigned char ModManager_GetDependencyRequest_vftable[];
extern unsigned char ModManager_GetDetailsRequest_vftable[];
extern unsigned char ModManager_AsyncModRequest_vftable[];

uint64_t ModManager_GetDependencyRequest_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0x180) - 0x180) = reinterpret_cast<uintptr_t>(ModManager_GetDependencyRequest_vftable);
    BSPlatform_BSUserContent_dtor((self + 0x180));
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ModManager_GetDetailsRequest_vftable);
    BSPlatform_BSUserContent_dtor(self + 0x20);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ModManager_AsyncModRequest_vftable);
    return reinterpret_cast<uintptr_t>(ModManager_AsyncModRequest_vftable);
}
}   // namespace ns_ModManager_GetDependencyRequest_dtor

// @f4 0x140b77dd0  game/interface/menus/MainMenu_ModManager.cpp:660
namespace ns_ModManager_GetDetailsRequest_dtor {
void BSPlatform_BSUserContent_dtor(void* member);
extern char ModManager_GetDetailsRequest_vftable[];
extern char ModManager_AsyncModRequest_vftable[];

// src: reasoned name (a destructor body written out: stores its own vtable ModManager_GetDetailsRequest_vftable, destroys the member at offset 0x20
// with BSPlatform_BSUserContent_dtor, then restores the base vtable ModManager_AsyncModRequest_vftable).
void ModManager_GetDetailsRequest_dtor(void** object)
{
    object[0] = ModManager_GetDetailsRequest_vftable;
    BSPlatform_BSUserContent_dtor(reinterpret_cast<char*>(object) + 0x20);
    object[0] = ModManager_AsyncModRequest_vftable;
}
}   // namespace ns_ModManager_GetDetailsRequest_dtor

// @f4 0x140b77e20
namespace ns_BSPlatform_BSUserContent_ReleaseNote_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSPlatform_BSUserContent_ReleaseNote_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x40));
    if (value1 != 0) {
        int value2 = MemoryManager_Instance_uiinitFence;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        *reinterpret_cast<char**>((self + 0x40)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>((self + 0x30));
    if (value5 != 0) {
        int value6 = MemoryManager_Instance_uiinitFence;
        if (value6 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value5, false);
        *reinterpret_cast<char**>((self + 0x30)) = 0;
    }
    char* value9 = *reinterpret_cast<char**>((self + 0x20));
    if (value9 != 0) {
        int value10 = MemoryManager_Instance_uiinitFence;
        if (value10 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value9, false);
        *reinterpret_cast<char**>((self + 0x20)) = 0;
    }
    char* value13 = *reinterpret_cast<char**>((self + 0x10));
    if (value13 != 0) {
        int value14 = MemoryManager_Instance_uiinitFence;
        if (value14 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value13, false);
        *reinterpret_cast<char**>((self + 0x10)) = 0;
    }
    char* value17 = *reinterpret_cast<char**>(self);
    if (value17 != 0) {
        int value18 = MemoryManager_Instance_uiinitFence;
        if (value18 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value17, false);
        *reinterpret_cast<char**>(self) = 0;
    }
}
}   // namespace ns_BSPlatform_BSUserContent_ReleaseNote_dtor

// @f4 0x140b77f70
namespace ns_ModManager_ReportMod_CategoryCallback_dtor {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at IMessageBoxCallback_vftable)
extern const void* IMessageBoxCallback_vftable;

struct Value;

// Scaleform-style object interface: releases a managed value's payload.
struct ObjectInterface
{
	void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct Value
{
	ObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct ReportMod_CategoryCallback
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	Value m_value;   // 10

	void ModManager_ReportMod_CategoryCallback_dtor();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void ReportMod_CategoryCallback::ModManager_ReportMod_CategoryCallback_dtor()
{
	m_value.Clear();
	m_vtable = &IMessageBoxCallback_vftable;
}
}   // namespace ns_ModManager_ReportMod_CategoryCallback_dtor

// @f4 0x140b77fc0
namespace ns_ModManager_ReportMod_ConfirmCallback_dtor {
// IMessageBoxCallback's vtable. src: RTTI (??_7IMessageBoxCallback@@6B@ at IMessageBoxCallback_vftable)
extern const void* IMessageBoxCallback_vftable;

struct Value;

// Scaleform-style object interface: releases a managed value's payload.
struct ObjectInterface
{
	void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* a_value, void* a_data);
};

// Scaleform-style value: object interface, type tag (bit 6 = managed), payload.
struct Value
{
	ObjectInterface* m_objectInterface;  // 00
	unsigned int               m_type;             // 08
	unsigned int               m_pad0C;            // 0C
	void*                      m_data;             // 10

	bool IsManaged() const { return (m_type >> 6) & 1; }

	void Clear()
	{
		if (IsManaged())
		{
			m_objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, m_data);
			m_objectInterface = 0;
		}
		m_type = 0;
	}
};

// A message box callback holding one value at +0x10.
struct ReportMod_ConfirmCallback
{
	const void*     m_vtable;  // 00
	void*           m_unk08;   // 08
	Value m_value;   // 10

	void ModManager_ReportMod_ConfirmCallback_dtor();
};

// Destructor body: release the value if it is managed, clear its type, then the base class's vtable.
void ReportMod_ConfirmCallback::ModManager_ReportMod_ConfirmCallback_dtor()
{
	m_value.Clear();
	m_vtable = &IMessageBoxCallback_vftable;
}
}   // namespace ns_ModManager_ReportMod_ConfirmCallback_dtor

// @f4 0x140b78070  game/interface/menus/MainMenu_ModManager.cpp:717
namespace ns_ModManager_StringStringRequest_dtor {
extern uint8_t ModManager_AsyncModRequest_vftable[];
extern uint8_t ModManager_StringStringRequest_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void ModManager_StringStringRequest_dtor(uint64_t *self)

{
  int64_t value1;

  *self = (uint64_t)ModManager_StringStringRequest_vftable;
  value1 = self[6];
  if (value1 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    self[6] = 0;
  }
  value1 = self[4];
  if (value1 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    self[4] = 0;
  }
  *self = (uint64_t)ModManager_AsyncModRequest_vftable;
  return;
}
}   // namespace ns_ModManager_StringStringRequest_dtor

// @f4 0x140b78320  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_ModManager_AsyncModRequest_operator_call {
int BSContainer_ArrayElementDeleter_ModManager_AsyncModRequest_operator_call(void* owner, Interface* apThing)
{
    if (apThing != NULL)
    {
        apThing->unknown000(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_ModManager_AsyncModRequest_operator_call

// @f4 0x140b78360  bscore/bstarrayalg.h:184
namespace ns_ArrayEqualFunctor_operator_call_BSStringT {
extern const char str_empty[];
template<class T,int Limit>class DynamicMemoryManagementPol {};
template<class T,int Limit,template<class,int>class Policy>class BSStringT:public Policy<T,Limit> {
public:
 T* pString;unsigned short sLen,sMaxLen;
 const T* c_str()const{return pString?pString:str_empty;}
  static int CompareValues(const T* safe,const T* text,const T* current) {
  int result=0;if(text)result=_stricmp(safe,text);else result=current!=0;return result;
 }
 int Compare(const T* text)const {return CompareValues(c_str(),text,pString);}
 bool operator==(const BSStringT& other)const {return Compare(other.c_str())==0;}
};
template<class A,class B>struct ArrayEqualFunctor {bool operator()(const A&,const B&)const;};
// src: PC_PDB_2019 0x140b78360
template<>
bool ArrayEqualFunctor<BSStringT<char,-1,DynamicMemoryManagementPol>,BSStringT<char,-1,DynamicMemoryManagementPol> >::operator()(const BSStringT<char,-1,DynamicMemoryManagementPol>& arOne,const BSStringT<char,-1,DynamicMemoryManagementPol>& arTwo)const {
 return arOne==arTwo;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_BSStringT

// @f4 0x140b783c0  game/interface/menus/MainMenu_ModManager.cpp:4245
namespace ns_ModManager_CloseModManager_ConfirmCallback_operator_call {
struct MovieObjectInterface;

struct MovieValue {
    MovieObjectInterface* interface;
    uint32_t type;
    void* object;
};

extern MovieValue ModManager_ManagerObj;

bool Scaleform_GFx_Value_ObjectInterface_Invoke(MovieObjectInterface* interface, void* object, MovieValue* result,
    const char* name, const MovieValue* args, size_t count, bool displayObject);

struct CloseModManagerConfirmCallback {
    void ModManager_CloseModManager_ConfirmCallback_operator_call(uint8_t choice);
};

void CloseModManagerConfirmCallback::ModManager_CloseModManager_ConfirmCallback_operator_call(uint8_t acButtonPressed)
{
    if (acButtonPressed == 1)
    {
        const bool displayObject = (ModManager_ManagerObj.type & 0x8f) == 10;
        Scaleform_GFx_Value_ObjectInterface_Invoke(ModManager_ManagerObj.interface, ModManager_ManagerObj.object, 0,
            "onConfirmCloseManager", 0, 0, displayObject);
    }
}
}   // namespace ns_ModManager_CloseModManager_ConfirmCallback_operator_call

// @f4 0x140b78410  game/interface/menus/MainMenu_ModManager.cpp:3973
void ModManager_DoDeleteAllMods(void* a_object);

// Runs ModManager_DoDeleteAllMods on the object only when the event code is 1.
void ModManager_DeleteAllMods_ConfirmCallback_operator_call(void* a_object, char a_code)
{
	if (a_code == 1)
		ModManager_DoDeleteAllMods(a_object);
}

// @f4 0x140b78420  game/interface/menus/MainMenu_ModManager.cpp:3775
namespace ns_ModManager_DeleteLibraryMod_ConfirmCallback_operator_call {
extern "C" {
    extern void ModManager_DoDeleteModFromLibrary(void* rcx);
}

extern "C" void ModManager_DeleteLibraryMod_ConfirmCallback_operator_call(void* rcx, uint8_t acButtonPressed)
{
    if (acButtonPressed == 1)
    {
        void* next_rcx = (reinterpret_cast<uint8_t*>(rcx) + 0x10);
        ModManager_DoDeleteModFromLibrary(next_rcx);
    }
}
}   // namespace ns_ModManager_DeleteLibraryMod_ConfirmCallback_operator_call

// @f4 0x140b78430  game/interface/menus/MainMenu_ModManager.cpp:3754
extern "C" {
    extern void ModManager_DoDeleteMod(void* rcx);
}

extern "C" void ModManager_DeleteMod_ConfirmCallback_operator_call(void* rcx, uint8_t dl)
{
    if (dl == 1)
    {
        void* next_rcx = (reinterpret_cast<uint8_t*>(rcx) + 0x10);
        ModManager_DoDeleteMod(next_rcx);
    }
}

// @f4 0x140b78440  game/interface/menus/MainMenu_ModManager.cpp:1069
namespace ns_ModManager_ModsChanged_ConfirmResetCallback_operator_call {
struct ModManager_ModsChanged_ConfirmResetCallback_operator_call_Settings
{
    uint8_t unk00[0x25];
    bool    a; // 0x25
    bool    b; // 0x26
};

extern ModManager_ModsChanged_ConfirmResetCallback_operator_call_Settings* appMain;
void LooksMenuUtils_ResetLooksMenuUtilsOnModGameReset();

// Reasoned: unless skipped, refreshes and turns both settings on.
struct ModManager_ModsChanged_ConfirmResetCallback_operator_call_Object
{
    void ModManager_ModsChanged_ConfirmResetCallback_operator_call(bool skip);
};

void ModManager_ModsChanged_ConfirmResetCallback_operator_call_Object::ModManager_ModsChanged_ConfirmResetCallback_operator_call(bool acButtonPressed)
{
    if (!acButtonPressed)
    {
        LooksMenuUtils_ResetLooksMenuUtilsOnModGameReset();
        ModManager_ModsChanged_ConfirmResetCallback_operator_call_Settings* settings = appMain;
        settings->a = true;
        settings->b = true;
    }
}
}   // namespace ns_ModManager_ModsChanged_ConfirmResetCallback_operator_call

// @f4 0x140b78460  game/interface/menus/MainMenu_ModManager.cpp:2023
uint64_t ModManager_DoReportMod(uint64_t, uint32_t);

void ModManager_ReportMod_CategoryCallback_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint8_t>(arg2) != 7)) {
        ModManager_DoReportMod((arg1 + 16), 0);
        return;
    }
    if (!(static_cast<uint8_t>(arg2) == 8)) {
        ModManager_DoReportMod((arg1 + 16), (static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(arg2)))) + 1));
        return;
    }
    return;
}

// @f4 0x140b78760
namespace ns_ModManager_DownloadedTextureData_vector_deleting_dtor {
// DestroyAndFreeBlock: destroys one object or a counted run of objects, then releases the
// storage through the global manager.  // src: reasoned name
void BSScaleformExternalTexture_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

void* DestroyAndFreeBlock(void* ptr, uint32_t flags)
{
    char* objects = static_cast<char*>(ptr);
    if (flags & 2) {
        int count = *reinterpret_cast<int*>(objects - 8);
        char* end = objects + static_cast<int64_t>(count) * 40;
        char* base = objects - 8;
        while (--count >= 0) {
            end -= 40;
            BSScaleformExternalTexture_dtor(end);
        }
        if (flags & 1) {
            if (MemoryManager_Instance_uiinitFence.owningThread != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, base, false);
        }
        return base;
    }
    BSScaleformExternalTexture_dtor(objects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence.owningThread != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, objects, false);
    }
    return objects;
}
}   // namespace ns_ModManager_DownloadedTextureData_vector_deleting_dtor

// @f4 0x140b78840
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_MainMenu_ModManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_MainMenu_ModManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSTArray_MainMenu_ModManager

// @f4 0x140b78890
namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSUserContent_MainMenu_ModManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_8[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSUserContent_MainMenu_ModManager(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BSPlatform_BNetResult_uint64_BSUserContent_MainMenu_ModManager

// @f4 0x140b788e0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSTArray_BSUserContent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_fun_BSTArray_BSUserContent(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSTArray_BSUserContent

// @f4 0x140b78930
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSPlatform_BSUserContent {
// vtable installed while destruction is in progress.
extern const unsigned char std_Func_base_vftable_BSPlatform_BNetResult_uint64_8[];
// MemoryManager singleton state: allocation buffer and init fence.
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* aBuffer, unsigned* aInitFence);
void MemoryManager_Deallocate(unsigned char* aBuffer, void* aObject, bool aFree);

// A callable wrapper holding a function object; offset 0 is its vtable pointer.
struct CallableImpl {
    const unsigned char* vtable;
};

// std::_Func_impl<...>::`scalar deleting destructor'  // src: PDB 1.10.155
CallableImpl* std_Func_impl_scalar_deleting_dtor_Callable_fun_BSPlatform_BSUserContent(CallableImpl* self, char flags) {
    self->vtable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_8;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSPlatform_BSUserContent

// @f4 0x140b78980
namespace ns_ModManager_AsyncModRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@ModManager@@)
namespace ModManager {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (slot 0 of ModManager::AsyncModRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::AsyncModRequest* object, unsigned int flags)
{
    object->ModManager::AsyncModRequest::~AsyncModRequest();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ModManager_AsyncModRequest_scalar_deleting_dtor

// @f4 0x140b789d0
namespace ns_BSPlatform_BSUserContent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSPlatform_BSUserContent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSPlatform_BSUserContent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPlatform_BSUserContent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSUserContent_scalar_deleting_dtor

// @f4 0x140b78a30
namespace ns_ModManager_CategorySearchRequest_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x8];
};

struct CategorySearchRequest
{
	void** pVtable;
	char pad08[0x20];
	Member28 _ReturnedContentList;
};
extern void* ModManager_CategorySearchRequest_vftable[];
void BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_dtor(void* apThis);
extern void* ModManager_AsyncModRequest_vftable[];

CategorySearchRequest* ModManager_CategorySearchRequest_scalar_deleting_dtor(CategorySearchRequest* apThis, unsigned int auiFlags)
{
	apThis->pVtable = ModManager_CategorySearchRequest_vftable;
	BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_dtor(&apThis->_ReturnedContentList);
	apThis->pVtable = ModManager_AsyncModRequest_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ModManager_CategorySearchRequest_scalar_deleting_dtor

// @f4 0x140b78aa0
namespace ns_ModManager_CloseModManager_ConfirmCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUCloseModManager_ConfirmCallback@ModManager@@)
namespace ModManager {
    struct CloseModManager_ConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~CloseModManager_ConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::CloseModManager_ConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::CloseModManager_ConfirmCallback* object, unsigned int flags)
{
    object->ModManager::CloseModManager_ConfirmCallback::~CloseModManager_ConfirmCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ModManager_CloseModManager_ConfirmCallback_scalar_deleting_dtor

// @f4 0x140b78af0
namespace ns_ModManager_DeleteAllMods_ConfirmCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUDeleteAllMods_ConfirmCallback@ModManager@@)
namespace ModManager {
    struct DeleteAllMods_ConfirmCallback : public IMessageBoxCallback {
    public:
        virtual ~DeleteAllMods_ConfirmCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::DeleteAllMods_ConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::DeleteAllMods_ConfirmCallback* object, unsigned int flags)
{
    object->ModManager::DeleteAllMods_ConfirmCallback::~DeleteAllMods_ConfirmCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ModManager_DeleteAllMods_ConfirmCallback_scalar_deleting_dtor

// @f4 0x140b78b40
namespace ns_ModManager_DeleteLibraryMod_ConfirmCallback_scalar_deleting_dtor {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const void* const IMessageBoxCallback_vftable[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct DeleteLibraryMod_ConfirmCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value deleteMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78b40 (DeleteLibraryMod_ConfirmCallback scalar deleting destructor)
void* ModManager::DeleteLibraryMod_ConfirmCallback::Destroy(unsigned int flags)
{
    deleteMod.Reset();
    callbackVtable = IMessageBoxCallback_vftable;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_ModManager_DeleteLibraryMod_ConfirmCallback_scalar_deleting_dtor

// @f4 0x140b78bd0
namespace ns_ModManager_DeleteMod_ConfirmCallback_scalar_deleting_dtor {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const void* const IMessageBoxCallback_vftable[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct DeleteMod_ConfirmCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value deleteMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78bd0 (DeleteMod_ConfirmCallback scalar deleting destructor)
void* ModManager::DeleteMod_ConfirmCallback::Destroy(unsigned int flags)
{
    deleteMod.Reset();
    callbackVtable = IMessageBoxCallback_vftable;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_ModManager_DeleteMod_ConfirmCallback_scalar_deleting_dtor

// @f4 0x140b78c60
namespace ns_ModManager_DownloadImageRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ModManager {
    struct DownloadImageRequest;
}

void ModManager_DownloadImageRequest_dtor(ModManager::DownloadImageRequest* object);  // ModManager::DownloadImageRequest's destructor

// src: RTTI (slot 0 of ModManager::DownloadImageRequest's vtable, .?AUDownloadImageRequest@ModManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::DownloadImageRequest* object, unsigned int flags)
{
    ModManager_DownloadImageRequest_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ModManager_DownloadImageRequest_scalar_deleting_dtor

// @f4 0x140b78cc0
namespace ns_ModManager_DownloadModRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ModManager {
    struct DownloadModRequest;
}

void ModManager_DownloadModRequest_dtor(ModManager::DownloadModRequest* object);  // ModManager::DownloadModRequest's destructor

// src: RTTI (slot 0 of ModManager::DownloadModRequest's vtable, .?AUDownloadModRequest@ModManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::DownloadModRequest* object, unsigned int flags)
{
    ModManager_DownloadModRequest_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ModManager_DownloadModRequest_scalar_deleting_dtor

// @f4 0x140b78d20
namespace ns_ModManager_GetDependencyRequest_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x160];
};

struct BSUserContent
{
	char data[0x8];
};

struct GetDependencyRequest
{
	void** pVtable;
	char pad08[0x18];
	Member20 _ContentUGC;
	BSUserContent _DependentMod;
};
extern void* ModManager_GetDependencyRequest_vftable[];
void BSPlatform_BSUserContent_dtor(void* apThis);
extern void* ModManager_GetDetailsRequest_vftable[];
extern void* ModManager_AsyncModRequest_vftable[];

GetDependencyRequest* ModManager_GetDependencyRequest_scalar_deleting_dtor(GetDependencyRequest* apThis, unsigned int auiFlags)
{
	apThis->pVtable = ModManager_GetDependencyRequest_vftable;
	BSPlatform_BSUserContent_dtor(&apThis->_DependentMod);
	apThis->pVtable = ModManager_GetDetailsRequest_vftable;
	BSPlatform_BSUserContent_dtor(&apThis->_ContentUGC);
	apThis->pVtable = ModManager_AsyncModRequest_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ModManager_GetDependencyRequest_scalar_deleting_dtor

// @f4 0x140b78db0
namespace ns_ModManager_GetDetailsRequest_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct BSUserContent
{
	char data[0x8];
};

struct GetDetailsRequest
{
	void** pVtable;
	char pad08[0x18];
	BSUserContent _ContentUGC;
};
extern void* ModManager_GetDetailsRequest_vftable[];
void BSPlatform_BSUserContent_dtor(void* apThis);
extern void* ModManager_AsyncModRequest_vftable[];

GetDetailsRequest* ModManager_GetDetailsRequest_scalar_deleting_dtor(GetDetailsRequest* apThis, unsigned int auiFlags)
{
	apThis->pVtable = ModManager_GetDetailsRequest_vftable;
	BSPlatform_BSUserContent_dtor(&apThis->_ContentUGC);
	apThis->pVtable = ModManager_AsyncModRequest_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ModManager_GetDetailsRequest_scalar_deleting_dtor

// @f4 0x140b78e20
namespace ns_ModManager_GetIntRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@ModManager@@)
namespace ModManager {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (.?AUGetIntRequest@ModManager@@)
namespace ModManager {
    struct GetIntRequest : public ModManager::AsyncModRequest {
    public:
        virtual ~GetIntRequest() {}
    };
}

// src: RTTI (slot 0 of ModManager::GetIntRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::GetIntRequest* object, unsigned int flags)
{
    object->ModManager::GetIntRequest::~GetIntRequest();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ModManager_GetIntRequest_scalar_deleting_dtor

// @f4 0x140b78e70
namespace ns_ModManager_ModsChanged_ConfirmResetCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUModsChanged_ConfirmResetCallback@ModManager@@)
namespace ModManager {
    struct ModsChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        virtual ~ModsChanged_ConfirmResetCallback() {}
    };
}

// src: RTTI (slot 0 of ModManager::ModsChanged_ConfirmResetCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::ModsChanged_ConfirmResetCallback* object, unsigned int flags)
{
    object->ModManager::ModsChanged_ConfirmResetCallback::~ModsChanged_ConfirmResetCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ModManager_ModsChanged_ConfirmResetCallback_scalar_deleting_dtor

// @f4 0x140b78ec0
namespace ns_BSPlatform_BSUserContent_ReleaseNote_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSPlatform_BSUserContent_ReleaseNote_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSPlatform_BSUserContent_ReleaseNote_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPlatform_BSUserContent_ReleaseNote_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPlatform_BSUserContent_ReleaseNote_scalar_deleting_dtor

// @f4 0x140b78f20
namespace ns_ModManager_ReportMod_CategoryCallback_scalar_deleting_dtor {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const void* const IMessageBoxCallback_vftable[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct ReportMod_CategoryCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value reportMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78f20 (ReportMod_CategoryCallback scalar deleting destructor)
void* ModManager::ReportMod_CategoryCallback::Destroy(unsigned int flags)
{
    reportMod.Reset();
    callbackVtable = IMessageBoxCallback_vftable;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_ModManager_ReportMod_CategoryCallback_scalar_deleting_dtor

// @f4 0x140b78fb0
namespace ns_ModManager_ReportMod_ConfirmCallback_scalar_deleting_dtor {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const void* const IMessageBoxCallback_vftable[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct IMessageBoxCallback
{
    const void* const* callbackVtable;
    uint64_t callbackState;
};

namespace ModManager
{
struct ReportMod_ConfirmCallback : IMessageBoxCallback
{
    Scaleform::GFx::Value reportMod;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b78fb0 (ReportMod_ConfirmCallback scalar deleting destructor)
void* ModManager::ReportMod_ConfirmCallback::Destroy(unsigned int flags)
{
    reportMod.Reset();
    callbackVtable = IMessageBoxCallback_vftable;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_ModManager_ReportMod_ConfirmCallback_scalar_deleting_dtor

// @f4 0x140b79040
namespace ns_ModManager_SavedGFxValueRequest_scalar_deleting_dtor {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const void* const ModManager_SavedGFxValueRequest_vftable[];
extern const void* const ModManager_AsyncModRequest_vftable[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

namespace ModManager
{
struct AsyncModRequest
{
    const void* const* requestVtable;
    unsigned char requestState[24];
};

struct SavedGFxValueRequest : AsyncModRequest
{
    Scaleform::GFx::Value _Value;

    void* Destroy(unsigned int flags);
};
}

// src: PC_PDB_2019 0x140b79040 (SavedGFxValueRequest scalar deleting destructor)
void* ModManager::SavedGFxValueRequest::Destroy(unsigned int flags)
{
    requestVtable = ModManager_SavedGFxValueRequest_vftable;
    _Value.Reset();
    requestVtable = ModManager_AsyncModRequest_vftable;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_ModManager_SavedGFxValueRequest_scalar_deleting_dtor

// @f4 0x140b790e0
namespace ns_ModManager_StringStringRequest_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ModManager {
    struct StringStringRequest;
}

void ModManager_StringStringRequest_dtor(ModManager::StringStringRequest* object);  // ModManager::StringStringRequest's destructor

// src: RTTI (slot 0 of ModManager::StringStringRequest's vtable, .?AUStringStringRequest@ModManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ModManager::StringStringRequest* object, unsigned int flags)
{
    ModManager_StringStringRequest_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ModManager_StringStringRequest_scalar_deleting_dtor

// @f4 0x140b79140  bscore/BSTArray.inl:584
namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_Add

// @f4 0x140b791a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_Add

// @f4 0x140b79200  bscore/BSTArray.inl:584
extern void BSTArray_ConstructItems_BSPlatform_BSUserContent(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize158(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x158);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_BSPlatform_BSUserContent(fields, index, 1, value);
    }
    return index;
}

// @f4 0x140b79270  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_Add {
extern void BSTArray_ConstructItems_ReleaseNote(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize58(uint8_t* fields, const void* aValue) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x58);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_ReleaseNote(fields, index, 1, aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_Add

// @f4 0x140b792e0  bscore/BSTArray.inl:584
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32ArrayFirst
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_Add(UInt32ArrayFirst* array, const uint32_t* value)
{
    return array->PushBack(*value);
}

// @f4 0x140b79340  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_Add {
// A growable array of 32-bit values: the heap block plus the element count.
struct UInt32ArraySecond
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    inline uint32_t PushBack(const uint32_t& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
        return index;
    }
};

// Appends one value to the array, growing it through the heap allocator when it is full.
uint32_t BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_Add(UInt32ArraySecond* array, const uint32_t* aValue)
{
    return array->PushBack(*aValue);
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_Add

// @f4 0x140b793a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ModManager_AsyncModRequest {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ModManager_AsyncModRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ModManager_AsyncModRequest*));
}
}   // namespace ns_BSTArray_AddUninitialized_ModManager_AsyncModRequest

// @f4 0x140b793e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ModManager_DownloadImageRequest {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ModManager_DownloadImageRequestPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ModManager_DownloadImageRequest*));
}
}   // namespace ns_BSTArray_AddUninitialized_ModManager_DownloadImageRequest

// @f4 0x140b79420  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator {
struct BSStringTChar1DynamicMemoryManagementPol;  // BSStringT<char,-1,DynamicMemoryManagementPol>
class ScrapHeap;

// BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>, BSScrapArrayAllocator>
struct BSStringTChar1DynamicMemoryManagementPolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSStringTChar1DynamicMemoryManagementPolArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSStringT<char,-1,DynamicMemoryManagementPol>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator

// @f4 0x140b79460  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_AddUninitialized {
struct BSPlatform_BSUserContent;  // BSPlatform::BSUserContent

// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSUserContentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 344  /* sizeof(BSPlatform::BSUserContent) */);
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140b794a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ReleaseNote {
struct BSPlatform_BSUserContent_ReleaseNote;  // BSPlatform::BSUserContent::ReleaseNote

// BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_ReleaseNoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSUserContent_ReleaseNoteArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(BSPlatform::BSUserContent::ReleaseNote) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ReleaseNote

// @f4 0x140b794e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_AddUninitialized {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BNetPlatformArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPlatform::BNetPlatform) */);
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140b79520  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DLC {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPlatform_BSUserContent_DLCArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPlatform::BSUserContent::DLC) */);
}
}   // namespace ns_BSTArray_AddUninitialized_DLC

// @f4 0x140b79560  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_Clear {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ModManager_AsyncModRequestPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_Clear

// @f4 0x140b79590  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_Clear {
struct ModManager_DownloadImageRequest;  // ModManager::DownloadImageRequest

// BSTArray<ModManager::DownloadImageRequest*, BSTArrayHeapAllocator>
struct ModManager_DownloadImageRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ModManager_DownloadImageRequestPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ModManager_DownloadImageRequest_BSTArrayHeapAllocator_Clear

// @f4 0x140b795c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_Clear {
// BSPlatform::BSUserContent (344 bytes)
struct BSPlatform_BSUserContent {
    // BSPlatform::BSUserContent::~BSUserContent  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSUserContent_dtor();

    uint8_t bytes[344];
};

// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void BSPlatform_BSUserContentArray::Clear(bool abFreeMemory)
{
    if (data) {
        BSPlatform_BSUserContent* items = static_cast<BSPlatform_BSUserContent*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].BSPlatform_BSUserContent_dtor();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_Clear

// @f4 0x140b79630  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSPlatform {
extern "C" void BSPlatform_BSUserContent_ReleaseNote_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_BSPlatform(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPlatform_BSUserContent_ReleaseNote_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSPlatform

// @f4 0x140b796a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_Clear {
struct BSPlatform_BNetPlatform;  // BSPlatform::BNetPlatform

// BSTArray<BSPlatform::BNetPlatform, BSTArrayHeapAllocator>
struct BSPlatform_BNetPlatformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPlatform_BNetPlatformArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_Clear

// @f4 0x140b796d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_Clear {
struct BSPlatform_BSUserContent_DLC;  // BSPlatform::BSUserContent::DLC

// BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_DLCArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPlatform_BSUserContent_DLCArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_Clear

// @f4 0x140b79710  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSPlatform_BSUserContent {
// BSPlatform::BSUserContent (344 bytes)
struct BSPlatform_BSUserContent {
    // BSPlatform::BSUserContent::BSUserContent  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSUserContent_ctor();

    uint8_t bytes[344];
};

// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPlatform_BSUserContentArray::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPlatform_BSUserContent* item = &static_cast<BSPlatform_BSUserContent*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        if (item) {
            item->BSPlatform_BSUserContent_ctor();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSPlatform_BSUserContent

// @f4 0x140b79760  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_DestructItems

// @f4 0x140b79770  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ModManager {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ModManager()
{
}
}   // namespace ns_BSTArray_DestructItems_ModManager

// @f4 0x140b79780  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_DestructItems {
void BSPlatform_BSUserContent_dtor(void* element);

struct Element
{
    uint8_t unk00[0x158];
};

struct ElementOwner
{
    Element* elements;
};

void BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_DestructItems(ElementOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* element = &owner->elements[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSPlatform_BSUserContent_dtor(element);
        ++element;
    }
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_DestructItems

// @f4 0x140b797c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSPlatform {
// BSPlatform::BSUserContent::ReleaseNote (88 bytes)
struct BSPlatform_BSUserContent_ReleaseNote {
    // BSPlatform::BSUserContent::ReleaseNote::~ReleaseNote  // src: modding community (Buffout 4 PDB)
    void BSPlatform_BSUserContent_ReleaseNote_dtor();

    uint8_t bytes[88];
};

// BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>
struct BSPlatform_BSUserContent_ReleaseNoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPlatform_BSUserContent_ReleaseNoteArray::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPlatform_BSUserContent_ReleaseNote* item = &static_cast<BSPlatform_BSUserContent_ReleaseNote*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSPlatform_BSUserContent_ReleaseNote_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSPlatform

// @f4 0x140b79950  game/interface/menus/MainMenu_ModManager.cpp:451
namespace ns_ModManager_DownloadedTextureData_GetBestDataToUse {
class ModManager {
public:
    class DownloadedTextureData {
    public:
        enum USAGE : uint32_t {
            USAGE_0,
            USAGE_1,
            USAGE_2,
            USAGE_3,
        };

        static DownloadedTextureData* GetBestDataToUse(DownloadedTextureData* apData1, DownloadedTextureData* apData2);

        void* _SFTexture[3];   // +0x00
        USAGE _Usage;          // +0x18
        uint32_t _UserCount;   // +0x1C
        uint32_t _CurrAge;     // +0x20
    };
};

// Picks which of two downloaded textures to keep using: by usage first, then the one with fewer users, then the
// younger one.
ModManager::DownloadedTextureData* ModManager::DownloadedTextureData::GetBestDataToUse(DownloadedTextureData* apData1,
                                                                                         DownloadedTextureData* apData2)
// src: PC_PDB_2019 0x140b79950
{
    DownloadedTextureData* result = 0;
    if (apData1) {
        if (apData2) {
            if (apData1->_Usage <= USAGE_1 && apData2->_Usage < USAGE_2) {
                return 0;
            }
            if (apData2->_Usage == USAGE_0 && apData1->_Usage != USAGE_0) {
                result = apData1;
            } else if (apData1->_Usage == USAGE_0 && apData2->_Usage != USAGE_0) {
                result = apData2;
            }
            if (apData2->_Usage == USAGE_1 && apData1->_Usage != USAGE_1) {
                return apData1;
            }
            if (apData1->_Usage == USAGE_1 && apData2->_Usage != USAGE_1) {
                return apData2;
            }
            if (apData1->_Usage == USAGE_3 && apData2->_Usage == USAGE_2) {
                return apData1;
            }
            if (apData1->_Usage == USAGE_2 && apData2->_Usage == USAGE_3) {
                return apData2;
            }
            if (!result) {
                if (apData1->_UserCount < apData2->_UserCount) {
                    return apData1;
                }
                if (apData2->_UserCount < apData1->_UserCount) {
                    return apData2;
                }
                if (apData1->_CurrAge < apData2->_CurrAge) {
                    return apData1;
                }
                result = apData2->_CurrAge < apData1->_CurrAge ? apData2 : apData1;
            }
        } else {
            result = apData1;
        }
    } else if (apData2) {
        return apData2;
    }
    return result;
}
}   // namespace ns_ModManager_DownloadedTextureData_GetBestDataToUse

// @f4 0x140b79a00  bscore/BSTArray.inl:865
int64_t BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x140b79a10  game/interface/menus/MainMenu_ModManager.cpp:432
namespace ns_ModManager_DownloadedTextureData_GetUsage {
// The 32-bit value the object keeps at +0x18.
struct DownloadedTextureData {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t _SFTexture_uiRenderTarget;  // +0x08
    int32_t unk0c;  // +0x0c
    int32_t unk10;  // +0x10
    int32_t unk14;  // +0x14
    int32_t _Usage;  // +0x18
    int32_t GetUsage();
};

int32_t DownloadedTextureData::GetUsage()
{
    return _Usage;
}
}   // namespace ns_ModManager_DownloadedTextureData_GetUsage

// @f4 0x140b79a20  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_ReleaseNote {
struct ArrayBaseInit_BSTArrayBase_InitialReserve : public BSTArrayBase
{
    void BSTArrayBase_InitialReserve(BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize) throw();
};

struct Array : public BSTArrayHeapAllocator
{
    ArrayBaseInit_BSTArrayBase_InitialReserve base;   // 0x10
};

// Reserves room for the given number of 0x58-byte items.
void BSTArray_InitialReserve_ReleaseNote(Array* array, uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    array->base.BSTArrayBase_InitialReserve(functor, aiReserveSize, 0x58);
}
}   // namespace ns_BSTArray_InitialReserve_ReleaseNote

// @f4 0x140b79a60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 4);
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140b79aa0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_DLC {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_DLC(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_DLC(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 4);
}
}   // namespace ns_BSTArray_InitialReserve_DLC

// @f4 0x140b79af0  game/interface/menus/MainMenu_ModManager.cpp:489
namespace ns_ModManager_DownloadedTextureData_IsTextureNameMatch {
extern "C" char* BSScaleformExternalTexture_GetTextureName(void* self);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

extern "C" bool ModManager_DownloadedTextureData_IsTextureNameMatch(void* self, const char* astrTextureName)
{
    char* a = BSScaleformExternalTexture_GetTextureName(self);
    if (a != nullptr && *a != '\0') {
        char* b = BSScaleformExternalTexture_GetTextureName(self);
        if (_stricmp(b, astrTextureName) == 0) {
            return true;
        }
    }
    char* c = BSScaleformExternalTexture_GetTextureName(self);
    if (c == nullptr || *c == '\0') {
        if (astrTextureName == nullptr || *astrTextureName == '\0') {
            return true;
        }
    }
    return false;
}
}   // namespace ns_ModManager_DownloadedTextureData_IsTextureNameMatch

// @f4 0x140b79b70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_MoveItems {
struct ModManager_AsyncModRequest;  // ModManager::AsyncModRequest

// BSTArray<ModManager::AsyncModRequest*, BSTArrayHeapAllocator>
struct ModManager_AsyncModRequestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void ModManager_AsyncModRequestPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(ModManager_AsyncModRequest*));
}
}   // namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_MoveItems

// @f4 0x140b79d30  bscore/BSTArray.inl:1040
namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_Remove {
void BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_Remove

// @f4 0x140b79d90  bscore/BSTArray.inl:1076
namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140b79e30  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 344);
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140b79e90  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x140b79e90 (Game/Interface/Menus/MainMenu_ModManager.cpp)
// BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>::SetSize: size 0 destroys every element; growing past
// the capacity allocates or reallocates (returning false when that fails), then constructs the new elements;
// shrinking destroys the extra ones.

namespace BSPlatform
{
// src: PC_PDB_2019 (BSPlatform::BSUserContent, 0x158 bytes; only its destructor is used here)
class BSUserContent
{
public:
    ~BSUserContent();

    char cContent[0x158];
};
}

// BSTArrayHeapAllocator::Allocate / Reallocate (bound members; the shared header does not declare them yet).
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSUserContent, BSTArrayHeapAllocator>::ConstructDefaultItems (called by address).
void BSTArray_ConstructDefaultItems_BSPlatform_BSUserContent(BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>* apArray, uint32_t auiStart,
    uint32_t auiCount);

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

    T* GetData() const { return (T*)this->data; }
    uint32_t GetCapacity() const { return this->capacity; }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount);
};

// src: PC_PDB_2019 0x140b79e90
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        T* pData = GetData();
        if (pData)
        {
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pData[i].~T();
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        uint32_t uiCapacity = GetCapacity();
        if (aiNewSize > uiCapacity)
        {
            if (uiCapacity == 0)
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
            else
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
            if (bResult)
                BSTArray_ConstructDefaultItems_BSPlatform_BSUserContent(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems_BSPlatform_BSUserContent(this, size, aiNewSize - size);
        }
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}

template bool BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize);
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_SetSize

// @f4 0x140b79f80  game/interface/menus/MainMenu_ModManager.cpp:442
namespace ns_ModManager_DownloadedTextureData_SetTexture {
void BSScaleformExternalTexture_SetTexture(void*);
void BSScaleformExternalTexture_QGamebryoTexture(void*);

void ModManager_DownloadedTextureData_SetTexture(void* apArg1)
{
    BSScaleformExternalTexture_SetTexture(apArg1);
    BSScaleformExternalTexture_QGamebryoTexture(apArg1);
}
}   // namespace ns_ModManager_DownloadedTextureData_SetTexture

// @f4 0x140b79fc0  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_fun_BSTArray_BSUserContent {
extern char std_Func_impl_vftable_Callable_fun_BSTArray_BSUserContent;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_Callable_fun_BSTArray_BSUserContent(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSTArray_BSUserContent;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_fun_BSTArray_BSUserContent

// @f4 0x140b7a030  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_fun_BSPlatform_BSUserContent {
extern char std_Func_impl_vftable_Callable_fun_BSPlatform_BSUserContent;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_Callable_fun_BSPlatform_BSUserContent(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSPlatform_BSUserContent;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_fun_BSPlatform_BSUserContent

// @f4 0x140b7a0a0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_fun_BSTArray_BSUserContent {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSUserContent>&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<BSPlatform::BSUserContent>&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct BNetUserContentArrayCallbackFuncImpl
{
    virtual BNetUserContentArrayCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetUserContentArrayCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* contents) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetUserContentArrayCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetUserContentArrayCallbackFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_fun_BSTArray_BSUserContent

// @f4 0x140b7a100  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_fun_BSPlatform_BSUserContent {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(unsigned char* initState, unsigned* fence);
extern void MemoryManager_Deallocate(unsigned char* buffer, void* object, bool deallocate);

struct FuncImpl {
	virtual void _Copy() = 0;
	virtual void _Move() = 0;
	virtual void _Do_call() = 0;
	virtual void _Target_type() = 0;
	virtual void _Delete_this() = 0;
	virtual void destroy(int flag) = 0;

	void std_Func_impl_Delete_this_Callable_fun(bool deallocate);
};

void FuncImpl::std_Func_impl_Delete_this_Callable_fun(bool _Deallocate)
{
	destroy(0);
	if (_Deallocate)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
	}
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_fun_BSPlatform_BSUserContent

// @f4 0x140b7a160  VC/functional:239
void std_Func_impl_Do_call_Callable_fun_BSTArray_BSUserContent(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}

// @f4 0x140b7a180  VC/functional:239
namespace ns_std_Func_impl_Do_call_Callable_fun_BSPlatform_BSUserContent {
void std_Func_impl_Do_call_Callable_fun_BSPlatform_BSUserContent(Thunk* apThis, int* _V0, void** _V1, void* _V2)
{
	apThis->pFunc(*_V0, *_V1, _V2);
}
}   // namespace ns_std_Func_impl_Do_call_Callable_fun_BSPlatform_BSUserContent

// @f4 0x140b7a1a0  VC/xrefwrap:321
namespace ns_std_Callable_base_Get_BSTArray_BSUserContent {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject;

UnkObject* std_Callable_base_Get_BSTArray_BSUserContent(UnkObject* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_Get_BSTArray_BSUserContent

// @f4 0x140b7a1b0  VC/xrefwrap:321
namespace ns_std_Callable_base_Get_BSPlatform_BSUserContent {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject;

UnkObject* std_Callable_base_Get_BSPlatform_BSUserContent(UnkObject* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_Get_BSPlatform_BSUserContent

// @f4 0x140b7a1c0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_fun_BSTArray_BSUserContent {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_fun_BSTArray_BSUserContent(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_fun_BSTArray_BSUserContent

// @f4 0x140b7a1d0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_fun_BSPlatform_BSUserContent {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_fun_BSPlatform_BSUserContent(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_fun_BSPlatform_BSUserContent

// @f4 0x140b7a1e0  VC/functional:516
// std::_Func_class<void, BSPlatform::BNetResult, unsigned __int64,
//     BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator> const &>::_Local
// The stored callable pointer (_Impl, at offset 0x18) still points at the
// wrapper itself while the wrapper is empty.
struct FuncClassImpl { // src: PDB 1.10.155
    void* cqEmpty0;
    void* cqEmpty8;
    void* cqEmpty10;
    void* impl; // src: PDB 1.10.155
};

// src: PDB 1.10.155
bool std_Func_class_Local_BSTArray_BSUserContent(const FuncClassImpl* wrapper)
{
    return wrapper->impl == wrapper;
}

// @f4 0x140b7a1f0  VC/functional:516
namespace ns_std_Func_class_Local_BSPlatform_BSUserContent {
class NiPointer {
public:
    bool std_Func_class_Local_BSPlatform_BSUserContent();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSPlatform_BSUserContent()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSPlatform_BSUserContent

// @f4 0x140b7a200  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_fun_BSTArray_BSUserContent {
extern char std_Func_impl_vftable_Callable_fun_BSTArray_BSUserContent;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_Callable_fun_BSTArray_BSUserContent(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSTArray_BSUserContent;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_fun_BSTArray_BSUserContent

// @f4 0x140b7a270  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_fun_BSPlatform_BSUserContent {
extern char std_Func_impl_vftable_Callable_fun_BSPlatform_BSUserContent;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_Callable_fun_BSPlatform_BSUserContent(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSPlatform_BSUserContent;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_fun_BSPlatform_BSUserContent

// @f4 0x140b7a300  VC/functional:239
namespace ns_std_Func_impl_Target_type_Callable_fun_BSTArray_BSUserContent {
extern char void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSTArray_BSUserContent;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_Callable_fun_BSTArray_BSUserContent() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_Callable_fun_BSTArray_BSUserContent() const
{
    return &void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSTArray_BSUserContent;
}
}   // namespace ns_std_Func_impl_Target_type_Callable_fun_BSTArray_BSUserContent

// @f4 0x140b7a310  VC/functional:239
namespace ns_std_Func_impl_Target_type_Callable_fun_BSPlatform_BSUserContent {
extern char void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSPlatform_BSUserContent_const_ptr64_RTTI_Type_Descriptor;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_Callable_fun_BSPlatform_BSUserContent() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_Callable_fun_BSPlatform_BSUserContent() const
{
    return &void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSPlatform_BSUserContent_const_ptr64_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_Callable_fun_BSPlatform_BSUserContent

// @f4 0x140b7a320  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_MainMenu_ModManager {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_MainMenu_ModManager(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSTArray_MainMenu_ModManager

// @f4 0x140b7a350  VC/functional:516
namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSUserContent_MainMenu_ModManager {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSUserContent_MainMenu_ModManager(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSPlatform_BNetResult_uint64_BSUserContent_MainMenu_ModManager

// @f4 0x140b7a380  VC/xmemory0:590
namespace ns_std_allocator_allocate_Callable_fun_BSTArray_BSUserContent {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_Callable_fun_BSTArray_BSUserContent

// @f4 0x140b7a3f0  VC/xmemory0:590
namespace ns_std_allocator_allocate_Callable_fun_BNetResult_BSUserContent {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_Callable_fun_BNetResult_BSUserContent

// @f4 0x140b7a4a0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_MainMenu_ModManager {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_MainMenu_ModManager(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_begin_MainMenu_ModManager

// @f4 0x140b7a4c0  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_begin_MainMenu_ModManager {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_begin_MainMenu_ModManager(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_begin_MainMenu_ModManager

// @f4 0x140b7a4e0  bscore/BSTArray.inl:276
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_begin_MainMenu_ModManager_2 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_begin_MainMenu_ModManager_2(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_begin_MainMenu_ModManager_2

// @f4 0x140b7a500  bscore/BSTArray.inl:276
namespace ns_BSTArray_begin_BSPlatform {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_BSPlatform(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_begin_BSPlatform

// @f4 0x140b7a520  bscore/BSTArray.inl:276
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_MainMenu_ModManager {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_MainMenu_ModManager(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_begin_MainMenu_ModManager

// @f4 0x140b7a540  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager

// @f4 0x140b7a560  bscore/BSTArray.inl:276
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager_2 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager_2(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_begin_MainMenu_ModManager_2

// @f4 0x140b7a580  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Callable_fun_BSTArray_BSUserContent {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Callable_fun_BSTArray_BSUserContent(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Callable_fun_BSTArray_BSUserContent

// @f4 0x140b7a5c0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Callable_fun_BNetResult_BSUserContent {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Callable_fun_BNetResult_BSUserContent(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Callable_fun_BNetResult_BSUserContent

// @f4 0x140b7a660  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_MainMenu_ModManager(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}

// @f4 0x140b7a680  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_end_MainMenu_ModManager {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_end_MainMenu_ModManager(SourceContainer* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        *dest = 0;
        return dest;
    }

    uint64_t val = self->unk00 + (static_cast<uint64_t>(self->unk10) * 0x158);
    *dest = val;
    return dest;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_end_MainMenu_ModManager

// @f4 0x140b7a6b0  bscore/BSTArray.inl:297
namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_end_MainMenu_ModManager_2 {
struct SourceContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" uint64_t* BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_end_MainMenu_ModManager_2(SourceContainer* self, uint64_t* dest)
{
    if (self->unk10 == 0)
    {
        *dest = 0;
        return dest;
    }

    uint64_t val = self->unk00 + (static_cast<uint64_t>(self->unk10) * 0x158);
    *dest = val;
    return dest;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_BSTArrayHeapAllocator_end_MainMenu_ModManager_2

// @f4 0x140b7a6e0  bscore/BSTArray.inl:297
namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_end {
uint64_t BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_end(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) * 0x58) + value2);
    return arg2;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_ReleaseNote_BSTArrayHeapAllocator_end

// @f4 0x140b7a700  bscore/BSTArray.inl:297
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_MainMenu_ModManager {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_MainMenu_ModManager(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {

        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];

        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_end_MainMenu_ModManager

// @f4 0x140b7a730  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {

        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];

        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager

// @f4 0x140b7a760  bscore/BSTArray.inl:297
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager_2 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager_2(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {

        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];

        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_end_MainMenu_ModManager_2

// @f4 0x142a86020  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu_ModManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu_ModManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu_ModManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu_ModManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu_ModManager

// @f4 0x142a86050  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MainMenu_ModManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MainMenu_ModManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MainMenu_ModManager

// @f4 0x142a86060  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a860b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MainMenu_ModManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MainMenu_ModManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MainMenu_ModManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MainMenu_ModManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MainMenu_ModManager

// @f4 0x142a860c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MainMenu_ModManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MainMenu_ModManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MainMenu_ModManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MainMenu_ModManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MainMenu_ModManager

// @f4 0x142a860d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MainMenu_ModManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MainMenu_ModManager();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MainMenu_ModManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MainMenu_ModManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MainMenu_ModManager

// @f4 0x142a860e0  game/interface/menus/MainMenu_ModManager.cpp:728
namespace ns_init_ModManager_AsyncLogLock {
extern unsigned char ModManager_AsyncLogLock[];
void BSReadWriteLock_ctor(void*);

void init_ModManager_AsyncLogLock()
{
    BSReadWriteLock_ctor(ModManager_AsyncLogLock);
}
}   // namespace ns_init_ModManager_AsyncLogLock

// @f4 0x142a860f0  game/interface/menus/MainMenu_ModManager.cpp:726
namespace ns_init_ModManager_AsyncRequestLog {
extern unsigned char ModManager_AsyncRequestLog[];
extern unsigned char ModManager_AsyncRequestLog_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ModManager_AsyncRequestLog();

void init_ModManager_AsyncRequestLog()
{
    BSTArrayHeapAllocator_ctor(ModManager_AsyncRequestLog);
    BSTArrayBase_ctor(ModManager_AsyncRequestLog_iSize);
    atexit_atonexit(atexit_ModManager_AsyncRequestLog);
}
}   // namespace ns_init_ModManager_AsyncRequestLog

// @f4 0x142a86120  game/interface/menus/MainMenu_ModManager.cpp:265
namespace ns_init_ModManager_BlacklistedMods {
void atexit_atonexit(void (*)());
void atexit_ModManager_BlacklistedMods();

void init_ModManager_BlacklistedMods()
{
    atexit_atonexit(atexit_ModManager_BlacklistedMods);
}
}   // namespace ns_init_ModManager_BlacklistedMods

// @f4 0x142a86130  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MainMenu_ModManager {
extern unsigned char EmptyIdentifierSC_MainMenu_ModManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MainMenu_ModManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MainMenu_ModManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MainMenu_ModManager

// @f4 0x142a86140  game/interface/menus/MainMenu_ModManager.cpp:261
namespace ns_init_ModManager_LibraryPluginArray {
void atexit_atonexit(void (*)());
void atexit_ModManager_LibraryPluginArray();

void init_ModManager_LibraryPluginArray()
{
    atexit_atonexit(atexit_ModManager_LibraryPluginArray);
}
}   // namespace ns_init_ModManager_LibraryPluginArray

// @f4 0x142a86150  game/interface/menus/MainMenu_ModManager.cpp:720
namespace ns_init_ModManager_LoadImageLock {
extern unsigned char ModManager_LoadImageLock[];
void BSReadWriteLock_ctor(void*);

void init_ModManager_LoadImageLock()
{
    BSReadWriteLock_ctor(ModManager_LoadImageLock);
}
}   // namespace ns_init_ModManager_LoadImageLock

// @f4 0x142a86160  game/interface/menus/MainMenu_ModManager.cpp:260
namespace ns_init_ModManager_LoginObj {
void atexit_atonexit(void (*)());
void atexit_ModManager_LoginObj();

void init_ModManager_LoginObj()
{
    atexit_atonexit(atexit_ModManager_LoginObj);
}
}   // namespace ns_init_ModManager_LoginObj

// @f4 0x142a86170  game/interface/menus/MainMenu_ModManager.cpp:259
namespace ns_init_ModManager_ManagerObj {
void atexit_atonexit(void (*)());
void atexit_ModManager_ManagerObj();

void init_ModManager_ManagerObj()
{
    atexit_atonexit(atexit_ModManager_ManagerObj);
}
}   // namespace ns_init_ModManager_ManagerObj

// @f4 0x142a86180  game/interface/menus/MainMenu_ModManager.cpp:262
namespace ns_init_ModManager_ModsCategoryArray {
void atexit_atonexit(void (*)());
void atexit_ModManager_ModsCategoryArray();

void init_ModManager_ModsCategoryArray()
{
    atexit_atonexit(atexit_ModManager_ModsCategoryArray);
}
}   // namespace ns_init_ModManager_ModsCategoryArray

// @f4 0x142a86190  game/interface/menus/MainMenu_ModManager.cpp:263
namespace ns_init_ModManager_ModsDataMap {
void atexit_atonexit(void (*)());
void atexit_ModManager_ModsDataMap();

void init_ModManager_ModsDataMap()
{
    atexit_atonexit(atexit_ModManager_ModsDataMap);
}
}   // namespace ns_init_ModManager_ModsDataMap

// @f4 0x142a861a0  game/interface/menus/MainMenu_ModManager.cpp:721
namespace ns_init_ModManager_PendingImageLoads {
extern unsigned char ModManager_PendingImageLoads[];
extern unsigned char ModManager_PendingImageLoads_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ModManager_PendingImageLoads();

void init_ModManager_PendingImageLoads()
{
    BSTArrayHeapAllocator_ctor(ModManager_PendingImageLoads);
    BSTArrayBase_ctor(ModManager_PendingImageLoads_iSize);
    atexit_atonexit(atexit_ModManager_PendingImageLoads);
}
}   // namespace ns_init_ModManager_PendingImageLoads

// @f4 0x142a861d0  game/interface/menus/MainMenu_ModManager.cpp:727
namespace ns_init_ModManager_PendingRequests {
extern unsigned char ModManager_PendingRequests[];
extern unsigned char ModManager_PendingRequests_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ModManager_PendingRequests();

void init_ModManager_PendingRequests()
{
    BSTArrayHeapAllocator_ctor(ModManager_PendingRequests);
    BSTArrayBase_ctor(ModManager_PendingRequests_iSize);
    atexit_atonexit(atexit_ModManager_PendingRequests);
}
}   // namespace ns_init_ModManager_PendingRequests

// @f4 0x142a86200  game/interface/menus/MainMenu_ModManager.cpp:512
namespace ns_init_ModManager_BlacklistedModsA {
extern unsigned char ModManager_BlacklistedModsA[];
extern unsigned char ModManager_BlacklistedModsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ModManager_BlacklistedModsA();

void init_ModManager_BlacklistedModsA()
{
    BSTArrayHeapAllocator_ctor(ModManager_BlacklistedModsA);
    BSTArrayBase_ctor(ModManager_BlacklistedModsA_iSize);
    atexit_atonexit(atexit_ModManager_BlacklistedModsA);
}
}   // namespace ns_init_ModManager_BlacklistedModsA

// @f4 0x142a86230  game/interface/menus/MainMenu_ModManager.cpp:513
namespace ns_init_ModManager_BlacklistedPluginFiles {
extern unsigned char ModManager_BlacklistedPluginFiles[];
extern unsigned char ModManager_BlacklistedPluginFiles_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ModManager_BlacklistedPluginFiles();

void init_ModManager_BlacklistedPluginFiles()
{
    BSTArrayHeapAllocator_ctor(ModManager_BlacklistedPluginFiles);
    BSTArrayBase_ctor(ModManager_BlacklistedPluginFiles_iSize);
    atexit_atonexit(atexit_ModManager_BlacklistedPluginFiles);
}
}   // namespace ns_init_ModManager_BlacklistedPluginFiles

// @f4 0x142a86260  game/interface/menus/MainMenu_ModManager.cpp:268
namespace ns_init_ModManager_DocsAcceptedA {
extern unsigned char ModManager_DocsAcceptedA[];
extern unsigned char ModManager_DocsAcceptedA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ModManager_DocsAcceptedA();

void init_ModManager_DocsAcceptedA()
{
    BSTArrayHeapAllocator_ctor(ModManager_DocsAcceptedA);
    BSTArrayBase_ctor(ModManager_DocsAcceptedA_iSize);
    atexit_atonexit(atexit_ModManager_DocsAcceptedA);
}
}   // namespace ns_init_ModManager_DocsAcceptedA

// @f4 0x142a86290  game/interface/menus/MainMenu_ModManager.cpp:267
namespace ns_init_ModManager_LegalDocsA {
extern unsigned char ModManager_LegalDocsA[];
extern unsigned char ModManager_LegalDocsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ModManager_LegalDocsA();

void init_ModManager_LegalDocsA()
{
    BSTArrayHeapAllocator_ctor(ModManager_LegalDocsA);
    BSTArrayBase_ctor(ModManager_LegalDocsA_iSize);
    atexit_atonexit(atexit_ModManager_LegalDocsA);
}
}   // namespace ns_init_ModManager_LegalDocsA

// @f4 0x142a86580  game/interface/menus/MainMenu_ModManager.cpp:270
namespace ns_init_ModManager_strCKMDownloadFolder {
void atexit_atonexit(void (*)());
void atexit_ModManager_strCKMDownloadFolder();

void init_ModManager_strCKMDownloadFolder()
{
    atexit_atonexit(atexit_ModManager_strCKMDownloadFolder);
}
}   // namespace ns_init_ModManager_strCKMDownloadFolder

// @f4 0x142a86590  game/interface/menus/MainMenu_ModManager.cpp:291
namespace ns_init_ModManager_strDefaultEmail {
void atexit_atonexit(void (*)());
void atexit_ModManager_strDefaultEmail();

void init_ModManager_strDefaultEmail()
{
    atexit_atonexit(atexit_ModManager_strDefaultEmail);
}
}   // namespace ns_init_ModManager_strDefaultEmail

// @f4 0x142a865a0  game/interface/menus/MainMenu_ModManager.cpp:269
namespace ns_init_ModManager_strEnteredText {
void atexit_atonexit(void (*)());
void atexit_ModManager_strEnteredText();

void init_ModManager_strEnteredText()
{
    atexit_atonexit(atexit_ModManager_strEnteredText);
}
}   // namespace ns_init_ModManager_strEnteredText

// @f4 0x142a865b0  game/interface/menus/MainMenu_ModManager.cpp:281
namespace ns_init_ModManager_strLastPassword {
void atexit_atonexit(void (*)());
void atexit_ModManager_strLastPassword();

void init_ModManager_strLastPassword()
{
    atexit_atonexit(atexit_ModManager_strLastPassword);
}
}   // namespace ns_init_ModManager_strLastPassword

// @f4 0x142a865c0  game/interface/menus/MainMenu_ModManager.cpp:280
namespace ns_init_ModManager_strLastUsername {
void atexit_atonexit(void (*)());
void atexit_ModManager_strLastUsername();

void init_ModManager_strLastUsername()
{
    atexit_atonexit(atexit_ModManager_strLastUsername);
}
}   // namespace ns_init_ModManager_strLastUsername

// @f4 0x142bcda50
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu_ModManager {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long flagsAndReferences;
};

struct HandleEntry {
    NiRefObject* object;
    uint64_t state;
};

static const int handleCount = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[handleCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu_ModManager()
{
    int remaining = handleCount - 1;
    const HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + handleCount;
    do {
        NiRefObject* object = (--entry)->object;
        if (object && ((static_cast<uint32_t>(_InterlockedExchangeAdd(&object->flagsAndReferences, -1)) - 1) & 0x3ff) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu_ModManager

// @f4 0x142bcdab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MainMenu_ModManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MainMenu_ModManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MainMenu_ModManager

// @f4 0x142bcdac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MainMenu_ModManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MainMenu_ModManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MainMenu_ModManager

// @f4 0x142bcdad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MainMenu_ModManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MainMenu_ModManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MainMenu_ModManager

// @f4 0x142bcdae0
namespace ns_atexit_ModManager_AsyncRequestLog {
void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_DestructItems(uint32_t first, uint32_t count); // destroys a range of elements
};

extern Array ModManager_AsyncRequestLog;

// Static destructor of the array: destroys the elements and frees the storage.
void atexit_ModManager_AsyncRequestLog()
{
    if (ModManager_AsyncRequestLog.data)
    {
        ModManager_AsyncRequestLog.BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_DestructItems(0, ModManager_AsyncRequestLog.size);
        ModManager_AsyncRequestLog.Deallocate();
        ModManager_AsyncRequestLog.size = 0;
    }
    BSTArrayBase_dtor(&ModManager_AsyncRequestLog);
    BSTArrayHeapAllocator_dtor(&ModManager_AsyncRequestLog);
}
}   // namespace ns_atexit_ModManager_AsyncRequestLog

// @f4 0x142bcdb40
namespace ns_atexit_ModManager_BlacklistedMods {
extern void* ModManager_BlacklistedMods;
extern uint32_t ModManager_BlacklistedMods_Type;
extern void* ModManager_BlacklistedMods_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_ModManager_BlacklistedMods()
{
    const bool isSet = (ModManager_BlacklistedMods_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ModManager_BlacklistedMods, &ModManager_BlacklistedMods, ModManager_BlacklistedMods_mValue_IValue);
        ModManager_BlacklistedMods = 0;
    }
    ModManager_BlacklistedMods_Type = 0;
}
}   // namespace ns_atexit_ModManager_BlacklistedMods

// @f4 0x142bcdb90
namespace ns_atexit_ModManager_LibraryPluginArray {
extern void* ModManager_LibraryPluginArray;
extern uint32_t ModManager_LibraryPluginArray_Type;
extern void* ModManager_LibraryPluginArray_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_ModManager_LibraryPluginArray()
{
    const bool isSet = (ModManager_LibraryPluginArray_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ModManager_LibraryPluginArray, &ModManager_LibraryPluginArray, ModManager_LibraryPluginArray_mValue_IValue);
        ModManager_LibraryPluginArray = 0;
    }
    ModManager_LibraryPluginArray_Type = 0;
}
}   // namespace ns_atexit_ModManager_LibraryPluginArray

// @f4 0x142bcdbe0
namespace ns_atexit_ModManager_LoginObj {
struct LocalValue;

class ObjectInterface
{
public:
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(LocalValue* value, void* data) throw();     // ObjectRelease
};

struct LocalValue
{
    ObjectInterface* pObjectInterface;    // 0x00
    uint32_t Type;                                  // 0x08
    void* pData;                                    // 0x10
};

extern ObjectInterface* ModManager_LoginObj;    // pObjectInterface
extern uint32_t ModManager_LoginObj_Type;                      // Type
extern void* ModManager_LoginObj_mValue_IValue;                         // mValue

inline bool IsManagedValue(uint32_t type) { return (type >> 6) & 1; }

// Destroys the global Value.
void atexit_ModManager_LoginObj()
{
    if (IsManagedValue(ModManager_LoginObj_Type))
    {
        ModManager_LoginObj->Scaleform_GFx_Value_ObjectInterface_ObjectRelease((LocalValue*)&ModManager_LoginObj, ModManager_LoginObj_mValue_IValue);
        ModManager_LoginObj = 0;
    }
    ModManager_LoginObj_Type = 0;
}
}   // namespace ns_atexit_ModManager_LoginObj

// @f4 0x142bcdc30
namespace ns_atexit_ModManager_ManagerObj {
// src: reasoned name — releases a globally cached block, then clears its state word.
extern void* ModManager_ManagerObj;
extern volatile uint32_t ModManager_ManagerObj_Type;   // shared state: bit 6 says the block is live
extern void* ModManager_ManagerObj_mValue_IValue;

extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* block, void* slot, void* allocator);

void CleanupGlobalState()
{
  if (((static_cast<uint8_t>(ModManager_ManagerObj_Type >> 6)) & 1) != 0) {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ModManager_ManagerObj, &ModManager_ManagerObj, ModManager_ManagerObj_mValue_IValue);
    ModManager_ManagerObj = nullptr;
    ModManager_ManagerObj_Type = 0;
  } else {
    ModManager_ManagerObj_Type = 0;
  }
}
}   // namespace ns_atexit_ModManager_ManagerObj

// @f4 0x142bcdc80
namespace ns_atexit_ModManager_ModsCategoryArray {
extern void* ModManager_ModsCategoryArray;
extern uint32_t ModManager_ModsCategoryArray_Type;
extern void* ModManager_ModsCategoryArray_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_ModManager_ModsCategoryArray()
{
    const bool isSet = (ModManager_ModsCategoryArray_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ModManager_ModsCategoryArray, &ModManager_ModsCategoryArray, ModManager_ModsCategoryArray_mValue_IValue);
        ModManager_ModsCategoryArray = 0;
    }
    ModManager_ModsCategoryArray_Type = 0;
}
}   // namespace ns_atexit_ModManager_ModsCategoryArray

// @f4 0x142bcdcd0
namespace ns_atexit_ModManager_ModsDataMap {
extern void* ModManager_ModsDataMap;
extern uint32_t ModManager_ModsDataMap_Type;
extern void* ModManager_ModsDataMap_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_ModManager_ModsDataMap()
{
    const bool isSet = (ModManager_ModsDataMap_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ModManager_ModsDataMap, &ModManager_ModsDataMap, ModManager_ModsDataMap_mValue_IValue);
        ModManager_ModsDataMap = 0;
    }
    ModManager_ModsDataMap_Type = 0;
}
}   // namespace ns_atexit_ModManager_ModsDataMap

// @f4 0x142bcdd20
namespace ns_atexit_ModManager_PendingImageLoads {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray ModManager_PendingImageLoads;
void BSTArray_DestructItems_ModManager(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_ModManager_PendingImageLoads()
{
    if (ModManager_PendingImageLoads.heap.data) {
        BSTArray_DestructItems_ModManager(&ModManager_PendingImageLoads, 0, ModManager_PendingImageLoads.base.size);
        ModManager_PendingImageLoads.heap.Deallocate();
        ModManager_PendingImageLoads.base.size = 0;
    }
    BSTArrayBase_dtor(&ModManager_PendingImageLoads.base);
    BSTArrayHeapAllocator_dtor(&ModManager_PendingImageLoads.heap);
}
}   // namespace ns_atexit_ModManager_PendingImageLoads

// @f4 0x142bcdd80
namespace ns_atexit_ModManager_PendingRequests {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray ModManager_PendingRequests;
void BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_ModManager_PendingRequests()
{
    if (ModManager_PendingRequests.heap.data) {
        BSTArray_ModManager_AsyncModRequest_BSTArrayHeapAllocator_DestructItems(&ModManager_PendingRequests, 0, ModManager_PendingRequests.base.size);
        ModManager_PendingRequests.heap.Deallocate();
        ModManager_PendingRequests.base.size = 0;
    }
    BSTArrayBase_dtor(&ModManager_PendingRequests.base);
    BSTArrayHeapAllocator_dtor(&ModManager_PendingRequests.heap);
}
}   // namespace ns_atexit_ModManager_PendingRequests

// @f4 0x142bcdde0
namespace ns_atexit_ModManager_BlacklistedModsA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ModManager_BlacklistedModsA;
void BSTArray_dtor_CreationClubMenu(void *object);

void atexit_ModManager_BlacklistedModsA() { BSTArray_dtor_CreationClubMenu(&ModManager_BlacklistedModsA); }
}   // namespace ns_atexit_ModManager_BlacklistedModsA

// @f4 0x142bcddf0
namespace ns_atexit_ModManager_BlacklistedPluginFiles {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

extern "C" void* ModManager_BlacklistedPluginFiles;
extern "C" uint32_t ModManager_BlacklistedPluginFiles_iSize;

extern "C" void atexit_ModManager_BlacklistedPluginFiles()
{
    void* data = ModManager_BlacklistedPluginFiles;
    if (data != nullptr) {
        uint32_t size = ModManager_BlacklistedPluginFiles_iSize;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&ModManager_BlacklistedPluginFiles)->Deallocate();
        ModManager_BlacklistedPluginFiles_iSize = 0;
    }
    BSTArrayBase_dtor(&ModManager_BlacklistedPluginFiles_iSize);
    BSTArrayHeapAllocator_dtor(&ModManager_BlacklistedPluginFiles);
}
}   // namespace ns_atexit_ModManager_BlacklistedPluginFiles

// @f4 0x142bcde60
namespace ns_atexit_ModManager_DocsAcceptedA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray ModManager_DocsAcceptedA;
void BSTArray_bool_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_ModManager_DocsAcceptedA()
{
    if (ModManager_DocsAcceptedA.heap.data) {
        BSTArray_bool_BSTArrayHeapAllocator_DestructItems(&ModManager_DocsAcceptedA, 0, ModManager_DocsAcceptedA.base.size);
        ModManager_DocsAcceptedA.heap.Deallocate();
        ModManager_DocsAcceptedA.base.size = 0;
    }
    BSTArrayBase_dtor(&ModManager_DocsAcceptedA.base);
    BSTArrayHeapAllocator_dtor(&ModManager_DocsAcceptedA.heap);
}
}   // namespace ns_atexit_ModManager_DocsAcceptedA

// @f4 0x142bcdec0
namespace ns_atexit_ModManager_LegalDocsA {
extern BSTArrayHeapAllocator ModManager_LegalDocsA;
extern BSTArrayBase ModManager_LegalDocsA_iSize;
void BSPlatform_BSLegalDocument_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145a67b00: its items (BSPlatform_BSLegalDocument_dtor), its block, then the base and allocator.
void atexit_ModManager_LegalDocsA()
{
    char* item = static_cast<char*>(ModManager_LegalDocsA.data);
    if (item) {
        uint32_t count = ModManager_LegalDocsA_iSize.size;
        if (count) {
            size_t n = count;
            do {
                BSPlatform_BSLegalDocument_dtor(item);
                item += 0x40;
            } while (--n);
        }
        ModManager_LegalDocsA.Deallocate();
        ModManager_LegalDocsA_iSize.size = 0;
    }
    BSTArrayBase_dtor(&ModManager_LegalDocsA_iSize);
    BSTArrayHeapAllocator_dtor(&ModManager_LegalDocsA);
}
}   // namespace ns_atexit_ModManager_LegalDocsA

// @f4 0x142bce0f0
namespace ns_atexit_ModManager_strCKMDownloadFolder {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* ModManager_strCKMDownloadFolder;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_ModManager_strCKMDownloadFolder()
{
    void* rbx = ModManager_strCKMDownloadFolder;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        ModManager_strCKMDownloadFolder = 0;
    }
}
}   // namespace ns_atexit_ModManager_strCKMDownloadFolder

// @f4 0x142bce150
namespace ns_atexit_ModManager_strDefaultEmail {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* ModManager_strDefaultEmail;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_ModManager_strDefaultEmail()
{
    void* rbx = ModManager_strDefaultEmail;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        ModManager_strDefaultEmail = 0;
    }
}
}   // namespace ns_atexit_ModManager_strDefaultEmail

// @f4 0x142bce1b0
namespace ns_atexit_ModManager_strEnteredText {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* ModManager_strEnteredText;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_ModManager_strEnteredText()
{
    void* rbx = ModManager_strEnteredText;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        ModManager_strEnteredText = 0;
    }
}
}   // namespace ns_atexit_ModManager_strEnteredText

// @f4 0x142bce210
namespace ns_atexit_ModManager_strLastPassword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* ModManager_strLastPassword;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_ModManager_strLastPassword()
{
    void* rbx = ModManager_strLastPassword;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        ModManager_strLastPassword = 0;
    }
}
}   // namespace ns_atexit_ModManager_strLastPassword

// @f4 0x142bce270
namespace ns_atexit_ModManager_strLastUsername {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* ModManager_strLastUsername;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_ModManager_strLastUsername()
{
    void* rbx = ModManager_strLastUsername;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        ModManager_strLastUsername = 0;
    }
}
}   // namespace ns_atexit_ModManager_strLastUsername
