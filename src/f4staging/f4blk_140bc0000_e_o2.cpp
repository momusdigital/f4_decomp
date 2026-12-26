// src/f4staging/f4blk_140bc0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x140bce010
namespace f4m_140bce010 {
extern "C" int FUN_141b42a90(void* string);

// src: reasoned name — the difference of the two hashes.
int FUN_140bce010(void* a, void* b)
{
    return FUN_141b42a90(a) - FUN_141b42a90(b);
}
}   // namespace f4m_140bce010

// @f4 0x140bce130
namespace f4m_140bce130 {
extern "C" bool FUN_1401a6390(void* self, uint32_t flags);

struct Obj_140bce130 {
    uint8_t unk00[0x260];
    uint8_t unk260;
};

struct Param_140bce130 {
    void* unk00;
};

extern "C" int32_t FUN_140bce130(Obj_140bce130** self, Param_140bce130* param)
{
    void* p = param->unk00;
    if (p != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x1A) == 0x32) {
        if (FUN_1401a6390(param, 0)) {
            (*self)->unk260 = 1;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140bce130

// @f4 0x140bce1a0
namespace f4m_140bce1a0 {
struct TESForm
{
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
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

extern char DAT_145a69378;
extern char DAT_145a69380;
extern FormMap* DAT_1458d4980;
extern void* DAT_145a68e40;

int32_t FUN_140c47b10(Element* element);
NamedNode* FUN_140b8ad80(Element* element, const void* name);
NamedEntry* FUN_140b85640(Element* element, const void* name);
TESForm** FUN_1401a3650(FormMap* map, const uint32_t* key);
void FUN_14023e610(SearchResult* result, const uint32_t* value);

struct FindFormVisitor
{
    SearchContext** context;
    SearchResult* result;

    int FUN_140bce1a0(Element* element);
};

int FindFormVisitor::FUN_140bce1a0(Element* element)
{
    int visit = 1;
    if (element && FUN_140c47b10(element) == (*context)->id)
    {
        uint32_t key = FUN_140b8ad80(element, &DAT_145a69378)->value;
        NamedEntry* entry = FUN_140b85640(element, &DAT_145a69380);
        if (entry)
        {
            TESForm** found = FUN_1401a3650(DAT_1458d4980, &key);
            uint32_t value = entry->holder->node->value;
            if (found && (*found)->formType == 0x32)
            {
                result->form = *found;
                result->count = 1;
                result->kind = 4;
                FUN_14023e610(result, &value);
                result->unk30 = DAT_145a68e40;
            }
        }
        visit = 0;
    }
    return visit;
}
}   // namespace f4m_140bce1a0

// @f4 0x140bce2b0
namespace f4m_140bce2b0 {
extern const char* DAT_143782928[2];

// src: PC_PDB_2019 0x140bce2b0 -- callees bound by the shared symbol map
bool BSstrempty(const char* name);
const char* BSstristr(const char* name, const char* candidate);

struct EntryObject_140bce2b0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void setActive(bool active) = 0;

    uint32_t refCount;               
    uint32_t unk0c;                  
    BSFixedString nameSlot;               
};

struct EntryArray_140bce2b0 {
    BSTArrayHeapAllocator allocator; 
    BSTArrayBase base;               
};

struct Holder_140bce2b0 {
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
    EntryArray_140bce2b0 array;      
};

struct Registry_140bce2b0 {
    Holder_140bce2b0* holder;              
    EntryObject_140bce2b0** screen;        
};

int FUN_140bce2b0(Registry_140bce2b0* self, EntryObject_140bce2b0* object)
{
    int status = 0;
    bool found = false;
    const char* name = object->nameSlot.QString();

    for (const char** it = DAT_143782928; it != DAT_143782928 + 2; ++it) {
        if (BSstrempty(name))
            continue;
        found = BSstristr(name, *it) != 0;
        if (found) {
            object->setActive(true);

            Holder_140bce2b0* holder = self->holder;
            EntryArray_140bce2b0* array = &holder->array;
            uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), array->allocator.capacity, sizeof(void*));
            if (index != 0xFFFFFFFF) {
                EntryObject_140bce2b0** slot = (EntryObject_140bce2b0**)array->allocator.data + index;
                if (slot != 0) {
                    *slot = object;
                    _InterlockedIncrement((long*)&object->refCount);
                }
            }
            status = 2;
            break;
        }
    }

    if (!found && strcmp(name, "Screen:0") == 0)
        *self->screen = object;
    return status;
}
}   // namespace f4m_140bce2b0

// @f4 0x140bce3e0
namespace f4m_140bce3e0 {
struct ConditionList;
struct ConditionReference;
struct PlayerCharacter;

struct NamedEntry
{
    void* entryType;
    ConditionList* conditions;
};

extern PlayerCharacter* DAT_145aa4388;
extern ConditionReference* DAT_145a68e40;

bool FUN_14072af80(ConditionList** conditions, ConditionReference* reference, PlayerCharacter* player);
const char* FUN_1401b2e10(NamedEntry* entry);

struct EligibleNameVisitor
{
    const char** name;

    uint32_t FUN_140bce3e0(NamedEntry* entry);
};

uint32_t EligibleNameVisitor::FUN_140bce3e0(NamedEntry* entry)
{
    if (FUN_14072af80(&entry->conditions, DAT_145a68e40, DAT_145aa4388))
        *name = FUN_1401b2e10(entry);
    return *name == 0;
}
}   // namespace f4m_140bce3e0

// @f4 0x140bce770
namespace f4m_140bce770 {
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

CompStub* FUN_140154b60(void* components, unsigned int type);
void FUN_140bcf9e0(void* array, void* inner);

int FUN_140bce770(LambdaClosure* self, void* unusedArg, FormStub* form) {
    if (form && !((unsigned char)(form->flags >> 11) & 1)) {
        CompStub* comp = FUN_140154b60(form->pComponents, 0x52544e43);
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
                    FUN_140bcf9e0((char*)*self->pOut + 0x1b8, self->pInner);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140bce770

// @f4 0x140bce840
namespace f4m_140bce840 {
// src: PC_PDB_2019 (callee signatures)
class BSFixedString;
class DynamicMemoryManagementPol;
class ExtraDataList;
template <class Char, int MaxSize, class MemoryPolicy>
class BSStringT;

// src: RTTI and PC_PDB_2019 (PipboyValue::GetId)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    uint32_t GetId() const;

private:
    uint32_t id;
    bool dirty;
    bool newlyCreated;
    PipboyValue* parent;
};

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

class TESForm
{
public:
    virtual ~TESForm();

    const void* sourceFiles;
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

extern "C" const BSFixedString DAT_145a69378; // Inventory handle member
extern "C" const BSFixedString DAT_145a69380; // Stack index array member
extern "C" BGSInventoryInterface* DAT_1458d4980; // Inventory interface singleton

// src: PC_PDB_2019 0x140bce840
int lambda_3b6d3d398dc710432da1801cf3e1cafb::operator()(PipboyObject* apEntry) const
{
    if (apEntry) {
        uint32_t handleID = apEntry->GetPrimitiveMember<uint32_t>(DAT_145a69378)->value;
        const PipboyArray* stackIndices = apEntry->GetMember<PipboyArray>(DAT_145a69380);
        if (stackIndices) {
            const uint32_t stackIndex =
                static_cast<const PipboyPrimitiveValue<uint32_t>*>(stackIndices->elements[0])->value;
            const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(handleID);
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
}   // namespace f4m_140bce840

// @f4 0x140bce990
namespace f4m_140bce990 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bce990(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bce990

// @f4 0x140bcea10
namespace f4m_140bcea10 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bcea10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bcea10

// @f4 0x140bcea90
namespace f4m_140bcea90 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bcea90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bcea90

// @f4 0x140bceb10
namespace f4m_140bceb10 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bceb10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bceb10

// @f4 0x140bceb90
namespace f4m_140bceb90 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bceb90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bceb90

// @f4 0x140bcec20
namespace f4m_140bcec20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bcec20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bcec20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bcec20* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140bcec20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140bcec20(void* context, Entry140bcec20** item)
{
    EntryManager140bcec20* manager = DAT_1438ccfd0;
    Entry140bcec20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bcec20

// @f4 0x140bcec70
namespace f4m_140bcec70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bcec70(ManagedObject* const& object)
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
}   // namespace f4m_140bcec70

// @f4 0x140bcecf0
namespace f4m_140bcecf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140bcecf0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bcecf0

// @f4 0x140bced10
namespace f4m_140bced10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bced10(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bced10

// @f4 0x140bced60
namespace f4m_140bced60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bced60(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bced60

// @f4 0x140bcedb0
namespace f4m_140bcedb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bcedb0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bcedb0

// @f4 0x140bcee10
namespace f4m_140bcee10 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140bcee10(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140bcee10

// @f4 0x140bcee30
namespace f4m_140bcee30 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bcee30(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140bcee30

// @f4 0x140bcee60
namespace f4m_140bcee60 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140bcee60(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140bcee60

// @f4 0x140bcee80
namespace f4m_140bcee80 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bcee80(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140bcee80

// @f4 0x140bceed0
namespace f4m_140bceed0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140bceed0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bceed0

// @f4 0x140bcef10
namespace f4m_140bcef10 {
void FUN_1400115b0(void* apArg1);

int FUN_140bcef10(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140bcef10

// @f4 0x140bcef50
namespace f4m_140bcef50 {
class TESFile;
class TESObjectREFR;
class ContainerItemExtra;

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

    BSContainer::ForEachResult FUN_140bcef50(const ContainerObject* containerObject) const;
};

// src: PC_PDB_2019 0x140bcef50
BSContainer::ForEachResult TerminalNoteVisitor::FUN_140bcef50(const ContainerObject* containerObject) const
{
    BSContainer::ForEachResult status = BSContainer::kContinue;
    if (containerObject)
    {
        BGSInventoryItem& entry = *item;
        const unsigned count = static_cast<unsigned>(containerObject->count);
        entry.object = containerObject->obj;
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
}   // namespace f4m_140bcef50
