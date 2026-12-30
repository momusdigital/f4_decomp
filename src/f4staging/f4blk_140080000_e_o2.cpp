// src/f4staging/f4blk_140080000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <new>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSimpleList.h"

// @f4 0x14008e0d0
namespace f4m_14008e0d0 {
// The thread-local allocation tag.  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

// The engine memory manager and its one-time-init state.  src: reasoned name
extern "C" char DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// Ensures the memory manager is initialised.  src: reasoned name
extern "C" void FUN_141b0f450(void* memoryManager, uint32_t* state);

// Allocates a block from the memory manager.  src: reasoned name
extern "C" void* FUN_141b0efd0(void* memoryManager, uint32_t size, uint32_t alignment, bool aligned);

// Looks an object up through the parent's lock.  src: reasoned name
extern "C" void* FUN_1400436a0(void* self, uint8_t type);

// Builds a linked-reference object in the allocated block.  src: reasoned name
extern "C" void* FUN_1400b9e90(void* memory);

// Installs a linked reference on the parent.  src: reasoned name
extern "C" void FUN_140042fa0(void* self, void* object);

// Attaches data to the object.  src: reasoned name
extern "C" void FUN_1400ba060(void* object, void* data, void* source, bool flag);

// Saves the thread's allocation tag while the object is built.  src: reasoned name
struct TagScope {
    int32_t savedTag;
};

// Finds or creates the linked reference and attaches the payload.  src: reasoned name
void AttachLinkedReference(void* self, void* source, void* data, bool flag)
{
    TagScope scope;
    scope.savedTag = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x5e;

    void* object = FUN_1400436a0(self, 0x50);

    if (source != NULL) {
        if (object == NULL) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

            void* memory = FUN_141b0efd0(DAT_1438cc980, 0x40, 0, false);
            if (memory != NULL)
                object = FUN_1400b9e90(memory);
            else
                object = NULL;

            FUN_140042fa0(self, object);
        }

        FUN_1400ba060(object, data, source, flag);
    } else if (object != NULL) {
        FUN_1400ba060(object, data, NULL, flag);
    }

    DAT_146a8c9c0 = scope.savedTag;
}
}   // namespace f4m_14008e0d0

// @f4 0x14008e1d0
namespace f4m_14008e1d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_14008e1d0
{
    explicit ScopedMemoryContext_14008e1d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14008e1d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();
    void SetLinkedRefsTransient(bool abVal);
};

class ExtraLinkedRef : public BSExtraData
{
public:
    ExtraLinkedRef() throw();
    char pad18[0x38 - 0x18];
    bool transient;     // 0x38
    char pad39[7];
};

void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

// src: PC_PDB_2019 0x14008e1d0
void ExtraDataList::SetLinkedRefsTransient(bool abVal)
{
    ScopedMemoryContext_14008e1d0 scope(0x5e);
    ExtraLinkedRef* extra = (ExtraLinkedRef*)GetByType(0x50);
    if (abVal)
    {
        if (!extra)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x40, 0, false);
            extra = memory ? new (memory) ExtraLinkedRef() : 0;
            FUN_140042fa0(this, extra);
        }
        extra->transient = true;
    }
    else if (extra)
    {
        extra->transient = false;
    }
}
}   // namespace f4m_14008e1d0

// @f4 0x14008e2c0
namespace f4m_14008e2c0 {
struct RSSBaseExtraList
{
    uint8_t pad00[0x18];
};

struct RSSReadWriteLock
{
};

class ExtraDataList
{
public:
    uint8_t pad00[8];
    RSSBaseExtraList ExtraData;
    RSSReadWriteLock ExtraRWLock;
    void CleanUpLinkedRefs(TESObjectREFR* apOwner, bool abRemoveFromChildren);
};

struct RSSExtraData
{
    uint8_t pad00[0x12];
    uint8_t type;
    uint8_t pad13[5];
    uint32_t flags;
    uint8_t pad1c[4];
    void* data;
    uint8_t pad28[8];
    uint32_t count;
    uint8_t pad34[4];
};

// Small-array layout at child+0x18: flags word, inline/heap data pointer, count.
struct RefArray
{
    uint32_t flags;
    uint8_t pad0[4];
    void* data;
    uint8_t pad1[8];
    uint32_t count;
    uint8_t pad2[4];

    uint8_t* first() throw()
    {
        uint32_t n = count;
        if (!n) return 0;
        if (flags & 0x80000000) return (uint8_t*)&data;
        return (uint8_t*)data;
    }
    uint8_t* last() throw()
    {
        uint32_t n = count;
        if (!n) return 0;
        uint8_t* base = (flags & 0x80000000) ? (uint8_t*)&data : (uint8_t*)data;
        return base + ((uint64_t)n << 4);
    }
};

extern "C" {
    RSSExtraData* FUN_1400436a0(ExtraDataList* list, uint8_t type) throw();
    void FUN_1400a5db0(void* array, void* functor) throw();
    uint32_t FUN_1400a2db0(void* context, void* element) throw();
    void* FUN_140080530(RSSBaseExtraList* list, uint8_t type) throw();
    void FUN_141b109b0(RSSReadWriteLock* lock) throw();
    void FUN_141b10c00(RSSReadWriteLock* lock) throw();
}

struct IterSteps
{
    TESObjectREFR** owner;
    RSSExtraData* extra;
    bool* removed;
};

struct RSSGuard
{
    RSSReadWriteLock* pLock;
    explicit RSSGuard(RSSReadWriteLock& lock) throw() : pLock(&lock) { FUN_141b109b0(pLock); }
    ~RSSGuard() throw() { if (pLock) FUN_141b10c00(pLock); }
};

// src: PC_PDB_2019 0x14008e2c0
void ExtraDataList::CleanUpLinkedRefs(TESObjectREFR* apOwner, bool abRemoveFromChildren) throw()
{
    RSSExtraData* linked = FUN_1400436a0(this, 0x50);
    if (linked && apOwner)
    {
        TESObjectREFR* owner = apOwner;
        bool removed = false;
        IterSteps steps = { &owner, linked, &removed };
        FUN_1400a5db0(&linked->flags, &steps);

        RSSGuard guard(ExtraRWLock);
        void* extra = FUN_140080530(&ExtraData, linked->type);
        if (extra)
        {
            void** vtbl = *(void***)extra;
            ((void (__fastcall*)(void*, int))vtbl[0])(extra, 1);
        }
    }

    if (abRemoveFromChildren)
    {
        RSSExtraData* child = FUN_1400436a0(this, 0x51);
        if (child)
        {
            TESObjectREFR** ctx = &apOwner;
            RefArray* refs = (RefArray*)((uint8_t*)child + 0x18);
            uint8_t* begin = refs->first();
            uint8_t* end = refs->last();
            while (begin != end)
            {
                if (FUN_1400a2db0(&ctx, begin) != 1)
                    break;
                begin += 0x10;
            }

            RSSGuard guard2(ExtraRWLock);
            void* extra = FUN_140080530(&ExtraData, child->type);
            if (extra)
            {
                void** vtbl = *(void***)extra;
                ((void (__fastcall*)(void*, int))vtbl[0])(extra, 1);
            }
        }
    }
}
}   // namespace f4m_14008e2c0

// @f4 0x14008e440
namespace f4m_14008e440 {
extern "C" void* FUN_1400436a0(void* self, uint8_t id);
extern "C" void FUN_1400a5650(void* p, void* arg);

void FUN_14008e440(void* self, void* arg)
{
    void* p = FUN_1400436a0(self, 0x51);
    if (p) {
        void* copy = arg;
        FUN_1400a5650((char*)p + 0x18, &copy);
    }
}
}   // namespace f4m_14008e440

// @f4 0x14008e480
namespace f4m_14008e480 {
extern "C" void* FUN_1400436a0(void* self, uint8_t id);
extern "C" void FUN_1400a5650(void* p, void** arg);
extern "C" char DAT_142c52c98[];

struct Functor {
    void* vtbl;
    void* f8;
    void* f10;
    void* result;
};

void* FUN_14008e480(void* self, void* a, void* b)
{
    Functor f;
    f.vtbl = DAT_142c52c98;
    f.f8 = a;
    f.f10 = b;
    f.result = nullptr;
    void* p = FUN_1400436a0(self, 0x51);
    if (p) {
        Functor* pf = &f;
        FUN_1400a5650((char*)p + 0x18, (void**)&pf);
    }
    return f.result;
}
}   // namespace f4m_14008e480

// @f4 0x14008e780
namespace f4m_14008e780 {
struct Element { uint32_t formID; uint32_t linkType; };

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {
    Element* GetData() { return static_cast<Element*>(data); }
    uint32_t Size() const { return size; }
    Element* begin() { return !size ? 0 : GetData(); }
    Element* end() { return !size ? 0 : GetData() + size; }
};

struct ExtraPowerLinks : BSExtraData { Arr connections; };

class ExtraDataList {
public:
    BSExtraData* GetByType(uint8_t aType);
    bool IsPowerLink(uint32_t aFormID) const;
};

// src: PC_PDB_2019 0x14008e780
bool ExtraDataList::IsPowerLink(uint32_t aFormID) const {
    ExtraPowerLinks* links = static_cast<ExtraPowerLinks*>(const_cast<ExtraDataList*>(this)->GetByType(0xD0));
    if (!links) return false;
    Element* first = links->connections.begin();
    Element* last = links->connections.end();
    for (; first != last; ++first) if (first->formID == aFormID) return true;
    return false;
}
}   // namespace f4m_14008e780

// @f4 0x14008e7f0
namespace f4m_14008e7f0 {
extern "C" {
    void* FUN_1400436a0(void* a1, uint8_t type);
}

void* FUN_14008e7f0(void* a1)
{
    void* p = FUN_1400436a0(a1, 0x52);
    if (p) return (char*)p + 0x20;
    return 0;
}
}   // namespace f4m_14008e7f0

// @f4 0x14008e820
namespace f4m_14008e820 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();
extern void* FUN_1400030d0(unsigned __int64 aSize) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H> class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->uiHandle = 0; }
    BSPointerHandle(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& o) throw() { this->uiHandle = o.uiHandle; return *this; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR
{
public:
    void* vfptr;
    char pad08[0xc];
    uint32_t formID;    // 0x14
    ObjectRefHandle GetHandle() throw();
};

struct REF_ACTIVATE_DATA
{
    ObjectRefHandle hActivateRef;
    float fDelay;
    REF_ACTIVATE_DATA() throw() : fDelay(0.0f) {}
    static void* operator new(size_t size) throw() { return FUN_1400030d0(size); }
};

class ExtraActivateRef : public BSExtraData
{
public:
    ExtraActivateRef() throw();
    REF_ACTIVATE_DATA* GetData(TESObjectREFR* apRef) throw();
    static void* operator new(size_t size) throw() { return FUN_1400030d0(size); }

    void* pad18;
    BSSimpleList<REF_ACTIVATE_DATA*> ParentList;    // 0x20
};

struct ActivateChild
{
    uint32_t uiFormID;
    float fDelay;
};

class ExtraActivateRefChildren : public BSExtraData
{
public:
    uint32_t uiCapacity : 31;    // 0x18
    uint32_t bLocal : 1;
    uint32_t pad1c;
    union {
        ActivateChild* pHeap;
        ActivateChild kLocal[1];
    };                           // 0x20
    uint32_t uiSize;             // 0x28

    __forceinline ActivateChild* GetData() throw() { return bLocal ? kLocal : pHeap; }
    ActivateChild& operator[](uint32_t i) throw() { return GetData()[i]; }
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char acType) throw();
    bool HasExtra(unsigned char acType) const throw();
    REF_ACTIVATE_DATA* GetActivateData(TESObjectREFR* apRef);
};

extern BSExtraData* FUN_140042fa0(ExtraDataList* self, BSExtraData* apExtra) throw();  // ExtraDataList::AddExtra

static __forceinline BSSimpleList<REF_ACTIVATE_DATA*>* MakeNode(void* memory, REF_ACTIVATE_DATA* item) throw()
{
    BSSimpleList<REF_ACTIVATE_DATA*>* node = (BSSimpleList<REF_ACTIVATE_DATA*>*)memory;
    node->m_pkNext = 0;
    node->m_item = item;
    return node;
}

// src: PC_PDB_2019 0x14008e820
REF_ACTIVATE_DATA* ExtraDataList::GetActivateData(TESObjectREFR* apRef)
{
    REF_ACTIVATE_DATA* pData = 0;
    if (apRef)
    {
        ExtraActivateRef* pExtra = (ExtraActivateRef*)GetByType(0x52);
        if (pExtra)
            pData = pExtra->GetData(apRef);
        if (!pData && HasExtra(0xb3))
        {
            ScopedMemoryContext scope(0x5e);
            float fDelay = 0.0f;
            ExtraActivateRefChildren* pChildren = (ExtraActivateRefChildren*)GetByType(0xb3);
            uint32_t uiFormID = apRef->formID;
            bool bFound = false;
            for (uint32_t i = 0; i < pChildren->uiSize; ++i)
            {
                ActivateChild& rChild = pChildren->GetData()[i];
                if (rChild.uiFormID == uiFormID)
                {
                    i = pChildren->uiSize;
                    fDelay = rChild.fDelay;
                    bFound = true;
                }
            }
            if (bFound)
            {
                pData = new REF_ACTIVATE_DATA;
                pData->hActivateRef = apRef->GetHandle();
                pData->fDelay = fDelay;
                if (!pExtra)
                {
                    pExtra = new ExtraActivateRef;
                    FUN_140042fa0(this, pExtra);
                }
                BSSimpleList<REF_ACTIVATE_DATA*>* head = &pExtra->ParentList;
                if (head->m_item)
                {
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x10, 0, false);
                    BSSimpleList<REF_ACTIVATE_DATA*>* node = memory ? MakeNode(memory, head->m_item) : 0;
                    node->m_pkNext = head->m_pkNext;
                    head->m_pkNext = node;
                }
                head->m_item = pData;
            }
        }
    }
    return pData;
}
}   // namespace f4m_14008e820

// @f4 0x14008ed20
namespace f4m_14008ed20 {
extern "C" void* FUN_1400436a0(void* self, uint8_t id);
extern "C" void* FUN_1400bac70(void* p, void* arg);

float FUN_14008ed20(void* self, void* arg)
{
    float r = 0.0f;
    void* p = FUN_1400436a0(self, 0x52);
    if (p) {
        void* q = FUN_1400bac70(p, arg);
        if (q) r = *(float*)((char*)q + 4);
    }
    return r;
}
}   // namespace f4m_14008ed20

// @f4 0x14008ef30
namespace f4m_14008ef30 {
extern "C" const uint8_t* FUN_1400436a0(const void* form, uint8_t type);

// src: reasoned name from the type 0x52 lookup and low-bit flag test.
bool HasType52Flag(const void* form)
{
    const uint8_t* data = FUN_1400436a0(form, 0x52);
    if (data && (data[0x18] & 1))
        return true;
    return false;
}
}   // namespace f4m_14008ef30
