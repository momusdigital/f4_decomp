// src/f4staging/f4blk_140a80000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a8a040
namespace f4m_140a8a040 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a8a040 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a8a040 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a8a040* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140a8a040* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a8a040(void* context, Entry140a8a040** item)
{
    EntryManager140a8a040* manager = DAT_1458cd0a0;
    Entry140a8a040* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a8a040

// @f4 0x140a8a4d0
namespace f4m_140a8a4d0 {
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

class BSGFxFunctionBase;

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

extern "C" void FUN_141b10fc0(BSTArrayBase* base);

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
        FUN_141b10fc0(&base);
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

class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject() throw();
    uint8_t pad08[0x48];
};

struct ApplyColorUpdateEvent {};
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

extern "C" BSTGlobalEvent_ControlsRemappedEvent* DAT_145a65870;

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
        if (DAT_145a65870 != 0) {
            DAT_145a65870->source.UnregisterSink(this);
        }
        if (bRegistered) {
            bRegistered = false;
        }
    }

    uint8_t pad08;
    bool bRegistered;
    uint8_t pad0A[14];
};

class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget() throw();
    uint8_t pad08[0xa8];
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
}   // namespace f4m_140a8a4d0

// @f4 0x140a8a960
namespace f4m_140a8a960 {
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

// ---- BSFixedString / BSFixedStringCS (private stand-ins)
class BSFixedStringCS {
public:
    unsigned QLength() const;
    void* m_data;
};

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

class BSGFxShaderFXTarget {
public:
    void SetToHUDColor(bool abValue);
    void SetBackgroundEnabled(bool abValue);
    char m_pad[0xb0];
};

class ButtonHintBar {
public:
    char m_pad[0xd8];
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

void FUN_140b05110(ButtonHintData* apButton, bool abValue);
void FUN_140b050d0(ButtonHintData* apButton, bool abValue);
extern bool DAT_143772a38;

void HUDQuickContainer::PopulateItemList(const QuickContainerStateData& arState)
{
    ListItems_mc.SetToHUDColor(arState.IsStealingMode());

    AButton.SetButtonText(arState.AButtonText);
    FUN_140b05110(&AButton, true);
    FUN_140b050d0(&AButton, !arState.ButtonAEnabled);

    FUN_140b05110(&XButton, true);
    FUN_140b050d0(&XButton, !arState.ButtonXEnabled);

    FUN_140b05110(&YButton, arState.PerkButtonText.QLength() != 0);
    YButton.SetButtonText(arState.PerkButtonText);
    FUN_140b050d0(&YButton, !arState.PerkButtonEnabled);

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

    if (DAT_143772a38 || arState.IsNewContainer || arState.RefreshContainerSize)
        m_root.Invoke("UpdateComponentPositions", 0);

    Scaleform::GFx::Value kClipIndex(arState.SelectedClipIndex);
    m_root.Invoke("UpdateList", 0, &kClipIndex, 1);
    bool bManaged = ((kClipIndex.uiType >> 6) & 1) != 0;
    if (bManaged)
        ((Scaleform::GFx::Value::ObjectInterface*)kClipIndex.pObject)->ObjectRelease(&kClipIndex, kClipIndex.mData.p);
}
}   // namespace f4m_140a8a960

// @f4 0x140a8ac10
namespace f4m_140a8ac10 {
struct Object2_140a8ac10
{
    const char* text;                 
};

struct ActionTemp_140a8ac10
{
    uint64_t unk00;                    
};

struct Object_140a8ac10
{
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
    uint64_t unk58;                    
    uint64_t unk60;                    
    uint64_t unk68;                    
    uint64_t unk70;                    
    uint64_t unk78;                    
    uint64_t unk80;                    
    uint64_t unk88;                    
    uint64_t unk90;                    
    uint64_t unk98;                    
    uint64_t unkA0;                    
    uint64_t unkA8;                    
    uint64_t unkB0;                    
    uint64_t unkB8;                    
    uint64_t unkC0;                    
    uint64_t unkC8;                    
    uint64_t unkD0;                    
    uint64_t unkD8;                    
    uint64_t unkE0;                    
    uint64_t unkE8;                    
    uint64_t unkF0;                    
    uint64_t unkF8;                    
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
    uint64_t activate;                 
    uint64_t unk420;                   
    uint64_t unk428;                   
    uint64_t unk430;                   
    uint64_t unk438;                   
    uint64_t unk440;                   
    uint64_t unk448;                   
    uint64_t unk450;                   
    uint64_t unk458;                   
    uint64_t unk460;                   
    uint64_t unk468;                   
    uint64_t unk470;                   
    uint64_t unk478;                   
    uint64_t unk480;                   
    uint64_t unk488;                   
    uint64_t unk490;                   
    uint64_t unk498;                   
    uint64_t unk4A0;                   
    uint64_t unk4A8;                   
    uint64_t readyWeapon;              
    uint64_t unk4B8;                   
    uint64_t unk4C0;                   
    uint64_t unk4C8;                   
    uint64_t unk4D0;                   
    uint64_t unk4D8;                   
    uint64_t unk4E0;                   
    uint64_t unk4E8;                   
    uint64_t unk4F0;                   
    uint64_t unk4F8;                   
    uint64_t unk500;                   
    uint64_t unk508;                   
    uint64_t unk510;                   
    uint64_t unk518;                   
    uint64_t unk520;                   
    uint64_t unk528;                   
    uint64_t unk530;                   
    uint64_t unk538;                   
    uint64_t unk540;                   
    uint64_t jump;                     
};

extern Object2_140a8ac10 DAT_145a65830;
extern uint32_t DAT_145a65838;
extern Object2_140a8ac10 DAT_145a65840;
extern uint32_t DAT_145a65848;
extern Object2_140a8ac10 DAT_145a65850;
extern uint32_t DAT_145a65858;
extern uint8_t DAT_142bcaa20;
extern uint8_t DAT_142bcaa30;
extern uint8_t DAT_142bcaa40;
extern char DAT_142cb0560;
extern char DAT_142d18520;
extern char DAT_142cbd274;

void FUN_141b41d40(Object2_140a8ac10* self, const char* text);
void FUN_141b426a0(ActionTemp_140a8ac10* temp);
void FUN_141b427e0(ActionTemp_140a8ac10* temp);
void FUN_1412c0af0(Object2_140a8ac10* name, ActionTemp_140a8ac10* out1, ActionTemp_140a8ac10* out2);
void FUN_140b05150(void* slot, ActionTemp_140a8ac10* arg1, ActionTemp_140a8ac10* arg2, ActionTemp_140a8ac10* arg3);
void FUN_142936bcc(void* registry);

static inline void InitActionName_140a8ac10(uint32_t* flag, Object2_140a8ac10* name, const char* text, void* registry)
{
    uint32_t bits = *flag;
    if ((bits & 1) == 0)
    {
        *flag = bits | 1;
        FUN_141b41d40(name, text);
        FUN_142936bcc(registry);
    }
}

void FUN_140a8ac10(Object_140a8ac10* object)
{
    ActionTemp_140a8ac10 temp38;
    ActionTemp_140a8ac10 temp30;

    FUN_141b426a0(&temp38);
    FUN_141b426a0(&temp30);

    InitActionName_140a8ac10(&DAT_145a65838, &DAT_145a65830, &DAT_142cb0560, &DAT_142bcaa20);
    FUN_1412c0af0(&DAT_145a65830, &temp38, &temp30);
    FUN_140b05150(&object->activate, &temp38, &temp30, &temp30);

    InitActionName_140a8ac10(&DAT_145a65858, &DAT_145a65850, &DAT_142d18520, &DAT_142bcaa40);
    FUN_1412c0af0(&DAT_145a65850, &temp38, &temp30);
    FUN_140b05150(&object->readyWeapon, &temp38, &temp30, &temp30);

    InitActionName_140a8ac10(&DAT_145a65848, &DAT_145a65840, &DAT_142cbd274, &DAT_142bcaa30);
    FUN_1412c0af0(&DAT_145a65840, &temp38, &temp30);
    FUN_140b05150(&object->jump, &temp38, &temp30, &temp30);

    FUN_141b427e0(&temp30);
    FUN_141b427e0(&temp38);
}
}   // namespace f4m_140a8ac10

// @f4 0x140a8ad90
namespace f4m_140a8ad90 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a8ad90(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a8ad90

// @f4 0x140a8ae10
namespace f4m_140a8ae10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a8ae10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a8ae10

// @f4 0x140a8aea0
namespace f4m_140a8aea0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a8aea0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a8aea0

// @f4 0x140a8aef0
namespace f4m_140a8aef0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a8aef0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a8aef0

// @f4 0x140a8af70
namespace f4m_140a8af70 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a8af70(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a8af70

// @f4 0x140a8af90
namespace f4m_140a8af90 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a8af90(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a8af90

// @f4 0x140a8afc0
namespace f4m_140a8afc0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140a8afc0(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a8afc0
