// Functions of game/interface/menus/Console in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <type_traits>
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include <stdarg.h>
#include <xmmintrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/ArrayQuickSortFunctor.h"
#include "shared/Collector.h"
#include "shared/CountedList.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/EntryFilter.h"
#include "shared/ForEachReferenceFunc.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/SortedRange.h"
#include "Setting.h"
#include "shared/Form.h"
#include "BSTEventSink.h"
#include "types/TESObjectCELL.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"
#include "types/TESFullName.h"
#include "types/PositionPlayerEvent.h"
#include "NiAVObject.h"
#include "types/NiPick.h"
#include "types/SCRIPT_HEADER.h"
#include "types/GridCellArray.h"
#include "types/Console.h"
#include "enums/BSContainer.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x14125a680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Console_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Console_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Console_lambda_3917b636_operator_call

// @f4 0x14125a6d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Console_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Console_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Console_lambda_4b841932_operator_call

// @f4 0x14125b370  game/interface/menus/Console.cpp:744


void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void Console::MapCodeObjectFunctions()
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "executeCommand", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onHideComplete", 1);
}


// @f4 0x14125bb30  game/interface/menus/Console.cpp:1694
namespace ns_Console_SetTargetREFR {
struct MemoryManager;
struct MessageQueue;
struct FixedString;

struct ConsoleMessage
{
    typedef void (*Delete)(ConsoleMessage*, uint32_t);

    const void* dispatch;
    const char* menuName;
    uint32_t messageType;
    uint32_t messageFlags;
    uint32_t action;
    const char* commandText;
    uint32_t commandId;
    void* commandContext;

    ConsoleMessage* Initialize();
    void Destroy();
};

extern const void* const ConsoleData_vftable[];
extern MessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern bool Console_bCreated;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int32_t etMemContextS;

const FixedString* InterfaceStrings_QConsole();
void UIMessageQueue_AddMessage(MessageQueue* queue, const FixedString* menu, uint32_t type);
void UIMessageQueue_AddMessage_ConsoleData(MessageQueue* queue, const FixedString* menu, uint32_t type,
                   ConsoleMessage** message);
void UIMessage_ctor(ConsoleMessage* message);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline ConsoleMessage* ConsoleMessage::Initialize()
{
    UIMessage_ctor(this);
    action = 5;
    dispatch = ConsoleData_vftable;
    commandText = 0;
    commandId = 0;
    commandContext = 0;
    return this;
}

inline void ConsoleMessage::Destroy()
{
    static_cast<const Delete*>(dispatch)[0](this, 1);
}

inline void* AllocateMessage(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t replacement)
    {
        previous = etMemContextS;
        etMemContextS = replacement;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void Console_SetTargetREFR(const uint32_t* commandId)
{
    AllocationContextScope scope;
    const bool initialized = Console_bCreated;
    scope.Enter(0x42);

    if (!initialized)
    {
        MessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage(queue, InterfaceStrings_QConsole(), UIMT_SHOW);
        queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage(queue, InterfaceStrings_QConsole(), UIMT_HIDE);
        Console_bCreated = true;
    }

    ConsoleMessage* storage = static_cast<ConsoleMessage*>(AllocateMessage(sizeof(ConsoleMessage)));
    ConsoleMessage* command = storage ? storage->Initialize() : 0;
    command->action = 1;
    const uint32_t id = *commandId;
    ConsoleMessage* message = command;
    command->commandId = id;
    MessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage_ConsoleData(queue, InterfaceStrings_QConsole(), UIMT_UPDATE, &message);
    if (message)
        message->Destroy();

    scope.Leave();
}
}   // namespace ns_Console_SetTargetREFR

// @f4 0x14125bc80  game/interface/menus/Console.cpp:1708

class TESQuest;
extern void* Console_pScopeQuest;

void Console::SetScopeQuest(TESQuest* rcx)
{
    Console_pScopeQuest = rcx;
}


// @f4 0x14125bc90  game/interface/menus/Console.cpp:1716
namespace ns_Console_PickNextRef {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>: the untyped handle as its base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        this->uiBits = arHandle.uiBits;
        return *this;
    }
};


// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The test the pick list's clean-up applies to each handle (a lambda in the game; it holds no state).
struct PickRefNotActorTest
{
    PickRefNotActorTest() {}
};

// RemoveAllEqual<BSPointerHandle<TESObjectREFR>, lambda, BSTArrayHeapAllocator, int>: removes the handles whose test result equals the value
void RemoveAllEqual_TESObjectREFR(BSTArray<BSPointerHandle<TESObjectREFR> >& arArray, const int& aiValue, const PickRefNotActorTest& arTest) throw();

extern BSTArray<BSPointerHandle<TESObjectREFR> > Console_ConsolePickRefs;   // the references the console can pick
extern BSPointerHandle<TESObjectREFR> Console_hPickRef;               // the currently picked reference

// src: PC_PDB_2019 (Console)
class Console
{
public:
    static void CalculateConsolePickRefs() throw();
    static void SetTargetREFR(BSPointerHandle<TESObjectREFR> ahRef) throw();
    static BSPointerHandle<TESObjectREFR> PickNextRef(bool abActorsOnly);
};

// Picks the console reference after the current one (wrapping to the first; actors only when asked) and makes it the
// target.
// src: PC_PDB_2019 0x14125bc90
BSPointerHandle<TESObjectREFR> Console::PickNextRef(bool abActorsOnly)
{
    CalculateConsolePickRefs();
    unsigned int uiNext = 0;
    if (abActorsOnly)
        RemoveAllEqual_TESObjectREFR(Console_ConsolePickRefs, 0, PickRefNotActorTest());
    const unsigned int uiSize = Console_ConsolePickRefs.size;
    BSPointerHandle<TESObjectREFR> hPicked;
    if (uiSize)
    {
        const BSPointerHandle<TESObjectREFR>* pHandles = static_cast<const BSPointerHandle<TESObjectREFR>*>(Console_ConsolePickRefs.data);
        unsigned int uiCurrent = (unsigned int)-1;
        for (unsigned int i = 0; i < uiSize && uiCurrent == (unsigned int)-1; ++i)
        {
            if (pHandles[i].uiBits == Console_hPickRef.uiBits)
                uiCurrent = i;
        }
        if (uiCurrent < uiSize - 1)
            uiNext = uiCurrent + 1;
        hPicked = pHandles[uiNext];
        SetTargetREFR(hPicked);
    }
    return hPicked;
}
}   // namespace ns_Console_PickNextRef

// @f4 0x14125bde0  game/interface/menus/Console.cpp:1750
namespace ns_Console_CreateConsoleMenu {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern "C" uint8_t Console_bCreated;
extern "C" void* InterfaceStrings_QConsole();
extern "C" void UIMessageQueue_AddMessage(void* a, void* b, uint32_t c);

extern "C" void Console_CreateConsoleMenu()
{
    if (Console_bCreated != 0) {
        return;
    }
    void* rbx = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    void* rax = InterfaceStrings_QConsole();
    UIMessageQueue_AddMessage(rbx, rax, UIMT_SHOW);
    rbx = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    rax = InterfaceStrings_QConsole();
    UIMessageQueue_AddMessage(rbx, rax, UIMT_HIDE);
    Console_bCreated = 1;
}
}   // namespace ns_Console_CreateConsoleMenu

// @f4 0x14125be50  game/interface/menus/Console.cpp:1766
// Does nothing (an empty override or callback).
void Console_ToggleOpenConsoleToggles()
{
}

// @f4 0x14125be60  game/interface/menus/Console.cpp:698

// src: PC_PDB_2019 0x14125be60
extern "C" void ReadConsoleFiles(uint32_t unused);
extern "C" void MemoryManager_UpdateInitState(void* buffer, void* fence);
extern "C" void* MemoryManager_Allocate(void* buffer, uint64_t size, uint32_t align, bool zero);
extern "C" void* ScriptCompiler_ctor(void* self);
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager;
extern void* BSTSingletonSDMOpStaticBuffer_ConsoleHotkeyManager_QBuffer_cBuffer;
extern uint32_t cBuffer_8_Console;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;
extern void* Console_pCompiler;
extern uint8_t ConsoleHotkeyManager_vftable[];

void Console::InitSDM()
{
    ReadConsoleFiles(0);
    if (!BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager) {
        cBuffer_8_Console = 0xffffffff;
        BSTSingletonSDMOpStaticBuffer_ConsoleHotkeyManager_QBuffer_cBuffer = ConsoleHotkeyManager_vftable;
        BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager = &BSTSingletonSDMOpStaticBuffer_ConsoleHotkeyManager_QBuffer_cBuffer;
    }
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* p = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 1, 0, false);
    Console_pCompiler = p ? ScriptCompiler_ctor(p) : nullptr;
}


// @f4 0x14125bf00  game/interface/menus/Console.cpp:708
namespace ns_Console_KillSDM {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void ScriptCompiler_dtor(char*);
extern char ConsoleHotkeyManager_vftable[];
extern char* Console_pVMBridge;
extern char* Console_pCompiler;
extern char* BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Console_KillSDM()
{
    char* value1 = Console_pVMBridge;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*)>(value1))[3](value1);
    }
    char* value4 = BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager;
    if (value4 != 0) {
        *reinterpret_cast<char**>(value4) = ConsoleHotkeyManager_vftable;
        BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager = 0;
    }
    char* value5 = Console_pCompiler;
    if (value5 != 0) {
        ScriptCompiler_dtor(value5);
        int value7 = MemoryManager_Instance_uiinitFence;
        if (value7 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value5, false);
    }
}
}   // namespace ns_Console_KillSDM

// @f4 0x14125bf90  game/interface/menus/Console.cpp:721

extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager;
void BSInputEventQueue_StartInputProcessing(void*, void*);

void Console::ProcessHotkeyManagerInput()
{
    BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue, BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager);
}


// @f4 0x14125bfb0  game/interface/menus/Console.cpp:1812
namespace ns_Console_GetVMBridge {
extern void* Console_pVMBridge;

void* Console_GetVMBridge()
{
    return Console_pVMBridge;
}
}   // namespace ns_Console_GetVMBridge

// @f4 0x14125d6c0  game/ai/AIProcess.h:1380
namespace ns_Console_lambda_60711d3d_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Console_lambda_60711d3d_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Console_lambda_60711d3d_operator_call

// @f4 0x14125d6f0  game/ai/AIProcess.h:1395
namespace ns_Console_lambda_0b2bd252_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Console_lambda_0b2bd252_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Console_lambda_0b2bd252_operator_call

// @f4 0x14125d710  game/interface/menus/Console.cpp:111
namespace ns_GetNextWord {
bool BSStringUtilities_IsWhitespace(char c);

bool GetNextWord(const char** arpInput, char* apOutput, const char* apDelimiters, const char* apEnd, bool abSkipWhitespace)
{
    while (abSkipWhitespace && BSStringUtilities_IsWhitespace(**arpInput))
        ++*arpInput;
    const char* found = strpbrk(*arpInput, apDelimiters);
    if (apEnd && (apEnd < found || !found))
        found = apEnd;
    int length;
    if (found)
        length = (int)(found - *arpInput);
    else
        length = (int)strlen(*arpInput);
    int count = length > 0x3ff ? 0x3ff : (length < 0 ? 0 : length);
    int64_t n = count;
    strncpy_s(apOutput, n + 1, *arpInput, n);
    apOutput[n] = 0;
    *arpInput = found ? found + 1 : *arpInput + n;
    return found || count > 0;
}
}   // namespace ns_GetNextWord

// @f4 0x14125d850  game/interface/menus/Console.cpp:280
namespace ns_FindMacro_Console {
struct NamedEntry
{
    const char* name;
    std::aligned_storage<0x28, 8>::type entryData;

    const char* Name() const
    {
        return name ? name : "";
    }
};

extern NamedEntry* ConsoleMacroArray;
extern uint32_t ConsoleMacroArray_iSize;

uint32_t FindMacro_Console(const char* apMacro)
{
    uint32_t found = UINT32_MAX;
    const uint32_t count = ConsoleMacroArray_iSize;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        if (_stricmp(ConsoleMacroArray[index].Name(), apMacro) == 0)
            found = index;
    }
    return found;
}
}   // namespace ns_FindMacro_Console

// @f4 0x14125d8e0  game/interface/menus/Console.cpp:281
namespace ns_Console_lambda_bdaf523c_operator_call {
// Default comparison name when the record does not supply one.
extern char str_empty[];

bool Console_lambda_bdaf523c_operator_call(void* owner, const char** arMacro, const char* apMacro)
{
    const char* actual = *arMacro ? *arMacro : str_empty;
    return _stricmp(actual, apMacro) == 0;
}
}   // namespace ns_Console_lambda_bdaf523c_operator_call

// @f4 0x14125d910  game/interface/menus/Console.cpp:281
namespace ns_Console_lambda_bdaf523c_helper_func_cdecl {
extern char str_empty[];
extern void* imp_stricmp;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Console_lambda_bdaf523c_helper_func_cdecl(char* arMacro)
{
    char* value1 = *reinterpret_cast<char**>(arMacro);
    char* value2 = value1 != 0 ? value1 : str_empty;
    uint32_t result3 = reinterpret_cast<uint32_t (*)(char*)>(imp_stricmp)(value2);
    bool value4 = result3 == 0;
    return value4;
}
}   // namespace ns_Console_lambda_bdaf523c_helper_func_cdecl

// @f4 0x14125d950  game/interface/menus/Console.cpp:289
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FindMacro_bool {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14125d950 (function name, parameters)
// src: PDB 1.10.155 (ConsoleMacro and BSStringT layouts)

namespace
{

struct ConsoleMacroString
{
    const char* QString() const { return pString ? pString : ""; }

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class ConsoleMacro
{
public:
    const char* QMacro() const { return Macro.QString(); }
    bool QCommand() const { return bCommand; }

    ConsoleMacroString Macro;
    ConsoleMacroString Text;
    int32_t iArgumentCount;
    int32_t iLineCount;
    bool bCommand;
    bool bDefault;
};

template <class T, class TFunctor, class TAllocator, class TFind>
uint32_t Find(const BSTArray<T, TAllocator>& aArray, const TFind& aFind, uint32_t auiStartIndex, const TFunctor& aFunctor)
{
    uint32_t uiResult = static_cast<uint32_t>(-1);
    const uint32_t uiCount = aArray.size;
    for (uint32_t uiIndex = auiStartIndex; uiIndex < uiCount && uiResult == static_cast<uint32_t>(-1); ++uiIndex)
    {
        if (aFunctor(static_cast<const T*>(aArray.QBuffer())[uiIndex], aFind))
        {
            uiResult = uiIndex;
        }
    }
    return uiResult;
}

}

extern BSTArray<ConsoleMacro, BSTArrayHeapAllocator> ConsoleMacroArray;

namespace
{

// src: PC_PDB_2019 0x14125d950
unsigned int FindMacro(const char* apMacro, bool abFindCommands)
{
    return Find(ConsoleMacroArray, apMacro, 0, [&abFindCommands](const ConsoleMacro& arMacro, const char* apName) -> bool {
        return (abFindCommands || !arMacro.QCommand())
            ? (_stricmp(arMacro.QCommand() ? arMacro.QMacro() + 1 : arMacro.QMacro(), apName) == 0)
            : false;
    });
}

}
}   // namespace ns_FindMacro_bool
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14125da20  game/interface/menus/Console.cpp:290
namespace ns_Console_lambda_da4e898f_operator_call {
// src: PC_PDB_2019 0x14125da20
extern const char str_empty[];

// One console command entry: the command name, then a flag at +0x28 that says the
// stored name carries a one-character prefix.
struct ConsoleCommand {
    const char* pName;     // +0x00
    uint8_t unk_08[0x20];  // +0x08
    bool bPrefixed;        // +0x28
};

bool Console_lambda_da4e898f_operator_call(const bool* const* usePrefixPtr, const ConsoleCommand* arMacro, const char* apMacro) {
    return (!**usePrefixPtr && arMacro->bPrefixed)
        ? false
        : (arMacro->bPrefixed
            ? _stricmp((arMacro->pName ? arMacro->pName : str_empty) + 1, apMacro) == 0
            : _stricmp(arMacro->pName ? arMacro->pName : str_empty, apMacro) == 0);
}
}   // namespace ns_Console_lambda_da4e898f_operator_call

// @f4 0x14125daa0  game/interface/menus/Console.cpp:297
namespace ns_FindHotkey {
// Finds a console hotkey by its name, ignoring case, and answers its index in the hotkey array (-1 when there is none).
// Names from the PDB (src: PDB 1.10.155): FindHotkey, the ConsoleHotkey class and its members; the hotkey array is
// the global ConsoleHotkeyArray_2 (ConsoleHotkeyArray, src: PDB 1.10.155). The types are private stand-ins until include/
// has them; the string's empty fallback after CommonLibF4 BSString.h (BSStringT::c_str).

// BSStringT<char, -1, DynamicMemoryManagementPol> (src: PDB 1.10.155)
class BSString
{
public:
    const char* c_str() const { return data ? data : ""; }

    char*    data;
    uint16_t size;
    uint16_t capacity;
    uint8_t  unknown00C[0x4];
};

enum INPUT_DEVICE {};   // src: PDB 1.10.155

namespace {

// src: PDB 1.10.155 (class, member and method names)
class ConsoleHotkey
{
public:
    const char* QHotkey() const { return Hotkey.c_str(); }

    BSString     Hotkey;
    BSString     Command;
    INPUT_DEVICE eDevice;
    uint32_t     uiKey;
    uint32_t     uiFlags;
    bool         bDefault;
};

// BSTArray<ConsoleHotkey> (src: PDB 1.10.155); only what this function reads.
struct ConsoleHotkeyArray
{
    ConsoleHotkey& operator[](uint32_t index) { return static_cast<ConsoleHotkey*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

}

extern ConsoleHotkeyArray ConsoleHotkeyArray_2;   // ConsoleHotkeyArray (src: PDB 1.10.155)

namespace {

uint32_t FindHotkey(const char* apHotkey)
{
    uint32_t index = static_cast<uint32_t>(-1);
    uint32_t count = ConsoleHotkeyArray_2.base.size;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i)
    {
        if (_stricmp(ConsoleHotkeyArray_2[i].QHotkey(), apHotkey) == 0)
            index = i;
    }
    return index;
}

}
}   // namespace ns_FindHotkey

// @f4 0x14125db30  game/interface/menus/Console.cpp:298
namespace ns_Console_lambda_e1b042e3_operator_call {
struct Name
{
    const char* data;
};

// Case-insensitive comparison of a name (empty string when unset) against a C string.
bool Console_lambda_e1b042e3_operator_call(void* self, const Name* arHotkey, const char* apHotkey)
{
    const char* text = arHotkey->data ? arHotkey->data : "";
    return _stricmp(text, apHotkey) == 0;
}
}   // namespace ns_Console_lambda_e1b042e3_operator_call

// @f4 0x14125db60  game/interface/menus/Console.cpp:298
extern char str_empty[];
extern void* imp_stricmp;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool Console_lambda_e1b042e3_helper_func_cdecl(char* arHotkey)
{
    char* value1 = *reinterpret_cast<char**>(arHotkey);
    char* value2 = value1 != 0 ? value1 : str_empty;
    uint32_t result3 = reinterpret_cast<uint32_t (*)(char*)>(imp_stricmp)(value2);
    bool value4 = result3 == 0;
    return value4;
}

// @f4 0x14125e010  game/interface/menus/Console.cpp:357
namespace ns_ReadConsoleFile_2 {
extern uint8_t bUseConsoleHotkeys_uValue_str;        // console INI files are read at startup
extern const char* sConsoleNetworkPath_uValue_str;    // folder the user INI files live in
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;          // log the read result goes to
extern char str_Read_u_macros_hotkeys_from_console_INI_f;           // message written when the file was read

int BSResource_GetModulePath(char* path, uint32_t size);
int BSsprintf_char_uint64(char* buffer, uint32_t size, const char* format, ...);
int ReadConsoleFile(const char* path, bool flag);
void ConsoleLog_PrintLine(void* log, const char* format, ...);

inline bool IsNullOrEmpty(const char* text)
{
    return !text || !*text;
}

// Reads one console INI file: "<folder>/<name>" under the game folder, or the given path as it is.
void ReadConsoleFile_2(const char* apFileName, const char* apUserName, bool abDefault)
{
    if (!bUseConsoleHotkeys_uValue_str)
        return;
    if (!apFileName || !*apFileName)
        return;

    char pfileName[0x104];
    char ppath[0x104];
    BSResource_GetModulePath(ppath, 0x104);
    const char* folder = apUserName && *apUserName ? sConsoleNetworkPath_uValue_str : "";
    const char* relative = IsNullOrEmpty(apUserName) ? ppath : apUserName;
    BSsprintf_char_uint64(pfileName, 0x104, "%s%s/%s", folder, relative, apFileName);

    int count = ReadConsoleFile(pfileName, abDefault);
    if (!BSTSingletonSDMBase_pinstanceS_ConsoleLog)
        return;
    if (count)
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, &str_Read_u_macros_hotkeys_from_console_INI_f, count, pfileName);
    else
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Failed to read console INI file: %s", pfileName);
}
}   // namespace ns_ReadConsoleFile_2

// @f4 0x14125e120  game/interface/menus/Console.cpp:378
namespace ns_ReadConsoleFiles {
extern uint64_t sConsoleINIFile_uValue_str;
extern uint64_t sConsoleDefaultINIFile_uValue_str;
extern uint64_t ConsoleMacroArray;
extern uint32_t ConsoleMacroArray_iSize;
extern uint64_t ConsoleHotkeyArray_2;
extern uint32_t ConsoleHotkeyArray_iSize;
extern void ReadConsoleFile_2(uint64_t, uint64_t, uint8_t);
extern void ConsoleHotkey_dtor(uint64_t);
extern void ConsoleMacro_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern uint64_t BSStringUtilities_IsWhitespace(uint64_t);

void ReadConsoleFiles(uint8_t *apUserName)
{
  char value1;
  uint64_t value2;
  int64_t value3;

  if (ConsoleMacroArray != 0) {
    if (ConsoleMacroArray_iSize != 0) {
      value2 = (uint64_t)ConsoleMacroArray_iSize;
      value3 = ConsoleMacroArray;
      do {
        ConsoleMacro_dtor((uint64_t)(value3));
        value3 = value3 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(&ConsoleMacroArray));
    ConsoleMacroArray_iSize = 0;
  }
  if (ConsoleHotkeyArray_2 != 0) {
    if (ConsoleHotkeyArray_iSize != 0) {
      value2 = (uint64_t)ConsoleHotkeyArray_iSize;
      value3 = ConsoleHotkeyArray_2;
      do {
        ConsoleHotkey_dtor((uint64_t)(value3));
        value3 = value3 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(&ConsoleHotkeyArray_2));
    ConsoleHotkeyArray_iSize = 0;
  }
  while ((apUserName != (uint8_t *)0x0 && (value1 = (char)BSStringUtilities_IsWhitespace((uint64_t)(*apUserName)), value1 != '\0'))) {
    apUserName = apUserName + 1;
  }
  ReadConsoleFile_2((uint64_t)(sConsoleDefaultINIFile_uValue_str), (uint64_t)(apUserName), (uint8_t)(1));
  ReadConsoleFile_2((uint64_t)(sConsoleINIFile_uValue_str), (uint64_t)(apUserName), (uint8_t)(0));
  return;
}
}   // namespace ns_ReadConsoleFiles

// @f4 0x14125e210  game/interface/menus/Console.cpp:393
namespace ns_WriteConsoleFile {
struct BSFile;
struct FileMethods {
  void (*destroy)(BSFile *);
  bool (*good)(BSFile *);
  void (*streamMethods[4])();
  size_t (*write)(BSFile *, const void *, size_t);
};
struct BSFile {
  FileMethods *methods;
  size_t position;
  char streamState[0x1a0];
  void write(const char *data, size_t len) {
    position += methods->write(this, data, len);
  }
  void print(const char *text) { write(text, strlen(text)); }
};
extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern void BSFile_ctor_char(BSFile *, const char *, unsigned, size_t, bool);
extern bool BSFile_Open(BSFile *, size_t, unsigned);
extern void BSFile_dtor(BSFile *);
template <class T> struct ConsoleList : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned i) const {
    return static_cast<const T *>(data)[i];
  }
};
struct ConsoleString {
  const char *text;
  unsigned short length, capacity;
  const char *c_str() const { return text ? text : ""; }
};
struct ConsoleMacro {
  ConsoleString name;
  ConsoleString value;
  char inputState[9];
  bool hidden;
};
struct ConsoleHotkey {
  ConsoleString name;
  ConsoleString value;
  char inputState[12];
  bool hidden;
};
extern ConsoleList<ConsoleMacro> ConsoleMacroArray;
extern ConsoleList<ConsoleHotkey> ConsoleHotkeyArray_2;
extern const char str_Macros[sizeof("[Macros]\r\n")];
extern const char str_Hotkeys[sizeof("[Hotkeys]\r\n")];
// src: console macro and hotkey INI section names
void WriteConsoleFile(const char *apFileName) {
  char pfileName[260];
  FormatTextBuffer(pfileName, sizeof(pfileName), "%s", apFileName);
  BSFile consoleFile;
  BSFile_ctor_char(&consoleFile, pfileName, 1, 10240, false);
  if (consoleFile.methods->good(&consoleFile) && BSFile_Open(&consoleFile, 0, 0)) {
    if (ConsoleMacroArray.size) {
      char pheader[sizeof(str_Macros)];
      memcpy(pheader, str_Macros, sizeof(pheader));
      consoleFile.print(pheader);
      for (unsigned i = 0; i < ConsoleMacroArray.size; ++i) {

        if (!ConsoleMacroArray[i].hidden) {
          char pline[1024];
          FormatTextBuffer(pline, sizeof(pline), "%s=%s\r\n",
                           ConsoleMacroArray[i].name.c_str(),
                           ConsoleMacroArray[i].value.c_str());
          consoleFile.print(pline);
        }
      }
      consoleFile.write("\r\n", 2);
    }
    if (ConsoleHotkeyArray_2.size) {
      char pheader[sizeof(str_Hotkeys)];
      memcpy(pheader, str_Hotkeys, sizeof(pheader));
      consoleFile.print(pheader);
      for (unsigned i = 0; i < ConsoleHotkeyArray_2.size; ++i) {

        if (!ConsoleHotkeyArray_2[i].hidden) {
          char pline[1024];
          FormatTextBuffer(pline, sizeof(pline), "%s=%s\r\n",
                           ConsoleHotkeyArray_2[i].name.c_str(),
                           ConsoleHotkeyArray_2[i].value.c_str());
          consoleFile.print(pline);
        }
      }
      consoleFile.write("\r\n", 2);
    }
  }
  BSFile_dtor(&consoleFile);
}
}   // namespace ns_WriteConsoleFile

// @f4 0x14125e510  game/interface/menus/Console.cpp:446
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ProcessMacros {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PC_PDB_2019 0x14125e510 (`anonymous namespace'::ProcessMacros, Game/Interface/Menus/Console.cpp)
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringUtilities {
bool IsWhitespace(char acChar);
}

// The heap string the macro table stores (layout of BSStringT<char,-1,DynamicMemoryManagementPol>).
// src: PC_PDB_2019 class layout BSStringT<char,-1,DynamicMemoryManagementPol>
class ConsoleMacroString {
public:
    const char* QString() const { return pString ? pString : ""; }

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace {

// src: PC_PDB_2019 class layout `anonymous-namespace'::ConsoleMacro
class ConsoleMacro {
public:
    ConsoleMacroString Macro;
    ConsoleMacroString Text;
    int iArgumentCount;
    int iLineCount;
    bool bCommand;
    bool bDefault;
};

}

extern const char* pConsoleWordDelimiters;                                   // pConsoleWordDelimiters
extern BSTArray<ConsoleMacro, BSTArrayHeapAllocator> ConsoleMacroArray; // the console's macro table

// Index of the first item from aiStartIndex on that the functor accepts, or 0xffffffff.
// src: PC_PDB_2019 0x1412603d0 (Find, bscore/bstarrayalg.h)
template <class T, class Functor, class Allocator, class Value>
inline unsigned int Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, unsigned int aiStartIndex,
                         const Functor& arFunctor)
{
    unsigned int uiIndex = 0xffffffff;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = aiStartIndex; i < uiSize && uiIndex == 0xffffffff; ++i) {
        if (arFunctor(static_cast<const T*>(arArray.QBuffer())[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}

// Copies the next word of the input (up to a delimiter, or apEnd) into apOutput and moves the input past it.
// src: PC_PDB_2019 0x14125d710 (`anonymous namespace'::GetNextWord)
// @f4-second-body 0x14125d710
uint8_t GetNextWord(const char*& arpInput, char* apOutput, const char* apDelimiters, const char* apEnd, bool abSkipWhitespace)
{
    while (abSkipWhitespace && BSStringUtilities::IsWhitespace(*arpInput))
        ++arpInput;
    const char* pDelimiter = strpbrk(arpInput, apDelimiters);
    if (apEnd && (apEnd < pDelimiter || !pDelimiter))
        pDelimiter = apEnd;
    int iLength = pDelimiter ? static_cast<int>(pDelimiter - arpInput) : static_cast<int>(strlen(arpInput));
    iLength = iLength > 1023 ? 1023 : (iLength < 0 ? 0 : iLength);
    size_t uiLength = iLength;
    strncpy_s(apOutput, uiLength + 1, arpInput, uiLength);
    apOutput[uiLength] = '\0';
    arpInput = pDelimiter ? pDelimiter + 1 : arpInput + uiLength;
    return pDelimiter || iLength > 0;
}

// Index of the macro named apMacro; command macros (stored with a prefix character) only when abFindCommands.
// src: PC_PDB_2019 0x14125d950 (`anonymous namespace'::FindMacro)
// @f4-second-body 0x14125d950
unsigned int FindMacro_bool(const char* apMacro, bool abFindCommands)
{
    return Find(ConsoleMacroArray, apMacro, 0, [&abFindCommands](const ConsoleMacro& arMacro, const char* apName) -> bool {
        return (!abFindCommands && arMacro.bCommand)
            ? false
            : _stricmp(arMacro.bCommand ? arMacro.Macro.QString() + 1 : arMacro.Macro.QString(), apName) == 0;
    });
}

namespace {

// True for a null or empty string.
inline bool IsEmpty(const char* apString)
{
    return !apString || !*apString;
}

}

// Expands the console macros in the input line into the output buffer; returns how many it expanded.
// src: PC_PDB_2019 0x14125e510
unsigned int ProcessMacros(const char* apInput, char* apOutput, unsigned int auiOutputSize)
{
    char pword[1024];
    unsigned int uiCount = 0;
    const char* pPrevious = NULL;
    const char* pObjectStart = apInput;
    const char* pStatementStart = apInput;
    while (GetNextWord(apInput, pword, pConsoleWordDelimiters, NULL, true)) {
        unsigned int uiMacro =
            FindMacro_bool(pword, !pPrevious || pPrevious[-1] == ';' || _strnicmp(pStatementStart, "ForEachRef[", 11) == 0);
        if (uiMacro < 0xffffffff) {
            const ConsoleMacro& kMacro = static_cast<const ConsoleMacro*>(ConsoleMacroArray.QBuffer())[uiMacro];
            char macroText[1024];
            memset(macroText, 0, sizeof(macroText));
            if (kMacro.iLineCount > 1 && pPrevious && pPrevious[-1] == '.') {
                // Every line of the macro is applied to the object named before the dot.
                char pobject[1024];
                memset(pobject, 0, sizeof(pobject));
                strncpy_s(pobject, pPrevious - pObjectStart + 1, pObjectStart, pPrevious - pObjectStart);
                const char* pLine = kMacro.Text.QString();
                while (GetNextWord(pLine, pword, ";", NULL, true)) {
                    strcat_s(macroText, sizeof(macroText), pword);
                    strcat_s(macroText, sizeof(macroText), IsEmpty(pLine) ? "" : ";");
                    strcat_s(macroText, sizeof(macroText), IsEmpty(pLine) ? "" : pobject);
                }
            } else {
                strcpy_s(macroText, sizeof(macroText), kMacro.Text.QString());
            }

            if (kMacro.iArgumentCount > 0) {
                // The arguments follow the macro name up to the end of the statement.
                char parguments[9][1024];
                memset(parguments, 0, sizeof(parguments));
                const char* pEnd = strchr(apInput - 1, ';');
                for (int i = 0; i < kMacro.iArgumentCount; ++i)
                    GetNextWord(apInput, parguments[i], " ;", pEnd, true);

                // Each %N in the text is replaced by argument N, or by its =(default).
                const char* pText = macroText;
                while (GetNextWord(pText, pword, "%", NULL, false)) {
                    int iArgument = IsEmpty(pText) ? 0 : *pText++ - '0';
                    strcat_s(apOutput, auiOutputSize, pword);
                    if (pText[0] != '=' || pText[1] != '(' || !GetNextWord(pText += 2, pword, ")", NULL, true))
                        pword[0] = '\0';
                    strcat_s(apOutput, auiOutputSize,
                             (iArgument >= 1 && iArgument <= 9 && !IsEmpty(parguments[iArgument - 1])) ? parguments[iArgument - 1] : pword);
                }
            } else {
                strcat_s(apOutput, auiOutputSize, macroText);
            }
            ++uiCount;
        } else {
            strcat_s(apOutput, auiOutputSize, pword);
        }

        // Copy the delimiter that ended the word, unless the input ended without one.
        strncat_s(apOutput, auiOutputSize,
                  (IsEmpty(apInput) && !strchr(pConsoleWordDelimiters, apInput[-1])) ? apInput : apInput - 1, 1);
        pObjectStart = pPrevious ? pPrevious : pObjectStart;
        if (pPrevious && apInput[-1] == ';')
            pStatementStart = apInput;
        pPrevious = apInput;
    }
    return uiCount;
}
}   // namespace ns_ProcessMacros
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14125f560  game/interface/menus/Console.cpp:855
namespace ns_Console_lambda_059ee313_operator_call {
enum COMPILER_NAME
{
    kDefaultCompiler = 0,
    kSystemWindowCompiler = 1
};

class ScriptCompiler;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

struct ScriptVariableData
{
    unsigned int uiID;      // meaning reasoned
    float fValue;           // +0x04
};

struct ScriptVariable
{
    ScriptVariableData* pData;
};

class ScriptLocals
{
public:
    unsigned char pad00[0x18];
    ScriptVariable* pFirstVariable;   // +0x18
};

class Script
{
public:
    bool RunPartialScript(COMPILER_NAME aeCompiler, TESObjectREFR* apThisObj, ScriptLocals* apLocals);
    bool CompileAndRun(ScriptCompiler* apCompiler, COMPILER_NAME aeCompiler, TESObjectREFR* apThisObj);

    unsigned char pad00[0x38];
    const char* pText;      // +0x38
    unsigned char pad40[0x40];
};

struct ConsoleScripts
{
    Script kRunScript;          // +0x00
    Script kConditionScript;    // +0x80
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;    // PlayerCharacter singleton reference
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;       // BSTSingletonSDM<ConsoleLog>::pinstanceS
extern ScriptCompiler* Console_pCompiler;   // the console's script compiler
extern const char str_s_08X_s[];      // "%s (%08X): %s"

// <lambda_059ee31355b11eccdb860613ab8860e8>
struct RunOnReferenceLambda
{
    BSContainer::ForEachResult Console_lambda_059ee313_operator_call(TESObjectREFR* apRef) const;

    ConsoleScripts& kScripts;
    ScriptLocals*& pLocals;
    const char* pCommandText;
};

// <lambda_059ee31355b11eccdb860613ab8860e8>::operator()
BSContainer::ForEachResult RunOnReferenceLambda::Console_lambda_059ee313_operator_call(TESObjectREFR* apRef) const
{
    if (apRef != TESObjectREFR_pPlayerRefr)
    {
        Script& kCondition = kScripts.kConditionScript;
        if (kCondition.pText && (unsigned int)strlen(kCondition.pText))
        {
            if (!kCondition.RunPartialScript(kDefaultCompiler, apRef, pLocals))
                return BSContainer::kContinue;
            ScriptVariable* pVariable = pLocals->pFirstVariable;
            if (!pVariable || !pVariable->pData || pVariable->pData->fValue <= 0.0f)
                return BSContainer::kContinue;
        }
        unsigned int uiFormID = apRef->iFormID;
        ConsoleLog* pLog = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        pLog->PrintLine(str_s_08X_s, apRef->GetFormEditorID(), uiFormID, pCommandText);
        kScripts.kRunScript.CompileAndRun(Console_pCompiler, kSystemWindowCompiler, apRef);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Console_lambda_059ee313_operator_call

// @f4 0x14125f680  game/interface/menus/Console.cpp:1591
namespace ns_Console_lambda_02321fea_operator_call {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char str_empty[];
extern const char str_empty_24[];

class TESForm {
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual void v32();
    virtual void v33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFullName();

    uint8_t unk08[0xc];
    uint32_t formID;
};

struct NameList;
void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(NameList* list, const char* text);

struct FormNameCollector {
    uint32_t Console_lambda_02321fea_operator_call(TESForm* form);

    bool* first;
    NameList* names;
};

// Appends "name (id)" to the list, separating entries after the first.
uint32_t FormNameCollector::Console_lambda_02321fea_operator_call(TESForm* apForm) {
    if (apForm) {
        uint32_t formID = apForm->formID;
        const char* name = apForm->GetFullName();
        char ptemp[0x104];
        FormatTextBuffer(ptemp, sizeof(ptemp), "%s%s (%08X)", *first ? str_empty : str_empty_24, name, formID);
        BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(names, ptemp);
        *first = false;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Console_lambda_02321fea_operator_call

// @f4 0x14125f710  game/interface/menus/Console.cpp:1722
namespace ns_Console_lambda_8a87c8c0_operator_call {
struct Object;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
    uint8_t pad1b[0x5];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);

unsigned char Console_lambda_8a87c8c0_operator_call(void* apArg1, void* ahRef, void* apArg3)
{
    Object* spref;
    NiRefObject* sub;
    long result2;
    spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &spref);
    unsigned char value3;
    if (spref != 0)
    {
        if ((spref->m1a == 0x41 ? spref : 0) == 0)
        {
            goto L_35;
        }
        value3 = 0;
    }
    else
    {
        L_35: ;
        value3 = 1;
    }
    if (spref != 0)
    {
        sub = (NiRefObject*)&spref->m20;
        result2 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
    return value3;
}
}   // namespace ns_Console_lambda_8a87c8c0_operator_call

// @f4 0x14125f780  game/interface/menus/Console.cpp:1722
namespace ns_Console_lambda_8a87c8c0_helper_func_cdecl {
struct Object;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
    uint8_t pad1b[0x5];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);

unsigned char Console_lambda_8a87c8c0_helper_func_cdecl(void* ahRef, void* apArg2)
{
    Object* tmp;
    NiRefObject* sub;
    long result2;
    void* result3;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &tmp);
    unsigned char value3;
    if (tmp != 0)
    {
        if ((tmp->m1a == 0x41 ? tmp : 0) == 0)
        {
            goto L_32;
        }
        value3 = 0;
    }
    else
    {
        L_32: ;
        value3 = 1;
    }
    if (tmp != 0)
    {
        sub = (NiRefObject*)&tmp->m20;
        result2 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result2 - 1) & 0x3ff) == 0)
        {
            result3 = sub->DeleteThis();
        }
    }
    return value3;
}
}   // namespace ns_Console_lambda_8a87c8c0_helper_func_cdecl

// @f4 0x14125f810  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Console_lambda_3a4036d5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool Console_lambda_3a4036d5_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Console_lambda_3a4036d5_operator_call

// @f4 0x14125f890  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Console_lambda_ae3901e2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool Console_lambda_ae3901e2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Console_lambda_ae3901e2_operator_call

// @f4 0x14125f920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Console_lambda_89f8948f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Console_lambda_89f8948f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Console_lambda_89f8948f_operator_call

// @f4 0x14125f970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Console_lambda_89f8948f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Console_lambda_89f8948f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Console_lambda_89f8948f_helper_func_cdecl

// @f4 0x14125f9f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Console_lambda_f21365fe_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Console_lambda_f21365fe_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Console_lambda_f21365fe_operator_call

// @f4 0x14125fa10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Console_lambda_f21365fe_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool Console_lambda_f21365fe_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Console_lambda_f21365fe_helper_func_cdecl

// @f4 0x14125fac0  game/ai/AIProcess.h:1441
namespace ns_Console_lambda_94d05c44_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int Console_lambda_94d05c44_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Console_lambda_94d05c44_operator_call

// @f4 0x14125fb00  game/ai/AIProcess.h:1453
namespace ns_Console_lambda_31c0e77e_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Console_lambda_31c0e77e_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_Console_lambda_31c0e77e_operator_call

// @f4 0x14125fb40  game/ai/AIProcess.h:1441
namespace ns_Console_lambda_be43f16e_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t Console_lambda_be43f16e_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_Console_lambda_be43f16e_operator_call

// @f4 0x14125fb80  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_18d7ce68 {
// src: PC_PDB_2019 0x14125fe00

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_lambda_18d7ce68

// @f4 0x14125fcc0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_56de112c {
// src: PC_PDB_2019 0x14125fe00

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_lambda_56de112c

// @f4 0x14125fe00  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_d8c81905 {
// src: PC_PDB_2019 0x14125fe00

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_lambda_d8c81905

// @f4 0x14125ff40  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_6eb8d344 {
// src: PC_PDB_2019 0x14125ff40

namespace {
	struct ConsoleMacro {
		const char* pcName;
		void* unk08;
		void* unk10;
		void* unk18;
		void* unk20;
		void* unk28;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct MacroNameFunctor {
	static const char* GetName(const ConsoleMacro& arMacro)
	{
		const char* pcName = arMacro.pcName;
		if (!pcName)
			pcName = "";
		return pcName;
	}

	int operator()(const ConsoleMacro& arLeft, const ConsoleMacro& arRight) const
	{
		return _stricmp(GetName(arLeft), GetName(arRight));
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<ConsoleMacro, MacroNameFunctor, BSTArrayHeapAllocator>(BSTArray<ConsoleMacro, BSTArrayHeapAllocator>&, const MacroNameFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_lambda_6eb8d344

// @f4 0x141260080  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_18d7ce68 {
unsigned int ArrayPartitionRecursive_lambda_18d7ce68(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_18d7ce68(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_lambda_18d7ce68(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_18d7ce68(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_18d7ce68

// @f4 0x141260110  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_56de112c {
unsigned int ArrayPartitionRecursive_lambda_56de112c(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_56de112c(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_lambda_56de112c(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_56de112c(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_56de112c

// @f4 0x1412601a0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_d8c81905 {
unsigned int ArrayPartitionRecursive_lambda_d8c81905(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_d8c81905(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_lambda_d8c81905(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_d8c81905(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_d8c81905

// @f4 0x141260230  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_lambda_6eb8d344 {
unsigned int ArrayPartitionRecursive_lambda_6eb8d344(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_6eb8d344(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_lambda_6eb8d344(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_6eb8d344(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_lambda_6eb8d344

// @f4 0x1412602c0  bscore/bstarrayalg.h:197
namespace ns_Find_ConsoleHotkey_lambda_e1b042e3_BSTArrayHeapAllocator_char {
// BSTArray<ConsoleHotkey,BSTArrayHeapAllocator>::Find  // src: PC_PDB_2019 0x1412602c0

// A heap string: the character buffer and its two lengths.  src: PDB 1.10.155
struct BSString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// One bindable console key.  src: PDB 1.10.155
struct ConsoleHotkey {
    BSString Hotkey;   // 0x00
    BSString Command;  // 0x10
    int32_t eDevice;   // 0x20
    uint32_t uiKey;    // 0x24
    uint32_t uiFlags;  // 0x28
    bool bDefault;     // 0x2c
};

// The typed dynamic array over the shared allocator and size bookkeeping.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(data)[index];
    }
};


unsigned int Find_ConsoleHotkey_lambda_e1b042e3_BSTArrayHeapAllocator_char(const BSTArray<ConsoleHotkey>& arArray, const char* const& arValue, uint32_t aiStartIndex)
{
    uint32_t iSize = arArray.size;
    int index = -1;
    uint32_t i = aiStartIndex;

    if (i >= iSize)
        goto done;
    const ConsoleHotkey* pBuffer;
scan:
    if (index != -1)
        goto done;
    pBuffer = static_cast<const ConsoleHotkey*>(arArray.data);
    const char* pValue = arValue;
    if (_stricmp(pBuffer[i].Hotkey.pString ? pBuffer[i].Hotkey.pString : "", pValue) == 0)
        index = (int)i;
    ++i;
    if (i < iSize)
        goto scan;
done:
    return index;
}
}   // namespace ns_Find_ConsoleHotkey_lambda_e1b042e3_BSTArrayHeapAllocator_char

// @f4 0x141260350  bscore/bstarrayalg.h:197
namespace ns_Find_ConsoleHotkey_lambda_678e5328_BSTArrayHeapAllocator_int {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

struct Object
{
    Item* items;
    uint64_t unk08;
    uint32_t size;
};

struct Key
{
    uint32_t value;
};

struct First
{
    uint32_t value;
};

struct Deep
{
    uint64_t unk00;
    uint32_t value;
};

struct Mid
{
    Deep* deep;
};

struct Outer
{
    First* first;
    Mid* mid;
};

uint32_t Find_ConsoleHotkey_lambda_678e5328_BSTArrayHeapAllocator_int(Object* arArray, const Key* arValue, uint32_t aiStartIndex, const Outer* arFunctor)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t size = arArray->size;
    uint32_t index = aiStartIndex;

    while (index < size && found == 0xFFFFFFFF)
    {
        const Item* item = &arArray->items[index];
        if (item->unk24 == arValue->value &&
            item->unk28 == arFunctor->first->value &&
            item->unk20 == arFunctor->mid->deep->value)
        {
            found = index;
        }
        ++index;
    }

    return found;
}
}   // namespace ns_Find_ConsoleHotkey_lambda_678e5328_BSTArrayHeapAllocator_int

// @f4 0x1412603d0  bscore/bstarrayalg.h:197
namespace ns_Find_ConsoleMacro_lambda_da4e898f_BSTArrayHeapAllocator_char {
struct BSFixedString {
    const char* data;
    const char* c_str() const { return data ? data : ""; }
};

struct ConsoleMacro {
    BSFixedString name;
    uint8_t pad08[0x20];
    bool bPrefixed;
    uint8_t pad29[7];
};

struct MacroCompare {
    const bool& bIncludePrefixed;
    bool operator()(const ConsoleMacro& m, const char* v) const
    {
        return (bIncludePrefixed || !m.bPrefixed) ? _stricmp(m.bPrefixed ? m.name.c_str() + 1 : m.name.c_str(), v) == 0 : false;
    }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t i) const { return ((const T*)data)[i]; }
};

// src: PC_PDB_2019 0x1412603d0
unsigned int Find_ConsoleMacro_lambda_da4e898f_BSTArrayHeapAllocator_char(const BSTArray<ConsoleMacro>& arArray, const char* const& arValue, unsigned int aiStartIndex, const MacroCompare& arFunctor)
{
    unsigned int uiIndex = (unsigned int)-1;
    const unsigned int uiSize = arArray.GetSize();
    for (unsigned int i = aiStartIndex; i < uiSize && uiIndex == (unsigned int)-1; ++i) {
        if (arFunctor(arArray[i], arValue))
            uiIndex = i;
    }
    return uiIndex;
}
}   // namespace ns_Find_ConsoleMacro_lambda_da4e898f_BSTArrayHeapAllocator_char

// @f4 0x1412604a0  bscore/bstarrayalg.h:197
namespace ns_Find_ConsoleMacro_lambda_bdaf523c_BSTArrayHeapAllocator_char {
// src: PC_PDB_2019 0x1412604a0

namespace {

struct ConsoleMacro {
    char const* name;
    unsigned char pad[0x28];
};

struct FindFunctor {
    bool operator()(ConsoleMacro const& macro, char const* const& value) const {
        char const* const v = value;
        char const* n = macro.name;
        return !_stricmp(n ? n : "", v);
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
};

} // namespace

unsigned int Find_ConsoleMacro_lambda_bdaf523c_BSTArrayHeapAllocator_char(BSTArray<ConsoleMacro, BSTArrayHeapAllocator> const& arArray,
                           char const* const& arValue,
                           unsigned int aiStartIndex,
                           FindFunctor const& arFunctor)
{
    unsigned int count = arArray.size;
    unsigned int result = -1;
    unsigned int i = aiStartIndex;
    if (i < count)
    {
        do
        {
            if (result != -1)
                break;
            ConsoleMacro const& m = ((ConsoleMacro const*)arArray.data)[i];
            if (arFunctor(m, arValue))
                result = i;
            ++i;
        } while (i < count);
    }
    return result;
}
}   // namespace ns_Find_ConsoleMacro_lambda_bdaf523c_BSTArrayHeapAllocator_char

// @f4 0x141260530  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_Console {

template <uint32_t Bits, uint32_t Index>
struct BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Base>
struct BSPointerHandle : public Base {
    bool operator>(const BSPointerHandle& o) const { return this->handle > o.handle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;


template <>
class BSTArray<RefHandle, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// src: PC_PDB_2019 0x141260530
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor);

template <>
uint32_t FindFirstGreaterEqualSorted<RefHandle, ArrayQuickSortFunctor<RefHandle>, BSTArrayHeapAllocator, RefHandle>(const BSTArray<RefHandle, BSTArrayHeapAllocator>& arArray, const RefHandle& arValue, const ArrayQuickSortFunctor<RefHandle>& arFunctor)
{
    int32_t found = -1;
    int32_t low = 0;
    if (arArray.size) {
        int32_t high = arArray.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            const RefHandle& item = static_cast<const RefHandle*>(arArray.data)[mid];
            int32_t order = arFunctor(arValue, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_Console

// @f4 0x1412605b0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayQuickSortFunctor_bool {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1412605b0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

template <int IndexBits, int GenerationBits>
struct BSUntypedPointerHandle {
    uint32_t handle;
};
template <class T, class Handle>
struct BSPointerHandle : Handle {
    bool operator>(const BSPointerHandle& other) const { return handle > other.handle; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayQuickSortFunctor_bool

// @f4 0x141260650  bscore/BSTArray.h:700
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_lambda_02321fea {
// src: PC_PDB_2019 0x141260650
// BSTArray<TESForm*, BSTArrayHeapAllocator>::ForEach<lambda> (Game/Interface/Menus/Console.cpp): appends
// "<name> (<form id>)" for every form of the array to a console string, comma separated.

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>)
template <class T, int N, class Pol>
class BSStringT : public Pol
{
public:
    BSStringT& operator+=(const T* apString);
};

// The lambda's captures: the "first entry" flag and the string being built, both by reference.
struct ConsoleFormListAppender
{
    bool& bFirst;                                                  // 00
    BSStringT<char, -1, DynamicMemoryManagementPol>& sResult;      // 08

    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (apForm)
        {
            unsigned int iFormID = apForm->iFormID;
            char buffer[260];
            FormatTextBuffer(buffer, sizeof(buffer), "%s%s (%08X)", bFirst ? "" : ", ",
                apForm->GetFormEditorID(), iFormID);
            sResult += buffer;
            bFirst = false;
        }
        return BSContainer::kContinue;
    }

private:
    ConsoleFormListAppender& operator=(const ConsoleFormListAppender&);
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data;
        return p;
    }

    T* end() const
    {
        T* p = 0;
        if (this->size)
            p = (T*)this->data + this->size;
        return p;
    }

    // ForEach<lambda> for the console's form list
    BSContainer::ForEachResult BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_lambda_02321fea(const ConsoleFormListAppender& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it)
        {
            if (functor(*it) != BSContainer::kContinue)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

template BSContainer::ForEachResult BSTArray<TESForm*, BSTArrayHeapAllocator>::BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_lambda_02321fea(
    const ConsoleFormListAppender& aFunctor) const;
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_lambda_02321fea

// @f4 0x141260730  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_059ee313 {
class TESFileArray;

struct GridCellArray
{
    void* field_00;
    void* field_08;
    unsigned int iDimension;
};

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_lambda_059ee313(TESObjectCELL* entry, void* target);

int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_059ee313(GridCellArray* grid, void** arFunctor, TESObjectCELL* apStartCell)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->iDimension && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->iDimension && ok == 1; ++y)
        {
            TESObjectCELL* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != entry)
                        continue;
                    apStartCell = 0;
                }
                ok = TESObjectCELL_ForEachReference_lambda_059ee313(entry, *arFunctor);
            }
        }
    }
    return ok;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_059ee313

// @f4 0x1412607e0  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_059ee313 {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell


struct ForEachReferenceFunc {
    void* pLambda;
};

struct TES {
    char pad[0x18];
    GridCellArray* pGridCellA;
    int ForEachLoadedCell(ForEachReferenceFunc& arFunc);
};

extern "C" void* tes_2;
extern "C" int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_059ee313(void* apGrid, ForEachReferenceFunc& arFunc);
extern "C" TESObjectCELL* TES_GetSkyCell(const TES* apTES);
extern "C" int TESObjectCELL_ForEachReference_lambda_059ee313(TESObjectCELL* apCell, ForEachReferenceFunc aFunc);

int TES::ForEachLoadedCell(ForEachReferenceFunc& arFunc) {
    int iResult;
    TESObjectCELL* pInterior = *(TESObjectCELL**)((char*)tes_2 + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_lambda_059ee313(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_059ee313(pGridCellA, arFunc);
        if (iResult == 1) {
            TESObjectCELL* pSky = TES_GetSkyCell(this);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_lambda_059ee313(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_059ee313

// @f4 0x141260870  shared/fileio/TES.h:728
namespace ns_TES_ForEachLoadedReference_lambda_059ee313 {
struct GridDistantArray;
struct NiDirectionalLight;
class lambda_059ee31355b11eccdb860613ab8860e8;
typedef lambda_059ee31355b11eccdb860613ab8860e8 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_059ee313(const ForEachReferenceFunc<LoadedRefFunc>& func);
};


class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_lambda_059ee313(const lambda_059ee31355b11eccdb860613ab8860e8& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x141260870
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_059ee313(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_lambda_059ee313(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_lambda_059ee313(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_lambda_059ee313

// @f4 0x141260900  shared/extradata/ExtraDataObjects.h:2650
namespace ns_ExtraPromotedRef_ForEachOwner_lambda_02321fea {
extern "C" {
extern BSSpinLock ExtraPromotedRef_Lock;
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
void BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_lambda_02321fea(void* sub, void* arg);
}

struct AutoLock {
    BSSpinLock* lock;
    AutoLock(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~AutoLock() {
        uint32_t old = lock->lockCount;
        uint32_t next = old - 1;
        if (next == 0) {
            lock->owningThread = next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
};

struct LockedUpdater {
    uint8_t pad00[0x18];
    uint8_t sub[8];

    void UpdateLocked(void* arg);
};

// Acquires global spin-lock and updates member subobject via BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_lambda_02321fea.
// src: reasoned name
void LockedUpdater::UpdateLocked(void* arFunc) {
    AutoLock guard(&ExtraPromotedRef_Lock);
    BSTArray_TESForm_BSTArrayHeapAllocator_ForEach_lambda_02321fea(sub, arFunc);
}
}   // namespace ns_ExtraPromotedRef_ForEachOwner_lambda_02321fea

// @f4 0x141260970  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_lambda_059ee313 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock
int Console_lambda_059ee313_operator_call(void* context, void* item) throw();

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct TESObjectCELL
{
    char pad0[0x70];
    void** ReferencesA_pBuffer;               // 0x70
    char pad78[8];
    int ReferencesA_iSize;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0

    int TESObjectCELL_ForEachReference_lambda_059ee313(void* context);
};

int TESObjectCELL::TESObjectCELL_ForEachReference_lambda_059ee313(void* aFunc)
{
    BSAutoLock guard(&lock);
    int result = 1;
    for (int i = ReferencesA_iSize - 1; i >= 0; --i)
    {
        if (result != 1) break;
        void* item = ReferencesA_pBuffer[i];
        result = Console_lambda_059ee313_operator_call(aFunc, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_059ee313

// @f4 0x141260a10  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_ConsoleHotkey_lambda_18d7ce68_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_lambda_18d7ce68(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_18d7ce68(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_ConsoleHotkey_lambda_18d7ce68_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_18d7ce68(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_18d7ce68(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_lambda_18d7ce68(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_ConsoleHotkey_lambda_18d7ce68_BSTArrayHeapAllocator

// @f4 0x141260a90  bscore/bstarrayalg.inl:99
uint32_t ArrayPartitionRecursive_lambda_56de112c(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_56de112c(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_ConsoleHotkey_lambda_56de112c_BSTArrayHeapAllocator(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_56de112c(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_56de112c(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_lambda_56de112c(list, key, found + 1, last);
            }
        }
    }
}

// @f4 0x141260b10  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_ConsoleMacro_lambda_d8c81905_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_lambda_d8c81905(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_d8c81905(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_ConsoleMacro_lambda_d8c81905_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_d8c81905(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_d8c81905(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_lambda_d8c81905(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_ConsoleMacro_lambda_d8c81905_BSTArrayHeapAllocator

// @f4 0x141260b90  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_ConsoleMacro_lambda_6eb8d344_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_lambda_6eb8d344(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_6eb8d344(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_ConsoleMacro_lambda_6eb8d344_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_6eb8d344(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_6eb8d344(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_lambda_6eb8d344(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_ConsoleMacro_lambda_6eb8d344_BSTArrayHeapAllocator

// @f4 0x141260d60  bscore/bstarrayalg.inl:372
namespace ns_SortedFind_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayQuickSortFunctor {
struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260d60
unsigned int SortedFind_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayQuickSortFunctor(const RefArray& arArray, const RefHandle& arValue)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace ns_SortedFind_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayQuickSortFunctor

// @f4 0x141260df0  bscore/bstarrayalg.inl:381
namespace ns_SortedFind_Console {
struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260df0
unsigned int SortedFind_Console(const RefArray& arArray, const RefHandle& arValue)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace ns_SortedFind_Console

// @f4 0x141260e80  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayQuickSortFunctor {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_BSPointerHandle_BSUntypedPointerHandle(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert_Console(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_TESObjectREFR(SortedPointerArray* arArray, ArrayEntry* const& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_BSPointerHandle_BSUntypedPointerHandle(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_Insert_Console(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayQuickSortFunctor

// @f4 0x141260ec0  bscore/bstarrayalg.inl:346
namespace ns_SortedInsert_Console {
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Handle> class BSPointerHandle : public Handle {
public:
    bool operator>(const BSPointerHandle& other) const { return this->value > other.value; }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_Insert_Console(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x141260ec0
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_Insert_Console(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >, BSTArrayHeapAllocator>&, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >&);
}   // namespace ns_SortedInsert_Console

// @f4 0x141261210  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ConsoleCommand_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_ConsoleCommand_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141261230  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141261250  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ConsoleMacro_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_ConsoleMacro_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141261310  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_Console_g_pConsoleNameA_ctor {
extern unsigned char g_pConsoleNameA[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

void TMenuFactory_Console_g_pConsoleNameA_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_Console_g_pConsoleNameA_ctor(void* object, void* apfStaticUpdate)
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer == 0) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, g_pConsoleNameA, TMenuFactory_Console_g_pConsoleNameA_CreateMenu, apfStaticUpdate);
    return object;
}
}   // namespace ns_TMenuFactory_Console_g_pConsoleNameA_ctor

// @f4 0x141261370  game/interface/menus/Console.cpp:671
namespace ns_ConsoleCommand_ctor {
void TESForm_SetTemporary(char*);
void Script_ctor(char*);
extern char* Console_pScopeQuest;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* ConsoleCommand_ctor(char* self)
{
    Script_ctor(self);
    Script_ctor((self + 0x80));
    TESForm_SetTemporary(self);
    TESForm_SetTemporary((self + 0x80));
    char* v5 = Console_pScopeQuest;
    *reinterpret_cast<char**>((self + 0x58)) = v5;
    char* v6 = Console_pScopeQuest;
    *reinterpret_cast<char**>((self + 0xD8)) = v6;
    return self;
}
}   // namespace ns_ConsoleCommand_ctor

// @f4 0x141261560  game/interface/menus/Console.cpp:134
namespace ns_ConsoleMacro_ctor {
// Engine string with its own buffer (BSString): the text and its length/capacity word.
struct OwnedString;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(OwnedString* string, const char* text, uint32_t length);

struct OwnedString
{
    char* data;
    uint32_t sizes;  // 0x08

    // Starts empty, then takes a copy of text.
    void Construct(const char* text)
    {
        data = 0;
        sizes = 0;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, text, 0);
    }
};

// A text command: its name and format, with the highest %N argument and the number of ';' separated parts.
struct ConsoleMacro
{
    OwnedString name;    // 0x00
    OwnedString format;  // 0x10
    int iArgumentCount; // 0x20
    int iLineCount;       // 0x24
    bool bCommand;         // 0x28
    bool bDefault;        // 0x29

    ConsoleMacro* ConsoleMacro_ctor(const char* nameText, const char* formatText, bool isEnabled);
};

// Constructor body: copies the strings and scans the format for %N arguments (at most 9) and ';' parts.
ConsoleMacro* ConsoleMacro::ConsoleMacro_ctor(const char* apMacro, const char* apText, bool abDefault)
{
    name.Construct(apMacro);
    format.Construct(apText);
    iArgumentCount = 0;
    iLineCount = 1;
    bDefault = abDefault;

    for (const char* percent = strchr(apText, '%'); percent; percent = strchr(percent + 1, '%'))
    {
        int argument = percent[1] - '0';
        iArgumentCount = iArgumentCount > argument ? iArgumentCount : argument;
    }
    iArgumentCount = iArgumentCount < 9 ? iArgumentCount : 9;

    for (const char* separator = strchr(apText + 1, ';'); separator; separator = strchr(separator + 1, ';'))
        ++iLineCount;

    bCommand = *apMacro == '!';
    return this;
}
}   // namespace ns_ConsoleMacro_ctor

// @f4 0x141261690  bscore/BSTArray.inl:155
namespace ns_BSTArray_ConsoleCommand_BSTArrayHeapAllocator_dtor {
void Script_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_ConsoleCommand_BSTArrayHeapAllocator_dtor(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        Script_dtor((uint64_t)(value1 + 0x80));
        Script_dtor((uint64_t)(value1));
        value1 = value1 + 0x100;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_ConsoleCommand_BSTArrayHeapAllocator_dtor

// @f4 0x141261710  bscore/BSTArray.inl:155
namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_dtor {
void ConsoleHotkey_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_dtor(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        ConsoleHotkey_dtor((uint64_t)(value1));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_dtor

// @f4 0x141261780  bscore/BSTArray.inl:155
namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_dtor {
void ConsoleMacro_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_ConsoleMacro_BSTArrayHeapAllocator_dtor(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        ConsoleMacro_dtor((uint64_t)(value1));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_dtor

// @f4 0x141261840
namespace ns_ConsoleCommand_dtor {
struct ConsoleCommand {
    char pad00[0x80];
    char member[8];  // 80

    void ConsoleCommand_dtor();
};
// Destructor of the member at +0x80.
void Script_dtor(void* member);
// Base class destructor.
void Script_dtor(ConsoleCommand* object);

// Destructor: destroy the member at +0x80, then the base.
void ConsoleCommand::ConsoleCommand_dtor()
{
    Script_dtor(member);
    Script_dtor(this);
}
}   // namespace ns_ConsoleCommand_dtor

// @f4 0x141261860
namespace ns_ConsoleHotkey_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ConsoleHotkey_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x10));
    if (value1 != 0) {
        int value2 = MemoryManager_Instance_uiinitFence;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        *reinterpret_cast<char**>((self + 0x10)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>(self);
    if (value5 != 0) {
        int value6 = MemoryManager_Instance_uiinitFence;
        if (value6 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value5, false);
        *reinterpret_cast<char**>(self) = 0;
    }
}
}   // namespace ns_ConsoleHotkey_dtor

// @f4 0x141261930
namespace ns_ConsoleMacro_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ConsoleMacro_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x10));
    if (value1 != 0) {
        int value2 = MemoryManager_Instance_uiinitFence;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        *reinterpret_cast<char**>((self + 0x10)) = 0;
    }
    char* value5 = *reinterpret_cast<char**>(self);
    if (value5 != 0) {
        int value6 = MemoryManager_Instance_uiinitFence;
        if (value6 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value5, false);
        *reinterpret_cast<char**>(self) = 0;
    }
}
}   // namespace ns_ConsoleMacro_dtor

// @f4 0x1412619e0
namespace ns_ConsoleHotkey_operator_assign {
extern void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, char*, int);
extern char str_empty;          // default string target

// Source layout: nullable ptrs at 0/+0x10, dwords at 0x20..0x28, byte at 0x2c.
struct P2_142 {
    char* f00;              // +0x00
    char pad1[8];           // Q4 debt (0x08-0x0f)
    char* f10;              // +0x10
    char pad2[8];           // Q4 debt (0x18-0x1f)
    uint32_t f20;           // +0x20
    uint32_t f24;           // +0x24
    uint32_t f28;           // +0x28
    uint8_t f2c;            // +0x2c
};

// Stand-in (Q5 flagged until include/ has the class): two 0x10 string slots + fields.
class Cls {
public:
    char str1[0x10];        // +0x00 (address taken)
    char str2[0x10];        // +0x10 (address taken)
    uint32_t f20;           // +0x20
    uint32_t f24;           // +0x24
    uint32_t f28;           // +0x28
    uint8_t f2c;            // +0x2c

    Cls* ConsoleHotkey_operator_assign(P2_142* p2);
};

Cls* Cls::ConsoleHotkey_operator_assign(P2_142* p2)
{
    char* def = &str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(this, p2->f00 ? p2->f00 : def, 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(str2, p2->f10 ? p2->f10 : def, 0);
    f20 = p2->f20;
    f24 = p2->f24;
    f28 = p2->f28;
    f2c = p2->f2c;
    return this;
}
}   // namespace ns_ConsoleHotkey_operator_assign

// @f4 0x141261a60
namespace ns_ConsoleMacro_operator_assign {
// A counted string whose characters live on the heap while it is non-empty.  src: PDB 1.10.155
struct BSStringT
{
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// One console macro (a named group of console commands).  src: PDB 1.10.155
struct ConsoleMacro
{
    BSStringT Macro;
    BSStringT Text;
    int iArgumentCount;
    int iLineCount;
    bool bCommand;
    bool bDefault;

    ConsoleMacro& operator=(const ConsoleMacro& that);
};

extern "C" const char str_empty[];
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* dest, const char* source, bool aAppend);

// ConsoleMacro::operator=  // src: PDB 1.10.155
ConsoleMacro& ConsoleMacro::operator=(const ConsoleMacro& that)
{
    const char* macroText = that.Macro.pString != nullptr ? that.Macro.pString : str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&this->Macro, macroText, 0);

    const char* commandText = that.Text.pString != nullptr ? that.Text.pString : str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&this->Text, commandText, 0);

    this->iArgumentCount = that.iArgumentCount;
    this->iLineCount = that.iLineCount;
    this->bCommand = that.bCommand;
    this->bDefault = that.bDefault;
    return *this;
}
}   // namespace ns_ConsoleMacro_operator_assign

// @f4 0x141261b90
namespace ns_Rumble_AutoRumblePause_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Rumble_AutoRumblePause_dtor(void*, int);

void* Rumble_AutoRumblePause_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Rumble_AutoRumblePause_dtor(apArg1, apArg2);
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
}   // namespace ns_Rumble_AutoRumblePause_scalar_deleting_dtor

// @f4 0x141261bf0
namespace ns_Console_scalar_deleting_dtor {
// Scaleform memory heap: only its Free slot (vtable +0x60) is used here
struct ScaleformMemoryHeapVtbl {
    void* unk00[12];
    void (*Free)(void* heap, void* memory);
};
struct ScaleformMemoryHeap {
    ScaleformMemoryHeapVtbl* vtbl;
};
// Scaleform::Memory::pGlobalHeap
extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// Console: a GameMenuBase (vtable at +0) that is also a BSInputEventUser (vtable at +0x10).  src: RTTI
struct Console {
    const void* const* vtable;
    void* unk08;
    const void* const* inputEventUserVtable;
};

// vtables of Console and of its BSInputEventUser subobject (src: RTTI)
extern const void* const Console_vftable_SWFToCodeFunctionHandler[];
extern const void* const Console_vftable_BSInputEventUser[];
// GameMenuBase destructor
void GameMenuBase_dtor(Console* menu);

// src: RTTI: scalar deleting destructor of Console (vtable slot 0)
Console* Console_ScalarDeletingDestructor(Console* menu, uint32_t flags)
{
    menu->vtable = Console_vftable_SWFToCodeFunctionHandler;
    menu->inputEventUserVtable = Console_vftable_BSInputEventUser;
    GameMenuBase_dtor(menu);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, menu);
    }
    return menu;
}
}   // namespace ns_Console_scalar_deleting_dtor

// @f4 0x141261c40
namespace ns_ConsoleCommand_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the element type; its destructor is Script_dtor.
class Script
{
public:
    ~Script() throw();

    char data[0x80];
};

class Pair
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }

    void* ConsoleCommand_scalar_deleting_dtor(uint32_t flags);

    Script first;
    Script second;
};

void* Pair::ConsoleCommand_scalar_deleting_dtor(uint32_t flags)
{
    this->Pair::~Pair();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_ConsoleCommand_scalar_deleting_dtor

// @f4 0x141261cb0
namespace ns_ConsoleHotkey_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ConsoleHotkey_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ConsoleHotkey_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ConsoleHotkey_dtor(apArg1, apArg2);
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
}   // namespace ns_ConsoleHotkey_scalar_deleting_dtor

// @f4 0x141261d10
namespace ns_ConsoleHotkeyManager_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern char ConsoleHotkeyManager_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ConsoleHotkeyManager_scalar_deleting_dtor(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = ConsoleHotkeyManager_vftable;
    BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager = 0;
    if ((arg1 & 1) != 0) {
        int value1 = MemoryManager_Instance_uiinitFence;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace ns_ConsoleHotkeyManager_scalar_deleting_dtor

// @f4 0x141261d70
namespace ns_ConsoleLogPrinter_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Receiver of forwarded text.  src: RTTI
class IStringForwarder
{
public:
    virtual ~IStringForwarder() {}
    virtual void ForwardString(const char* text) = 0;
};

// Prints forwarded text to the console log (ConsoleLogPrinter, RTTI).
class ConsoleLogPrinter : public IStringForwarder
{
public:
    void ForwardString(const char* text);

    ConsoleLogPrinter* ConsoleLogPrinter_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: tears down to the forwarder interface and frees the object when asked to.
ConsoleLogPrinter* ConsoleLogPrinter::ConsoleLogPrinter_scalar_deleting_dtor(uint32_t flags)
{
    this->IStringForwarder::~IStringForwarder();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_ConsoleLogPrinter_scalar_deleting_dtor

// @f4 0x141261dc0
namespace ns_ConsoleMacro_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ConsoleMacro_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ConsoleMacro_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ConsoleMacro_dtor(apArg1, apArg2);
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
}   // namespace ns_ConsoleMacro_scalar_deleting_dtor

// @f4 0x141261e20
namespace ns_IStringForwarder_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IStringForwarder, vtable slot 0 is its scalar deleting destructor)
class IStringForwarder
{
public:
	virtual ~IStringForwarder() {}

	void* IStringForwarder_scalar_deleting_dtor(unsigned int flags);
};

void* IStringForwarder::IStringForwarder_scalar_deleting_dtor(unsigned int flags)
{
	this->IStringForwarder::~IStringForwarder();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IStringForwarder_scalar_deleting_dtor

// @f4 0x141261f30  bscore/BSTArray.inl:616
namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Add {
// A key binding that starts unbound.  src: reasoned (-1 means no key)
struct HotkeyBinding {
    HotkeyBinding() : value(0xFFFFFFFFFFFFFFFFull) {}

    uint64_t value;
};

// `anonymous namespace'::ConsoleHotkey  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct ConsoleHotkey {
    ConsoleHotkey() : name(0), nameLength(0), text(0), textLength(0), modifiers(0) {}

    char* name;  // src: reasoned (cleared)
    uint32_t nameLength;  // src: reasoned (0)
    char* text;  // src: reasoned (cleared)
    uint32_t textLength;  // src: reasoned (0)
    HotkeyBinding key;  // src: reasoned
    uint32_t modifiers;  // src: reasoned (0)
};

// BSTArray<`anonymous namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t ConsoleHotkeyArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ConsoleHotkey));
    if (index != (uint32_t)-1) {
        new (&static_cast<ConsoleHotkey*>(data)[index]) ConsoleHotkey;
    }
    return index;
}
}   // namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Add

// @f4 0x141261fa0  bscore/BSTArray.inl:616
namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_Add {
// `anonymous namespace'::ConsoleMacro  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct ConsoleMacro {
    ConsoleMacro() : name(0), nameLength(0), text(0), textLength(0), extra(0) {}

    char* name;  // src: reasoned (cleared)
    uint32_t nameLength;  // src: reasoned (0)
    char* text;  // src: reasoned (cleared)
    uint32_t textLength;  // src: reasoned (0)
    void* extra;  // src: reasoned (cleared)
    uint8_t unknown28[8];  // src: reasoned (left alone by the constructor)
};

// BSTArray<`anonymous namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t ConsoleMacroArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ConsoleMacro));
    if (index != (uint32_t)-1) {
        new (&static_cast<ConsoleMacro*>(data)[index]) ConsoleMacro;
    }
    return index;
}
}   // namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_Add

// @f4 0x141262000  bscore/BSTArray.inl:731
uint32_t BSTArrayBase_AddUninitialized(char*, void*, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_ConsoleCommand_BSTArrayHeapAllocator_AddUninitialized(char* self)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x8));
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t result2 = BSTArrayBase_AddUninitialized((self + 0x10), &out1, value1, 0x100);
    return result2;
}

// @f4 0x141262040  bscore/BSTArray.inl:731
namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_AddUninitialized {
struct Anonymous_namespace_ConsoleHotkey;  // `anonymous_namespace'::ConsoleHotkey

// BSTArray<`anonymous_namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ConsoleHotkeyArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(`anonymous_namespace'::ConsoleHotkey) */);
}
}   // namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141262080  bscore/BSTArray.inl:731
namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_AddUninitialized {
struct Anonymous_namespace_ConsoleMacro;  // `anonymous_namespace'::ConsoleMacro

// BSTArray<`anonymous_namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ConsoleMacroArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(`anonymous_namespace'::ConsoleMacro) */);
}
}   // namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141262140  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Clear {
// `anonymous_namespace'::ConsoleHotkey (48 bytes)
struct Anonymous_namespace_ConsoleHotkey {
    // `anonymous_namespace'::ConsoleHotkey::~ConsoleHotkey  // src: modding community (Buffout 4 PDB)
    void ConsoleHotkey_dtor();

    uint8_t bytes[48];
};

// BSTArray<`anonymous_namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void Anonymous_namespace_ConsoleHotkeyArray::Clear(bool abFreeMemory)
{
    if (data) {
        Anonymous_namespace_ConsoleHotkey* items = static_cast<Anonymous_namespace_ConsoleHotkey*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].ConsoleHotkey_dtor();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Clear

// @f4 0x1412621b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_Clear {
// `anonymous_namespace'::ConsoleMacro (48 bytes)
struct Anonymous_namespace_ConsoleMacro {
    // `anonymous_namespace'::ConsoleMacro::~ConsoleMacro  // src: modding community (Buffout 4 PDB)
    void ConsoleMacro_dtor();

    uint8_t bytes[48];
};

// BSTArray<`anonymous_namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void Anonymous_namespace_ConsoleMacroArray::Clear(bool abFreeMemory)
{
    if (data) {
        Anonymous_namespace_ConsoleMacro* items = static_cast<Anonymous_namespace_ConsoleMacro*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].ConsoleMacro_dtor();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_Clear

// @f4 0x141262420  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ConsoleCommand_BSTArrayHeapAllocator_DestructItems {
void Script_dtor(void* member);

struct Entry
{
    uint8_t unk00[0x80];
    uint8_t unk80[0x80];
};

struct Owner
{
    Entry* entries;
};

void BSTArray_ConsoleCommand_BSTArrayHeapAllocator_DestructItems(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        Script_dtor(&entry->unk80);
        Script_dtor(&entry->unk00);
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConsoleCommand_BSTArrayHeapAllocator_DestructItems

// @f4 0x141262470  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_DestructItems {
// The same machine code as BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x140790860); the declarations below are named after that copy's types.

// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::~BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void ConsoleHotkey_dtor();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingLocationArray::BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->ConsoleHotkey_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_DestructItems

// @f4 0x1412624b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_DestructItems {
// The same machine code as BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x140790860); the declarations below are named after that copy's types.

// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::~BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void ConsoleMacro_dtor();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ConsoleMacro_BSTArrayHeapAllocator_DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingLocationArray::BSTArray_ConsoleMacro_BSTArrayHeapAllocator_DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->ConsoleMacro_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_DestructItems

// @f4 0x141262510  game/interface/menus/Console.cpp:80
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
void ConsoleLog_PrintLine(void*, const char*, void*);

void ConsoleLogPrinter_Forward(void* apArg1, void* apArg2)
{
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "> %s", apArg2);
}

// @f4 0x141262530  bscore/BSTArray.inl:481
namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_GetAt {
struct ConsoleMacro
{
    uint8_t unknown000[0x30];
};

ConsoleMacro* BSTArray_ConsoleMacro_BSTArrayHeapAllocator_GetAt(ConsoleMacro** items, uint32_t aiIndex)
{
    return &(*items)[aiIndex];
}
}   // namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_GetAt

// @f4 0x141262540  bsdevices/BSInputEvent.h:142
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ButtonEvent_GetBSButtonCode(char* self)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x8));
    uint32_t value2 = value1 == 2 ? 0x10000 : 0;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((self + 0x30));
    uint32_t value4 = value2 | value3;
    return value4;
}

// @f4 0x141262560  bscore/BSTArray.inl:519
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_GetFirst_BSStringT(UnkObject* self) {
    return self->unk08;
}

// @f4 0x141262570  gamebryo/corelibs/nicollision/NiPick.inl:86

NiAVObject* NiPick::GetTarget() {
    return m_spRoot;
}

// @f4 0x141262580  shared/tesforms/gameplay/TESScript.h:203
namespace ns_Script_GetTextLength {
// Reasoned: the length of the name at 0x38, 0 without one.
struct Script
{
    size_t Script_GetTextLength() const;

    uint8_t     unk00[0x38];
    const char* m_text; // 0x38
};

size_t Script::Script_GetTextLength() const
{
    return m_text ? strlen(m_text) : 0;
}
}   // namespace ns_Script_GetTextLength

// @f4 0x1412625a0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_ConsoleHotkeyManager {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager;
extern void* BSTSingletonSDMOpStaticBuffer_ConsoleHotkeyManager_QBuffer_cBuffer;
extern int cBuffer_8_Console;
extern void* ConsoleHotkeyManager_vftable;

void BSTSingletonSDM_InitSDM_ConsoleHotkeyManager()
{
    if (BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager == 0)
    {
        cBuffer_8_Console = -1;
        BSTSingletonSDMOpStaticBuffer_ConsoleHotkeyManager_QBuffer_cBuffer = &ConsoleHotkeyManager_vftable;
        BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager = &BSTSingletonSDMOpStaticBuffer_ConsoleHotkeyManager_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ConsoleHotkeyManager

// @f4 0x1412625e0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_ConsoleHotkeyManager {
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager;
extern void* BSTSingletonSDMOpStaticBuffer_ConsoleHotkeyManager_QBuffer_cBuffer;
extern int cBuffer_8_Console;
extern void* ConsoleHotkeyManager_vftable;

void BSTSingletonSDMBase_InitSDM_ConsoleHotkeyManager()
{
    if (BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager == 0)
    {
        cBuffer_8_Console = -1;
        BSTSingletonSDMOpStaticBuffer_ConsoleHotkeyManager_QBuffer_cBuffer = &ConsoleHotkeyManager_vftable;
        BSTSingletonSDMBase_pinstanceS_ConsoleHotkeyManager = &BSTSingletonSDMOpStaticBuffer_ConsoleHotkeyManager_QBuffer_cBuffer;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ConsoleHotkeyManager

// @f4 0x141262620  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_Console {
// Inserts one 4-byte element into a heap-allocated BSTArray at the given index.

// Opens a gap of one element at index, growing the block through the functor if needed.
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// A heap-allocated array of 4-byte elements.
struct BSTArrayInt {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    int* Items() { return static_cast<int*>(heap.data); }
};

bool BSTArray_Insert_Console(BSTArrayInt* array, uint32_t aiIndex, const int* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->heap);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->heap.data, array->heap.capacity, aiIndex, sizeof(int));
    if (inserted) {
        new (&array->Items()[aiIndex]) int(*aValue);
    }
    return inserted;
}
}   // namespace ns_BSTArray_Insert_Console

// @f4 0x141262710  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_MoveItems {
struct Anonymous_namespace_ConsoleHotkey;  // `anonymous_namespace'::ConsoleHotkey

// BSTArray<`anonymous_namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_ConsoleHotkeyArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 48  /* sizeof(`anonymous_namespace'::ConsoleHotkey) */);
}
}   // namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_MoveItems

// @f4 0x141262740  bscore/BSTArray.inl:1478
namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_MoveItems {
struct Anonymous_namespace_ConsoleMacro;  // `anonymous_namespace'::ConsoleMacro

// BSTArray<`anonymous_namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_ConsoleMacroArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 48  /* sizeof(`anonymous_namespace'::ConsoleMacro) */);
}
}   // namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_MoveItems

// @f4 0x141262a40  bsdevices/UserEventDefines.h:150
namespace ns_UserEvents_QPickNext {
extern uint32_t UserEvents_QPickNext_local_static_guard;
extern void* UserEvents_QPickNext_PickNextStr;
extern void atexit_UserEvents_QPickNext_PickNextStr();
void BSFixedString_ctor_char(void** str, const char* text);
int atexit_atonexit(void (*func)());

// src: STRING "PickNext": returns the lazily constructed cached string.
void** GetPickNextString()
{
    if (!(UserEvents_QPickNext_local_static_guard & 1)) {
        UserEvents_QPickNext_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QPickNext_PickNextStr, "PickNext");
        atexit_atonexit(atexit_UserEvents_QPickNext_PickNextStr);
    }
    return &UserEvents_QPickNext_PickNextStr;
}
}   // namespace ns_UserEvents_QPickNext

// @f4 0x141262aa0  bsdevices/UserEventDefines.h:151
namespace ns_UserEvents_QPickPrevious {
extern int UserEvents_QPickPrevious_local_static_guard;
extern unsigned char UserEvents_QPickPrevious_PickPreviousStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPickPrevious_PickPreviousStr();

void* UserEvents_QPickPrevious()
{
    if ((UserEvents_QPickPrevious_local_static_guard & 1) == 0)
    {
        UserEvents_QPickPrevious_local_static_guard = UserEvents_QPickPrevious_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPickPrevious_PickPreviousStr, "PickPrevious");
        atexit_atonexit(atexit_UserEvents_QPickPrevious_PickPreviousStr);
    }
    return UserEvents_QPickPrevious_PickPreviousStr;
}
}   // namespace ns_UserEvents_QPickPrevious

// @f4 0x141262b40  bscore/BSTArray.inl:1040
namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Remove {
// BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Remove: removes a run of 0x30-byte records from an array, keeping the order. When the run is as long as the
// array, every record is destroyed (ConsoleHotkey_dtor) and the size becomes 0; otherwise the run's records are destroyed,
// the records after the run move down over it and the size drops by the run's length. The array uses include/
// BSTArray.h; the record is a private stand-in.

struct Record
{
    void ConsoleHotkey_dtor();   // destroys the record

    uint8_t unknown000[0x30];
};

struct RecordArray
{
    void BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);

    Record* data() { return static_cast<Record*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void RecordArray::BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t size = base.size;
    if (aiHowMany == size)
    {
        Record* records = data();
        if (records)
        {
            for (uint32_t i = 0; i < size; ++i)
                records[i].ConsoleHotkey_dtor();
            base.size = 0;
        }
    }
    else
    {
        Record* records = data() + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; ++i)
            records[i].ConsoleHotkey_dtor();
        base.MoveItems(allocator.data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, sizeof(Record));
        base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Remove

// @f4 0x141262c00  bscore/BSTArray.inl:1040
namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_Remove {
struct ArrayRecord {
    uint64_t state[6];
};
void ConsoleMacro_dtor(ArrayRecord*);
void BSTArrayBase_MoveItems(uint32_t* count, ArrayRecord* entries, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t stride);

struct RecordArray {
    ArrayRecord* records;
    uint32_t capacity;
    uint32_t allocation;
    uint32_t count;

    static void Destroy(ArrayRecord* first, uint32_t length)
    {
        if (length) {
            size_t remaining = length;
            do {
                ConsoleMacro_dtor(first++);
            } while (--remaining);
        }
    }

    void Clear()
    {
        if (records) {
            Destroy(records, count);
            count = 0;
        }
    }

    void BSTArray_ConsoleMacro_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t length);
};

void RecordArray::BSTArray_ConsoleMacro_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == count) {
        Clear();
    } else {
        Destroy(records + aiIndex, aiHowMany);
        BSTArrayBase_MoveItems(&count, records, aiIndex, aiIndex + aiHowMany, count - aiIndex - aiHowMany,
                      sizeof(ArrayRecord));
        count -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_Remove

// @f4 0x141262cd0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x30];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(Entry* first, Entry* second, uint8_t* result, uint32_t size);

void BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Swap(Container* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t result[0x30];
    Entry* entries = object->entries;
    Entry* secondEntry = &entries[aiIndex2];
    BSTArrayInternal_SwapElements(&entries[aiIndex1], secondEntry, result, 0x30);
}
}   // namespace ns_BSTArray_ConsoleHotkey_BSTArrayHeapAllocator_Swap

// @f4 0x141262d10  bscore/BSTArray.inl:1300
namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x30];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(Entry* first, Entry* second, uint8_t* result, uint32_t size);

void BSTArray_ConsoleMacro_BSTArrayHeapAllocator_Swap(Container* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t result[0x30];
    Entry* entries = object->entries;
    Entry* secondEntry = &entries[aiIndex2];
    BSTArrayInternal_SwapElements(&entries[aiIndex1], secondEntry, result, 0x30);
}
}   // namespace ns_BSTArray_ConsoleMacro_BSTArrayHeapAllocator_Swap

// @f4 0x141262d50  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_ConsoleHotkey_48_Swap {
void BSTArrayInternal_SwapElements(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x30-byte items, using a temporary on the
// stack.
void BSTArrayInternal_SwapItems_ConsoleHotkey_48_Swap(void* apItem1, void* apItem2)
{
    char tempBuffer[0x30];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 0x30);
}
}   // namespace ns_BSTArrayInternal_SwapItems_ConsoleHotkey_48_Swap

// @f4 0x141262d70  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_ConsoleMacro_48_Swap {
void BSTArrayInternal_SwapElements(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x30-byte items, using a temporary on the
// stack.
void BSTArrayInternal_SwapItems_ConsoleMacro_48_Swap(void* apItem1, void* apItem2)
{
    char tempBuffer[0x30];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 0x30);
}
}   // namespace ns_BSTArrayInternal_SwapItems_ConsoleMacro_48_Swap

// @f4 0x142ac6f70  game/interface/menus/Console.cpp:681
namespace ns_init_Console_ConsolePickRefs {
extern unsigned char Console_ConsolePickRefs[];
extern unsigned char Console_ConsolePickRefs_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Console_ConsolePickRefs();

void init_Console_ConsolePickRefs()
{
    BSTArrayHeapAllocator_ctor(Console_ConsolePickRefs);
    BSTArrayBase_ctor(Console_ConsolePickRefs_iSize);
    atexit_atonexit(atexit_Console_ConsolePickRefs);
}
}   // namespace ns_init_Console_ConsolePickRefs

// @f4 0x142ac7090  game/interface/menus/Console.cpp:694
namespace ns_init_Console_QueuedCommandArray {
extern unsigned char Console_QueuedCommandArray[];
extern unsigned char Console_QueuedCommandArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Console_QueuedCommandArray();

void init_Console_QueuedCommandArray()
{
    BSTArrayHeapAllocator_ctor(Console_QueuedCommandArray);
    BSTArrayBase_ctor(Console_QueuedCommandArray_iSize);
    atexit_atonexit(atexit_Console_QueuedCommandArray);
}
}   // namespace ns_init_Console_QueuedCommandArray

// @f4 0x142ac70c0  game/interface/menus/Console.cpp:684
namespace ns_init_Console_hPickRef {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Console_hPickRef;

void init_Console_hPickRef()
{
	Console_hPickRef = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Console_hPickRef

// @f4 0x142ac70d0  game/interface/menus/Console.cpp:682
namespace ns_init_Console_spNonRefPick3D {
void atexit_Console_spNonRefPick3D();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Console_spNonRefPick3D()
{
    atexit_atonexit(atexit_Console_spNonRefPick3D);
}
}   // namespace ns_init_Console_spNonRefPick3D

// @f4 0x142ac70e0  game/interface/menus/Console.cpp:212
namespace ns_init_ConsoleHotkeyArray {
extern unsigned char ConsoleHotkeyArray_2[];
extern unsigned char ConsoleHotkeyArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ConsoleHotkeyArray();

void init_ConsoleHotkeyArray()
{
    BSTArrayHeapAllocator_ctor(ConsoleHotkeyArray_2);
    BSTArrayBase_ctor(ConsoleHotkeyArray_iSize);
    atexit_atonexit(atexit_ConsoleHotkeyArray);
}
}   // namespace ns_init_ConsoleHotkeyArray

// @f4 0x142ac7110  game/interface/menus/Console.cpp:167
namespace ns_init_ConsoleMacroArray {
extern unsigned char ConsoleMacroArray[];
extern unsigned char ConsoleMacroArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_ConsoleMacroArray();

void init_ConsoleMacroArray()
{
    BSTArrayHeapAllocator_ctor(ConsoleMacroArray);
    BSTArrayBase_ctor(ConsoleMacroArray_iSize);
    atexit_atonexit(atexit_ConsoleMacroArray);
}
}   // namespace ns_init_ConsoleMacroArray

// @f4 0x142ac7140  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Console {
extern float DEG_1_Console;
extern float real_41700000;
extern float DEG_15_Console;

void init_DEG_15_Console()
{
	DEG_15_Console = real_41700000 * DEG_1_Console;
}
}   // namespace ns_init_DEG_15_Console

// @f4 0x142ac7160  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Console {
extern float DEG_TO_RAD_Console;
extern float DEG_1_Console;

void init_DEG_1_Console()
{
    DEG_1_Console = DEG_TO_RAD_Console;
}
}   // namespace ns_init_DEG_1_Console

// @f4 0x142ac7180  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Console[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Console()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Console, 0);
}

// @f4 0x142ac7190  game/interface/menus/Console.cpp:88
namespace ns_init_bUseConsoleHotkeys {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseConsoleHotkeys;   // INISetting "bUseConsoleHotkeys:Menu"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseConsoleHotkeys();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseConsoleHotkeys:Menu": registers it with the INISettingCollection.
// src: STRING "bUseConsoleHotkeys:Menu" (the key of the setting at bUseConsoleHotkeys)
void InitINISetting_bUseConsoleHotkeys_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseConsoleHotkeys);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseConsoleHotkeys);
}
}   // namespace ns_init_bUseConsoleHotkeys

// @f4 0x142ac71f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Console {
extern float fHk2BSScaleSC_Console;
extern float fBS2HkScaleSC_Console;

float init_bhkConvert_fBS2HkScaleSC_Console()
{
    fBS2HkScaleSC_Console = 1.0f / fHk2BSScaleSC_Console;
    return 1.0f / fHk2BSScaleSC_Console;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Console

// @f4 0x142ac7210  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Console {
extern float DEG_15_Console;
extern float fMaxAngleToConsiderForwardC_Console;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Console()
{
    fMaxAngleToConsiderForwardC_Console = DEG_15_Console;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Console

// @f4 0x142ac7230  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Console {
extern float DEG_15_Console;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Console;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Console()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Console = DEG_15_Console;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Console

// @f4 0x142ac7250  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Console {
extern float DEG_1_Console;
extern float fSmallAngleS_Console;

void init_Movement_Constants_fSmallAngleS_Console()
{
    fSmallAngleS_Console = DEG_1_Console;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Console

// @f4 0x142ac7270  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Console {
extern float DEG_1_Console;
extern float fSmallAngleSpeedS_Console;

void init_Movement_Constants_fSmallAngleSpeedS_Console()
{
    fSmallAngleSpeedS_Console = DEG_1_Console;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Console

// @f4 0x142ac7290  game/interface/menus/Console.cpp:679
namespace ns_init_g_ConsoleFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_Console_g_pConsoleNameA_CreateMenu();

uint64_t init_g_ConsoleFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "Console", (void*)&TMenuFactory_Console_g_pConsoleNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_ConsoleFactory

// @f4 0x142ac72d0  game/interface/menus/Console.cpp:71
namespace ns_init_iConsoleHistoryCharBufferSize {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iConsoleHistoryCharBufferSize;   // INISetting "iConsoleHistoryCharBufferSize:Menu"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iConsoleHistoryCharBufferSize();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iConsoleHistoryCharBufferSize:Menu": registers it with the INISettingCollection.
// src: STRING "iConsoleHistoryCharBufferSize:Menu" (the key of the setting at iConsoleHistoryCharBufferSize)
void InitINISetting_iConsoleHistoryCharBufferSize_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iConsoleHistoryCharBufferSize);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iConsoleHistoryCharBufferSize);
}
}   // namespace ns_init_iConsoleHistoryCharBufferSize

// @f4 0x142ac7330  game/interface/menus/Console.cpp:72
namespace ns_init_iConsoleSelectedRefColor {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iConsoleSelectedRefColor;   // INISetting "iConsoleSelectedRefColor:Menu"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iConsoleSelectedRefColor();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iConsoleSelectedRefColor:Menu": registers it with the INISettingCollection.
// src: STRING "iConsoleSelectedRefColor:Menu" (the key of the setting at iConsoleSelectedRefColor)
void InitINISetting_iConsoleSelectedRefColor_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iConsoleSelectedRefColor);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iConsoleSelectedRefColor);
}
}   // namespace ns_init_iConsoleSelectedRefColor

// @f4 0x142ac7390  game/interface/menus/Console.cpp:67
namespace ns_init_iConsoleSizeScreenPercent {
struct IniSetting;

struct SettingCollection
{
    virtual void Destroy();
    virtual void Add(IniSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern IniSetting iConsoleSizeScreenPercent;

void SettingT_INISettingCollection_InitCollection();
void atexit_iConsoleSizeScreenPercent();
int atexit_atonexit(void (*cleanup)());

int init_iConsoleSizeScreenPercent()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iConsoleSizeScreenPercent);
    *context = previous;

    return atexit_atonexit(atexit_iConsoleSizeScreenPercent);
}
}   // namespace ns_init_iConsoleSizeScreenPercent

// @f4 0x142ac73f0  game/interface/menus/Console.cpp:69
namespace ns_init_iConsoleTextSize {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iConsoleTextSize;   // INISetting "iConsoleTextSize:Menu"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iConsoleTextSize();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iConsoleTextSize:Menu": registers it with the INISettingCollection.
// src: STRING "iConsoleTextSize:Menu" (the key of the setting at iConsoleTextSize)
void InitINISetting_iConsoleTextSize_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iConsoleTextSize);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iConsoleTextSize);
}
}   // namespace ns_init_iConsoleTextSize

// @f4 0x142ac7450  game/interface/menus/Console.cpp:70
namespace ns_init_rConsoleHistoryTextColor {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting rConsoleHistoryTextColor;   // INISetting "rConsoleHistoryTextColor:Menu"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_rConsoleHistoryTextColor();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "rConsoleHistoryTextColor:Menu": registers it with the INISettingCollection.
// src: STRING "rConsoleHistoryTextColor:Menu" (the key of the setting at rConsoleHistoryTextColor)
void InitINISetting_rConsoleHistoryTextColor_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&rConsoleHistoryTextColor);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_rConsoleHistoryTextColor);
}
}   // namespace ns_init_rConsoleHistoryTextColor

// @f4 0x142ac74b0  game/interface/menus/Console.cpp:68
namespace ns_init_rConsoleTextColor {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting rConsoleTextColor;   // INISetting "rConsoleTextColor:Menu"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_rConsoleTextColor();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "rConsoleTextColor:Menu": registers it with the INISettingCollection.
// src: STRING "rConsoleTextColor:Menu" (the key of the setting at rConsoleTextColor)
void InitINISetting_rConsoleTextColor_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&rConsoleTextColor);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_rConsoleTextColor);
}
}   // namespace ns_init_rConsoleTextColor

// @f4 0x142ac7510  game/interface/menus/Console.cpp:86
namespace ns_init_sConsoleDefaultINIFile {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Destroy();
    virtual void Register(IniSetting* setting);
};

extern IniSetting sConsoleDefaultINIFile;
extern IniSettingCollection* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_INISettingCollection_InitCollection();
void atexit_sConsoleDefaultINIFile();
void atexit_atonexit(void (*cleanup)());

void init_sConsoleDefaultINIFile()
{
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    *context = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&sConsoleDefaultINIFile);
    *context = previous;
    return atexit_atonexit(atexit_sConsoleDefaultINIFile);
}
}   // namespace ns_init_sConsoleDefaultINIFile

// @f4 0x142ac7570  game/interface/menus/Console.cpp:85
namespace ns_init_sConsoleINIFile {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sConsoleINIFile;   // INISetting "sConsoleINI:Menu"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sConsoleINIFile();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sConsoleINI:Menu": registers it with the INISettingCollection.
// src: STRING "sConsoleINI:Menu" (the key of the setting at sConsoleINIFile)
void InitINISetting_sConsoleINI_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sConsoleINIFile);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sConsoleINIFile);
}
}   // namespace ns_init_sConsoleINIFile

// @f4 0x142ac75d0  game/interface/menus/Console.cpp:87
namespace ns_init_sConsoleNetworkPath {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sConsoleNetworkPath;   // INISetting "sConsoleNetworkPath:Menu"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sConsoleNetworkPath();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sConsoleNetworkPath:Menu": registers it with the INISettingCollection.
// src: STRING "sConsoleNetworkPath:Menu" (the key of the setting at sConsoleNetworkPath)
void InitINISetting_sConsoleNetworkPath_Menu()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sConsoleNetworkPath);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sConsoleNetworkPath);
}
}   // namespace ns_init_sConsoleNetworkPath

// @f4 0x142ac7630  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Console {
extern float fBS2HkScaleSC_Console;
extern float vBS2HkScaleSC_Console;
extern float vBS2HkScaleSC_m128_f32_1_Console;
extern float vBS2HkScaleSC_m128_f32_2_Console;

void init_bhkConvert_vBS2HkScaleSC_Console()
{
	vBS2HkScaleSC_Console = fBS2HkScaleSC_Console;
	vBS2HkScaleSC_m128_f32_1_Console = fBS2HkScaleSC_Console;
	vBS2HkScaleSC_m128_f32_2_Console = fBS2HkScaleSC_Console;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Console

// @f4 0x142ac7660  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_Console;
extern float vHk2BSScaleSC_Console;
extern float vHk2BSScaleSC_m128_f32_1_Console;
extern float vHk2BSScaleSC_m128_f32_2_Console;

void init_bhkConvert_vHk2BSScaleSC_Console()
{
	vHk2BSScaleSC_Console = fHk2BSScaleSC_Console;
	vHk2BSScaleSC_m128_f32_1_Console = fHk2BSScaleSC_Console;
	vHk2BSScaleSC_m128_f32_2_Console = fHk2BSScaleSC_Console;
}

// @f4 0x142bf0950
namespace ns_atexit_Console_ConsolePickRefs {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray Console_ConsolePickRefs;
void BSTArray_DestructItems_BGSProcedureStayAway(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_Console_ConsolePickRefs()
{
    if (Console_ConsolePickRefs.heap.data) {
        BSTArray_DestructItems_BGSProcedureStayAway(&Console_ConsolePickRefs, 0, Console_ConsolePickRefs.base.size);
        Console_ConsolePickRefs.heap.Deallocate();
        Console_ConsolePickRefs.base.size = 0;
    }
    BSTArrayBase_dtor(&Console_ConsolePickRefs.base);
    BSTArrayHeapAllocator_dtor(&Console_ConsolePickRefs.heap);
}
}   // namespace ns_atexit_Console_ConsolePickRefs

// @f4 0x142bf09b0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Console()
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

// @f4 0x142bf0a70
namespace ns_atexit_Console_QueuedCommandArray {
struct Form
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct ScriptList
{
    void* value;
    ScriptList* next;
};
class TESQuest;
struct Script : Form
{
    SCRIPT_HEADER header;
    char* source;
    uint8_t* bytecode;
    float profilerTimer;
    float questDelay;
    float elapsedSeconds;
    TESQuest* quest;
    ScriptList references;
    ScriptList variables;
};

struct ScriptPair
{
    Script first;
    Script second;
};

extern ScriptPair* Console_QueuedCommandArray;
extern uint32_t Console_QueuedCommandArray_iSize;
void Script_dtor(Script* script);
void BSTArrayHeapAllocator_Deallocate(ScriptPair** data);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ScriptPair** data);

void atexit_Console_QueuedCommandArray()
{
    if (ScriptPair* pair = Console_QueuedCommandArray)
    {
        uint32_t count = Console_QueuedCommandArray_iSize;
        if (count)
        {
            size_t remaining = count;
            do
            {
                Script_dtor(&pair->second);
                Script_dtor(&pair->first);
                ++pair;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&Console_QueuedCommandArray);
        Console_QueuedCommandArray_iSize = 0;
    }
    BSTArrayBase_dtor(&Console_QueuedCommandArray_iSize);
    return BSTArrayHeapAllocator_dtor(&Console_QueuedCommandArray);
}
}   // namespace ns_atexit_Console_QueuedCommandArray

// @f4 0x142bf0af0
namespace ns_atexit_Console_spNonRefPick3D {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* Console_spNonRefPick3D;

void atexit_Console_spNonRefPick3D()
{
    NiRefObject* object = Console_spNonRefPick3D;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_Console_spNonRefPick3D

// @f4 0x142bf0b10
namespace ns_atexit_ConsoleHotkeyArray {
extern BSTArrayHeapAllocator ConsoleHotkeyArray_2;
extern BSTArrayBase ConsoleHotkeyArray_iSize;
void ConsoleHotkey_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145adb468: its items (ConsoleHotkey_dtor), its block, then the base and allocator.
void atexit_ConsoleHotkeyArray()
{
    char* item = static_cast<char*>(ConsoleHotkeyArray_2.data);
    if (item) {
        uint32_t count = ConsoleHotkeyArray_iSize.size;
        if (count) {
            size_t n = count;
            do {
                ConsoleHotkey_dtor(item);
                item += 0x30;
            } while (--n);
        }
        ConsoleHotkeyArray_2.Deallocate();
        ConsoleHotkeyArray_iSize.size = 0;
    }
    BSTArrayBase_dtor(&ConsoleHotkeyArray_iSize);
    BSTArrayHeapAllocator_dtor(&ConsoleHotkeyArray_2);
}
}   // namespace ns_atexit_ConsoleHotkeyArray

// @f4 0x142bf0b80
namespace ns_atexit_ConsoleMacroArray {
// `dynamic atexit destructor for 'ConsoleMacroArray'`  // src: PDB 1.10.155

extern unsigned __int64 ConsoleMacroArray; // ConsoleMacroArray data buffer
extern unsigned ConsoleMacroArray_iSize;         // ConsoleMacroArray element count

void ConsoleMacro_dtor(void* element);                    // ~ConsoleMacro
void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator); // Deallocate
void BSTArrayBase_dtor(BSTArrayBase* base);               // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // ~BSTArrayHeapAllocator

void atexit_ConsoleMacroArray()
{
    unsigned char (*pBuffer)[0x30] = (unsigned char (*)[0x30])ConsoleMacroArray; // src: PDB 1.10.155
    if (pBuffer != nullptr) {
        unsigned count = ConsoleMacroArray_iSize;
        if (count != 0) {
            __int64 remaining = count;
            do {
                ConsoleMacro_dtor(pBuffer++);
                --remaining;
            } while (remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate((BSTArrayHeapAllocator*)&ConsoleMacroArray);
        ConsoleMacroArray_iSize = 0;
    }
    BSTArrayBase_dtor((BSTArrayBase*)&ConsoleMacroArray_iSize);
    BSTArrayHeapAllocator_dtor((BSTArrayHeapAllocator*)&ConsoleMacroArray);
}
}   // namespace ns_atexit_ConsoleMacroArray

// @f4 0x142bf0bf0
namespace ns_atexit_UserEvents_QPickNext_PickNextStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPickNext_PickNextStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPickNext_PickNextStr() { BSFixedString_dtor(&UserEvents_QPickNext_PickNextStr); }
}   // namespace ns_atexit_UserEvents_QPickNext_PickNextStr

// @f4 0x142bf0c00
namespace ns_atexit_UserEvents_QPickPrevious_PickPreviousStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPickPrevious_PickPreviousStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPickPrevious_PickPreviousStr() { BSFixedString_dtor(&UserEvents_QPickPrevious_PickPreviousStr); }
}   // namespace ns_atexit_UserEvents_QPickPrevious_PickPreviousStr

// @f4 0x142bf0c10
namespace ns_atexit_bUseConsoleHotkeys {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseConsoleHotkeys;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseConsoleHotkeys:Menu" (the key of the setting at bUseConsoleHotkeys)
void DestroyINISetting_bUseConsoleHotkeys_Menu()
{
	bUseConsoleHotkeys = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseConsoleHotkeys));
	Setting_dtor(&bUseConsoleHotkeys);
}
}   // namespace ns_atexit_bUseConsoleHotkeys

// @f4 0x142bf0c50
namespace ns_atexit_iConsoleHistoryCharBufferSize {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iConsoleHistoryCharBufferSize;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iConsoleHistoryCharBufferSize:Menu" (the key of the setting at iConsoleHistoryCharBufferSize)
void DestroyINISetting_iConsoleHistoryCharBufferSize_Menu()
{
	iConsoleHistoryCharBufferSize = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iConsoleHistoryCharBufferSize));
	Setting_dtor(&iConsoleHistoryCharBufferSize);
}
}   // namespace ns_atexit_iConsoleHistoryCharBufferSize

// @f4 0x142bf0c90
namespace ns_atexit_iConsoleSelectedRefColor {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iConsoleSelectedRefColor;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iConsoleSelectedRefColor:Menu" (the key of the setting at iConsoleSelectedRefColor)
void DestroyINISetting_iConsoleSelectedRefColor_Menu()
{
	iConsoleSelectedRefColor = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iConsoleSelectedRefColor));
	Setting_dtor(&iConsoleSelectedRefColor);
}
}   // namespace ns_atexit_iConsoleSelectedRefColor

// @f4 0x142bf0cd0
namespace ns_atexit_iConsoleSizeScreenPercent {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iConsoleSizeScreenPercent;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iConsoleSizeScreenPercent:Menu" (the key of the setting at iConsoleSizeScreenPercent)
void DestroyINISetting_iConsoleSizeScreenPercent_Menu()
{
	iConsoleSizeScreenPercent = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iConsoleSizeScreenPercent));
	Setting_dtor(&iConsoleSizeScreenPercent);
}
}   // namespace ns_atexit_iConsoleSizeScreenPercent

// @f4 0x142bf0d10
namespace ns_atexit_iConsoleTextSize {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iConsoleTextSize;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iConsoleTextSize:Menu" (the key of the setting at iConsoleTextSize)
void DestroyINISetting_iConsoleTextSize_Menu()
{
	iConsoleTextSize = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iConsoleTextSize));
	Setting_dtor(&iConsoleTextSize);
}
}   // namespace ns_atexit_iConsoleTextSize

// @f4 0x142bf0d50
namespace ns_atexit_rConsoleHistoryTextColor {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

extern SettingT<INISettingCollection> rConsoleHistoryTextColor;

// Exit-time destructor of one INI setting; its name is not known yet.
void atexit_rConsoleHistoryTextColor()
{
    rConsoleHistoryTextColor.~SettingT();
}
}   // namespace ns_atexit_rConsoleHistoryTextColor

// @f4 0x142bf0d90
namespace ns_atexit_rConsoleTextColor {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* rConsoleTextColor;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "rConsoleTextColor:Menu" (the key of the setting at rConsoleTextColor)
void DestroyINISetting_rConsoleTextColor_Menu()
{
	rConsoleTextColor = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&rConsoleTextColor));
	Setting_dtor(&rConsoleTextColor);
}
}   // namespace ns_atexit_rConsoleTextColor

// @f4 0x142bf0dd0
namespace ns_atexit_sConsoleDefaultINIFile {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* sConsoleDefaultINIFile;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sConsoleDefaultINI:Menu" (the key of the setting at sConsoleDefaultINIFile)
void DestroyINISetting_sConsoleDefaultINI_Menu()
{
	sConsoleDefaultINIFile = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&sConsoleDefaultINIFile));
	Setting_dtor(&sConsoleDefaultINIFile);
}
}   // namespace ns_atexit_sConsoleDefaultINIFile

// @f4 0x142bf0e10
namespace ns_atexit_sConsoleINIFile {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* sConsoleINIFile;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sConsoleINI:Menu" (the key of the setting at sConsoleINIFile)
void DestroyINISetting_sConsoleINI_Menu()
{
	sConsoleINIFile = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&sConsoleINIFile));
	Setting_dtor(&sConsoleINIFile);
}
}   // namespace ns_atexit_sConsoleINIFile

// @f4 0x142bf0e50
namespace ns_atexit_sConsoleNetworkPath {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* sConsoleNetworkPath;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sConsoleNetworkPath:Menu" (the key of the setting at sConsoleNetworkPath)
void DestroyINISetting_sConsoleNetworkPath_Menu()
{
	sConsoleNetworkPath = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&sConsoleNetworkPath));
	Setting_dtor(&sConsoleNetworkPath);
}
}   // namespace ns_atexit_sConsoleNetworkPath
