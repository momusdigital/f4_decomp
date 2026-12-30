// Functions of game/interface/menus/CreditsMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "shared/AllocatorStub.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x14126a380  game/interface/menus/CreditsMenu.cpp:62
namespace ns_CreditsMenu_dtor {
uint64_t InterfaceStrings_QMainMenu();
uint64_t BSUIMessageData_SendUIBoolMessage(uint64_t, uint32_t, uint8_t);
uint64_t GameMenuBase_dtor(uint64_t);
class DispatchInterface_5a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class BSGFxShaderFXTarget {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char CreditsMenu_vftable_SWFToCodeFunctionHandler[];
extern unsigned char CreditsMenu_vftable_BSInputEventUser[];

uint64_t CreditsMenu_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(CreditsMenu_vftable_SWFToCodeFunctionHandler);
    *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(CreditsMenu_vftable_BSInputEventUser);
    const uint64_t callResult1 = InterfaceStrings_QMainMenu();
    BSUIMessageData_SendUIBoolMessage(callResult1, UIMT_UPDATE, 1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0xe8);
    if (value5 == 0) {
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
        if (value6 == 0) {
            return GameMenuBase_dtor(self);
        }
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
        const uint64_t callResult3 = reinterpret_cast<DispatchInterface_5a*>(value6)->Invoke(1);
        return GameMenuBase_dtor(self);
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t callResult3 = reinterpret_cast<BSGFxShaderFXTarget*>(value5)->Invoke(1);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    if (value8 == 0) {
        return GameMenuBase_dtor(self);
    }
    reinterpret_cast<DispatchInterface_5a*>(value8)->Invoke(1);
    return GameMenuBase_dtor(self);
}
}   // namespace ns_CreditsMenu_dtor

// @f4 0x14126a3f0  game/interface/menus/CreditsMenu.cpp:72
struct EventState
{
	uint32_t m_code;  // 00
};

struct EventData
{
	void* unk00;            // 00
	void* unk08;            // 08
	void* unk10;            // 10
	EventState* m_state;    // 18
};

struct InputEvent
{
	virtual ~InputEvent();
	virtual void HasIDCode();
	virtual EventData* GetData();

	void* unk08;        // 08
	uint32_t m_type;    // 10
};

struct EventHandler;
uint32_t IMenu_ProcessMessage(EventHandler* a_handler, InputEvent* a_event);

struct EventHandler
{
	uint32_t CreditsMenu_ProcessMessage(InputEvent* a_event);
};

// Passes every event on to IMenu_ProcessMessage; for an event of type 5 whose state code is 3 the result is 2, for other
// events of type 5 it is 0, and other events return what IMenu_ProcessMessage returns.
uint32_t EventHandler::CreditsMenu_ProcessMessage(InputEvent* a_event)
{
	uint32_t result = 0;
	if (a_event->m_type != 5) {
		return IMenu_ProcessMessage(this, a_event);
	}
	if (a_event->GetData()->m_state->m_code == 3) {
		result = 2;
	}
	IMenu_ProcessMessage(this, a_event);
	return result;
}

// @f4 0x14126a460  game/interface/menus/CreditsMenu.cpp:96
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void CreditsMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "requestCredits", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "getScrollSpeed", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "closeMenu", 2);
}

// @f4 0x14126a4b0  game/interface/menus/CreditsMenu.cpp:106
namespace ns_CreditsMenu_Call {
class CreditsMenu;
struct Value
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk0c;
    double mValue;
};

struct Params
{
    Value* pRetVal;
    uint64_t pMovie;
    uint64_t pThis;
    uint64_t pArgsWithThisRef;
    uint64_t pArgs;
    uint64_t unk28;
    uint32_t kind;
};

extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern float fCreditsScrollSpeed_uValue_str;
extern void* sCreditsFile_uValue_str;

void CreditsMenu_SendCreditsText(void* object, void* fallback);
void* InterfaceStrings_QCreditsMenu(void* object, Params* config);
void UIMessageQueue_AddMessage(void* target, void* result, uint32_t value);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* handle, Value* holder, uint64_t bits);

void CreditsMenu_Call(CreditsMenu* object, Params* params)
{
    switch (params->kind)
    {
    case 0:
        return CreditsMenu_SendCreditsText(object, sCreditsFile_uValue_str);
    case 1:
        {
            Value* holder = params->pRetVal;
            double unit = fCreditsScrollSpeed_uValue_str;
            if (((uint8_t)(holder->Type >> 6) & 1) != 0)
            {
                Scaleform_GFx_Value_ObjectInterface_ObjectRelease(holder->pObjectInterface, holder, *(uint64_t*)&holder->mValue);
                holder->pObjectInterface = 0;
            }
            holder->mValue = unit;
            holder->Type = 5;
        }
        return;
    case 2:
        {
            void* target = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            void* result = InterfaceStrings_QCreditsMenu(object, params);
            UIMessageQueue_AddMessage(target, result, UIMT_HIDE);
        }
        return;
    }
}
}   // namespace ns_CreditsMenu_Call

// @f4 0x14126a560  game/interface/menus/CreditsMenu.cpp:128
namespace ns_CreditsMenu_SendCreditsText {
struct CreditsMenu
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* MenuObj_pObjectInterface;
    uint32_t MenuObj_Type;
    uint32_t unk2c;
    void* MenuObj_mValue;
    void SendCreditsText(void* source);
};

struct Value
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk0c;
    char* mValue;
    uint64_t DataAux;
};

struct BSResourceNiBinaryStream
{
    virtual void unk00();
    virtual bool IsReady();
    uint64_t m_uiAbsoluteCurrentPos;
    uint64_t spStream;
    uint64_t pBuffer;
    uint64_t uiStreamPos;
    uint64_t unk28;
};

extern "C" void BSResourceNiBinaryStream_ctor_char(BSResourceNiBinaryStream* reader, void* source, uint32_t arg3, uint32_t arg4, bool arg5);
extern "C" void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream* reader);
extern "C" uint32_t BSResourceNiBinaryStream_GetLine(BSResourceNiBinaryStream* reader, char* buffer, uint32_t size, uint32_t delimiter);
struct ValueHolder;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* handle, ValueHolder* holder, uint64_t bits);
extern "C" void Scaleform_GFx_Value_ObjectInterface_Invoke(void* arg1, void* arg2, uint32_t mode, const char* command, Value* state, uint64_t count, bool flag);

static inline BSResourceNiBinaryStream* ReaderPtr(uint64_t* storage)
{
    return reinterpret_cast<BSResourceNiBinaryStream*>(storage);
}

static inline void ReleaseResult(Value& state)
{
    uint32_t bits = state.Type;
    bits >>= 6;
    uint8_t owned = static_cast<uint8_t>(bits & 1);
    if (owned)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(state.pObjectInterface, reinterpret_cast<ValueHolder*>(&state), reinterpret_cast<uint64_t>(state.mValue));
}

static inline void ReleaseAndClear(Value& state)
{
    uint32_t bits = state.Type;
    bits >>= 6;
    uint8_t owned = static_cast<uint8_t>(bits & 1);
    if (owned)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(state.pObjectInterface, reinterpret_cast<ValueHolder*>(&state), reinterpret_cast<uint64_t>(state.mValue));
        state.pObjectInterface = 0;
    }
}

void CreditsMenu::SendCreditsText(void* strCreditsFile)
{
    Value lineText;
    uint64_t stream[6];
    char pbufferA[0x104];

    BSResourceNiBinaryStream_ctor_char(ReaderPtr(stream), strCreditsFile, 0, 0, false);

    if (ReaderPtr(stream)->IsReady())
    {
        pbufferA[0] = 0;
        memset(pbufferA + 1, 0, sizeof(pbufferA) - 1);

        lineText.pObjectInterface = 0;
        lineText.Type = 0;

        if (BSResourceNiBinaryStream_GetLine(ReaderPtr(stream), pbufferA, sizeof(pbufferA), 10) != 0)
        {
            do
            {
                ReleaseAndClear(lineText);

                void* arg1 = MenuObj_pObjectInterface;
                void* arg2 = MenuObj_mValue;
                lineText.mValue = pbufferA;
                uint32_t raw = MenuObj_Type;
                uint32_t masked = raw & 0x8f;
                lineText.Type = 6;
                bool flag = (masked == 0xa);
                Scaleform_GFx_Value_ObjectInterface_Invoke(arg1, arg2, 0, "appendCredits", &lineText, 1, flag);
            } while (BSResourceNiBinaryStream_GetLine(ReaderPtr(stream), pbufferA, sizeof(pbufferA), 10) != 0);
        }

        ReleaseResult(lineText);
    }

    BSResourceNiBinaryStream_dtor(ReaderPtr(stream));
}
}   // namespace ns_CreditsMenu_SendCreditsText

// @f4 0x14126a6e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CreditsMenu_lambda_32b8b680_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct LocalVisitor {
    uint32_t id;

    bool CreditsMenu_lambda_32b8b680_operator_call(void* const* object);
};

bool LocalVisitor::CreditsMenu_lambda_32b8b680_operator_call(void* const* aHandle)
{
    if (*aHandle != NULL)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->handles, *aHandle, id);
    }
    return false;
}
}   // namespace ns_CreditsMenu_lambda_32b8b680_operator_call

// @f4 0x14126a760  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CreditsMenu_lambda_953bc5b7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CreditsMenu_lambda_953bc5b7_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CreditsMenu_lambda_953bc5b7_operator_call

// @f4 0x14126a7f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CreditsMenu_lambda_0cb85053_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CreditsMenu_lambda_0cb85053_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CreditsMenu_lambda_0cb85053_operator_call

// @f4 0x14126a840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CreditsMenu_lambda_0cb85053_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CreditsMenu_lambda_0cb85053_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CreditsMenu_lambda_0cb85053_helper_func_cdecl

// @f4 0x14126a8c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CreditsMenu_lambda_9ca78ead_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CreditsMenu_lambda_9ca78ead_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CreditsMenu_lambda_9ca78ead_operator_call

// @f4 0x14126a8e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CreditsMenu_lambda_9ca78ead_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool CreditsMenu_lambda_9ca78ead_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CreditsMenu_lambda_9ca78ead_helper_func_cdecl

// @f4 0x14126a910  bsmenu/components/BSGFxObject.h:91
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_char_17(Object** slot, char* source, void* argument)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = BSGFxShaderFXTarget_ctor_Value_char(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}

// @f4 0x14126a9e0  bsmenu/tmenufactory.h:39
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];
void* UI_ctor(void* initData);
void UI_RegisterMenu(void* manager, const char* name, void* creator, void* userData);
void TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_CreateMenu();
}

// Lazily creates the menu manager, then registers the credits menu with it.
void* TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_ctor(void* self, void* userData)
{
    void* manager = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!manager) {
        manager = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = manager;
    }
    UI_RegisterMenu(manager, "CreditsMenu", (void*)&TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_CreateMenu, userData);
    return self;
}

// @f4 0x14126aa50
namespace ns_CreditsMenu_scalar_deleting_dtor {
extern "C" void CreditsMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct CreditsMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *CreditsMenu_scalar_deleting_dtor(unsigned int flag);
};

void *CreditsMenu::CreditsMenu_scalar_deleting_dtor(unsigned int flag)
{
    CreditsMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_CreditsMenu_scalar_deleting_dtor

// @f4 0x142ac7bd0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreditsMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreditsMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CreditsMenu);
}

// @f4 0x142ac7c00  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CreditsMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac7c10  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142ac7c60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu

// @f4 0x142ac7c70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu

// @f4 0x142ac7c80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CreditsMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CreditsMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CreditsMenu, 0);
}

// @f4 0x142ac7c90  game/interface/menus/CreditsMenu.cpp:21
namespace ns_init_g_CreditsMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_CreateMenu();

uint64_t init_g_CreditsMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "CreditsMenu", (void*)&TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_CreditsMenuFactory

// @f4 0x142bf1080
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bf10e0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CreditsMenu()
{
}

// @f4 0x142bf10f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CreditsMenu
