// Functions of shared/regions/TESRegionObjectList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <new>
#include "shared/ListNode.h"
#include "shared/Member8_Object.h"
#include "types/TESRegionObject.h"
#include "types/TESLandTexture.h"

// @f4 0x140295a70  shared/regions/TESRegionObjectList.cpp:21
struct SimpleListHead { SimpleListHead() : head(0), tail(0) {} void* head; void* tail; };
class TESRegionObjectList : public SimpleListHead { public: TESRegionObjectList(bool owns); virtual ~TESRegionObjectList(); bool ownsObjects; uint32_t count; };
TESRegionObjectList::TESRegionObjectList(bool owns) : ownsObjects(owns), count(0) {}

// @f4 0x140295aa0  shared/regions/TESRegionObjectList.cpp:29
namespace ns_TESRegionObjectList_dtor {
struct TESRegionObjectList;

struct TESRegionObjectList
{
	void** pVtable;
	Member8_Object k8;
};

extern void* TESRegionObjectList_vftable[];
void TESRegionObjectList_Clear();
void BSSimpleList_TESRegionObject_dtor(void*);

void TESRegionObjectList_dtor(TESRegionObjectList* apThis)
{
	apThis->pVtable = TESRegionObjectList_vftable;
	TESRegionObjectList_Clear();
	BSSimpleList_TESRegionObject_dtor(&apThis->k8);
}
}   // namespace ns_TESRegionObjectList_dtor

// @f4 0x140295ad0  shared/regions/TESRegionObjectList.cpp:41
namespace ns_TESRegionObjectList_Add {
class TESRegionObject;
// Appends an item to a singly linked list whose first node is embedded in the owner; the first item fills the
// embedded node, later ones get a 16-byte node from the engine heap. Counts the items added.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t MemoryManager_Instance_cbuffer[];   // the engine heap
extern int32_t MemoryManager_Instance_uiinitFence;     // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, int32_t* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct ListNode {
    ListNode(void* item) : item(item), next(0) {}

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*) {}

    void* item;
    ListNode* next;
};

struct TESRegionObjectList {
    void* unk00;
    ListNode head;
    uint32_t unk18;
    uint32_t iCount;
    bool Add(TESRegionObject* item);
};

bool TESRegionObjectList::Add(TESRegionObject* apObject)
{
    if (!apObject)
        return false;

    ListNode* last = &head;
    while (last->next)
        last = last->next;

    if (last->item)
        last->next = new ListNode(apObject);
    else
        last->item = apObject;
    ++iCount;
    return true;
}
}   // namespace ns_TESRegionObjectList_Add

// @f4 0x140295b90  shared/regions/TESRegionObjectList.cpp:58
// An object the list may own; its first virtual function destroys it.
struct ListItem {
    virtual void Destroy(uint32_t flags);
};

// A node of a singly linked list whose first node is stored in place.
struct ItemList {
    void BSSimpleList_TESRegionObject_Remove(ListItem* const& item, void* unknown1, void* unknown2);

    ListItem* item;
    ItemList* next;
};

struct ItemOwner {
    bool TESRegionObjectList_RemoveTOL(ListItem* item);

    void* unk00;
    ItemList items;
    bool ownsItems;
    uint32_t count;
};

// Removes the item from the list, destroying it when the list owns its items. Returns whether it was found.
bool ItemOwner::TESRegionObjectList_RemoveTOL(ListItem* item)
{
    if (item) {
        ListItem* target = item;
        for (ItemList* node = &items; node; node = node->next) {
            if (node->item == target) {
                items.BSSimpleList_TESRegionObject_Remove(item, 0, 0);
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

// @f4 0x140295c10  shared/regions/TESRegionObjectList.cpp:74
namespace ns_TESRegionObjectList_Clear {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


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
    void Clear();
};

extern void BSSimpleList_TESRegionObject_RemoveAll(BSSimpleList_TESRegionObject* a, void* b, void* c);
extern void MemoryManager_Deallocate(unsigned char* a, void* b, bool c);
extern void MemoryManager_UpdateInitState(unsigned char* a, unsigned int* b);

// TESRegionObjectList::Clear  // src: PDB 1.10.155
void TESRegionObjectList::Clear()
{
    TESRegionObject* item = m_item;
    if (item != nullptr)
    {
        do
        {
            BSSimpleList_TESRegionObject* next = m_pkNext;
            if (next != nullptr)
            {
                m_pkNext = next->m_pkNext;
                m_item = next->m_item;
                next->m_pkNext = nullptr;
                BSSimpleList_TESRegionObject_RemoveAll(next, nullptr, nullptr);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, next, false);
            }
            else
            {
                m_item = nullptr;
            }
            if (bOwnsTESRegionObjectMemory && item != nullptr)
                delete item;
            item = m_item;
        } while (item != nullptr);
        iCount = 0;
    }
    else
    {
        iCount = 0;
    }
}
}   // namespace ns_TESRegionObjectList_Clear

// @f4 0x140295e30  shared/regions/TESRegionObjectList.cpp:190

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
    bool TESRegionObjectList_IsInListTOL(Entry* item, bool includeAll, bool includeLandTextures);
};

// Searches the group and, when asked, the groups of its entries for the given entry.
bool EntryGroup::TESRegionObjectList_IsInListTOL(Entry* item, bool includeAll, bool includeLandTextures)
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
                if (group->TESRegionObjectList_IsInListTOL(item, includeAll, includeLandTextures))
                    return true;
            }
        }
    }
    return false;
}

// @f4 0x140295f30  shared/regions/TESRegionObjectList.cpp:225
namespace ns_TESRegionObjectList_FindByFormID {
struct TESRegionObjectList;

struct Form {
    uint8_t unk00[0x14];
    uint32_t formId;
};

struct TESRegionObject {
    virtual void unk00() = 0;
    virtual void GetID() = 0;
    virtual Form* GetObjectA() = 0;

    uint8_t unk08Bytes[0x38];
    TESRegionObjectList* pChildren;
};

struct Object {
    TESRegionObject* item;
    Object* next;
};

struct TESRegionObjectList {
    void* unk00;
    Object head;
    void* FindByFormID(uint32_t id);
};

static inline Object* HeadFor(TESRegionObjectList* list)
{
    if (list == 0)
        return 0;
    return &list->head;
}

void*TESRegionObjectList::FindByFormID(uint32_t aiID)
{
    if (aiID == 0)
        return 0;

    for (Object* entry = HeadFor(this); entry != 0; entry = entry->next)
    {
        if (entry->item == 0)
            break;

        if (entry->item->GetObjectA() != 0)
        {
            Form* form = entry->item->GetObjectA();
            if (form->formId == aiID)
                return entry->item;
        }

        TESRegionObjectList* context = entry->item->pChildren;
        void* result = context->FindByFormID(aiID);
        if (result != 0)
            return result;
    }

    return 0;
}
}   // namespace ns_TESRegionObjectList_FindByFormID

// @f4 0x1402960c0  shared/regions/TESRegionObjectList.cpp:278
namespace ns_TESRegionObjectList_CheckForZeroRadius {
class TESBoundObject : public TESForm {};

struct TESRegionObjectList;

struct TESRegionObject
{
    void* vtable;
    TESForm* pForm;
    float Data_fDensity;
    uint8_t Data_cCluster;
    uint8_t Data_cMinSlopeDegrees;
    uint8_t Data_cMaxSlopeDegrees;
    uint8_t Data_cObjectFlags;
    uint16_t Data_sParentRadius;
    uint16_t Data_sGenerateNearRadius;
    float Data_fMinimumZ;
    float Data_fMaximumZ;
    float Data_fSinkBase;
    float Data_fSinkVariance;
    float Data_fScaleVariance;
    uint16_t Data_sXAngleVariance;
    uint16_t Data_sYAngleVariance;
    uint16_t Data_sZAngleVariance;
    uint32_t Data_dVertexColor;
    TESRegionObjectList* pChildren;
    TESRegionObject* pParent;
};

struct RegionObjectNode
{
    TESRegionObject* object;
    RegionObjectNode* next;
};

struct TESRegionObjectList
{
    void* vtable;
    RegionObjectNode head;
    TESRegionObject* CheckForZeroRadius(TESRegionObject* parent);
};

TESRegionObject*TESRegionObjectList::CheckForZeroRadius(TESRegionObject* apParent)
{
    const RegionObjectNode* node = this ? &head : 0;
    while (node)
    {
        TESRegionObject* object = node->object;
        if (!object)
            break;

        if (object->pForm && dynamic_cast<TESBoundObject*>(object->pForm))
        {
            if (object->Data_sGenerateNearRadius == 0 ||
                (apParent && apParent->pForm && dynamic_cast<TESBoundObject*>(apParent->pForm) &&
                 object->Data_sParentRadius == 0))
            {
                return object;
            }
        }

        if (object->pChildren)
        {
            TESRegionObject* match = object->pChildren->CheckForZeroRadius(object);
            if (match)
                return match;
        }
        node = node->next;
    }
    return 0;
}
}   // namespace ns_TESRegionObjectList_CheckForZeroRadius

// @f4 0x1402961d0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESRegionObject_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESRegionObject_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESRegionObject_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESRegionObject_dtor

// @f4 0x140296270
namespace ns_BSSimpleList_TESRegionObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESRegionObject_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESRegionObject_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESRegionObject_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESRegionObject_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESRegionObject_scalar_deleting_dtor

// @f4 0x1402962d0
namespace ns_TESRegionObjectList_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the member; its destructor is BSSimpleList_TESRegionObject_dtor.
class Member_BSSimpleList_TESRegionObject_dtor
{
public:
    ~Member_BSSimpleList_TESRegionObject_dtor() throw();

    char data[0x18];
};

// src: RTTI
class TESRegionObjectList
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }

    virtual ~TESRegionObjectList() throw()
    {
        Clear();
    }

    void Clear() throw();
    void* TESRegionObjectList_scalar_deleting_dtor(uint32_t flags);

    Member_BSSimpleList_TESRegionObject_dtor objects;   // 0x08
};

void* TESRegionObjectList::TESRegionObjectList_scalar_deleting_dtor(uint32_t flags)
{
    this->TESRegionObjectList::~TESRegionObjectList();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_TESRegionObjectList_scalar_deleting_dtor

// @f4 0x140296340  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESRegionObject_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_TESRegionObject_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_TESRegionObject_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            node->next = apAllocateFn(value, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_TESRegionObject_AddTail

// @f4 0x140296430  shared/regions/TESRegionObject.h:271
namespace ns_TESRegionObject_IsFormBoundObject {

// The game's own type descriptors: TESBoundObject (the target) and TESForm (the source).
extern "C" const unsigned char TESBoundObject_RTTI_Type_Descriptor[];
extern "C" const unsigned char TESForm_RTTI_Type_Descriptor[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* from,
                               const void* to, int flags);

// Something the game keeps a TESForm pointer in; the function only ever reads the form.
struct TESRegionObject
{
    void* unk0;
    TESForm* pForm;
    bool IsFormBoundObject();
};

// True when the form this holder points at is a TESBoundObject.
bool TESRegionObject::IsFormBoundObject()
{
    TESForm* form = pForm;
    bool found = false;
    if (form) {
        found = RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor,
                             TESBoundObject_RTTI_Type_Descriptor, 0) != nullptr;
    }
    return found;
}
}   // namespace ns_TESRegionObject_IsFormBoundObject

// @f4 0x140296470  shared/regions/TESRegionObject.h:270
namespace ns_TESRegionObject_IsFormLandTexture {

// The game's own type descriptors: TESLandTexture (the target) and TESForm (the source).
extern "C" const unsigned char TESLandTexture_RTTI_Type_Descriptor[];
extern "C" const unsigned char TESForm_RTTI_Type_Descriptor[];
// __RTDynamicCast(void* source, long vfdelta, TypeDescriptor* from, TypeDescriptor* to, int flags)
extern "C" void* RTDynamicCast(void* source, long vfdelta, const void* from,
                               const void* to, int flags);

// Something the game keeps a TESForm pointer in; the function only ever reads the form.
struct TESRegionObject
{
    void* unk0;
    TESForm* pForm;
    bool IsFormLandTexture();
};

// True when the form this holder points at is a TESLandTexture.
bool TESRegionObject::IsFormLandTexture()
{
    TESForm* form = pForm;
    bool found = false;
    if (form) {
        found = RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor,
                             TESLandTexture_RTTI_Type_Descriptor, 0) != nullptr;
    }
    return found;
}
}   // namespace ns_TESRegionObject_IsFormLandTexture

// @f4 0x1402964d0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESRegionObject_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_TESRegionObject_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESRegionObject_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_TESRegionObject_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(node, apArg);
        else
        {
            BSSimpleList_TESRegionObject_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESRegionObject_Remove

// @f4 0x140296600  bscore/BSSimpleList.inl:19
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_TESRegionObject_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_TESRegionObject_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}

// @f4 0x1402966d0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESRegionObject_RemoveHead {
struct ListNode
{
    void* value;
    ListNode* next;
};


typedef void (*DisposeNode)(ListNode* node, void* context);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESRegionObject_RemoveAll(ListNode* node, DisposeNode dispose, void* context);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSSimpleList_TESRegionObject_RemoveHead(ListNode* head, DisposeNode apDeallocateFn, void* apArg)
{
    ListNode* next = head->next;
    if (next)
    {
        head->next = next->next;
        head->value = next->value;
        next->next = 0;
        if (apDeallocateFn)
        {
            return apDeallocateFn(next, apArg);
        }

        BSSimpleList_TESRegionObject_RemoveAll(next, 0, 0);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, next, false);
    }
    head->value = 0;
}
}   // namespace ns_BSSimpleList_TESRegionObject_RemoveHead
