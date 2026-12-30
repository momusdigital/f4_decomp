// Functions of shared/tesforms/objects/BGSTerminal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include "shared/FixedString.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/IFormFactory.h"
#include "shared/TESCondition.h"
#include "types/TESConditionItem.h"
#include "Actor.h"
#include "enums/BSContainer.h"
#include "enums/OBJECT_TYPE.h"
#include "enums/PACKAGE_OBJECT_TYPE.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140306cf0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSTerminal_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140306d10  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSTerminal_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSTerminal_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140306d50  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSTerminal_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140306d60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerminal_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSTerminal_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSTerminal_lambda_3917b636_operator_call

// @f4 0x140306db0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerminal_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTerminal_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTerminal_lambda_4b841932_operator_call

// @f4 0x140306e20  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSTerminal_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140306e80  bsmain/Setting.h:728
// Vtable of the allocator callback used by the owner below.  src: RTTI (vtable slot order)
struct AllocatorCallback {
    virtual bool allocate(unsigned int count, unsigned int itemSize) = 0;
    virtual bool reallocate(unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize) = 0;
    virtual void deallocate() = 0;
    virtual void unusedEntry() = 0;
    virtual bool test(void* arg) = 0;
};

// Owner keeps a validity flag and the callback object.  src: reasoned name
struct Owner {
    bool* flag;
    AllocatorCallback* callback;
};

int BGSTerminal_lambda_8070c6ed_operator_call(Owner* self, void* unused, void* arg) {
    if (arg) {
        *self->flag &= self->callback->test(arg);
    }
    return 1;
}

// @f4 0x140306ec0  shared/tesforms/objects/BGSTerminal.cpp:617
namespace ns_BGSTerminal_BodyTextItem_ctor {
struct BodyTextItem {
    void* p0;
    void* p8;
};

void BSFixedStringCS_ctor_2(BodyTextItem* a);
void TESCondition_ctor(void* slot);
void TESCondition_Copy(void* dst, void* src, int flag);

// Initializes the object's slot from the source object's slot and returns the object.
BodyTextItem* BGSTerminal_BodyTextItem_ctor(BodyTextItem* a, BodyTextItem* arSourceItem)
{
    BSFixedStringCS_ctor_2(a);
    TESCondition_ctor(&a->p8);
    TESCondition_Copy(&a->p8, &arSourceItem->p8, 0);
    return a;
}
}   // namespace ns_BGSTerminal_BodyTextItem_ctor

// @f4 0x140306f10  shared/tesforms/objects/BGSTerminal.cpp:630
namespace ns_BGSTerminal_MenuItem_ctor {
extern "C" void BGSLocalizedString_ctor(void* self);
extern "C" void TESCondition_ctor(void* self);

struct MenuItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[8];
    uint16_t unk20;
    uint8_t unk22;
};

extern "C" MenuItem* BGSTerminal_MenuItem_ctor(MenuItem* self)
{
    BGSLocalizedString_ctor(self);
    BGSLocalizedString_ctor(&self->unk08);
    TESCondition_ctor(&self->unk18);
    self->unk22 = 4;
    self->unk20 = 0xFFFF;
    self->unk10 = 0;
    return self;
}
}   // namespace ns_BGSTerminal_MenuItem_ctor

// @f4 0x140307080  shared/tesforms/objects/BGSTerminal.cpp:667
namespace ns_BGSTerminal_MenuItem_dtor {
struct BGSLocalizedString
{
	char data[0x10];
};


struct MenuItem
{
	char pad00[0x8];
	BGSLocalizedString k8;
	TESCondition k18;
};
void BGSTerminal_MenuItem_ClearExistingResult(MenuItem* apThis);
void TESCondition_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);

void BGSTerminal_MenuItem_dtor(MenuItem* apThis)
{
	BGSTerminal_MenuItem_ClearExistingResult(apThis);
	TESCondition_dtor(&apThis->k18);
	BSFixedStringCS_dtor(&apThis->k8);
	BSFixedStringCS_dtor(apThis);
}
}   // namespace ns_BGSTerminal_MenuItem_dtor

// @f4 0x1403070c0  shared/tesforms/objects/BGSTerminal.cpp:675
struct FlagsHolder
{
    uint8_t unk00[0x22];
    uint8_t flags;
};

int BGSTerminal_MenuItem_GetResultType(const FlagsHolder* holder)
{
    uint8_t flags = holder->flags;
    if (flags & 4)
        return 2;
    if (flags & 8)
        return 3;
    if (flags & 0x10)
        return 4;
    if (flags & 0x20)
        return 5;
    return -1;
}

// @f4 0x140307100  shared/tesforms/objects/BGSTerminal.cpp:690
namespace ns_BGSTerminal_MenuItem_ClearExistingResult {
struct MemoryManager;
struct TESTexture
{
    virtual void Destroy(uint32_t flags);
};

struct TextPayload
{
    uintptr_t text;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);
void BSFixedStringCS_dtor(TextPayload* payload);

struct MenuItem
{
    unsigned char messageState[0x10];
    union
    {
        TextPayload* text;
        TESTexture* object;
        void* pointer;
    } data;
    uintptr_t auxiliary;
    uint16_t type;
    uint8_t ownership;

    void BGSTerminal_MenuItem_ClearExistingResult();
};

void MenuItem::BGSTerminal_MenuItem_ClearExistingResult()
{
    const uint8_t flags = ownership;
    if (flags & 8)
    {
        TextPayload* text = data.text;
        if (text)
        {
            BSFixedStringCS_dtor(text);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, text, false);
        }
        data.text = 0;
        return;
    }
    if (flags & 0x10)
    {
        TESTexture* object = data.object;
        if (object)
            object->Destroy(1);
        data.object = 0;
        return;
    }
    data.pointer = 0;
}
}   // namespace ns_BGSTerminal_MenuItem_ClearExistingResult

// @f4 0x1403071b0  shared/tesforms/objects/BGSTerminal.cpp:711
namespace ns_BGSTerminal_MenuItem_SetDisplayResult {
extern void BGSTerminal_MenuItem_ClearExistingResult(void *storage);
// src: reasoned — replaces the stored pointer and selects value kind one.
uint8_t SetStoredPointerKindOne(void *storage, void *apTerminal) {
  BGSTerminal_MenuItem_ClearExistingResult(storage);
  uint8_t *data = static_cast<uint8_t *>(storage);
  uint8_t flags = data[0x22];
  *reinterpret_cast<void **>(data + 0x10) = apTerminal;
  flags = (flags & 0xC3) | 4;
  data[0x22] = flags;
  return flags;
}
}   // namespace ns_BGSTerminal_MenuItem_SetDisplayResult

// @f4 0x1403072c0  shared/tesforms/objects/BGSTerminal.cpp:766
namespace ns_BGSTerminal_MenuItem_SetDisplayResult_BGSNote {
extern void BGSTerminal_MenuItem_ClearExistingResult(void *storage);
// src: reasoned — replaces the stored pointer and selects value kind eight.
uint8_t SetStoredPointerKindEight(void *storage, void *apHolotape) {
  BGSTerminal_MenuItem_ClearExistingResult(storage);
  uint8_t *data = static_cast<uint8_t *>(storage);
  uint8_t flags = data[0x22];
  *reinterpret_cast<void **>(data + 0x10) = apHolotape;
  flags = (flags & 0xC3) | 0x20;
  data[0x22] = flags;
  return flags;
}
}   // namespace ns_BGSTerminal_MenuItem_SetDisplayResult_BGSNote

// @f4 0x140307300  shared/tesforms/objects/BGSTerminal.cpp:778
namespace ns_BGSTerminal_MenuItem_LoadDisplayResultString {
// Creates the object's 8-byte helper (+0x10), initialises it from the argument (BGSLocalizedString_LoadChunk) and updates the
// flag bits at +0x22 (bit 3 set; bit 2 and the 2-bit field at 4 cleared). Real name unknown.

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct BGSTerminal;
BGSTerminal* BGSLocalizedString_ctor(BGSTerminal* helper);   // Helper()

struct BGSTerminal
{
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void BGSLocalizedString_LoadChunk(void* source);

    void* data;
};

struct MenuItem
{
    void BGSTerminal_MenuItem_LoadDisplayResultString(void* source);

    char unk00[0x10];
    BGSTerminal* helper;   // 10
    char unk18[0x22 - 0x18];
    uint8_t flag0 : 1;         // 22
    uint8_t flag1 : 1;
    uint8_t flag2 : 1;
    uint8_t hasHelper : 1;
    uint8_t mode : 2;
};

void MenuItem::BGSTerminal_MenuItem_LoadDisplayResultString(void* arFile)
{
    void* block = BGSTerminal::operator new(sizeof(BGSTerminal));
    helper = block ? BGSLocalizedString_ctor((BGSTerminal*)block) : 0;
    helper->BGSLocalizedString_LoadChunk(arFile);
    flag2 = 0;
    hasHelper = 1;
    mode = 0;
}
}   // namespace ns_BGSTerminal_MenuItem_LoadDisplayResultString

// @f4 0x140307380  shared/tesforms/objects/BGSTerminal.cpp:83
namespace ns_BGSTerminal_ctor {
// addr: 0x140307380
// src: PC_PDB_2019 0x140307380
// src: RTTI class BGSTerminal (BGSTerminal::BGSTerminal, vftables)

void TESFurniture_ctor(void* self);   // TESFurniture::TESFurniture
void BSTArrayHeapAllocator_ctor(void* self);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* self);   // BSTArrayBase::BSTArrayBase
void BGSLocalizedString_ctor(void* self);   // BGSLocalizedString::BGSLocalizedString
void TESFurniture_InitializeData(void* self);   // TESFurniture::InitializeData

extern void* BGSTerminal_vftable_TESBoundAnimObject[];   // BGSTerminal vftable (TESBoundAnimObject)
extern void* BGSTerminal_vftable_TESFullName[];   // BGSTerminal vftable (TESFullName)
extern void* BGSTerminal_vftable_BGSModelMaterialSwap[];   // BGSTerminal vftable (BGSModelMaterialSwap)
extern void* BGSTerminal_vftable_BGSDestructibleObjectForm[];   // BGSTerminal vftable (BGSDestructibleObjectForm)
extern void* BGSTerminal_vftable_BGSOpenCloseForm[];   // BGSTerminal vftable (BGSOpenCloseForm)
extern void* BGSTerminal_vftable_BaseFormComponent[];   // BGSTerminal vftable (BaseFormComponent)
extern void* BGSTerminal_vftable_IKeywordFormBase[];   // BGSTerminal vftable (IKeywordFormBase)
extern void* BGSTerminal_vftable_BGSPropertySheet[];   // BGSTerminal vftable (BGSPropertySheet)
extern void* BGSTerminal_vftable_BGSForcedLocRefType[];   // BGSTerminal vftable (BGSForcedLocRefType)
extern void* BGSTerminal_vftable_BGSNativeTerminalForm[];   // BGSTerminal vftable (BGSNativeTerminalForm)

struct LocalTESFurniture
{
    void** vftable;              // 000
    uint8_t pad008[0x12];
    uint8_t formType;            // 01A
    uint8_t pad01B[0x68 - 0x1B];
    void** fullNameVftable;      // 068
    uint8_t pad070[0x08];
    void** materialSwapVftable;  // 078
    uint8_t pad080[0x38];
    void** destructibleVftable;  // 0B8
    uint8_t pad0C0[0x08];
    void** openCloseVftable;     // 0C8
    void** keywordFormVftable;   // 0D0
    void** keywordBaseVftable;   // 0D8
    uint8_t pad0E0[0x10];
    void** propertySheetVftable; // 0F0
    uint8_t pad0F8[0x08];
    void** forcedLocVftable;     // 100
    uint8_t pad108[0x08];
    void** nativeTermVftable;    // 110
    uint8_t pad118[0x1A0 - 0x118];
};

struct TerminalArray
{
    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct BGSLocalizedString
{
    void Construct() { BGSLocalizedString_ctor(this); }

    void* StringData;
};

struct BGSTerminal : LocalTESFurniture
{
    BGSTerminal* BGSTerminal_ctor();

    TerminalArray bodyText;          // 1A0
    TerminalArray menuItems;         // 1B8
    BGSLocalizedString headerText;   // 1D0
    BGSLocalizedString welcomeText;  // 1D8
};

BGSTerminal* BGSTerminal::BGSTerminal_ctor()
{
    TESFurniture_ctor(this);
    vftable = BGSTerminal_vftable_TESBoundAnimObject;
    fullNameVftable = BGSTerminal_vftable_TESFullName;
    materialSwapVftable = BGSTerminal_vftable_BGSModelMaterialSwap;
    destructibleVftable = BGSTerminal_vftable_BGSDestructibleObjectForm;
    openCloseVftable = BGSTerminal_vftable_BGSOpenCloseForm;
    keywordFormVftable = BGSTerminal_vftable_BaseFormComponent;
    keywordBaseVftable = BGSTerminal_vftable_IKeywordFormBase;
    propertySheetVftable = BGSTerminal_vftable_BGSPropertySheet;
    forcedLocVftable = BGSTerminal_vftable_BGSForcedLocRefType;
    nativeTermVftable = BGSTerminal_vftable_BGSNativeTerminalForm;
    bodyText.Construct();
    menuItems.Construct();
    headerText.Construct();
    welcomeText.Construct();
    formType = 0x37;
    TESFurniture_InitializeData(this);
    return this;
}
}   // namespace ns_BGSTerminal_ctor

// @f4 0x140307560  shared/tesforms/objects/BGSTerminal.cpp:96
namespace ns_BGSTerminal_InitializeData {
void TESFurniture_InitializeData();

void BGSTerminal_InitializeData(void)
{
    TESFurniture_InitializeData();
    return;
}
}   // namespace ns_BGSTerminal_InitializeData

// @f4 0x140307570  shared/tesforms/objects/BGSTerminal.cpp:107
namespace ns_BGSTerminal_ClearData {
// src: PC_PDB_2019 (BSFixedStringCS: a case-sensitive pooled string)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();

    void* pData;
};

// src: PC_PDB_2019 (TESCondition: the head of the condition item list)
class TESCondition
{
public:
    ~TESCondition() throw();

    TESConditionItem* pHead;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (TESFurniture: its data cleared before the terminal's)
class TESFurniture
{
public:
    virtual ~TESFurniture();

    void ClearData() throw();

    char cFurnitureData[0x1a0 - 0x08];
};

// src: PC_PDB_2019 (BGSTerminal: the body texts at 0x1a0, the menu items at 0x1b8)
class BGSTerminal : public TESFurniture
{
public:
    // src: PC_PDB_2019 (BGSTerminal::BodyText, 16 bytes)
    struct BodyText
    {
        BSFixedStringCS kText;      // 0x00
        TESCondition kConditions;   // 0x08
    };

    // src: PC_PDB_2019 (BGSTerminal::MenuItem, 40 bytes)
    struct MenuItem
    {
        ~MenuItem() { ClearExistingResult(); }

        void ClearExistingResult() throw();

        BSFixedStringCS kText;          // 0x00
        BSFixedStringCS kResponseText;  // 0x08
        char cItemData[0x18 - 0x10];
        TESCondition kConditions;       // 0x18
        void* pResult;                  // 0x20
    };

    virtual void ClearData();

    BSTArray<BodyText> kBodyTexts;      // 0x1a0
    BSTArray<MenuItem> kMenuItems;      // 0x1b8
};

// Clears the furniture data, then destroys the body texts and the menu items and frees both arrays.
// src: PC_PDB_2019 0x140307570
void BGSTerminal::ClearData()
{
    TESFurniture::ClearData();
    BSTArray<BodyText>& rTexts = kBodyTexts;
    if (rTexts.data)
    {
        BodyText* pText = static_cast<BodyText*>(rTexts.data);
        const uint32_t uiSize = rTexts.size;
        if (uiSize)
        {
            for (uint64_t uiCount = uiSize; uiCount; --uiCount, ++pText)
                pText->~BodyText();
        }
        rTexts.Deallocate();
        rTexts.size = 0;
    }
    BSTArray<MenuItem>& rItems = kMenuItems;
    if (rItems.data)
    {
        MenuItem* pItem = static_cast<MenuItem*>(rItems.data);
        const uint32_t uiSize = rItems.size;
        if (uiSize)
        {
            for (uint64_t uiCount = uiSize; uiCount; --uiCount, ++pItem)
                pItem->~MenuItem();
        }
        rItems.Deallocate();
        rItems.size = 0;
    }
}
}   // namespace ns_BGSTerminal_ClearData

// @f4 0x140307e40  shared/tesforms/objects/BGSTerminal.cpp:118
namespace ns_BGSTerminal_InitItemImpl {
struct BGSTerminal;

struct Entry
{
    void* first;        // 0x00
    char condition[8];  // 0x08
};

struct Functor
{
    BGSTerminal* self;
    void* a;
    int* b;
};

void TESFurniture_InitItemImpl(BGSTerminal* self) throw();
void TESCondition_InitItem(void* condition, BGSTerminal* owner) throw();
void BSTArray_ForEach_lambda_9ea1470d(void* table, Functor* functor) throw();
void SetDwordBitAt17CMask40000000(uint32_t* object, bool value) throw();
void SetDwordBitAt10Mask8(uint32_t* object, bool value) throw();

struct BGSTerminal
{
    virtual void Slot0();
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t iFormFlags;                 // 0x10
    char pad14[0x1a0 - 0x14];
    Entry* BodyTextItemA_pBuffer;       // 0x1a0
    uint32_t BodyTextItemA_iAllocSize;              // 0x1a8
    uint32_t pad1ac;
    uint32_t BodyTextItemA_iSize;                 // 0x1b0
    char pad1b4[4];
    char table[8];                  // 0x1b8

    bool IsDeleted() const { return (iFormFlags >> 3) & 1; }
    Entry* begin() { return BodyTextItemA_iSize == 0 ? 0 : BodyTextItemA_pBuffer; }
    Entry* end() { return BodyTextItemA_iSize == 0 ? 0 : BodyTextItemA_pBuffer + BodyTextItemA_iSize; }
    void BGSTerminal_InitItemImpl();
};

void BGSTerminal::BGSTerminal_InitItemImpl()
{
    if (IsDeleted())
        return;
    TESFurniture_InitItemImpl(this);
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
        TESCondition_InitItem(it->condition, this);
    char itempint[8];
    int iindex = 0;
    Functor functor = { this, itempint, &iindex };
    BSTArray_ForEach_lambda_9ea1470d(table, &functor);
    SetDwordBitAt17CMask40000000((uint32_t*)this, true);
    SetDwordBitAt10Mask8((uint32_t*)this, true);
}
}   // namespace ns_BGSTerminal_InitItemImpl

// @f4 0x140308050  shared/tesforms/objects/BGSTerminal.cpp:574
namespace ns_BGSTerminal_Show {
class BGSTerminal;
class TESObjectREFR;
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void* InterfaceStrings_QTerminalMenu();
extern "C" void SendUIRefHandleMessage(void* self, int flag, void* ptr);
extern "C" void SendUITESFormMessage(void* self, int flag, void* ptr);

extern "C" void BGSTerminal_Show(BGSTerminal* self, TESObjectREFR* arg)
{
    if (arg != nullptr) {
        void* out;
        void* result = TESObjectREFR_GetHandle(arg, &out);
        void* mgr = InterfaceStrings_QTerminalMenu();
        SendUIRefHandleMessage(mgr, UIMT_SHOW, result);
        return;
    }
    void* mgr = InterfaceStrings_QTerminalMenu();
    SendUITESFormMessage(mgr, UIMT_SHOW, self);
}
}   // namespace ns_BGSTerminal_Show

// @f4 0x1403080b0  shared/tesforms/objects/BGSTerminal.cpp:412
namespace ns_BGSTerminal_GetHackDifficultyLockLevel {
// src: PDB 1.10.155
enum LOCK_LEVEL
{
    kLockLevel_Unlocked = -1,
    kLockLevel_Easy = 0,
    kLockLevel_Average = 1,
    kLockLevel_Hard = 2,
    kLockLevel_VeryHard = 3,
    kLockLevel_RequiresKey = 4,
    kLockLevel_Inaccessible = 5,
    kLockLevel_Terminal = 6,
    kLockLevel_Barred = 7,
    kLockLevel_Chained = 8
};

class TESObjectREFR;
class TESKey;

// src: PDB 1.10.155
struct REFR_LOCK
{
    unsigned char cBaseLevel;
    TESKey* pKey;
    char cFlags;

    // src: reasoned from the level adjustment
    bool IsLeveled() const
    {
        const unsigned int leveledFlagShift = 2;
        // Q14: Narrow the shifted flags before testing the leveled bit.
        const unsigned char difficultyFlags = static_cast<unsigned char>(
            static_cast<unsigned int>(cFlags) >> leveledFlagShift);
        return (difficultyFlags & 1) != 0;
    }

    unsigned int uiNumTries;

    LOCK_LEVEL GetLockLevel(TESObjectREFR* apRef) const; // src: PC_PDB_2019 0x1400b7d40
};

class TESObjectREFR
{
public:
    REFR_LOCK* GetLock() const; // src: PC_PDB_2019 0x14047fee0
    unsigned short GetCalcLevel(bool abAdjustLevel) const; // src: PC_PDB_2019 0x14047f570
};


extern SettingT<GameSettingCollection> fHackLevelMult; // src: PC_PDB_2019 0x1436e29f8
extern Actor* pPlayer_2; // src: PDB 1.10.155 pPlayer

// src: PC_PDB_2019 0x1403080b0
class BGSTerminal
{
public:
    LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x1403080b0
LOCK_LEVEL BGSTerminal::GetHackDifficultyLockLevel(TESObjectREFR* apRef)
{
    REFR_LOCK* lock = apRef->GetLock();
    int difficulty = kLockLevel_Unlocked;
    if (lock != nullptr)
    {
        difficulty = lock->GetLockLevel(apRef);
        if (lock->IsLeveled())
        {
            const unsigned short level = apRef ? apRef->GetCalcLevel(false) : pPlayer_2->GetLevel();
            const int maxDifficulty = kLockLevel_VeryHard;
            const int adjustment = static_cast<int>(static_cast<unsigned int>(
                fHackLevelMult.uValue.f * level));
            difficulty += adjustment;
            if (difficulty > maxDifficulty)
                difficulty = maxDifficulty;
        }
    }
    return static_cast<LOCK_LEVEL>(difficulty);
}
}   // namespace ns_BGSTerminal_GetHackDifficultyLockLevel

// @f4 0x140308150  shared/tesforms/objects/BGSTerminal.cpp:455
namespace ns_BGSTerminal_Activate {
class TESBoundObject;
// src: BGSTerminal virtual slot 64 (Activate).

extern "C" const char str_empty[];

class FixedStringBuffer260
{
public:
    char buffer[0x108];
    const char* text;
    uint32_t length;

    FixedStringBuffer260() : text(0), length(0) {}
    const char* c_str() const { return text ? text : str_empty; }
};

int FormatFixedString260(FixedStringBuffer260* out, const char* format, ...);

class ObjectRefHandle
{
public:
    uint32_t handle;
    ObjectRefHandle() {}
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;

    void DecRef()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    uint8_t pad00[0x20];
    BSHandleRefObject handleRef;
};

class ProcessLists_AIProcess_GetOccupiedFurniture
{
public:
    ObjectRefHandle GetHandle_AIProcess_GetOccupiedFurniture();
};

class TESFullName
{
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v28();
    virtual void v30();
    virtual void GetFullNameLength();
    virtual const char* GetName();
};

class TESKey
{
public:
    uint8_t pad00[0x68];
    TESFullName name;
};

class REFR_LOCK
{
public:
    uint8_t pad00[8];
    TESKey* pKey;
    uint8_t cFlags;
};

class ExtraLock
{
public:
    uint8_t pad00[0x18];
    REFR_LOCK* pLock;
};

class Actor_BGSTerminal_Activate
{
public:
    void* vtbl;
    uint8_t pad08[0x12c];
    uint32_t flags134;
    uint8_t pad138[0x300 - 0x138];
    void* process;

    void Notify() { typedef void (*Fn)(Actor_BGSTerminal_Activate*); ((Fn*)vtbl)[0x7c8 / 8](this); }
};

class PlayerData_BGSTerminal_Activate
{
public:
    uint8_t pad00[0x300];
    ProcessLists_AIProcess_GetOccupiedFurniture* lists;
    uint8_t pad308[0xbc0 - 0x308];
    uint32_t state;

    bool IsKnown_PlayerCharacter_IsLockedOutOfTerminal(void* p);
};

class BGSTerminal;

extern Actor_BGSTerminal_Activate* TESObjectREFR_pPlayerRefr;
extern PlayerData_BGSTerminal_Activate* pPlayer_2;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern const char* sObjectInUse_uValue_str;
extern const char* sTerminalLockout_uValue_str;
extern const char* sHackingKeyOnly_uValue_str;
extern const char* sTerminalPasswordRequired_uValue_str;
extern const char* sHackingGateFail_uValue_str;

REFR_LOCK* TESObjectREFR_GetLock(TESObjectREFR* ref);
ExtraLock* TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(TESObjectREFR* ref);
void SitWaitMenu_OnExitFurniture();
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& handle, TESObjectREFR*& out);
void PlayerCamera_StartFurnitureMode(void* manager, TESObjectREFR* ref);
bool BGSTerminal_IsTerminalRefInUse(TESObjectREFR* ref);
void SendHUDMessage_ShowHUDMessage(const char* text, const char* sound, bool a, bool b);
void AIProcess_ProcessGreet_DIALOGUE_TYPE(void* process, Actor_BGSTerminal_Activate* actor, int a, int b, TESObjectREFR* target, void* c, bool d, bool e, bool f, bool g);
bool TESObjectREFR_IsAnOwner(TESObjectREFR* ref, Actor_BGSTerminal_Activate* actor, bool a, void* b);
int BGSTerminal_GetHackDifficultyLockLevel(BGSTerminal* terminal, TESObjectREFR* ref);
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, uint32_t* out);
bool Actor_HasObjects(Actor_BGSTerminal_Activate* actor, TESKey* form, void* a, int b, int c, uint32_t* out);
void REFR_LOCK_SetLocked(void* menu, void* a);
void TESObjectREFR_AddLockChange(TESObjectREFR* ref);
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(FixedStringBuffer260* out, const char* text, void* a);
bool GamePlayFormulas_CanHackGateCheck(int state);
bool TESObjectREFR_GetHasOwner(TESObjectREFR* ref);
int ProcessLists_RequestHighestDetectionLevelAgainstActor(void* a, PlayerData_BGSTerminal_Activate* b, uint32_t* out);
void* TESObjectREFR_GetOwner(TESObjectREFR* ref);
void Actor_TrespassAlarm(Actor_BGSTerminal_Activate* actor, TESObjectREFR* target, void* a, int b);
void TESFurniture_Activate(BGSTerminal* terminal, TESObjectREFR* target, Actor_BGSTerminal_Activate* actor, void* object, int count);

class BGSTerminal
{
public:
    bool Activate(TESObjectREFR* target, Actor_BGSTerminal_Activate* activator, TESBoundObject* object, int count);
};

bool BGSTerminal::Activate(TESObjectREFR* apItemActivated, Actor_BGSTerminal_Activate* apActionRef, TESBoundObject* apObjectToGet, int aiCount)
{
    if (!apActionRef)
        return false;

    bool result = true;
    REFR_LOCK* entry = TESObjectREFR_GetLock(apItemActivated);
    ExtraLock* holder = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(apItemActivated);
    uint32_t eUseItem = POTYPE_NONE;
    bool isPlayer = apActionRef == TESObjectREFR_pPlayerRefr;

    if (apActionRef->flags134 & 0xc0000)
    {
        if (isPlayer)
        {
            pPlayer_2->state = 0;
            SitWaitMenu_OnExitFurniture();
            ProcessLists_AIProcess_GetOccupiedFurniture* lists = pPlayer_2->lists;
            ObjectRefHandle handle(lists ? ObjectRefHandle(lists->GetHandle_AIProcess_GetOccupiedFurniture()) : ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull));
            TESObjectREFR* spoccupiedFurniture = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spoccupiedFurniture);
            TESObjectREFR* ref = spoccupiedFurniture;
            if (ref)
            {
                PlayerCamera_StartFurnitureMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, ref);
                ref->handleRef.DecRef();
            }
        }
        apActionRef->Notify();
    }
    else if (BGSTerminal_IsTerminalRefInUse(apItemActivated))
    {
        if (isPlayer)
            SendHUDMessage_ShowHUDMessage(sObjectInUse_uValue_str, 0, true, true);
        result = false;
    }
    else
    {
        if (isPlayer)
            AIProcess_ProcessGreet_DIALOGUE_TYPE(apActionRef->process, apActionRef, 7, 0x78, apItemActivated, 0, false, false, false, false);

        if (entry && (entry->cFlags & 1) && (isPlayer || !TESObjectREFR_IsAnOwner(apItemActivated, apActionRef, true, 0)))
        {
            int state = BGSTerminal_GetHackDifficultyLockLevel(this, apItemActivated);
            bool known;
            uint32_t tmp;
            PlayerData_BGSTerminal_Activate* data;
            if (isPlayer && (data = pPlayer_2)->IsKnown_PlayerCharacter_IsLockedOutOfTerminal(TESObjectREFR_GetHandle(apItemActivated, &tmp)))
                known = true;
            else
                known = false;
            bool blocked = (unsigned)(state - 4) <= 1 || known;

            if (state != 5 && entry->pKey && Actor_HasObjects(apActionRef, entry->pKey, 0, 1, 0, &eUseItem))
            {
                if (holder)
                {
                    REFR_LOCK_SetLocked(holder->pLock, 0);
                    TESObjectREFR_AddLockChange(apItemActivated);
                }
            }
            else if (blocked)
            {
                if (isPlayer)
                {
                    if (state != 5)
                    {
                        FixedStringBuffer260 message;
                        if (known)
                            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&message, sTerminalLockout_uValue_str, 0);
                        else if (entry->pKey)
                        {
                            const char* format = sHackingKeyOnly_uValue_str;
                            FormatFixedString260(&message, format, entry->pKey->name.GetName());
                        }
                        else if (state == 4)
                            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&message, sTerminalPasswordRequired_uValue_str, 0);
                        SendHUDMessage_ShowHUDMessage(message.c_str(), 0, true, true);
                    }
                    result = false;
                }
            }
            else if (isPlayer && !GamePlayFormulas_CanHackGateCheck(state))
            {
                SendHUDMessage_ShowHUDMessage(sHackingGateFail_uValue_str, 0, true, true);
                result = false;
            }
        }

        uint32_t uiLOSCount = 1;
        if (isPlayer && apItemActivated && TESObjectREFR_GetHasOwner(apItemActivated) && !TESObjectREFR_IsAnOwner(apItemActivated, apActionRef, true, 0) &&
            ProcessLists_RequestHighestDetectionLevelAgainstActor(BSTSingletonSDMBase_pinstanceS_ProcessLists, pPlayer_2, &uiLOSCount) > 0)
        {
            Actor_TrespassAlarm(apActionRef, apItemActivated, TESObjectREFR_GetOwner(apItemActivated), -1);
        }

        if (result)
            TESFurniture_Activate(this, apItemActivated, apActionRef, apObjectToGet, aiCount);
    }
    return result;
}
}   // namespace ns_BGSTerminal_Activate

// @f4 0x140308580  shared/tesforms/objects/BGSTerminal.cpp:433
namespace ns_BGSTerminal_IsTerminalRefInUse {
struct Object;
struct Object2;

Object* TESObjectREFR_GetLinkedRef(Object* reference, Object2* keyword);
bool TESObjectREFR_IsFurniture(Object* reference);
bool TESObjectREFR_HasFreeMarker(Object* reference, bool flag);

bool BGSTerminal_IsTerminalRefInUse(Object* apRef)
{
    bool result = false;
    if (apRef != 0)
    {
        Object* linked = TESObjectREFR_GetLinkedRef(apRef, 0);
        if (linked != 0 && TESObjectREFR_IsFurniture(linked))
        {
            bool keep = TESObjectREFR_HasFreeMarker(linked, true);
            if (!keep)
                result = true;
        }
    }
    return result;
}
}   // namespace ns_BGSTerminal_IsTerminalRefInUse

// @f4 0x140308600  shared/tesforms/objects/BGSTerminal.cpp:588
extern "C" void TESObjectACTI_SaveGame(void* self, void* buffer);
// src: PC_PDB_2019 0x140308600
void BGSTerminal_SaveGame(void* self, void* buffer) { TESObjectACTI_SaveGame(self, buffer); }

// @f4 0x140308610  shared/tesforms/objects/BGSTerminal.cpp:595
void TESObjectACTI_LoadGame();

void BGSTerminal_LoadGame(void)
{
    TESObjectACTI_LoadGame();
    return;
}

// @f4 0x140308620  shared/tesforms/objects/BGSTerminal.cpp:602
void TESForm_Revert();

void BGSTerminal_Revert(void)
{
    TESForm_Revert();
    return;
}

// @f4 0x140308630  game/ai/AIProcess.h:1380
void* BGSTerminal_lambda_73e30e54_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140308640  game/ai/AIProcess.h:1380
namespace ns_BGSTerminal_lambda_73e30e54_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSTerminal_lambda_73e30e54_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTerminal_lambda_73e30e54_operator_call

// @f4 0x140308670  game/ai/AIProcess.h:1395
namespace ns_BGSTerminal_lambda_a0639c8d_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSTerminal_lambda_a0639c8d_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTerminal_lambda_a0639c8d_operator_call

// @f4 0x140308690  shared/tesforms/objects/BGSTerminal.cpp:63
namespace ns_GetComponentsTERM {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

int TESForm_GetFormComponentFromForm(Object*, int, int);

int GetComponentsTERM(Object* apForm, int auiType)
{
    if ((apForm != 0 && apForm->m1a == 0x37) && auiType != 0x43534443)
    {
        return TESForm_GetFormComponentFromForm(apForm, 0x2a, auiType);
    }
    return 0;
}
}   // namespace ns_GetComponentsTERM

// @f4 0x1403086d0  shared/tesforms/objects/BGSTerminal.cpp:126
namespace ns_BGSTerminal_lambda_e5e91d2c_operator_call {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x08.  src: reasoned name
struct Holder {
    char unknown000[8];
    Member member;
};

void TESCondition_InitItem(Member* member, Item* item);

// Hands the captured item to the holder's member; always continues.
int BGSTerminal_lambda_e5e91d2c_operator_call(Item* const* item, Holder* arItem)
{
    TESCondition_InitItem(&arItem->member, *item);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTerminal_lambda_e5e91d2c_operator_call

// @f4 0x140308720  shared/tesforms/objects/BGSTerminal.cpp:136
namespace ns_BGSTerminal_lambda_9ea1470d_operator_call {
uint64_t TESForm_InitItemTT_BGSTerminal_TESForm_DefaultFormIDResolver_BGSTerminal(uint64_t, uint64_t, uint64_t);
void TESForm_InitItemTT_BGSNote_TESForm_DefaultFormIDResolver_BGSNote(uint64_t, uint64_t, uint64_t);
void TESCondition_InitItem(uint64_t, uint64_t);

uint64_t BGSTerminal_lambda_9ea1470d_operator_call(uint64_t *self,int64_t arItem)

{
  char bGSTerminal;

  if ((*(uint8_t *)(arItem + 0x22) & 4) != 0) {
    bGSTerminal = (char)(TESForm_InitItemTT_BGSTerminal_TESForm_DefaultFormIDResolver_BGSTerminal((uint64_t)(arItem + 0x10),(uint64_t)(self[1]),(uint64_t)(*self)));
    if (bGSTerminal == '\0') goto finish;
  }
  if ((*(uint8_t *)(arItem + 0x22) & 0x20) != 0) {
    TESForm_InitItemTT_BGSNote_TESForm_DefaultFormIDResolver_BGSNote((uint64_t)(arItem + 0x10),(uint64_t)(self[1]),(uint64_t)(*self));
  }
finish:
  TESCondition_InitItem((uint64_t)(arItem + 0x18),(uint64_t)(*self));
  *(int *)self[2] = *(int *)self[2] + 1;
  return BSContainer::Continue;
}
}   // namespace ns_BGSTerminal_lambda_9ea1470d_operator_call

// @f4 0x1403087a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerminal_lambda_48f3c31a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSTerminal_lambda_48f3c31a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSTerminal_lambda_48f3c31a_operator_call

// @f4 0x140308820  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerminal_lambda_22ab5b39_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSTerminal_lambda_22ab5b39_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSTerminal_lambda_22ab5b39_operator_call

// @f4 0x1403088d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerminal_lambda_b93449dd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTerminal_lambda_b93449dd_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTerminal_lambda_b93449dd_operator_call

// @f4 0x140308920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerminal_lambda_b93449dd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTerminal_lambda_b93449dd_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTerminal_lambda_b93449dd_helper_func_cdecl

// @f4 0x1403089a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerminal_lambda_b1b2bf98_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSTerminal_lambda_b1b2bf98_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTerminal_lambda_b1b2bf98_operator_call

// @f4 0x1403089c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerminal_lambda_b1b2bf98_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTerminal_lambda_b1b2bf98_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTerminal_lambda_b1b2bf98_helper_func_cdecl

// @f4 0x140308a10  game/ai/AIProcess.h:1441
namespace ns_BGSTerminal_lambda_328fe0ad_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSTerminal_lambda_328fe0ad_operator_call

// @f4 0x140308a50  game/ai/AIProcess.h:1453
namespace ns_BGSTerminal_lambda_e7104359_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSTerminal_lambda_e7104359_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTerminal_lambda_e7104359_operator_call

// @f4 0x140308a90  game/ai/AIProcess.h:1441
namespace ns_BGSTerminal_lambda_9849c5b5_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSTerminal_lambda_9849c5b5_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTerminal_lambda_9849c5b5_operator_call

// @f4 0x140308ac0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_9ea1470d {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int aFormID);

    // Turns a form ID read from a file into a form pointer.  src: PC_PDB_2019 0x1400a6430 (template argument)
    template <class T>
    struct DefaultFormIDResolver
    {
        static T* Resolve(unsigned int aFormID)  // src: reasoned name
        {
            return dynamic_cast<T*>(GetFormByNumericID(aFormID));
        }
    };

    // Replaces the form ID stored in arpForm with the form it names; false when that form does not exist.
    // src: PC_PDB_2019 0x1400a6430 (TESObjectREFR instance)
    template <class T, class Resolver>
    static bool InitItemTT(T*& arpForm, unsigned int& aFormID, TESForm* apOwner)
    {
        aFormID = *reinterpret_cast<unsigned int*>(&arpForm);
        if (!aFormID || !apOwner) {
            return true;
        }
        AddCompileIndex(aFormID, apOwner->GetFile(-1));
        arpForm = Resolver::Resolve(aFormID);
        return arpForm != 0;
    }

    // src: PC_PDB_2019 0x1400a6390 (TESObjectREFR instance)
    template <class T>
    static bool InitItemT(T*& arpForm, unsigned int& aFormID, TESForm* apOwner)
    {
        return InitItemTT<T, DefaultFormIDResolver<T> >(arpForm, aFormID, apOwner);
    }
};

class BGSNote : public TESForm
{
public:
    virtual ~BGSNote();
};

class TESConditionItem;
class TESCondition
{
public:
    void InitItem(TESForm* apForm);

    TESConditionItem* head;
};

class BGSTerminal : public TESForm
{
public:
    virtual ~BGSTerminal();

    // One entry of a terminal menu (0x28 bytes).  src: PC_PDB_2019 0x140306f60 (copy constructor)
    class MenuItem
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        union {
            unsigned int formID;           // src: reasoned name
            BGSTerminal* submenu;          // src: reasoned name
            BGSNote* note;                 // src: reasoned name
        };
        TESCondition conditions;           // src: reasoned name
        uint16_t unk20;
        uint8_t flags;                     // src: reasoned name
        uint8_t unk23;
    };
};

// The values every menu item is resolved against.  src: reasoned name
struct MenuItemInitContext
{
    TESForm* owner;
    unsigned int* formID;
    unsigned int* count;
};

// The menu items of a terminal.  src: PC_PDB_2019 0x140309500 (AddUninitialized)
struct BGSTerminal_MenuItemArray
{
    // src: reasoned name
    BGSTerminal::MenuItem* begin() { return base.size == 0 ? 0 : static_cast<BGSTerminal::MenuItem*>(allocator.data); }
    // src: reasoned name
    BGSTerminal::MenuItem* end() { return base.size == 0 ? 0 : static_cast<BGSTerminal::MenuItem*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Resolves the submenu or note form ID of every menu item, then the item's conditions, counting the items.
uint32_t BSTArray_ForEach_lambda_9ea1470d(BGSTerminal_MenuItemArray& aItems, MenuItemInitContext& functor)
{
    BGSTerminal::MenuItem* item = aItems.begin();
    BGSTerminal::MenuItem* last = aItems.end();
    for (; item != last; ++item) {
        if (!(item->flags & 4) || TESForm::InitItemT(item->submenu, *functor.formID, functor.owner)) {
            if (item->flags & 0x20) {
                TESForm::InitItemT(item->note, *functor.formID, functor.owner);
            }
        }
        item->conditions.InitItem(functor.owner);
        ++*functor.count;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_9ea1470d

// @f4 0x140308c10  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_e5e91d2c {
struct Element
{
    uint8_t unknown000[0x8];
    uint8_t unknown008[0x8];
};

struct ElementArray
{
    Element* begin;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void TESCondition_InitItem(void* field, void* value);

uint32_t BSTArray_ForEach_lambda_e5e91d2c(ElementArray* array, void* const* functor)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        TESCondition_InitItem(element->unknown008, *functor);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_e5e91d2c

// @f4 0x140308cd0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSNote_DEFINED")
namespace ns_TESForm_InitItemTT_BGSNote_TESForm_DefaultFormIDResolver_BGSNote {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSNote_DEFINED
#define F4_FORM_REFERENCE_BGSNote_DEFINED
class BGSNote : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSNote_TESForm_DefaultFormIDResolver_BGSNote(FormReference<BGSNote>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSNote*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSNote_TESForm_DefaultFormIDResolver_BGSNote
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSNote_DEFINED")

// @f4 0x140308d50  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_ctor

// @f4 0x140308d70  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_ctor

// @f4 0x140308dd0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSTerminal_55_ctor {
class BGSTerminal;


// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSTerminal, 55>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(55, this);
}
}   // namespace ns_ConcreteFormFactory_BGSTerminal_55_ctor

// @f4 0x140308e40  shared/tesforms/objects/BGSTerminal.h:74
namespace ns_BGSTerminal_BodyTextItem_ctor_2 {
// BGSTerminal_BodyTextItem_ctor_2: runs BGSLocalizedString_ctor on itself and TESCondition_ctor on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct TESCondition {
    uint64_t pHead;  // 00

    void TESCondition_ctor();
};

struct BodyTextItem {
    uint64_t unk00;  // 00
    TESCondition part;  // 08

    void BGSLocalizedString_ctor();
    BodyTextItem* BGSTerminal_BodyTextItem_ctor_2();
};

BodyTextItem* BodyTextItem::BGSTerminal_BodyTextItem_ctor_2()
{
    BGSLocalizedString_ctor();
    part.TESCondition_ctor();
    return this;
}
}   // namespace ns_BGSTerminal_BodyTextItem_ctor_2

// @f4 0x140308e60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_dtor {
void TESCondition_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_dtor(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        TESCondition_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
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
}   // namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_dtor

// @f4 0x140308ed0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

void BGSTerminal_MenuItem_ClearExistingResult(void* element) throw();
void TESCondition_dtor(void* member) throw();
void BSFixedStringCS_dtor(void* member) throw();

struct Element
{
    ~Element() throw()
    {
        BGSTerminal_MenuItem_ClearExistingResult(this);
        TESCondition_dtor(&member18);
        BSFixedStringCS_dtor(&member08);
        BSFixedStringCS_dtor(&member00);
    }

    void* member00;         // 0x00
    void* member08;         // 0x08
    char pad10[8];
    char member18[0x10];    // 0x18
};

class Outer_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_dtor : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~Outer_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_dtor() throw();
};

Outer_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_dtor::~Outer_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_dtor() throw()
{
    Element* items = (Element*)data;
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t n = count;
            do
            {
                items->~Element();
                ++items;
                --n;
            } while (n != 0);
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_dtor

// @f4 0x140308f90  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSTerminal_55_dtor {
class BGSTerminal;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory()
{
    UnregisterFormFactory(55);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSTerminal_55_dtor

// @f4 0x140308ff0
namespace ns_BGSTerminal_BodyTextItem_dtor {
// BSFixedString destructor.
void BSFixedStringCS_dtor(FixedString* string);
// Destructor of the member at +8.
void TESCondition_dtor(void* member);

// A named entry: the name, then its data.
struct BodyTextItem {
    FixedString name;  // 00
    char data[8];               // 08

    void BGSTerminal_BodyTextItem_dtor();
};

// Destructor: destroy the data, then the name.
void BodyTextItem::BGSTerminal_BodyTextItem_dtor()
{
    TESCondition_dtor(data);
    BSFixedStringCS_dtor(&name);
}
}   // namespace ns_BGSTerminal_BodyTextItem_dtor

// @f4 0x140309070  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSNote_operator_call {
// src: RTTI
class BGSNote : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSNote.
BGSNote* TESForm_DefaultFormIDResolver_BGSNote_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSNote*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSNote_operator_call

// @f4 0x140309110
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSTerminal_55_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTerminal;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSTerminal, 55>* ConcreteFormFactory_BGSTerminal_55_scalar_deleting_dtor(ConcreteFormFactory<BGSTerminal, 55>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSTerminal_55_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140309180
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSTerminal_55_116_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTerminal;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSTerminal, 55>* ConcreteObjectFormFactory_BGSTerminal_55_116_3_scalar_deleting_dtor(ConcreteFormFactory<BGSTerminal, 55>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTerminal, 55>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSTerminal_55_116_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403091f0
namespace ns_BGSLocalizedString_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFixedStringCS_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSLocalizedString_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFixedStringCS_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSLocalizedString_scalar_deleting_dtor

// @f4 0x140309250
namespace ns_BGSTerminal_scalar_deleting_dtor {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

struct BGSTerminal
{
    void BGSTerminal_dtor();
    BGSTerminal* BGSTerminal_scalar_deleting_dtor(uint32_t flags);
};

// Scalar deleting destructor: runs the destructor and frees the block when bit 0 of the flags is set.
BGSTerminal* BGSTerminal::BGSTerminal_scalar_deleting_dtor(uint32_t flags)
{
    BGSTerminal_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSTerminal_scalar_deleting_dtor

// @f4 0x1403092b0
namespace ns_BGSTerminal_BodyTextItem_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void TESCondition_dtor(void*, int);
void BSFixedStringCS_dtor(void*);

void* BGSTerminal_BodyTextItem_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TESCondition_dtor((char*)apArg1 + 8, apArg2);
    BSFixedStringCS_dtor(apArg1);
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
}   // namespace ns_BGSTerminal_BodyTextItem_scalar_deleting_dtor

// @f4 0x140309320
namespace ns_BGSTerminal_MenuItem_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct BGSLocalizedString
{
	char data[0x10];
};


struct MenuItem
{
	char pad00[0x8];
	BGSLocalizedString ResponseText;
	TESCondition Conditions;
};
void BGSTerminal_MenuItem_ClearExistingResult(MenuItem* apThis);
void TESCondition_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);

MenuItem* BGSTerminal_MenuItem_scalar_deleting_dtor(MenuItem* apThis, unsigned int auiFlags)
{
	BGSTerminal_MenuItem_ClearExistingResult(apThis);
	TESCondition_dtor(&apThis->Conditions);
	BSFixedStringCS_dtor(&apThis->ResponseText);
	BSFixedStringCS_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BGSTerminal_MenuItem_scalar_deleting_dtor

// @f4 0x140309390  bscore/BSTArray.inl:616
namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_Add {
struct Elem {
    uint8_t m_o0[8];
    uint8_t m_o8[8];
};

struct LocalS1 {
    Elem* m_o0;
    uint32_t m_o8;
    uint8_t m_oc[4];
    uint8_t m_o10;
};

struct BSTArrayAllocatorFunctor {
    void* m_o0;
    void* m_o8;
};

extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void BGSLocalizedString_ctor(void*);
extern void TESCondition_ctor(void*);

uint32_t BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_Add(LocalS1* self) {
    BSTArrayAllocatorFunctor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(&self->m_o10, &functor, self->m_o8, 0x10);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != (uint32_t)-1) {
        Elem* e = &self->m_o0[idx];
        if (e) {
            BGSLocalizedString_ctor(e);
            TESCondition_ctor(e->m_o8);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_Add

// @f4 0x140309420  bscore/BSTArray.inl:616
namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_Add {
extern "C" void BGSLocalizedString_ctor(void* object);
extern "C" void* TESCondition_ctor(void* object);

// The allocator functor's two vtables.  src: reasoned name
extern "C" char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern "C" char BSTArrayBase_IAllocatorFunctor_vftable[];

// One stored record: two strings, a link, a payload pointer and two flags.
// src: reasoned name
struct StoredRecord {
    void* first;       // +0x00
    void* second;      // +0x08
    void* payload;     // +0x10
    void* link;        // +0x18
    uint16_t form;     // +0x20
    uint8_t kind;      // +0x22
    char pad23[5];     // +0x23
};

// The heap-backed array of stored records.  src: reasoned name
struct RecordArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// The stack allocator functor handed to the array.  src: reasoned name
struct AllocatorFunctor {
    void* vtable;                     // +0x00
    BSTArrayHeapAllocator* allocator; // +0x08
};

// Appends a default record and returns its index, or -1 when the array is full.
// src: reasoned name
uint32_t AddRecord(RecordArray* self)
{
    AllocatorFunctor functor;
    functor.allocator = &self->allocator;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

    uint32_t index = self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        self->allocator.capacity, sizeof(StoredRecord));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != (uint32_t)-1) {
        StoredRecord* record = &reinterpret_cast<StoredRecord*>(self->allocator.data)[index];
        if (record != NULL) {
            BGSLocalizedString_ctor(&record->first);
            BGSLocalizedString_ctor(&record->second);
            TESCondition_ctor(&record->link);
            record->kind = 4;
            record->form = 0xffff;
            record->payload = NULL;
        }
    }

    return index;
}
}   // namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_Add

// @f4 0x1403094c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_AddUninitialized {
struct BGSTerminal_BodyTextItem;  // BGSTerminal::BodyTextItem

// BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>
struct BGSTerminal_BodyTextItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerminal_BodyTextItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSTerminal::BodyTextItem) */);
}
}   // namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140309500  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_AddUninitialized {
struct BGSTerminal_MenuItem;  // BGSTerminal::MenuItem

// BSTArray<BGSTerminal::MenuItem, BSTArrayHeapAllocator>
struct BGSTerminal_MenuItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerminal_MenuItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BGSTerminal::MenuItem) */);
}
}   // namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140309540  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_Clear {
void TESCondition_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_Clear(int64_t *self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        TESCondition_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x10;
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
}   // namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_Clear

// @f4 0x1403095c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_Clear {
void BGSTerminal_MenuItem_ClearExistingResult(uint64_t);
void TESCondition_dtor(uint64_t);
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_Clear(int64_t *self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        BGSTerminal_MenuItem_ClearExistingResult((uint64_t)(value1));
        TESCondition_dtor((uint64_t)(value1 + 0x18));
        BSFixedStringCS_dtor((uint64_t)(value1 + 8));
        BSFixedStringCS_dtor((uint64_t)(value1));
        value1 = value1 + 0x28;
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
}   // namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_Clear

// @f4 0x140309660  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BodyTextItem {
class BGSLocalizedString {
    const char* data;
};
extern void BGSLocalizedString_ctor(BGSLocalizedString* text) throw();
extern void TESCondition_ctor(TESCondition* conditions) throw();

class BGSTerminal {
public:
    class BodyTextItem {
        BGSLocalizedString itemText;
        TESCondition conditions;

    public:
        BodyTextItem() {
            BGSLocalizedString_ctor(&itemText);
            TESCondition_ctor(&conditions);
        }
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140309660
void BSTArray<BGSTerminal::BodyTextItem, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BGSTerminal::BodyTextItem Item;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++item)
        new (item) Item;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BodyTextItem

// @f4 0x1403096b0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_MenuItem {
struct KeyA {
    uint64_t unk00;
};

struct KeyB {
    uint64_t unk00;
};

struct Name {
    uint64_t unk00;
};

struct Slot {
    KeyA first;
    KeyB second;
    void* handle;
    Name name;
    uint16_t id;
    uint8_t kind;
};

struct SlotTable {
    Slot* slots;
};

void BGSLocalizedString_ctor(void* part) throw();
void TESCondition_ctor(Name* name) throw();

static inline void InitSlot(Slot* e)
{
    BGSLocalizedString_ctor(&e->first);
    BGSLocalizedString_ctor(&e->second);
    TESCondition_ctor(&e->name);
    e->id = 0xffff;
    e->kind = 4;
    e->handle = 0;
}
void BSTArray_ConstructDefaultItems_BGSTerminal(SlotTable* self, uint32_t aiStartIndex, uint32_t aiCount)
{
    Slot* e = self->slots + aiStartIndex;
    if (aiCount) {
        size_t n = aiCount;
        do {
            if (e)
                InitSlot(e);
            ++e;
            --n;
        } while (n);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_MenuItem

// @f4 0x140309730  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSTerminal_55_Create {
class MemoryManager;
class BGSTerminal;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSTerminal* BGSTerminal_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSTerminal* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSTerminal* ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x1e0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSTerminal_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSTerminal_55_Create

// @f4 0x140309780  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_DestructItems {
struct KeyValuePair { void* key; void* value; };
void TESCondition_dtor(void* value); void BSFixedStringCS_dtor(void* key);
struct KeyValuePairArray { KeyValuePair* data; void DestroyRange(uint32_t index, uint32_t count); };
void KeyValuePairArray::DestroyRange(uint32_t aiStartIndex, uint32_t aiCount) { KeyValuePair* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) { TESCondition_dtor(&p[i].value); BSFixedStringCS_dtor(&p[i].key); } }
}   // namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_DestructItems

// @f4 0x1403097d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_DestructItems {
void BGSTerminal_MenuItem_ClearExistingResult(void* element);
void TESCondition_dtor(void* member);
void BSFixedStringCS_dtor(void* member);

struct Element40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ElementTable
{
    Element40* items;
};

void BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_DestructItems(ElementTable* table, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element40* item = &table->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BGSTerminal_MenuItem_ClearExistingResult(item);
        TESCondition_dtor(&item->unk18);
        BSFixedStringCS_dtor(&item->unk08);
        BSFixedStringCS_dtor(item);
        ++item;
    }
}
}   // namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_DestructItems

// @f4 0x140309840  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSTerminal_55_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSTerminal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSTerminalFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x37);
}
}   // namespace ns_ConcreteFormFactory_BGSTerminal_55_GetFormID

// @f4 0x140309850  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSTerminal_55_GetFormName {
class BGSTerminal;

enum class ENUM_FORM_ID : int;

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)> {
public:
    virtual const char* GetFormName() const;

private:
    const char* name;
};

const char* ConcreteFormFactory<BGSTerminal, static_cast<ENUM_FORM_ID>(55)>::GetFormName() const
{
    return name;
}
}   // namespace ns_ConcreteFormFactory_BGSTerminal_55_GetFormName

// @f4 0x140309860  shared/tesforms/objects/BGSTerminal.h:149
// Reasoned: the object at 0x10 when flag 0x20 of the byte at 0x22 is set, else NULL.
struct BGSTerminal_MenuItem_GetHolotape_Object
{
    void* BGSTerminal_MenuItem_GetHolotape() const;

    uint8_t unk00[0x10];
    void*   object; // 0x10
    uint8_t unk18[0xa];
    uint8_t flags;  // 0x22
};

void* BGSTerminal_MenuItem_GetHolotape_Object::BGSTerminal_MenuItem_GetHolotape() const
{
    if (flags & 0x20)
        return object;
    return NULL;
}

// @f4 0x140309870  bscore/BSTArray.inl:546
struct BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_GetLast_Entry
{
    uint8_t data[0x10];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_GetLast_Array
{
    BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_GetLast_Entry* BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_GetLast();

    BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_GetLast_Entry* data;     // 0x00
    uint64_t      capacity; // 0x08
    uint32_t      size;     // 0x10
};

BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_GetLast_Entry* BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_GetLast_Array::BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_GetLast()
{
    return &data[size - 1];
}

// @f4 0x140309880  bscore/BSTArray.inl:546
struct BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_GetLast_Entry
{
    uint8_t data[0x28];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_GetLast_Array
{
    BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_GetLast_Entry* BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_GetLast();

    BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_GetLast_Entry* data;     // 0x00
    uint64_t             capacity; // 0x08
    uint32_t             size;     // 0x10
};

BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_GetLast_Entry* BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_GetLast_Array::BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_GetLast()
{
    return &data[size - 1];
}

// @f4 0x1403098a0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSTerminal_55_116_3_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSTerminal factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSTerminalFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSTerminal_55_116_3_GetObjectCategory

// @f4 0x1403098b0  shared/formcomponents/TESForm.h:233
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSTerminal_55_116_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}

// @f4 0x1403098c0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_BGSTerminal_55_116_3_GetObjectType {
class BGSTerminal;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<BGSTerminal, 55, 116, 3>::GetObjectType() const
{
    return OBJECT_TERMINAL;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSTerminal_55_116_3_GetObjectType

// @f4 0x1403098d0  shared/tesforms/objects/BGSTerminal.h:137
// Reasoned: the object at 0x10 when flag 4 of the byte at 0x22 is set, else NULL.
struct BGSTerminal_MenuItem_GetSubMenu_Object
{
    void* BGSTerminal_MenuItem_GetSubMenu() const;

    uint8_t unk00[0x10];
    void*   object; // 0x10
    uint8_t unk18[0xa];
    uint8_t flags;  // 0x22
};

void* BGSTerminal_MenuItem_GetSubMenu_Object::BGSTerminal_MenuItem_GetSubMenu() const
{
    if (flags & 4)
        return object;
    return NULL;
}

// @f4 0x1403098e0  shared/tesforms/objects/BGSTerminal.h:117
// Reasoned: tests one bit of the flag byte at 0x22.
struct BGSTerminal_MenuItem_IsFlagSet_Object
{
    bool BGSTerminal_MenuItem_IsFlagSet(uint32_t bit) const;

    uint8_t unk00[0x22];
    uint8_t flags; // 0x22
};

bool BGSTerminal_MenuItem_IsFlagSet_Object::BGSTerminal_MenuItem_IsFlagSet(uint32_t bit) const
{
    return (flags & (1 << bit)) ? true : false;
}

// @f4 0x140309900  shared/extradata/ExtraDataObjects.h:362
// Object this getter reads; only the flags byte at 0x10 is known.
struct UnkObj309900 {
    uint64_t unk00;
    uint64_t unk08;
    char unk10;
};

// Returns bit 0 of the flags byte.
int REFR_LOCK_IsLocked(UnkObj309900* obj) {
    return obj->unk10 & 1;
}

// @f4 0x140309910  game/ai/ActorState.h:145
// An object with packed flags at +0xc.  src: reasoned name
struct Flags {
    char unknown000[0xc];
    uint32_t bits;

    uint32_t ActorState_QInteractingState() const;
};

// The 2-bit field at bit 18.
uint32_t Flags::ActorState_QInteractingState() const
{
    return (bits >> 18) & 3;
}

// @f4 0x140309920  shared/extradata/ExtraDataObjects.h:367
// Reasoned: bit 2 of the signed flag byte at 0x10.
struct REFR_LOCK_QLeveled_Object
{
    int32_t REFR_LOCK_QLeveled() const;

    uint8_t unk00[0x10];
    char    flags; // 0x10
};

int32_t REFR_LOCK_QLeveled_Object::REFR_LOCK_QLeveled() const
{
    return ((uint32_t)flags & 4) >> 2;
}

// @f4 0x140309930  shared/tesforms/objects/BGSTerminal.h:134
namespace ns_BGSTerminal_MenuItem_QResultIsHolotape {
struct MenuItem
{
    uint32_t BGSTerminal_MenuItem_QResultIsHolotape() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 5; // 0x22
    uint8_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t MenuItem::BGSTerminal_MenuItem_QResultIsHolotape() const
{
    return flag;
}
}   // namespace ns_BGSTerminal_MenuItem_QResultIsHolotape

// @f4 0x140309940  shared/tesforms/objects/BGSTerminal.h:133
namespace ns_BGSTerminal_MenuItem_QResultIsImage {
struct MenuItem
{
    uint32_t BGSTerminal_MenuItem_QResultIsImage() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 4; // 0x22
    uint8_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t MenuItem::BGSTerminal_MenuItem_QResultIsImage() const
{
    return flag;
}
}   // namespace ns_BGSTerminal_MenuItem_QResultIsImage

// @f4 0x140309950  shared/tesforms/objects/BGSTerminal.h:131
namespace ns_BGSTerminal_MenuItem_QResultIsSubmenu {
struct MenuItem
{
    uint32_t BGSTerminal_MenuItem_QResultIsSubmenu() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 2; // 0x22
    uint8_t flag : 1;    // bit 2
};

// Returns flag bit 2.
uint32_t MenuItem::BGSTerminal_MenuItem_QResultIsSubmenu() const
{
    return flag;
}
}   // namespace ns_BGSTerminal_MenuItem_QResultIsSubmenu

// @f4 0x140309960  shared/tesforms/objects/BGSTerminal.h:132
namespace ns_BGSTerminal_MenuItem_QResultIsText {
struct MenuItem
{
    uint32_t BGSTerminal_MenuItem_QResultIsText() const;

    uint8_t unk00[0x22];
    uint8_t unkBits : 3; // 0x22
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t MenuItem::BGSTerminal_MenuItem_QResultIsText() const
{
    return flag;
}
}   // namespace ns_BGSTerminal_MenuItem_QResultIsText

// @f4 0x140309970  bscore/BSTArray.inl:451
namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_BGSTerminal_BodyTextItem_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1403099b0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 40);
}
}   // namespace ns_BSTArray_BGSTerminal_MenuItem_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1429c2ae0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerminal();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerminal() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerminal);
}

// @f4 0x1429c2b10  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSTerminal(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429c2b20  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x1429c2b70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerminal {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerminal;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerminal(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerminal);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerminal

// @f4 0x1429c2b80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerminal {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerminal;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerminal(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerminal);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerminal

// @f4 0x1429c2b90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTerminal {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTerminal;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTerminal(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTerminal);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTerminal

// @f4 0x1429c2ba0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerminal {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerminal;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerminal(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerminal);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerminal

// @f4 0x1429c2bb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSTerminal {
extern float DEG_1_BGSTerminal;
extern float real_41700000;
extern float DEG_15_BGSTerminal;

void init_DEG_15_BGSTerminal()
{
	DEG_15_BGSTerminal = real_41700000 * DEG_1_BGSTerminal;
}
}   // namespace ns_init_DEG_15_BGSTerminal

// @f4 0x1429c2bd0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSTerminal {
extern float DEG_TO_RAD_BGSTerminal;
extern float DEG_1_BGSTerminal;

void init_DEG_1_BGSTerminal()
{
    DEG_1_BGSTerminal = DEG_TO_RAD_BGSTerminal;
}
}   // namespace ns_init_DEG_1_BGSTerminal

// @f4 0x1429c2bf0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSTerminal[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTerminal()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTerminal, 0);
}

// @f4 0x1429c2c00  shared/tesforms/objects/BGSTerminal.cpp:78
namespace ns_init_TERMregister {
extern unsigned char TERMregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsTERM();

void init_TERMregister()
{
    RegisterComponentAccessFunction_ctor(TERMregister, 0x37, GetComponentsTERM);
}
}   // namespace ns_init_TERMregister

// @f4 0x1429c2c20  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTerminal {
extern float fHk2BSScaleSC_BGSTerminal;
extern float fBS2HkScaleSC_BGSTerminal;

float init_bhkConvert_fBS2HkScaleSC_BGSTerminal()
{
    fBS2HkScaleSC_BGSTerminal = 1.0f / fHk2BSScaleSC_BGSTerminal;
    return 1.0f / fHk2BSScaleSC_BGSTerminal;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTerminal

// @f4 0x1429c2cb0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTerminal {
extern float DEG_15_BGSTerminal;
extern float fMaxAngleToConsiderForwardC_BGSTerminal;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTerminal()
{
    fMaxAngleToConsiderForwardC_BGSTerminal = DEG_15_BGSTerminal;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTerminal

// @f4 0x1429c2cd0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTerminal {
extern float DEG_15_BGSTerminal;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTerminal;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTerminal()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTerminal = DEG_15_BGSTerminal;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSTerminal

// @f4 0x1429c2cf0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSTerminal {
extern float DEG_1_BGSTerminal;
extern float fSmallAngleS_BGSTerminal;

void init_Movement_Constants_fSmallAngleS_BGSTerminal()
{
    fSmallAngleS_BGSTerminal = DEG_1_BGSTerminal;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSTerminal

// @f4 0x1429c2d10  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTerminal {
extern float DEG_1_BGSTerminal;
extern float fSmallAngleSpeedS_BGSTerminal;

void init_Movement_Constants_fSmallAngleSpeedS_BGSTerminal()
{
    fSmallAngleSpeedS_BGSTerminal = DEG_1_BGSTerminal;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTerminal

// @f4 0x1429c2e50  shared/tesforms/objects/BGSTerminal.cpp:56
extern void* sTreeFactory_BGSTerminal;
extern void* ConcreteObjectFormFactory_BGSTerminal_55_116_3_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sTreeFactory_BGSTerminal();
int atexit_atonexit(void (*apFunc)());

void init_sTreeFactory_BGSTerminal()
{
	IFormFactory_RegisterFormFactory(0x37, &sTreeFactory_BGSTerminal);
	sTreeFactory_BGSTerminal = ConcreteObjectFormFactory_BGSTerminal_55_116_3_vftable;
	atexit_atonexit(atexit_sTreeFactory_BGSTerminal);
}

// @f4 0x1429c2e80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTerminal {
extern "C" float fBS2HkScaleSC_BGSTerminal;
extern "C" float vBS2HkScaleSC_BGSTerminal;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSTerminal;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSTerminal;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSTerminal()
{
    float v = fBS2HkScaleSC_BGSTerminal;
    vBS2HkScaleSC_BGSTerminal = v;
    vBS2HkScaleSC_m128_f32_1_BGSTerminal = v;
    vBS2HkScaleSC_m128_f32_2_BGSTerminal = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTerminal

// @f4 0x1429c2eb0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTerminal {
extern "C" float fHk2BSScaleSC_BGSTerminal;
extern "C" float vHk2BSScaleSC_BGSTerminal;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSTerminal;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSTerminal;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSTerminal()
{
    float v = fHk2BSScaleSC_BGSTerminal;
    vHk2BSScaleSC_BGSTerminal = v;
    vHk2BSScaleSC_m128_f32_1_BGSTerminal = v;
    vHk2BSScaleSC_m128_f32_2_BGSTerminal = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTerminal

// @f4 0x142b63800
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

// @f4 0x142b63860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerminal {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerminal()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerminal

// @f4 0x142b63870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerminal {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerminal()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerminal

// @f4 0x142b63880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTerminal {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTerminal()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSTerminal

// @f4 0x142b63890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerminal {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerminal()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerminal
