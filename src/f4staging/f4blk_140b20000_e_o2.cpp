// src/f4staging/f4blk_140b20000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <float.h>
#include <cstdint>

// @f4 0x140b2e100
namespace f4m_140b2e100 {
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    uint32_t uiWriter;
    volatile uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();
    void* pHead;
    void* pTail;
    void* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType) const
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return BaseList.GetExtraData(aucType);
    }
    uint64_t uiRefCount;
    BaseExtraList BaseList;            // +0x08
    mutable BSReadWriteLock ExtraRWLock;   // +0x20
};

namespace InventoryInterface
{
    class Handle
    {
    public:
        Handle& operator=(const unsigned int& auiID) throw();
        unsigned int uiID;
    };
}

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint64_t uiRefCount;
        uint64_t uiCount;
        Stack* pNextStack;              // +0x10
        ExtraDataList* pExtra;          // +0x18
    };

    template <class F> BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
    void* pObject;
    Stack* pStackData;                  // +0x08
};

struct ItemOwner
{
    char pad000[0x3f0];
    InventoryInterface::Handle kHandle;   // +0x3f0
    uint32_t uiStackIndex;                // +0x3f4
};

// The lambda: finds the stack whose extra data of type 0x35 differs from the captured one.
struct FindStackLambda
{
    BSExtraData* const& rpExtra;
    ItemOwner* pOwner;
    const unsigned int& ruiHandleID;
    uint32_t& ruiIndex;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        ExtraDataList* pExtra = arStack.pExtra;
        if (pExtra)
        {
            BSExtraData* pData = pExtra->GetByType(0x35);
            if (pData && rpExtra && !rpExtra->Compare(pData))
            {
                pOwner->kHandle = ruiHandleID;
                pOwner->uiStackIndex = ruiIndex;
                eResult = BSContainer::kStop;
            }
        }
        ++ruiIndex;
        return eResult;
    }
};

template <class F> BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const F& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    Stack* pStack = pStackData;
    do
    {
        if (!pStack)
            break;
        eResult = arFunctor(*pStack);
        pStack = pStack->pNextStack;
    } while (eResult == BSContainer::kContinue);
    return eResult;
}

// src: PC_PDB_2019 0x140b2e100
template BSContainer::ForEachResult BGSInventoryItem::ForEachStack<FindStackLambda>(const FindStackLambda&) const;
}   // namespace f4m_140b2e100

// @f4 0x140b2e1e0
namespace f4m_140b2e1e0 {
struct Node_140b2e1e0
{
    uint8_t pad00[0x10];
    Node_140b2e1e0* next;   // 0x10
    uint8_t pad18[0xc];
    uint32_t flags;         // 0x24
};

struct List_140b2e1e0
{
    uint8_t pad00[8];
    Node_140b2e1e0* head;   // 0x08
};

struct Table_140b2e1e0
{
    uint8_t pad00[8];
    uint32_t flags;         // 0x08
    uint8_t pad0c[4];
    uint16_t inlineData[4]; // 0x10
    uint32_t count;         // 0x18
    uint16_t* data() { return (flags & 0x80000000) ? inlineData : *(uint16_t**)&inlineData; }
};

struct Ctx_140b2e1e0
{
    Table_140b2e1e0* table; // 0x00
    uint32_t* index;        // 0x08
    uint32_t* current;      // 0x10
    uint32_t** out;         // 0x18
};

int FUN_140b2e1e0(List_140b2e1e0* self, Ctx_140b2e1e0* ctx)
{
    Node_140b2e1e0* node = self->head;
    int result = 1;
    do
    {
        if (!node)
            break;
        result = 1;
        uint16_t* data = ctx->table->data();
        uint32_t cur = *ctx->current;
        if (data[*ctx->index] == cur)
        {
            if ((node->flags & 7) == 0)
            {
                **ctx->out = cur;
                result = 0;
            }
            ++*ctx->index;
            if (result == 1 && *ctx->index == ctx->table->count)
                result = 0;
        }
        ++*ctx->current;
        node = node->next;
    } while (result == 1);
    return result;
}
}   // namespace f4m_140b2e1e0

// @f4 0x140b2e5e0
namespace f4m_140b2e5e0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61ba0;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61ed0;
Owner* FUN_140a41690(Pool* pool, Part* part);
void FUN_140b30be0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140b2e5e0(Item* item)
{
    if (!DAT_145a61ba0)
        DAT_145a61ba0 = FUN_140a41690(&DAT_145a61ed0, &DAT_1458cec18->part);
    FUN_140b30be0(&DAT_145a61ba0->part, item);
}
}   // namespace f4m_140b2e5e0

// @f4 0x140b2e640
namespace f4m_140b2e640 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_140b29cf0(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_140b29de0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_140b2e640(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_140b29cf0(list, key, 0, last);
            if (found != 0) {
                FUN_140b29de0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_140b29de0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140b2e640

// @f4 0x140b2e710
namespace f4m_140b2e710 {
extern "C" int32_t FUN_140b2a640(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void FUN_140b30ae0(void* self, uint32_t index, void* value);

extern "C" int32_t FUN_140b2e710(void* self, void* param_rdx, void* param_r8)
{
    void* local;
    int32_t index = FUN_140b2a640(self, param_rdx, param_r8, &local);
    if (index != -1) {
        FUN_140b30ae0(self, (uint32_t)index, param_rdx);
    }
    return index;
}
}   // namespace f4m_140b2e710

// @f4 0x140b2e780
namespace f4m_140b2e780 {
struct EntryOwner;
struct EntryData;
struct EntryState
{
    uint64_t baseState[15];
    bool initialized;

    void FUN_140b2e780(EntryOwner* owner, const EntryData* data);
};

void FUN_140aed4c0(EntryState* entry, EntryOwner* owner, const EntryData* data);
void FUN_140b29c00(EntryState* entry, EntryOwner* owner, const EntryData* data);

void EntryState::FUN_140b2e780(EntryOwner* owner, const EntryData* data)
{
    FUN_140aed4c0(this, owner, data);
    FUN_140b29c00(this, owner, data);
    initialized = false;
}
}   // namespace f4m_140b2e780

// @f4 0x140b2e7e0
namespace f4m_140b2e7e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b2e7e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b2e7e0

// @f4 0x140b2e800
namespace f4m_140b2e800 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b2e800(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b2e800

// @f4 0x140b2e820
namespace f4m_140b2e820 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b2e820(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b2e820

// @f4 0x140b2e840
namespace f4m_140b2e840 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b2e840(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b2e840

// @f4 0x140b2e940
namespace f4m_140b2e940 {
void FUN_140044040(char*, char*, uint32_t);
void FUN_140b2ef10(char*, char*);
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140b2e940(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(arg0) = 0;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0;
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = value1 != 0 ? value1 : DAT_142c4bb83;
    FUN_140044040(arg0, value2, 0);
    FUN_140b2ef10((arg0 + 0x10), (arg1 + 0x10));
    return arg0;
}
}   // namespace f4m_140b2e940

// @f4 0x140b2e990
namespace f4m_140b2e990 {
extern "C" char DAT_142c4bb83;

class DynamicMemoryManagementPol
{
};

template <class T, int N, class Policy>
class BSStringT
{
public:
    BSStringT() : m_data(0), m_size(0) {}
    BSStringT(const char* apText) : m_data(0), m_size(0) { Set(apText, 0); }

    bool Set(const char* apText, unsigned long long auiLength);

    unsigned long long m_data;              // +0x00
    unsigned int m_size;                    // +0x08
};

namespace ExamineMenu
{
struct PropertyModInfo
{
    BSStringT<char, -1, DynamicMemoryManagementPol> m_name;     // +0x00
    BSStringT<char, -1, DynamicMemoryManagementPol> m_value;    // +0x10
    int m_first;                            // +0x20
    float m_second;                         // +0x24
    float m_third;                          // +0x28
    bool m_flag;                            // +0x2c

    PropertyModInfo()
        : m_name(&DAT_142c4bb83)
        , m_value(&DAT_142c4bb83)
        , m_first(0x7fffffff)
        , m_second(FLT_MAX)
        , m_third(FLT_MAX)
        , m_flag(false)
    {
    }
};
}

template <class A, class B>
struct BSTTuple
{
    A First;                                // +0x00
    B Second;                               // +0x10

    BSTTuple() : First(), Second() {}
};

template struct BSTTuple<BSStringT<char, -1, DynamicMemoryManagementPol>, ExamineMenu::PropertyModInfo>;
}   // namespace f4m_140b2e990

// @f4 0x140b2ea10
namespace f4m_140b2ea10 {
extern "C" void* DAT_142d1c140[];
extern "C" uint8_t* DAT_145a61ba8;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a61f40[];
extern "C" uint8_t* FUN_140a41320(void* guard, uint8_t* arg);
extern "C" void FUN_140b31090(void* mgrPlus10, void* self);
extern "C" void FUN_140b306c0(void* self);

struct LockFields_140b2ea10 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_140b2ea10() : owningThread(0), lockCount(0) {}
};

struct PadBase_140b2ea10 {
    uint8_t pad00[0x1];
    uint8_t flag;
    PadBase_140b2ea10() { flag = 0; }
};

struct EventSink_140b2ea10 {
    void* vtbl;
    EventSink_140b2ea10() { vtbl = DAT_142d1c140; }
};

struct EventSource_140b2ea10 : EventSink_140b2ea10, PadBase_140b2ea10 {
    uint8_t pad_mid[0x2];
    LockFields_140b2ea10 lock;
    EventSource_140b2ea10();
};

// Constructs the 7_BSTValueEventSource_VShowingFeaturedItemVaultB value event source and registers it with its manager.
// src: reasoned name
EventSource_140b2ea10::EventSource_140b2ea10()
{
    if (!DAT_145a61ba8) {
        DAT_145a61ba8 = FUN_140a41320(DAT_145a61f40, DAT_1458cec18 + 0x10);
    }
    FUN_140b31090(DAT_145a61ba8 + 0x10, this);
    FUN_140b306c0(this);
}
}   // namespace f4m_140b2ea10

// @f4 0x140b2ea80
namespace f4m_140b2ea80 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b308a0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the ExamineMenu creator with the UI, creating the UI on first use.  src: STRING "ExamineMenu"
Registration* FUN_140b2ea80(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "ExamineMenu", FUN_140b308a0, argument);
    return registration;
}
}   // namespace f4m_140b2ea80

// @f4 0x140b2eb80
namespace f4m_140b2eb80 {
void FUN_141b10d00(char*);
void FUN_141b10fd0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140b2eb80(char* p0)
{
    FUN_141b10fd0(p0);
    FUN_141b10d00((p0 + 0x10));
    *reinterpret_cast<uint32_t*>((p0 + 0x20)) = 0x0;
    return p0;
}
}   // namespace f4m_140b2eb80

// @f4 0x140b2ee50
namespace f4m_140b2ee50 {
void* FUN_141b10d00(BSTArrayBase* base);
void FUN_14210ebf0(void* object);
void FUN_140beb170(void* a, void* b, void* c, void* d);

struct Holder_140b2ee50
{
    void* data;          
    void* items;         
    uint32_t count;      
    uint32_t unk14;      
    BSTArrayBase base;   
    void* unk20;         
    void* unk28;         
    void* unk30;         
    uint32_t unk38;      
    uint32_t unk3c;      
};

Holder_140b2ee50* FUN_140b2ee50(Holder_140b2ee50* self, void* a, void* b, void* c,
                                void* d, uint32_t e, void* f, void* g)
{
    self->data = 0;
    self->items = 0;
    self->count = 0;
    FUN_141b10d00(&self->base);
    self->unk20 = b;
    self->unk28 = c;
    if (d != 0)
        FUN_14210ebf0(d);
    (&self->unk30)[0] = d;
    self->unk38 = e;
    self->unk3c = 0;
    FUN_140beb170(a, f, g, self);
    return self;
}
}   // namespace f4m_140b2ee50

// @f4 0x140b2ef10
namespace f4m_140b2ef10 {
extern "C" void FUN_140044040(void* self, const char* str, uint32_t a);
extern "C" char DAT_142c4bb83;

struct Cls_140b2ef10 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
};

extern "C" Cls_140b2ef10* FUN_140b2ef10(Cls_140b2ef10* self, Cls_140b2ef10* src)
{
    Cls_140b2ef10* rsi = self;
    char* rbx = &DAT_142c4bb83;
    *reinterpret_cast<uint64_t*>(self->unk00) = 0;
    *reinterpret_cast<uint32_t*>(self->unk00 + 8) = 0;
    char* rax = *reinterpret_cast<char**>(src->unk00);
    char* rdx = rbx;
    if (rax != nullptr) {
        rdx = rax;
    }
    FUN_140044040(rsi, rdx, 0);
    uint8_t* p = rsi->unk10;
    *reinterpret_cast<uint64_t*>(p) = 0;
    *reinterpret_cast<uint32_t*>(p + 8) = 0;
    char* rax2 = *reinterpret_cast<char**>(src->unk10);
    if (rax2 != nullptr) {
        rbx = rax2;
    }
    FUN_140044040(p, rbx, 0);
    rsi->unk20 = src->unk20;
    rsi->unk24 = src->unk24;
    rsi->unk28 = src->unk28;
    rsi->unk2c = src->unk2c;
    return rsi;
}
}   // namespace f4m_140b2ef10

// @f4 0x140b2efa0
namespace f4m_140b2efa0 {
// String storage policy for BSStringT: the string owns the buffer it points at,
// so it is allocated and released by the string itself.
class DynamicMemoryManagementPol
{
};

// BSStringT: a counted string. The buffer pointer sits at +0x00 and the length at
// +0x08, so an empty string is a null pointer paired with a zero length.
template <typename CharT, int StrLen = -1, typename MemPolicy = DynamicMemoryManagementPol>
class BSStringT
{
public:
	bool Set(const CharT* a_str, std::uint64_t a_length);

	CharT* m_data;
	std::uint32_t m_dataSize;
};

// src: PC_PDB_2019 0x140b2efa0
class ExamineMenu
{
public:
	// One label/value row of the Examine menu's list of modifier properties.
	class PropertyModInfo
	{
	public:
		PropertyModInfo();

		BSStringT<char, -1, DynamicMemoryManagementPol> Label;
		BSStringT<char, -1, DynamicMemoryManagementPol> Value;
		int iValue;
		float fValue;
		float fMultBy;
		bool bMult;
	};
};

// A blank row: neither column has any text, and the numeric fields start at their
// widest range with no multiplier applied.
ExamineMenu::PropertyModInfo::PropertyModInfo()
{
	BSStringT<char, -1, DynamicMemoryManagementPol>* label = &Label;
	label->m_data = nullptr;
	label->m_dataSize = 0;
	label->Set("", 0);

	BSStringT<char, -1, DynamicMemoryManagementPol>* value = &Value;
	value->m_data = nullptr;
	value->m_dataSize = 0;
	value->Set("", 0);

	iValue = 0x7FFFFFFF;
	fValue = 3.402823466e+38f;
	fMultBy = 3.402823466e+38f;
	bMult = false;
}
}   // namespace f4m_140b2efa0
