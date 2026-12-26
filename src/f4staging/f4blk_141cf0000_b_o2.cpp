// src/f4staging/f4blk_141cf0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x141cfb010
namespace f4m_141cfb010 {
struct NiParticles;  // NiParticles
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NiParticles*, BSTArrayHeapAllocator>
struct NiParticlesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141cfb010();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiParticlesPtrArray::FUN_141cfb010()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141cfb010

// @f4 0x141cfb0a0
namespace f4m_141cfb0a0 {
// src: PC_PDB_2019 0x141cfb0a0

namespace BSVisit {
enum BSVisitControl {
    BSVisitControl_Continue = 0,
    BSVisitControl_Stop = 1
};
}

// A scene-graph object.  The virtual at slot 17 returns the object itself when it is a
// NiParticles, and null otherwise.
class NiAVObject {
public:
    virtual void* Virtual00() = 0;
    virtual void* Virtual01() = 0;
    virtual void* Virtual02() = 0;
    virtual void* Virtual03() = 0;
    virtual void* Virtual04() = 0;
    virtual void* Virtual05() = 0;
    virtual void* Virtual06() = 0;
    virtual void* Virtual07() = 0;
    virtual void* Virtual08() = 0;
    virtual void* Virtual09() = 0;
    virtual void* Virtual10() = 0;
    virtual void* Virtual11() = 0;
    virtual void* Virtual12() = 0;
    virtual void* Virtual13() = 0;
    virtual void* Virtual14() = 0;
    virtual void* Virtual15() = 0;
    virtual void* Virtual16() = 0;
    virtual void* GetAsNiParticles() = 0;
};

// The array of collected objects: a heap block, its capacity, then the element count.
struct ParticleArray : BSTArrayHeapAllocator, BSTArrayBase {};

// Visits the scene graph and records every particle system it finds.
namespace {
struct FindNiParticlesFunctor {
    ParticleArray* particles;
    BSVisit::BSVisitControl operator()(NiAVObject* apObject);
};

BSVisit::BSVisitControl FindNiParticlesFunctor::operator()(NiAVObject* apObject) {
    if (apObject && apObject->GetAsNiParticles()) {
        ParticleArray* array = particles;
        // The allocator is a temporary for this append.
        uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity, sizeof(NiAVObject*));
        NiAVObject** slot = static_cast<NiAVObject**>(array->data) + index;
        if (slot)
            *slot = apObject;
    }
    return BSVisit::BSVisitControl_Continue;
}
}
}   // namespace f4m_141cfb0a0

// @f4 0x141cfb200
namespace f4m_141cfb200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141cfa100(void*, int);

void* FUN_141cfb200(void* apArg1, int apArg2)
{
    FUN_141cfa100(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141cfb200

// @f4 0x141cfb260
namespace f4m_141cfb260 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_141cfb260(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_141cfb260

// @f4 0x141cfb2c0
namespace f4m_141cfb2c0 {
struct NiParticles;  // NiParticles

// BSTArray<NiParticles*, BSTArrayHeapAllocator>
struct NiParticlesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiParticlesPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiParticles*));
}
}   // namespace f4m_141cfb2c0

// @f4 0x141cfb300
namespace f4m_141cfb300 {
struct NiParticles;  // NiParticles

// BSTArray<NiParticles*, BSTArrayHeapAllocator>
struct NiParticlesPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiParticlesPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141cfb300

// @f4 0x141cfb370
namespace f4m_141cfb370 {
struct NiRTTI;
extern const NiRTTI DAT_14609be78;

class BSMasterParticleSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMasterParticleSystem::GetRTTI() const
{
    return &DAT_14609be78;
}
}   // namespace f4m_141cfb370

// @f4 0x141cfb380
namespace f4m_141cfb380 {
// An object with packed flags at +0x140.  src: reasoned name
struct Flags {
    char unknown000[0x140];
    uint8_t bits;

    uint32_t FUN_141cfb380() const;
};

// The 1-bit field at bit 1.
uint32_t Flags::FUN_141cfb380() const
{
    return (bits >> 1) & 1;
}
}   // namespace f4m_141cfb380

// @f4 0x141cfb390
namespace f4m_141cfb390 {
// FUN_141cfb390: returns the 16-bit value at +0x88.
// src: reasoned (name unknown)
struct Object_141cfb390 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint16_t value;  // 88

    uint16_t FUN_141cfb390();
};

uint16_t Object_141cfb390::FUN_141cfb390()
{
    return value;
}
}   // namespace f4m_141cfb390

// @f4 0x141cfb3a0
namespace f4m_141cfb3a0 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiPointerNiAVObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x141cfb3a0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerNiAVObjectArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<NiAVObject>* items = (NiPointer<NiAVObject>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<NiAVObject>();
            }
            size = 0;
        }
    } else {
        NiPointer<NiAVObject>* items = (NiPointer<NiAVObject>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<NiAVObject>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<NiAVObject>));
        size -= count;
    }
}
}   // namespace f4m_141cfb3a0

// @f4 0x141cfb480
namespace f4m_141cfb480 {
class NiAVObject;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141cfb480
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<NiAVObject> > BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<NiAVObject> >);
}   // namespace f4m_141cfb480

// @f4 0x141cfb4f0
namespace f4m_141cfb4f0 {
struct RefCounted;

struct ReferenceDispatch
{
    void (*destroy)(RefCounted*);
    void (*deleteThis)(RefCounted*);
};

struct RefCounted
{
    ReferenceDispatch* dispatch;
    volatile long references;
};

struct EntryReference
{
    RefCounted* object;

    void Release()
    {
        RefCounted* value = object;
        if (value && !_InterlockedDecrement(&value->references))
            value->dispatch->deleteThis(value);
    }
};

struct EntryIterator
{
    EntryReference* entry;

    EntryIterator(EntryReference* value) : entry(value) {}
    EntryIterator(const EntryIterator& other) : entry(other.entry) {}
};

void FUN_141b10d10(uint32_t* count, EntryReference* entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t entrySize);

struct ReferenceArray
{
    EntryReference* entries;
    size_t capacity;
    uint32_t count;

    uint32_t IndexOf(EntryIterator position)
    {
        return static_cast<uint32_t>(position.entry - entries);
    }

    EntryIterator FUN_141cfb4f0(const EntryIterator& position);
};

EntryIterator ReferenceArray::FUN_141cfb4f0(const EntryIterator& position)
{
    uint32_t index = IndexOf(position);
    uint32_t following = count - index - 1;
    uint32_t replacementCount = following < 1 ? following : 1;
    entries[index].Release();
    FUN_141b10d10(&count, entries, index, count - replacementCount, replacementCount, sizeof(EntryReference));
    --count;
    if (!count)
        return EntryIterator(0);
    return EntryIterator(entries + index);
}
}   // namespace f4m_141cfb4f0

// @f4 0x141cfb5c0
namespace f4m_141cfb5c0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_141cfb5c0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_141cfb5c0(PointerArray_141cfb5c0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_141cfb5c0

// @f4 0x141cfb6d0
namespace f4m_141cfb6d0 {
// The load stream (virtual 0x48 registers a loaded object).
class FUN_141cfb6d0_Stream
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08();
    virtual void Register(void* object); // 0x48

    void  FUN_141bb9920(void* id);  // reads a link id
    void* FUN_141ce1930(void* id);  // resolves a link id
};

// Reasoned: a node that loads its base data and a link to another object.
struct FUN_141cfb6d0_Node
{
    void FUN_141b94a40(FUN_141cfb6d0_Stream* stream); // the base load
    void FUN_141cfb6d0(FUN_141cfb6d0_Stream* stream);

    uint8_t unk00[0x10];
    void*   link; // 0x10
};

void FUN_141cfb6d0_Node::FUN_141cfb6d0(FUN_141cfb6d0_Stream* stream)
{
    FUN_141b94a40(stream);
    stream->FUN_141bb9920(&link);
    void* object = stream->FUN_141ce1930(link);
    if (object)
        stream->Register(object);
}
}   // namespace f4m_141cfb6d0

// @f4 0x141cfb720
namespace f4m_141cfb720 {
class BSReference;

void FUN_141cfb720(BSReference*)
{
}
}   // namespace f4m_141cfb720

// @f4 0x141cfb730
namespace f4m_141cfb730 {
class BSReference;

bool FUN_141cfb730(const BSReference*)
{
    return true;
}
}   // namespace f4m_141cfb730

// @f4 0x141cfb740
namespace f4m_141cfb740 {
extern "C" {
    void FUN_141b94a80(void* param);
    void FUN_141bb99c0(void* param1, void* param2);
}

void FUN_141cfb740(void* param_rcx, void* param_rdx) {
    FUN_141b94a80(param_rcx);
    void* arg_rdx = *(void**)((uint8_t*)param_rcx + 0x10);
    FUN_141bb99c0(param_rdx, arg_rdx);
}
}   // namespace f4m_141cfb740

// @f4 0x141cfb780
namespace f4m_141cfb780 {
uint64_t FUN_141b94a90();

bool FUN_141cfb780(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141b94a90();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        if (!(value2 == 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
            if (!(value3 == 0)) {
                const uint32_t callResult2 = static_cast<uint32_t>(_stricmp(reinterpret_cast<const char*>(value2), reinterpret_cast<const char*>(value3)));
                return callResult2 == 0;
            }
            return static_cast<bool>(0);
        }
        return static_cast<bool>(0);
    }
    return static_cast<bool>(0);
}
}   // namespace f4m_141cfb780

// @f4 0x141cfb7e0
namespace f4m_141cfb7e0 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class RefBase_FUN_141b94ee0
{
public:
    RefBase_FUN_141b94ee0() throw();
    virtual ~RefBase_FUN_141b94ee0();
    char pad08[0x10 - 0x8];
};

class BSReference : public RefBase_FUN_141b94ee0
{
public:
    BSReference() throw() : target(0) {}
    virtual ~BSReference();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* memory);

    static BSReference* FUN_141cfb7e0();

    void* target;       // 0x10
};

BSReference* BSReference::FUN_141cfb7e0()
{
    return new BSReference();
}
}   // namespace f4m_141cfb7e0

// @f4 0x141cfb850
namespace f4m_141cfb850 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct NamedBlock {
    void FUN_141cfb850(const char* text);

    uint8_t unk00[0x10];
    char* name;
};

// Replaces the block's name with a heap copy of text.
void NamedBlock::FUN_141cfb850(const char* text) {
    char* old = name;
    GetMemoryManager().Deallocate(old, false);
    name = 0;
    if (text) {
        size_t length = strlen(text);
        name = static_cast<char*>(GetMemoryManager().Allocate(length + 1, 0, false));
        if (name) {
            strcpy_s(name, length + 1, text);
        }
    }
}
}   // namespace f4m_141cfb850

// @f4 0x141cfb920
namespace f4m_141cfb920 {
void FUN_141b94a40(void*, void*);
void FUN_141bba070(void*);

void FUN_141cfb920(void* apArg1, void* apArg2)
{
    FUN_141b94a40(apArg1, apArg2);
    FUN_141bba070(apArg2);
}
}   // namespace f4m_141cfb920

// @f4 0x141cfb950
namespace f4m_141cfb950 {
struct ObjectStream;
struct SceneObject;
struct SceneNode;

typedef void (*AttachChild)(SceneNode* node, SceneObject* child, bool firstAvailable);

struct SceneNode
{
    const AttachChild* dispatch;
};

struct NodeReferenceStorage
{
    void* entries;
    uint32_t size;
    uint32_t capacity;
};

struct NodeReferences
{
    void* dispatch;
    uint32_t referenceCount;
    NodeReferenceStorage references;

    void FUN_141cfb950(ObjectStream* stream);
};

void FUN_141b94a50(NodeReferences* references, ObjectStream* stream);
uint32_t FUN_141bba200(ObjectStream* stream);
void FUN_141cfbdc0(NodeReferenceStorage* references, uint32_t count);
void* FUN_141bba1a0(ObjectStream* stream);

void NodeReferences::FUN_141cfb950(ObjectStream* stream)
{
    FUN_141b94a50(this, stream);
    const uint32_t linkCount = FUN_141bba200(stream);
    if (linkCount)
    {
        FUN_141cfbdc0(&references, linkCount);
        const uint32_t pairs = linkCount >> 1;
        if (pairs)
        {
            size_t pairCount = pairs;
            do
            {
                SceneNode* node = static_cast<SceneNode*>(FUN_141bba1a0(stream));
                SceneObject* child = static_cast<SceneObject*>(FUN_141bba1a0(stream));
                if (node && child)
                    node->dispatch[58](node, child, false);
            } while (--pairCount);
        }
    }
}
}   // namespace f4m_141cfb950

// @f4 0x141cfb9e0
namespace f4m_141cfb9e0 {
void FUN_141b94a60();

void FUN_141cfb9e0(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141cfb9e0

// @f4 0x141cfb9f0
namespace f4m_141cfb9f0 {
class NiObject;

class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28();
    virtual uint64_t Write(const void* apBuffer, uint32_t auiBytes);

    uint64_t uiAbsoluteCurrentPos;
};

class NiStream {
public:
    virtual ~NiStream();
    virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20(); virtual void V28();
    virtual void V30(); virtual void V38(); virtual void V40(); virtual void V48(); virtual void V50();
    virtual void SaveLinkID(const NiObject* apObject);

    unsigned char pad008[0x398];
    NiBinaryStream* pOstr;
};

class NiObject {
public:
    virtual ~NiObject();
    virtual void SaveBinary(NiStream& arStream);
    unsigned char pad08[0x8];
};

struct BSNodeReferenceEntry : public NiObject {
    unsigned char pad10[0x18];
    NiObject* pTarget;
};

class BSNodeReferences : public NiObject {
public:
    virtual void SaveBinary(NiStream& arStream);

    void* pUnk10;
    BSNodeReferenceEntry** ppEntries;
    uint32_t uiPad20;
    uint16_t usCount;
};

// src: PC_PDB_2019 0x141cfb9f0
void BSNodeReferences::SaveBinary(NiStream& arStream)
{
    NiObject::SaveBinary(arStream);
    unsigned int uiCount = usCount;
    NiBinaryStream* pOstr = arStream.pOstr;
    unsigned int uiLinks = uiCount * 2;
    pOstr->uiAbsoluteCurrentPos += pOstr->Write(&uiLinks, 4);
    for (unsigned int i = 0; i < uiCount; ++i) {
        BSNodeReferenceEntry* pEntry = ppEntries[i];
        if (pEntry) {
            arStream.SaveLinkID(pEntry->pTarget);
            arStream.SaveLinkID(pEntry);
        }
    }
}
}   // namespace f4m_141cfb9f0

// @f4 0x141cfba90
namespace f4m_141cfba90 {
class BSNodeReferences;

bool FUN_141cfba90(const BSNodeReferences*)
{
    return false;
}
}   // namespace f4m_141cfba90

// @f4 0x141cfbaa0
namespace f4m_141cfbaa0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, int32_t* state) throw();

class NiObjectBase_FUN_141b94ee0 {
public:
    NiObjectBase_FUN_141b94ee0() throw();
    virtual ~NiObjectBase_FUN_141b94ee0();
    uint32_t refCount;
};

class NiAVObject;

template <class T>
struct NiTPrimitiveArrayFields {
    NiTPrimitiveArrayFields() throw()
    {
        growBy = 0x10000;
        size = 0;
        data = 0;
    }
    T* data;
    uint32_t size;
    uint32_t growBy;
};

template <class T>
class NiTPrimitiveArray : public NiTPrimitiveArrayFields<T> {
public:
    NiTPrimitiveArray() throw() {}
    virtual ~NiTPrimitiveArray();
};

// src: RTTI (class name)
class BSNodeReferences : public NiObjectBase_FUN_141b94ee0 {
public:
    BSNodeReferences() throw() {}
    virtual ~BSNodeReferences();
    NiTPrimitiveArray<NiAVObject*> nodes;
};

BSNodeReferences* FUN_141cfbaa0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = DAT_1438cc980.Allocate(sizeof(BSNodeReferences), 0, false);
    if (memory)
        return new (memory) BSNodeReferences;
    return 0;
}
}   // namespace f4m_141cfbaa0

// @f4 0x141cfbb30
namespace f4m_141cfbb30 {
struct NiRTTI {
    const char* m_name;
    const NiRTTI* m_base;
};

extern "C" const NiRTTI DAT_145c08f38;  // NiAVObject RTTI.

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* type) const {
        for (const NiRTTI* candidate = GetRTTI(); candidate; candidate = candidate->m_base) {
            if (candidate == type)
                return true;
        }
        return false;
    }
};

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

private:
    BSFixedString m_kName;
    void* m_spControllers;
    void* m_extraData;
};

class NiNode;
class NiAVObject : public NiObjectNET {
public:
    NiNode* GetParent() const { return m_pkParent; }

private:
    NiNode* m_pkParent;
};

class NiNode : public NiAVObject {};

class BSStream {
public:
    NiObjectNET* GetObjectReference(const char* name);
};

template <class T> class NiTMallocInterface;
template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    void SetSize(unsigned int size);

    void SetAtGrow(unsigned int index, const T& element) {
        if (index >= m_usMaxSize)
            SetSize(index + m_usGrowBy);
        if (index >= m_usSize) {
            ++m_usESize;
            m_usSize = static_cast<unsigned short>(index + 1);
        } else if (!m_pBase[index]) {
            ++m_usESize;
        }
        m_pBase[index] = element;
    }

    void Add(const T& element) { SetAtGrow(m_usSize, element); }

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class BSNodeReferences : public NiObject {
protected:
    bool AddParentRef(BSStream& stream, NiObject* object);

private:
    NiTArray<NiAVObject*, NiTMallocInterface<NiAVObject*>> m_parentReferences;
};

// src: PC_PDB_2019 0x141cfbb30
bool BSNodeReferences::AddParentRef(BSStream& stream, NiObject* object) {
    if (object) {
        NiAVObject* child = object->IsKindOf(&DAT_145c08f38) ? static_cast<NiAVObject*>(object) : nullptr;
        if (child) {
            NiNode* parent = child->GetParent();
            if (parent && stream.GetObjectReference(parent->GetName().QString())) {
                m_parentReferences.Add(child);
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_141cfbb30

// @f4 0x141cfbc30
namespace f4m_141cfbc30 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cfb7e0();

void FUN_141cfbc30(void)
{
    FUN_141cfb7e0();
    return;
}
}   // namespace f4m_141cfbc30

// @f4 0x141cfbc40
namespace f4m_141cfbc40 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141cfbaa0();

void FUN_141cfbc40(void)
{
    FUN_141cfbaa0();
    return;
}
}   // namespace f4m_141cfbc40

// @f4 0x141cfbc50
namespace f4m_141cfbc50 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 uiValue;
};
extern void* DAT_142e32838[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_141cfbc50(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142e32838;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141cfbc50

// @f4 0x141cfbc80
namespace f4m_141cfbc80 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void FUN_141cfbdc0(unsigned int capacity);
    void FUN_141cfbd00(unsigned int index, char*& element);
    unsigned int FUN_141cfbc80(char*& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::FUN_141cfbc80(char*& element)
{
    unsigned int index = size;
    if (index >= capacity)
        FUN_141cfbdc0(index + growth);
    FUN_141cfbd00(index, element);
    return index;
}
}   // namespace f4m_141cfbc80

// @f4 0x141cfbd00
namespace f4m_141cfbd00 {
// src: New Vegas Pointer-array FUN_141cfbd00 with occupied-entry count reference.
struct PointerArray {
    virtual ~PointerArray();
    char** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void FUN_141cfbd00(unsigned int uiIndex, char* const& element);
};
void PointerArray::FUN_141cfbd00(unsigned int uiIndex, char* const& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != 0)
                m_usESize++;
        }
        else
        {
            if (element != 0)
            {
                if (m_pBase[uiIndex] == 0)
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != 0)
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
}   // namespace f4m_141cfbd00

// @f4 0x141cfbd70
namespace f4m_141cfbd70 {
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void FUN_141cfbdc0(unsigned int capacity);
    void FUN_141cfbd00(unsigned int index, char* const& element);
    unsigned int FUN_141cfbd70(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::FUN_141cfbd70(unsigned int index, char* const& element)
{
    if (index >= capacity)
        FUN_141cfbdc0(index + growth);
    FUN_141cfbd00(index, element);
    return index;
}
}   // namespace f4m_141cfbd70

// @f4 0x141cfbdc0
namespace f4m_141cfbdc0 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void FUN_141cfbdc0(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(FUN_141b3d6c0(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    FUN_141b3d920(oldData);
}
}   // namespace f4m_141cfbdc0

// @f4 0x141cfbeb0
namespace f4m_141cfbeb0 {
struct Object;
struct Result2;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

struct Result2
{
	char pad00[0x38];
	unsigned int u38;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
Result2* FUN_141cfc0e0(unsigned __int64);
void FUN_141c64e00(Object*, Result2*, unsigned __int64);

Result2* FUN_141cfbeb0(Object* apThis, unsigned __int64 auiArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x58, 0, false);
	Result2* v0;
	if (r1)
	{
	Result2* r2 = FUN_141cfc0e0(r1);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	FUN_141c64e00(apThis, v0, auiArg1);
	v0->u38 = apThis->u38;
	return v0;
}
}   // namespace f4m_141cfbeb0

// @f4 0x141cfbf40
namespace f4m_141cfbf40 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
};

void FUN_141c64e00();

void FUN_141cfbf40(Object* apThis, Arg1* apArg1)
{
	FUN_141c64e00();
	unsigned int v0 = apThis->u38;
	apArg1->u38 = v0;
}
}   // namespace f4m_141cfbf40

// @f4 0x141cfbf70
namespace f4m_141cfbf70 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x38.  src: reasoned name
struct Record {
    char unknown000[0x38];
    uint32_t value;

    void FUN_141cfbf70(File* file);
};

void FUN_141c64e40(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141cfbf70(File* file)
{
    FUN_141c64e40(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141cfbf70

// @f4 0x141cfbfc0
namespace f4m_141cfbfc0 {
void FUN_141c64ee0();

void FUN_141cfbfc0(void)
{
    FUN_141c64ee0();
    return;
}
}   // namespace f4m_141cfbfc0

// @f4 0x141cfbfd0
namespace f4m_141cfbfd0 {
void FUN_141c64f10();

void FUN_141cfbfd0(void)
{
    FUN_141c64f10();
    return;
}
}   // namespace f4m_141cfbfd0

// @f4 0x141cfbfe0
namespace f4m_141cfbfe0 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x38.  src: reasoned name
struct Record {
    char unknown000[0x38];
    uint32_t value;

    void FUN_141cfbfe0(File* file);
};

void FUN_141c64f60(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::FUN_141cfbfe0(File* file)
{
    FUN_141c64f60(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_141cfbfe0
