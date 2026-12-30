// Functions of shared/regions/TESRegionGrassObjectList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <string.h>
#include "shared/ListNode.h"
#include "types/TESRegionGrassObject.h"

// @f4 0x140291550  shared/regions/TESRegionGrassObjectList.cpp:23
struct SimpleListHead { SimpleListHead() : head(0), tail(0) {} void* head; void* tail; };
class TESRegionGrassObjectList : public SimpleListHead { public: TESRegionGrassObjectList(bool owns); virtual ~TESRegionGrassObjectList(); bool ownsObjects; uint32_t count; };
TESRegionGrassObjectList::TESRegionGrassObjectList(bool owns) : ownsObjects(owns), count(0) {}

// @f4 0x140291580  shared/regions/TESRegionGrassObjectList.cpp:31
namespace ns_TESRegionGrassObjectList_dtor {
// Fallout4.exe 1.10.163 x64: TESRegionGrassObjectList::~TESRegionGrassObjectList (src: PDB 1.10.155)
// Located at 0x140291580, 38 bytes.
extern const unsigned char TESRegionGrassObjectList_vftable[];

extern void TESRegionGrassObjectList_Clear(void* this_);
extern void BSSimpleList_TESRegionGrassObject_dtor(void* this_);

void TESRegionGrassObjectList_dtor(void* this_) {
    // this->__vftable = (TESRegionGrassObjectList_vtbl *)&TESRegionGrassObjectList::`vftable';
    *(void**)this_ = (void*)TESRegionGrassObjectList_vftable;
    // TESRegionGrassObjectList::Clear(this);
    TESRegionGrassObjectList_Clear(this_);
    // BSSimpleList<TESRegionGrassObject *>::~BSSimpleList(&this->BSSimpleList<TESRegionGrassObject *>);
    // tail call: jumps directly to the base destructor
    BSSimpleList_TESRegionGrassObject_dtor((char*)this_ + 8);
}
}   // namespace ns_TESRegionGrassObjectList_dtor

// @f4 0x1402915b0  shared/regions/TESRegionGrassObjectList.cpp:43
void TESRegionGrassObjectList_AddTailSimple();

uint8_t TESRegionGrassObjectList_Add(int64_t self,int64_t apObject)

{

  int64_t *destination1;

  if (apObject != 0) {

    destination1 = (int64_t *)(self + 8);

    while( true ) {

      if (destination1 == (int64_t *)0x0) {

        TESRegionGrassObjectList_AddTailSimple();

        return static_cast<uint8_t>(1);

      }

      if (*destination1 == apObject) break;

      destination1 = (int64_t *)destination1[1];

    }

  }

  return static_cast<uint8_t>(0);

}

// @f4 0x1402915f0  shared/regions/TESRegionGrassObjectList.cpp:59
namespace ns_TESRegionGrassObjectList_AddTailSimple {
class TESRegionGrassObject;
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Node {void* object;Node* next;Node(void* value):object(value),next(0){}};
struct TESRegionGrassObjectList {void* field0;Node head;int field18;unsigned int count;void TESRegionGrassObjectList_AddTailSimple(void*);};
void TESRegionGrassObjectList::TESRegionGrassObjectList_AddTailSimple(void* apObject){if(apObject){Node* tail=&head;while(tail->next)tail=tail->next;if(tail->object){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);void* storage=MemoryManager_Instance_cbuffer.Allocate(sizeof(Node),0,false);Node* node=storage?new(storage)Node(apObject):0;tail->next=node;}else tail->object=apObject;}++count;}
}   // namespace ns_TESRegionGrassObjectList_AddTailSimple

// @f4 0x1402916c0  shared/regions/TESRegionGrassObjectList.cpp:70
namespace ns_TESRegionGrassObjectList_RemoveTOL_TESRegionGrassObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager &GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
  void Deallocate(void *mem, bool alignmentRequired) throw();

protected:
  static void UpdateInitState(char *storage, unsigned *state) throw();
};

class TESForm {
public:
  virtual ~TESForm();
  char formFields[0xc];
  unsigned formID;
};

class TESRegionGrassObject {
public:
  virtual ~TESRegionGrassObject();
  virtual void GetID();
  virtual TESForm *GetObject() const;
  virtual TESForm *GetParent() const;
};

template <> class BSSimpleList<TESRegionGrassObject *> {
public:
  TESRegionGrassObject *m_item;
  BSSimpleList<TESRegionGrassObject *> *m_pkNext;
  ~BSSimpleList() throw() { RemoveAll(0, 0); }
  static void operator delete(void *mem) {
    MemoryManager::GetSingleton().Deallocate(mem, false);
  }
  void RemoveAll(void (*apDeallocateFn)(BSSimpleList<TESRegionGrassObject *> *, void *),
                 void *apArg) throw();
  __forceinline void Remove(TESRegionGrassObject *const &item) {
    if (!m_pkNext && !m_item)
      return;
    BSSimpleList *node = this;
    BSSimpleList *prev = this;
    for (; node; node = node->m_pkNext) {
      if (node->m_item == item) {
        if (node == this) {
          if (m_pkNext) {
            BSSimpleList *next = m_pkNext;
            m_pkNext = next->m_pkNext;
            m_item = next->m_item;
            next->m_pkNext = 0;
            delete next;
          } else
            m_item = 0;
        } else {
          prev->m_pkNext = node->m_pkNext;
          node->m_pkNext = 0;
          delete node;
        }
        return;
      }
      prev = node;
    }
  }
};

class TESRegionGrassObjectList : public BSSimpleList<TESRegionGrassObject *> {
public:
  virtual ~TESRegionGrassObjectList();
  bool bOwnsTESRegionGrassObjectMemory;
  unsigned iCount;
  TESRegionGrassObject *Find(unsigned aiFind, int aiParentFind) throw();
  bool RemoveTOL(TESRegionGrassObject *apObject);
};

// src: PC_PDB_2019 0x1402916c0
bool TESRegionGrassObjectList::RemoveTOL(TESRegionGrassObject *apObject) {
  if (!apObject)
    return false;
  if (apObject->GetObject()) {
    TESRegionGrassObject *pFound =
        Find(apObject->GetObject()->formID,
             apObject->GetParent() ? apObject->GetParent()->formID : -1);
    if (pFound) {
      Remove(pFound);
      --iCount;
      if (bOwnsTESRegionGrassObjectMemory)
        delete pFound;
      return true;
    }
  }
  return false;
}
}   // namespace ns_TESRegionGrassObjectList_RemoveTOL_TESRegionGrassObject

// @f4 0x140291870  shared/regions/TESRegionGrassObjectList.cpp:96
namespace ns_TESRegionGrassObjectList_RemoveTOL_uint {
extern "C" void* TESRegionGrassObjectList_Find(void* param);
extern "C" void TESRegionGrassObjectList_RemoveTOL_TESRegionGrassObject(void* param, void* param2);

void TESRegionGrassObjectList_RemoveTOL_uint(void* param)
{
    void* result = TESRegionGrassObjectList_Find(param);
    TESRegionGrassObjectList_RemoveTOL_TESRegionGrassObject(param, result);
}
}   // namespace ns_TESRegionGrassObjectList_RemoveTOL_uint

// @f4 0x1402918a0  shared/regions/TESRegionGrassObjectList.cpp:103
namespace ns_TESRegionGrassObjectList_Clear {
// TESRegionGrassObjectList_Clear: empties a queue: pops each item in turn (the next node's item becomes the front, the node is handed
// to BSSimpleList_TESRegionGrassObject_RemoveAll and given back to the heap) and deletes the popped item when the queue owns its items; the count
// is 0 afterwards. The queue, its nodes and items are private stand-ins in own words; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;   // the main heap
extern int32_t MemoryManager_Instance_uiinitFence;         // its initialization state
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);   // initializes the heap

inline void FreeMemory(void* pointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(pointer, false);
}


struct QueueNode
{
    void BSSimpleList_TESRegionGrassObject_RemoveAll(void* first, void* second);

    TESRegionGrassObject* item;
    QueueNode* next;
};

struct TESRegionGrassObjectList
{
    void TESRegionGrassObjectList_Clear();

    // Moves the next node's item to the front and lets go of the node.
    void PopFront()
    {
        QueueNode* node = nodes;
        if (node)
        {
            nodes = node->next;
            m_item = node->item;
            node->next = 0;
            node->BSSimpleList_TESRegionGrassObject_RemoveAll(0, 0);
            FreeMemory(node);
        }
        else
        {
            m_item = 0;
        }
    }

    uint8_t unknown00[0x8];
    TESRegionGrassObject* m_item;
    QueueNode* nodes;
    bool bOwnsTESRegionGrassObjectMemory;
    uint8_t unknown19[0x3];
    uint32_t iCount;
};

void TESRegionGrassObjectList::TESRegionGrassObjectList_Clear()
{
    TESRegionGrassObject* item = m_item;
    while (item)
    {
        PopFront();
        if (bOwnsTESRegionGrassObjectMemory)
            delete item;
        item = m_item;
    }
    iCount = 0;
}
}   // namespace ns_TESRegionGrassObjectList_Clear

// @f4 0x140291990  shared/regions/TESRegionGrassObjectList.cpp:132
namespace ns_TESRegionGrassObjectList_Find {
// Reference: saved FNV tesregiongrassobjectlist.cpp required/optional ID lookup. Target node/object class identities unknown; x64 layouts inferred from saved assembly.
struct Identified {void* field0;void* field8;unsigned field10;int id;};
struct TESRegionGrassObject {virtual void slot0();virtual void GetID();virtual Identified* First();virtual Identified* Second();};
struct Node {TESRegionGrassObject* object;Node* next;TESRegionGrassObject*& Get(){return object;}Node* Next(){return next;}};
struct TESRegionGrassObjectList {void* field0;Node head;TESRegionGrassObject* TESRegionGrassObjectList_Find(int,int);};
TESRegionGrassObject* TESRegionGrassObjectList::TESRegionGrassObjectList_Find(int aiFind,int aiParentFind){Node* it=this!=0?&head:0;TESRegionGrassObject* result=0;while(it!=0 && it->Get()!=0){TESRegionGrassObject* object=it->Get();if(object->First()->id==aiFind && ((aiParentFind>=0 && object->Second()!=0 && object->Second()->id==aiParentFind)||(aiParentFind<0 && object->Second()==0))){result=object;break;}it=it->Next();}return result;}
}   // namespace ns_TESRegionGrassObjectList_Find

// @f4 0x140291a40  shared/regions/TESRegionGrassObjectList.cpp:161
namespace ns_TESRegionGrassObjectList_Copy {

// src: Reasoned name for the list's node type.
typedef BSSimpleList<TESRegionGrassObject*> GrassObjectNode;

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;


// src: PC_PDB_2019 class layout and members.
class TESRegionGrassObjectList : public GrassObjectNode {
public:
    explicit TESRegionGrassObjectList(bool ownsObjectMemory)
        : GrassObjectNode([]() -> GrassObjectNode {
              GrassObjectNode head = {nullptr, nullptr};
              return head;
          }()),
          iCount(0)
    {
        bOwnsTESRegionGrassObjectMemory = ownsObjectMemory;
    }

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);

    virtual ~TESRegionGrassObjectList();
    void AddTailSimple(TESRegionGrassObject* grassObject);
    TESRegionGrassObjectList* Copy(TESRegionGrassObjectList* apCopyInto);

private:
    // src: Reasoned name for locating the node that holds an object.
    const GrassObjectNode* FindNode(TESRegionGrassObject* grassObject) const
    {
        const GrassObjectNode* node = this;
        while (node && node->m_item != grassObject) {
            node = node->m_pkNext;
        }
        return node;
    }

    bool bOwnsTESRegionGrassObjectMemory;
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140291a40
TESRegionGrassObjectList* TESRegionGrassObjectList::Copy(TESRegionGrassObjectList* apCopyInto)
{
    GrassObjectNode* node = this;
    TESRegionGrassObjectList* destination =
        apCopyInto ? apCopyInto : new TESRegionGrassObjectList(bOwnsTESRegionGrassObjectMemory);

    for (; node; node = node->m_pkNext) {
        TESRegionGrassObject* const& grassObject = node->m_item;
        if (!grassObject) {
            break;
        }

        if (destination->bOwnsTESRegionGrassObjectMemory) {
            TESRegionGrassObject* copy = grassObject->Copy(nullptr);
            if (copy && !destination->FindNode(copy)) {
                destination->AddTailSimple(copy);
            } else {
                delete copy;
            }
        } else if (!destination->FindNode(grassObject)) {
            destination->AddTailSimple(grassObject);
        }
    }
    return destination;
}
}   // namespace ns_TESRegionGrassObjectList_Copy

// @f4 0x140291b70  shared/regions/TESRegionGrassObjectList.cpp:189
namespace ns_TESRegionGrassObjectList_MergeLists {
struct Sample;
struct SampleData;

struct TESRegionGrassObject
{
    virtual void Destroy(uint32_t flags);
    virtual void Reset();
    virtual SampleData* GetData();
    virtual bool IsReady() const;
    virtual uint32_t GetSampleCount() const;
    virtual Sample* GetSample(uint32_t index);
};

template <class T>
struct ListNode
{
    T* value;
    ListNode* next;
};

struct SampleSources
{
    uint64_t listState;
    ListNode<TESRegionGrassObject> providers;
};

struct TESRegionGrassObjectList
{
    uint64_t listState;
    ListNode<Sample> samples;

    void TESRegionGrassObjectList_MergeLists(float lower, SampleSources* source, float upper);
};

void TESRegionGrassObjectList_AddTailSimple(TESRegionGrassObjectList* set, Sample* sample);

template <class T>
bool Contains(const ListNode<T>* node, T* value)
{
    while (node)
    {
        if (node->value == value)
            return true;
        node = node->next;
    }
    return false;
}

void TESRegionGrassObjectList::TESRegionGrassObjectList_MergeLists(float afPriority, SampleSources* apOtherList, float afOtherPriority)
{
    if (afPriority > 1.0f)
        afPriority *= 0.01f;
    if (afOtherPriority > 1.0f)
        afOtherPriority *= 0.01f;

    if (!apOtherList || !(afPriority >= 0.0f) || afPriority > 1.0f || !(afOtherPriority >= 0.0f) || afOtherPriority > 1.0f)
        return;

    ListNode<TESRegionGrassObject>* node = &apOtherList->providers;
    while (node)
    {
        TESRegionGrassObject* provider = node->value;
        if (!provider)
            break;
        if (provider->GetData())
        {
            Sample* sample = node->value->GetSample(0);
            if (sample && !Contains(&samples, sample))
                TESRegionGrassObjectList_AddTailSimple(this, sample);
        }
        node = node->next;
    }
}
}   // namespace ns_TESRegionGrassObjectList_MergeLists

// @f4 0x140291c50  bscore/BSSimpleList.inl:40
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESRegionGrassObject_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESRegionGrassObject_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}

// @f4 0x140291cf0
namespace ns_BSSimpleList_TESRegionGrassObject_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESRegionGrassObject_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESRegionGrassObject_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESRegionGrassObject_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESRegionGrassObject_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESRegionGrassObject_scalar_deleting_dtor

// @f4 0x140291d50
namespace ns_TESRegionGrassObjectList_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct TESRegionGrassObjectList
{
	void** pVtable;
	Member8 k8;
};
extern void* TESRegionGrassObjectList_vftable[];
void TESRegionGrassObjectList_Clear(TESRegionGrassObjectList* apThis);
void BSSimpleList_TESRegionGrassObject_dtor(void* apThis);

TESRegionGrassObjectList* TESRegionGrassObjectList_scalar_deleting_dtor(TESRegionGrassObjectList* apThis, unsigned int auiFlags)
{
	apThis->pVtable = TESRegionGrassObjectList_vftable;
	TESRegionGrassObjectList_Clear(apThis);
	BSSimpleList_TESRegionGrassObject_dtor(&apThis->k8);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_TESRegionGrassObjectList_scalar_deleting_dtor

// @f4 0x140291dc0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESRegionGrassObject_AddTail {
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

    void BSSimpleList_TESRegionGrassObject_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_TESRegionGrassObject_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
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
}   // namespace ns_BSSimpleList_TESRegionGrassObject_AddTail

// @f4 0x140291ef0  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESRegionGrassObject_Remove {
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

void BSSimpleList_TESRegionGrassObject_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESRegionGrassObject_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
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
                BSSimpleList_TESRegionGrassObject_RemoveAll(second, 0);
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
            BSSimpleList_TESRegionGrassObject_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESRegionGrassObject_Remove

// @f4 0x140292020  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESRegionGrassObject_RemoveAll {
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

void BSSimpleList_TESRegionGrassObject_RemoveAll(void** self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self[1], apArg);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_TESRegionGrassObject_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_TESRegionGrassObject_RemoveAll

// @f4 0x1402920f0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESRegionGrassObject_RemoveHead {
struct Node { void* f0; Node* f8; };
struct List { void* f0; Node* f8; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSSimpleList_TESRegionGrassObject_RemoveAll(Node* node, int a2, int a3);
// Unlinks the head node, invoking the callback or else destroying and caching it.
void BSSimpleList_TESRegionGrassObject_RemoveHead(List* list, void (*apDeallocateFn)(Node*, void*), void* apArg)
{
    Node* node = list->f8;
    if (node) {
        list->f8 = node->f8;
        list->f0 = node->f0;
        node->f8 = 0;
        if (apDeallocateFn) {
            apDeallocateFn(node, apArg);
            return;
        }
        BSSimpleList_TESRegionGrassObject_RemoveAll(node, 0, 0);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
    } else {
        list->f0 = 0;
    }
}
}   // namespace ns_BSSimpleList_TESRegionGrassObject_RemoveHead
