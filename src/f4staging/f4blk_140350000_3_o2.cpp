// src/f4staging/f4blk_140350000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "NiExtraData.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140353060
namespace f4m_140353060 {
class TESForm {
public:
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

struct FormScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class FormTable;

void FUN_140354c50(FormScrapArray* list, TESForm* form);
void FUN_140030c80(FormTable* table, uint32_t formID, void* value);

extern FormTable* DAT_1458ced70;

struct FormVisitor {
    FormScrapArray* list;
    void* value;

    int FUN_140353060(TESForm* form);
};

// Collects forms of type 0x11 into the scratch list, files them in the table and clears the list again.
int FormVisitor::FUN_140353060(TESForm* form)
{
    if (form && form->formType == 0x11) {
        FUN_140354c50(list, form);
        FUN_140030c80(DAT_1458ced70, form->formID, value);
        list->Clear();
    }
    return 1;
}
}   // namespace f4m_140353060

// @f4 0x1403533b0
namespace f4m_1403533b0 {
// Looks up/inserts a key using the seed stored in the holder object.
bool FUN_14034e070(void* key, unsigned int seed);

// +0x14 dword is the only field this function reads.
struct Inner_1403533b0
{
    void* unk00;          // +0x00
    void* unk08;          // +0x08
    unsigned int unk10;   // +0x10
    unsigned int seed14;  // +0x14
};

// Holds a pointer to the inner object.
struct Holder_1403533b0
{
    Inner_1403533b0* inner; // +0x00
};

// Container view: a result slot and the holder.
struct Self_1403533b0
{
    void** dst;                  // +0x00
    Holder_1403533b0* holder;    // +0x08
};

int FUN_1403533b0(Self_1403533b0* self, void* key)
{
    unsigned int seed = self->holder->inner->seed14;
    bool ok = FUN_14034e070(key, seed);

    self->dst[0] = ok ? key : 0;
    return self->dst[0] == 0;
}
}   // namespace f4m_1403533b0

// @f4 0x140353430
namespace f4m_140353430 {
struct SubgraphIdentifier;  // src: PC_PDB_2019 0x14035af70

// src: PC_PDB_2019 0x14035af70
template <class Key, class Value, class Entry, class Allocator, int Capacity, int Policy>
struct BSTBTreePolicy
{
    bool SetAtIfNotPresentImpl(const Key& key, const Value& value);
};

template <class Value>
struct BSTScrapSet
{
    struct Entry;
};

struct BSTObjectArenaScrapAlloc;

typedef BSTBTreePolicy<SubgraphIdentifier, SubgraphIdentifier,
                       BSTScrapSet<SubgraphIdentifier>::Entry, BSTObjectArenaScrapAlloc, 128, 0>
    SubgraphIdentifierTree;  // src: reasoned name for the insertion target

struct SubgraphInsertionCapture  // src: reasoned name for the lambda captures
{
    bool* insertedAny;
    SubgraphIdentifierTree* identifiers;
};

// src: PC_PDB_2019 0x140353430
int FUN_140353430(const SubgraphInsertionCapture& captures, const SubgraphIdentifier& arIdentifier)
{
    *captures.insertedAny =
        captures.identifiers->SetAtIfNotPresentImpl(arIdentifier, arIdentifier) || *captures.insertedAny;
    return 1;
}
}   // namespace f4m_140353430

// @f4 0x140353490
namespace f4m_140353490 {
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis(); // +0x08
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* IsFadeNode(); // +0x30

    long refCount; // +0x08
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk10[0x128 - 0x10];
    NiAVObject** children; // 0x128
    uint16_t capacity;     // 0x130
    uint16_t count;        // 0x132

    template <class Func>
    inline int ForEachChild(const Func& func)
    {
        int status = 1;
        for (uint32_t i = 0; status == 1 && i < count; ++i)
        {
            NiAVObject* child = children[i];
            if (child)
            {
                status = func(child);
            }
        }
        return status;
    }
};

struct NiPointerNode
{
    NiNode* ptr;

    void Assign(NiNode* next)
    {
        NiNode* old = ptr;
        if (old != next)
        {
            if (next)
            {
                _InterlockedIncrement(&next->refCount);
            }
            ptr = next;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
            {
                old->DeleteThis();
            }
        }
    }
};

struct FindFadeNodeFunctor
{
    NiPointerNode* outNode;

    int FUN_140353490(NiNode* apNode) const;
};

int FindFadeNodeFunctor::FUN_140353490(NiNode* apNode) const
{
    if (apNode)
    {
        bool hasFadeNodeChild = false;
        apNode->ForEachChild([&hasFadeNodeChild](NiAVObject* child) -> int
        {
            if (child->IsFadeNode())
            {
                hasFadeNodeChild = true;
                return 0;
            }
            return 1;
        });
        if (hasFadeNodeChild)
        {
            return 0;
        }
    }
    outNode->Assign(apNode);
    return 1;
}
}   // namespace f4m_140353490

// @f4 0x140353570
namespace f4m_140353570 {
// src: reasoned — stops iteration when the object's virtual query finds a
// value.
uint32_t StopWhenObjectHasValue(bool **found, void *object) {
  typedef void *(*Query)(void *);
  Query *methods = *static_cast<Query **>(object);
  if (methods[6](object)) {
    **found = true;
    return 0;
  }
  return 1;
}
}   // namespace f4m_140353570

// @f4 0x1403537c0
namespace f4m_1403537c0 {
// src: PDB 1.10.155  vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.
extern const unsigned char DAT_142c49db8[];

// src: PDB 1.10.155  BGSEquipSlot::UsesSlot.
extern bool FUN_1405641b0(void* aSlot, const void* aOtherSlot, bool aCheckBoth);

// Component of a form that exposes the equip slot.  src: PDB 1.10.155
struct EquipSlotComponent
{
    virtual void unused0() {}
    virtual void unused1() {}
    virtual void unused2() {}
    virtual void unused3() {}
    virtual void unused4() {}
    virtual void unused5() {}
    virtual void unused6() {}
    virtual void* getEquipSlot(__int64 aDefault) { return nullptr; }
};

// Layout of the form as used by this predicate.  src: PDB 1.10.155
struct TestedForm
{
    char reserved0[0xF0];
    EquipSlotComponent equipSlot;       // +0xF0
    char reserved1[0x1E8];
    void* matchedDestructor;            // +0x2E0
};

// The array whose elements are TESForm pointers.  src: PDB 1.10.155
struct FormArray
{
    void* allocatorData;                // +0x00
    void** elements;                    // +0x08
    uint32_t capacity;                  // +0x10
    char reserved[0x4];
    BSTArrayBase base;                  // +0x18
};

// The array allocator functor passed by reference to AddUninitialized.  src: PDB 1.10.155
struct AllocatorFunctor
{
    const void* vftable;
    FormArray* allocator;
};

// Captures of the predicate lambda.  src: PDB 1.10.155
struct PredicateCaptures
{
    void** matchedFormDestructor;       // +0x00
    void** sourceFilesElements;         // +0x08
    TestedForm** foundForm;             // +0x10
    FormArray** targetArray;            // +0x18
    TestedForm** firstMismatch;         // +0x20
};

// <lambda_17f8f1b3d0dcfa383457c266680a240b>::operator()  // src: PDB 1.10.155
int FUN_1403537c0(PredicateCaptures* self, TestedForm* apForm)
{
    void* expectedDestructor = *self->matchedFormDestructor;
    if (apForm->matchedDestructor == expectedDestructor)
    {
        void* equipSlot = apForm->equipSlot.getEquipSlot(0);
        void* sourceElements = *self->sourceFilesElements;
        if (sourceElements == nullptr ||
            (equipSlot != nullptr && FUN_1405641b0(equipSlot, sourceElements, true)))
        {
            *self->foundForm = apForm;
            FormArray* array = *self->targetArray;
            if (array != nullptr)
            {
                uint32_t count = array->capacity;
                AllocatorFunctor functor;
                functor.vftable = DAT_142c49db8;
                functor.allocator = array;
                uint32_t index = array->base.AddUninitialized(
                    reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), count, 8);
                if (index != (uint32_t)-1)
                {
                    void** destination = array->elements + index;
                    if (destination != nullptr)
                        *destination = apForm;
                }
            }
        }
        else
        {
            if (*self->firstMismatch == nullptr)
                *self->firstMismatch = apForm;
        }
    }
    return *self->foundForm == nullptr || *self->targetArray != nullptr;
}
}   // namespace f4m_1403537c0

// @f4 0x1403538e0
namespace f4m_1403538e0 {
namespace BSContainer
{
// src: PDB 1.10.155
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
};
}

namespace BSVisit
{
// src: PDB 1.10.155
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
};
}

// NiObjectNET: base class of scene-graph objects holding extra data  // src: PC_PDB_2019
class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arName) const;   // 0x141b97a10
};

// NiAVObject: scene-graph object  // src: PC_PDB_2019
class NiAVObject : public NiObjectNET
{
};

typedef BSTSmartPointer<::BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> ConnectPointParentPtr;

// <lambda_29ed50abf55c93a13eeecc69e36f3717>::operator()  // src: PC_PDB_2019 0x1403539d0
BSContainer::ForEachResult FUN_1403539d0(const void* apFunctor, const ConnectPointParentPtr* apParent);

// Extra-data key for connect-point parents ("CPA")  // src: reasoned
extern BSFixedString DAT_146542bc0;

namespace BSConnectPoint
{
// BSConnectPoint::Parents: connect-point parent array stored as NiExtraData  // src: PC_PDB_2019
class Parents : public NiExtraData
{
public:
    BSTArray<ConnectPointParentPtr, BSTArrayHeapAllocator> kParents;   // 0x18
};

// Visits every connect-point parent attached to apNode using a local copy of the functor.  // src: PC_PDB_2019 0x140356380
template <class Functor>
bool ForEachParent(NiAVObject* apNode, const Functor& arFunctor)
{
    if (apNode != nullptr)
    {
        Parents* pParents = static_cast<Parents*>(apNode->GetExtraData(DAT_146542bc0));
        if (pParents != nullptr)
        {
            Functor kFunctor = arFunctor;
            ConnectPointParentPtr* pParent;
            if (pParents->kParents.size == 0)
                pParent = nullptr;
            else
                pParent = static_cast<ConnectPointParentPtr*>(pParents->kParents.data);
            ConnectPointParentPtr* pParentEnd;
            if (pParents->kParents.size == 0)
                pParentEnd = nullptr;
            else
                pParentEnd = static_cast<ConnectPointParentPtr*>(pParents->kParents.data) + pParents->kParents.size;
            for (; pParent != pParentEnd; ++pParent)
            {
                if (FUN_1403539d0(&kFunctor, pParent) != BSContainer::kContinue)
                    break;
            }
            return true;
        }
    }
    return false;
}
}

// src: PC_PDB_2019 0x1403538e0
class lambda_d3dcc05097b6353b366b2e9bbaa480d5
{
public:
    BSVisit::BSVisitControl operator()(NiAVObject* apNode) const;

    bool* pbFound;          // 0x00
    NiPoint3* pkPosition;   // 0x08
    NiMatrix3* pkRotation;  // 0x10
};

// Visits a weapon-model node and scans its connect-point parents for the shell-casing parent.  // src: PC_PDB_2019 0x1403538e0
BSVisit::BSVisitControl lambda_d3dcc05097b6353b366b2e9bbaa480d5::operator()(NiAVObject* apNode) const
{
    if (apNode != nullptr)
    {
        // Q14: capture &apNode and the three outer closure pointers in a C++11 lambda matching
        // <lambda_29ed50abf55c93a13eeecc69e36f3717>'s layout so &apNode stays live in r15 across GetExtraData.
        bool* pbIsFound = pbFound;
        NiPoint3* pkOutPosition = pkPosition;
        NiMatrix3* pkOutRotation = pkRotation;
        BSConnectPoint::ForEachParent(
            apNode,
            [&apNode, pbIsFound, pkOutPosition, pkOutRotation](const ConnectPointParentPtr&) -> BSContainer::ForEachResult
            {
                return BSContainer::kContinue;
            });
    }
    return *pbFound ? BSVisit::kStop : BSVisit::kContinue;
}
}   // namespace f4m_1403538e0

// @f4 0x140353c00
namespace f4m_140353c00 {
struct IndexQueryCapture {
  int32_t *result;
  void *owner;
  void *context;
};
extern void FUN_140355610(void *owner, const void *key,
                          const IndexQueryCapture *capture);
// src: reasoned — runs an indexed lookup with a not-found sentinel and captured
// context.
int32_t FindIndexWithContext(void *owner, const void *key, void *context) {
  int32_t result = -1;
  IndexQueryCapture capture = {&result, owner, context};
  FUN_140355610(owner, key, &capture);
  return result;
}
}   // namespace f4m_140353c00

// @f4 0x140353c60
namespace f4m_140353c60 {
// src: reasoned name. Search step over an owner's 0xa0-byte entries: when the entry at index has the wanted key the
// index is the result, otherwise a nested search starting at that entry (FUN_140355610) fills it (-1 if none).
// Returns true to keep searching while nothing was found.

struct SearchEntry
{
    char unk00[0x90];
    void* key;             // 90
    char unk98[0xa0 - 0x98];
};

struct SearchOwner
{
    char unk000[0x148];
    SearchEntry* entries;  // 148
};

struct NestedSearchArgs
{
    int32_t* result;
    SearchOwner* owner;
    void* const* key;
};

void FUN_140355610(SearchOwner* owner, int32_t index, NestedSearchArgs* args);

struct FindKeyedEntryFunctor
{
    int32_t* result;
    SearchOwner* owner;
    void* const* key;

    bool operator()(void* unused, int32_t index);
};

bool FindKeyedEntryFunctor::operator()(void* unused, int32_t index)
{
    if (owner->entries[index].key != *key) {
        int32_t found = -1;
        NestedSearchArgs args = { &found, owner, key };
        FUN_140355610(owner, index, &args);
        index = found;
    }
    *result = index;
    return *result < 0;
}
}   // namespace f4m_140353c60

// @f4 0x140353cf0
namespace f4m_140353cf0 {
struct Obj { void* f0; };
uint16_t FUN_140568ff0(void* b, int kind);
void FUN_14003fa90(void* slot, void* b);
// Forwards b to the slot when its kind query returns a valid token.
int FUN_140353cf0(Obj* a, void* b)
{
    if (b) {
        uint16_t r = FUN_140568ff0(b, 6);
        if (r != 0xffff)
            FUN_14003fa90(a->f0, b);
    }
    return 1;
}
}   // namespace f4m_140353cf0

// @f4 0x140353d50
namespace f4m_140353d50 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140353d50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140353d50

// @f4 0x140353dd0
namespace f4m_140353dd0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140353dd0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140353dd0

// @f4 0x140353e50
namespace f4m_140353e50 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140353e50(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140353e50

// @f4 0x140353ee0
namespace f4m_140353ee0 {
struct Dispatch
{
    void** unknown000;
    void** unknown008;
};

struct Source
{
    uint8_t unknown000[0xc2];
    uint8_t unknown0c2;
};

struct Entry
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

typedef void (*Handler)(void*, Entry*, void*, void*);

extern Handler DAT_1436e64c0[];

int FUN_140353ee0(Dispatch* object, Source* source, Entry* entry, void* context)
{
    if (source != NULL)
    {
        uint8_t flag = source->unknown0c2;
        if (flag != 0)
        {
            if (flag != 0x2b)
                return 1;
        }
    }

    uint32_t kind = entry->unknown008 & 0x7ff;
    if (kind >= 0x5f)
        return 1;

    uint64_t index = kind;
    Handler handler = DAT_1436e64c0[index * 6];
    if (handler == NULL)
        return 1;

    handler(*object->unknown000, entry, *object->unknown008, context);
    return 1;
}
}   // namespace f4m_140353ee0

// @f4 0x140353f90
namespace f4m_140353f90 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140353f90(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140353f90

// @f4 0x140353fb0
namespace f4m_140353fb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140353fb0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140353fb0
