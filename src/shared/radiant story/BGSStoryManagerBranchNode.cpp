// Functions of shared/radiant story/BGSStoryManagerBranchNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "shared/IFormFactory.h"

// @f4 0x1407f1170  shared/radiant story/BGSStoryManagerBranchNode.cpp:25
namespace ns_BGSStoryManagerBranchNode_AddChild {
struct T1170Node;

// A list of child nodes.
struct T1170Children {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// A node of the tree: its id at +0x14, its kind at +0x1A, its parent at +0x28, the previous sibling at +0x30 and
// its children at +0x48.
struct T1170Node {
    char unk00[0x14];                  // 00
    uint32_t id;                       // 14
    char unk18[0x02];                  // 18
    uint8_t kind;                      // 1A
    char unk1B[0x0D];                  // 1B
    T1170Node* parent;                 // 28
    T1170Node* previous;               // 30
    char unk38[0x10];                  // 38
    T1170Children children;            // 48
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);  // makes room for an item at an index

// The index of a child in the list, or -1.
__forceinline uint32_t T1170IndexOf(T1170Children* list, T1170Node* child)
{
    uint32_t found = 0xFFFFFFFF;
    const uint32_t size = list->base.size;
    for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
        if (static_cast<T1170Node**>(list->allocator.data)[i] == child) {
            found = i;
        }
    }
    return found;
}

// src: reasoned name (adds a child to a tree node; the real name is not known yet).
// Puts the child at the index (or at the end for -1) unless it is the node itself; when linking, also sets its
// previous sibling, makes it the next one's previous sibling and sets its parent.
void BGSStoryManagerBranchNode_AddChild(T1170Node* parent, T1170Node* apChild, int32_t aiAtIndex, bool abUpdatePointers)
{
    if (parent->kind == apChild->kind && parent->id == apChild->id) {
        return;
    }
    T1170Children* list = &parent->children;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
    if (aiAtIndex == -1) {
        const uint32_t slot = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(T1170Node*));
        if (slot != 0xFFFFFFFF) {
            new (&static_cast<T1170Node**>(list->allocator.data)[slot]) T1170Node*(apChild);
        }
    } else if (BSTArrayBase_InsertUninitialized(&list->base, &functor, list->allocator.data, list->allocator.capacity, aiAtIndex,
                             sizeof(T1170Node*))) {
        new (&static_cast<T1170Node**>(list->allocator.data)[static_cast<uint32_t>(aiAtIndex)]) T1170Node*(apChild);
    }
    if (abUpdatePointers) {
        const uint32_t position = aiAtIndex > -1 ? aiAtIndex : T1170IndexOf(list, apChild);
        apChild->previous = position ? static_cast<T1170Node**>(list->allocator.data)[position - 1] : NULL;
        if (static_cast<int32_t>(position) < static_cast<int32_t>(parent->children.base.size - 1)) {
            static_cast<T1170Node**>(list->allocator.data)[position + 1]->previous = apChild;
        }
        apChild->parent = parent;
    }
}
}   // namespace ns_BGSStoryManagerBranchNode_AddChild

// @f4 0x1407f12a0  shared/radiant story/BGSStoryManagerBranchNode.cpp:47
namespace ns_BGSStoryManagerBranchNode_RemoveChild {
// BSTArray<T, BSTArrayHeapAllocator>, reduced to what RemoveChild needs.  src: RTTI (class names), modding community
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t iIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < size && iIndex == (uint32_t)-1; ++i)
        {
            if (((T*)this->data)[i] == item)
                iIndex = i;
        }
        return iIndex;
    }
    T& operator[](uint32_t index) { return ((T*)this->data)[index]; }

    void RemoveAt(uint32_t index)
    {
        if (size == 1)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class BGSStoryManagerBranchNode;

// src: PC_PDB_2019 (BGSStoryManagerNodeBase, reduced)
class TESConditionItem;
class BGSStoryManagerNodeBase
{
public:
    char treeFormData[0x28];                     // 00 BGSStoryManagerTreeForm
    BGSStoryManagerBranchNode* pParent;          // 28
    BGSStoryManagerNodeBase* pPrevSibling;       // 30
    uint32_t iMaxQuests;                         // 38
    uint32_t iFlags;                             // 3c
    TESConditionItem* Conditions;                            // 40 TESCondition
};

// src: PC_PDB_2019 (BGSStoryManagerBranchNode)
class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase
{
public:
    bool RemoveChild(BGSStoryManagerNodeBase* apChild, bool abUpdatePointers);

    BSTArray<BGSStoryManagerNodeBase*> Children;   // 48
};

// src: PC_PDB_2019 0x1407f12a0
bool BGSStoryManagerBranchNode::RemoveChild(BGSStoryManagerNodeBase* apChild, bool abUpdatePointers)
{
    int iIndex = Children.GetItemIndex(apChild);

    if (iIndex == -1)
        return false;

    if (abUpdatePointers && iIndex < (int)(Children.GetSize() - 1))
    {
        BGSStoryManagerNodeBase* pNext = Children[iIndex + 1];
        if (iIndex == 0)
            pNext->pPrevSibling = 0;
        else
            pNext->pPrevSibling = Children[iIndex - 1];
    }

    Children.RemoveAt(iIndex);
    apChild->pParent = 0;
    return true;
}
}   // namespace ns_BGSStoryManagerBranchNode_RemoveChild

// @f4 0x1407f13a0  shared/radiant story/BGSStoryManagerBranchNode.cpp:82
void BGSStoryManagerNodeBase_ClearData();

void BGSStoryManagerBranchNode_ClearData(void)
{
    BGSStoryManagerNodeBase_ClearData();
    return;
}

// @f4 0x1407f13b0  shared/radiant story/BGSStoryManagerBranchNode.cpp:144
void TESForm_SetInitialized(void*, unsigned char);
void BGSStoryManagerNodeBase_InitItemImpl(void*);

void BGSStoryManagerBranchNode_InitItemImpl(void* apArg1)
{
    BGSStoryManagerNodeBase_InitItemImpl(apArg1);
    TESForm_SetInitialized(apArg1, 1);
}

// @f4 0x1407f13e0  shared/radiant story/BGSStoryManagerBranchNode.cpp:138
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08(void *value);
};

void BGSStoryManagerBranchNode_AcceptVisitor(void *value, VirtualObject *object) {
  object->Unknown08(value);
}

// @f4 0x1407f1400  shared/radiant story/BGSStoryManagerBranchNode.cpp:152
struct Cls {
    uint8_t unk00[0x48];
    void** items;
    uint8_t unk50[0x8];
    uint32_t count;
};

extern "C" uint32_t BGSStoryManagerBranchNode_GetQuestsStarted(Cls* self)
{
    uint32_t total = 0;
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* obj = self->items[i];
            void** vtbl = *reinterpret_cast<void***>(obj);
            typedef uint32_t (__fastcall *Fn)(void*);
            total += reinterpret_cast<Fn>(vtbl[0x270 / 8])(obj);
            ++i;
        } while (i < self->count);
    }
    return total;
}

// @f4 0x1407f1480  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSStoryManagerNodeBase_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1407f14d0  bscore/bstarrayalg.h:220
namespace ns_Find_BGSStoryManagerNodeBase_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSStoryManagerNodeBase_BSTArray(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSStoryManagerNodeBase_BSTArray

// @f4 0x1407f1520  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSStoryManagerBranchNode_116_ctor {
class BGSStoryManagerBranchNode;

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
ConcreteFormFactory<BGSStoryManagerBranchNode, 116>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(116, this);
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerBranchNode_116_ctor

// @f4 0x1407f1550  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSStoryManagerBranchNode_116_dtor {
class BGSStoryManagerBranchNode;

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
ConcreteFormFactory<BGSStoryManagerBranchNode, 116>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(116);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerBranchNode_116_dtor

// @f4 0x1407f15b0
namespace ns_ConcreteFormFactory_BGSStoryManagerBranchNode_116_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_BGSStoryManagerBranchNode_116_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfBGSStoryManagerBranchNode; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfBGSStoryManagerBranchNode(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_BGSStoryManagerBranchNode_116_vftable;
    IFormFactory_UnregisterFormFactory(116);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerBranchNode_116_scalar_deleting_dtor

// @f4 0x1407f1620  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_Add

// @f4 0x1407f1680  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_AddUninitialized {
struct BGSStoryManagerNodeBase;  // BGSStoryManagerNodeBase

// BSTArray<BGSStoryManagerNodeBase*, BSTArrayHeapAllocator>
struct BGSStoryManagerNodeBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSStoryManagerNodeBasePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSStoryManagerNodeBase*));
}
}   // namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407f16c0  shared/formcomponents/TESForm.h:210
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void BGSStoryManagerBranchNode_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void ConcreteFormFactory_BGSStoryManagerBranchNode_116_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 96, 0, 0);
    if (result != 0) {
        BGSStoryManagerBranchNode_ctor(result);
    }
}

// @f4 0x1407f1710  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSStoryManagerBranchNode_116_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSStoryManagerBranchNode;

const ENUM_FORM_ID kSMBN = static_cast<ENUM_FORM_ID>(0x74);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSStoryManagerBranchNode, kSMBN>*)
{
    return kSMBN;
}
}   // namespace ns_ConcreteFormFactory_BGSStoryManagerBranchNode_116_GetFormID

// @f4 0x1407f1720  shared/formcomponents/TESForm.h:215
// An object whose word at 0x08 is read.
struct Word08Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

uint64_t ConcreteFormFactory_BGSStoryManagerBranchNode_116_GetFormName(Word08Holder* object)
{
    return object->unk08;
}

// @f4 0x1407f1730  bscore/BSTArray.inl:745
namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_Insert

// @f4 0x1407f17a0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BGSStoryManagerNodeBase {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_BGSStoryManagerNodeBase(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_BGSStoryManagerNodeBase(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_InsertUninitialized_BGSStoryManagerNodeBase

// @f4 0x1407f17e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_MoveItems {
struct BGSStoryManagerNodeBase;  // BGSStoryManagerNodeBase

// BSTArray<BGSStoryManagerNodeBase*, BSTArrayHeapAllocator>
struct BGSStoryManagerNodeBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSStoryManagerNodeBasePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSStoryManagerNodeBase*));
}
}   // namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407f1810  bscore/BSTArray.inl:1040
void BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x142a6b1f0  shared/radiant story/BGSStoryManagerBranchNode.cpp:19
extern unsigned char sBranchNodeFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sBranchNodeFactory();

void init_sBranchNodeFactory()
{
    IFormFactory_RegisterFormFactory(0x74, sBranchNodeFactory);
    atexit_atonexit(atexit_sBranchNodeFactory);
}
