// src/f4staging/f4blk_140290000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140295140
namespace f4m_140295140 {
struct Unk295140;

struct Unk295140Node {
    Unk295140* child;
    Unk295140Node* next;
};

struct Unk295140 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint32_t unk18;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    Unk295140* unk48;
};

void FUN_140295140(Unk295140* self)
{
    Unk295140Node* node = (Unk295140Node*)self->unk40;
    if (node) {
        node = (Unk295140Node*)((char*)node + 8);
    }

    Unk295140* source = self->unk48;
    if (source) {
        if (self->unk15 < source->unk15) {
            self->unk15 = source->unk15;
        }
        if (self->unk16 > source->unk16) {
            self->unk16 = source->unk16;
        }
    }

    if (node) {
        do {
            Unk295140* child = node->child;
            if (!child) {
                break;
            }
            FUN_140295140(child);
            node = node->next;
        } while (node);
    }
}
}   // namespace f4m_140295140

// @f4 0x140295550
namespace f4m_140295550 {
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw();
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString path;     // 0x08
    char pad10[0x30 - 0x10];
};

class TESForm : public BaseFormComponent
{
public:
    char pad08[8];
    uint32_t iFormFlags;    // 0x10
    uint32_t iFormID;       // 0x14
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    uint16_t sInGameFormFlags;
    uint8_t cFormType;      // 0x1a
};

class TESBoundObject : public TESForm
{
public:
    char pad20[0x10];
};

class TESRegionObject
{
public:
    enum REGION_OBJECT_VALID
    {
        VALID = 0,
        NULL_FORM = 1,
        DELETED = 2,
        NOT_BOUND_OBJECT = 5,
        NO_MODEL = 6,
        EMPTY_MODEL = 7
    };

    static REGION_OBJECT_VALID ValidObject(TESForm* apForm);
};

// src: PC_PDB_2019 0x140295550
TESRegionObject::REGION_OBJECT_VALID TESRegionObject::ValidObject(TESForm* apForm)
{
    if (!apForm)
        return NULL_FORM;
    if (apForm->IsDeleted())
        return DELETED;
    if (apForm->cFormType != 0x17) {
        if (!dynamic_cast<TESBoundObject*>(apForm))
            return NOT_BOUND_OBJECT;
        TESModel* model = dynamic_cast<TESModel*>(apForm);
        if (!model) {
            if (apForm->cFormType != 0x12)
                return NO_MODEL;
        } else if (apForm->cFormType != 0x12) {
            if (!model->path.QLength())
                return EMPTY_MODEL;
        }
    }
    return VALID;
}
}   // namespace f4m_140295550

// @f4 0x140295690
namespace f4m_140295690 {
class DynamicMemoryManagementPol;

template <class CharT, int MaxSize, class Alloc>
class BSStringT {
public:
    bool Set(const CharT* str, size_t maxLen);
};

extern const char DAT_142c4bb83[];

bool FUN_140295690(int mode, BSStringT<char, -1, DynamicMemoryManagementPol>& out) {
    switch (mode) {
    case 0:
        return out.Set("Above - At Least", 0);
    case 1:
        return out.Set("Above - At Most", 0);
    case 2:
        return out.Set("Below - At Least", 0);
    case 3:
        return out.Set("Below - At Most", 0);
    case 4:
        return out.Set("Either - At Least", 0);
    case 5:
        return out.Set("Either - At Most", 0);
    case 6:
        return out.Set("Either - At Most Above", 0);
    case 7:
        return out.Set("Either - At Most Below", 0);
    default:
        return out.Set(DAT_142c4bb83, 0);
    }
}
}   // namespace f4m_140295690

// @f4 0x140295780
namespace f4m_140295780 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140295780(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140295780

// @f4 0x140295790
namespace f4m_140295790 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140295790(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140295790

// @f4 0x140295820
namespace f4m_140295820 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140295820(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140295820

// @f4 0x140295840
namespace f4m_140295840 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140295840(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140295840

// @f4 0x140295870
namespace f4m_140295870 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c6a470;
extern "C" void* DAT_142c6a3b0;
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct TESRegionObject_140295870 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" TESRegionObject_140295870* FUN_140295870(TESRegionObject_140295870* self, int flags)
{
    self->vtable = &DAT_142c6a470;
    void* p = self->unk40;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void (*Dtor)(void*, int);
        reinterpret_cast<Dtor>(vt[0])(p, 1);
    }
    self->vtable = &DAT_142c6a3b0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140295870

// @f4 0x140295940
namespace f4m_140295940 {
class TESRegionObject {
public:
    uint32_t FUN_140295940() const;
};

uint32_t TESRegionObject::FUN_140295940() const
{
    return 0;
}
}   // namespace f4m_140295940

// @f4 0x140295950
namespace f4m_140295950 {
// Returns the object it is given, unchanged.
void* FUN_140295950(void* object)
{
    return object;
}
}   // namespace f4m_140295950

// @f4 0x140295960
namespace f4m_140295960 {
struct ByteField {
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    uint32_t unk10;   // 0x10
    uint16_t unk14;   // 0x14
    uint8_t byte16;   // 0x16
};

uint8_t FUN_140295960(ByteField* self)
{
    return self->byte16;
}
}   // namespace f4m_140295960

// @f4 0x140295970
namespace f4m_140295970 {
// The object this getter reads: a float at +0x20.
struct FloatValueAt20_140295970
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    float value;    // 20
};

float FUN_140295970(FloatValueAt20_140295970* object)
{
    return object->value;
}
}   // namespace f4m_140295970

// @f4 0x140295980
namespace f4m_140295980 {
struct Object_140295980
{
    uint8_t unk00[0x15];
    uint8_t value; // 0x15
};

// Returns the 8-bit field at offset 0x15.
uint32_t FUN_140295980(const Object_140295980* object)
{
    return object->value;
}
}   // namespace f4m_140295980

// @f4 0x140295990
namespace f4m_140295990 {
// The object this getter reads: a float at +0x1c.
struct FloatValueAt1C_140295990
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint32_t unk18; // 18
    float value;    // 1c
};

float FUN_140295990(FloatValueAt1C_140295990* object)
{
    return object->value;
}
}   // namespace f4m_140295990

// @f4 0x1402959a0
namespace f4m_1402959a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402959a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402959a0

// @f4 0x1402959b0
namespace f4m_1402959b0 {
class TESRegionObject {
public:
    uint64_t FUN_1402959b0() const;
};

uint64_t TESRegionObject::FUN_1402959b0() const
{
    return *reinterpret_cast<const uint64_t*>(reinterpret_cast<const unsigned char*>(this) + 0x8);
}
}   // namespace f4m_1402959b0

// @f4 0x1402959c0
namespace f4m_1402959c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
};

unsigned int FUN_1402959c0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1402959c0

// @f4 0x1402959d0
namespace f4m_1402959d0 {
// The object this getter reads: a float at +0x24.
struct FloatValueAt24_1402959d0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint32_t unk20; // 20
    float value;    // 24
};

float FUN_1402959d0(FloatValueAt24_1402959d0* object)
{
    return object->value;
}
}   // namespace f4m_1402959d0

// @f4 0x1402959e0
namespace f4m_1402959e0 {
// The object this getter reads: a float at +0x28.
struct FloatValueAt28_1402959e0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    float value;    // 28
};

float FUN_1402959e0(FloatValueAt28_1402959e0* object)
{
    return object->value;
}
}   // namespace f4m_1402959e0

// @f4 0x1402959f0
namespace f4m_1402959f0 {
// The object this getter reads: a float at +0x2c.
struct FloatValueAt2C_1402959f0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint32_t unk28; // 28
    float value;    // 2c
};

float FUN_1402959f0(FloatValueAt2C_1402959f0* object)
{
    return object->value;
}
}   // namespace f4m_1402959f0

// @f4 0x140295a00
namespace f4m_140295a00 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt38ByFFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[14]) & 0xffffff;
}
}   // namespace f4m_140295a00

// @f4 0x140295a10
namespace f4m_140295a10 {
struct S {
    char pad00[0x38];
    uint32_t f38;
};

void FUN_140295a10(S* self, uint32_t v)
{
    uint32_t cur = self->f38;
    self->f38 = ((v << 24) | 0xffffff) & (cur | 0xff000000);
}
}   // namespace f4m_140295a10

// @f4 0x140295a30
namespace f4m_140295a30 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140295a30 {
    uint8_t unknown0[23];
    bool value;
};

// Stores the incoming value into the object's field.
void FUN_140295a30(Owner_140295a30* p, bool value) { p->value = value; }
}   // namespace f4m_140295a30

// @f4 0x140295a40
namespace f4m_140295a40 {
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
    void* unk48;
};

void FUN_140295a40(UnkObject* self, void* value) {
    self->unk48 = value;
}
}   // namespace f4m_140295a40

// @f4 0x140295a50
namespace f4m_140295a50 {
struct S {
    char pad00[0x38];
    uint32_t f38;
};

void FUN_140295a50(S* self, uint32_t v)
{
    uint32_t cur = self->f38;
    self->f38 = (v | 0xff000000) & (cur | 0xffffff);
}
}   // namespace f4m_140295a50

// @f4 0x140295a70
namespace f4m_140295a70 {
struct SimpleListHead { SimpleListHead() : head(0), tail(0) {} void* head; void* tail; };
class TESRegionObjectList : public SimpleListHead { public: TESRegionObjectList(bool owns); virtual ~TESRegionObjectList(); bool ownsObjects; uint32_t count; };
TESRegionObjectList::TESRegionObjectList(bool owns) : ownsObjects(owns), count(0) {}
}   // namespace f4m_140295a70

// @f4 0x140295aa0
namespace f4m_140295aa0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8_Object k8;
};

extern void* DAT_142c6a548[];
void FUN_140295c10();
void FUN_1402961d0(void*);

void FUN_140295aa0(Object* apThis)
{
	apThis->pVtable = DAT_142c6a548;
	FUN_140295c10();
	FUN_1402961d0(&apThis->k8);
}
}   // namespace f4m_140295aa0

// @f4 0x140295ad0
namespace f4m_140295ad0 {
// Appends an item to a singly linked list whose first node is embedded in the owner; the first item fills the
// embedded node, later ones get a 16-byte node from the engine heap. Counts the items added.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t DAT_1438cc980[];   // the engine heap
extern int32_t DAT_1438cce00;     // its initialisation state (2 = ready)

void FUN_141b0f450(void* heap, int32_t* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

struct ListNode140295ad0 {
    ListNode140295ad0(void* item) : item(item), next(0) {}

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*) {}

    void* item;
    ListNode140295ad0* next;
};

struct ListOwner140295ad0 {
    void* unk00;
    ListNode140295ad0 head;
    uint32_t unk18;
    uint32_t count;
};

bool FUN_140295ad0(ListOwner140295ad0* owner, void* item)
{
    if (!item)
        return false;

    ListNode140295ad0* last = &owner->head;
    while (last->next)
        last = last->next;

    if (last->item)
        last->next = new ListNode140295ad0(item);
    else
        last->item = item;
    ++owner->count;
    return true;
}
}   // namespace f4m_140295ad0

// @f4 0x140295b90
namespace f4m_140295b90 {
// An object the list may own; its first virtual function destroys it.
struct ListItem {
    virtual void Destroy(uint32_t flags);
};

// A node of a singly linked list whose first node is stored in place.
struct ItemList {
    void FUN_1402964d0(ListItem* const& item, void* unknown1, void* unknown2);

    ListItem* item;
    ItemList* next;
};

struct ItemOwner {
    bool FUN_140295b90(ListItem* item);

    void* unk00;
    ItemList items;
    bool ownsItems;
    uint32_t count;
};

// Removes the item from the list, destroying it when the list owns its items. Returns whether it was found.
bool ItemOwner::FUN_140295b90(ListItem* item)
{
    if (item) {
        ListItem* target = item;
        for (ItemList* node = &items; node; node = node->next) {
            if (node->item == target) {
                items.FUN_1402964d0(item, 0, 0);
                --count;
                if (ownsItems) {
                    target->Destroy(1);
                }
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140295b90

// @f4 0x140295c10
namespace f4m_140295c10 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

struct TESRegionObject
{
    virtual ~TESRegionObject() {}
};

struct BSSimpleList_TESRegionObject
{
    TESRegionObject* m_item;                  // src: PDB 1.10.155
    BSSimpleList_TESRegionObject* m_pkNext;   // src: PDB 1.10.155
};

struct TESRegionObjectList
{
    void* vftable;                                       // +0
    TESRegionObject* m_item;                             // +8   // src: PDB 1.10.155
    BSSimpleList_TESRegionObject* m_pkNext;             // +0x10 // src: PDB 1.10.155
    bool bOwnsTESRegionObjectMemory;                     // +0x18 // src: PDB 1.10.155
    unsigned int iCount;                                 // +0x1c // src: PDB 1.10.155
};

extern void FUN_140296600(BSSimpleList_TESRegionObject* a, void* b, void* c);
extern void FUN_141b0f2e0(unsigned char* a, void* b, bool c);
extern void FUN_141b0f450(unsigned char* a, unsigned int* b);

// TESRegionObjectList::Clear  // src: PDB 1.10.155
void FUN_140295c10(TESRegionObjectList* self)
{
    TESRegionObject* item = self->m_item;
    if (item != nullptr)
    {
        do
        {
            BSSimpleList_TESRegionObject* next = self->m_pkNext;
            if (next != nullptr)
            {
                self->m_pkNext = next->m_pkNext;
                self->m_item = next->m_item;
                next->m_pkNext = nullptr;
                FUN_140296600(next, nullptr, nullptr);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, next, false);
            }
            else
            {
                self->m_item = nullptr;
            }
            if (self->bOwnsTESRegionObjectMemory && item != nullptr)
                delete item;
            item = self->m_item;
        } while (item != nullptr);
        self->iCount = 0;
    }
    else
    {
        self->iCount = 0;
    }
}
}   // namespace f4m_140295c10

// @f4 0x140295e30
namespace f4m_140295e30 {
class TESLandTexture : public TESForm
{
};

struct Entry;
struct EntryGroup;

struct EntryNode
{
    Entry* item;
    EntryNode* next;

    bool Contains(const Entry* entry) const
    {
        for (const EntryNode* node = this; node; node = node->next)
        {
            if (node->item == entry)
                return true;
        }
        return false;
    }
};

struct Entry
{
    virtual ~Entry();
    virtual void Unk01();
    virtual void* Unk02();

    TESForm* form;      // 08
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    uint64_t unk20;     // 20
    uint64_t unk28;     // 28
    uint64_t unk30;     // 30
    uint64_t unk38;     // 38
    EntryGroup* group;  // 40
};

struct EntryGroupBase
{
    virtual ~EntryGroupBase();
};

struct EntryGroup : public EntryGroupBase, public EntryNode
{
    bool FUN_140295e30(Entry* item, bool includeAll, bool includeLandTextures);
};

// Searches the group and, when asked, the groups of its entries for the given entry.
bool EntryGroup::FUN_140295e30(Entry* item, bool includeAll, bool includeLandTextures)
{
    if (!item)
        return false;
    if (Contains(item))
        return true;
    if (includeAll || includeLandTextures)
    {
        for (const EntryNode* node = this; node && node->item; node = node->next)
        {
            bool search = includeAll;
            if (!search && includeLandTextures && node->item->Unk02() && node->item->form)
                search = dynamic_cast<TESLandTexture*>(node->item->form) != NULL;
            if (search)
            {
                EntryGroup* group = node->item->group;
                if (group->FUN_140295e30(item, includeAll, includeLandTextures))
                    return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140295e30

// @f4 0x140295f30
namespace f4m_140295f30 {
struct List_140295f30;

struct Form_140295f30 {
    uint8_t unk00[0x14];          
    uint32_t formId;              
};

struct Item_140295f30 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual Form_140295f30* unk10() = 0;

    uint8_t unk08Bytes[0x38];     
    List_140295f30* unk40;        
};

struct Object_140295f30 {
    Item_140295f30* item;         
    Object_140295f30* next;        
};

struct List_140295f30 {
    void* unk00;                  
    Object_140295f30 head;         
};

static inline Object_140295f30* HeadFor_140295f30(List_140295f30* list)
{
    if (list == 0)
        return 0;
    return &list->head;
}

void* FUN_140295f30(List_140295f30* list, uint32_t id)
{
    if (id == 0)
        return 0;

    for (Object_140295f30* entry = HeadFor_140295f30(list); entry != 0; entry = entry->next)
    {
        if (entry->item == 0)
            break;

        if (entry->item->unk10() != 0)
        {
            Form_140295f30* form = entry->item->unk10();
            if (form->formId == id)
                return entry->item;
        }

        List_140295f30* context = entry->item->unk40;
        void* result = FUN_140295f30(context, id);
        if (result != 0)
            return result;
    }

    return 0;
}
}   // namespace f4m_140295f30
