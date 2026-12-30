// Functions of game/interface/menus/TerminalMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include <new>
#include <cstdint>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <wchar.h>
#include "shared/AllocatorStub.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ReadWriteLock.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/Task.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "BSTEventSource.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "shared/FixedString.h"
#include "NiPointer.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BGSLocalizedString.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "Actor.h"
#include "shared/BSStringT.h"
#include "types/BSFixedStringCS.h"
#include "types/ExtraDataList.h"
#include "types/TESConditionItem.h"
#include "types/UI.h"
#include "types/MessageMenuManager.h"
#include "types/ScrapHeap.h"
#include "shared/PipboyValue.h"
#include "types/ContainerItemExtra.h"
#include "shared/TESCondition.h"
#include "types/TerminalMenu.h"
#include "types/TerminalMenuButtons.h"
#include "enums/BSContainer.h"
#include "enums/INPUT_EVENT_TYPE.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/UserEvents.h"
#include "enums/WARNING_TYPES.h"
#include "types/BGSEntryPoint.h"

// @f4 0x140bc6cd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TerminalMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TerminalMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TerminalMenu_lambda_3917b636_operator_call

// @f4 0x140bc6d20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TerminalMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool TerminalMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_TerminalMenu_lambda_4b841932_operator_call

// @f4 0x140bc6d70  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_TerminalMenu_lambda_c8d06e01_operator_call {
struct BGSBaseAlias {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// TerminalMenu_lambda_c8d06e01_operator_call: notify the optional object, then report success.
int TerminalMenu_lambda_c8d06e01_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias) apAlias->Notify();
    return BSContainer::Continue;
}
}   // namespace ns_TerminalMenu_lambda_c8d06e01_operator_call

// @f4 0x140bc6da0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int TerminalMenu_lambda_c8d06e01_helper_func_cdecl(BGSBaseAlias* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140bc70c0  game/interface/menus/TerminalMenu.cpp:1356
namespace ns_TerminalMenu_dtor {
// src: PC_PDB_2019 0x140bc70c0

class BSFixedString {
public:
    const char* data;
};

class Value {
public:
    void* object;
    uint32_t flags;
    uint8_t pad0c[4];
    void* unk10;
    uint8_t unk18[8];
};

class IntrusiveHandle {
public:
    virtual void release(int flags) = 0;
    volatile long refCount;
    uint8_t pad0c[4];
    uint32_t state;
    void* payload;
};

class MaskedObject {
public:
    void** vtable;
    volatile long refCount;
};

class GlobalHolder {
public:
    uint8_t pad00[0x20];
    MaskedObject object;
};

class Renderer;


class BSInputEventUser {
public:
    virtual void inputFn0();
};

class GameMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    virtual ~GameMenuBase() throw();
    uint8_t pad18[0x30];
};

class TerminalMenu : public GameMenuBase {
public:
    virtual ~TerminalMenu() throw();

    BSFixedString menuName;                 // 0x48
    uint8_t pad50[0x90];
    Value values[6];               // 0xe0
    BSTArrayHeapAllocator alloc1a0;
    BSTArrayBase base1b0;
    uint8_t culled1b8[0x18];
    BSTArrayHeapAllocator alloc1d0;
    BSTArrayBase base1e0;
    uint8_t map1e8[0x30];
    IntrusiveHandle* handle;                // 0x218
    uint8_t display220[8];
};

extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern GlobalHolder* TerminalMenuUtils_spTerminalRef;
extern void* TerminalMenuUtils_pDefaultTerminalObj;
extern void* TerminalMenuUtils_pTerminalObj;
extern uint32_t HackingGame_TerminalMenuObj_Type;
extern void* HackingGame_TerminalMenuObj_mValue_IValue;
extern Value HackingGame_TerminalMenuObj;
extern void* TerminalMenuUtils_pHolotapeMovie;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

extern "C" void ControlMap_PopInputContext(void*, uint32_t);
extern "C" void* HUDMode_QTerminalMode();
extern "C" void SendHUDMessage_PopHudMode(void*);
extern "C" Renderer* Interface3D_Renderer_GetByName(const BSFixedString&);
extern "C" void Interface3D_Renderer_Release(Renderer*);
extern "C" const BSFixedString& InterfaceStrings_QTerminalMenu();
extern "C" const BSFixedString& InterfaceStrings_QTerminalRenderOverride();
extern "C" const BSFixedString& InterfaceStrings_QPipboyMenu();
extern "C" void BSUIMessageData_SendUIStringBoolMessage(const BSFixedString&, uint32_t, const BSFixedString&, bool);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, Value*, void*);
extern "C" void Scaleform_GFx_Movie_Release(void*);
extern "C" void UIMessageQueue_AddMessage(void*, const BSFixedString&, uint32_t);
extern "C" BSFixedString* BSFixedString_ctor_char(BSFixedString*, const char*);
extern "C" void BSFixedString_dtor(BSFixedString*);
extern "C" void BSScaleformExternalTexture_dtor(void*);
extern "C" void BSTScatterTableBase_dtor_TerminalMenu(void*);
extern "C" void BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor(void*);
extern "C" void BSTArrayBase_dtor(BSTArrayBase*);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

static inline void ReleaseHandle(IntrusiveHandle* handle, int flags)
{
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->release(flags);
}

static inline void DestroyArray(BSTArrayHeapAllocator* allocator, BSTArrayBase* base)
{
    if (allocator->data) {
        allocator->Deallocate();
        base->size = 0;
    }
    BSTArrayBase_dtor(base);
    BSTArrayHeapAllocator_dtor(allocator);
}

static inline void DestroyArrayDerived(BSTArrayHeapAllocator* allocator)
{
    BSTArrayBase* base = (BSTArrayBase*)((char*)allocator + 0x10);
    if (allocator->data) {
        allocator->Deallocate();
        base->size = 0;
    }
    BSTArrayBase_dtor(base);
    BSTArrayHeapAllocator_dtor(allocator);
}

TerminalMenu::~TerminalMenu()
{
    int32_t negativeOne = -1;

    IntrusiveHandle* first = this->handle;
    first->state = (uint32_t)negativeOne;
    first->payload = 0;
    IntrusiveHandle* handle = this->handle;
    if (handle) {
        this->handle = 0;
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->release((int)(negativeOne + 2));
    }

    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_VIRT_CONTROLLER);
    SendHUDMessage_PopHudMode(HUDMode_QTerminalMode());

    GlobalHolder* holder = TerminalMenuUtils_spTerminalRef;
    if (holder) {
        TerminalMenuUtils_spTerminalRef = 0;
        MaskedObject* object = &holder->object;
        long oldValue = _InterlockedExchangeAdd(&object->refCount, (long)negativeOne);
        if (((oldValue - 1) & 0x3ff) == 0)
            ((void (*)(MaskedObject*))object->vtable[1])(object);
    }

    TerminalMenuUtils_pDefaultTerminalObj = 0;
    TerminalMenuUtils_pTerminalObj = 0;

    Renderer* renderer = Interface3D_Renderer_GetByName(this->menuName);
    if (renderer && this->menuName.data == InterfaceStrings_QTerminalMenu().data) {
        Interface3D_Renderer_Release(renderer);
    } else {
        const BSFixedString& overrideName = InterfaceStrings_QTerminalRenderOverride();
        const BSFixedString& pipboyName = InterfaceStrings_QPipboyMenu();
        BSUIMessageData_SendUIStringBoolMessage(pipboyName, UIMT_UPDATE, overrideName, false);
    }

    uint8_t globalBit = (uint8_t)(HackingGame_TerminalMenuObj_Type >> 6);
    if (globalBit & 1) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(HackingGame_TerminalMenuObj.object, &HackingGame_TerminalMenuObj, HackingGame_TerminalMenuObj_mValue_IValue);
        HackingGame_TerminalMenuObj.object = 0;
    }

    void* pending = TerminalMenuUtils_pHolotapeMovie;
    HackingGame_TerminalMenuObj_Type = 0;
    if (pending)
        Scaleform_GFx_Movie_Release(pending);
    TerminalMenuUtils_pHolotapeMovie = 0;

    void* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    BSFixedString buttons;
    BSFixedString* result = BSFixedString_ctor_char(&buttons, "TerminalMenuButtons");
    UIMessageQueue_AddMessage(queue, *result, UIMT_HIDE);
    BSFixedString_dtor(&buttons);

    BSScaleformExternalTexture_dtor((void*)((char*)this + 0x220));
    ReleaseHandle(this->handle, 1);

    BSTScatterTableBase_dtor_TerminalMenu((void*)((char*)this + 0x1f0));
    DestroyArray(&this->alloc1d0, &this->base1e0);

    BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_dtor((void*)((char*)this + 0x1b8));
    DestroyArrayDerived(&this->alloc1a0);

    int index = 5;
    Value* value = this->values + 6;
    do {
        uint32_t flags = (value - 1)->flags;
        --value;
        uint8_t bit = (uint8_t)(flags >> 6);
        if (bit & 1) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value->object, value, value->unk10);
            value->object = 0;
        }
        --index;
        value->flags = 0;
    } while (index >= 0);
}
}   // namespace ns_TerminalMenu_dtor

// @f4 0x140bc7340  game/interface/menus/TerminalMenu.cpp:1384


void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(TerminalMenu* menu, const char* name, int index);

void TerminalMenu::MapCodeObjectFunctions()
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "RegisterTerminalElements", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PlaySound", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "ActivateScrollSound", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "OnMenuItemSelect", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetHackingBoardCharWidth", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetHackingBoardCharHeight", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetDisplayImageTextureName", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "SelectHackingWord", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "ValidateHackingWord", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetStartingListPosition", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetNumGuesses", 11);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetDisplayRate", 12);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "HolotapeActivate", 13);
}


// @f4 0x140bc93e0  game/interface/menus/TerminalMenu.cpp:2132
namespace ns_TerminalMenu_SetElementVisibility {
// src: PC_PDB_2019 0x140bc93e0 (function name, parameters and the local)
// src: PDB 1.10.155 (class, struct, enumeration, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enumeration)
        enum EdgeAAMode
        {
        };

        // src: PDB 1.10.155 (class template, the matrix data; the floats are 16-byte aligned)
        template <class T>
        class Matrix3x4Data
        {
        public:
            T M[3][4];
        };

        // src: PDB 1.10.155 (the float specialization: the rows are 16-byte aligned)
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (class template, base, the default constructor, Clear and SetIdentity). Written after the
        // Scaleform GFx 4.3 source, in our own words.
        template <class T>
        class Matrix3x4 : public Matrix3x4Data<T>
        {
        public:
            using Matrix3x4Data<T>::M;

            Matrix3x4() { SetIdentity(); }

            void Clear()
            {
                for (int aiRow = 0; aiRow < 3; ++aiRow)
                {
                    for (int aiColumn = 0; aiColumn < 4; ++aiColumn)
                        M[aiRow][aiColumn] = 0;
                }
            }

            void SetIdentity()
            {
                Clear();

                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
            }
        };

        // src: PDB 1.10.155 (class template, the matrix data; the floats are 16-byte aligned)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        // src: PDB 1.10.155 (the float specialization: the rows are 16-byte aligned)
        template <>
        class Matrix4x4Data<float>
        {
        public:
            __declspec(align(16)) float M[4][4];
        };

        // src: PDB 1.10.155 (class template, base, the default constructor, Clear and SetIdentity). Written after the
        // Scaleform GFx 4.3 source, in our own words.
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            using Matrix4x4Data<T>::M;

            Matrix4x4() { SetIdentity(); }

            void Clear()
            {
                for (int aiRow = 0; aiRow < 4; ++aiRow)
                {
                    for (int aiColumn = 0; aiColumn < 4; ++aiColumn)
                        M[aiRow][aiColumn] = 0;
                }
            }

            void SetIdentity()
            {
                Clear();

                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }
        };    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its nested DisplayInfo and ObjectInterface, and the layout)
        class Value
        {
        public:
            // src: PDB 1.10.155 (class: the display properties, the default constructor and SetVisible; the library forces
            // SetVisible and its flag setter inline). Written after the Scaleform GFx 4.3 source, in our own words.
            class DisplayInfo
            {
            public:
                enum Flags
                {
                    V_visible = 0x40
                };

                DisplayInfo() : VarsSet(0) {}

                __forceinline void SetVisible(bool abVisible)
                {
                    SetFlags(V_visible);
                    Visible = abVisible;
                }

            private:
                double X;
                double Y;
                double Rotation;
                double XScale;
                double YScale;
                double Alpha;
                double Z;
                double XRotation;
                double YRotation;
                double ZScale;
                double FOV;
                Render::Matrix3x4<float> ViewMatrix3D;
                Render::Matrix4x4<float> ProjectionMatrix3D;
                Render::EdgeAAMode EdgeAAMode;
                unsigned short VarsSet;
                bool Visible;

                __forceinline void SetFlags(unsigned int auiFlags) { VarsSet |= auiFlags; }
            };

        protected:
            // src: PDB 1.10.155 (class: the two display-info calls)
            class ObjectInterface
            {
            public:
                // src: PC_PDB_2019 0x1420a5240
                bool GetDisplayInfo(void* apData, DisplayInfo* apInfo) const;
                // src: PC_PDB_2019 0x1420ceef0
                bool SetDisplayInfo(void* apData, const DisplayInfo& arInfo);
            };

        public:
            // src: PDB 1.10.155 (the wrappers, forced inline by the library)
            __forceinline bool GetDisplayInfo(DisplayInfo* apInfo) const
            {
                return pObjectInterface->GetDisplayInfo(mValue.pData, apInfo);
            }

            __forceinline bool SetDisplayInfo(const DisplayInfo& arInfo)
            {
                return pObjectInterface->SetDisplayInfo(mValue.pData, arInfo);
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            enum ValueType
            {
                VT_Undefined = 0x00
            };

            ValueType Type;
            unsigned char unknown00c[0x4];
            ValueUnion mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PDB 1.10.155 (class: the base; the size, 0xE0)
class GameMenuBase
{
public:
    unsigned char unknown000[0xe0];
};

// src: PC_PDB_2019 0x140bc93e0; src: PDB 1.10.155 (class, base, the nested enumeration and member; the size, 0x268)
class TerminalMenu : public GameMenuBase
{
public:
    enum Element
    {
        TME_HEADER_TEXT = 0,
        TME_WELCOME_TEXT = 1,
        TME_DISPLAY_TEXT = 2,
        TME_RESPONSE_TEXT = 3,
        TME_MENUITEM_LIST = 4,
        TME_DISPLAY_IMAGE = 5,
        TME_NUM_ELEMENTS = 6
    };

    void SetElementVisibility(Element aeElement, bool abVisible);

private:
    Scaleform::GFx::Value gfxMenuElements[6]; // E0
    unsigned char unknown1a0[0xc8];
};

void TerminalMenu::SetElementVisibility(Element aeElement, bool abVisible)
{
    Scaleform::GFx::Value::DisplayInfo disp;
    gfxMenuElements[aeElement].GetDisplayInfo(&disp);
    disp.SetVisible(abVisible);
    gfxMenuElements[aeElement].SetDisplayInfo(disp);
}
}   // namespace ns_TerminalMenu_SetElementVisibility

// @f4 0x140bc95b0  game/interface/menus/TerminalMenu.cpp:2152
namespace ns_TerminalMenu_SetWelcomeText {
struct BGSNote;
struct ExtraDataList;
struct ExtraTextDisplayData;

struct BSString
{
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct BGSTerminal
{
    char unk00[0x1d8];
    BSString WelcomeText;
};

struct DataHolder
{
    char unk00[0xa40];
    BGSNote* pCurrHolotape;
};

struct GlobalObject
{
    char unk00[0xe0];
    BGSTerminal* pObjectReference;
    char unke8[0x18];
    ExtraDataList* pExtraList;
};

struct GFxValue
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk0c;
    const char* pString;

    bool IsStringManaged() const;
};

inline bool GFxValue::IsStringManaged() const
{
    return ((Type >> 6) & 1) != 0;
}

struct AutoScrapBuffer
{
    char* pPtr;
};

struct TerminalMenu
{
    char unk00[0x20];
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk2c;
    void* pStringManaged;
    void SetWelcomeText();
};

extern "C" {
extern BGSTerminal* TerminalMenuUtils_pDefaultTerminalObj;
struct GlobalRef
{
    GlobalObject* m_pObject;
};
extern GlobalRef TerminalMenuUtils_spTerminalRef;
extern DataHolder* pPlayer_2;
extern const char str_empty[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer*);
void MemoryManager_UpdateInitState(void*, unsigned int*);
void MemoryManager_Deallocate(void*, void*, bool);
BGSTerminal* BGSNote_GetNoteTerminal(BGSNote*);
const char* BGSLocalizedString_QString(const BSString*);
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString*, const char*, uint64_t);
ExtraTextDisplayData* ExtraDataList_GetTextData(ExtraDataList*);
void ExtraTextDisplayData_ReplaceTagsInString(ExtraTextDisplayData*, BSString*);
void TerminalMenu_SetElementVisibility(TerminalMenu*, uint32_t, bool);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void*, void*, const char*, const GFxValue&, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, GFxValue*, const char*);
}

void TerminalMenu::SetWelcomeText() // src: PC_PDB_2019 0x140bc95b0
{
    BGSTerminal* terminal;
    if (TerminalMenuUtils_spTerminalRef.m_pObject != nullptr)
        terminal = TerminalMenuUtils_spTerminalRef.m_pObject->pObjectReference;
    else
    {
        terminal = TerminalMenuUtils_pDefaultTerminalObj;
        if (terminal == nullptr)
        {
            BGSNote* note = pPlayer_2->pCurrHolotape;
            if (note == nullptr)
                return;
            terminal = BGSNote_GetNoteTerminal(note);
            if (terminal == nullptr)
                return;
        }
    }
    if (terminal == nullptr)
        return;

    const char* localized = BGSLocalizedString_QString(&terminal->WelcomeText);

    int64_t v = 0;
    BSString strwelcomeText;
    strwelcomeText.pString = nullptr;
    strwelcomeText.sLen = 0;
    strwelcomeText.sMaxLen = 0;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&strwelcomeText, localized, 0);

    char* textPtr = strwelcomeText.pString;
    if (strwelcomeText.sLen == 0xffff)
    {
        v = -1;
        do
        {
            ++v;
        } while (textPtr[v] != 0);
    }
    else
        v = strwelcomeText.sLen;

    AutoScrapBuffer buffer;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, (uint64_t)(uint32_t)v + 1, 8);

    const char* fallbackString = str_empty;
    const char* string = fallbackString;
    if (strwelcomeText.pString != nullptr)
        string = strwelcomeText.pString;
    char* output = buffer.pPtr;
    for (; string != nullptr; ++string)
    {
        char ch = *string;
        if (*string == 0)
            break;
        if (ch != 13)
            *output++ = ch;
    }
    *output = 0;

    BSStringT_char_1_DynamicMemoryManagementPol_Set(&strwelcomeText, buffer.pPtr, 0);
    MemoryManager_AutoScrapBuffer_dtor(&buffer);

    if (TerminalMenuUtils_spTerminalRef.m_pObject != nullptr)
    {
        ExtraDataList* extraList = TerminalMenuUtils_spTerminalRef.m_pObject->pExtraList;
        ExtraTextDisplayData* textData = ExtraDataList_GetTextData(extraList);
        if (textData != nullptr)
            ExtraTextDisplayData_ReplaceTagsInString(textData, &strwelcomeText);
    }

    const char* displayString = fallbackString;
    if (strwelcomeText.pString != nullptr)
        displayString = strwelcomeText.pString;

    GFxValue value;
    value.pObjectInterface = nullptr;
    value.Type = 6;
    value.pString = displayString;
    bool displayAsText = (Type & 0x8f) == 10;

    Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, pStringManaged, "welcomeText", value, displayAsText);

    if (value.IsStringManaged())
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.pObjectInterface, &value, value.pString);

    TerminalMenu_SetElementVisibility(this, ::TerminalMenu::TME_WELCOME_TEXT, true);

    char* oldString = strwelcomeText.pString;
    if (oldString != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldString, false);
    }
}
}   // namespace ns_TerminalMenu_SetWelcomeText

// @f4 0x140bc97c0  game/interface/menus/TerminalMenu.cpp:2166
namespace ns_TerminalMenu_SetBodyText {
class ExtraTextDisplayData;
class TESObjectREFR {
    char referenceData[0x100];
public:
    ExtraDataList* spExtraList;
    ExtraDataList* GetExtraList() const { return spExtraList; }
};
class TESCondition {
    TESConditionItem* pHead;
public:
    bool IsTrue(TESObjectREFR*, TESObjectREFR*) const;
};
extern const char* BGSLocalizedString_QString(const BGSLocalizedString*);
struct BGSTerminal {
    struct BodyTextItem {
        BGSLocalizedString text;
        TESCondition conditions;
    };
    char noteData[0x1a0];
    struct BodyTextArray : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        BodyTextItem* begin() const { return empty() ? 0 : static_cast<BodyTextItem*>(data); }
        BodyTextItem* end() const { return empty() ? 0 : static_cast<BodyTextItem*>(data) + size; }
    } BodyTextItemA;
};
extern BGSTerminal* TerminalMenuUtils_pTerminalObj;
struct TerminalReference {
    TESObjectREFR* ptr;
    TESObjectREFR* get() const { return ptr; }
    TESObjectREFR* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};
extern TerminalReference TerminalMenuUtils_spTerminalRef;
extern TESObjectREFR* pPlayer_2;
extern const char str_empty[];
extern const char str_disableInput[]; // disableInput
extern ExtraTextDisplayData* ExtraDataList_GetTextData(const ExtraDataList*);
template<class Char, int Limit, class Policy>
class BSStringT {
public:
    Char* pString;
    unsigned short sLen, sMaxLen;
    bool Set(const Char*, size_t);
    const Char* c_str() const { return pString ? pString : str_empty; }
    unsigned int length() const { return sLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : sLen; }
};
typedef BSStringT<char,-1,DynamicMemoryManagementPol> DisplayString;
class ExtraTextDisplayData {
public:
    void ReplaceTagsInString(DisplayString&) const;
};
namespace Scaleform { namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool SetMember(void*, const char*, const Value&, bool);
        void ObjectRelease(Value*, void*);
    };
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union { bool boolean; void* object; } mValue;
    size_t DataAux;
    bool IsManagedValue() const { return (Type & 0x40) != 0; }
};
}}
class TerminalMenu {
public:
    enum Element { BodyText = 2 };
    char gameMenuBase[0xe0];
    Scaleform::GFx::Value gfxMenuElements[6];
    void SetBodyText() throw();
    void SetElementVisibility(Element, bool);
    void SetDisplayText(const char*);
};

// src: PC_PDB_2019 0x140bc97c0
void TerminalMenu::SetBodyText() throw()
{
    if (!TerminalMenuUtils_pTerminalObj)
        return;
    const char* text;
    BGSTerminal::BodyTextArray& items = TerminalMenuUtils_pTerminalObj->BodyTextItemA;
    for (BGSTerminal::BodyTextItem *item = items.begin(), *end = items.end(); item != end; ++item) {
        if (item->conditions.IsTrue(TerminalMenuUtils_spTerminalRef.get(), pPlayer_2)) {
            text = BGSLocalizedString_QString(&item->text);
            if (text) {
                if (*text)
                    goto display;
                break;
            }
        }
    }
    SetElementVisibility(BodyText, false);
    return;

display:
    DisplayString strdisplayText;
    strdisplayText.pString = 0;
    strdisplayText.sLen = strdisplayText.sMaxLen = 0;
    strdisplayText.Set(text, 0);
    {
        MemoryManager::AutoScrapBuffer buffer(size_t(strdisplayText.length()) + 1, 8);
        const char* in = strdisplayText.c_str();
        char* out = static_cast<char*>(buffer.pPtr);
        while (in && *in) {
            if (*in != '\r')
                *out++ = *in;
            ++in;
        }
        *out = 0;
        strdisplayText.Set(static_cast<char*>(buffer.pPtr), 0);
    }
    if (TerminalMenuUtils_spTerminalRef) {
        ExtraTextDisplayData* data = ExtraDataList_GetTextData(TerminalMenuUtils_spTerminalRef->GetExtraList());
        if (data)
            data->ReplaceTagsInString(strdisplayText);
    }
    Scaleform::GFx::Value& element = gfxMenuElements[4];
    Scaleform::GFx::Value value;
    value.pObjectInterface = 0;
    value.Type = 2;
    value.mValue.boolean = true;
    element.pObjectInterface->SetMember(element.mValue.object, str_disableInput, value, (element.Type & 0x8f) == 10);
    if (value.IsManagedValue())
        value.pObjectInterface->ObjectRelease(&value, value.mValue.object);
    SetDisplayText(strdisplayText.c_str());
    char* allocation = strdisplayText.pString;
    if (allocation)
        MemoryManager::Instance().Deallocate(allocation, false);
}
}   // namespace ns_TerminalMenu_SetBodyText

// @f4 0x140bca1e0  game/interface/menus/TerminalMenu.cpp:2416
namespace ns_TerminalMenu_SetResponseText {
// addr: 0x140bca1e0
// src: PC_PDB_2019 0x140bca1e0
// src: public symbol name, PC_PDB_2019 0x140bca1e0
// TerminalMenu::SetResponseText(apText, auiHowLongMS)

struct Value {
    void* pObjectInterface;
    uint32_t Type;
    uint32_t uiPad0c;
    const char* mValue;
};

struct TerminalMenu {
    uint8_t unk00[0x20];
    Value MenuObj;
    uint64_t MenuObj_DataAux;
    void* pUIMovie;
    uint8_t unk48[0x208];
    uint64_t uiResponseTextTimeout;
    void SetResponseText(const char* apText, uint32_t auiHowLongMS);
};

extern char str_empty;
extern char str_responseText;
extern uint64_t appTimer_uiLastTime;

void UIUtils_CreateManagedString(void* apMovie, Value* apValue, const char* apText);
void Scaleform_GFx_Value_ObjectInterface_SetMember(void* apObjectInterface, const char* apData, const char* apName, Value* apValue, bool abIsDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* apObjectInterface, Value* apValue, const char* apData);

void TerminalMenu::SetResponseText(const char* apText, uint32_t auiHowLongMS)
{
    const char* text = (apText != 0) ? apText : &str_empty;

    Value value;
    value.pObjectInterface = 0;
    value.Type = 0;
    UIUtils_CreateManagedString(pUIMovie, &value, text);

    Scaleform_GFx_Value_ObjectInterface_SetMember(MenuObj.pObjectInterface, MenuObj.mValue, &str_responseText, &value, (MenuObj.Type & 0x8F) == 0xA);
    if ((uint8_t)(value.Type >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.pObjectInterface, &value, value.mValue);

    if (*text != 0)
        uiResponseTextTimeout = auiHowLongMS + appTimer_uiLastTime;
    else
        uiResponseTextTimeout = 0;
}
}   // namespace ns_TerminalMenu_SetResponseText

// @f4 0x140bca4c0  game/interface/menus/TerminalMenu.cpp:2462
namespace ns_TerminalMenu_OnMenuItemPress {
namespace detail
{
    template <class T, bool B>
    class BSFixedString
    {
    public:
        const T* data;
    };
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& a_string);

struct TerminalOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

struct MenuItem
{
    uint64_t ItemText;
    detail::BSFixedString<char, true> text;
    uint64_t unSelectionResult;
    uint64_t Conditions;
    uint16_t usID;
};

struct TerminalMenuItem
{
    MenuItem* entry;
    TerminalOwner* owner;
};

struct TerminalSoundState
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t time18;
};

struct TerminalTextMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct TerminalTextInserter
{
};

struct TerminalMenu
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk028;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie_pObject;
    uint64_t CustomRendererName_pData;
    uint64_t MenuName_pData;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pFilterHolder__Myptr;
    uint64_t pButtonHintBar_mc__Myptr;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    BSTArrayHeapAllocator items;  // 1a0
    BSTArrayBase itemCount;       // 1b0
    uint32_t unk1b4;
    uint64_t CulledObjectsA_pBuffer;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t HistoryA_pBuffer;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    TerminalTextMap textMap;      // 1f0
    uint64_t textMapKey;          // 210
    TerminalSoundState* soundState; // 218
    uint64_t DisplayImage_spGamebryoTexture_m_pObject;
    uint64_t unk228;
    uint64_t DisplayImage_TexturePath_pData;
    uint64_t unk238;
    uint32_t state;               // 240
    uint32_t unk244;
    uint64_t nextUpdateTime;      // 248
    void OnMenuItemPress();
};

extern uint64_t appTimer_uiLastTime;
extern TerminalOwner* TerminalMenuUtils_pTerminalObj;
extern uint64_t TerminalMenuUtils_spTerminalRef;

uint32_t TerminalMenu_GetSelectedIndex(TerminalMenu* a_menu);
uint32_t BGSTerminal_MenuItem_GetResultType(MenuItem* a_entry, uint32_t a_arg);
uint32_t TerminalMenuUtils_GetCorrespondingMode(uint32_t a_value);
void TESObjectREFR_Events_SendTerminalMenuItemRun(uint32_t a_formID, uint16_t a_value, uint64_t a_arg, TerminalSoundState** a_out);
void UIUtils_PlayMenuSound_char(const char* a_sound);
bool BGSLocalizedString_QEmpty(const detail::BSFixedString<char, true>& a_string);
void TerminalMenu_SetResponseText(TerminalMenu* a_menu, const char* a_text, uint32_t a_time);
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt_TerminalMenu(TerminalTextMap* a_map, uint64_t a_key, uint32_t a_hash, TerminalOwner** a_owner, uint32_t* a_index, TerminalTextInserter* a_out);
void BSTScatterTableBase_Rehash_TerminalMenu(TerminalTextMap* a_map);
void TerminalMenu_ActivateList(TerminalMenu* a_menu, uint32_t a_arg);
void TerminalMenu_UpdateBackButtonText(TerminalMenu* a_menu);

void TerminalMenu::OnMenuItemPress()
{
    TerminalTextInserter result;
    uint32_t uiselectedIndex;
    uint32_t hash;
    TerminalOwner* key;
    uiselectedIndex = TerminalMenu_GetSelectedIndex(this);
    if (uiselectedIndex < itemCount.size) {
        uint64_t selected = uiselectedIndex;
        TerminalSoundState* sound = soundState;
        MenuItem* entry = static_cast<TerminalMenuItem*>(items.data)[selected].entry;
        sound->unk10 = TerminalMenuUtils_GetCorrespondingMode(BGSTerminal_MenuItem_GetResultType(entry, 0));
        sound->time18 = appTimer_uiLastTime + 5000;
        TerminalOwner* owner = static_cast<TerminalMenuItem*>(items.data)[selected].owner;
        TESObjectREFR_Events_SendTerminalMenuItemRun(owner ? owner->formID : TerminalMenuUtils_pTerminalObj->formID, entry->usID, TerminalMenuUtils_spTerminalRef, &soundState);
        UIUtils_PlayMenuSound_char("UITerminalCharEnter");
        UIUtils_PlayMenuSound_char("UITerminalHardDriveA");
        UIUtils_PlayMenuSound_char("UITerminalHardDriveB");
        nextUpdateTime = appTimer_uiLastTime + 500;
        if (!BGSLocalizedString_QEmpty(entry->text)) {
            TerminalMenu_SetResponseText(this, GetTextAfterLocalizationId(entry->text), 5000);
        }
        key = TerminalMenuUtils_pTerminalObj;
        BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uint64_t>(key), 0);
        uint32_t keyHash = hash;
        while (!BSTScatterTableKernel_SetAt_TerminalMenu(&textMap, textMapKey, keyHash, &key, &uiselectedIndex, &result)) {
            BSTScatterTableBase_Rehash_TerminalMenu(&textMap);
        }
        TerminalMenu_ActivateList(this, 0);
        state = 7;
        TerminalMenu_UpdateBackButtonText(this);
    }
}
}   // namespace ns_TerminalMenu_OnMenuItemPress

// @f4 0x140bca6a0  game/interface/menus/TerminalMenu.cpp:2621
namespace ns_TerminalMenu_ShouldHandleEvent {


extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;  // the UI singleton (modding community: UI::GetSingleton)

// src: reasoned layout from this function: the Pipboy manager (flags at +0x1C6, +0x1C7, a count at +0x1A8)
struct TerminalPipboyState {
    uint8_t unk000[0x1a8];
    uint32_t unk1A8;         // 1A8
    uint8_t unk1AC[0x1a];
    bool unk1C6;             // 1C6
    bool unk1C7;             // 1C7
};

// src: modding community (InputEvent: a device-specific code at +0x10)
struct InputEvent {
    uint8_t unk00[0x10];
    uint32_t eEventType;   // 10
};

class TerminalMenu;
extern TerminalPipboyState* BSTSingletonSDMBase_pinstanceS_PipboyManager;                                      // the Pipboy manager
const BSFixedString& InterfaceStrings_QTerminalHolotapeMenu();                                          // the menu that blocks input
bool IMenu_ShouldHandleEvent(TerminalMenu* menu, InputEvent* event);             // the base menu's check
bool TerminalMenuUtils_IsCloseMenuButtonEvent(InputEvent* event);                                 // the terminal's own check

// src: RTTI (slot 1 of TerminalMenu's vtable for its input handler); the function's name is not known. Takes the
// event only while the Pipboy manager is idle and the blocking menu is closed, by the base check or (for code 0) the
// terminal's own check.
bool TerminalMenu_ShouldHandleEvent(TerminalMenu* menu, InputEvent* apEvent)
{
    TerminalPipboyState* state = BSTSingletonSDMBase_pinstanceS_PipboyManager;
    if (state->unk1C6 || state->unk1C7 || state->unk1A8) {
        return false;
    }
    UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (ui->GetMenuOpen(InterfaceStrings_QTerminalHolotapeMenu())) {
        return false;
    }
    if (!IMenu_ShouldHandleEvent(menu, apEvent) && (apEvent->eEventType != IET_BUTTON || !TerminalMenuUtils_IsCloseMenuButtonEvent(apEvent))) {
        return false;
    }
    return true;
}
}   // namespace ns_TerminalMenu_ShouldHandleEvent

// @f4 0x140bcac00  game/interface/menus/TerminalMenu.cpp:2615
namespace ns_TerminalMenu_CanHandleWhenDisabled {
void BSFixedString_ctor_char(char**, const char*);
void atexit_atonexit(char*);
extern char atexit_UserEvents_QActivate_ActivateStr[];
extern char* UserEvents_QActivate_ActivateStr;
extern uint32_t UserEvents_QActivate_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool TerminalMenu_CanHandleWhenDisabled(char* self, char* apEvent)
{
    uint32_t value1 = UserEvents_QActivate_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        UserEvents_QActivate_local_static_guard = value2;
        BSFixedString_ctor_char(&UserEvents_QActivate_ActivateStr, "Activate");
        atexit_atonexit(atexit_UserEvents_QActivate_ActivateStr);
    }
    char* value6 = UserEvents_QActivate_ActivateStr;
    char* value7 = *reinterpret_cast<char**>((apEvent + 0x28));
    bool value8 = value7 == value6;
    return value8;
}
}   // namespace ns_TerminalMenu_CanHandleWhenDisabled

// @f4 0x140bcac60  game/interface/menus/TerminalMenu.cpp:2739
namespace ns_TerminalMenu_OnHolotapeActivate {
class BGSNote;

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self) throw();

struct ObjectRefHandle
{
    ObjectRefHandle() throw() : iBits(0) {}
    uint32_t iBits;
};

extern BGSNote* TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle(ObjectRefHandle& arhHolotapeOriginalRef, unsigned int& aruiCurrentHolotapeBaseID, unsigned short& arusCurrentHolotapeRefID) throw();

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apcMessageA, const char* apcSoundA, bool abThrottle, bool abWarning) throw();
}

struct BSScrapArrayAllocator
{
    BSScrapArrayAllocator() throw() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

struct ButtonArray : BSScrapArrayAllocator
{
    BSTArrayBase base;

    ButtonArray() throw() { BSTArrayBase_ctor(&base); }
    ~ButtonArray() throw();
};
extern void BSTArray_dtor_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator(ButtonArray* self) throw();
inline ButtonArray::~ButtonArray() throw() { BSTArray_dtor_BSStringT_char_1_DynamicMemoryManagementPol_BSScrapArrayAllocator(this); }

class IMessageBoxCallback;
extern void MessageMenuManager_Create_VariableButtons(MessageMenuManager* self, const char* apHeaderText, const char* apBodyText, IMessageBoxCallback* apCallback, int aWarningContext, const ButtonArray& arButtonNamesA, bool abModal, bool aEnsureUnique) throw();
extern const char str_empty[];

class __declspec(novtable) IMessageBoxCallback
{
public:
    IMessageBoxCallback() throw() : uiRefCount(0) {}
    virtual ~IMessageBoxCallback();
    long uiRefCount;
};

namespace TerminalMenuUtils
{
class HolotapeSelectionCallback : public IMessageBoxCallback
{
public:
    HolotapeSelectionCallback() throw()
    {
        BSTArrayHeapAllocator_ctor(&HolotapeAllocator);
        BSTArrayBase_ctor(&HolotapeBase);
    }
    virtual ~HolotapeSelectionCallback();

    BSTArrayHeapAllocator HolotapeAllocator;
    BSTArrayBase HolotapeBase;

    static void* operator new(size_t aSize) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), aSize, 0, false);
    }
    static void operator delete(void*) throw() {}
};
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) throw() : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer() throw()
    {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pObject;
};

struct HolotapeFunctor
{
    ButtonArray& ButtonA;
    TerminalMenuUtils::HolotapeSelectionCallback*& pholotapeSelectionPostProcessor;
};
extern int TerminalMenu_lambda_3b6d3d39_operator_call(HolotapeFunctor* self, BGSNote* apNote) throw();

template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
    explicit BSTArrayIterator(T* p) throw() : pCurrent(p) {}
    T& operator*() const throw() { return *pCurrent; }
    BSTArrayIterator& operator++() throw()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const throw() { return pCurrent != arOther.pCurrent; }
};

template <class T>
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() throw() { return Iterator(!size ? 0 : static_cast<T*>(data)); }
    Iterator end() throw() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

struct NoteOwner
{
    uint8_t pad00[0x4a8];
    PtrArray<BGSNote*> NoteA;
};

extern NoteOwner* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern const char* sTerminalNoHolotapes_uValue_str;
extern const char* sTerminalChooseHolotape_uValue_str;

class TerminalMenu
{
public:
    bool OnHolotapeActivate();
    void RemoveHolotape() throw();
    void PopulateList() throw();
};

// src: PC_PDB_2019 0x140bcac60
bool TerminalMenu::OnHolotapeActivate()
{
    unsigned short usRefID;
    ObjectRefHandle hHolotape;
    unsigned int uiBaseID;
    if (TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle(hHolotape, uiBaseID, usRefID)) {
        RemoveHolotape();
        PopulateList();
        return true;
    }

    ButtonArray ButtonA;
    TerminalMenuUtils::HolotapeSelectionCallback* pholotapeSelectionPostProcessor = new TerminalMenuUtils::HolotapeSelectionCallback;
    BSTSmartPointer<IMessageBoxCallback> spCallback(pholotapeSelectionPostProcessor);
    HolotapeFunctor functor = { ButtonA, pholotapeSelectionPostProcessor };
    for (BGSNote* pNote : BSTSingletonSDMBase_pinstanceS_PipboyDataManager->NoteA) {
        if (TerminalMenu_lambda_3b6d3d39_operator_call(&functor, pNote) != 1)
            break;
    }
    if (!ButtonA.base.size)
        SendHUDMessage::ShowHUDMessage(sTerminalNoHolotapes_uValue_str, 0, true, true);
    else
        MessageMenuManager_Create_VariableButtons(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, sTerminalChooseHolotape_uValue_str, pholotapeSelectionPostProcessor, WARN_INGAME_MESSAGE, ButtonA, false, false);
    return true;
}
}   // namespace ns_TerminalMenu_OnHolotapeActivate

// @f4 0x140bcaff0  game/interface/menus/TerminalMenu.cpp:2815
namespace ns_TerminalMenu_SwapMovies {
extern "C" void* Interface3D_Renderer_GetByName(void* member);
extern "C" void Interface3D_Renderer_SetViewport(void* found, void* job, void* data);

// A constant two-float value passed to the callback.  src: reasoned name
extern "C" uint8_t TerminalMenuUtils_RenderArea[];

// The job object whose virtual slot 9 is toggled.  src: reasoned name
class Movie {
public:
    virtual void unknown00();  // 0x00
    virtual void GetMovieDef();  // 0x08
    virtual void GetCurrentFrame();  // 0x10
    virtual void HasLooped();  // 0x18
    virtual void GotoFrame();  // 0x20
    virtual void GotoLabeledFrame();  // 0x28
    virtual void SetPlayState();  // 0x30
    virtual void GetPlayState();  // 0x38
    virtual void IsValid();  // 0x40
    virtual void SetFlag(bool enabled);  // 0x48
};

// The owner carrying the lookup member at 0x48.  src: reasoned name
struct JobOwner {
    char pad00[0x48];
    char lookup[1];  // 0x48
};

// Toggles both jobs around the owner lookup, feeding the found entry to the callback.  src: reasoned name
void JobOwner_Sync(JobOwner* self, Movie* arMovieToAdd, Movie* arMovieToRemove)
{
    arMovieToAdd->SetFlag(true);

    void* found = Interface3D_Renderer_GetByName(self->lookup);
    if (found != NULL)
        Interface3D_Renderer_SetViewport(found, arMovieToAdd, TerminalMenuUtils_RenderArea);

    arMovieToRemove->SetFlag(false);
}
}   // namespace ns_TerminalMenu_SwapMovies

// @f4 0x140bcb190  game/interface/menus/TerminalMenu.cpp:2850


void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void TerminalMenuButtons::MapCodeObjectFunctions()
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "BackLevel", 0xa);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "HolotapeActivate", 0xd);
}


// @f4 0x140bcb1d0  game/interface/menus/TerminalMenu.cpp:2858
namespace ns_TerminalMenuButtons_Call {
char* InterfaceStrings_QTerminalMenu();
void BSUIMessageData_SendUIStringMessage(char*, uint32_t, char*);
extern char TerminalMenuUtils_strBackLevel[];
extern char TerminalMenuUtils_strHolotapeActivate[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TerminalMenuButtons_Call(char* self, char* params)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((params + 0x30));
    if (value1 != 0xA) {
        if (value1 == 0xD) {
            char* result3 = InterfaceStrings_QTerminalMenu();
            BSUIMessageData_SendUIStringMessage(result3, UIMT_USER_EVENT, TerminalMenuUtils_strHolotapeActivate);
        }
        return;
    }
    char* result2 = InterfaceStrings_QTerminalMenu();
    BSUIMessageData_SendUIStringMessage(result2, UIMT_USER_EVENT, TerminalMenuUtils_strBackLevel);
}
}   // namespace ns_TerminalMenuButtons_Call

// @f4 0x140bcb4e0  game/ai/AIProcess.h:1380
namespace ns_TerminalMenu_lambda_d6076be8_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TerminalMenu_lambda_d6076be8_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TerminalMenu_lambda_d6076be8_operator_call

// @f4 0x140bcb510  game/ai/AIProcess.h:1395
namespace ns_TerminalMenu_lambda_7c64538a_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TerminalMenu_lambda_7c64538a_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TerminalMenu_lambda_7c64538a_operator_call

// @f4 0x140bcb530  game/interface/menus/TerminalMenu.cpp:219
namespace ns_TerminalMenuUtils_GetTopLevel {
class BGSTerminal;
struct Player {
    char pad000[0xe0];
    void* current;   // e0
};

struct Manager {
    char pad000[0xa40];
    void* handler;   // a40
};

extern Player* TerminalMenuUtils_spTerminalRef;
extern void* TerminalMenuUtils_pDefaultTerminalObj;
extern Manager* pPlayer_2;
void* BGSNote_GetNoteTerminal(void* handler);

void* TerminalMenuUtils_GetTopLevel()
{
    if (TerminalMenuUtils_spTerminalRef)
        return TerminalMenuUtils_spTerminalRef->current;
    void* v = TerminalMenuUtils_pDefaultTerminalObj;
    if (v)
        return v;
    void* h = pPlayer_2->handler;
    if (h)
        return BGSNote_GetNoteTerminal(h);
    return 0;
}
}   // namespace ns_TerminalMenuUtils_GetTopLevel

// @f4 0x140bcb580  game/interface/menus/TerminalMenu.cpp:236
namespace ns_TerminalMenuUtils_GetCorrespondingMode {
extern unsigned int S20_TerminalMenu;

struct Pair0bcb {
    int k;
    int v;
};

extern Pair0bcb pTerminalFlagMapA[4];

int __fastcall LocalFn(int aeFlag) {
    if (!(S20_TerminalMenu & 1)) {
        S20_TerminalMenu |= 1;
        pTerminalFlagMapA[0].k = 2;
        pTerminalFlagMapA[0].v = 3;
        pTerminalFlagMapA[1].k = 3;
        pTerminalFlagMapA[1].v = 4;
        pTerminalFlagMapA[2].k = 4;
        pTerminalFlagMapA[2].v = 5;
        pTerminalFlagMapA[3].k = 5;
        pTerminalFlagMapA[3].v = 6;
    }
    for (unsigned int i = 0; i < 4; ++i) {
        if (aeFlag == pTerminalFlagMapA[i].k) {
            return pTerminalFlagMapA[i].v;
        }
    }
    return -1;
}
}   // namespace ns_TerminalMenuUtils_GetCorrespondingMode

// @f4 0x140bcb6b0  game/interface/menus/TerminalMenu.cpp:276
namespace ns_TerminalMenuUtils_PrepareTextForDisplay {
extern __int64 TerminalMenuUtils_spTerminalRef;
__int64 ExtraDataList_GetTextData(__int64);
__int64 ExtraTextDisplayData_ReplaceTagsInString(__int64, __int64);
void TerminalMenuUtils_StripCarriageReturns();

__int64 TerminalMenuUtils_PrepareTextForDisplay(__int64 arString)
{
    TerminalMenuUtils_StripCarriageReturns();
    __int64 result = TerminalMenuUtils_spTerminalRef;
    if (result != 0) {
        result = ExtraDataList_GetTextData(*(__int64*)(result + 0x100));
        if (result != 0) {
            return ExtraTextDisplayData_ReplaceTagsInString(result, arString);
        }
    }
    return result;
}
}   // namespace ns_TerminalMenuUtils_PrepareTextForDisplay

// @f4 0x140bcb700  game/interface/menus/TerminalMenu.cpp:286
namespace ns_TerminalMenuUtils_GetPasswordLength {
// Returns the game setting object.  src: traced callee
extern "C" uint32_t BGSTerminal_GetHackDifficultyLockLevel(void* pFirst, void* pSecond);

// Clamps the slot index.  src: symbol (?GetClampedSlot@@YAII_N@Z)
uint32_t GetClampedSlot(uint32_t uSlot, bool bFlag);

// The first global object.  src: data in the executable
extern "C" void* TerminalMenuUtils_pTerminalObj;
// The second global object.  src: data in the executable
extern "C" void* TerminalMenuUtils_spTerminalRef;

// The object holding the flag word.  src: reasoned name
struct FlagObject {
    uint8_t m_pad00[0x14];
    volatile uint32_t m_uFlags14;   // +0x14
};

// Returns the clamped slot for the current setting.  src: reasoned name
//
// The flag word is volatile, so it keeps the game's 32-bit `mov ebx, [rdx+0x14]`
// plus byte-wide `and bl, 1` instead of cl's narrowed `movzx ebx, byte [...]`.
// Both globals are hoisted into locals first so the loads stay in the game's
// order (rdx, then rcx, then ebx).
uint32_t TerminalMenuUtils_GetPasswordLength()
{
    void* pFirst = TerminalMenuUtils_pTerminalObj;
    void* pSecond = TerminalMenuUtils_spTerminalRef;

    FlagObject* pObject = (FlagObject*)pSecond;
    bool bFlag = (pObject->m_uFlags14 & 1) != 0;

    uint32_t uSlot = BGSTerminal_GetHackDifficultyLockLevel(pFirst, pSecond);

    return GetClampedSlot(uSlot, bFlag);
}
}   // namespace ns_TerminalMenuUtils_GetPasswordLength

// @f4 0x140bcb740  game/interface/menus/TerminalMenu.cpp:290
namespace ns_TerminalMenuUtils_GetLoginScreenText {
extern char TerminalMenuUtils_pcLoginScreenTextA[0x104];
extern char str_s_s_8[];
extern char* sTerminalPasswordRequired_uValue_str;
extern char* sTerminalLogin_uValue_str;
extern unsigned __int64 uipwdpos;
extern void* TerminalMenuUtils_pTerminalObj;
extern void* TerminalMenuUtils_spTerminalRef;

int BSsprintf(char* buffer, size_t size, char const* format, ...);

enum LOCK_LEVEL
{
    LOCK_LEVEL_NONE = 0,
    LOCK_LEVEL_ADVANCED = 1
};

class TESObjectREFR
{
public:
    char pad00[0x14];
    unsigned int flags;
    unsigned int GetFlags() const { return flags; }
};

class BGSTerminal
{
public:
    LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR* ref);
};

namespace GamePlayFormulas
{
    unsigned int GetHackingWordLength(LOCK_LEVEL level, bool advanced);
}

inline unsigned __int64 GetPwdPos()
{
    return uipwdpos;
}

namespace TerminalMenuUtils
{
    char const* GetLoginScreenText();
}

// src: PC_PDB_2019 0x140bcb740
char const* TerminalMenuUtils::GetLoginScreenText()
{
    char* text = TerminalMenuUtils_pcLoginScreenTextA;
    if (!TerminalMenuUtils_pcLoginScreenTextA[0]) {
        BSsprintf(text, 0x104, str_s_s_8, sTerminalLogin_uValue_str, sTerminalPasswordRequired_uValue_str);
        _strupr_s(text, 0x104);
        uipwdpos = strlen(text) - 1;
    }
    TESObjectREFR* ref = (TESObjectREFR*)TerminalMenuUtils_spTerminalRef;
    BGSTerminal* terminal = (BGSTerminal*)TerminalMenuUtils_pTerminalObj;
    bool advanced = (ref->GetFlags() & 1) != 0;
    unsigned int count = GamePlayFormulas::GetHackingWordLength(terminal->GetHackDifficultyLockLevel(ref), advanced);
    unsigned __int64 pos = GetPwdPos();
    memset(text + pos, '*', count);
    text[GetPwdPos() + count] = 0;
    return text;
}
}   // namespace ns_TerminalMenuUtils_GetLoginScreenText

// @f4 0x140bcb980  game/interface/menus/TerminalMenu.cpp:319
void ExtraDataList_GetUniqueID(char*, char*, char*);
char* ExtraDataList_GetOriginalReference(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TerminalMenu_lambda_0be2aa1e_operator_call(char* self, char* arItem)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>(arItem);
    if (value1 != 0) {
        uint8_t value2 = *((value1 + 0x1A));
        if (value2 == 0x32) {
            char* value3 = *reinterpret_cast<char**>(self);
            *reinterpret_cast<char**>(value3) = value1;
            char* value4 = *reinterpret_cast<char**>((arItem + 0x8));
            char* value5 = *reinterpret_cast<char**>((self + 0x10));
            char* value6 = *reinterpret_cast<char**>((value4 + 0x18));
            char* value7 = *reinterpret_cast<char**>((self + 0x8));
            ExtraDataList_GetUniqueID(value6, value7, value5);
            char* value9 = *reinterpret_cast<char**>((arItem + 0x8));
            char* value10 = *reinterpret_cast<char**>((value9 + 0x18));
            char* result11 = ExtraDataList_GetOriginalReference(value10, &out1);
            char* value12 = *reinterpret_cast<char**>((self + 0x18));
            uint32_t value13 = *reinterpret_cast<uint32_t*>(result11);
            *reinterpret_cast<uint32_t*>(value12) = value13;
        }
    }
    return 0;
}

// @f4 0x140bcb9f0  game/interface/menus/TerminalMenu.cpp:337
namespace ns_TerminalMenuUtils_GetCurrentHolotape {
void TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle(uint32_t* first, uint32_t* second, uint8_t* third);

// Calls the worker with three scratch values, the first zeroed.
void TerminalMenuUtils_GetCurrentHolotape()
{
    uint32_t hunused = 0;
    uint32_t uiunused;
    uint8_t usunused;
    TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle(&hunused, &uiunused, &usunused);
}
}   // namespace ns_TerminalMenuUtils_GetCurrentHolotape

// @f4 0x140bcba20  game/interface/menus/TerminalMenu.cpp:346
namespace ns_TerminalMenuUtils_HasHolotapeSlot {
// src: PC_PDB_2019 0x140bcba20 (declaration types; members are read and written at byte offsets)

class TESObjectCONT;

class TESBoundObject {
public:
    uint8_t unk00[0x10];
};

class TESFurniture : public TESBoundObject {
public:
    TESObjectCONT* GetContainer() const;
};

class TESObjectREFR {
public:
    uint8_t unk00[0xe0];
    TESBoundObject* objectReference;  // E0: base object

    TESBoundObject* GetObjectReference() const { return objectReference; }
};


extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;  // the terminal reference

namespace TerminalMenuUtils {
    bool HasHolotapeSlot();
}

bool TerminalMenuUtils::HasHolotapeSlot()
{
    return TerminalMenuUtils_spTerminalRef && static_cast<const TESFurniture*>(TerminalMenuUtils_spTerminalRef->GetObjectReference())->GetContainer();
}
}   // namespace ns_TerminalMenuUtils_HasHolotapeSlot

// @f4 0x140bcba60  game/interface/menus/TerminalMenu.cpp:352
namespace ns_TerminalMenuUtils_PlayHolotapeMovie {
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern void* TerminalMenuUtils_pHolotapeMovie;

void* InterfaceStrings_QTerminalMenu();
void UIMessageQueue_AddMessage(void*, void*, int);
void Scaleform_GFx_Movie_Release(void*);
void Scaleform_RefCountImpl_AddRef(void*);

void TerminalMenuUtils_PlayHolotapeMovie(void* arMovie)
{
    if (arMovie != 0) {
        Scaleform_RefCountImpl_AddRef(arMovie);
    }
    if (TerminalMenuUtils_pHolotapeMovie != 0) {
        Scaleform_GFx_Movie_Release(TerminalMenuUtils_pHolotapeMovie);
    }
    TerminalMenuUtils_pHolotapeMovie = arMovie;
    void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QTerminalMenu(), UIMT_HIDE);
}
}   // namespace ns_TerminalMenuUtils_PlayHolotapeMovie

// @f4 0x140bcbac0  game/interface/menus/TerminalMenu.cpp:359
namespace ns_TerminalMenuUtils_StopHolotapeMovie {
extern "C" void* TerminalMenuUtils_pHolotapeMovie;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern "C" void* InterfaceStrings_QTerminalMenu();
extern "C" void UIMessageQueue_AddMessage(void* self, void* arg, int flag);

extern "C" void TerminalMenuUtils_StopHolotapeMovie(void* arMovie)
{
    if (TerminalMenuUtils_pHolotapeMovie == arMovie) {
        void* rbx = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        void* rax = InterfaceStrings_QTerminalMenu();
        UIMessageQueue_AddMessage(rbx, rax, UIMT_SHOW);
    }
}
}   // namespace ns_TerminalMenuUtils_StopHolotapeMovie

// @f4 0x140bcbb10  game/interface/menus/TerminalMenu.cpp:1298
namespace ns_HackingGame_WordBucket_Shuffle {
uint32_t BSRandom_UnsignedInt_uint(uint32_t limit);

// An array of pointers, laid out as the engine's dynamic array.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void*& operator[](uint32_t index) { return static_cast<void**>(data)[index]; }
};

struct WordBucket {
    void HackingGame_WordBucket_Shuffle();

    void* unk00;
    PointerArray items;
};

// Shuffles the items: each one changes places with one picked by the number routine.
void WordBucket::HackingGame_WordBucket_Shuffle()
{
    for (uint32_t i = 0; i < items.size; ++i) {
        uint32_t other = BSRandom_UnsignedInt_uint(items.size);
        if (i != other) {
            void*& first = items[i];
            void*& second = items[other];
            void* saved = first;
            first = second;
            second = saved;
        }
    }
}
}   // namespace ns_HackingGame_WordBucket_Shuffle

// @f4 0x140bcbb70  game/interface/menus/TerminalMenu.cpp:499
namespace ns_HackingGame_ResetGuesses {
// Recomputes a count from the player's perks: starts from the default (real_40800000), lets entry point 0x7e adjust
// it for the perk owner in pPlayer_2 (BGSEntryPoint_HandleEntryPoint), and stores it clamped to 1..5 in HackingGame_uiNumGuesses. Real
// names unknown.

struct Actor;
extern const float real_40800000;
extern Actor* pPlayer_2;
extern uint32_t HackingGame_uiNumGuesses;
void BGSEntryPoint_HandleEntryPoint(uint32_t entryPoint, Actor* perkOwner, float* value);

void UpdateCount()
{
    float fnumguesses = real_40800000;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_HACKING_GUESSES, pPlayer_2, &fnumguesses);
    uint32_t count = (uint32_t)fnumguesses;
    count = count > 5 ? 5 : count;
    HackingGame_uiNumGuesses = count < 1 ? 1 : count;
}
}   // namespace ns_HackingGame_ResetGuesses

// @f4 0x140bcbbd0  game/interface/menus/TerminalMenu.cpp:507
namespace ns_HackingGame_Reset {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
template <class T, int N> class DynamicMemoryManagementPol {
protected:
  size_t Allocate(size_t count, T *&buffer) {
    if (count > static_cast<size_t>(N))
      count = static_cast<size_t>(N);
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    buffer = static_cast<T *>(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Allocate(count * sizeof(T), 0, false));
    return buffer ? count : 0;
  }
  void Deallocate(T *&buffer) {
    T *allocation = buffer;
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Deallocate(allocation, false);
    buffer = 0;
  }
};
template <class T, int N, template <class, int> class Policy> class BSStringT : public Policy<T, N> {
public:
  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  bool Set(const T *apString, unsigned __int64 auiMaxLen = 0) {
    size_t length = apString ? strlen(apString) : 0;
    size_t required = (auiMaxLen ? auiMaxLen : length) + 1;
    T *old = pString;
    if (required > sMaxLen) {
      size_t capacity = this->Allocate(required, pString);
      sMaxLen = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
      if (required > sMaxLen)
        required = sMaxLen;
    }
    if (required <= length)
      length = required - 1;
    if (pString) {
      if (apString && sMaxLen) {
        size_t bound = length > sMaxLen ? sMaxLen : length;
        if (apString + length > pString && pString + bound > apString)
          memmove_s(pString, bound, apString, length);
        else
          memcpy_s(pString, bound, apString, length);
        pString[length] = 0;
        sLen = static_cast<unsigned short>(length > 65535 ? 65535 : length);
      } else {
        if (!apString) {
          if (required) {
            *pString = 0;
            sLen = 0;
          } else {
            sLen = 0;
            sMaxLen = 0;
            pString = 0;
          }
        } else
          sLen = 0;
      }
      if (old != pString && old)
        this->Deallocate(old);
    }
    return length != 0;
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class BSFixedStringCS {
public:
  ~BSFixedStringCS();
  const char *pData;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void clear() {
    if (data) {
      T *p = static_cast<T *>(data);
      unsigned int n = size;
      for (unsigned int i = 0; i < n; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT { kModHackingGuesses = 0x7e };
  static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor *apPerkOwner, ...);
};
template <class T> inline T Min(T a, T b) { return a > b ? b : a; }
template <class T> inline T Max(T a, T b) { return a < b ? b : a; }
namespace HackingGame {
struct GameWord {
  BSFixedStringCS Text;
  unsigned int uiPosition;
  bool bRemoved;
};
void Reset();
}
extern BSTArray<HackingGame::GameWord> HackingGame_GameWordMap;
extern BSTArray<unsigned int> HackingGame_PastGuesses;
extern BSTArray<unsigned int> HackingGame_UsedBonuses;
extern BSString HackingGame_strGameBoard;
extern unsigned int HackingGame_uiCurIndex, HackingGame_uiWordSize;
extern int HackingGame_uiPasswordIndex, HackingGame_uiCurWordIndex, HackingGame_uiBonusEndIndex;
extern unsigned int HackingGame_uiNumGuesses;
extern unsigned __int64 HackingGame_uiLockout;
extern unsigned char HackingGame_ucFlags;
extern Actor *pPlayer_2;
extern const float real_40800000;
// src: PC_PDB_2019 0x140bcbbd0
void HackingGame::Reset() {
  HackingGame_GameWordMap.clear();
  HackingGame_PastGuesses.clear();
  HackingGame_UsedBonuses.clear();
  HackingGame_strGameBoard.Set(0, 624);
  HackingGame_uiCurIndex = 0;
  HackingGame_uiWordSize = 0;
  float fGuesses = real_40800000;
  HackingGame_uiPasswordIndex = -1;
  HackingGame_uiCurWordIndex = -1;
  HackingGame_uiBonusEndIndex = -1;
  BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModHackingGuesses, pPlayer_2, &fGuesses);
  HackingGame_uiLockout = 0;
  HackingGame_ucFlags = 0;
  HackingGame_uiNumGuesses = Max(Min((unsigned int)fGuesses, 5u), 1u);
}
}   // namespace ns_HackingGame_Reset

// @f4 0x140bcd1a0  game/interface/menus/TerminalMenu.cpp:919
namespace ns_HackingGame_UpdateSelectionData {
struct TerminalWord {
  const char *text;
  unsigned position;
  bool removed;
};
extern TerminalWord *HackingGame_GameWordMap;
extern unsigned HackingGame_GameWordMap_iSize;
extern unsigned HackingGame_uiCurIndex;
extern unsigned HackingGame_uiWordSize;
extern unsigned HackingGame_uiCurWordIndex, HackingGame_uiBonusEndIndex;
extern unsigned *HackingGame_UsedBonuses;
extern unsigned HackingGame_UsedBonuses_iSize;
extern unsigned HackingGame_uiPasswordIndex;
extern const char *HackingGame_strGameBoard;
extern unsigned HackingGame_ConvertCharIndex(unsigned);

void HackingGame_UpdateSelectionData() {
  unsigned position = HackingGame_uiCurIndex;
  int found = -1;
  bool onWord = false;
  if (HackingGame_GameWordMap_iSize == 0) {
    found = 0;
  } else {
    int low = 0;
    int high = HackingGame_GameWordMap_iSize - 1;
    TerminalWord *words = HackingGame_GameWordMap;
    while (low <= high && found == -1) {
      unsigned mid = low + ((high - low) >> 1);
      const TerminalWord &word = words[mid];
      int order =
          position < word.position
              ? -1
              : (position >= word.position + (word.removed ? 0 : HackingGame_uiWordSize)
                     ? 1
                     : 0);
      if (order > 0)
        low = mid + 1;
      else if (order < 0)
        high = mid - 1;
      else {
        found = mid;
        onWord = true;
      }
    }
    if (found == -1)
      found = low;
  }
  HackingGame_uiCurWordIndex = onWord ? found : -1;
  HackingGame_uiBonusEndIndex = -1;
  if (HackingGame_uiCurWordIndex < HackingGame_GameWordMap_iSize)
    return;

  unsigned used = -1;
  for (unsigned i = 0; i < HackingGame_UsedBonuses_iSize && used == -1; ++i)
    if (HackingGame_UsedBonuses[i] == position)
      used = i;
  if (used != -1)
    return;

  bool available = false;
  for (unsigned i = 0; !available && i < HackingGame_GameWordMap_iSize; ++i)
    available = i != HackingGame_uiPasswordIndex && !HackingGame_GameWordMap[i].removed;
  if (!available)
    return;

  const char *openings = "([{<";
  const char *text = HackingGame_strGameBoard ? HackingGame_strGameBoard : "";
  const char *open = strchr(openings, text[HackingGame_ConvertCharIndex(position)]);
  if (open) {
    char close = ")]}>"[open - openings];
    if (close) {
      unsigned end = (HackingGame_uiCurIndex / 12 + 1) * 12;
      const char *data = HackingGame_strGameBoard;
      bool valid = true;
      for (unsigned next = HackingGame_uiCurIndex + 1;
           valid && HackingGame_uiBonusEndIndex == -1 && next < end; ++next) {
        const char *line;
        if (data)
          line = data;
        else
          line = "";
        char c = line[HackingGame_ConvertCharIndex(next)];
        if (c == close)
          HackingGame_uiBonusEndIndex = next;
        else {
          if (!strchr("!@#$%^*()_+=-`[]{}|;':,./<>?\\\"", c))
            valid = false;
          data = HackingGame_strGameBoard;
        }
      }
    }
  }
}
}   // namespace ns_HackingGame_UpdateSelectionData

// @f4 0x140bcdd40  game/interface/menus/TerminalMenu.cpp:1203
namespace ns_HackingGame_SetSelection {
extern "C" float real_3ccccccd;   // 0.025f
extern "C" float real_40000000;   // 2.0f
extern "C" uint8_t HackingGame_ucFlags;
extern "C" int32_t HackingGame_uiCurIndex;

// Updates the cached grid value when the position falls in the next window.
// src: reasoned name
void HackingGame_SetSelection(unsigned int auiIndex, unsigned int auiLine)
{
    int32_t x = auiIndex - auiLine * 40;
    uint32_t k = (uint32_t)((float)x * real_3ccccccd * real_40000000);

    int32_t low = k * 20 + 7;
    if (x - low < 0)
        return;
    if (low - x + 11 < 0)
        return;

    int32_t value = (auiIndex - 7) + (k * 172 - auiLine * 28);
    if (value == auiIndex)
        return;
    if (HackingGame_uiCurIndex == value)
        return;

    HackingGame_ucFlags |= 2;
    HackingGame_uiCurIndex = value;
}
}   // namespace ns_HackingGame_SetSelection

// @f4 0x140bcddc0  game/interface/menus/TerminalMenu.cpp:1218
namespace ns_HackingGame_ConvertCharIndex {
// addr: 0x140bcddc0
// src: PC_PDB_2019 0x140bcddc0
// src: public symbol name, PC_PDB_2019 0x140bcddc0
extern "C" float real_3b2aaaab, real_40000000, real_3baaaaab, real_41800000;

// HackingGame
struct LocalHackingGame
{
    // column of a character index, or -1 when out of range
    static uint32_t GetColumn(uint32_t auiIndex)
    {
        uint32_t uiResult = 0xffffffff;
        if (auiIndex < 0x180)
            uiResult = (uint32_t)((float)auiIndex * real_3b2aaaab * real_40000000);
        return uiResult;
    }

    // row of a character index within its column, or -1 when out of range
    static uint32_t GetRow(uint32_t auiIndex)
    {
        uint32_t uiResult = 0xffffffff;
        if (auiIndex < 0x180)
            uiResult = (uint32_t)((float)(auiIndex % 0xc0) * real_3baaaaab * real_41800000);
        return uiResult;
    }

    // ConvertCharIndex
    static uint32_t HackingGame_ConvertCharIndex(uint32_t auiIndex);
};

uint32_t LocalHackingGame::HackingGame_ConvertCharIndex(uint32_t auiIndex)
{
    uint32_t uiColumn = GetColumn(auiIndex);
    uint32_t uiRow = GetRow(auiIndex);
    return auiIndex + 7 + (uiRow * 0x1c - uiColumn * 0xac);
}
}   // namespace ns_HackingGame_ConvertCharIndex

// @f4 0x140bcde50  game/interface/menus/TerminalMenu.cpp:1234
namespace ns_HackingGame_ConvertCharIndexInverse {
extern float real_40000000;
extern float real_3ccccccd;

int HackingGame_ConvertCharIndexInverse(unsigned int auiIndex,unsigned int auiLine)
{
  int value1;
  int value2;
  int value3;

  value3 = auiIndex + auiLine * -0x28;
  value2 = (int)(int64_t)((float)value3 * real_3ccccccd * real_40000000);
  value1 = value2 * 0x14 + 7;
  if ((value3 - value1 < 0) || ((value1 - value3) + 0xb < 0)) {
    return auiIndex;
  }
  return auiIndex + -7 + value2 * 0xac + auiLine * -0x1c;
}
}   // namespace ns_HackingGame_ConvertCharIndexInverse

// @f4 0x140bcdec0  game/interface/menus/TerminalMenu.cpp:1256
namespace ns_HackingGame_GetRowNum {
extern float real_3baaaaab;
extern float real_41800000;

int HackingGame_GetRowNum(uint32_t auiIndex)
{
    if (auiIndex < 0x180)
    {
        uint32_t remainder = auiIndex % 0xC0;
        float value = (float)remainder;
        value = value * real_3baaaaab;
        value = value * real_41800000;
        return (uint32_t)value;
    }
    return -1;
}
}   // namespace ns_HackingGame_GetRowNum

// @f4 0x140bcdf10  game/interface/menus/TerminalMenu.cpp:1270
namespace ns_HackingGame_GetColNum {
extern float real_3b2aaaab;
extern float real_40000000;

int HackingGame_GetColNum(uint32_t auiIndex)
{
    if (auiIndex < 0x180)
    {
        float scaled = static_cast<float>(auiIndex);
        scaled = scaled * real_3b2aaaab;
        scaled = scaled * real_40000000;
        return static_cast<int64_t>(scaled);
    }
    return -1;
}
}   // namespace ns_HackingGame_GetColNum

// @f4 0x140bcdf50  game/interface/menus/TerminalMenu.cpp:1284
extern "C" int HackingGame_CommonPositions(const char* str1, const char* str2)
{
    int count = 0;
    if (str1 != nullptr && str2 != nullptr) {
        uint32_t i = 0;
        if (*str1 != '\0') {
            do {
                char c = str2[i];
                if (c == '\0') {
                    break;
                }
                count += (str1[i] == c) ? 1 : 0;
                ++i;
            } while (str1[i] != '\0');
        }
    }
    return count;
}

// @f4 0x140bcdfa0  game/interface/menus/TerminalMenu.cpp:712
namespace ns_TerminalMenu_lambda_2ad3bb42_operator_call {
// TerminalMenu_lambda_2ad3bb42_operator_call: 8 bytes.
// Difference of two 32-bit fields (byte offset 8) held in two pointers;
// the first argument is not read by the body.
int TerminalMenu_lambda_2ad3bb42_operator_call(void* a, int* arLhs, int* arRhs)
{
    return arLhs[2] - arRhs[2];
}
}   // namespace ns_TerminalMenu_lambda_2ad3bb42_operator_call

// @f4 0x140bcdfb0  game/interface/menus/TerminalMenu.cpp:712
namespace ns_TerminalMenu_lambda_2ad3bb42_helper_func_cdecl {
// TerminalMenu_lambda_2ad3bb42_helper_func_cdecl: compares two objects by the value at +0x08 (difference of the two).
// src: reasoned (name unknown)
struct WordMapping {
    uint64_t unk00;  // 00
    int32_t  key;    // 08
};

int32_t TerminalMenu_lambda_2ad3bb42_helper_func_cdecl(const WordMapping* arLhs, const WordMapping* arRhs)
{
    return arLhs->key - arRhs->key;
}
}   // namespace ns_TerminalMenu_lambda_2ad3bb42_helper_func_cdecl

// @f4 0x140bcdfc0  game/interface/menus/TerminalMenu.cpp:712
namespace ns_TerminalMenu_lambda_2ad3bb42_operator_int_cdecl_HackingGame_WordMapping_const_ptr64_HackingGame_WordMapping_const_ptr64 {
void TerminalMenu_lambda_2ad3bb42_helper_func_cdecl();

// Returns the callback.
void (*TerminalMenu_lambda_2ad3bb42_operator_int_cdecl_HackingGame_WordMapping_const_ptr64_HackingGame_WordMapping_const_ptr64())()
{
    return TerminalMenu_lambda_2ad3bb42_helper_func_cdecl;
}
}   // namespace ns_TerminalMenu_lambda_2ad3bb42_operator_int_cdecl_HackingGame_WordMapping_const_ptr64_HackingGame_WordMapping_const_ptr64

// @f4 0x140bcdfd0  game/interface/menus/TerminalMenu.cpp:764
namespace ns_TerminalMenu_lambda_1c934802_operator_call {
uint32_t BSFixedStringCS_QLength(void*);

uint32_t TerminalMenu_lambda_1c934802_operator_call(void*, void* arLhs, void* arRhs)
{
    uint32_t result = BSFixedStringCS_QLength(arLhs);
    return result - BSFixedStringCS_QLength(arRhs);
}
}   // namespace ns_TerminalMenu_lambda_1c934802_operator_call

// @f4 0x140bce010  game/interface/menus/TerminalMenu.cpp:764
namespace ns_TerminalMenu_lambda_1c934802_helper_func_cdecl {
extern "C" int BSFixedStringCS_QLength(void* string);

// src: reasoned name — the difference of the two hashes.
int TerminalMenu_lambda_1c934802_helper_func_cdecl(void* arLhs, void* arRhs)
{
    return BSFixedStringCS_QLength(arLhs) - BSFixedStringCS_QLength(arRhs);
}
}   // namespace ns_TerminalMenu_lambda_1c934802_helper_func_cdecl

// @f4 0x140bce130  game/interface/menus/TerminalMenu.cpp:1578
namespace ns_TerminalMenu_lambda_bab6dcab_operator_call {
extern "C" bool BGSInventoryItem_IsQuestObject(void* self, uint32_t flags);

struct Obj {
    uint8_t unk00[0x260];
    uint8_t unk260;
};

struct Param {
    void* unk00;
};

extern "C" int32_t TerminalMenu_lambda_bab6dcab_operator_call(Obj** self, Param* arItem)
{
    void* p = arItem->unk00;
    if (p != nullptr && *(reinterpret_cast<uint8_t*>(p) + 0x1A) == 0x32) {
        if (BGSInventoryItem_IsQuestObject(arItem, 0)) {
            (*self)->unk260 = 1;
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TerminalMenu_lambda_bab6dcab_operator_call

// @f4 0x140bce1a0  game/interface/menus/TerminalMenu.cpp:1678
namespace ns_TerminalMenu_lambda_2b4f0ff9_operator_call {
struct TESForm
{
    void* vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

struct NamedNode
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t value;
};

struct ValueHolder
{
    NamedNode* node;
};

struct NamedEntry
{
    void* unk00;
    void* unk08;
    void* unk10;
    ValueHolder* holder;
};

struct Element;

struct SearchContext
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int32_t id;
};

struct SearchResult
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    TESForm* form;
    uint32_t count;
    uint32_t kind;
    void* unk30;
};

struct FormMap;

extern char PipboyInventoryData_HandleIDKeySC;
extern char PipboyInventoryData_StackIDKeySC;
extern FormMap* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern void* TerminalMenuUtils_spTerminalRef;

int32_t PipboyValue_GetId(Element* element);
NamedNode* PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(Element* element, const void* name);
NamedEntry* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(Element* element, const void* name);
TESForm** BGSInventoryInterface_RequestInventoryItem(FormMap* map, const uint32_t* key);
void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add(SearchResult* result, const uint32_t* value);

struct FindFormVisitor
{
    SearchContext** context;
    SearchResult* result;

    int TerminalMenu_lambda_2b4f0ff9_operator_call(Element* element);
};

int FindFormVisitor::TerminalMenu_lambda_2b4f0ff9_operator_call(Element* element)
{
    int visit = 1;
    if (element && PipboyValue_GetId(element) == (*context)->id)
    {
        uint32_t key = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2(element, &PipboyInventoryData_HandleIDKeySC)->value;
        NamedEntry* entry = PipboyObject_GetMember_PipboyArray_PipboyLogMenu(element, &PipboyInventoryData_StackIDKeySC);
        if (entry)
        {
            TESForm** found = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &key);
            uint32_t uistackID = entry->holder->node->value;
            if (found && (*found)->formType == 0x32)
            {
                result->form = *found;
                result->count = 1;
                result->kind = 4;
                BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add(result, &uistackID);
                result->unk30 = TerminalMenuUtils_spTerminalRef;
            }
        }
        visit = 0;
    }
    return visit;
}
}   // namespace ns_TerminalMenu_lambda_2b4f0ff9_operator_call

// @f4 0x140bce2b0  game/interface/menus/TerminalMenu.cpp:2064
namespace ns_TerminalMenu_lambda_a6a7630a_operator_call {
extern const char* TerminalMenuUtils_pTerminalCullObjNames[2];

// src: PC_PDB_2019 0x140bce2b0 -- callees bound by the shared symbol map
bool BSstrempty(const char* name);
const char* BSstristr(const char* name, const char* candidate);

struct NiAVObject {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void UpdateControllers() = 0;
    virtual void PerformOp() = 0;
    virtual void AttachProperty() = 0;
    virtual void SetMaterialNeedsUpdate() = 0;
    virtual void SetDefaultMaterialNeedsUpdateFlag() = 0;
    virtual void setActive(bool active) = 0;

    uint32_t m_uiRefCount;
    uint32_t unk0c;
    BSFixedString nameSlot;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Holder {
    uint64_t unk000;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    EntryArray array;
};

struct Registry {
    Holder* holder;
    NiAVObject** screen;
};

int TerminalMenu_lambda_a6a7630a_operator_call(Registry* self, NiAVObject* apObject)
{
    int status = 0;
    bool found = false;
    const char* name = apObject->nameSlot.QString();

    for (const char** it = TerminalMenuUtils_pTerminalCullObjNames; it != TerminalMenuUtils_pTerminalCullObjNames + 2; ++it) {
        if (BSstrempty(name))
            continue;
        found = BSstristr(name, *it) != 0;
        if (found) {
            apObject->setActive(true);

            Holder* holder = self->holder;
            EntryArray* array = &holder->array;
            uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), array->allocator.capacity, sizeof(void*));
            if (index != 0xFFFFFFFF) {
                NiAVObject** slot = (NiAVObject**)array->allocator.data + index;
                if (slot != 0) {
                    *slot = apObject;
                    _InterlockedIncrement((long*)&apObject->m_uiRefCount);
                }
            }
            status = 2;
            break;
        }
    }

    if (!found && strcmp(name, "Screen:0") == 0)
        *self->screen = apObject;
    return status;
}
}   // namespace ns_TerminalMenu_lambda_a6a7630a_operator_call

// @f4 0x140bce3e0  game/interface/menus/TerminalMenu.cpp:2171
namespace ns_TerminalMenu_lambda_de62e156_operator_call {
struct ConditionList;
struct ConditionReference;
struct PlayerCharacter;

struct NamedEntry
{
    void* entryType;
    ConditionList* conditions;
};

extern PlayerCharacter* pPlayer_2;
extern ConditionReference* TerminalMenuUtils_spTerminalRef;

bool TESCondition_IsTrue_TESObjectREFR(ConditionList** conditions, ConditionReference* reference, PlayerCharacter* player);
const char* BGSLocalizedString_QString(NamedEntry* entry);

struct EligibleNameVisitor
{
    const char** name;

    uint32_t TerminalMenu_lambda_de62e156_operator_call(NamedEntry* entry);
};

uint32_t EligibleNameVisitor::TerminalMenu_lambda_de62e156_operator_call(NamedEntry* arItem)
{
    if (TESCondition_IsTrue_TESObjectREFR(&arItem->conditions, TerminalMenuUtils_spTerminalRef, pPlayer_2))
        *name = BGSLocalizedString_QString(arItem);
    return *name == 0;
}
}   // namespace ns_TerminalMenu_lambda_de62e156_operator_call

// @f4 0x140bce770  game/interface/menus/TerminalMenu.cpp:2289
namespace ns_TerminalMenu_lambda_8a3e806b_operator_call {
// src: reasoned (ForEach lambda body as free function)
struct Entry16 { void* pad; void* key; };

struct OwnerStub {
    char pad[0x1a0];
    Entry16* data;
    char pad2[0x1b0 - 0x1a8];
    unsigned int count;
};

struct CompStub { void* pad; void* target; };
struct FormStub {
    char pad0[0x10];
    unsigned int flags;
    char pad1[0xe0 - 0x14];
    void* pComponents;
};

struct TargetStub { char pad[0x1b8]; };

struct LambdaClosure {
    OwnerStub* pOwner;
    void* unused;
    TargetStub** pOut;
    void* pInner;
};

CompStub* TESForm_GetFormComponent_2(void* components, unsigned int type);
void BSTArray_ForEach_lambda_592d46bb(void* array, void* inner);

int TerminalMenu_lambda_8a3e806b_operator_call(LambdaClosure* self, void* unusedArg, FormStub* apLinkedRef) {
    if (apLinkedRef && !((unsigned char)(apLinkedRef->flags >> 11) & 1)) {
        CompStub* comp = TESForm_GetFormComponent_2(apLinkedRef->pComponents, 0x52544e43);
        if (comp) {
            void* p = comp->target;
            if (p) {
                OwnerStub* owner = self->pOwner;
                int idx = -1;
                unsigned int n = owner->count;
                for (unsigned int i = 0; i < n && idx == -1; ++i) {
                    if (owner->data[i].key == p) idx = i;
                }
                if (idx == -1) {
                    *self->pOut = (TargetStub*)p;
                    BSTArray_ForEach_lambda_592d46bb((char*)*self->pOut + 0x1b8, self->pInner);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TerminalMenu_lambda_8a3e806b_operator_call

// @f4 0x140bce840  game/interface/menus/TerminalMenu.cpp:2757
namespace ns_TerminalMenu_lambda_3b6d3d39_operator_call {
// src: PC_PDB_2019 (callee signatures)


// src: PC_PDB_2019 (PipboyObject member accessors)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;
};

class PipboyArray : public PipboyValue
{
public:
    PipboyValue** elements;
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    const T* GetMember(const BSFixedString& name) const;

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const;
};

// src: modding community (TESForm layout and holotape form type)
enum FormType : uint8_t
{
    kFormTypeHolotape = 0x32
};

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: PC_PDB_2019 (BGSInventoryItem accessors) and modding community (stack layout)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        uint32_t refCount;
        Stack* nextStack;
        ExtraDataList* extra;
    };

    const Stack* GetStackAt(uint32_t index) const;
    const char* GetDisplayFullName(const ExtraDataList& extra) const;

    TESForm* form;
};

class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& handleID) const;
};

// src: PC_PDB_2019 (BSTArray::Add) and reasoned from the heap array layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(U value);
};

typedef BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator> HolotapeNames;

// src: reasoned from the captured destination for the holotape entry IDs
class HolotapeList
{
public:
    virtual ~HolotapeList();

    uint32_t refCount;
    BSTArray<uint32_t, BSTArrayHeapAllocator> entryIDs;
};

struct lambda_3b6d3d398dc710432da1801cf3e1cafb
{
    int operator()(PipboyObject* apEntry) const;

    HolotapeNames& names;
    HolotapeList*& list;
};

extern "C" const BSFixedString PipboyInventoryData_HandleIDKeySC; // Inventory handle member
extern "C" const BSFixedString PipboyInventoryData_StackIDKeySC; // Stack index array member
extern "C" BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface; // Inventory interface singleton

// src: PC_PDB_2019 0x140bce840
int lambda_3b6d3d398dc710432da1801cf3e1cafb::operator()(PipboyObject* apEntry) const
{
    if (apEntry) {
        uint32_t handleID = apEntry->GetPrimitiveMember<uint32_t>(PipboyInventoryData_HandleIDKeySC)->value;
        const PipboyArray* stackIndices = apEntry->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
        if (stackIndices) {
            const uint32_t stackIndex =
                static_cast<const PipboyPrimitiveValue<uint32_t>*>(stackIndices->elements[0])->value;
            const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(handleID);
            if (item && item->form->formType == kFormTypeHolotape) {
                const BGSInventoryItem::Stack* stack = item->GetStackAt(stackIndex);
                if (stack) {
                    names.Add(item->GetDisplayFullName(*stack->extra));

                    const uint32_t entryID = apEntry->GetId();
                    BSTArray<uint32_t, BSTArrayHeapAllocator>& entryIDs = list->entryIDs;
                    const uint32_t capacity = entryIDs.capacity;
                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&entryIDs);
                    const uint32_t index =
                        entryIDs.AddUninitialized(allocator, capacity, sizeof(entryID));
                    new (static_cast<uint32_t*>(entryIDs.data) + index) uint32_t(entryID);
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_TerminalMenu_lambda_3b6d3d39_operator_call

// @f4 0x140bce990  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TerminalMenu_lambda_945222f2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool TerminalMenu_lambda_945222f2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TerminalMenu_lambda_945222f2_operator_call

// @f4 0x140bcea10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TerminalMenu_lambda_d9eb3889_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool TerminalMenu_lambda_d9eb3889_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TerminalMenu_lambda_d9eb3889_operator_call

// @f4 0x140bcea90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TerminalMenu_lambda_4fb03977_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TerminalMenu_lambda_4fb03977_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TerminalMenu_lambda_4fb03977_operator_call

// @f4 0x140bceb10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TerminalMenu_lambda_71be0456_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool TerminalMenu_lambda_71be0456_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TerminalMenu_lambda_71be0456_operator_call

// @f4 0x140bceb90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TerminalMenu_lambda_58351bc3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool TerminalMenu_lambda_58351bc3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TerminalMenu_lambda_58351bc3_operator_call

// @f4 0x140bcec20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TerminalMenu_lambda_8d316100_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool TerminalMenu_lambda_8d316100_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_TerminalMenu_lambda_8d316100_operator_call

// @f4 0x140bcec70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TerminalMenu_lambda_8d316100_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TerminalMenu_lambda_8d316100_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TerminalMenu_lambda_8d316100_helper_func_cdecl

// @f4 0x140bcecf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TerminalMenu_lambda_df75aa3a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TerminalMenu_lambda_df75aa3a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TerminalMenu_lambda_df75aa3a_operator_call

// @f4 0x140bced10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TerminalMenu_lambda_df75aa3a_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool TerminalMenu_lambda_df75aa3a_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TerminalMenu_lambda_df75aa3a_helper_func_cdecl

// @f4 0x140bced60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TerminalMenu_lambda_46893360_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TerminalMenu_lambda_46893360_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TerminalMenu_lambda_46893360_operator_call

// @f4 0x140bcedb0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TerminalMenu_lambda_46893360_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140bcee10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TerminalMenu_lambda_8f876edf_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool TerminalMenu_lambda_8f876edf_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TerminalMenu_lambda_8f876edf_operator_call

// @f4 0x140bcee30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TerminalMenu_lambda_8f876edf_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool TerminalMenu_lambda_8f876edf_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TerminalMenu_lambda_8f876edf_helper_func_cdecl

// @f4 0x140bcee60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TerminalMenu_lambda_6ff1789e_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool TerminalMenu_lambda_6ff1789e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TerminalMenu_lambda_6ff1789e_operator_call

// @f4 0x140bcee80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TerminalMenu_lambda_6ff1789e_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool TerminalMenu_lambda_6ff1789e_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TerminalMenu_lambda_6ff1789e_helper_func_cdecl

// @f4 0x140bceed0  game/ai/AIProcess.h:1441
namespace ns_TerminalMenu_lambda_b5de0529_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TerminalMenu_lambda_b5de0529_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TerminalMenu_lambda_b5de0529_operator_call

// @f4 0x140bcef10  game/ai/AIProcess.h:1453
namespace ns_TerminalMenu_lambda_515cab96_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TerminalMenu_lambda_515cab96_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TerminalMenu_lambda_515cab96_operator_call

// @f4 0x140bcef50  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_TerminalMenu_lambda_8ca1b96e_operator_call {
class TESFile;

class TESForm
{
public:
    enum FormType : uint8_t { kNote = 0x32 };
    virtual ~TESForm();

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESBoundObject : public TESForm {};
class BGSNote : public TESBoundObject {};

class ContainerObject
{
public:
    int32_t count;
    TESBoundObject* obj;
    ContainerItemExtra* itemExtra;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& uniqueID, unsigned& baseID) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }
    T* get() const { return pointer; }

private:
    T* pointer;
};

struct BGSInventoryItem
{
    struct Stack
    {
        virtual ~Stack();
        unsigned refCount;
        BSTSmartPointer<Stack> nextStack;
        BSTSmartPointer<ExtraDataList> extra;
        unsigned count;
        uint16_t flags;
    };

    TESBoundObject* object;
    BSTSmartPointer<Stack> stackData;
};

namespace BSContainer
{
enum ForEachResult { kStop, kContinue };
}

struct TerminalNoteResult
{
    BGSNote** note;
    unsigned short* uniqueID;
    unsigned* baseID;
    BSPointerHandle<TESObjectREFR>* originalReference;
};

struct TerminalNoteVisitor
{
    BGSInventoryItem* item;
    TerminalNoteResult* output;

    BSContainer::ForEachResult TerminalMenu_lambda_8ca1b96e_operator_call(const ContainerObject* containerObject) const;
};

// src: PC_PDB_2019 0x140bcef50
BSContainer::ForEachResult TerminalNoteVisitor::TerminalMenu_lambda_8ca1b96e_operator_call(const ContainerObject* apContObj) const
{
    BSContainer::ForEachResult status = BSContainer::kContinue;
    if (apContObj)
    {
        BGSInventoryItem& entry = *item;
        const unsigned count = static_cast<unsigned>(apContObj->count);
        entry.object = apContObj->obj;
        if (entry.stackData.get())
            entry.stackData->count = count < 1u ? 1u : count;

        BGSInventoryItem& savedEntry = *item;
        TerminalNoteResult& result = *output;
        if (savedEntry.object && savedEntry.object->formType == TESForm::kNote)
        {
            *result.note = static_cast<BGSNote*>(savedEntry.object);
            savedEntry.stackData->extra->GetUniqueID(*result.uniqueID, *result.baseID);
            *result.originalReference = savedEntry.stackData.get()->extra.get()->GetOriginalReference();
        }
        status = BSContainer::kStop;
    }
    return status;
}
}   // namespace ns_TerminalMenu_lambda_8ca1b96e_operator_call

// @f4 0x140bcf0a0  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_TerminalMenu_lambda_4ef44d26_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0;
    Object6* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    Object5* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object5
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    uint8_t pad0[0x260];
    unsigned char m260;
};

unsigned char BGSInventoryItem_IsQuestObject(void*, unsigned int);

int TerminalMenu_lambda_4ef44d26_operator_call(Object* apArg1, Object2* apContObj)
{
    int value9 = 1;
    if (apContObj != 0)
    {
        Object3* value = apArg1->m0;
        int value2 = apContObj->m0;
        value->m0 = (Object5*)apContObj->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        Object3* value3 = apArg1->m0;
        Object6* value4 = apArg1->m8;
        int value7 = 1;
        if (value3->m0 != 0 && value3->m0->m1a == 0x32)
        {
            if ((BGSInventoryItem_IsQuestObject(value3, 0)) != 0)
            {
                value4->m0->m260 = 1;
                value7 = 0;
            }
        }
        value9 = value7;
    }
    return value9;
}
}   // namespace ns_TerminalMenu_lambda_4ef44d26_operator_call

// @f4 0x140bcf180  game/ai/AIProcess.h:1441
namespace ns_TerminalMenu_lambda_e902a6b3_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TerminalMenu_lambda_e902a6b3_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TerminalMenu_lambda_e902a6b3_operator_call

// @f4 0x140bcf1e0  shared/extradata/ExtraDataObjects.h:1304
namespace ns_TerminalMenu_lambda_9adff059_operator_call {
char* ExtraLinkedRef_GetReferenceFromData(char*, char*, uint8_t);
void TerminalMenu_lambda_8a3e806b_operator_call(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TerminalMenu_lambda_9adff059_operator_call(char* self, char* arData)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x10));
    char* value2 = *reinterpret_cast<char**>((self + 0x8));
    uint8_t value3 = *value1;
    char* result4 = ExtraLinkedRef_GetReferenceFromData(value2, arData, value3);
    char* value5 = *reinterpret_cast<char**>(arData);
    char* value6 = *reinterpret_cast<char**>(self);
    TerminalMenu_lambda_8a3e806b_operator_call(value6, value5, result4);
}
}   // namespace ns_TerminalMenu_lambda_9adff059_operator_call

// @f4 0x140bcf260  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_TerminalMenu {
// A pair of pointers, the item type of the array below.
struct PointerPair {
    void* first;
    void* second;
};

// A BSTArray of pointer pairs on the heap allocator.
struct PointerPairArray : BSTArrayHeapAllocator {
    BSTArrayBase base;

    uint32_t Add(const PointerPair& a_item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(PointerPair));
        if (index != 0xFFFFFFFF)
            new (&static_cast<PointerPair*>(data)[index]) PointerPair(a_item);
        return index;
    }

    uint32_t BSTArray_Add_TerminalMenu(void* a_first, void* a_second);
};

// Appends the pair (a_first, a_second); returns its index, or -1 when the array could not grow.
uint32_t PointerPairArray::BSTArray_Add_TerminalMenu(void* aP0, void* aP1)
{
    PointerPair item;
    item.second = aP1;
    item.first = aP0;
    return Add(item);
}
}   // namespace ns_BSTArray_Add_TerminalMenu

// @f4 0x140bcf2d0  bscore/BSTArray.inl:629
namespace ns_BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_Add_unsigned_int64 {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void BSTArrayHeapAllocator_ctor(void*);
extern void BSTArrayBase_ctor(void*);

struct Functor {
    void* m_o00;
    void* m_o08;
};

uint32_t BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_Add_unsigned_int64(void* self, uint64_t aP0) {
    uint32_t cap = *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(self) + 8);

    Functor functor;
    functor.m_o00 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o08 = self;

    uint32_t idx = BSTArrayBase_AddUninitialized(
        reinterpret_cast<char*>(self) + 0x10,
        &functor,
        cap,
        0x20
    );

    functor.m_o00 = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (idx != static_cast<uint32_t>(-1)) {
        char* data = *reinterpret_cast<char**>(self);
        char* elem = data + static_cast<uint64_t>(idx) * 0x20;
        if (elem != nullptr) {
            *reinterpret_cast<uint64_t*>(elem) = aP0;
            BSTArrayHeapAllocator_ctor(elem + 8);
            BSTArrayBase_ctor(elem + 0x18);
        }
    }

    return idx;
}
}   // namespace ns_BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_Add_unsigned_int64

// @f4 0x140bcf490  bscore/bstarrayalg.inl:118
namespace ns_ArrayBuildHeap_BSFixedStringCS_lambda_1c934802_BSScrapArrayAllocator {

struct BSTArray
{
    uint8_t pad0[0x8];
    BSFixedStringCS* data;
};

struct Lambda {};

extern "C" void BSFixedStringCS_ctor_2(BSFixedStringCS* dest, const BSFixedStringCS* src);
extern "C" uint32_t BSFixedStringCS_QLength(const BSFixedStringCS* self);
extern "C" void BSFixedStringCS_operator_assign(BSFixedStringCS* dest, const BSFixedStringCS* src);
extern "C" void BSFixedStringCS_dtor(const BSFixedStringCS* self);

void ArrayBuildHeap_BSFixedStringCS_lambda_1c934802_BSScrapArrayAllocator(BSTArray& arArray, unsigned int auiStart, unsigned int auiEnd, const Lambda& arFunctor)
{
    unsigned int start = auiStart * 2 + 1;
    BSFixedStringCS temp;
    BSFixedStringCS_ctor_2(&temp, &arArray.data[auiStart]);

    while (start < auiEnd)
    {
        if (start + 1 < auiEnd)
        {
            BSFixedStringCS* data = arArray.data;
            if ((int)(BSFixedStringCS_QLength(&data[start]) - BSFixedStringCS_QLength(&data[start + 1])) < 0)
                start = start + 1;
        }
        uint32_t childLength = BSFixedStringCS_QLength(&arArray.data[start]);
        if ((int)(childLength - BSFixedStringCS_QLength(&temp)) < 0)
            break;
        BSFixedStringCS_operator_assign(&arArray.data[auiStart], &arArray.data[start]);
        auiStart = start;
        start = start * 2 + 1;
    }
    BSFixedStringCS_operator_assign(&arArray.data[auiStart], &temp);
    BSFixedStringCS_dtor(&temp);
}
}   // namespace ns_ArrayBuildHeap_BSFixedStringCS_lambda_1c934802_BSScrapArrayAllocator

// @f4 0x140bcf580  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_void_TerminalMenu: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_void_TerminalMenu(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140bcf5a0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_void_BSIntToType_TerminalMenu {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// Runs the 64-bit value behind `source` through the shared 32-bit mixing routine with the given seed and returns
// the result. The third parameter is not used; the stack layout shows the function takes one.
uint32_t BSCRC32_CRC_void_BSIntToType_TerminalMenu(uint64_t* aData, uint32_t aInitialValue, void* unused)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_void_BSIntToType_TerminalMenu

// @f4 0x140bcf5f0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFixedStringCS {
extern BSFixedStringCS* BSFixedStringCS_ctor_2(BSFixedStringCS*, const BSFixedStringCS&);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140bcf5f0
void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::ConstructItems<const BSFixedStringCS&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFixedStringCS& aP0)
{
    BSFixedStringCS* next = static_cast<BSFixedStringCS*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            BSFixedStringCS_ctor_2(next, aP0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSFixedStringCS

// @f4 0x140bcf670  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_HackingGame {
void BSTArrayHeapAllocator_ctor(void* object);
void BSTArrayBase_ctor(void* object);

struct Entry32
{
    void* unk00;
    uint8_t unk08[0x10];
    uint8_t unk18[0x8];
};

struct Owner32
{
    Entry32* entries;
};

void BSTArray_ConstructItems_HackingGame(Owner32* owner, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    Entry32* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (entry)
        {
            entry->unk00 = aP0;
            BSTArrayHeapAllocator_ctor(&entry->unk08);
            BSTArrayBase_ctor(&entry->unk18);
        }
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructItems_HackingGame

// @f4 0x140bcf6d0  bscore/bstarrayalg.h:197
namespace ns_Find_TerminalMenu {
struct Entry
{
    uint64_t unknown000;
    uint64_t value;
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t value;
};

int Find_TerminalMenu(Object* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    while (aiStartIndex < count)
    {
        if (result != -1)
            break;
        if (arArray->entries[aiStartIndex].value == arValue->value)
            result = (int)aiStartIndex;
        ++aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_TerminalMenu

// @f4 0x140bcf720  bscore/bstarrayalg.h:197
namespace ns_Find_HackingGame {
struct Entry
{
    uint64_t first;
    uint8_t unknown008[0x18];
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_HackingGame(Object* arArray, const uint32_t& arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    if (aiStartIndex < count)
    {
        do
        {
            if (result != -1)
                break;
            if (arArray->entries[aiStartIndex].first == arValue)
                result = aiStartIndex;
            ++aiStartIndex;
        } while (aiStartIndex < count);
    }
    return result;
}
}   // namespace ns_Find_HackingGame

// @f4 0x140bcf770  bscore/bstarrayalg.h:220
struct Find_HackingGame_WordBucket_BSTArrayHeapAllocator_unsigned_int_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint32_t Find_HackingGame_WordBucket_BSTArrayHeapAllocator_unsigned_int(Find_HackingGame_WordBucket_BSTArrayHeapAllocator_unsigned_int_Struct* self, uint32_t* key)
{
    uint32_t count = self->unk10;
    uint32_t index = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (index != 0xFFFFFFFF) {
                break;
            }
            uint64_t* data = reinterpret_cast<uint64_t*>(self->unk00);
            uint32_t value = *key;
            if (*(uint64_t*)(reinterpret_cast<uint8_t*>(data) + offset) == value) {
                index = i;
            }
            ++i;
            offset += 0x20;
        } while (i < count);
    }
    return index;
}

// @f4 0x140bcf7c0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_HackingGame {
extern unsigned int HackingGame_uiWordSize;

namespace HackingGame
{
    // Word entry on the terminal hacking board.  src: PC_PDB_2019
    struct WordMapping
    {
        BSFixedString strWord;
        unsigned int uiPosition;
        bool bRemoved;
    };
}

// Closure for the HackingGame word-position binary search comparator.  src: PC_PDB_2019
struct lambda_c34bb0af4898ae4eeb1d27ec30cc136b
{
    int operator()(const unsigned int& auiValue, const HackingGame::WordMapping& arMapping) const
    {
        if (auiValue < arMapping.uiPosition)
            return -1;
        return auiValue >= arMapping.uiPosition + (arMapping.bRemoved ? 0u : HackingGame_uiWordSize) ? 1 : 0;
    }
};

template <class T, class SortFunctor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, Allocator>& arArray,
    const Key& arValue,
    const SortFunctor& arFunctor,
    bool& arbFoundExact);

// src: PC_PDB_2019 0x140bcf7c0
template <>
unsigned int FindFirstGreaterEqualSorted<HackingGame::WordMapping, lambda_c34bb0af4898ae4eeb1d27ec30cc136b, BSTArrayHeapAllocator, unsigned int>(
    const BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>& arArray,
    const unsigned int& arValue,
    const lambda_c34bb0af4898ae4eeb1d27ec30cc136b& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    int iResult = -1;
    int iLow = 0;
    unsigned int uiSize = arArray.size;
    if (!uiSize)
    {
        iResult = iLow;
    }
    else
    {
        // Q14: binding inner loop bounds preserves the shrink-wrapped rbx/rdi saves and entry register allocation.
        int iMin = iLow;
        int iMax = uiSize - 1;
        while (iMin <= iMax && iResult == -1)
        {
            int iMid = iMin + ((iMax - iMin) >> 1);
            const HackingGame::WordMapping* pBuffer = static_cast<const HackingGame::WordMapping*>(arArray.data);
            int iCmp = arFunctor(arValue, pBuffer[static_cast<unsigned int>(iMid)]);
            if (iCmp > 0)
                iMin = iMid + 1;
            else if (iCmp < 0)
                iMax = iMid - 1;
            else
            {
                iResult = iMid;
                arbFoundExact = true;
            }
        }
        if (iResult == -1)
            iResult = iMin;
    }
    return iResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_HackingGame

// @f4 0x140bcf920  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_0be2aa1e {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_0be2aa1e(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0be2aa1e(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0be2aa1e on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_0be2aa1e(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0be2aa1e(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_0be2aa1e

// @f4 0x140bcf970  bscore/BSTArray.h:712
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_3d391417 {
// The callback tested for each element; returns 1 when the element passes.
int TerminalMenu_lambda_3b6d3d39_operator_call(void* value, void* element);

// An array of pointers with the engine's begin()/end() accessors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_3d391417(PointerArray* array, void** functor) {
    int result = 1;
    for (void* element : *array) {
        result = TerminalMenu_lambda_3b6d3d39_operator_call(*functor, element);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_3d391417

// @f4 0x140bcf9e0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_592d46bb {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t TerminalMenu_lambda_592d46bb_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_592d46bb(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_592d46bb(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->TerminalMenu_lambda_592d46bb_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_592d46bb

// @f4 0x140bcfa60  bscore/BSTArray.h:712
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_87f64408 {
// The callback tested for each element; returns 1 when the element passes.
int TerminalMenu_lambda_2b4f0ff9_operator_call(void* value, void* element);

// An array of pointers with the engine's begin()/end() accessors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_87f64408(PointerArray* array, void** functor) {
    int result = 1;
    for (void* element : *array) {
        result = TerminalMenu_lambda_2b4f0ff9_operator_call(*functor, element);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_87f64408

// @f4 0x140bcfad0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_9adff059 {
// src: PC_PDB_2019 0x140bcfad0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<lambda>
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BGSKeyword;
class TESObjectREFR;

class ExtraLinkedRef
{
public:
    struct LinkedRef
    {
        BGSKeyword* pKeyword;
        unsigned __int64 uiRefData;
    };
protected:
    TESObjectREFR* GetReferenceFromData(const LinkedRef& arData, bool abLoad) const;
    friend struct Functor;
};

struct InnerFunctor
{
    BSContainer::ForEachResult TerminalMenu_lambda_8a3e806b_operator_call(BGSKeyword* apKeyword, TESObjectREFR* apRef) const; // <lambda_8a3e806b19528292376bd8bea3d0ed45>::operator()
};

struct Functor
{
    const InnerFunctor* pInner;
    const ExtraLinkedRef* pExtra;
    const bool* pbLoad;
    BSContainer::ForEachResult operator()(const ExtraLinkedRef::LinkedRef& arRef) const
    {
        return pInner->TerminalMenu_lambda_8a3e806b_operator_call(arRef.pKeyword, pExtra->GetReferenceFromData(arRef, *pbLoad));
    }
};

template <unsigned int N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
    union
    {
        void* pHeap;
        char cBuffer[N];
    };
    void* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? (void*)cBuffer : pHeap; }
};

template <class T, class Allocator> class LinkedRefArray : public Allocator
{
public:
    unsigned int uiSize; // +0x18
    T* begin() const { return uiSize == 0 ? NULL : (T*)Allocator::GetData(); }
    T* end() const { return uiSize == 0 ? NULL : (T*)Allocator::GetData() + uiSize; }
    template <class F> BSContainer::ForEachResult ForEach(F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

template BSContainer::ForEachResult LinkedRefArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >::ForEach<Functor>(Functor&) const;
}   // namespace ns_BSTArray_ForEach_lambda_9adff059

// @f4 0x140bcfb90  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bab6dcab {
struct Form
{
    char pad[0x1a];
    uint8_t type;               // 0x1a
};

struct Entry
{
    Form* form;
    void* extra;
};

struct Target
{
    char pad[0x260];
    uint8_t flag;               // 0x260
};

bool BGSInventoryItem_IsQuestObject(Entry* entry, void* arg) throw();

struct List
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

static int Visit(Entry* it, Target** target)
{
    int result = 1;
    Form* form = it->form;
    if (form && form->type == 0x32 && BGSInventoryItem_IsQuestObject(it, 0))
    {
        (*target)->flag = (uint8_t)result;
        result = 0;
    }
    return result;
}

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bab6dcab(List* list, Target** functor)
{
    Entry* it = list->begin();
    Entry* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = Visit(it, functor);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bab6dcab

// @f4 0x140bcfc40  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_bab6dcab {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_bab6dcab(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bab6dcab(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bab6dcab on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_bab6dcab(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bab6dcab(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_bab6dcab

// @f4 0x140bcfc90  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_de62e156 {

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

namespace detail {
    template <class CharT, bool CaseSensitive>
    class BSFixedString {
    public:
        const CharT* data;
    };
}


// src: PC_PDB_2019 0x1401b2e10
const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);

extern TESObjectREFR* TerminalMenuUtils_spTerminalRef;
extern TESObjectREFR* pPlayer_2;

// One conditional text entry: the text is used when its conditions hold.
struct ConditionalText {
    detail::BSFixedString<char, true> text;
    TESCondition conditions;
};

// Stores the text of the first entry whose conditions hold.
struct FindConditionalText {
    BSContainer::ForEachResult operator()(const ConditionalText& entry) const
    {
        if (entry.conditions.IsTrue(TerminalMenuUtils_spTerminalRef, pPlayer_2)) {
            *result = GetTextAfterLocalizationId(entry.text);
        }
        return (BSContainer::ForEachResult)(*result == 0);
    }

    const char** result;
};

struct ConditionalTextArray {
    ConditionalText* begin() const { return base.size == 0 ? 0 : static_cast<ConditionalText*>(allocator.data); }
    ConditionalText* end() const { return base.size == 0 ? 0 : static_cast<ConditionalText*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Calls the functor on each entry until it asks to stop.
BSContainer::ForEachResult BSTArray_ForEach_lambda_de62e156(const ConditionalTextArray* entries, FindConditionalText& functor)
{
    ConditionalText* entry = entries->begin();
    ConditionalText* last = entries->end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; entry != last; ++entry) {
        result = functor(*entry);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_de62e156

// @f4 0x140bcfdb0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_e727f3b9 {
class TESBoundObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Range {
        explicit Range(const BSTArray& arArray) {
            pFirst = pLast = nullptr;
            if (arArray.size) {
                pFirst = static_cast<T*>(arArray.data);
                pLast = pFirst + arArray.size;
            }
        }

        T* pFirst;
        T* pLast;
    };
};


// Holds a read lock on a BSReadWriteLock for the lifetime of the scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

private:
    BSReadWriteLock* pLock;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* pStackData;
};

namespace BSContainer {
enum ForEachResult {
    Continue = 0,
    Stop = 1,
};
}

// Holds the object the lambda looks for; only its object pointer at +0x8 is read.
struct REFR_LOCK {
    void* pUnknown00;
    TESBoundObject* pObject;
};

// <lambda_e727f3b9d6bd9a36c41cd6cd87de8c78>: stops at the first item whose object is the searched one.
struct HasObjectFunctor {
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const {
        rbFound = arItem.pObject == rpTarget->pObject;
        return rbFound ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbFound;
    REFR_LOCK*& rpTarget;
};


class BGSInventoryListEvent {
public:
    struct Event;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    // BGSInventoryList::ForEach<<lambda_e727f3b9d6bd9a36c41cd6cd87de8c78> >
    void ForEach(const HasObjectFunctor& arFunctor) const;

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x140bcfdb0
void BGSInventoryList::ForEach(const HasObjectFunctor& arFunctor) const {
    BSAutoReadLock lock(&RWLock);
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Range range(DataA);
    for (const BGSInventoryItem* it = range.pFirst; it != range.pLast; ++it) {
        if (arFunctor(*it) == BSContainer::Stop) {
            break;
        }
    }
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e727f3b9

// @f4 0x140bcfe60  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_2833ebb6 {
// src: PC_PDB_2019 0x140bcfe60 (TESContainer::ForEachContainerObject<lambda>, Game/Interface/Menus/TerminalMenu.cpp)
// Walks the container's objects. The lambda (modelled as a named functor; the real one is an anonymous lambda)
// fills a temporary inventory item from each object and checks whether it holds the wanted object; the walk stops once found.

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ContainerObject)
struct ContainerObject
{
    int32_t count;              // 00
    TESBoundObject* pObject;    // 08
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        char unk00[0x20];
        uint32_t uiCount;   // 20
    };

    void SetFromContainerObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    TESBoundObject* pObject;   // 00
    Stack* pStackData;         // 08
};

// The inner lambda of the caller: flags whether the item holds the wanted container object.  Reasoned name.
struct MatchContainerObject
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        rbFound = arItem.pObject == rpWanted->pObject;
        return rbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbFound;
    ContainerObject*& rpWanted;
};

// The outer lambda: captures the temporary item and the inner lambda by reference.  Reasoned name.
struct ForEachContainerObjectMatch
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObject)
        {
            rItem.SetFromContainerObject(apObject->pObject, apObject->count);
            eResult = rMatch(rItem);
        }
        return eResult;
    }

    BGSInventoryItem& rItem;
    const MatchContainerObject& rMatch;
};

// src: PC_PDB_2019 (TESContainer)
class TESContainer
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);

    void* vtable;                           // 00 BaseFormComponent
    ContainerObject** pContainerObjectsA;   // 08
    uint32_t uiNumContainerObjects;         // 10
};

template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        eResult = arFunc(pObject);
        if (eResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerObjectMatch>(const ForEachContainerObjectMatch&);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_2833ebb6

// @f4 0x140bcfef0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_4ef44d26 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class TESBoundObject:public TESForm {};
class BGSNote:public TESBoundObject {};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 bool IsQuestObject(unsigned int)const;
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};

struct QuestHolotapeVisitor {
 TerminalMenu* menu;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  TESBoundObject* object=item.pObject;
  if(object&&object->cFormType==0x32&&item.IsQuestObject(0)) {
   menu->bAutoEjectHolotapeOnExit=true;
   result=BSContainer::kStop;
  }
  return result;
 }
};
struct ContainerQuestHolotapeVisitor {
 BGSInventoryItem& item;QuestHolotapeVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140bcfef0
// src: reasoned names for the quest-holotape visitor and captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerQuestHolotapeVisitor>(const ContainerQuestHolotapeVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_4ef44d26

// @f4 0x140bcffb0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_8ca1b96e {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class TESBoundObject:public TESForm {};
class BGSTerminal:public TESBoundObject {};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// Capture names describe their measured use; the original closure has no source name.
struct TerminalIdentityVisitor {
 BGSTerminal*& terminal;unsigned short& uniqueID;unsigned int& ownerID;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& originalReference;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  TESBoundObject* object=item.pObject;
  if(object&&object->cFormType==0x32) {
   terminal=static_cast<BGSTerminal*>(object);
   item.spStackData->spExtra->GetUniqueID(uniqueID,ownerID);
   originalReference=item.spStackData->spExtra->GetOriginalReference();
  }
  return BSContainer::kStop;
 }
};
struct ContainerTerminalVisitor {
 BGSInventoryItem& item;TerminalIdentityVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140bcffb0
// src: reasoned names for the terminal identity visitor and its captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerTerminalVisitor>(const ContainerTerminalVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_8ca1b96e

// @f4 0x140bd01c0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_e727f3b9 {
extern "C" void BGSInventoryList_ForEach_lambda_e727f3b9(void* self, void* param);
extern "C" void* TESObjectREFR_HasContainer(void* self);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject_lambda_2833ebb6(void* self, void* param);

class BGSInventoryList;
struct TESObjectREFR
{
    uint8_t unk00[0xf8];
    BGSInventoryList* pInventoryList;
};

extern "C" void TESObjectREFR_ForEachInventoryItem_lambda_e727f3b9(TESObjectREFR* self, void* arFunctor, uint8_t abSkipIfOriginalContainer)
{
    void* p = self->pInventoryList;
    if (p != nullptr) {
        BGSInventoryList_ForEach_lambda_e727f3b9(p, arFunctor);
        return;
    }
    if (abSkipIfOriginalContainer != 0) {
        return;
    }
    void* obj = TESObjectREFR_HasContainer(self);
    if (obj != nullptr) {
        void* v = BGSInventoryItem_GetScratchItem();
        void* local[2];
        local[0] = v;
        local[1] = arFunctor;
        TESContainer_ForEachContainerObject_lambda_2833ebb6(obj, local);
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_e727f3b9

// @f4 0x140bd0230  game/interface/PipboyInventoryData.h:444
namespace ns_PipboyInventoryData_ForEachItem_lambda_2b4f0ff9 {
class Item;

class ItemVisitor
{
public:
    uint32_t TerminalMenu_lambda_2b4f0ff9_operator_call(Item* item);
};

class PipboyInventoryData
{
public:
    void PipboyInventoryData_ForEachItem_lambda_2b4f0ff9(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** SortedItems_pBuffer;
    uint8_t unknown158[0x8];
    uint32_t SortedItems_iSize;
};

void PipboyInventoryData::PipboyInventoryData_ForEachItem_lambda_2b4f0ff9(ItemVisitor* arFunc)
{
    Item** begin = SortedItems_iSize == 0 ? 0 : SortedItems_pBuffer;
    Item** end = SortedItems_iSize == 0 ? 0 : SortedItems_pBuffer + SortedItems_iSize;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = arFunc->TerminalMenu_lambda_2b4f0ff9_operator_call(*element);
        if (result != 1)
            break;
    }
}
}   // namespace ns_PipboyInventoryData_ForEachItem_lambda_2b4f0ff9

// @f4 0x140bd02a0  game/interface/PipboyInventoryData.h:444
namespace ns_PipboyInventoryData_ForEachItem_lambda_3b6d3d39 {
class Item;

class ItemVisitor
{
public:
    uint32_t TerminalMenu_lambda_3b6d3d39_operator_call(Item* item);
};

class PipboyInventoryData
{
public:
    void PipboyInventoryData_ForEachItem_lambda_3b6d3d39(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** SortedItems_pBuffer;
    uint8_t unknown158[0x8];
    uint32_t SortedItems_iSize;
};

void PipboyInventoryData::PipboyInventoryData_ForEachItem_lambda_3b6d3d39(ItemVisitor* arFunc)
{
    Item** begin = SortedItems_iSize == 0 ? 0 : SortedItems_pBuffer;
    Item** end = SortedItems_iSize == 0 ? 0 : SortedItems_pBuffer + SortedItems_iSize;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = arFunc->TerminalMenu_lambda_3b6d3d39_operator_call(*element);
        if (result != 1)
            break;
    }
}
}   // namespace ns_PipboyInventoryData_ForEachItem_lambda_3b6d3d39

// @f4 0x140bd03a0  shared/extradata/ExtraDataObjects.h:1302
namespace ns_ExtraLinkedRef_ForEachPair_lambda_8a3e806b {
struct ExtraLinkedRef
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
    void ForEachPair(void* source, uint8_t flag);
};

struct CallArgs
{
    void* unknown000;
    void* unknown008;
    uint8_t* flagPtr;
};

void BSTArray_ForEach_lambda_9adff059(void* object, CallArgs* args);

void ExtraLinkedRef::ForEachPair(void* arFunc, uint8_t abWarn)
{
    CallArgs args;
    args.unknown000 = arFunc;
    args.unknown008 = this;
    args.flagPtr = &abWarn;
    BSTArray_ForEach_lambda_9adff059(&unknown018, &args);
}
}   // namespace ns_ExtraLinkedRef_ForEachPair_lambda_8a3e806b

// @f4 0x140bd03d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TerminalMenu {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TerminalMenu(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TerminalMenu

// @f4 0x140bd0440  bscore/bstarrayalg.inl:148
namespace ns_HeapSort_HackingGame_WordMapping_lambda_2ad3bb42_BSTArrayHeapAllocator {
struct SortEntry
{
    uint8_t unknown000[0x10];
};

struct SortArray
{
    SortEntry& operator[](uint32_t index) { return entries[index]; }

    SortEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void ArrayBuildHeap_HackingGame(SortArray* array, int index, uint32_t count, void* compare);
void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t size);

// Heap sort: builds the heap, then moves the largest entry to the end one at a time.
void HeapSort_HackingGame_WordMapping_lambda_2ad3bb42_BSTArrayHeapAllocator(SortArray* arArray, void* arFunctor)
{
    if (arArray->count > 1)
    {
        for (int index = static_cast<int>(arArray->count / 2) - 1; index >= 0; --index)
            ArrayBuildHeap_HackingGame(arArray, index, arArray->count, arFunctor);

        for (int last = arArray->count - 1; last > 0; --last)
        {
            SortEntry scratch;
            BSTArrayInternal_SwapElements(&(*arArray)[0], &(*arArray)[last], &scratch, sizeof(SortEntry));
            ArrayBuildHeap_HackingGame(arArray, 0, last, arFunctor);
        }
    }
}
}   // namespace ns_HeapSort_HackingGame_WordMapping_lambda_2ad3bb42_BSTArrayHeapAllocator

// @f4 0x140bd04d0  bscore/bstarrayalg.inl:148
// Heap-sorts the pointer array (data at +0x08, count at +0x18) with a_compare: builds the heap, then repeatedly moves
// the top element to the end and sifts down the rest.

template <class T>
inline void Swap(T& a_lhs, T& a_rhs)
{
	T temp = a_lhs;
	a_lhs = a_rhs;
	a_rhs = temp;
}

struct HeapSortArray
{
	void HeapSort_BSFixedStringCS_lambda_1c934802_BSScrapArrayAllocator(void* a_compare);
	void ArrayBuildHeap_BSFixedStringCS_lambda_1c934802_BSScrapArrayAllocator(int32_t a_start, int32_t a_end, void* a_compare);

	uint64_t unk00;   // 00
	void** data;      // 08
	uint64_t unk10;   // 10
	uint32_t count;   // 18
};

void HeapSortArray::HeapSort_BSFixedStringCS_lambda_1c934802_BSScrapArrayAllocator(void* a_compare)
{
	uint32_t size = count;
	if (size > 1) {
		for (int32_t i = static_cast<int32_t>(size >> 1) - 1; i >= 0; --i)
			ArrayBuildHeap_BSFixedStringCS_lambda_1c934802_BSScrapArrayAllocator(i, count, a_compare);
		for (int32_t i = count - 1; i > 0; --i) {
			Swap(data[0], data[i]);
			ArrayBuildHeap_BSFixedStringCS_lambda_1c934802_BSScrapArrayAllocator(0, i, a_compare);
		}
	}
}

// @f4 0x140bd0580  bscore/bstarrayalg.h:305
bool IsInArray_TerminalMenu(const void* arr, const uint64_t* key)
{
    const uint8_t* base = static_cast<const uint8_t*>(arr);
    uint32_t size = *reinterpret_cast<const uint32_t*>(base + 0x10);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(base) + i * 16ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 0x8) == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}

// @f4 0x140bd05e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TerminalMenu {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TerminalMenu(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TerminalMenu

// @f4 0x140bd0820  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TerminalMenu {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TerminalMenu(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TerminalMenu(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TerminalMenu(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TerminalMenu

// @f4 0x140bd0990  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TerminalMenu {
void BSTScatterTableBase_Rehash_TerminalMenu(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TerminalMenu(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TerminalMenu(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TerminalMenu(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TerminalMenu(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TerminalMenu

// @f4 0x140bd0a20  bscore/bstarrayalg.inl:372
namespace ns_SortedFind_HackingGame {
uint32_t FindFirstGreaterEqualSorted_HackingGame(uint32_t, char*, char*, uint8_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t SortedFind_HackingGame(uint32_t arArray, char* arValue, char* arFunctor)
{
    uint8_t bfoundExact;
    bfoundExact = 0x0;
    uint32_t result1 = FindFirstGreaterEqualSorted_HackingGame(arArray, arValue, arFunctor, &bfoundExact);
    uint32_t value2 = arArray | 0xffffffff;
    uint8_t value3 = bfoundExact;
    uint32_t value4 = value3 != 0 ? result1 : value2;
    return value4;
}
}   // namespace ns_SortedFind_HackingGame

// @f4 0x140bd0a50  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a6a7630a {
struct TraversalVisitor;

int TerminalMenu_lambda_a6a7630a_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_a6a7630a(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = TerminalMenu_lambda_a6a7630a_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_a6a7630a(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a6a7630a

// @f4 0x140bd0b30  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSFixedStringCS_ctor_TerminalMenu {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSFixedStringCS_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSFixedStringCS_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSFixedStringCS_ctor_TerminalMenu

// @f4 0x140bd0b80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSTerminal_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSTerminal_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSTerminal_BSTArrayHeapAllocator_ctor

// @f4 0x140bd0ba0  bscore/BSTArray.inl:43
namespace ns_BSTArray_TerminalMenu_ListItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TerminalMenu_ListItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TerminalMenu_ListItem_BSTArrayHeapAllocator_ctor

// @f4 0x140bd0bc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_ctor

// @f4 0x140bd0be0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_ctor_TerminalMenu {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSFixedStringCS_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSFixedStringCS_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_ctor_TerminalMenu

// @f4 0x140bd0c10  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_ctor

// @f4 0x140bd0c30  bscore/BSTArray.inl:43
namespace ns_BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_ctor

// @f4 0x140bd0cb0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140bd0db0  shared/tesforms/world/TESObjectREFR_Events.h:92
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_ctor_TerminalRunResultsCallback {
uint64_t REFREventCallbacks_IEventCallbackFactory_RegisterFactory(uint64_t);

extern unsigned char REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TerminalRunResultsCallback[];

uint64_t REFREventCallbacks_ConcreteEventCallbackFactory_ctor_TerminalRunResultsCallback(uint64_t self, uint64_t apType)
{
    *reinterpret_cast<uint64_t*>(self + 0x58) = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TerminalRunResultsCallback);
    static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>((self + 8)), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x4f) + 0x1)), reinterpret_cast<const char*>(apType), static_cast<size_t>(0x4f)));
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(self);
    return self;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_ctor_TerminalRunResultsCallback

// @f4 0x140bd0e30  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_TerminalMenu_g_pTerminalMenuNameA_ctor {
struct TerminalMenuRegistration;
struct UIRegistry;
struct UIRegistryStorage;
struct MenuOpenContext;
struct Menu;
struct MenuContext;

extern UIRegistry* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIRegistryStorage BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UIRegistry* UI_ctor(UIRegistryStorage* storage);
Menu* TMenuFactory_TerminalMenu_g_pTerminalMenuNameA_CreateMenu(const MenuContext& context);
void UI_RegisterMenu(UIRegistry* registry, const char* name, Menu* (*create)(const MenuContext&), MenuOpenContext* context);

inline UIRegistry* GetMenuRegistry()
{
    UIRegistry* registry = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!registry)
    {
        registry = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = registry;
    }
    return registry;
}

TerminalMenuRegistration* TMenuFactory_TerminalMenu_g_pTerminalMenuNameA_ctor(TerminalMenuRegistration* registration, MenuOpenContext* apfStaticUpdate)
{
    UI_RegisterMenu(GetMenuRegistry(), "TerminalMenu", TMenuFactory_TerminalMenu_g_pTerminalMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_TerminalMenu_g_pTerminalMenuNameA_ctor

// @f4 0x140bd0e90  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_TerminalMenuButtons_g_pTerminalMenuButtonsNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_TerminalMenuButtons_g_pTerminalMenuButtonsNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the TerminalMenuButtons creator with the UI, creating the UI on first use.  src: STRING "TerminalMenuButtons"
Registration* TMenuFactory_TerminalMenuButtons_g_pTerminalMenuButtonsNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "TerminalMenuButtons", TMenuFactory_TerminalMenuButtons_g_pTerminalMenuButtonsNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_TerminalMenuButtons_g_pTerminalMenuButtonsNameA_ctor

// @f4 0x140bd0ef0  game/interface/menus/TerminalMenu.cpp:86
namespace ns_HolotapeMenuItemHandler_ctor {
class HolotapeMenuItemHandler;
void BGSTerminal_MenuItem_ctor(void* apThis);

void* HolotapeMenuItemHandler_ctor(HolotapeMenuItemHandler* apThis)
{
	BGSTerminal_MenuItem_ctor(apThis);
	return apThis;
}
}   // namespace ns_HolotapeMenuItemHandler_ctor

// @f4 0x140bd0f10
namespace ns_TerminalMenuUtils_HolotapeSelectionCallback_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A count of the owners of an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

namespace TerminalMenuUtils {
// Called when a holotape is chosen.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class HolotapeSelectionCallback : public BSIntrusiveRefCounted {
public:
    HolotapeSelectionCallback();

    virtual ~HolotapeSelectionCallback();
    BSTArray holotapes;
};

// src: modding community (Buffout 4 PDB)
HolotapeSelectionCallback::HolotapeSelectionCallback()
{
}
}
}   // namespace ns_TerminalMenuUtils_HolotapeSelectionCallback_ctor

// @f4 0x140bd0fd0  game/interface/menus/TerminalMenu.cpp:415
namespace ns_HackingGame_WordBucket_ctor {
struct WordBucket
{
    void* unknown000;
    Task task;
};

void BSTArrayHeapAllocator_ctor(Task* task);
void BSTArrayBase_ctor(uint64_t* state);

WordBucket* HackingGame_WordBucket_ctor(WordBucket* object, void* auiID)
{
    Task* task = &object->task;
    object->unknown000 = auiID;
    BSTArrayHeapAllocator_ctor(task);
    BSTArrayBase_ctor(&task->state);
    return object;
}
}   // namespace ns_HackingGame_WordBucket_ctor

// @f4 0x140bd1000
namespace ns_HackingGame_WordMapping_ctor_TerminalMenu {
void BSFixedStringCS_ctor_2(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* HackingGame_WordMapping_ctor_TerminalMenu(char* self, char* arg1)
{
    BSFixedStringCS_ctor_2(self);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    *reinterpret_cast<uint32_t*>((self + 0x8)) = value2;
    uint8_t value3 = *((arg1 + 0xC));
    *((self + 0xC)) = value3;
    return self;
}
}   // namespace ns_HackingGame_WordMapping_ctor_TerminalMenu

// @f4 0x140bd1030  game/interface/menus/TerminalMenu.cpp:405
namespace ns_HackingGame_WordMapping_ctor_BSFixedStringCS {

struct WordMapping
{
    FixedString name;
    uint32_t uiPosition;
    bool bRemoved;
};

FixedString* BSFixedStringCS_ctor_2(FixedString* destination, const FixedString& source);

WordMapping* HackingGame_WordMapping_ctor_BSFixedStringCS(WordMapping* entry, const FixedString& arWord, uint32_t auiPosition)
{
    BSFixedStringCS_ctor_2(&entry->name, arWord);
    entry->uiPosition = auiPosition;
    entry->bRemoved = false;
    return entry;
}
}   // namespace ns_HackingGame_WordMapping_ctor_BSFixedStringCS

// @f4 0x140bd10a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSTerminal_BSTArrayHeapAllocator_dtor {
struct BGSTerminal;  // BGSTerminal
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSTerminal*, BSTArrayHeapAllocator>
struct BGSTerminalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSTerminal_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSTerminalPtrArray::BSTArray_BGSTerminal_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSTerminal_BSTArrayHeapAllocator_dtor

// @f4 0x140bd10e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TerminalMenu_ListItem_BSTArrayHeapAllocator_dtor {
struct TerminalMenu_ListItem;  // TerminalMenu::ListItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>
struct TerminalMenu_ListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TerminalMenu_ListItem_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TerminalMenu_ListItemArray::BSTArray_TerminalMenu_ListItem_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TerminalMenu_ListItem_BSTArrayHeapAllocator_dtor

// @f4 0x140bd1120  bscore/BSTArray.inl:155
namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_dtor {
extern void BSFixedStringCS_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedStringCS_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_dtor

// @f4 0x140bd1190  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_dtor {
extern void BSFixedStringCS_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedStringCS_dtor(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_dtor

// @f4 0x140bd1200  bscore/BSTArray.inl:155
namespace ns_BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_dtor {
void BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_dtor

// @f4 0x140bd1390  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TerminalMenu {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TerminalMenu(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TerminalMenu(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TerminalMenu(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TerminalMenu

// @f4 0x140bd14b0  shared/tesforms/world/TESObjectREFR_Events.h:96
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_dtor_TerminalRunResultsCallback {
extern void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TerminalRunResultsCallback[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor_TerminalRunResultsCallback(void** apThis)
{
	*apThis = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TerminalRunResultsCallback;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_dtor_TerminalRunResultsCallback

// @f4 0x140bd1510
namespace ns_TerminalMenuUtils_HolotapeSelectionCallback_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void* IMessageBoxCallback_vftable[];
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);

struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct ExtraObj {
    void* vtbl;
    uint64_t pad08[1];
    Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~ExtraObj();
};

ExtraObj::~ExtraObj() {
    arr.Clear();
    BSTArrayBase_dtor(&arr.base);
    BSTArrayHeapAllocator_dtor(&arr.alloc);
    vtbl = IMessageBoxCallback_vftable;
}
}   // namespace ns_TerminalMenuUtils_HolotapeSelectionCallback_dtor

// @f4 0x140bd1580
namespace ns_HackingGame_WordBucket_dtor {

void BSFixedStringCS_dtor(BSFixedStringCS*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct WordBucketData
{
    BSFixedStringCS* data;
    uint8_t pad08[8];
    uint32_t size;
};

namespace HackingGame
{
    class WordBucket
    {
    public:
        uint64_t uiID;
        WordBucketData DataA;
        ~WordBucket();
    };
}

// src: PC_PDB_2019 0x140bd1580
HackingGame::WordBucket::~WordBucket()
{
    WordBucketData* data = &DataA;
    BSFixedStringCS* item = data->data;
    if (item != 0)
    {
        uint32_t count = data->size;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSFixedStringCS_dtor(item);
                ++item;
                --remaining;
            } while (remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate(data);
        data->size = 0;
    }
    BSTArrayBase_dtor(&data->size);
    BSTArrayHeapAllocator_dtor(data);
}
}   // namespace ns_HackingGame_WordBucket_dtor

// @f4 0x140bd1610
namespace ns_HackingGame_WordMapping_operator_assign {
void BSFixedStringCS_operator_assign(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* HackingGame_WordMapping_operator_assign(char* arg0, char* arg1)
{
    BSFixedStringCS_operator_assign(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value2;
    uint8_t value3 = *((arg1 + 0xC));
    *((arg0 + 0xC)) = value3;
    return arg0;
}
}   // namespace ns_HackingGame_WordMapping_operator_assign

// @f4 0x140bd1780  game/interface/menus/TerminalMenu.cpp:2226
namespace ns_TESObjectREFRDef_NativeLinkFunctor_lambda_8a3e806b_operator_call {
class PinnedArrayAllocator;
void TerminalMenu_lambda_8a3e806b_operator_call(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void TESObjectREFRDef_NativeLinkFunctor_lambda_8a3e806b_operator_call();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::TESObjectREFRDef_NativeLinkFunctor_lambda_8a3e806b_operator_call()
{
    TerminalMenu_lambda_8a3e806b_operator_call(allocator);
}
}   // namespace ns_TESObjectREFRDef_NativeLinkFunctor_lambda_8a3e806b_operator_call

// @f4 0x140bd1790  game/interface/menus/TerminalMenu.cpp:381
namespace ns_TerminalMenuUtils_HolotapeSelectionCallback_operator_call {
// TerminalMenuUtils::HolotapeSelectionCallback is the terminal's holotape list callback.
// src: RTTI (class and vtable); the method name is reasoned from what the callback does.
namespace TerminalMenuUtils {

class HolotapeSelectionCallback {
public:
    // Reports the holotape chosen at `index` from the menu's selection table.
    void HandleHolotapeSelection(signed char index);

    uint32_t unk00[4];      // 0x00
    int32_t* selections;    // 0x10
    uint32_t unk18[2];      // 0x18
    uint32_t count;         // 0x20
};

}

// Returns the terminal menu that holotape selection messages are sent to.
void* InterfaceStrings_QTerminalMenu();

// Queues one UI message of the given type, carrying one integer value.
void BSUIMessageData_SendUIMessage(void* target, uint32_t type, int32_t value);

void TerminalMenuUtils::HolotapeSelectionCallback::HandleHolotapeSelection(signed char acButtonPressed)
{
    uint32_t slot = (uint32_t)acButtonPressed;
    if (slot >= this->count)
        return;
    int32_t* selections = this->selections;
    BSUIMessageData_SendUIMessage(InterfaceStrings_QTerminalMenu(), UIMT_USER_EVENT, selections[slot]);
}
}   // namespace ns_TerminalMenuUtils_HolotapeSelectionCallback_operator_call

// @f4 0x140bd17e0  game/interface/menus/TerminalMenu.cpp:153
namespace ns_TerminalRunResultsCallback_operator_call {
void TerminalRunResultsCallback_Run();
extern char* appTimer_uiLastTime;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TerminalRunResultsCallback_operator_call(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        char* value2 = appTimer_uiLastTime;
        if (value2 < value1) {
            TerminalRunResultsCallback_Run();
        }
        return;
    }
    TerminalRunResultsCallback_Run();
}
}   // namespace ns_TerminalRunResultsCallback_operator_call

// @f4 0x140bd1800  bscore/bsstring.h:978
void BSStringT_char_21_FixedLengthMemoryManagementPol_operator_add_assign(void* apThis);

void* BSStaticStringT_21_operator_add_assign(void* apThis)
{
	BSStringT_char_21_FixedLengthMemoryManagementPol_operator_add_assign(apThis);
	return apThis;
}

// @f4 0x140bd1820  bscore/bsstring.h:869
extern "C" {
bool __fastcall BSStringT_char_21_FixedLengthMemoryManagementPol_Set(void* self, const char* str, size_t minSize);
}

struct LocalBSStringT {
    uint8_t kBuf[0x18];
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    LocalBSStringT& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x140bd1820
LocalBSStringT& LocalBSStringT::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            BSStringT_char_21_FixedLengthMemoryManagementPol_Set(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            BSStringT_char_21_FixedLengthMemoryManagementPol_Set(this, apStr, 0);
        }
    }
    return *this;
}

// @f4 0x140bd19b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TerminalMenu {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_TerminalMenu(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TerminalMenu

// @f4 0x140bd1a00
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_TerminalRunResultsCallback {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TerminalRunResultsCallback[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfTerminalRunResultsCallback; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfTerminalRunResultsCallback(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_TerminalRunResultsCallback;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(object);
    REFREventCallbacks_IEventCallbackFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_TerminalRunResultsCallback

// @f4 0x140bd1a70
namespace ns_TESObjectREFRDef_NativeLinkFunctor_lambda_8a3e806b_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t TESObjectREFRDef_ILinkedReferenceFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* TESObjectREFRDef_NativeLinkFunctor_lambda_8a3e806b_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = TESObjectREFRDef_ILinkedReferenceFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_TESObjectREFRDef_NativeLinkFunctor_lambda_8a3e806b_scalar_deleting_dtor

// @f4 0x140bd1ac0
namespace ns_TerminalMenuUtils_HolotapeSelectionCallback_scalar_deleting_dtor {
struct HolotapeSelectionCallback;

struct HolotapeSelectionCallback
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* HolotapeObjectsA_pBuffer; // +0x10
    uint8_t pad18[0x8];
    int HolotapeObjectsA_iSize; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IMessageBoxCallback_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, HolotapeSelectionCallback*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

HolotapeSelectionCallback* TerminalMenuUtils_HolotapeSelectionCallback_scalar_deleting_dtor(HolotapeSelectionCallback* apArg1, int apArg2)
{
    if (apArg1->HolotapeObjectsA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->HolotapeObjectsA_pBuffer, apArg2);
        apArg1->HolotapeObjectsA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->HolotapeObjectsA_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->HolotapeObjectsA_pBuffer);
    apArg1->m0 = IMessageBoxCallback_vftable;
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
}   // namespace ns_TerminalMenuUtils_HolotapeSelectionCallback_scalar_deleting_dtor

// @f4 0x140bd1b50
namespace ns_TerminalMenu_scalar_deleting_dtor {
extern "C" void TerminalMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct TerminalMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *TerminalMenu_scalar_deleting_dtor(unsigned int flag);
};

void *TerminalMenu::TerminalMenu_scalar_deleting_dtor(unsigned int flag)
{
    TerminalMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_TerminalMenu_scalar_deleting_dtor

// @f4 0x140bd1b90
namespace ns_TerminalMenuButtons_scalar_deleting_dtor {
extern "C" void GameMenuBase_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct TerminalMenuButtons
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *TerminalMenuButtons_scalar_deleting_dtor(unsigned int flag);
};

void *TerminalMenuButtons::TerminalMenuButtons_scalar_deleting_dtor(unsigned int flag)
{
    GameMenuBase_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_TerminalMenuButtons_scalar_deleting_dtor

// @f4 0x140bd1bd0
namespace ns_TerminalRunResultsCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class TerminalRunResultsCallback;

void REFREventCallbacks_IEventCallback_dtor(TerminalRunResultsCallback* object);  // TerminalRunResultsCallback's destructor

// src: RTTI (slot 0 of TerminalRunResultsCallback's vtable, .?AVTerminalRunResultsCallback@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TerminalRunResultsCallback* object, unsigned int flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TerminalRunResultsCallback_scalar_deleting_dtor

// @f4 0x140bd1c30
namespace ns_HackingGame_WordBucket_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HackingGame_WordBucket_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HackingGame_WordBucket_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HackingGame_WordBucket_dtor(apArg1, apArg2);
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
}   // namespace ns_HackingGame_WordBucket_scalar_deleting_dtor

// @f4 0x140bd1c90
namespace ns_HackingGame_WordMapping_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* HackingGame_WordMapping_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor(apArg1, apArg2);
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
}   // namespace ns_HackingGame_WordMapping_scalar_deleting_dtor

// @f4 0x140bd1d30  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSTerminal_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSTerminal_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BGSTerminal_BSTArrayHeapAllocator_Add

// @f4 0x140bd1d90  bscore/BSTArray.inl:602
namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern unsigned int BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, unsigned int uiCapacity, unsigned int uiElementSize);
extern void BSFixedStringCS_ctor_2(void* pDst, void* pSrc);

struct WordMapping {
    void* strWord;
    unsigned int uiPosition;
    unsigned char bRemoved;
};

struct Struct {
    WordMapping* m_o00;
    unsigned int m_o08;
    unsigned int m_o0c;
    char m_o10[1];
};

struct Functor {
    void* vftable;
    void* m_o08;
};

unsigned int BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_Add(Struct* pThis, WordMapping* amValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o08 = pThis;
    unsigned int idx = BSTArrayBase_AddUninitialized(pThis->m_o10, &functor, pThis->m_o08, 0x10);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    WordMapping* elem = pThis->m_o00 + idx;
    if (elem) {
        BSFixedStringCS_ctor_2(elem, amValue);
        elem->uiPosition = amValue->uiPosition;
        elem->bRemoved = amValue->bRemoved;
    }
    return idx;
}
}   // namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_Add

// @f4 0x140bd1e20  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_Add {
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable;
extern "C" void BSFixedStringCS_ctor_2(void* dst, void* src);

struct Cls {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" uint32_t BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_Add(Cls* self, void* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    *reinterpret_cast<void**>(&functor) = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t index = reinterpret_cast<BSTArrayBase*>(&self->size)->AddUninitialized(functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFFU) {
        void* slot = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (slot != nullptr) {
            BSFixedStringCS_ctor_2(slot, aValue);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_Add

// @f4 0x140bd1ea0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_Add {
uint64_t BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_Reserve();
uint64_t BSFixedStringCS_ctor_2(uint64_t, uint64_t);

uint32_t BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_Add(uint64_t self, uint64_t arElem)
{
    const uint64_t callResult1 = BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_Reserve();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x38);
        return (value2 - 1);
    }
    BSFixedStringCS_ctor_2(callResult1, arElem);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x38);
    return (value3 - 1);
}
}   // namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140bd1ee0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSTerminal_BSTArrayHeapAllocator_AddUninitialized {
struct BGSTerminal;  // BGSTerminal

// BSTArray<BGSTerminal*, BSTArrayHeapAllocator>
struct BGSTerminalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerminalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSTerminal*));
}
}   // namespace ns_BSTArray_BGSTerminal_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140bd1f20  bscore/BSTArray.inl:731
namespace ns_BSTArray_TerminalMenu_ListItem_BSTArrayHeapAllocator_AddUninitialized {
struct TerminalMenu_ListItem;  // TerminalMenu::ListItem

// BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>
struct TerminalMenu_ListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TerminalMenu_ListItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(TerminalMenu::ListItem) */);
}
}   // namespace ns_BSTArray_TerminalMenu_ListItem_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140bd1f60  bscore/BSTArray.inl:731
namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_AddUninitialized {
struct HackingGame_WordMapping;  // HackingGame::WordMapping

// BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>
struct HackingGame_WordMappingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HackingGame_WordMappingArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(HackingGame::WordMapping) */);
}
}   // namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140bd1fa0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_AddUninitialized {
struct BSFixedStringCS;  // BSFixedStringCS

// BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>
struct BSFixedStringCSArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFixedStringCSArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSFixedStringCS) */);
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140bd1fe0  bscore/BSTArray.inl:731
namespace ns_BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_AddUninitialized {
struct HackingGame_WordBucket;  // HackingGame::WordBucket

// BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>
struct HackingGame_WordBucketArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HackingGame_WordBucketArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(HackingGame::WordBucket) */);
}
}   // namespace ns_BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140bd2030  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TerminalMenu {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TerminalMenu(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TerminalMenu

// @f4 0x140bd2090  bscore/BSTObjectArena.h:554
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x140bd2100  game/interface/menus/TerminalMenu.cpp:110
namespace ns_HolotapeMenuItemHandler_CheckActivateOptionText {
class HolotapeMenuItemHandler;
extern void* sPlayTape_uValue_str;
extern void* sStopTape_uValue_str;

void BGSLocalizedString_SetString(void*, void*);
uint8_t BGSLocalizedString_GetEquals_char(void*, void*);

bool HolotapeMenuItemHandler_CheckActivateOptionText(HolotapeMenuItemHandler* object)
{
    if (BGSLocalizedString_GetEquals_char(object, sStopTape_uValue_str) != 0) {
        BGSLocalizedString_SetString(object, sPlayTape_uValue_str);
        return true;
    }
    return false;
}
}   // namespace ns_HolotapeMenuItemHandler_CheckActivateOptionText

// @f4 0x140bd2140  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSTerminal_BSTArrayHeapAllocator_Clear {
struct BGSTerminal;  // BGSTerminal

// BSTArray<BGSTerminal*, BSTArrayHeapAllocator>
struct BGSTerminalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSTerminalPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSTerminal_BSTArrayHeapAllocator_Clear

// @f4 0x140bd2170  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TerminalMenu_ListItem_BSTArrayHeapAllocator_Clear {
struct TerminalMenu_ListItem;  // TerminalMenu::ListItem

// BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>
struct TerminalMenu_ListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TerminalMenu_ListItemArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TerminalMenu_ListItem_BSTArrayHeapAllocator_Clear

// @f4 0x140bd21a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedStringCS_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedStringCS_dtor(p);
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
}   // namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_Clear

// @f4 0x140bd2210  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedStringCS_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedStringCS_dtor(p);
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
}   // namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_Clear

// @f4 0x140bd2280  bscore/BSTArray.inl:1188
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_Clear(int64_t *self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;
  uint64_t value3;
  int64_t *value4;

  if (*self != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value4 = (int64_t *)(*self + 8);
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        value1 = *value4;
        if (value1 != 0) {
          if (*(uint32_t *)(value4 + 2) != 0) {
            value3 = (uint64_t)*(uint32_t *)(value4 + 2);
            do {
              BSFixedStringCS_dtor((uint64_t)(value1));
              value1 = value1 + 8;
              value3 = value3 - 1;
            } while (value3 != 0);
          }
          BSTArrayHeapAllocator_Deallocate((uint64_t)(value4));
          *(uint32_t *)(value4 + 2) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value4 + 2));
        BSTArrayHeapAllocator_dtor((uint64_t)(value4));
        value4 = value4 + 4;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}

// @f4 0x140bd2340  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSFixedStringCS_dtor(void* item);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t val;

    ~Item() {
        BSFixedStringCS_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140bd2490  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_ClearFront {
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BSFixedStringCS(void* self, uint8_t flag);

struct BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_ClearFront_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_ClearFront(BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_ClearFront_Struct* self, uint8_t abFreeMemory)
{
    BSFixedStringCS_dtor((void*)self->unk30);
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 += 8;
    if (self->unk30 >= limit) {
        BSTObjectArena_RemoveHeadPage_BSFixedStringCS(self, abFreeMemory);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140bd2540  shared/tesforms/world/TESObjectREFR_Events.h:100
#pragma push_macro("LocalTerminalRunResultsCallback")
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_Create_TerminalRunResultsCallback {
// addr: 0x140bd2540
// src: Fallout REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::Create (PC_PDB_2019 0x140bd2540)

#define LocalTerminalRunResultsCallback TerminalRunResultsCallback

extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : m_uiRefCount(0) // starts unreferenced
    {
    }
    uint32_t m_uiRefCount;
};

class IEventCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IEventCallback();
};

class BSTSmartPointer {
public:
    BSTSmartPointer(IEventCallback* p) : pPtr(p) // takes a reference
    {
        if (pPtr)
            _InterlockedIncrement((long*)&pPtr->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement((long*)&pPtr->m_uiRefCount) == 0)
            delete pPtr;
    }
    BSTSmartPointer& operator=(IEventCallback* p)
    {
        BSTSmartPointer temp(p);
        if (pPtr != temp.pPtr)
        {
            IEventCallback* old = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = old;
        }
        return *this;
    }
    IEventCallback* pPtr;
};

class LocalTerminalRunResultsCallback : public IEventCallback {
public:
    LocalTerminalRunResultsCallback() : field10(0xFFFFFFFF), field18(0) // no handle, no data
    {
    }
    virtual ~LocalTerminalRunResultsCallback();

    static void* operator new(size_t size) // from the game heap
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*) // never reached here
    {
    }

    uint32_t field10;
    void* field18;
};

void REFREventCallbacks_ConcreteEventCallbackFactory_Create_TerminalRunResultsCallback(void* self, BSTSmartPointer& apNewObj)
{
    apNewObj = new LocalTerminalRunResultsCallback();
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_Create_TerminalRunResultsCallback
#pragma pop_macro("LocalTerminalRunResultsCallback")

// @f4 0x140bd26f0  game/interface/menus/TerminalMenu.cpp:232
namespace ns_TerminalMenuUtils_CurrentlyAtTopLevel {
class TESBoundObject {};
class BGSTerminal : public TESBoundObject {};

struct OBJ_REFR
{
    char pad00[0x20];
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    char pad00[0xc0];
    OBJ_REFR data;
};


class BGSNote
{
public:
    BGSTerminal* GetNoteTerminal() const;
};

class PlayerCharacter
{
public:
    char pad00[0xa40];
    BGSNote* playingHolotape;
};

extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;
extern BGSTerminal* TerminalMenuUtils_pDefaultTerminalObj;
extern PlayerCharacter* pPlayer_2;
extern BGSTerminal* TerminalMenuUtils_pTerminalObj;

namespace TerminalMenuUtils
{
    inline BGSTerminal* GetTopLevel()
    {
        BGSTerminal* top = nullptr;
        if (TerminalMenuUtils_spTerminalRef)
            top = static_cast<BGSTerminal*>(TerminalMenuUtils_spTerminalRef->data.pObjectReference);
        else if (TerminalMenuUtils_pDefaultTerminalObj)
            top = TerminalMenuUtils_pDefaultTerminalObj;
        else if (pPlayer_2->playingHolotape)
            top = pPlayer_2->playingHolotape->GetNoteTerminal();
        return top;
    }

    // src: PC_PDB_2019 0x140bd26f0
    bool CurrentlyAtTopLevel()
    {
        return TerminalMenuUtils_pTerminalObj == GetTopLevel();
    }
}
}   // namespace ns_TerminalMenuUtils_CurrentlyAtTopLevel

// @f4 0x140bd2770  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TerminalMenu {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BSTScatterTableDefaultKVStorage(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TerminalMenu

// @f4 0x140bd27f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_DestructItems {
void BSFixedStringCS_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_DestructItems(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSFixedStringCS_dtor(entry);
        ++entry;
    }
}
}   // namespace ns_BSTArray_HackingGame_WordMapping_BSTArrayHeapAllocator_DestructItems

// @f4 0x140bd2830  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_DestructItems {
class BSFixedStringCS;
extern void BSFixedStringCS_dtor(BSFixedStringCS* string);

class BSFixedStringCS {
    const char* text;
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140bd2830
void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSFixedStringCS* first = static_cast<BSFixedStringCS*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSFixedStringCS();
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSTArrayHeapAllocator_DestructItems

// @f4 0x140bd2870  bscore/BSTArray.inl:1452
namespace ns_BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_DestructItems {
class BSFixedStringCS;
extern void BSFixedStringCS_dtor(BSFixedStringCS*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class BSFixedStringCS {
    const char* data;
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class HackingGame {
public:
    class WordBucket {
        unsigned __int64 uiID;
        BSTArray<BSFixedStringCS, BSTArrayHeapAllocator> DataA;
    };
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140bd2870
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~T();
}

template void BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace ns_BSTArray_HackingGame_WordBucket_BSTArrayHeapAllocator_DestructItems

// @f4 0x140bd2970  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TerminalMenu_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_TerminalMenu_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_TerminalMenu_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TerminalMenu_2

// @f4 0x140bd29d0  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_TerminalMenu(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x140bd2a80  shared/tesforms/world/TESObjectREFR_Events.h:104
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_TerminalRunResultsCallback {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_TerminalRunResultsCallback(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_TerminalRunResultsCallback

// @f4 0x140bd2a90  Scaleform/src/gfx/gfx_player.h:1163
namespace ns_Scaleform_GFx_Value_GetDisplayInfo {
void Scaleform_GFx_Value_ObjectInterface_GetDisplayInfo(void*, void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls Scaleform_GFx_Value_ObjectInterface_GetDisplayInfo).
void Scaleform_GFx_Value_GetDisplayInfo(void* self, void* pinfo)
{
    Scaleform_GFx_Value_ObjectInterface_GetDisplayInfo(*static_cast<void**>(self), *reinterpret_cast<void**>(static_cast<char*>(self) + 0x10), pinfo);
}
}   // namespace ns_Scaleform_GFx_Value_GetDisplayInfo

// @f4 0x140bd2aa0  shared/tesforms/objects/BGSTerminal.h:140
namespace ns_BGSTerminal_MenuItem_GetDisplayText {
struct MenuItem {
    char pad00[0x10];
    void* unSelectionResult;       // 10
    char pad18[0x0a];
    uint8_t ucFlags;     // 22
    uint64_t BGSTerminal_MenuItem_GetDisplayText();
};

uint64_t BGSLocalizedString_QString(void* child);

uint64_t MenuItem::BGSTerminal_MenuItem_GetDisplayText()
{
    if (ucFlags & 8) {
        void* c = unSelectionResult;
        if (c)
            return BGSLocalizedString_QString(c);
    }
    return 0;
}
}   // namespace ns_BGSTerminal_MenuItem_GetDisplayText

// @f4 0x140bd2ac0  bscore/BSTArray.inl:546
uint64_t BSTArray_BGSTerminal_BSTArrayHeapAllocator_GetLast(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    return value2 + (static_cast<uint64_t>((value1 - 1)) * 8);
}

// @f4 0x140bd2ad0  game/interface/menus/TerminalMenu.cpp:471
namespace ns_HackingGame_GetLockedOut {
extern uint8_t HackingGame_ucFlags;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t HackingGame_GetLockedOut()
{
    uint8_t value1 = HackingGame_ucFlags;
    uint32_t value2 = value1 >> 2;
    uint32_t value3 = value2 & 1;
    return value3;
}
}   // namespace ns_HackingGame_GetLockedOut

// @f4 0x140bd2ae0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TerminalMenu {
// BSTScatterTableEntry<void*, uint>: one slot of the hash table.
struct VoidUintEntry {
    void* key;
    uint32_t value;
    VoidUintEntry* next;
};

// BSTScatterTableKernel for keys void* and values uint: the counts of a hash table.
struct VoidUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    VoidUintEntry* GetNewEntry(VoidUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
VoidUintEntry* VoidUintEntryKernel::GetNewEntry(VoidUintEntry* apTable)
{
    VoidUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TerminalMenu

// @f4 0x140bd2b40  shared/tesforms/world/TESObjectREFR_Events.h:108
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_TerminalRunResultsCallback {
struct UnkObject {
    uint64_t unk00;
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
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_TerminalRunResultsCallback(UnkObject* self) {
    return self->unk58;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_TerminalRunResultsCallback

// @f4 0x140bd2b50  game/interface/menus/TerminalMenu.cpp:476
// src: reasoned — constant 0xc0
int HackingGame_GetNumCharsPerColumn()
{
    return 0xc0;
}

// @f4 0x140bd2b60  game/interface/menus/TerminalMenu.cpp:477
// Returns the fixed size 0x180.
int HackingGame_GetNumSelectableChars()
{
    return 0x180;
}

// @f4 0x140bd2b70  game/interface/menus/TerminalMenu.cpp:470
namespace ns_HackingGame_GetPositionDirty {
extern uint8_t HackingGame_ucFlags;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t HackingGame_GetPositionDirty()
{
    uint8_t value1 = HackingGame_ucFlags;
    uint32_t value2 = value1 >> 1;
    uint32_t value3 = value2 & 1;
    return value3;
}
}   // namespace ns_HackingGame_GetPositionDirty

// @f4 0x140bd2b80  bssystem/BSTSmartPointer.h:76
namespace ns_BSTSmartPointer_GetPtr_REFREventCallbacks {
// Stand-in for the object whose first pointer field at 0x00 is read.
struct UnkObject {
    void* unk00;
};

void* BSTSmartPointer_GetPtr_REFREventCallbacks(UnkObject* self)
{
    return self->unk00;
}
}   // namespace ns_BSTSmartPointer_GetPtr_REFREventCallbacks

// @f4 0x140bd2b90  game/interface/menus/TerminalMenu.cpp:472
namespace ns_HackingGame_GetReplenishUsed {
extern uint8_t HackingGame_ucFlags;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t HackingGame_GetReplenishUsed()
{
    uint8_t value1 = HackingGame_ucFlags;
    uint32_t value2 = value1 >> 3;
    uint32_t value3 = value2 & 1;
    return value3;
}
}   // namespace ns_HackingGame_GetReplenishUsed

// @f4 0x140bd2ba0  game/interface/menus/TerminalMenu.cpp:469
namespace ns_HackingGame_GetStarted {
struct Flags
{
    uint8_t enabled : 1; // bit 0
};

extern Flags HackingGame_ucFlags;

// Returns the global enabled bit.
uint32_t HackingGame_GetStarted()
{
    return HackingGame_ucFlags.enabled;
}
}   // namespace ns_HackingGame_GetStarted

// @f4 0x140bd2bb0  game/interface/menus/TerminalMenu.cpp:161
namespace ns_TerminalRunResultsCallback_GetType {
extern char TerminalRunResultsCallback_sCallbackTypeC;

class BGSProcedureRangeExecState
{
public:
    const void* TerminalRunResultsCallback_GetType() const;
};

const void* BGSProcedureRangeExecState::TerminalRunResultsCallback_GetType() const
{
    return &TerminalRunResultsCallback_sCallbackTypeC;
}
}   // namespace ns_TerminalRunResultsCallback_GetType

// @f4 0x140bd2bc0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_void_Hash_TerminalMenu {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_void_Hash_TerminalMenu(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_void_Hash_TerminalMenu

// @f4 0x140bd2cf0  game/interface/menus/TerminalMenu.cpp:166
namespace ns_TerminalRunResultsCallback_Load {
void REFREventCallbacks_IEventCallback_Load(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void TerminalRunResultsCallback_Load(char* self)
{
    *reinterpret_cast<uint32_t*>((self + 0x10)) = 0xFFFFFFFF;
    *reinterpret_cast<char**>((self + 0x18)) = 0;
    REFREventCallbacks_IEventCallback_Load(self);
}
}   // namespace ns_TerminalRunResultsCallback_Load

// @f4 0x140bd2d10  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TerminalMenu {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TerminalMenu()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TerminalMenu

// @f4 0x140bd2d20  bscore/BSTObjectArena.h:66
struct BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_PageEnd_Object {
    uint8_t base[0x100];
    uint8_t member[1];
};

// Returns the address of the embedded member at offset 0x100.
void* BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_PageEnd(BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_PageEnd_Object* object)
{
    return object->member;
}

// @f4 0x140bd2d30  bscore/BSTObjectArena.h:68
void* BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x140bd2d40  game/interface/menus/TerminalMenu.cpp:136
namespace ns_TerminalRunResultsCallback_QActive {
// src: reasoned name
struct TerminalRunResultsCallback {
    char unknown000[0x10];
    uint32_t uiMode;
    uint32_t unknown014;
    void* uiTimeout;

    bool TerminalRunResultsCallback_QActive();
};

// True when there is data and fewer than 8 entries.
bool TerminalRunResultsCallback::TerminalRunResultsCallback_QActive()
{
    return uiTimeout != 0 && uiMode < 8;
}
}   // namespace ns_TerminalRunResultsCallback_QActive

// @f4 0x140bd2d60  shared/tesforms/objects/BGSTerminal.h:88
namespace ns_BGSTerminal_BodyTextItem_QConditions {
struct BodyTextItem {
    uint64_t ItemText;
    uint8_t unk08;
    void* QConditions();
};

void* BodyTextItem::QConditions() {
    return &unk08;
}
}   // namespace ns_BGSTerminal_BodyTextItem_QConditions

// @f4 0x140bd2d70  shared/tesforms/objects/BGSTerminal.h:174
namespace ns_BGSTerminal_MenuItem_QConditions {
struct MenuItem {
    uint64_t ItemText;
    uint64_t ResponseText;
    uint64_t unSelectionResult;
    uint8_t unk18;
    void* QConditions();
};

void* MenuItem::QConditions() {
    return &unk18;
}
}   // namespace ns_BGSTerminal_MenuItem_QConditions

// @f4 0x140bd2d80  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_QEmpty

// @f4 0x140bd2d90  game/interface/menus/TerminalMenu.cpp:137
namespace ns_TerminalRunResultsCallback_QExpired {
extern uint64_t appTimer_uiLastTime; // the current stamp

// Reasoned: whether the stamp at 0x18 is set and not after the current one.
struct TerminalRunResultsCallback
{
    bool TerminalRunResultsCallback_QExpired() const;

    uint8_t  unk00[0x18];
    uint64_t uiTimeout; // 0x18
};

bool TerminalRunResultsCallback::TerminalRunResultsCallback_QExpired() const
{
    if (uiTimeout && appTimer_uiLastTime >= uiTimeout)
        return true;
    return false;
}
}   // namespace ns_TerminalRunResultsCallback_QExpired

// @f4 0x140bd2db0  game/interface/menus/TerminalMenu.cpp:418
// Returns the pointer the object keeps in its first field.
void *HackingGame_WordBucket_QGroupID(void **object)
{
    return *object;
}

// @f4 0x140bd2dc0  shared/tesforms/objects/BGSTerminal.h:301
namespace ns_BGSTerminal_QHeaderTextOverride {
struct BGSTerminal;

struct BGSTerminal
{
    uint8_t pad0[0x1d0];
    unsigned char m8; // +0x8
    void QHeaderTextOverride();
};

void BGSLocalizedString_QString(void*);

void BGSTerminal::QHeaderTextOverride()
{
    BGSLocalizedString_QString(&m8);
}
}   // namespace ns_BGSTerminal_QHeaderTextOverride

// @f4 0x140bd2dd0  shared/events/BGSMiscEvents.h:661
// mov eax, dword ptr [rip -> BGSHackTerminal_uiIndex]. // src: reasoned name

extern "C" { extern int BGSHackTerminal_uiIndex; }

int BGSHackTerminal_QIndex(void)
{
    return BGSHackTerminal_uiIndex;
}

// @f4 0x140bd2de0  shared/tesforms/objects/BGSTerminal.h:87
namespace ns_BGSTerminal_BodyTextItem_QItemText {
// src: reasoned name: returns its pointer argument unchanged.
void *ReturnInputPointer(void *value) { return value; }
}   // namespace ns_BGSTerminal_BodyTextItem_QItemText

// @f4 0x140bd2df0  shared/tesforms/objects/BGSTerminal.h:172
// src: reasoned name: passes a pointer through unchanged.
void *PassThroughPointer(void *value) { return value; }

// @f4 0x140bd2e00  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_void_unsigned_int_QKey {
// src: reasoned name: returns the supplied pointer value.
void *ReturnPointerValue(void *value) { return value; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_void_unsigned_int_QKey

// @f4 0x140bd2e10  bscore/BSTScatterTable.h:77
// src: reasoned name: echoes the input pointer.
void *EchoPointer(void *value) { return value; }

// @f4 0x140bd2e20  bscore/bsstring.h:514
struct NamedString {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    const char* text;
    uint16_t length;
};

// BSStringT_char_21_FixedLengthMemoryManagementPol_QLength: the cached length of a string, measured when it is not cached (0xffff).  src: reasoned name (placeholder kept)
size_t BSStringT_char_21_FixedLengthMemoryManagementPol_QLength(NamedString* self)
{
    if (self->length == 0xffff)
        return (uint32_t)strlen(self->text);
    return self->length;
}

// @f4 0x140bd2e50  bscore/bsstring.h:516
namespace ns_BSStringT_char_21_FixedLengthMemoryManagementPol_QMaxLength {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint16_t unk22;
};

unsigned int BSStringT_char_21_FixedLengthMemoryManagementPol_QMaxLength(UnkObject* self) {
    return self->unk22;
}
}   // namespace ns_BSStringT_char_21_FixedLengthMemoryManagementPol_QMaxLength

// @f4 0x140bd2e60  shared/tesforms/objects/BGSTerminal.h:175
namespace ns_BGSTerminal_MenuItem_QPapyrusID {
struct MenuItem {
    uint64_t ItemText;
    uint64_t ResponseText;
    uint64_t unSelectionResult;
    uint64_t Conditions;
    uint16_t usID;
    unsigned int QPapyrusID();
};

unsigned int MenuItem::QPapyrusID() {
    return usID;
}
}   // namespace ns_BGSTerminal_MenuItem_QPapyrusID

// @f4 0x140bd2e70  shared/tesforms/objects/BGSTerminal.h:173
namespace ns_BGSTerminal_MenuItem_QResponseText {
struct MenuItem {
    uint64_t ItemText;
    uint8_t unk08;
    void* QResponseText();
};

void* MenuItem::QResponseText() {
    return &unk08;
}
}   // namespace ns_BGSTerminal_MenuItem_QResponseText

// @f4 0x140bd2e80  bscore/BSTObjectArena.h:154
namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_QSize {
// Stand-in for the object whose 32-bit field at 0x38 is read.
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};

uint32_t BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_QSize(UnkObject* self)
{
    return self->unk38;
}
}   // namespace ns_BSTObjectArena_BSFixedStringCS_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x140bd2e90  bscore/bsstring.h:698
namespace ns_BSStringT_char_21_FixedLengthMemoryManagementPol_QString {
extern char str_empty[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSStringT_char_21_FixedLengthMemoryManagementPol_QString(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x18));
    char* value2 = value1 != 0 ? value1 : str_empty;
    return value2;
}
}   // namespace ns_BSStringT_char_21_FixedLengthMemoryManagementPol_QString

// @f4 0x140bd2eb0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TerminalMenu {
extern char BSTScatterTableKernel_deadbeef_4;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_TerminalMenu() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_TerminalMenu() const
{
    return &BSTScatterTableKernel_deadbeef_4;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TerminalMenu

// @f4 0x140bd2ec0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_void_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_void_unsigned_int_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_void_unsigned_int_QValue

// @f4 0x140bd2ed0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TerminalMenu {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TerminalMenu(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TerminalMenu

// @f4 0x140bd2ee0  shared/tesforms/objects/BGSTerminal.h:305
namespace ns_BGSTerminal_QWelcomeText {
struct BGSTerminal;

struct BGSTerminal
{
    uint8_t pad0[0x1d8];
    unsigned char m8; // +0x8
    void QWelcomeText();
};

void BGSLocalizedString_QString(void*);

void BGSTerminal::QWelcomeText()
{
    BGSLocalizedString_QString(&m8);
}
}   // namespace ns_BGSTerminal_QWelcomeText

// @f4 0x140bd2ef0  game/interface/menus/TerminalMenu.cpp:420
namespace ns_HackingGame_WordBucket_QWord {
struct WordBucket
{
    uint64_t* HackingGame_WordBucket_QWord(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* DataA_pBuffer; // 0x08
};

// The address of the item at the index.
uint64_t* WordBucket::HackingGame_WordBucket_QWord(uint32_t auiIndex) const
{
    return &DataA_pBuffer[auiIndex];
}
}   // namespace ns_HackingGame_WordBucket_QWord

// @f4 0x140bd2f00  game/interface/menus/TerminalMenu.cpp:419
namespace ns_HackingGame_WordBucket_QWordCount {
struct WordBucket
{
    __int64 uiID;
    __int64 DataA_pBuffer;
    __int64 unk10;
    int DataA_iSize;
    int QWordCount();
};

int WordBucket::QWordCount()
{
    return DataA_iSize;
}
}   // namespace ns_HackingGame_WordBucket_QWordCount

// @f4 0x140bd2f10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TerminalMenu {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TerminalMenu_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TerminalMenu();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TerminalMenu() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TerminalMenu_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TerminalMenu
