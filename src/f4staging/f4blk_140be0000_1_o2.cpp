// src/f4staging/f4blk_140be0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x140be10d0
namespace f4m_140be10d0 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
};

template<class T, class Handle> class BSPointerHandle {
    Handle handle;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class VatsEffectTarget;
template<class T> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(0) {}
};

namespace VATSMenuPrivate {
struct PotentialVATSTarget {
    ObjectRefHandle targetHandle;
    size_t queryHandle;
    BSTSmartPointer<VatsEffectTarget> effectTarget;
    float distance;
    bool selected;

    PotentialVATSTarget(const ObjectRefHandle& target, float range)
        : targetHandle(target), queryHandle(size_t(-1)), distance(range), selected(false) {}
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<> template<>
// src: PC_PDB_2019 0x140be10d0
void BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator>::ConstructItems<ObjectRefHandle, float>(
    unsigned aiStartIndex, unsigned aiCount, ObjectRefHandle aP0, float aP1)
{
    typedef VATSMenuPrivate::PotentialVATSTarget Target;
    Target* next = static_cast<Target*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Target(aP0, aP1);
}
}   // namespace f4m_140be10d0

// @f4 0x140be1300
namespace f4m_140be1300 {
struct ArrayItem;

// BSTArray<ArrayItem*, BSScrapArrayAllocator>
struct ScrapItemArray : BSScrapArrayAllocator, BSTArrayBase
{
    int32_t FUN_140be1300(ArrayItem* const& item, uint32_t start) const;
};

// Index of the first slot at or after start holding item, or -1.
int32_t ScrapItemArray::FUN_140be1300(ArrayItem* const& item, uint32_t start) const
{
    int32_t index = -1;
    for (uint32_t i = start; i < size && index == -1; ++i)
    {
        if (static_cast<ArrayItem* const*>(data)[i] == item)
            index = i;
    }
    return index;
}
}   // namespace f4m_140be1300

// @f4 0x140be1350
namespace f4m_140be1350 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_140be1350(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_140be1350

// @f4 0x140be13a0
namespace f4m_140be13a0 {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t first;
    uint64_t second;
};

int FUN_140be13a0(Container* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    while (startIndex < count)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].first == target->first &&
            object->entries[startIndex].second == target->second)
            result = (int)startIndex;
        ++startIndex;
    }
    return result;
}
}   // namespace f4m_140be13a0

// @f4 0x140be1400
namespace f4m_140be1400 {
// The value table.  src: reasoned name
struct Entry
{
    int m_i0;        // 0x00
    char pad004[4];
};

struct Self
{
    Entry* m_pData;  // 0x00
    char pad008[8];
    int m_iCount;    // 0x10
};

// Finds the first entry equal to the value, or -1.
// src: reasoned name
int FUN_140be1400(Self* self, int* a2, unsigned int start)
{
    int index = -1;
    unsigned int count = self->m_iCount;

    for (unsigned int i = start; i < count && index == -1; ++i)
    {
        if (self->m_pData[i].m_i0 == *a2)
            index = i;
    }

    return index;
}
}   // namespace f4m_140be1400

// @f4 0x140be1450
namespace f4m_140be1450 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140be1450(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140be1450

// @f4 0x140be14a0
namespace f4m_140be14a0 {
struct ObjectEntry {
    void* object;
    uint8_t unk08[0x30];
};

struct ObjectSmallArray {
    __forceinline ObjectEntry* Data() {
        return (flags & 0x80000000) ? reinterpret_cast<ObjectEntry*>(&storage) : heap;
    }

    int32_t FUN_140be14a0(void* const& object, uint32_t start);

    uint32_t flags;
    uint32_t unk04;
    union {
        ObjectEntry* heap;
        uint8_t storage[0x380];
    };
    uint32_t size;
};

// Index of object at or after start, or -1.
int32_t ObjectSmallArray::FUN_140be14a0(void* const& object, uint32_t start) {
    int32_t result = -1;
    for (uint32_t i = start; i < size; ++i) {
        if (result != -1) {
            break;
        }
        if (Data()[i].object == object) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140be14a0

// @f4 0x140be1500
namespace f4m_140be1500 {
// src: PC_PDB_2019 0x140be1500
class BGSLocalizedString
{
public:
    bool GetEquals(const BGSLocalizedString& arOther) const;

    void* StringData;       // BSFixedStringCS
};

struct PartEntry140be1500
{
    uint8_t unk00[0x40];
    BGSLocalizedString Name;    // 0x40
};

struct PartInfo140be1500
{
    PartEntry140be1500* Item;   // 0x00
    uint8_t unk08[0x30];
};

// BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> >: the allocator's inline
// buffer and heap pointer share offset 8, the element count sits after it.
struct PartArray140be1500
{
    uint32_t HeapFlag;          // 0x0000, high bit: elements live in the inline buffer
    uint32_t unk04;
    union
    {
        PartInfo140be1500 Elements[16];     // 0x0008
        PartInfo140be1500* Heap;
    };
    uint32_t size;              // 0x0388
};

int FUN_140be1500(const PartArray140be1500& arArray, const BGSLocalizedString& arValue, unsigned int aiStartIndex)
{
    const unsigned int count = arArray.size;
    int index = -1;
    for (unsigned int i = aiStartIndex; i < count && index == -1; ++i)
    {
        const PartInfo140be1500* items = (arArray.HeapFlag & 0x80000000) ? arArray.Elements : arArray.Heap;
        const PartEntry140be1500* entry = items[i].Item;
        if (entry && entry->Name.GetEquals(arValue))
            index = (int)i;
    }
    return index;
}
}   // namespace f4m_140be1500

// @f4 0x140be1590
namespace f4m_140be1590 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

struct Actor;

// A 4-byte typed reference handle.  src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
struct BSUntypedPointerHandle {
    unsigned int uiHandle;  // +0x00
};

// src: PC_PDB_2019 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
struct BSPointerHandle {
    BSUntypedPointerHandle handle;  // +0x00
};

// The reference count shared by every handle-tracked object.  src: PDB 1.10.155 NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();    // vtable +0x00
    virtual void DeleteThis();  // vtable +0x08

    unsigned int uiRefCount;  // +0x08
};

// src: PDB 1.10.155 BSHandleRefObject
class BSHandleRefObject : public NiRefObject {
public:
    // The low 10 bits count the references; the rest carries the handle index.
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// Only the handle-tracking base of a reference is needed here.  src: PDB 1.10.155
struct Actor {
    char pad[0x20];                     // +0x00
    BSHandleRefObject handleRefObject;  // +0x20
};

// The array of reference handles this walks.  src: PC_PDB_2019
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>
class ActorHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }

    BSPointerHandle* begin()
    {
        if (empty())
            return nullptr;
        return (BSPointerHandle*)data;
    }

    BSPointerHandle* end()
    {
        if (empty())
            return nullptr;
        return (BSPointerHandle*)data + size;
    }
};

// The closure CollectPotentialTargets builds around its collection step.  src: PC_PDB_2019
struct CollectFunctor {
    const bool* abOnlyAccumulated;  // +0x00
    void* addPotentialTarget;       // +0x08
};

extern bool FUN_140bd4740(const BSPointerHandle* pHandle, bool abOnlyAccumulated);
extern void FUN_140023740(const BSPointerHandle* pHandle, Actor** papTarget);
extern void FUN_140bd4c30(void* pFunctor, Actor* pTarget);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_08706dcb680634e3d50a209e08f79bda> >
// src: PC_PDB_2019 0x140be1590
BSContainer::ForEachResult FUN_140be1590(ActorHandleArray* pArray, const CollectFunctor* functor)
{
    for (BSPointerHandle* pCur = pArray->begin(), *pEnd = pArray->end(); pCur != pEnd; ++pCur) {
        BSPointerHandle handle = *pCur;
        if (FUN_140bd4740(&handle, *functor->abOnlyAccumulated)) {
            Actor* pHandleOwner = nullptr;
            FUN_140023740(&handle, &pHandleOwner);
            Actor* pTarget = pHandleOwner;
            if (pTarget != nullptr) {
                FUN_140bd4c30(functor->addPotentialTarget, pTarget);
                pTarget->handleRefObject.DecRefCount();
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140be1590

// @f4 0x140be1660
namespace f4m_140be1660 {
// src: PC_PDB_2019 0x140be1660

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

// BSTSmallArray<VATSMenuPrivate::ActionInfo,3> (0xb8 bytes); only visited here.
struct ActionInfoSmallArray {
    uint8_t storage[0xb8];
};

// The per-action-list functor (it visits every ActionInfo of one list).
struct ActionInfoFunctor;

BSContainer::ForEachResult FUN_140be1980(ActionInfoSmallArray* actions, const ActionInfoFunctor* functor);

// Lambda that forwards each action list to the inner per-action functor (captured by reference).
struct ActionListFunctor {
    const ActionInfoFunctor* inner;

    BSContainer::ForEachResult operator()(ActionInfoSmallArray& actions) const { return FUN_140be1980(&actions, inner); }
};

// BSTArray<BSTSmallArray<ActionInfo,3>, BSTSmallArrayHeapAllocator<2944> >
struct ActionListArray {
    enum { LOCAL_STORAGE = 0x80000000 };

    ActionInfoSmallArray* GetData()
    {
        return (capacity & LOCAL_STORAGE) ? reinterpret_cast<ActionInfoSmallArray*>(&heapData) : static_cast<ActionInfoSmallArray*>(heapData);
    }
    ActionInfoSmallArray* begin() { return size == 0 ? 0 : GetData(); }
    ActionInfoSmallArray* end() { return size ? GetData() + size : 0; }

    BSContainer::ForEachResult ForEach(const ActionListFunctor& functor);

    uint32_t capacity;
    union {
        void* heapData;
        uint8_t localData[2944];
    };
    uint32_t size;
};

BSContainer::ForEachResult ActionListArray::ForEach(const ActionListFunctor& functor)
{
    ActionInfoSmallArray* it = begin();
    ActionInfoSmallArray* last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140be1660

// @f4 0x140be1710
namespace f4m_140be1710 {
struct Obj;

struct ObjVtbl
{
    void* slots0[199];
    bool (*Slot199)(Obj* self); // +0x638
};

struct Obj
{
    ObjVtbl* vtbl;
};

struct ObjArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Obj** Begin() { return size == 0 ? 0 : (Obj**)data; }
    Obj** End() { return size == 0 ? 0 : (Obj**)data + size; }
};

struct Tag { uint8_t value; };
struct Request
{
    Tag* tag;
    void* target;
};

bool FUN_140fc91c0(Obj** slot);
void* FUN_140411410(Obj* obj, void* out);
bool FUN_140bd48b0(void* a, uint32_t b);
void FUN_140bd4c30(void* a, Obj* b);

int FUN_140be1710(ObjArray* arr, Request** ctxp)
{
    Obj** it = arr->Begin();
    Obj** last = arr->End();
    for (; it != last; ++it) {
        if (!FUN_140fc91c0(it))
            continue;
        Obj* obj = *it;
        Request* req = ctxp[0];
        if (!obj)
            continue;
        if (!obj->vtbl->Slot199(obj))
            continue;
        Tag* tag = req->tag;
        void* tmp;
        void* r = FUN_140411410(*it, &tmp);
        if (!FUN_140bd48b0(r, tag->value))
            continue;
        FUN_140bd4c30(req->target, *it);
    }
    return 1;
}
}   // namespace f4m_140be1710

// @f4 0x140be1840
namespace f4m_140be1840 {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced to the walk)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return this->size == 0 ? 0 : (T*)this->GetBuffer(); }
    T* end() const { return this->size ? (T*)this->GetBuffer() + this->size : 0; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T* pIter = begin(), *pEnd = end(); pIter != pEnd; ++pIter)
        {
            eResult = arFunctor(*pIter);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

namespace VATSMenuPrivate
{
    // src: PC_PDB_2019 (VATSMenuPrivate::ActionInfo, 0x38 bytes; not read here)
    struct ActionInfo
    {
        uint64_t uiData[7];
    };
}

struct VATSActionInfoFunctor;
BSContainer::ForEachResult FUN_140bdf490(const VATSActionInfoFunctor* pFunctor, const VATSMenuPrivate::ActionInfo& arInfo);

// The lambda VATSMenu.cpp passes to ForEach; its body is FUN_140bdf490.
struct VATSActionInfoFunctor
{
    BSContainer::ForEachResult operator()(const VATSMenuPrivate::ActionInfo& arInfo) const
    {
        return FUN_140bdf490(this, arInfo);
    }

    void* pCapture;
};

// src: PC_PDB_2019 0x140be1840 (BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::ForEach<lambda>)
template BSContainer::ForEachResult
BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::ForEach<VATSActionInfoFunctor>(const VATSActionInfoFunctor&) const;
}   // namespace f4m_140be1840

// @f4 0x140be18e0
namespace f4m_140be18e0 {
class TESObjectREFR;

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle;
};

namespace VATSMenuPrivate
{
    bool IsValidVATSTarget(const BSPointerHandle<TESObjectREFR>& arTarget, bool abCheckVisibility);
}

namespace VATSMenuPrivate
{
struct PotentialVATSTarget
{
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t unknown04, unknown08, unknown0C, unknown10, unknown14, unknown18;
    bool bSelectable;
    uint8_t unknown1D[3];
};
}

typedef VATSMenuPrivate::PotentialVATSTarget TargetEntry;

enum ForEachResult { kStop, kContinue };

struct FindValidTargetFunctor
{
    bool* found;

    ForEachResult operator()(const TargetEntry& arEntry) const
    {
        *found = arEntry.bSelectable && VATSMenuPrivate::IsValidVATSTarget(arEntry.hTarget, true);
        return *found ? kStop : kContinue;
    }
};

class PotentialVATSTargetArray
{
public:
    class iterator
    {
    public:
        iterator(TargetEntry* apEntry) : entry(apEntry) {}
        TargetEntry& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        TargetEntry* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    ForEachResult FUN_140be18e0(const FindValidTargetFunctor& functor) const;

    TargetEntry* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

// src: PC_PDB_2019 0x140be18e0 (BSTArray<VATSMenuPrivate::PotentialVATSTarget>::ForEach<lambda>; placeholder name)
ForEachResult PotentialVATSTargetArray::FUN_140be18e0(const FindValidTargetFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace f4m_140be18e0

// @f4 0x140be1980
namespace f4m_140be1980 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return bLocal ? static_cast<const void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        if (pOld != arPointer.m_pObject)
        {
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (VATSMenuPrivate::ActionInfo, 0x38 bytes; the object it targets at 0x10)
namespace VATSMenuPrivate
{
    struct ActionInfo
    {
        char cData[0x10];
        NiPointer<NiRefObject> spTarget;
        char cData2[0x38 - 0x18];
    };
}

// The lambda in VATSMenu.cpp that takes the first target of the actions.
class lambda_576cd9ced85f7d22aaee724aa2f35380
{
public:
    BSContainer::ForEachResult operator()(const VATSMenuPrivate::ActionInfo& arInfo)
    {
        rspTarget = arInfo.spTarget;
        return rspTarget ? BSContainer::Stop : BSContainer::Continue;
    }

    NiPointer<NiRefObject>& rspTarget;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140be1980
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<VATSMenuPrivate::ActionInfo, BSTSmallArrayHeapAllocator<168> >::ForEach<lambda_576cd9ced85f7d22aaee724aa2f35380>(
    lambda_576cd9ced85f7d22aaee724aa2f35380& functor) const;
}   // namespace f4m_140be1980

// @f4 0x140be1a50
namespace f4m_140be1a50 {
struct Element
{
    uint8_t unknown000[0x20];
};

class ElementVisitor
{
public:
    uint32_t FUN_140bdedc0(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_140be1a50(ElementVisitor* visitor) const;

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_140be1a50(ElementVisitor* visitor) const
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_140bdedc0(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140be1a50

// @f4 0x140be1ac0
namespace f4m_140be1ac0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class HandleManager;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// src: PC_PDB_2019 (TESObjectREFR: the VATS-target test in vtable slot 199)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460)
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468)
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0)
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8)
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0)
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8)
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500)
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508)
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510)
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518)
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520)
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528)
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530)
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538)
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540)
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548)
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550)
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558)
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560)
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568)
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570)
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578)
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580)
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588)
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590)
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598)
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0)
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8)
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0)
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8)
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0)
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8)
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0)
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8)
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0)
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8)
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0)
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8)
    virtual void unresolved_vfunc_192();   // slot 192 (+0x600)
    virtual void unresolved_vfunc_193();   // slot 193 (+0x608)
    virtual void unresolved_vfunc_194();   // slot 194 (+0x610)
    virtual void unresolved_vfunc_195();   // slot 195 (+0x618)
    virtual void unresolved_vfunc_196();   // slot 196 (+0x620)
    virtual void unresolved_vfunc_197();   // slot 197 (+0x628)
    virtual void unresolved_vfunc_198();   // slot 198 (+0x630)
    virtual bool unresolved_vfunc_199();   // slot 199 (+0x638)

    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (Projectile)
class Projectile : public TESObjectREFR
{
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
};

// A smart pointer looked up from a handle.  src: PC_PDB_2019 (BSPointerHandleSmartPointer)
template <class Interface>
class BSPointerHandleSmartPointer
{
public:
    Projectile* get() const { return pObject; }
    Projectile* operator->() const { return pObject; }

    Projectile* pObject;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePointer;

bool FUN_140fc91c0(const ProjectilePointer& arspProjectile);   // Projectile::Manager::IsProjectileCellAttached

namespace VATSMenuPrivate
{
    bool IsValidVATSTarget(const BSPointerHandle<TESObjectREFR>& arhTarget, bool abCheckDistance);
}

// The user lambda of VATSMenu.cpp: notes whether a projectile is a valid VATS target.
struct ValidTargetProjectileLambda
{
    BSContainer::ForEachResult operator()(ProjectilePointer& arspProjectile) const
    {
        if (arspProjectile.get() && arspProjectile->unresolved_vfunc_199())
            rbFound = VATSMenuPrivate::IsValidVATSTarget(arspProjectile->GetHandle(), true);
        return rbFound ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbFound;
};

// Passes the projectiles of attached cells to the user lambda.
class lambda_95bba1a93511a131db6e19e31bfe92c0
{
public:
    BSContainer::ForEachResult operator()(ProjectilePointer& arspProjectile)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (FUN_140fc91c0(arspProjectile))
            eResult = rFunctor(arspProjectile);
        return eResult;
    }

    const ValidTargetProjectileLambda& rFunctor;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x140be1ac0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<ProjectilePointer>::ForEach<lambda_95bba1a93511a131db6e19e31bfe92c0>(lambda_95bba1a93511a131db6e19e31bfe92c0& functor);
}   // namespace f4m_140be1ac0

// @f4 0x140be1b90
namespace f4m_140be1b90 {
// Heap block with room for N bytes of elements inside the array itself (bit 31 of capacity).  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };

    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }
};

struct KeyedEntry {
    const void* key;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

struct KeyedEntryArray : BSTSmallArrayHeapAllocator<3 * sizeof(KeyedEntry)>, BSTArrayBase {
    KeyedEntry& operator[](uint32_t index) { return static_cast<KeyedEntry*>(GetData())[index]; }
};

// Stops at the first group holding an entry with the key.
struct FindKeyVisitor {
    const void* key;
    bool* found;

    int operator()(KeyedEntryArray& group) const
    {
        for (uint32_t i = 0; !*found && i < group.size; ++i)
            *found = group[i].key == key;
        return !*found;
    }
};

struct KeyedEntryGroups : BSTSmallArrayHeapAllocator<16 * sizeof(KeyedEntryArray)>, BSTArrayBase {
    KeyedEntryArray* begin() { return size == 0 ? 0 : static_cast<KeyedEntryArray*>(GetData()); }
    KeyedEntryArray* end() { return size == 0 ? 0 : static_cast<KeyedEntryArray*>(GetData()) + size; }

    int FUN_140be1b90(FindKeyVisitor& visitor);
};

int KeyedEntryGroups::FUN_140be1b90(FindKeyVisitor& visitor)
{
    int result = 1;
    for (KeyedEntryArray& group : *this) {
        result = visitor(group);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140be1b90

// @f4 0x140be1c70
namespace f4m_140be1c70 {
struct InventoryEntry {
    uint64_t data[4];
};

struct InventoryVisitor {
    int FUN_140bd5330(InventoryEntry* entry);
};

struct InventoryEntries {
    InventoryEntry* entries;
    uint64_t allocation;
    uint32_t count;

    InventoryEntry* GetIterator(uint32_t index)
    {
        InventoryEntry* iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    int FUN_140be1c70(InventoryVisitor& visitor);
};

int InventoryEntries::FUN_140be1c70(InventoryVisitor& visitor)
{
    int result = 1;
    InventoryEntry* entry = GetIterator(0);
    InventoryEntry* end = GetIterator(count);
    while (entry != end) {
        result = visitor.FUN_140bd5330(entry);
        if (result != 1)
            break;
        ++entry;
    }
    return result;
}
}   // namespace f4m_140be1c70

// @f4 0x140be1ce0
namespace f4m_140be1ce0 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140bde6e0(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140be1ce0(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140bde6e0(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140be1ce0

// @f4 0x140be1d50
namespace f4m_140be1d50 {
// src: RTTI
struct Inner
{
    char pad0[0x88];
    void* m_a88;
    void* m_a90;
};

struct Elem
{
    char pad0[0x10];
    Inner* m_inner;
    char pad1[0x20];
};

struct Container
{
    unsigned int m_flags;
    char pad0[4];
    union
    {
        Elem* m_data;
        char m_inline[0x38];
    };
    char pad1[0x388 - 0x40];
    unsigned int m_count;
};

void FUN_1401e7f50(Inner* inner);
void FUN_140d5e1f0(void* owner, Inner** slot);
void FUN_140be6b00(Elem* elem);

extern "C" void* DAT_145ac64f0;

static Elem* Begin(Container* self)
{
    if (self->m_count == 0)
        return 0;
    return (self->m_flags & 0x80000000) ? (Elem*)self->m_inline : self->m_data;
}

static Elem* End(Container* self)
{
    if (self->m_count == 0)
        return 0;
    Elem* base = (self->m_flags & 0x80000000) ? (Elem*)self->m_inline : self->m_data;
    return base + self->m_count;
}

int FUN_140be1d50(Container* self)
{
    Elem* elem = Begin(self);
    Elem* stop = End(self);
    for (; elem != stop; ++elem)
    {
        Inner*& slot = elem->m_inner;
        if (slot->m_a88 == 0 && slot->m_a90 == 0)
        {
            FUN_1401e7f50(slot);
            FUN_140d5e1f0(DAT_145ac64f0, &slot);
        }
        FUN_140be6b00(elem);
    }
    return 1;
}
}   // namespace f4m_140be1d50

// @f4 0x140be1e00
namespace f4m_140be1e00 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, uint32_t arg);
void FUN_140be1ce0(void* sub, void* arg);
}

struct _140be1e00_AutoLock {
    BSSpinLock* lock;
    _140be1e00_AutoLock(BSSpinLock* l) : lock(l) { FUN_1400244d0(l, 0); }
    ~_140be1e00_AutoLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct _LockedUpdater_140be1e00 {
    uint8_t pad00[0x28];
    uint8_t sub[0xa8];
    BSSpinLock lock;

    void UpdateMember_140be1e00(void* arg);
};

// Acquires member spin-lock and updates subobject via FUN_140be1ce0.
// src: reasoned name
void _LockedUpdater_140be1e00::UpdateMember_140be1e00(void* arg) {
    _140be1e00_AutoLock guard(&lock);
    FUN_140be1ce0(sub, arg);
}
}   // namespace f4m_140be1e00

// @f4 0x140be1e70
namespace f4m_140be1e70 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void FUN_141b0f2e0(MemoryManager*, void*, bool) throw();
extern void* FUN_1400030d0(unsigned __int64 aSize) throw();

class NiAVObject {
public:
    virtual ~NiAVObject() throw();
    virtual void DeleteThis();
    long refCount;
};

template <class T>
class NiPointer {
public:
    T* ptr;
    operator T*() const { return ptr; }
};

class VatsEffectTarget {
public:
    VatsEffectTarget(NiAVObject* object) throw();
    ~VatsEffectTarget() throw();
    void HighlightPart(unsigned auiPart) throw();
    void AddTargetObject(const NiPointer<NiAVObject>& aspObj) throw();
    long DecRef() { return _InterlockedDecrement(&refCount); }
    long IncRef() { return _InterlockedIncrement(&refCount); }
    static void* operator new(size_t size) { return FUN_1400030d0(size); }
    static void operator delete(void* object) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    long refCount;
    char pad[0xa8 - 4];
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    __forceinline BSTSmartPointer(T* p) : ptr(p) {
        if (ptr)
            ptr->IncRef();
    }
    __forceinline ~BSTSmartPointer() {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        if (rhs.ptr != ptr) {
            T* old = ptr;
            if (rhs.ptr)
                rhs.ptr->IncRef();
            ptr = rhs.ptr;
            if (old && old->DecRef() == 0)
                delete old;
        }
        return *this;
    }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

class BGSBodyPart;

template <unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
    void* QBuffer() { return (capacityAndLocalFlag & 0x80000000u) ? (void*)localStorage : heapStorage; }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->QBuffer())[i]; }
    unsigned QSize() const { return size; }
    bool empty() const { return size == 0; }
};

struct PartInfo {
    const BGSBodyPart* pPart;
    NiPointer<NiAVObject> spPartObj;
    BSTSmartPointer<VatsEffectTarget> spVatsEffectTarget;
    unsigned char rest[0x38 - 0x18];
};
typedef BSTArray<PartInfo, BSTSmallArrayHeapAllocator<896> > PartInfoArray;
extern unsigned FUN_140be0260(PartInfoArray* self, const BGSBodyPart* aP0, NiAVObject* aP1) throw();
extern unsigned FUN_140be1500(PartInfoArray* self, const void* aKey, unsigned aStart, unsigned char* apOut) throw();

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apScene, const BSFixedString& aName, bool bTestScenegraph, bool abDefer) throw();
};

struct BodyPartData {
    char pad0[0x170];
    int type;
};

class BGSBodyPart {
public:
    char pad0[8];
    BSFixedString name;
    char pad1[0x40 - 0x10];
    char key[0x100 - 0x40];
    BodyPartData* pData;
    char pad2[0x115 - 0x108];
    unsigned char eLimb;
    char pad3[0x120 - 0x116];
    unsigned char uiPart;
};

class TESForm;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();
    ~BGSObjectInstance() {
        TBO_InstanceData* p = inst;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
    TESForm* object;
    TBO_InstanceData* inst;
};
class TESObjectWEAP;
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance((TESForm*)apObject, apInstanceData) {}
};
class BGSEquipIndex {
public:
        unsigned index;
};
namespace BGSBodyPartDefs {
enum LIMB_ENUM {
};
}

class TESObjectREFR {
public:
    bool GetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb) throw();
};
class Actor : public TESObjectREFR {
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
};

class VATSMenu {
public:
    char pad0[0x250];
    BSTArray<unsigned char, BSTSmallArrayHeapAllocator<176> > partEnabled;
    PartInfoArray partInfos;
    char pad1[0x15cf - 0x310 - sizeof(PartInfoArray)];
    bool bFlag;
};

struct lambda_eef387d645cbda73c6cac67e00eaf5b4 {
    VATSMenu* menu;
    const bool* pbFlag;
    Actor** ppActor;
    NiPointer<NiAVObject>* pspRoot;

    __forceinline void operator()(BGSBodyPart& arPart) const {
        if (!menu->partEnabled[arPart.eLimb])
            return;
        if (!arPart.name.QLength())
            return;
        if ((!arPart.pData || arPart.pData->type != 5) && !*pbFlag)
            return;
        if ((*ppActor)->GetDismembered((BGSBodyPartDefs::LIMB_ENUM)arPart.eLimb))
            return;
        bool bEquipped = arPart.eLimb == 0x11 ?
            (*ppActor)->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0)).index != 0xffffffffu : true;
        if (!bEquipped)
            return;
        unsigned uiIndex;
        if (menu->bFlag || *pbFlag) {
            uiIndex = menu->partInfos.empty() ? 0xffffffffu : 0;
        } else {
            unsigned char uiOut;
            uiIndex = FUN_140be1500(&menu->partInfos, arPart.key, 0, &uiOut);
        }
        if (uiIndex < 0xffffffffu && menu->partInfos[uiIndex].spVatsEffectTarget) {
            menu->partInfos[uiIndex].spVatsEffectTarget->HighlightPart(arPart.uiPart);
            return;
        }
        NiAVObject* pObj = BSUtilities::GetObjectByName(*pspRoot, arPart.name, true, true);
        if (!pObj)
            return;
        unsigned uiNew = FUN_140be0260(&menu->partInfos, &arPart, pObj);
        BSTSmartPointer<VatsEffectTarget> spTarget(new VatsEffectTarget(0));
        spTarget->HighlightPart(((BGSBodyPart*)menu->partInfos[uiNew].pPart)->uiPart);
        spTarget->AddTargetObject(*pspRoot);
        menu->partInfos[uiNew].spVatsEffectTarget = spTarget;
    }
};

class BGSBodyPartData {
public:
    char pad0[0x58];
    BGSBodyPart* pPartArray[26];
    template <class F> void ForEachPart(const F& arFunctor);
};

template <class F>
// src: PC_PDB_2019 0x140be1e70
void BGSBodyPartData::ForEachPart(const F& arFunctor) {
    for (unsigned i = 0; i < 26; ++i) {
        BGSBodyPart* pPart = pPartArray[i];
        if (pPart)
            arFunctor(*pPart);
    }
}

template void BGSBodyPartData::ForEachPart<lambda_eef387d645cbda73c6cac67e00eaf5b4>(const lambda_eef387d645cbda73c6cac67e00eaf5b4&);
}   // namespace f4m_140be1e70
