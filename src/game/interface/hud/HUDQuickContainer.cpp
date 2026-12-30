// Functions of game/interface/hud/HUDQuickContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueState.h"
#include "shared/EntryManager.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalEventValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "BSFixedString.h"
#include "shared/BSGFxDisplayObject.h"
#include "shared/NameString.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/BSGFxFunctionBase.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/BSFixedStringCS.h"
#include "types/ButtonHintBar.h"
#include "types/ApplyColorUpdateEvent.h"
#include "types/QuickContainerStateEvent.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a89ff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDQuickContainer_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDQuickContainer_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDQuickContainer_lambda_3917b636_operator_call

// @f4 0x140a8a040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainer_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDQuickContainer_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_HUDQuickContainer_lambda_4b841932_operator_call

// @f4 0x140a8a4d0  game/interface/hud/HUDQuickContainer.cpp:59
namespace ns_HUDQuickContainer_dtor {
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pdata) throw();
    };

    ~Value() throw() {
        if ((uint8_t)(type >> 6) & 1) {
            pObjectInterface->ObjectRelease(this, pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* pObjectInterface;
    uint32_t type;
    uint32_t pad0C;
    void* pData;
    uint64_t dataAux;
};
}
}

namespace std {
template <class T>
struct default_delete {};

template <class T, class D = default_delete<T> >
class unique_ptr {
public:
    T* ptr;
};
}


class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate() throw();

    void* GetBuffer() {
        if (capacity & 0x80000000) {
            return localData;
        }
        return heapPtr;
    }

    uint32_t capacity;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t localData[280];
    };
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
};

extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    ~BSTArray() throw();
private:
    void DestructItems(uint32_t start, uint32_t count) throw();
public:
    Allocator allocator;
    BSTArrayBase base;
};

template <>
class BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> {
public:
    ~BSTArray() throw();
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

template <class T>
class BSTArray<T, BSTSmallArrayHeapAllocator<280> > {
public:
    ~BSTArray() throw() {
        if (allocator.GetBuffer() != 0) {
            DestructItems(0, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
private:
    void DestructItems(uint32_t start, uint32_t count) throw();
public:
    BSTSmallArrayHeapAllocator<280> allocator;
    BSTArrayBase base;
    uint32_t pad124;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {
};

class BSGFxObject {
public:
    ~BSGFxObject() throw() {}

    Scaleform::GFx::Value val;
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
};


class QuickContainerStateEvent {};
class ControlsRemappedEvent {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
};

template <class T>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<T>* sink) throw();
};

class BSTGlobalEvent_ControlsRemappedEvent {
public:
    uint8_t pad00[0x10];
    BSTEventSource<ControlsRemappedEvent> source;
};

extern "C" BSTGlobalEvent_ControlsRemappedEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    ~BSTValueEventSink() throw();
    uint8_t pad08[0xd0];
};

template <>
class BSTValueEventSink<ControlsRemappedEvent> : public BSTEventSink<ControlsRemappedEvent> {
public:
    ~BSTValueEventSink() throw() {
        if (BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent != 0) {
            BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent->source.UnregisterSink(this);
        }
        if (bRegistered) {
            bRegistered = false;
        }
    }

    uint8_t pad08;
    bool bRegistered;
    uint8_t pad0A[14];
};


class ButtonHintBar : public BSGFxShaderFXTarget {
public:
    Scaleform::GFx::Value value;
    uint8_t padD0[8];
};

class ButtonHintData {
public:
    ~ButtonHintData() throw();
    uint8_t pad00[0x98];
};

class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~HUDComponentBase() throw();
    uint8_t pad58[0xa0];
};

class HUDQuickContainer : public HUDComponentBase {
public:
    virtual ~HUDQuickContainer() throw();

    BSGFxShaderFXTarget ListHeaderAndBracket_mc;
    BSGFxShaderFXTarget BracketPairHolder_mc;
    BSGFxShaderFXTarget ListItems_mc;
    ButtonHintBar ButtonHintbar_mc;
    BSGFxObject ItemDataA;
    ButtonHintData AButton;
    ButtonHintData XButton;
    ButtonHintData YButton;
    BSTSmallArray<BSGFxObject, 5> ItemDataPoolA;
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;
    BSTValueEventSink<ControlsRemappedEvent> ControllerRemappedEvent;
};

// src: PC_PDB_2019 0x140a8a4d0
HUDQuickContainer::~HUDQuickContainer() throw() {
}
}   // namespace ns_HUDQuickContainer_dtor

// @f4 0x140a8a960  game/interface/hud/HUDQuickContainer.cpp:100
namespace ns_HUDQuickContainer_PopulateItemList {
// src: PC_PDB_2019 0x140a8a960
// HUDQuickContainer::PopulateItemList  (667 bytes)

// ---- Scaleform GFx::Value (private stand-in; layout from the executable's Value copy ctor at 0x140a220e0)
namespace Scaleform { namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* apValue, void* apData);
        void ObjectAddRef(Value* apValue, void* apData);
    };

    Value() : pObject(0), uiType(0), uiPad(0) { mData.p = 0; }
    Value(int aiValue) : pObject(0), uiType(3) { mData.I = aiValue; }

    void*    pObject;   // 0x00
    unsigned uiType;    // 0x08
    unsigned uiPad;     // 0x0c
    union Data {
        void*  p;
        double N;
        int    I;
        unsigned U;
        bool   B;
        unsigned __int64 q[2];
    } mData;            // 0x10
};

}} // namespace Scaleform::GFx


// ---- engine types used by the calls (private stand-ins; sizes from the PDB field spans)
class BSGFxObject : public Scaleform::GFx::Value {
public:
    void SetMemberString(const char* apName, const char* apValue);
    void SetMemberBool(const char* apName, bool abValue);
    void ClearElements();
    void PushBack(const Scaleform::GFx::Value& arValue);
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult);
    bool Invoke(const char* apName, Scaleform::GFx::Value* apResult, const Scaleform::GFx::Value* apArgs, unsigned auiNumArgs);
    char m_pad[0x18];   // sizeof(BSGFxObject) == 0x38
};



class ButtonHintData {
public:
    void SetButtonText(const BSFixedStringCS& arText);
    char m_pad[0x98];
};

struct InventoryItemDisplayData {
    // {BSTSmallArray<InventoryItemDisplayData,5> item}
    void PopulateFlashObject(Scaleform::GFx::Value& arValue) const;
    char m_pad[0x18];
};

// BSTSmallArray<T,N>: flags dword at +0 (bit 31 = heap), storage union at +8, count after the inline block.
template <class T, int N>
class BSTSmallArray {
public:
    T* data() { return (uiFlags & 0x80000000u) ? (T*)m_storage.m_inline : m_storage.m_heap; }
    const T* data() const { return (uiFlags & 0x80000000u) ? (const T*)m_storage.m_inline : m_storage.m_heap; }
    unsigned size() const { return uiSize; }
    T& operator[](unsigned aiIndex) { return data()[aiIndex]; }
    const T& operator[](unsigned aiIndex) const { return data()[aiIndex]; }

    unsigned uiFlags;
    unsigned uiCapacity;
    union Storage {
        char m_inline[N * sizeof(T)];
        T* m_heap;
    } m_storage;
    unsigned uiSize;
};

struct QuickContainerStateData {
    BSTSmallArray<InventoryItemDisplayData, 5> ItemDataA;   // 0x00
    unsigned hContainerRef;                                 // 0x88
    unsigned hInventoryRef;                                 // 0x8c
    BSFixedStringCS AButtonText;                            // 0x90
    BSFixedString ContainerName;                            // 0x98
    BSFixedStringCS PerkButtonText;                         // 0xa0
    int SelectedClipIndex;                                  // 0xa8
    int eMode;                                              // 0xac
    bool PerkButtonEnabled;                                 // 0xb0
    bool IsNewContainer;                                    // 0xb1
    bool AddedDroppedItems;                                 // 0xb2
    bool IsLocked;                                          // 0xb3
    bool ButtonAEnabled;                                    // 0xb4
    bool ButtonXEnabled;                                    // 0xb5
    bool RefreshContainerSize;                              // 0xb6
    bool ContainerActivated;                                // 0xb7
    bool IsStealingMode() const;
    bool ShouldHideItemList() const;
};

class HUDComponentBase {
public:
    void* m_vptr;              // 0x00
    BSGFxObject m_root;        // 0x08
    char m_pad[0xf8 - 8 - 0x38];
};

class HUDQuickContainer : public HUDComponentBase {
public:
    void PopulateItemList(const QuickContainerStateData& arState);

    BSGFxShaderFXTarget ListHeaderAndBracket_mc;    // 0x0f8
    BSGFxShaderFXTarget BracketPairHolder_mc;       // 0x1a8
    BSGFxShaderFXTarget ListItems_mc;               // 0x258
    ButtonHintBar       ButtonHintbar_mc;           // 0x308
    BSGFxObject         ItemDataA;                  // 0x3e0
    ButtonHintData      AButton;                    // 0x418
    ButtonHintData      XButton;                    // 0x4b0
    ButtonHintData      YButton;                    // 0x548
    BSTSmallArray<BSGFxObject, 5> ItemDataPoolA;    // 0x5e0
};

void ButtonHintData_SetButtonVisible(ButtonHintData* apButton, bool abValue);
void ButtonHintData_SetButtonDisabled(ButtonHintData* apButton, bool abValue);
extern bool bAutoSizeQuickContainer_uValue_str;

void HUDQuickContainer::PopulateItemList(const QuickContainerStateData& arState)
{
    ListItems_mc.SetToHUDColor(arState.IsStealingMode());

    AButton.SetButtonText(arState.AButtonText);
    ButtonHintData_SetButtonVisible(&AButton, true);
    ButtonHintData_SetButtonDisabled(&AButton, !arState.ButtonAEnabled);

    ButtonHintData_SetButtonVisible(&XButton, true);
    ButtonHintData_SetButtonDisabled(&XButton, !arState.ButtonXEnabled);

    ButtonHintData_SetButtonVisible(&YButton, arState.PerkButtonText.QLength() != 0);
    YButton.SetButtonText(arState.PerkButtonText);
    ButtonHintData_SetButtonDisabled(&YButton, !arState.PerkButtonEnabled);

    m_root.SetMemberString("containerName", arState.ContainerName.QString());
    m_root.SetMemberBool("bracketsVisible", !arState.ShouldHideItemList());

    bool bBackgroundVisible = arState.ItemDataA.size() != 0 && !arState.ShouldHideItemList();
    BracketPairHolder_mc.SetBackgroundEnabled(bBackgroundVisible);

    ItemDataA.ClearElements();

    const unsigned count = arState.ItemDataA.size();
    {
        for (unsigned i = 0; i < count; ++i) {
            const InventoryItemDisplayData& rItem = arState.ItemDataA[i];
            BSGFxObject& rFlashObject = ItemDataPoolA[i];
            rItem.PopulateFlashObject(rFlashObject);
            ItemDataA.PushBack(rFlashObject);
        }
    }

    if (bAutoSizeQuickContainer_uValue_str || arState.IsNewContainer || arState.RefreshContainerSize)
        m_root.Invoke("UpdateComponentPositions", 0);

    Scaleform::GFx::Value kClipIndex(arState.SelectedClipIndex);
    m_root.Invoke("UpdateList", 0, &kClipIndex, 1);
    bool bManaged = ((kClipIndex.uiType >> 6) & 1) != 0;
    if (bManaged)
        ((Scaleform::GFx::Value::ObjectInterface*)kClipIndex.pObject)->ObjectRelease(&kClipIndex, kClipIndex.mData.p);
}
}   // namespace ns_HUDQuickContainer_PopulateItemList

// @f4 0x140a8ac10  game/interface/hud/HUDQuickContainer.cpp:151
namespace ns_HUDQuickContainer_RefreshRolloverIconsFromMappings {


struct HUDQuickContainer
{
    uint64_t unk00;
    uint64_t pObjectInterface;
    uint64_t unk10;
    uint64_t mValue;
    uint64_t DataAux;
    uint64_t pFunctionsA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pParentDisplayObject;
    uint64_t InitialState;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t FadeOutTimer_StartTime;
    uint64_t FadeOutTimer_EndTime;
    uint64_t unkC0;
    uint64_t ValidHUDModes_ValidHUDModesA_pBuffer;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t ListHeaderAndBracket_mc_pObjectInterface;
    uint64_t unk108;
    uint64_t ListHeaderAndBracket_mc_mValue;
    uint64_t ListHeaderAndBracket_mc_DataAux;
    uint64_t ListHeaderAndBracket_mc_pFunctionsA_pBuffer;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t ListHeaderAndBracket_mc_pParentDisplayObject;
    uint64_t ListHeaderAndBracket_mc_InitialState;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t ListHeaderAndBracket_mc_ShaderFXObjectsA_pBuffer;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t BracketPairHolder_mc_pObjectInterface;
    uint64_t unk1B8;
    uint64_t BracketPairHolder_mc_mValue;
    uint64_t BracketPairHolder_mc_DataAux;
    uint64_t BracketPairHolder_mc_pFunctionsA_pBuffer;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t BracketPairHolder_mc_pParentDisplayObject;
    uint64_t BracketPairHolder_mc_InitialState;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t BracketPairHolder_mc_ShaderFXObjectsA_pBuffer;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t ListItems_mc_pObjectInterface;
    uint64_t unk268;
    uint64_t ListItems_mc_mValue;
    uint64_t ListItems_mc_DataAux;
    uint64_t ListItems_mc_pFunctionsA_pBuffer;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t ListItems_mc_pParentDisplayObject;
    uint64_t ListItems_mc_InitialState;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t ListItems_mc_ShaderFXObjectsA_pBuffer;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t ButtonHintbar_mc_pObjectInterface;
    uint64_t unk318;
    uint64_t ButtonHintbar_mc_mValue;
    uint64_t ButtonHintbar_mc_DataAux;
    uint64_t ButtonHintbar_mc_pFunctionsA_pBuffer;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t ButtonHintbar_mc_pParentDisplayObject;
    uint64_t ButtonHintbar_mc_InitialState;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t ButtonHintbar_mc_ShaderFXObjectsA_pBuffer;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t ButtonHintbar_mc_SourceButtons_pObjectInterface;
    uint64_t unk3C0;
    uint64_t ButtonHintbar_mc_SourceButtons_mValue;
    uint64_t ButtonHintbar_mc_SourceButtons_DataAux;
    uint64_t unk3D8;
    uint64_t ItemDataA_pObjectInterface;
    uint64_t unk3E8;
    uint64_t ItemDataA_mValue;
    uint64_t ItemDataA_DataAux;
    uint64_t ItemDataA_pFunctionsA_pBuffer;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t AButton_pObjectInterface;
    uint64_t unk420;
    uint64_t AButton_mValue;
    uint64_t AButton_DataAux;
    uint64_t AButton_pFunctionsA_pBuffer;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t AButton_PCKey;
    uint64_t AButton_ButtonText;
    uint64_t AButton_XenonButton;
    uint64_t AButton_PSNButton;
    uint64_t AButton_SecondaryPCKey;
    uint64_t AButton_SecondaryXenonButton;
    uint64_t AButton_SecondaryPSNButton;
    uint64_t unk488;
    uint64_t AButton_CallbackFunction;
    uint64_t AButton_SecondaryCallbackFunction;
    uint64_t AButton_DynamicMovieClipName;
    uint64_t unk4A8;
    uint64_t XButton_pObjectInterface;
    uint64_t unk4B8;
    uint64_t XButton_mValue;
    uint64_t XButton_DataAux;
    uint64_t XButton_pFunctionsA_pBuffer;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t XButton_PCKey;
    uint64_t XButton_ButtonText;
    uint64_t XButton_XenonButton;
    uint64_t XButton_PSNButton;
    uint64_t XButton_SecondaryPCKey;
    uint64_t XButton_SecondaryXenonButton;
    uint64_t XButton_SecondaryPSNButton;
    uint64_t unk520;
    uint64_t XButton_CallbackFunction;
    uint64_t XButton_SecondaryCallbackFunction;
    uint64_t XButton_DynamicMovieClipName;
    uint64_t unk540;
    uint64_t YButton_pObjectInterface;
    void RefreshRolloverIconsFromMappings();
};

extern BSFixedString UserEvents_QActivate_ActivateStr;
extern uint32_t UserEvents_QActivate_local_static_guard;
extern BSFixedString UserEvents_QJump_JumpStr;
extern uint32_t UserEvents_QJump_local_static_guard;
extern BSFixedString UserEvents_QReadyWeapon_ReadyWeaponStr;
extern uint32_t UserEvents_QReadyWeapon_local_static_guard;
extern uint8_t atexit_UserEvents_QActivate_ActivateStr;
extern uint8_t atexit_UserEvents_QJump_JumpStr;
extern uint8_t atexit_UserEvents_QReadyWeapon_ReadyWeaponStr;
extern char str_Activate;
extern char str_ReadyWeapon;
extern char str_Jump;

void BSFixedString_ctor_char(BSFixedString* self, const char* text);
void BSFixedStringCS_ctor(BSFixedStringCS* temp);
void BSFixedStringCS_dtor(BSFixedStringCS* temp);
void UIUtils_GetAllButtonsForUserEvent(BSFixedString* name, BSFixedStringCS* out1, BSFixedStringCS* out2);
void ButtonHintData_SetButtonIcons(void* slot, BSFixedStringCS* arg1, BSFixedStringCS* arg2, BSFixedStringCS* arg3);
void atexit_atonexit(void* registry);

static inline void InitActionName(uint32_t* flag, BSFixedString* name, const char* text, void* registry)
{
    uint32_t bits = *flag;
    if ((bits & 1) == 0)
    {
        *flag = bits | 1;
        BSFixedString_ctor_char(name, text);
        atexit_atonexit(registry);
    }
}

void HUDQuickContainer::RefreshRolloverIconsFromMappings()
{
    BSFixedStringCS CurrPCKey;
    BSFixedStringCS CurrGamepadButton;

    BSFixedStringCS_ctor(&CurrPCKey);
    BSFixedStringCS_ctor(&CurrGamepadButton);

    InitActionName(&UserEvents_QActivate_local_static_guard, &UserEvents_QActivate_ActivateStr, &str_Activate, &atexit_UserEvents_QActivate_ActivateStr);
    UIUtils_GetAllButtonsForUserEvent(&UserEvents_QActivate_ActivateStr, &CurrPCKey, &CurrGamepadButton);
    ButtonHintData_SetButtonIcons(&AButton_pObjectInterface, &CurrPCKey, &CurrGamepadButton, &CurrGamepadButton);

    InitActionName(&UserEvents_QReadyWeapon_local_static_guard, &UserEvents_QReadyWeapon_ReadyWeaponStr, &str_ReadyWeapon, &atexit_UserEvents_QReadyWeapon_ReadyWeaponStr);
    UIUtils_GetAllButtonsForUserEvent(&UserEvents_QReadyWeapon_ReadyWeaponStr, &CurrPCKey, &CurrGamepadButton);
    ButtonHintData_SetButtonIcons(&XButton_pObjectInterface, &CurrPCKey, &CurrGamepadButton, &CurrGamepadButton);

    InitActionName(&UserEvents_QJump_local_static_guard, &UserEvents_QJump_JumpStr, &str_Jump, &atexit_UserEvents_QJump_JumpStr);
    UIUtils_GetAllButtonsForUserEvent(&UserEvents_QJump_JumpStr, &CurrPCKey, &CurrGamepadButton);
    ButtonHintData_SetButtonIcons(&YButton_pObjectInterface, &CurrPCKey, &CurrGamepadButton, &CurrGamepadButton);

    BSFixedStringCS_dtor(&CurrGamepadButton);
    BSFixedStringCS_dtor(&CurrPCKey);
}
}   // namespace ns_HUDQuickContainer_RefreshRolloverIconsFromMappings

// @f4 0x140a8ad90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDQuickContainer_lambda_22cb7304_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDQuickContainer_lambda_22cb7304_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDQuickContainer_lambda_22cb7304_operator_call

// @f4 0x140a8ae10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDQuickContainer_lambda_145fdcd0_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDQuickContainer_lambda_145fdcd0_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDQuickContainer_lambda_145fdcd0_operator_call

// @f4 0x140a8aea0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainer_lambda_70b516b2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDQuickContainer_lambda_70b516b2_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDQuickContainer_lambda_70b516b2_operator_call

// @f4 0x140a8aef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainer_lambda_70b516b2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDQuickContainer_lambda_70b516b2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDQuickContainer_lambda_70b516b2_helper_func_cdecl

// @f4 0x140a8af70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainer_lambda_78d1ef32_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDQuickContainer_lambda_78d1ef32_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDQuickContainer_lambda_78d1ef32_operator_call

// @f4 0x140a8af90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainer_lambda_78d1ef32_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDQuickContainer_lambda_78d1ef32_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDQuickContainer_lambda_78d1ef32_helper_func_cdecl

// @f4 0x140a8afc0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add_ButtonHintBar {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add_ButtonHintBar(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add_ButtonHintBar

// @f4 0x140a8b230  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSGFxObject {
// addr: 0x140a8b230
// src: public PC_PDB_2019 0x140a8b230
extern "C" void BSGFxObject_ctor_Scaleform_Value(void*, const void*);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
struct Arr { unsigned int flags; char pad[4]; void* data; };
struct Val { void* obj; unsigned int type; unsigned int pad; void* extra; };
void BSTArray_ConstructItems_BSGFxObject(Arr* self, unsigned int aiStartIndex, unsigned int aiCount, Val* aP0) {
    char* base = (self->flags & 0x80000000) ? (char*)self + 8 : (char*)self->data;
    char* p = base + (unsigned long long)aiStartIndex * 0x38;
    if (aiCount) {
        unsigned long long i = aiCount;
        do {
            if (p) BSGFxObject_ctor_Scaleform_Value(p, aP0);
            p += 0x38;
        } while (--i);
    }
    unsigned int t = aP0->type >> 6;
    if ((unsigned char)t & 1) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(aP0->obj, aP0, aP0->extra);
        aP0->obj = 0;
    }
    aP0->type = 0;
}
}   // namespace ns_BSTArray_ConstructItems_BSGFxObject

// @f4 0x140a8b300  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ControlsRemappedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_ControlsRemappedEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ControlsRemappedEvent_ArrayEqualFunctor

// @f4 0x140a8b350  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ControlsRemappedEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_ControlsRemappedEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ControlsRemappedEvent

// @f4 0x140a8b3a0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_QuickContainerStateEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_QuickContainerStateEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_QuickContainerStateEvent_ArrayEqualFunctor

// @f4 0x140a8b3f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_QuickContainerStateEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_QuickContainerStateEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8b440  bscore/bstarrayalg.h:197
namespace ns_Find_ControlsRemappedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ControlsRemappedEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ControlsRemappedEvent_ArrayEqualFunctor

// @f4 0x140a8b490  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ControlsRemappedEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ControlsRemappedEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ControlsRemappedEvent

// @f4 0x140a8b4e0  bscore/bstarrayalg.h:197
namespace ns_Find_QuickContainerStateEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_QuickContainerStateEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_QuickContainerStateEvent_ArrayEqualFunctor

// @f4 0x140a8b530  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_QuickContainerStateEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_QuickContainerStateEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_QuickContainerStateEvent

// @f4 0x140a8b580  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ControlsRemappedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ControlsRemappedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent;
void* BSTGlobalEvent_EventSource_ctor_ControlsRemappedEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ControlsRemappedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent = BSTGlobalEvent_EventSource_ctor_ControlsRemappedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ControlsRemappedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ControlsRemappedEvent

// @f4 0x140a8b5b0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_QuickContainerStateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent;
void* BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_QuickContainerStateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent = BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8b5e0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ControlsRemappedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ControlsRemappedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;
void* BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ControlsRemappedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent = BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ControlsRemappedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ControlsRemappedEvent

// @f4 0x140a8b610  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_QuickContainerStateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;
void* BSTGlobalEvent_EventSource_QuickContainerStateEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_QuickContainerStateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent = BSTGlobalEvent_EventSource_QuickContainerStateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_QuickContainerStateEvent

// @f4 0x140a8b640  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ControlsRemappedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ControlsRemappedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent;
void* BSTGlobalEvent_EventSource_ctor_ControlsRemappedEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ControlsRemappedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent = BSTGlobalEvent_EventSource_ctor_ControlsRemappedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ControlsRemappedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ControlsRemappedEvent

// @f4 0x140a8b670  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_QuickContainerStateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent;
void* BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_QuickContainerStateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent = BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8b6a0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ControlsRemappedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ControlsRemappedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;
void* BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_ControlsRemappedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent = BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ControlsRemappedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ControlsRemappedEvent

// @f4 0x140a8b6d0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_QuickContainerStateEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;
void* BSTGlobalEvent_EventSource_QuickContainerStateEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_QuickContainerStateEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent = BSTGlobalEvent_EventSource_QuickContainerStateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_QuickContainerStateEvent

// @f4 0x140a8b760  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ControlsRemappedEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventControlsRemappedEvent* a, const BSTEventSinkBSTValueRequestEventControlsRemappedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventControlsRemappedEvent*& arValue, BSTEventSinkBSTValueRequestEventControlsRemappedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventControlsRemappedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ControlsRemappedEvent_ArrayEqualFunctor

// @f4 0x140a8b7c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ControlsRemappedEvent {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventControlsRemappedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventControlsRemappedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ControlsRemappedEvent

// @f4 0x140a8b820  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_QuickContainerStateEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventQuickContainerStateEvent* a, const BSTEventSinkBSTValueRequestEventQuickContainerStateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventQuickContainerStateEvent*& arValue, BSTEventSinkBSTValueRequestEventQuickContainerStateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventQuickContainerStateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_QuickContainerStateEvent_ArrayEqualFunctor

// @f4 0x140a8b880  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_QuickContainerStateEvent {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventQuickContainerStateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventQuickContainerStateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8b8e0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ControlsRemappedEvent_ArrayEqualFunctor {
struct BSTEventSinkControlsRemappedEvent;  // BSTEventSink<ControlsRemappedEvent>

// BSTArray<BSTEventSink<ControlsRemappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ControlsRemappedEvent>*, BSTEventSink<ControlsRemappedEvent>*>: tells whether two items are the same.
struct BSTEventSinkControlsRemappedEventEqualFunctor {
    bool operator()(const BSTEventSinkControlsRemappedEvent* a, const BSTEventSinkControlsRemappedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkControlsRemappedEventPtrArray& arArray, BSTEventSinkControlsRemappedEvent*& arValue, BSTEventSinkControlsRemappedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkControlsRemappedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ControlsRemappedEvent_ArrayEqualFunctor

// @f4 0x140a8b940  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ControlsRemappedEvent {
struct BSTEventSinkControlsRemappedEvent;  // BSTEventSink<ControlsRemappedEvent>

// BSTArray<BSTEventSink<ControlsRemappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkControlsRemappedEventPtrArray& arArray, BSTEventSinkControlsRemappedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkControlsRemappedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ControlsRemappedEvent

// @f4 0x140a8b9a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_QuickContainerStateEvent_ArrayEqualFunctor {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<QuickContainerStateEvent>*, BSTEventSink<QuickContainerStateEvent>*>: tells whether two items are the same.
struct BSTEventSinkQuickContainerStateEventEqualFunctor {
    bool operator()(const BSTEventSinkQuickContainerStateEvent* a, const BSTEventSinkQuickContainerStateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkQuickContainerStateEventPtrArray& arArray, BSTEventSinkQuickContainerStateEvent*& arValue, BSTEventSinkQuickContainerStateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkQuickContainerStateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_QuickContainerStateEvent_ArrayEqualFunctor

// @f4 0x140a8ba00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_QuickContainerStateEvent {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkQuickContainerStateEventPtrArray& arArray, BSTEventSinkQuickContainerStateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkQuickContainerStateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_QuickContainerStateEvent

// @f4 0x140a8ba60  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ControlsRemappedEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ControlsRemappedEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_ControlsRemappedEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_ControlsRemappedEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_ControlsRemappedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ControlsRemappedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ControlsRemappedEvent

// @f4 0x140a8bab0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_QuickContainerStateEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateEvent;
Owner* BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_QuickContainerStateEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent = BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8bbe0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ControlsRemappedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ControlsRemappedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ControlsRemappedEvent

// @f4 0x140a8bc00  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_QuickContainerStateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_QuickContainerStateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8bc20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ControlsRemappedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ControlsRemappedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ControlsRemappedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a8bc40  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_QuickContainerStateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_QuickContainerStateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_QuickContainerStateEvent

// @f4 0x140a8bc60  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_ctor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x118 bytes inline (count after the inline space).
struct SmallArray118 : public BSTSmallArrayHeapAllocator<0x118>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray118* BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_ctor(SmallArray118* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_ctor

// @f4 0x140a8bd10  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_ctor {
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
struct LockedLists140A8BD10 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A8BD10();
};

// Starts unlocked with empty lists.
LockedLists140A8BD10::LockedLists140A8BD10() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_ctor

// @f4 0x140a8bd80  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_ctor {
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
struct LockedLists140A8BD80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A8BD80();
};

// Starts unlocked with empty lists.
LockedLists140A8BD80::LockedLists140A8BD80() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_ctor

// @f4 0x140a8bdf0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ControlsRemappedEvent_ctor {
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
struct LockedLists140A8BDF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A8BDF0();
};

// Starts unlocked with empty lists.
LockedLists140A8BDF0::LockedLists140A8BDF0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ControlsRemappedEvent_ctor

// @f4 0x140a8be60  bscore/bstevent.h:126
namespace ns_BSTEventSource_QuickContainerStateEvent_ctor {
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
struct LockedLists140A8BE60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A8BE60();
};

// Starts unlocked with empty lists.
LockedLists140A8BE60::LockedLists140A8BE60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_QuickContainerStateEvent_ctor

// @f4 0x140a8bed0  bscore/BSTOptional.h:142
namespace ns_BSTOptional_QuickContainerStateData_ctor_HUDQuickContainer {
// src: reasoned name. An optional value with its flag at +0xb8.
struct OptionalCopiedFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void QuickContainerStateData_ctor(OptionalCopiedFb8* optional, const OptionalCopiedFb8* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedFb8* BSTOptional_QuickContainerStateData_ctor_HUDQuickContainer(OptionalCopiedFb8* optional, const OptionalCopiedFb8* arRHS)
{
    optional->present = false;
    if (arRHS->present) {
        QuickContainerStateData_ctor(optional, arRHS);
        optional->present = true;
    }
    return optional;
}
}   // namespace ns_BSTOptional_QuickContainerStateData_ctor_HUDQuickContainer

// @f4 0x140a8c0d0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSGFxObject_5_ctor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x118 bytes inline (count after the inline space).
struct SmallArray118 : public BSTSmallArrayHeapAllocator<0x118>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray118* BSTSmallArray_BSGFxObject_5_ctor(SmallArray118* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTSmallArray_BSGFxObject_5_ctor

// @f4 0x140a8c110  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ControlsRemappedEvent_ctor {
// Value event ControlsRemappedEvent.  src: RTTI
class ControlsRemappedEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ControlsRemappedEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ControlsRemappedEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_ControlsRemappedEvent(void* buffer, void* manager);
void BSTEventSource_ControlsRemappedEvent_RegisterSink(void* source, BSTEventSink<ControlsRemappedEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_Notify(void* source, BSTValueRequestEvent<ControlsRemappedEvent>* event);

template <>
BSTValueEventSink<ControlsRemappedEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ControlsRemappedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ControlsRemappedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent = holder;
    }
    BSTEventSource_ControlsRemappedEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ControlsRemappedEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_ControlsRemappedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ControlsRemappedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_ControlsRemappedEvent_ctor

// @f4 0x140a8c1c0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_QuickContainerStateEvent_ctor {
// The value a quick-container state event carries. Only the storage of the
// event's optional wrapper is described here; the payload type itself lives in
// its own unit.  src: PDB 1.10.155
struct QuickContainerStateData;

// BSTOptional<QuickContainerStateData>: aligned storage for the payload and the
// flag telling whether a value is present.  src: PDB 1.10.155
struct __declspec(align(8)) QuickContainerStateOptional {
    unsigned char AlignedBuffer[184];  // 0x00
    bool hasValue;                     // 0xb8
};

// BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData: the pending
// value plus the flag saying an event was received.  src: PDB 1.10.155
struct __declspec(align(8)) QuickContainerStateEventData {
    QuickContainerStateOptional OptionalValue;  // 0x00
    bool EventReceived;                         // 0xc0
};

// BSTValueRequestEvent<QuickContainerStateEvent>: the sink that asked for the
// current value.  src: PDB 1.10.155
struct QuickContainerStateRequestEvent {
    struct QuickContainerStateEventSink* rValueEventSink;  // 0x00
};

// The sink half of a global value event: the vftable, the cached value and the
// lock guarding it.  src: PDB 1.10.155
struct QuickContainerStateEventSink {
    void* __vftable;                               // 0x00
    QuickContainerStateEventData EventDataStruct;  // 0x08
    // The real lock counts are volatile, so the pair can be read back whole
    // after the two count stores.
    union {
        BSSpinLock DataLock;  // 0xd0
        struct {
            unsigned int mOwningThread;
            volatile unsigned int mLockCount;
        };
        volatile unsigned __int64 mLockPair;
    };
};

// BSTEventSource<T>: the sink list of one event, reached inside a global event
// source object.  src: PDB 1.10.155
struct BSTEventSourceOfQuickContainerState {
    BSSpinLock mLock;  // 0x00
};

struct BSTEventSourceOfQuickContainerStateRequest {
    BSSpinLock mLock;  // 0x00
};

// BSTGlobalEvent::EventSource<T>: the event source registered with the global
// event dispatcher; the base sits behind its vftable pair.  src: PDB 1.10.155
struct QuickContainerStateEventSource {
    void* __vftable;                                  // 0x00
    unsigned char pad08[8];                           // 0x08
    BSTEventSourceOfQuickContainerState eventSource;  // 0x10
};

struct QuickContainerStateRequestEventSource {
    void* __vftable;                                         // 0x00
    unsigned char pad08[8];                                  // 0x08
    BSTEventSourceOfQuickContainerStateRequest eventSource;  // 0x10
};

// The global event dispatcher: its vftable pair, then the kill switch every
// static event source is handed.  src: PDB 1.10.155
struct BSTGlobalEventDispatcher {
    void* __vftable;              // 0x00
    unsigned char pad08[8];       // 0x08
    void* pEventSourceSDMKiller;  // 0x10
};

extern "C" const unsigned char BSTValueEventSink_QuickContainerStateEvent_vftable[];
extern "C" BSTGlobalEventDispatcher* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" QuickContainerStateEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;
extern "C" QuickContainerStateRequestEventSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent;
extern "C" unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateEvent[];
extern "C" unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent[];

extern "C" QuickContainerStateRequestEventSource* BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent(unsigned char* pBuffer, void* pSDMKiller);
extern "C" QuickContainerStateEventSource* BSTGlobalEvent_EventSource_QuickContainerStateEvent_ctor(unsigned char* pBuffer, void* pSDMKiller);
extern "C" void BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_Notify(BSTEventSourceOfQuickContainerStateRequest* pSource, QuickContainerStateRequestEvent* pRequest);
extern "C" void BSTEventSource_QuickContainerStateEvent_RegisterSink(BSTEventSourceOfQuickContainerState* pSource, QuickContainerStateEventSink* pSink);

// BSTValueEventSink<QuickContainerStateEvent>::BSTValueEventSink<QuickContainerStateEvent>.  src: PDB 1.10.155
QuickContainerStateEventSink* BSTValueEventSink_QuickContainerStateEvent_ctor(QuickContainerStateEventSink* self)
{
    self->__vftable = (void*)BSTValueEventSink_QuickContainerStateEvent_vftable;
    // Clear the cached value block, then the lock that guards it.
    QuickContainerStateEventData* pData = &self->EventDataStruct;
    pData->OptionalValue.hasValue = false;
    pData->EventReceived = false;
    self->DataLock.owningThread = 0;
    self->mLockCount = 0;
    (void)self->mLockPair;

    QuickContainerStateEventSource* pSource = BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;
    if (pSource == nullptr) {
        pSource = BSTGlobalEvent_EventSource_QuickContainerStateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->pEventSourceSDMKiller);
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent = pSource;
    }
    BSTEventSource_QuickContainerStateEvent_RegisterSink(&pSource->eventSource, self);

    QuickContainerStateRequestEvent request;
    request.rValueEventSink = self;
    QuickContainerStateRequestEventSource* pRequestSource = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent;
    if (pRequestSource == nullptr) {
        pRequestSource = BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->pEventSourceSDMKiller);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent = pRequestSource;
    }
    BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_Notify(&pRequestSource->eventSource, &request);
    return self;
}
}   // namespace ns_BSTValueEventSink_QuickContainerStateEvent_ctor

// @f4 0x140a8c590
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_QuickContainerStateEvent {
extern "C" void QuickContainerStateData_ctor(void* self);

struct Obj {
    uint8_t unk00[0xb8];
    uint8_t flagB8;
    uint8_t unkB9[7];
    uint8_t flagC0;
};

extern "C" Obj* BSTValueEventSink_BSTEventValueData_ctor_QuickContainerStateEvent(Obj* self, Obj* other)
{
    self->flagB8 = 0;
    if (other->flagB8 != 0) {
        QuickContainerStateData_ctor(self);
        self->flagB8 = 1;
    }
    self->flagC0 = other->flagC0;
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_QuickContainerStateEvent

// @f4 0x140a8c620  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ControlsRemappedEvent {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ControlsRemappedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray::BSTArray_dtor_ControlsRemappedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ControlsRemappedEvent

// @f4 0x140a8c660  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_QuickContainerStateEvent {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_QuickContainerStateEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_QuickContainerStateEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8c6a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ControlsRemappedEvent_BSTArrayHeapAllocator_dtor {
struct BufferStorage
{
    void* data;
    uint32_t capacity;
};
struct Buffer
{
    BufferStorage storage;
    uint32_t size;
};

void BSTArrayHeapAllocator_Deallocate(BufferStorage* storage);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(BufferStorage* storage);

void BSTArray_BSTEventSink_ControlsRemappedEvent_BSTArrayHeapAllocator_dtor(Buffer* buffer)
{
    if (buffer->storage.data)
    {
        BSTArrayHeapAllocator_Deallocate(&buffer->storage);
        buffer->size = 0;
    }
    BSTArrayBase_dtor(&buffer->size);
    BSTArrayHeapAllocator_dtor(&buffer->storage);
}
}   // namespace ns_BSTArray_BSTEventSink_ControlsRemappedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a8c6e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_QuickContainerStateEvent {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_QuickContainerStateEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkQuickContainerStateEventPtrArray::BSTArray_dtor_BSTEventSink_QuickContainerStateEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_QuickContainerStateEvent

// @f4 0x140a8c720  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_dtor {
extern "C" void BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_DestructItems(void* self, uint32_t index, uint32_t count);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct Container {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint8_t unk10[0x110];
    uint32_t count;
};

extern "C" void BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_dtor(Container* self)
{
    void* data;
    if ((self->flags & 0x80000000U) != 0) {
        data = (reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        data = self->data;
    }

    if (data != nullptr) {
        BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_DestructItems(self, 0, self->count);
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->count = 0;
    }

    BSTArrayBase_dtor(&self->count);
}
}   // namespace ns_BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_dtor

// @f4 0x140a8c770  bscore/BSTArray.inl:155
namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor {
extern "C" {
void BSFixedStringCS_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct Elem {
    uint8_t bytes[24];
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[120];
    };
    uint32_t size;

    void* Data() { return local ? inlineBuf : buf; }
    void Clear();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void SmallArr::Clear() {
    if (Data()) {
        uint32_t n = size;
        Elem* p = (Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedStringCS_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor

// @f4 0x140a8c860
namespace ns_BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_dtor {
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
void BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_dtor

// @f4 0x140a8c900
namespace ns_BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_dtor {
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
void BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_dtor

// @f4 0x140a8c9a0
namespace ns_BSTEventSource_ControlsRemappedEvent_dtor {
// The BSTArray base destructors are not declared in the shared header yet.
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

// One of the array members held by the owner object.
struct ArrayMember {
    BSTArrayHeapAllocator heap; // data and capacity of the allocated block
    uint32_t count;             // number of elements currently stored
};

// Owner object that holds three of the array members above.
struct Owner {
    uint64_t unk00;
    ArrayMember first;
    ArrayMember second;
    ArrayMember third;
};

// BSTEventSource_ControlsRemappedEvent_dtor
void BSTEventSource_ControlsRemappedEvent_dtor(Owner* owner)
{
    ArrayMember* member = &owner->third;
    if (member->heap.data != nullptr) {
        member->heap.Deallocate();
        member->count = 0;
    }
    BSTArrayBase_dtor(&member->count);
    BSTArrayHeapAllocator_dtor(&member->heap);

    member = &owner->second;
    if (member->heap.data != nullptr) {
        member->heap.Deallocate();
        member->count = 0;
    }
    BSTArrayBase_dtor(&member->count);
    BSTArrayHeapAllocator_dtor(&member->heap);

    member = &owner->first;
    if (member->heap.data != nullptr) {
        member->heap.Deallocate();
        member->count = 0;
    }
    BSTArrayBase_dtor(&member->count);
    return BSTArrayHeapAllocator_dtor(&member->heap);
}
}   // namespace ns_BSTEventSource_ControlsRemappedEvent_dtor

// @f4 0x140a8ca40
namespace ns_BSTEventSource_QuickContainerStateEvent_dtor {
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
void BSTEventSource_QuickContainerStateEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_QuickContainerStateEvent_dtor

// @f4 0x140a8cae0  bscore/BSTOptional.h:178
namespace ns_BSTOptional_QuickContainerStateData_dtor {
void BSFixedStringCS_dtor(void* string);  // BSFixedString's destructor
void BSFixedString_dtor(void* string);  // the wide string's destructor

// src: reasoned name. An object holding an optional value whose tail is three strings (+0x90, +0x98, +0xa0) and
// whose flag is at +0xb8.
struct OptionalStringRecordB8 {
    char value[0x90];   // 00 (its head is destroyed by 0x140a8c770)
    void* string90;     // 90
    void* string98;     // 98
    void* stringA0;     // a0
    char unkA8[0x10];   // a8
    bool present;       // b8
};

void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(OptionalStringRecordB8* record);  // destroys the head of the value

// src: reasoned name (one instance of an optional reset template). Destroys the held value (strings last to
// first, then the head) and clears the flag.
void BSTOptional_QuickContainerStateData_dtor(OptionalStringRecordB8* record)
{
    if (record->present) {
        BSFixedStringCS_dtor(&record->stringA0);
        BSFixedString_dtor(&record->string98);
        BSFixedStringCS_dtor(&record->string90);
        BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(record);
        record->present = false;
    }
}
}   // namespace ns_BSTOptional_QuickContainerStateData_dtor

// @f4 0x140a8cbf0
namespace ns_BSTSmallArray_BSGFxObject_5_dtor {
struct ShapeRecord {
    void* shape;
    uint32_t ownership;
    void* shapeContext;
    void* material;
    void** children;
    uint32_t childCapacity;
    uint32_t childGrowth;
    uint32_t childCount;
    uint32_t childFlags;
};

struct ShapeStorage {
    uint32_t capacityFlags;
    union {
        ShapeRecord* heapRecords;
        ShapeRecord inlineRecords[5];
    };

    ShapeRecord* entries() {
        return capacityFlags & 0x80000000u ? inlineRecords : heapRecords;
    }
};

struct ArraySize {
    uint32_t count;
    void BSTArrayBase_dtor();
};

extern void BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_DestructItems(ShapeStorage* storage, uint32_t first, uint32_t count);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(ShapeStorage* storage);

struct SmallShapeArray {
    ShapeStorage storage;
    ArraySize size;

    void BSTSmallArray_BSGFxObject_5_dtor();
};

void SmallShapeArray::BSTSmallArray_BSGFxObject_5_dtor() {
    if (storage.entries()) {
        BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_DestructItems(&storage, 0, size.count);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
        size.count = 0;
    }
    size.BSTArrayBase_dtor();
}
}   // namespace ns_BSTSmallArray_BSGFxObject_5_dtor

// @f4 0x140a8cc50  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ControlsRemappedEvent_dtor {
// BSTValueEventSink<ControlsRemappedEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ControlsRemappedEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ControlsRemappedEvent> and of its base BSTEventSink<ControlsRemappedEvent> (src: RTTI)
extern const void* const BSTValueEventSink_ControlsRemappedEvent_vftable[];
extern const void* const BSTEventSink_ControlsRemappedEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;
// BSTEventSource<ControlsRemappedEvent>::UnregisterSink
void BSTEventSource_ControlsRemappedEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ControlsRemappedEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ControlsRemappedEvent(BSTValueEventSink_ControlsRemappedEvent* sink)
{
    sink->vtable = BSTValueEventSink_ControlsRemappedEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent) {
        BSTEventSource_ControlsRemappedEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_ControlsRemappedEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_ControlsRemappedEvent_dtor

// @f4 0x140a8cd30
namespace ns_BSTGlobalEvent_EventSource_dtor_ControlsRemappedEvent {
void BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent;

void BSTGlobalEvent_EventSource_dtor_ControlsRemappedEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ControlsRemappedEvent

// @f4 0x140a8cd60
namespace ns_BSTGlobalEvent_EventSource_dtor_QuickContainerStateEvent {
void BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent;

void BSTGlobalEvent_EventSource_dtor_QuickContainerStateEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_QuickContainerStateEvent

// @f4 0x140a8cd90
namespace ns_BSTGlobalEvent_EventSource_ControlsRemappedEvent_dtor {
void BSTEventSource_ControlsRemappedEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;

void BSTGlobalEvent_EventSource_ControlsRemappedEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_ControlsRemappedEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ControlsRemappedEvent_dtor

// @f4 0x140a8cdc0
namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateEvent_dtor {
// vtable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;

// Singleton that listens for KillSDMEvent and owns a member at +0x10.
struct KillSDMEventListener {
    const void* vtable;
    void* unknown08;
    uint8_t member10[0x8];
};

extern KillSDMEventListener* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent; // the singleton instance

void BSTEventSource_QuickContainerStateEvent_dtor(void* member);

// src: reasoned name (destructor: tears down the member at +0x10, drops to the BSTEventSink<KillSDMEvent> base and
// clears the singleton pointer)
void KillSDMEventListener_Destroy(KillSDMEventListener* listener)
{
    BSTEventSource_QuickContainerStateEvent_dtor(listener->member10);
    listener->vtable = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent = 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateEvent_dtor

// @f4 0x140a8ce00
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_QuickContainerStateEvent {
// BSTValueEventSink_BSTEventValueData_dtor_QuickContainerStateEvent: when the record is set up, releases its three name strings and the rest of its
// state, then marks it as not set up.


void BSFixedStringCS_dtor(NameString* a_name);
void BSFixedString_dtor(NameString* a_name);

struct NamedRecord
{
    void BSTValueEventSink_BSTEventValueData_dtor_QuickContainerStateEvent();
    void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor();

    unsigned char pad00[0x90];
    NameString name90;
    NameString name98;
    NameString nameA0;
    unsigned char padA8[0x10];
    bool initialized;
};

void NamedRecord::BSTValueEventSink_BSTEventValueData_dtor_QuickContainerStateEvent()
{
    if (initialized) {
        BSFixedStringCS_dtor(&nameA0);
        BSFixedString_dtor(&name98);
        BSFixedStringCS_dtor(&name90);
        BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor();
        initialized = false;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_QuickContainerStateEvent

// @f4 0x140a8ce50
namespace ns_ButtonHintData_dtor {
struct GFxObjectInterface;

struct GFxValue
{
    GFxObjectInterface* objectInterface;
    uint32_t type;
    void* managedData;
    uintptr_t auxiliaryData;
};

struct MovieCallback;

struct MovieCallbackList
{
    MovieCallback** entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t nextIndex;
};


struct ButtonHintData
{
    GFxValue target;
    MovieCallbackList pFunctionsA;
    BSFixedStringCS propertyNames[7];
    void* bindingContext;
    BSFixedStringCS eventNames[3];
};

void BSFixedStringCS_dtor(BSFixedStringCS* string);
void BSTArray_dtor_BSGFxFunctionBase(MovieCallbackList* callbacks);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GFxObjectInterface* objectInterface, GFxValue* value, void* managedData);

void ButtonHintData_dtor(ButtonHintData* bindings)
{
    BSFixedStringCS_dtor(&bindings->eventNames[2]);
    BSFixedStringCS_dtor(&bindings->eventNames[1]);
    BSFixedStringCS_dtor(&bindings->eventNames[0]);
    BSFixedStringCS_dtor(&bindings->propertyNames[6]);
    BSFixedStringCS_dtor(&bindings->propertyNames[5]);
    BSFixedStringCS_dtor(&bindings->propertyNames[4]);
    BSFixedStringCS_dtor(&bindings->propertyNames[3]);
    BSFixedStringCS_dtor(&bindings->propertyNames[2]);
    BSFixedStringCS_dtor(&bindings->propertyNames[1]);
    BSFixedStringCS_dtor(&bindings->propertyNames[0]);
    BSTArray_dtor_BSGFxFunctionBase(&bindings->pFunctionsA);

    GFxValue& value = bindings->target;
    const bool managed = (static_cast<uint8_t>(value.type >> 6) & 1) ? true : false;
    if (managed)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value.objectInterface, &value, value.managedData);
        value.objectInterface = 0;
    }
    value.type = 0;
}
}   // namespace ns_ButtonHintData_dtor

// @f4 0x140a8cf10
namespace ns_QuickContainerStateData_dtor {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct QuickContainerStateData {
    char unk0[0x90];  // 0
    char part90[8];    // 90
    char part98[8];    // 98
    char parta0[8];    // a0
};

void BSFixedString_dtor(void* part);  // destroys one member
void BSFixedStringCS_dtor(void* part);  // destroys one member
void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(QuickContainerStateData* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void QuickContainerStateData_dtor(QuickContainerStateData* object)
{
    BSFixedStringCS_dtor(object->parta0);
    BSFixedString_dtor(object->part98);
    BSFixedStringCS_dtor(object->part90);
    BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(object);
}
}   // namespace ns_QuickContainerStateData_dtor

// @f4 0x140a8cf50  bscore/BSTOptional.h:200
namespace ns_BSTOptional_QuickContainerStateData_operator_assign {
uint64_t BSFixedStringCS_dtor(uint64_t);
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(uint64_t);
uint64_t QuickContainerStateData_ctor();
uint64_t QuickContainerStateData_operator_assign();

uint64_t BSTOptional_QuickContainerStateData_operator_assign(uint64_t self, uint64_t arRHS)
{
    if (!(arRHS == self)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arRHS + 0xb8);
        if (!(value1 == 0)) {
            const uint8_t value2 = *reinterpret_cast<const uint8_t*>(self + 0xb8);
            if (!(value2 == 0)) {
                const uint64_t callResult1 = QuickContainerStateData_operator_assign();
                return self;
            }
            const uint64_t callResult1 = QuickContainerStateData_ctor();
            *reinterpret_cast<uint8_t*>(self + 0xb8) = 1;
            return self;
        }
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(self + 0xb8);
        if (!(value2 == 0)) {
            const uint64_t callResult1 = BSFixedStringCS_dtor((self + 0xa0));
            BSFixedString_dtor(self + 0x98);
            BSFixedStringCS_dtor(self + 0x90);
            BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(self);
            *reinterpret_cast<uint8_t*>(self + 0xb8) = 0;
            return self;
        }
        return self;
    }
    return self;
}
}   // namespace ns_BSTOptional_QuickContainerStateData_operator_assign

// @f4 0x140a8d120
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_280(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140a8d170
namespace ns_BSTEventSink_ControlsRemappedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ControlsRemappedEvent;

// src: RTTI (BSTEventSink<ControlsRemappedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ControlsRemappedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ControlsRemappedEvent>::BSTEventSink_ControlsRemappedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ControlsRemappedEvent_scalar_deleting_dtor

// @f4 0x140a8d1c0
namespace ns_BSTEventSink_QuickContainerStateEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class QuickContainerStateEvent;

// src: RTTI (BSTEventSink<QuickContainerStateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_QuickContainerStateEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<QuickContainerStateEvent>::BSTEventSink_QuickContainerStateEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_QuickContainerStateEvent_scalar_deleting_dtor

// @f4 0x140a8d210
namespace ns_BSTValueEventSink_ControlsRemappedEvent_scalar_deleting_dtor {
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

// src: RTTI (ControlsRemappedEvent): the event; its value is one byte.
class ControlsRemappedEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ControlsRemappedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;  // the event's value source

void BSTEventSource_ControlsRemappedEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ControlsRemappedEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent) {
        BSTEventSource_ControlsRemappedEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ControlsRemappedEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ControlsRemappedEvent>* BSTValueEventSink_ControlsRemappedEvent_scalar_deleting_dtor(BSTValueEventSink<ControlsRemappedEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ControlsRemappedEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_ControlsRemappedEvent_scalar_deleting_dtor

// @f4 0x140a8d2a0
namespace ns_BSTValueEventSink_QuickContainerStateEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSink_QuickContainerStateEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSink_QuickContainerStateEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSink_QuickContainerStateEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSink_QuickContainerStateEvent_scalar_deleting_dtor

// @f4 0x140a8d300
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ControlsRemappedEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventControlsRemappedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventControlsRemappedEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ControlsRemappedEvent

// @f4 0x140a8d370
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_QuickContainerStateEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventQuickContainerStateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventQuickContainerStateEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_QuickContainerStateEvent

// @f4 0x140a8d3e0
namespace ns_BSTGlobalEvent_EventSource_ControlsRemappedEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ControlsRemappedEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfControlsRemappedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfControlsRemappedEvent(void* object, uint32_t flags) {
    BSTEventSource_ControlsRemappedEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ControlsRemappedEvent_scalar_deleting_dtor

// @f4 0x140a8d450
namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_QuickContainerStateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfQuickContainerStateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfQuickContainerStateEvent(void* object, uint32_t flags) {
    BSTEventSource_QuickContainerStateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateEvent_scalar_deleting_dtor

// @f4 0x140a8d550
namespace ns_HUDQuickContainer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDQuickContainer_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDQuickContainer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDQuickContainer_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDQuickContainer_scalar_deleting_dtor

// @f4 0x140a8d5b0
namespace ns_InventoryItemDisplayData_scalar_deleting_dtor {
// Scalar deleting destructor shape: runs the destructor and, when bit 0 of the flags is set, returns the object's
// memory to the pooled heap.

struct DeletePool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void MemoryManager_Deallocate(void* a_memory, int32_t a_flags);
};

extern DeletePool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct InventoryItemDisplayData
{
	void BSFixedStringCS_dtor();
	InventoryItemDisplayData* InventoryItemDisplayData_scalar_deleting_dtor(uint32_t a_flags);

	uint64_t ItemName;  // 00
};

InventoryItemDisplayData* InventoryItemDisplayData::InventoryItemDisplayData_scalar_deleting_dtor(uint32_t a_flags)
{
	BSFixedStringCS_dtor();
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, 0);
	}
	return this;
}
}   // namespace ns_InventoryItemDisplayData_scalar_deleting_dtor

// @f4 0x140a8d610
namespace ns_QuickContainerStateData_scalar_deleting_dtor {
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct QuickContainerStateData {
    virtual ~QuickContainerStateData();
    void operator delete(void* ptr);
};

extern "C" void* QuickContainerStateData_scalar_deleting_dtor(QuickContainerStateData* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedStringCS_dtor(p + 0xA0);
    BSFixedString_dtor(p + 0x98);
    BSFixedStringCS_dtor(p + 0x90);
    BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_QuickContainerStateData_scalar_deleting_dtor

// @f4 0x140a8d690  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ControlsRemappedEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_ControlsRemappedEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_ControlsRemappedEvent

// @f4 0x140a8d6f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_QuickContainerStateEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_QuickContainerStateEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_QuickContainerStateEvent

// @f4 0x140a8d750  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ControlsRemappedEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ControlsRemappedEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_ControlsRemappedEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a8d7b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_QuickContainerStateEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_QuickContainerStateEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_QuickContainerStateEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a8d810  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ControlsRemappedEvent {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventControlsRemappedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ControlsRemappedEvent

// @f4 0x140a8d850  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_QuickContainerStateEvent {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventQuickContainerStateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8d890  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ControlsRemappedEvent {
struct BSTEventSinkControlsRemappedEvent;  // BSTEventSink<ControlsRemappedEvent>

// BSTArray<BSTEventSink<ControlsRemappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkControlsRemappedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkControlsRemappedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ControlsRemappedEvent

// @f4 0x140a8d8d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_QuickContainerStateEvent {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkQuickContainerStateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkQuickContainerStateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_QuickContainerStateEvent

// @f4 0x140a8d910  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_AddUninitialized {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x118 bytes inline (count after the inline space).
struct SmallArray118 : public BSTSmallArrayHeapAllocator<0x118>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x38-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_AddUninitialized(SmallArray118* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x118>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x38);
}
}   // namespace ns_BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_AddUninitialized

// @f4 0x140a8d950  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_280_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_280_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 280); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_280_Allocate

// @f4 0x140a8d960  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_280_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_280_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0x118);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_280_Allocate

// @f4 0x140a8d970  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ControlsRemappedEvent {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ControlsRemappedEvent

// @f4 0x140a8d9a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_QuickContainerStateEvent {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8d9d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ControlsRemappedEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkControlsRemappedEvent;  // BSTEventSink<ControlsRemappedEvent>

// BSTArray<BSTEventSink<ControlsRemappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkControlsRemappedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ControlsRemappedEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140a8da00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_QuickContainerStateEvent {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkQuickContainerStateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_QuickContainerStateEvent

// @f4 0x140a8da30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_Clear {
// BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_Clear: clears a small array (inline buffer of 0x118 bytes): destroys all elements,
// frees a heap block when asked, and sets the size to zero.

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* Buffer() { return (capacityAndFlag & 0x80000000) ? storage.local : storage.heap; }
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t capacityAndFlag;
    unsigned char pad04[0x4];
    union
    {
        void* heap;
        unsigned char local[N];
    } storage;
};

struct SmallRecordArray
{
    void BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_Clear(bool a_freeMemory);
    void BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_DestructItems(uint32_t a_first, uint32_t a_count);

    BSTSmallArrayHeapAllocator<0x118> allocator;
    BSTArrayBase base;
};

void SmallRecordArray::BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_Clear(bool abFreeMemory)
{
    void* buffer = allocator.Buffer();
    if (buffer) {
        BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_DestructItems(0, base.size);
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_Clear

// @f4 0x140a8da90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_Clear {
extern "C" {
void BSFixedStringCS_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct Elem {
    uint8_t raw[0x18];
    ~Elem() { BSFixedStringCS_dtor(this); }
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x78];
    };
    uint32_t size;

    Elem* Data() {
        return local ? (Elem*)inlineBuf : (Elem*)heapPtr;
    }

    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void SmallArr::ClearElements(bool abFreeMemory) {
    if (Data()) {
        uint32_t n = size;
        Elem* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_Clear

// @f4 0x140a8db20  bscore/BSTOptional.h:187
namespace ns_BSTOptional_QuickContainerStateData_ClearValue {
// src: reasoned name. An optional holding a value whose base part (0x90 bytes) is followed by three strings.
struct OptionalStringRecord {
    char base[0x90];   // 00  destroyed by 0x140a8c770
    void* string90;    // 90
    void* string98;    // 98
    void* stringA0;    // A0
    char unkA8[0x10];  // A8
    bool present;      // B8
};

void BSFixedStringCS_dtor(void* string);  // BSFixedString's destructor
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)
void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(void* record);  // destroys the base part

// src: reasoned name (one instance of an optional's reset, written out as a free function). When it holds a value,
// destroys the three strings (last first) and the base part, then marks it empty.
void BSTOptional_QuickContainerStateData_ClearValue(OptionalStringRecord* optional)
{
    if (optional->present) {
        BSFixedStringCS_dtor(&optional->stringA0);
        BSFixedString_dtor(&optional->string98);
        BSFixedStringCS_dtor(&optional->string90);
        BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(optional);
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_QuickContainerStateData_ClearValue

// @f4 0x140a8db70  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_ControlsRemappedEvent_CopyEventData {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_ControlsRemappedEvent_CopyEventData

// @f4 0x140a8dd10  bscore/BSTValueEvent.h:218
namespace ns_BSTValueEventSink_QuickContainerStateEvent_CopyEventData_HUDQuickContainer {
struct QuickContainerStateData
{
    QuickContainerStateData() throw() {}
    QuickContainerStateData(const QuickContainerStateData& rhs);
    void* data[0x17];
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() throw() : bHasValue(false) {}
    BSTOptional(const BSTOptional& aRhs) throw() : bHasValue(false)
    {
        if (aRhs.bHasValue)
        {
            new (&Value) T(aRhs.Value);
            bHasValue = true;
        }
    }

    T Value;
    bool bHasValue;
};



template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    class BSTEventValueData
    {
    public:
        BSTOptional<QuickContainerStateData> OptionalValue;
        bool EventReceived;
    };

    BSTEventValueData CopyEventData() const;

    BSTEventValueData EventDataStruct;  // 0x08
    BSSpinLock DataLock;                // 0xd0
};

// src: PC_PDB_2019 0x140a8dd10
template <>
BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData BSTValueEventSink<QuickContainerStateEvent>::CopyEventData() const
{
    BSAutoLock<BSSpinLock> lock(const_cast<BSSpinLock&>(DataLock));
    BSTEventValueData data = EventDataStruct;
    return data;
}
}   // namespace ns_BSTValueEventSink_QuickContainerStateEvent_CopyEventData_HUDQuickContainer

// @f4 0x140a8ddb0  bscore/BSTOptional.h:348
namespace ns_BSTOptional_QuickContainerStateData_Create {
// src: reasoned name. An optional value constructed in place, with its flag at +0xb8.
struct OptionalPlacedFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void QuickContainerStateData_ctor(OptionalPlacedFb8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_QuickContainerStateData_Create(OptionalPlacedFb8* optional)
{
    if (optional) {
        QuickContainerStateData_ctor(optional);
    }
    optional->present = true;
}
}   // namespace ns_BSTOptional_QuickContainerStateData_Create

// @f4 0x140a8dde0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_280_Deallocate {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_280_Deallocate(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_280_Deallocate

// @f4 0x140a8ddf0  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_280_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_280_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_280_Deallocate

// @f4 0x140a8de00  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_120_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_120_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_120_Deallocate

// @f4 0x140a8de10  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_ControlsRemappedEvent {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_ControlsRemappedEvent();
};

// Calls virtual function 0 with 0.
void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_ControlsRemappedEvent()
{
    Call(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_ControlsRemappedEvent

// @f4 0x140a8de20  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_QuickContainerStateEvent {
// BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_QuickContainerStateEvent: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_QuickContainerStateEvent();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_QuickContainerStateEvent()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8de30  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_ControlsRemappedEvent {
// BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_ControlsRemappedEvent: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_ControlsRemappedEvent();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_ControlsRemappedEvent()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_ControlsRemappedEvent

// @f4 0x140a8de40  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_QuickContainerStateEvent {
// BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_QuickContainerStateEvent: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_QuickContainerStateEvent();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_QuickContainerStateEvent()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_QuickContainerStateEvent

// @f4 0x140a8de50  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTValueRequestEvent_ControlsRemappedEvent()
{
}

// @f4 0x140a8de60  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTValueRequestEvent_QuickContainerStateEvent()
{
}

// @f4 0x140a8de70  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTEventSink_ControlsRemappedEvent()
{
}

// @f4 0x140a8de80  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTEventSink_QuickContainerStateEvent()
{
}

// @f4 0x140a8de90  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_DestructItems {
struct BSGFxFunctionBase {
    virtual void Unk_00(int);
};

void BSTArrayBase_dtor(__int64);
void BSTArrayHeapAllocator_Deallocate(__int64);
void BSTArrayHeapAllocator_dtor(__int64);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(__int64, __int64, __int64);

void BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_DestructItems(__int64 obj, int aiStartIndex, int aiCount)
{
    __int64 value3;
    __int64 count;
    __int64 cursor2;
    __int64 cursor3;
    unsigned int value4;
    __int64 count2;
    __int64 ptr;
    if ((*(int*)obj & (-2147483647 - 1)) != 0) {
        value3 = obj + 8;
    } else {
        value3 = *(__int64*)(obj + 8);
    }
    __int64 cursor = (__int64)(unsigned int)aiStartIndex * 56 + value3;
    if (aiCount != (unsigned int)0) {
        count = (unsigned int)aiCount;
        cursor2 = cursor + 32;
        do {
            cursor3 = *(__int64*)cursor2;
            if (cursor3 != 0) {
                value4 = *(int*)(cursor2 + 0x10);
                if (value4 != 0) {
                    count2 = value4;
                    do {
                        ptr = *(__int64*)cursor3;
                        if (ptr != 0) {
                            ((BSGFxFunctionBase*)ptr)->Unk_00(1);
                        }
                        cursor3 += 8;
                        --count2;
                    } while (count2 != 0);
                }
                BSTArrayHeapAllocator_Deallocate(cursor2);
                *(int*)(cursor2 + 0x10) = (unsigned int)(__int64)(unsigned int)0;
            }
            BSTArrayBase_dtor(cursor2 + 16);
            BSTArrayHeapAllocator_dtor(cursor2);
            if (((unsigned char)((unsigned int)*(int*)(cursor2 - 0x18) >> 6) & 1) != 0) {
                Scaleform_GFx_Value_ObjectInterface_ObjectRelease(*(__int64*)cursor, cursor, *(__int64*)(cursor2 - 0x10));
                *(__int64*)cursor = 0;
            }
            *(int*)(cursor2 - 0x18) = (unsigned int)(__int64)(unsigned int)0;
            cursor2 += 56;
            cursor += 56;
            --count;
        } while (count != 0);
    }
}
}   // namespace ns_BSTArray_BSGFxObject_BSTSmallArrayHeapAllocator_280_DestructItems

// @f4 0x140a8df80  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_InventoryItemDisplayData {
extern void BSFixedStringCS_dtor(BSFixedStringCS* itemName);

class InventoryItemDisplayData {
public:
    BSFixedStringCS itemName;
    unsigned int itemCount;
    unsigned int equipState;
    unsigned int filterFlag;
    bool isLegendary;
    bool isFavorite;
    bool isTaggedForSearch;
    bool isBetterThanEquippedItem;
};

template <unsigned int N> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>
    : public BSTSmallArrayHeapAllocator<120>, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140a8df80
void BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef InventoryItemDisplayData Item;
    void* data = (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        BSFixedStringCS_dtor(&item[i].itemName);
}
}   // namespace ns_BSTArray_DestructItems_InventoryItemDisplayData

// @f4 0x140a8dfd0  bscore/BSTOptional.h:368
namespace ns_BSTOptional_QuickContainerStateData_DestructValue {
// src: reasoned name. An optional holding a value whose base part (0x90 bytes) is followed by three strings.
struct OptionalStringRecord {
    char base[0x90];   // 00  destroyed by 0x140a8c770
    void* string90;    // 90
    void* string98;    // 98
    void* stringA0;    // A0
    char unkA8[0x10];  // A8
    bool present;      // B8
};

void BSFixedStringCS_dtor(void* string);  // BSFixedString's destructor
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)
void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(void* record);  // destroys the base part

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Destroys the
// three strings (last first) and the base part, then marks the optional empty.
void BSTOptional_QuickContainerStateData_DestructValue(OptionalStringRecord* optional)
{
    BSFixedStringCS_dtor(&optional->stringA0);
    BSFixedString_dtor(&optional->string98);
    BSFixedStringCS_dtor(&optional->string90);
    BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(optional);
    optional->present = false;
}
}   // namespace ns_BSTOptional_QuickContainerStateData_DestructValue

// @f4 0x140a8e020  game/interface/hud/HUDQuickContainerDataModel.h:80
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0xa0];
    void* part;  // a0
};

int BSFixedStringCS_QLength(void* part);  // a count of the part

// src: reasoned name. Whether the part at +0xa0 reports anything.
bool QuickContainerStateData_HasPerkButton(Record* record)
{
    return BSFixedStringCS_QLength(&record->part) != 0;
}

// @f4 0x140a8e040  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ControlsRemappedEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ControlsRemappedEvent

// @f4 0x140a8e070  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_QuickContainerStateEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8e0a0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ControlsRemappedEvent {
// BSTGlobalEvent::EventSource<ControlsRemappedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceControlsRemappedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceControlsRemappedEvent();
};

extern BSTGlobalEvent_EventSourceControlsRemappedEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ControlsRemappedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceControlsRemappedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceControlsRemappedEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent->~BSTGlobalEvent_EventSourceControlsRemappedEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ControlsRemappedEvent

// @f4 0x140a8e0d0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_QuickContainerStateEvent {
// BSTGlobalEvent::EventSource<QuickContainerStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQuickContainerStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceQuickContainerStateEvent();
};

extern BSTGlobalEvent_EventSourceQuickContainerStateEvent* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceQuickContainerStateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQuickContainerStateEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent->~BSTGlobalEvent_EventSourceQuickContainerStateEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_QuickContainerStateEvent

// @f4 0x140a8e100  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ControlsRemappedEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ControlsRemappedEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventControlsRemappedEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ControlsRemappedEvent

// @f4 0x140a8e130  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_QuickContainerStateEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventQuickContainerStateEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8e160  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ControlsRemappedEvent {
// BSTGlobalEvent::EventSource<ControlsRemappedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceControlsRemappedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceControlsRemappedEvent();
};

extern BSTGlobalEvent_EventSourceControlsRemappedEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ControlsRemappedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ControlsRemappedEvent>>>>
struct BSTGlobalEvent_EventSourceControlsRemappedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceControlsRemappedEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent->~BSTGlobalEvent_EventSourceControlsRemappedEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ControlsRemappedEvent

// @f4 0x140a8e190  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_QuickContainerStateEvent {
// BSTGlobalEvent::EventSource<QuickContainerStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQuickContainerStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceQuickContainerStateEvent();
};

extern BSTGlobalEvent_EventSourceQuickContainerStateEvent* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateEvent>>>>
struct BSTGlobalEvent_EventSourceQuickContainerStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQuickContainerStateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent->~BSTGlobalEvent_EventSourceQuickContainerStateEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_QuickContainerStateEvent

// @f4 0x140a8e1c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ControlsRemappedEvent {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventControlsRemappedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ControlsRemappedEvent

// @f4 0x140a8e1f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_QuickContainerStateEvent {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventQuickContainerStateEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_QuickContainerStateEvent

// @f4 0x140a8e220  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ControlsRemappedEvent {
struct BSTEventSinkControlsRemappedEvent;  // BSTEventSink<ControlsRemappedEvent>

// BSTArray<BSTEventSink<ControlsRemappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkControlsRemappedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkControlsRemappedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ControlsRemappedEvent

// @f4 0x140a8e250  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_QuickContainerStateEvent {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkQuickContainerStateEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkQuickContainerStateEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_QuickContainerStateEvent

// @f4 0x140a8e280  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ControlsRemappedEvent_Notify

// @f4 0x140a8e580  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_QuickContainerStateEvent_Notify

// @f4 0x140a8e8a0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ControlsRemappedEvent_OnEventReceived {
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

// src: RTTI (ControlsRemappedEvent): the event; its value is one byte.
class ControlsRemappedEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ControlsRemappedEvent>, called from its ProcessEvent at 0x140a8e9c0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_ControlsRemappedEvent_OnEventReceived(ValueEventSinkFields<ControlsRemappedEvent>* sink, const OptionalEventValue<ControlsRemappedEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_ControlsRemappedEvent_OnEventReceived

// @f4 0x140a8e9c0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_ControlsRemappedEvent_ProcessEvent {
void BSTValueEventSink_ControlsRemappedEvent_OnEventReceived();

int BSTValueEventSink_ControlsRemappedEvent_ProcessEvent()
{
    BSTValueEventSink_ControlsRemappedEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_ControlsRemappedEvent_ProcessEvent

// @f4 0x140a8e9d0  bscore/BSTValueEvent.h:210
void BSTValueEventSink_QuickContainerStateEvent_OnEventReceived();

int BSTValueEventSink_QuickContainerStateEvent_ProcessEvent()
{
    BSTValueEventSink_QuickContainerStateEvent_OnEventReceived();
    return 0;
}

// @f4 0x140a8e9e0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ControlsRemappedEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ProcessEvent_ControlsRemappedEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ControlsRemappedEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ControlsRemappedEvent

// @f4 0x140a8ea20  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_QuickContainerStateEvent {
// src: PDB 1.10.155
// Kill-event handler of a BSTGlobalEvent event source: it leaves the kill event
// source and destroys the singleton instance of the event source.
// The singleton's vftable slot 0 is its scalar deleting destructor.
class BSTGlobalEventEventSource
{
public:
	virtual ~BSTGlobalEventEventSource() {}
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent;  // src: reasoned - the live event source instance

// BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* apEventSource, void* apSink);

// src: PDB 1.10.155 - BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateEvent> >::ProcessEvent
int BSTGlobalEvent_EventSource_ProcessEvent_QuickContainerStateEvent(void* apThis, const void* arEvent, void* apEventSource)
{
	BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, apThis);
	if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent != 0)
	{
		reinterpret_cast<BSTGlobalEventEventSource*>(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent)->~BSTGlobalEventEventSource();
		BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent = 0;
	}
	return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_QuickContainerStateEvent

// @f4 0x140a8ea60  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ControlsRemappedEvent_ProcessEvent {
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

class ControlsRemappedEvent;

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

extern BSTGlobalEvent::EventSource<ControlsRemappedEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ControlsRemappedEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ControlsRemappedEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ControlsRemappedEvent_ProcessEvent

// @f4 0x140a8eaa0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateEvent_ProcessEvent {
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

class QuickContainerStateEvent;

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

extern BSTGlobalEvent::EventSource<QuickContainerStateEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<QuickContainerStateEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateEvent_ProcessEvent

// @f4 0x140a8eae0  bsdevices/UserEventDefines.h:101
extern int UserEvents_QActivate_local_static_guard;
extern unsigned char UserEvents_QActivate_ActivateStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QActivate_ActivateStr();

void* UserEvents_QActivate()
{
    if ((UserEvents_QActivate_local_static_guard & 1) == 0)
    {
        UserEvents_QActivate_local_static_guard = UserEvents_QActivate_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QActivate_ActivateStr, "Activate");
        atexit_atonexit(atexit_UserEvents_QActivate_ActivateStr);
    }
    return UserEvents_QActivate_ActivateStr;
}

// @f4 0x140a8ed60  bsdevices/UserEventDefines.h:125
namespace ns_UserEvents_QJump {
extern int UserEvents_QJump_local_static_guard;
extern unsigned char UserEvents_QJump_JumpStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QJump_JumpStr();

void* UserEvents_QJump()
{
    if ((UserEvents_QJump_local_static_guard & 1) == 0)
    {
        UserEvents_QJump_local_static_guard = UserEvents_QJump_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QJump_JumpStr, "Jump");
        atexit_atonexit(atexit_UserEvents_QJump_JumpStr);
    }
    return UserEvents_QJump_JumpStr;
}
}   // namespace ns_UserEvents_QJump

// @f4 0x140a8edc0  bsdevices/UserEventDefines.h:188
namespace ns_UserEvents_QReadyWeapon {
extern int UserEvents_QReadyWeapon_local_static_guard;
extern unsigned char UserEvents_QReadyWeapon_ReadyWeaponStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QReadyWeapon_ReadyWeaponStr();

void* UserEvents_QReadyWeapon()
{
    if ((UserEvents_QReadyWeapon_local_static_guard & 1) == 0)
    {
        UserEvents_QReadyWeapon_local_static_guard = UserEvents_QReadyWeapon_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QReadyWeapon_ReadyWeaponStr, "ReadyWeapon");
        atexit_atonexit(atexit_UserEvents_QReadyWeapon_ReadyWeaponStr);
    }
    return UserEvents_QReadyWeapon_ReadyWeaponStr;
}
}   // namespace ns_UserEvents_QReadyWeapon

// @f4 0x140a8ee50  bscore/BSTArray.h:844
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_280_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x118-byte elements.
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_280_Reallocate(BlockStoreOwner* owner, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x118);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_280_Reallocate

// @f4 0x140a8ee80  bscore/BSTSmallArray.inl:50
namespace ns_BSTSmallArrayHeapAllocator_280_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x118-byte elements.
void BSTSmallArrayHeapAllocator_280_Reallocate(BlockStore* store, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x118);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_280_Reallocate

// @f4 0x140a8eeb0  bscore/bstevent.h:131
namespace ns_BSTEventSource_ControlsRemappedEvent_RegisterSink {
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

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ControlsRemappedEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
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
        if (list->Find(pSink) == 0xFFFFFFFF)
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
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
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
}   // namespace ns_BSTEventSource_ControlsRemappedEvent_RegisterSink

// @f4 0x140a8f060  bscore/bstevent.h:131
namespace ns_BSTEventSource_QuickContainerStateEvent_RegisterSink {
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

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_QuickContainerStateEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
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
        if (list->Find(pSink) == 0xFFFFFFFF)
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
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_QuickContainerStateEvent_RegisterSink

// @f4 0x140a8f210  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_ControlsRemappedEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a8f270  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_QuickContainerStateEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a8f2d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_ControlsRemappedEvent {
void BSTArray_RemoveFast_BSTEventSink_ControlsRemappedEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_ControlsRemappedEvent

// @f4 0x140a8f330  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_QuickContainerStateEvent {
void BSTArray_RemoveFast_BSTEventSink_QuickContainerStateEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_QuickContainerStateEvent

// @f4 0x140a8f390  bscore/BSTOptional.h:242
namespace ns_BSTOptional_QuickContainerStateData_SetValue {
// src: reasoned name. An optional value with its flag at +0xb8.
struct OptionalAssignedFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void QuickContainerStateData_operator_assign(OptionalAssignedFb8* optional, const void* value);  // assigns over the held value
void QuickContainerStateData_ctor(OptionalAssignedFb8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_QuickContainerStateData_SetValue(OptionalAssignedFb8* optional, const void* arValue)
{
    if (optional->present) {
        QuickContainerStateData_operator_assign(optional, arValue);
    } else {
        QuickContainerStateData_ctor(optional, arValue);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_QuickContainerStateData_SetValue

// @f4 0x140a8f3e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ControlsRemappedEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ControlsRemappedEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ControlsRemappedEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BSTEventSink_ControlsRemappedEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ControlsRemappedEvent_UnregisterSink

// @f4 0x140a8f580  bscore/bstevent.h:166
namespace ns_BSTEventSource_QuickContainerStateEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_QuickContainerStateEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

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
            BSTArray_RemoveFast_BSTEventSink_QuickContainerStateEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_QuickContainerStateEvent_UnregisterSink

// @f4 0x142a80830  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuickContainer {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuickContainer();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuickContainer() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuickContainer);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuickContainer

// @f4 0x142a80860  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDQuickContainer()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a80870  bsresource/BSResourceEntryDB.h:534
union init_Scaleform_Render_Matrix3x4_float_Identity_HUDQuickContainer_Row {
    float f[4];
    uint64_t q[2];
};

extern init_Scaleform_Render_Matrix3x4_float_Identity_HUDQuickContainer_Row Scaleform_Render_Matrix3x4_float_Identity[3];

// Static initializer: sets the global 3x4 matrix to the identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_HUDQuickContainer()
{
    Scaleform_Render_Matrix3x4_float_Identity[0].q[0] = 0;
    Scaleform_Render_Matrix3x4_float_Identity[1].q[0] = 0;
    Scaleform_Render_Matrix3x4_float_Identity[2].q[1] = 0;
    Scaleform_Render_Matrix3x4_float_Identity[0].f[0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1].f[1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2].f[2] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0].q[1] = 0;
    Scaleform_Render_Matrix3x4_float_Identity[1].q[1] = 0;
    Scaleform_Render_Matrix3x4_float_Identity[2].q[0] = 0;
}

// @f4 0x142a808c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainer {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainer;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainer()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainer

// @f4 0x142a808d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainer {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainer;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainer()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainer

// @f4 0x142a808e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDQuickContainer {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDQuickContainer;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDQuickContainer()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDQuickContainer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDQuickContainer

// @f4 0x142a808f0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDQuickContainer {
extern float DEG_1_HUDQuickContainer;
extern float DEG_15_HUDQuickContainer;

// Derives one global setting from another at startup.
void init_DEG_15_HUDQuickContainer()
{
    DEG_15_HUDQuickContainer = DEG_1_HUDQuickContainer * 15.0f;
}
}   // namespace ns_init_DEG_15_HUDQuickContainer

// @f4 0x142a80910  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDQuickContainer {
extern float DEG_TO_RAD_HUDQuickContainer;
extern float DEG_1_HUDQuickContainer;

void init_DEG_1_HUDQuickContainer()
{
    DEG_1_HUDQuickContainer = DEG_TO_RAD_HUDQuickContainer;
}
}   // namespace ns_init_DEG_1_HUDQuickContainer

// @f4 0x142a80930  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDQuickContainer[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDQuickContainer()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDQuickContainer, 0);
}

// @f4 0x142a809a0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_HUDQuickContainer;
extern float fBS2HkScaleSC_HUDQuickContainer;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_HUDQuickContainer()
{
    fBS2HkScaleSC_HUDQuickContainer = 1.0f / fHk2BSScaleSC_HUDQuickContainer;
}

// @f4 0x142a809c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDQuickContainer {
extern float DEG_15_HUDQuickContainer;
extern float fMaxAngleToConsiderForwardC_HUDQuickContainer;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDQuickContainer()
{
    fMaxAngleToConsiderForwardC_HUDQuickContainer = DEG_15_HUDQuickContainer;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDQuickContainer

// @f4 0x142a809e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDQuickContainer {
extern float DEG_1_HUDQuickContainer;
extern float fSmallAngleS_HUDQuickContainer;

void init_Movement_Constants_fSmallAngleS_HUDQuickContainer()
{
    fSmallAngleS_HUDQuickContainer = DEG_1_HUDQuickContainer;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDQuickContainer

// @f4 0x142a80a00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDQuickContainer {
extern float DEG_1_HUDQuickContainer;
extern float fSmallAngleSpeedS_HUDQuickContainer;

void init_Movement_Constants_fSmallAngleSpeedS_HUDQuickContainer()
{
    fSmallAngleSpeedS_HUDQuickContainer = DEG_1_HUDQuickContainer;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDQuickContainer

// @f4 0x142a80a20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDQuickContainer {
extern float fBS2HkScaleSC_HUDQuickContainer;
extern float vBS2HkScaleSC_HUDQuickContainer;
extern float vBS2HkScaleSC_m128_f32_1_HUDQuickContainer;
extern float vBS2HkScaleSC_m128_f32_2_HUDQuickContainer;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_HUDQuickContainer()
{
    vBS2HkScaleSC_HUDQuickContainer = fBS2HkScaleSC_HUDQuickContainer;
    vBS2HkScaleSC_m128_f32_1_HUDQuickContainer = fBS2HkScaleSC_HUDQuickContainer;
    vBS2HkScaleSC_m128_f32_2_HUDQuickContainer = fBS2HkScaleSC_HUDQuickContainer;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDQuickContainer

// @f4 0x142a80a50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDQuickContainer {
extern float fHk2BSScaleSC_HUDQuickContainer;
extern float vHk2BSScaleSC_HUDQuickContainer;
extern float vHk2BSScaleSC_m128_f32_1_HUDQuickContainer;
extern float vHk2BSScaleSC_m128_f32_2_HUDQuickContainer;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_HUDQuickContainer()
{
    vHk2BSScaleSC_HUDQuickContainer = fHk2BSScaleSC_HUDQuickContainer;
    vHk2BSScaleSC_m128_f32_1_HUDQuickContainer = fHk2BSScaleSC_HUDQuickContainer;
    vHk2BSScaleSC_m128_f32_2_HUDQuickContainer = fHk2BSScaleSC_HUDQuickContainer;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDQuickContainer

// @f4 0x142bca990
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

// @f4 0x142bca9f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainer

// @f4 0x142bcaa00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainer

// @f4 0x142bcaa10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDQuickContainer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDQuickContainer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDQuickContainer

// @f4 0x142bcaa20
namespace ns_atexit_UserEvents_QActivate_ActivateStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QActivate_ActivateStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QActivate_ActivateStr() { BSFixedString_dtor(&UserEvents_QActivate_ActivateStr); }
}   // namespace ns_atexit_UserEvents_QActivate_ActivateStr

// @f4 0x142bcaa30
namespace ns_atexit_UserEvents_QJump_JumpStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QJump_JumpStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QJump_JumpStr() { BSFixedString_dtor(&UserEvents_QJump_JumpStr); }
}   // namespace ns_atexit_UserEvents_QJump_JumpStr

// @f4 0x142bcaa40
namespace ns_atexit_UserEvents_QReadyWeapon_ReadyWeaponStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QReadyWeapon_ReadyWeaponStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QReadyWeapon_ReadyWeaponStr() { BSFixedString_dtor(&UserEvents_QReadyWeapon_ReadyWeaponStr); }
}   // namespace ns_atexit_UserEvents_QReadyWeapon_ReadyWeaponStr
