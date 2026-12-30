// src/f4staging/f4blk_1411f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1411f4230
namespace f4m_1411f4230 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_1411f4230(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_1411f4230

// @f4 0x1411f4290
namespace f4m_1411f4290 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_1411f4290(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_1411f4290

// @f4 0x1411f4580
namespace f4m_1411f4580 {
struct CombatPathingDebugData_PathData;  // CombatPathingDebugData::PathData

// BSTArray<CombatPathingDebugData::PathData*, BSTArrayHeapAllocator>
struct CombatPathingDebugData_PathDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatPathingDebugData_PathDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f4580

// @f4 0x1411f45b0
namespace f4m_1411f45b0 {
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUchar;  // BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>

// BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>,BSTTuple<uchar,uchar>>, BSTArrayHeapAllocator>
struct BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSTTupleBSNavmeshTriLocationBSNavmeshTriLocationBSTTupleUcharUcharArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f45b0

// @f4 0x1411f45e0
namespace f4m_1411f45e0 {
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocation;  // BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>

// BSTArray<BSTTuple<BSNavmeshTriLocation,BSNavmeshTriLocation>, BSTArrayHeapAllocator>
struct BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSNavmeshTriLocationBSNavmeshTriLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f45e0

// @f4 0x1411f4610
namespace f4m_1411f4610 {
struct BSNavmeshEdgeHandle;  // BSNavmeshEdgeHandle

// BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshEdgeHandleArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f4610

// @f4 0x1411f4640
namespace f4m_1411f4640 {
struct BSNavmeshTriLocation;  // BSNavmeshTriLocation

// BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSNavmeshTriLocationArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1411f4640

// @f4 0x1411f4670
namespace f4m_1411f4670 {
struct ArrayEntry {
    uint64_t storage[7];
    void FUN_1424891c0();
};

struct EntryArray {
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void FUN_141b111f0();
    void FUN_1411f4670(bool releaseStorage);
};

void EntryArray::FUN_1411f4670(bool releaseStorage)
{
    ArrayEntry* entry = entries;
    if (entry) {
        uint32_t entryCount = count;
        if (entryCount) {
            size_t remaining = entryCount;
            do {
                entry->FUN_1424891c0();
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
            FUN_141b111f0();
        count = 0;
    }
}
}   // namespace f4m_1411f4670

// @f4 0x1411f46e0
namespace f4m_1411f46e0 {
extern "C" void FUN_1424891c0(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_1411f46e0(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1424891c0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1411f46e0

// @f4 0x1411f48e0
namespace f4m_1411f48e0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* manager, int* state);

// src: RTTI
class BSPathingRequest
{
public:
    virtual void Dummy0();
    char pad08[0x140 - 8];
};

class BSPathingRequest_FUN_1424c1f50
{
public:
    BSPathingRequest_FUN_1424c1f50() throw();
    virtual void Dummy0();
    char pad08[0x140 - 8];
};

struct Ptr_1411f48e0 { Ptr_1411f48e0() throw() : p(0) {} void* p; };

struct Limits_1411f48e0 { Limits_1411f48e0() throw() : lo(3.402823466e+38f), hi(3.402823466e+38f) {} float lo; float hi; };

class __declspec(novtable) Mid_1411f48e0 : public BSPathingRequest_FUN_1424c1f50
{
public:
    Mid_1411f48e0() throw()
        : field140(0), field148(0), field158(0), field160(0) {}
    void* field140;
    uint32_t field148;
    Limits_1411f48e0 limits;
    void* field158;
    void* field160;
};

// src: RTTI (vtable ??_7CombatPathingRequestAdapter@@6B@)
class CombatPathingRequestAdapter : public Mid_1411f48e0
{
public:
    CombatPathingRequestAdapter() throw() {}
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
    virtual void Dummy0();

    Ptr_1411f48e0 field168;
};

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* FUN_1411f48e0();
};

template <>
BSPathingRequest* BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>::FUN_1411f48e0()
{
    return (BSPathingRequest*)new CombatPathingRequestAdapter();
}
}   // namespace f4m_1411f48e0

// @f4 0x1411f4980
namespace f4m_1411f4980 {
class MemoryManager;
class CombatPathingRequestMultiGoal;
class BSPathingRequest;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern CombatPathingRequestMultiGoal* FUN_1411f2280(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual CombatPathingRequestMultiGoal* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
CombatPathingRequestMultiGoal* BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x1a0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1411f2280(storage);
    }
    return nullptr;
}
}   // namespace f4m_1411f4980

// @f4 0x1411f49d0
namespace f4m_1411f49d0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, unsigned*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class IMovementParameters;
class BSPathingAvoidNodeArray;
class BSPathingStart;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

struct BSPathingRequest;
extern void FUN_1424c1f50(BSPathingRequest*) throw();
struct __declspec(novtable) BSPathingRequest {
    BSPathingRequest() { FUN_1424c1f50(this); }
    virtual ~BSPathingRequest();
    unsigned refCount;
    unsigned __int64 Start[7];
    BSPathingGoal Goal;
    struct {
        BSPathingAvoidNodeArray* spAvoidNodeArray;
        unsigned __int64 AreaRestrictions[2];
    } Restrictions;
    unsigned __int64 SearchParameters[2];
    struct {
        unsigned __int64 movementAttributes[3];
        unsigned uiFlags;
    } ActorAttributes;
    struct {
        unsigned __int64 Actors[3];
        unsigned uiFlags;
    } ActorAvoidanceParameters;
    IMovementParameters* spDefaultParameters;
    unsigned __int64 MeanderSettings[3];
    BSTArray<BSPathingStart, BSTArrayHeapAllocator> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};


class CombatPathingSearchArea;
class BSPathingSolution;

class Actor;
template<unsigned Bits, unsigned AgeShift>
class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T, class H> class BSPointerHandle { H handle; };
template<class T> class CombatFlagsT {
    T value;
public:
    CombatFlagsT() : value(0) {}
};
template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(0) {}
};

class __declspec(novtable) CombatPathingRequest : public BSPathingRequest {
protected:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight, fSearchRadius, fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spUpdatingPath;
    CombatPathingRequest()
        : fTargetHeight(0.0f), fSearchRadius(FLT_MAX), fSearchDistance(FLT_MAX) {}
};
class CombatPathingRequestStandard : public CombatPathingRequest {
public:
    virtual ~CombatPathingRequestStandard();
};
template<class T> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};
template<class D, class B> class BSTDerivedCreator : public IBSTCreator<B> {
public:
    virtual B* Create() const;
};

template<>
// src: PC_PDB_2019 0x1411f49d0
BSPathingRequest* BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(CombatPathingRequestStandard), 0, false);
    return new (storage) CombatPathingRequestStandard;
}
}   // namespace f4m_1411f49d0

// @f4 0x1411f4b00
namespace f4m_1411f4b00 {
class CombatPathingGoalPolicyCharge
{
};

class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int flags;

public:
    void* FUN_1411f4b00(void* arg1);
};

void* FUN_1411f0920(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::FUN_1411f4b00(void* arg1)
{
    unsigned char bit = (this->flags >> 1) & 1;
    if (bit)
        return FUN_1411f0920(this, arg1);
    return FUN_1411f0920(this, arg1);
}
}   // namespace f4m_1411f4b00

// @f4 0x1411f4b10
namespace f4m_1411f4b10 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>
extern char DAT_142d7a968;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1411f4b10
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1411f4b10
{
    void* vtbl;
    Owner_FUN_1411f4b10* owner;
};

struct Search_FUN_1411f4b10
{
    void* vtbl;
};

void FUN_1411f1f20(void* memory, PathBuilder_FUN_1411f4b10* builder, Owner_FUN_1411f4b10** owner);
Search_FUN_1411f4b10* FUN_1411f2020(void* memory, PathBuilder_FUN_1411f4b10* builder, Owner_FUN_1411f4b10** owner);

Search_FUN_1411f4b10* FUN_1411f4b10(PathBuilder_FUN_1411f4b10* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x210, 0, false);
            if (memory)
                return FUN_1411f2020(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1411f4b10* search = (Search_FUN_1411f4b10*)FUN_141b0efd0(&DAT_1438cc980, 0x218, 0, false);
            if (search)
            {
                FUN_1411f1f20(search, self, &self->owner);
                search->vtbl = &DAT_142d7a968;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1411f4b10
