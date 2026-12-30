// Functions of shared/pathfinding/searches/PathingRequestClosestGoal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <atomic>
#include "shared/Factory.h"
#include "shared/FixedString.h"
#include "shared/PolymorphicObject.h"
#include "BSPathingLocation.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/BSPathingRequest.h"
#include "types/BSPathingStreamWrite.h"
#include "types/BSPathingSolution.h"
#include "enums/BSCRC32.h"

// @f4 0x14078ef20  shared/pathfinding/searches/PathingRequestClosestGoal.cpp:41
namespace ns_PathingRequestClosestGoal_ctor {
class BSPathingDebugInterface;

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* request) const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);
    virtual void DebugDraw(BSPathingDebugInterface& debug) const;
    virtual void DebugInfo(BSPathingDebugInterface& debug) const;
    virtual bool UpdateRequest();

private:
    unsigned char requestState[0x138];
};

class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();
    virtual ~PathingRequest();
    virtual unsigned int GetType() const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);
};

// The shared array declarations do not yet expose these constructors.
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class PathingRequestClosestGoal : public PathingRequest {
public:
    PathingRequestClosestGoal();
    virtual ~PathingRequestClosestGoal();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* request) const;
    virtual void Write(BSPathingStreamWrite& stream) const;
    virtual void Read(BSPathingStreamRead& stream);

private:
    BSTArray<BSPathingLocation, BSTArrayHeapAllocator> goals;
    unsigned int closestGoalIndex;
};

// src: PC_PDB_2019 0x14078ef20
PathingRequestClosestGoal::PathingRequestClosestGoal() : closestGoalIndex(-1) {}
}   // namespace ns_PathingRequestClosestGoal_ctor

// @f4 0x14078efa0  shared/pathfinding/searches/PathingRequestClosestGoal.cpp:48
extern "C" void BSPathingRequest_CopyTo(void* self, void* other);
extern "C" void BSTArray_CopyTo_BSPathingLocation(void* self, void* other);

extern "C" void PathingRequestClosestGoal_CopyTo(void* self, void* other)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self);
    uint8_t* rdi = reinterpret_cast<uint8_t*>(other);
    BSPathingRequest_CopyTo(rbx, rdi);
    BSTArray_CopyTo_BSPathingLocation(rbx + 0x140, rdi + 0x140);
    *reinterpret_cast<uint32_t*>(rdi + 0x158) = *reinterpret_cast<uint32_t*>(rbx + 0x158);
}

// @f4 0x14078eff0  shared/pathfinding/searches/PathingRequestClosestGoal.cpp:67
namespace ns_PathingRequestClosestGoal_GetType {
extern int icrc_PathingRequestClosestGoal;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestClosestGoal_GetType()
{
    if (icrc_PathingRequestClosestGoal == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestClosestGoal, "PathingRequestClosestGoal", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestClosestGoal;
}
}   // namespace ns_PathingRequestClosestGoal_GetType

// @f4 0x14078f030  shared/pathfinding/searches/PathingRequestClosestGoal.cpp:74
namespace ns_PathingRequestClosestGoal_GetClassType {
extern int icrc_PathingRequestClosestGoal;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestClosestGoal_GetClassType()
{
    if (icrc_PathingRequestClosestGoal == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestClosestGoal, "PathingRequestClosestGoal", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestClosestGoal;
}
}   // namespace ns_PathingRequestClosestGoal_GetClassType

// @f4 0x14078f070  shared/pathfinding/searches/PathingRequestClosestGoal.cpp:85
namespace ns_PathingRequestClosestGoal_Write {
struct PathingRequestClosestGoal;
struct BSPathingStreamWrite;

struct PathingRequestClosestGoal
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
    uint8_t pad148[0x8];
    int m150; // +0x150
    uint8_t pad154[0x4];
    int m158; // +0x158
};

struct BSPathingStreamWrite
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20(int);
};

void* PathingRequest_Write(void*, void*);
void* BSPathingLocation_Write(void*, void*);

void PathingRequestClosestGoal_Write(PathingRequestClosestGoal* apArg1, BSPathingStreamWrite* arStream)
{
    PathingRequest_Write(apArg1, arStream);
    int value2 = apArg1->m150;
    arStream->unk20(apArg1->m150);
    unsigned __int64 value7 = value2;
    if (value2 != 0)
    {
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)value2;
        do
        {
            BSPathingLocation_Write((uint8_t*)apArg1->m140 + cur, arStream);
            cur = cur + 0x30;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        value7 = cur2;
    }
    arStream->unk20(apArg1->m158);
}
}   // namespace ns_PathingRequestClosestGoal_Write

// @f4 0x14078f100  shared/pathfinding/searches/PathingRequestClosestGoal.cpp:98
namespace ns_PathingRequestClosestGoal_Read {
struct PathingRequestClosestGoal;
class BSPathingStreamRead;

struct Member140_Object
{
	char data[0x18];
};

struct Member158_Object
{
	char data[0x8];
};

struct PathingRequestClosestGoal
{
	char pad00[0x140];
	Member140_Object k140;
	Member158_Object k158;
};

class BSPathingStreamRead
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4(void*);
};

void PathingRequest_Read();
void BSPathingStream_Trait_Read_BSPathingLocation(BSPathingStreamRead*, void*);

void PathingRequestClosestGoal_Read(PathingRequestClosestGoal* apThis, BSPathingStreamRead& arStream)
{
	PathingRequest_Read();
	BSPathingStream_Trait_Read_BSPathingLocation(&arStream, &apThis->k140);
	arStream.V4(&apThis->k158);
}
}   // namespace ns_PathingRequestClosestGoal_Read

// @f4 0x14078f7a0  bscore/BSTArray.inl:1352
void BSPathingLocation_ctor_2(void* entry, void* context);

struct Slot
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

struct SlotTable
{
    Slot* slots;
};

void BSTArray_ConstructItems_BSPathingLocation(SlotTable* table, uint32_t startIndex, uint32_t count, void* context)
{
    Slot* slot = &table->slots[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot)
            BSPathingLocation_ctor_2(slot, context);
        ++slot;
    }
}

// @f4 0x14078f800  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSPathingLocation_BSScrapArrayAllocator {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    uint8_t reserved[0x30];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14078f800
template <>
template <>
bool BSTArray<BSPathingLocation, BSScrapArrayAllocator>::CopyTo<BSPathingLocation, BSTArrayHeapAllocator>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingLocation))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSPathingLocation_BSScrapArrayAllocator

// @f4 0x14078f940  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSPathingLocation {
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    uint8_t reserved[0x30];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x14078f940
template <>
template <>
bool BSTArray<BSPathingLocation, BSTArrayHeapAllocator>::CopyTo<BSPathingLocation, BSTArrayHeapAllocator>(BSTArray<BSPathingLocation, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray[uiIndex++] = *it;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSPathingLocation))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_BSPathingLocation

// @f4 0x14078fa80  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSTArray_BSPathingLocation {
extern "C" void BSPathingLocation_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_BSTArray_BSPathingLocation(void* dst, uint8_t* arVal)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arVal + 0x10);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[0x20 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSPathingLocation_Write(*reinterpret_cast<uint8_t**>(arVal) + off, dst);
            off += 0x30;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSTArray_BSPathingLocation

// @f4 0x14078fae0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestClosestGoal {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_PathingRequestClosestGoal[];
extern const void* const AutoRegisterCreator_vftable_PathingRequestClosestGoal[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_PathingRequestClosestGoal(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_PathingRequestClosestGoal(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_PathingRequestClosestGoal;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(BSTSingletonImplicit_QInstance_BSPathingRequest()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_PathingRequestClosestGoal;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestClosestGoal

// @f4 0x14078fb30  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestClosestGoal {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestClosestGoal;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestClosestGoal

// @f4 0x14078fb80  bspathfinding/BSPathfind.h:553
class PathingRequestClosestGoal
{
public:
    struct PathBuilder;
};

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestClosestGoal, PathingRequestClosestGoal::PathBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestClosestGoal, PathingRequestClosestGoal::PathBuilder>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x14078fc40  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosestGoal {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestClosestGoal;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestClosestGoal;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosestGoal(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestClosestGoal;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestClosestGoal;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosestGoal

// @f4 0x14078fd00  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_ctor_PathingRequestClosestGoal {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSFastNavmeshEdgeHandle>: a BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>.
class BSFastNavmeshEdgeHandleScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshEdgeHandleScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshEdgeHandleScrapArray* BSFastNavmeshEdgeHandleScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_ctor_PathingRequestClosestGoal

// @f4 0x14078fd70  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSFastNavmeshTriLocation_ctor_PathingRequestClosestGoal {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows BSScrapArray<BSFastNavmeshTriLocation> here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// Scrap allocator state: a spin lock, the current block and its capacity.  src: RTTI vtable name
class BSScrapArrayAllocator {
public:
    PairOfUInt32 lock;
    void* block;
    uint32_t capacity;
};

void BSTArrayBase_ctor(void* array);
void BSTArrayBase_InitialReserve(void* array, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// A BSTArray whose storage comes from the process-wide scrap allocator.  src: RTTI vtable name
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase array;
    BSScrapArray(uint32_t capacity);
};

BSScrapArray::BSScrapArray(uint32_t auiReserveSize) {
    lock.first = 0;
    lock.second = 0;
    block = 0;
    this->capacity = 0;
    BSTArrayBase_ctor(&array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&array, &functor, auiReserveSize, 0x20);
}
}   // namespace ns_BSScrapArray_BSFastNavmeshTriLocation_ctor_PathingRequestClosestGoal

// @f4 0x14078fde0  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_BSPathingSolution_ctor {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_BSPathingSolution_BSScrapArrayAllocator_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_BSPathingSolution_ctor(Object* object, uint32_t auiReserveSize, uint32_t auiInitialSize)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_BSPathingSolution_BSScrapArrayAllocator_InitialSetup(object, auiReserveSize, auiInitialSize);
    return object;
}
}   // namespace ns_BSScrapArray_BSPathingSolution_ctor

// @f4 0x14078fe30  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_PathingRequestClosestGoal {
struct BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_PathingRequestClosestGoal_Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// Constructor: clears the scrap allocator, initialises the array base and reserves room for the requested count of 24-byte items.
BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_PathingRequestClosestGoal_Array* BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_PathingRequestClosestGoal(BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_PathingRequestClosestGoal_Array* array, uint32_t aiReserveSize)
{
    array->allocator.heap = 0;
    array->allocator.data = 0;
    array->allocator.capacity = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, aiReserveSize, 0x18);
    return array;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_PathingRequestClosestGoal

// @f4 0x14078fea0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_PathingRequestClosestGoal {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>
class BSFastNavmeshTriLocationScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSFastNavmeshTriLocationScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSFastNavmeshTriLocationScrapBSTArray* BSFastNavmeshTriLocationScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 32  /* sizeof(BSFastNavmeshTriLocation) */);
    return this;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_PathingRequestClosestGoal

// @f4 0x14078ff10  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSPathingLocation_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_ctor

// @f4 0x14078ff30  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_ctor {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_BSPathingSolution_BSScrapArrayAllocator_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_BSPathingSolution_BSScrapArrayAllocator_ctor(Object* object, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_BSPathingSolution_BSScrapArrayAllocator_InitialSetup(object, aiReserveSize, aiInitialSize);
    return object;
}
}   // namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_ctor

// @f4 0x140790000
extern void BSPathingSolution_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_BSPathingSolution_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingSolution_dtor(data);
                data += 0xb0;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}

// @f4 0x140790060  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_dtor {
extern void BSPathingLocation_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSPathingLocation_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x30;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_dtor

// @f4 0x1407900d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_dtor {
extern void BSPathingSolution_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSTArray_BSPathingSolution_BSScrapArrayAllocator_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingSolution_dtor(data);
                data += 0xb0;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_dtor

// @f4 0x140790170
namespace ns_PathingRequestClosestGoal_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct Element {
    void BSPathingLocation_dtor();
    uint8_t unk00[0x30];
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Destroy() {
        T* items = static_cast<T*>(data);
        if (items) {
            uint32_t count = size;
            if (count) {
                T* cur = items;
                size_t remaining = count;
                do {
                    cur->BSPathingLocation_dtor();
                    ++cur;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct PathingRequestClosestGoal;
void PathingRequest_dtor(PathingRequestClosestGoal* owner);

struct PathingRequestClosestGoal {
    void PathingRequestClosestGoal_dtor();

    uint8_t unk000[0x140];
    Array<Element> elements;
};

// Destroys the element array, then the base part.
void PathingRequestClosestGoal::PathingRequestClosestGoal_dtor() {
    elements.Destroy();
    PathingRequest_dtor(this);
}
}   // namespace ns_PathingRequestClosestGoal_dtor

// @f4 0x140790260
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestClosestGoal {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestClosestGoal(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestClosestGoal

// @f4 0x1407902b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestClosestGoal {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestClosestGoal(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestClosestGoal

// @f4 0x140790300
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestClosestGoal {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PathBuilderFactory {
    void* vtable;
};

// Stores the factory base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestClosestGoal(PathBuilderFactory* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestClosestGoal

// @f4 0x140790350
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestClosestGoal {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestClosestGoal(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestClosestGoal

// @f4 0x1407903a0

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PathingRequestClosestGoal, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestClosestGoal_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1407903f0
namespace ns_PathingRequestClosestGoal_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequestClosestGoal_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestClosestGoal_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PathingRequestClosestGoal_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PathingRequestClosestGoal_scalar_deleting_dtor

// @f4 0x1407904e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_AddUninitialized {
struct BSPathingLocation;  // BSPathingLocation

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSPathingLocation) */);
}
}   // namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140790520  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestClosestGoal {
typedef uint64_t vfunc_t(...);

class MemoryManager;
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestClosestGoal(uint8_t *self,int64_t *a1, uint8_t *a3);
class MemoryManager {
    friend bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestClosestGoal(uint8_t *self,int64_t *a1, uint8_t *a3);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t icrc_PathingRequestClosestGoal;
bool PathingRequestClosestGoal_PathBuilder_BuildPath(uint8_t *, uint8_t *, uint8_t *);

void BSPathingSolution_dtor(uint8_t *);

bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestClosestGoal(uint8_t *self,int64_t *aspRequest, uint8_t *aspRetSolution)
{
    int *v1;
    int64_t *v2;
    uint64_t *v3;
    uint8_t *this_00;
    int v4;
    bool v5;
    int v6;
    uint64_t *spreq;

    v2 = (int64_t *)*aspRequest;
    if (v2 != (int64_t *)0x0) {
        if (icrc_PathingRequestClosestGoal == 0) {
            BSCRC32::GenerateCRC(*(unsigned int *)((uint32_t *)&icrc_PathingRequestClosestGoal), (char const *__restrict)("PathingRequestClosestGoal"), (BSCRC32::ForceCaseMode)(0), 0);
        }
        v4 = icrc_PathingRequestClosestGoal;
        v6 = (int)((*(vfunc_t *)(*(vfunc_t **)(*v2 + 8)))(v2));
        if (v6 == v4) {
            v3 = (uint64_t *)*aspRequest;
            spreq = v3;
            if (v3 != (uint64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 1));
            }
            v5 = PathingRequestClosestGoal_PathBuilder_BuildPath((uint8_t *)(self + 8), (uint8_t *)&spreq,aspRetSolution);
            if (v3 != (uint64_t *)0x0) {
                v1 = (int *)(v3 + 1);
                if (_InterlockedDecrement((long *)&*v1) == 0) {
                    (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
                }
            }
            goto LAB;
        }
    }
    v5 = false;
LAB:
    this_00 = *(uint8_t **)aspRetSolution;
    if (this_00 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*this_00) == 0) {
            BSPathingSolution_dtor(this_00);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_00), false);
        }
    }
    return v5;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestClosestGoal

// @f4 0x140790630  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_Clear {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSPathingLocation_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_Clear

// @f4 0x1407906a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_Clear {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);

struct Container {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t size;
};

extern "C" void BSTArray_BSPathingSolution_BSScrapArrayAllocator_Clear(Container* self, uint8_t abFreeMemory)
{
    void* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                BSPathingSolution_dtor(p);
                p += 0xb0;
            }
        }
        if (abFreeMemory != 0) {
            BSScrapArrayAllocator_Deallocate(self);
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_Clear

// @f4 0x140790710  bscore/BSTArray.inl:1313
namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_ConstructDefaultItems {
// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_ctor();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPathingLocationArray::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        if (item) {
            item->BSPathingLocation_ctor();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x140790760  bscore/BSTArray.inl:1313
namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_ConstructDefaultItems {

// The dynamic array of elements: the heap allocator owns the block, the base holds the count.
// src: reasoned name (shared BSTArray heap allocator followed by the shared element count)
class ElementArray : public BSTArrayBase, public BSTArrayHeapAllocator
{
public:
    void BSTArray_BSPathingSolution_BSScrapArrayAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

void BSPathingSolution_ctor(BSPathingSolution* element);

// Default-constructs count elements of the block, starting at the given index.
void ElementArray::BSTArray_BSPathingSolution_BSScrapArrayAllocator_ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPathingSolution* element = static_cast<BSPathingSolution*>(data) + aiStartIndex;
    if (aiCount == 0)
        return;
    uint64_t remaining = aiCount;
    do {
        if (element)
            BSPathingSolution_ctor(element);
        ++element;
    } while (--remaining);
}
}   // namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_ConstructDefaultItems

// @f4 0x140790840  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestClosestGoal_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140790860  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_DestructItems {
// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::~BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_dtor();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingLocationArray::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->BSPathingLocation_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_DestructItems

// @f4 0x1407908a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_DestructItems {
void BSPathingSolution_dtor(void* element);

struct Element176
{
    uint8_t unk00[0xb0];
};

struct ElementOwner
{
    uint64_t unk00;
    Element176* elements;
};

void BSTArray_BSPathingSolution_BSScrapArrayAllocator_DestructItems(ElementOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element176* element = &owner->elements[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSPathingSolution_dtor(element);
        ++element;
    }
}
}   // namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_DestructItems

// @f4 0x1407908f0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSPathingSolution_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSPathingSolution_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 176);
}
}   // namespace ns_BSTArray_BSPathingSolution_BSScrapArrayAllocator_InitialReserve

// @f4 0x140790a00  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSPathingLocation {
// The object that reports the entry count.  src: reasoned name
struct BSPathingStreamRead {
    virtual void slot0();                     // +0x00
    virtual void slot1();                     // +0x08
    virtual void slot2();                     // +0x10
    virtual void slot3();                     // +0x18
    virtual void GetCount(uint32_t* pCount);  // +0x20
};

// One 0x30-byte entry.  src: reasoned name
struct Entry {
    uint8_t m_auData[0x30];
};

// The entry array: the data block at +0x00.  src: reasoned name
struct EntryArray {
    Entry* m_pData;   // +0x00
};

// Prepares the array for the requested entry count.  src: traced callee
extern "C" void BSTArray_BSPathingLocation_BSTArrayHeapAllocator_SetSize(EntryArray* pArray, uint32_t uiCount);
// Builds one entry.  src: traced callee
extern "C" void BSPathingLocation_Read(Entry* pEntry, BSPathingStreamRead* pSource);

// Rebuilds every entry from the source.  src: reasoned name
bool BSPathingStream_Trait_Read_BSPathingLocation(BSPathingStreamRead* pSource, EntryArray* arRetVal)
{
    uint32_t uiCount;
    pSource->GetCount(&uiCount);

    BSTArray_BSPathingLocation_BSTArrayHeapAllocator_SetSize(arRetVal, uiCount);

    for (uint32_t i = 0; i < uiCount; ++i)
        BSPathingLocation_Read(&arRetVal->m_pData[i], pSource);

    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSPathingLocation

// @f4 0x140790ad0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSPathingLocation_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSPathingLocation_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 48);
}
}   // namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140790b10  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_SetSize {
struct PathingLocation
{
    char bytes[0x30];
};

void BSPathingLocation_dtor(PathingLocation* item);
bool BSTArrayHeapAllocator_Allocate(void* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

class BSPathingLocationArray
{
public:
    bool BSTArray_BSPathingLocation_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
    void ConstructDefaultItems(uint32_t start, uint32_t count);
    void DestructItems(uint32_t start, uint32_t count);

    PathingLocation* data;    // 0x00
    uint32_t capacity;                  // 0x08
    uint32_t pad0c;
    uint32_t size;                      // 0x10
};

bool BSPathingLocationArray::BSTArray_BSPathingLocation_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        PathingLocation* item = data;
        if (item)
        {
            if (size)
            {
                uint64_t n = size;
                do
                {
                    BSPathingLocation_dtor(item);
                    ++item;
                } while (--n);
            }
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 0x30);
            else
                ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 0x30);
            if (ok)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_BSPathingLocation_BSTArrayHeapAllocator_SetSize

// @f4 0x140790c00  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSPathingLocation {
extern "C" void BSPathingLocation_Write(void* elem, void* dst);

uint8_t BSPathingStream_Trait_Write_BSPathingLocation(void* arStream, uint8_t* arVal)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arVal + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(arStream))[32 / 8](arStream, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSPathingLocation_Write(*reinterpret_cast<uint8_t**>(arVal) + off, arStream);
            off += 48;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSPathingLocation

// @f4 0x142a65ea0  bscore/bscoremath.h:47
extern float DEG_1_PathingRequestClosestGoal;
extern float DEG_15_PathingRequestClosestGoal;

// Derives one global setting from another at startup.
void init_DEG_15_PathingRequestClosestGoal()
{
    DEG_15_PathingRequestClosestGoal = DEG_1_PathingRequestClosestGoal * 15.0f;
}

// @f4 0x142a65ec0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PathingRequestClosestGoal {
extern float DEG_TO_RAD_PathingRequestClosestGoal;
extern float DEG_1_PathingRequestClosestGoal;

void init_DEG_1_PathingRequestClosestGoal()
{
    DEG_1_PathingRequestClosestGoal = DEG_TO_RAD_PathingRequestClosestGoal;
}
}   // namespace ns_init_DEG_1_PathingRequestClosestGoal

// @f4 0x142a65ee0  shared/pathfinding/searches/PathingRequestClosestGoal.cpp:33
namespace ns_init_autoRegisterPathBuilderClosestGoal {
extern int icrc_PathingRequestClosestGoal;
extern unsigned char autoRegisterPathBuilderClosestGoal[];
void AutoRegisterPathBuilderFactory_ctor_PathingRequestClosestGoal(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathBuilderClosestGoal();

void init_autoRegisterPathBuilderClosestGoal()
{
    if (icrc_PathingRequestClosestGoal == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestClosestGoal, "PathingRequestClosestGoal", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterPathBuilderFactory_ctor_PathingRequestClosestGoal(autoRegisterPathBuilderClosestGoal, icrc_PathingRequestClosestGoal);
    atexit_atonexit(atexit_autoRegisterPathBuilderClosestGoal);
}
}   // namespace ns_init_autoRegisterPathBuilderClosestGoal

// @f4 0x142a65f30  shared/pathfinding/searches/PathingRequestClosestGoal.cpp:30
namespace ns_init_autoRegisterPathingRequestClosestGoal {
extern int icrc_PathingRequestClosestGoal;
extern unsigned char autoRegisterPathingRequestClosestGoal[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosestGoal(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestClosestGoal();

void init_autoRegisterPathingRequestClosestGoal()
{
    if (icrc_PathingRequestClosestGoal == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestClosestGoal, "PathingRequestClosestGoal", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestClosestGoal(autoRegisterPathingRequestClosestGoal, icrc_PathingRequestClosestGoal);
    atexit_atonexit(atexit_autoRegisterPathingRequestClosestGoal);
}
}   // namespace ns_init_autoRegisterPathingRequestClosestGoal

// @f4 0x142a65f80  bspathfinding/MovementDefines.h:247
extern float DEG_15_PathingRequestClosestGoal;
extern float fMaxAngleToConsiderForwardC_PathingRequestClosestGoal;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathingRequestClosestGoal()
{
    fMaxAngleToConsiderForwardC_PathingRequestClosestGoal = DEG_15_PathingRequestClosestGoal;
}

// @f4 0x142a65fa0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PathingRequestClosestGoal {
extern float DEG_1_PathingRequestClosestGoal;
extern float fSmallAngleS_PathingRequestClosestGoal;

void init_Movement_Constants_fSmallAngleS_PathingRequestClosestGoal()
{
    fSmallAngleS_PathingRequestClosestGoal = DEG_1_PathingRequestClosestGoal;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathingRequestClosestGoal

// @f4 0x142a65fc0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathingRequestClosestGoal {
extern float DEG_1_PathingRequestClosestGoal;
extern float fSmallAngleSpeedS_PathingRequestClosestGoal;

void init_Movement_Constants_fSmallAngleSpeedS_PathingRequestClosestGoal()
{
    fSmallAngleSpeedS_PathingRequestClosestGoal = DEG_1_PathingRequestClosestGoal;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathingRequestClosestGoal

// @f4 0x142bbe350
namespace ns_atexit_autoRegisterPathBuilderClosestGoal {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* autoRegisterPathBuilderClosestGoal;

void atexit_autoRegisterPathBuilderClosestGoal()
{
    autoRegisterPathBuilderClosestGoal = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_autoRegisterPathBuilderClosestGoal

// @f4 0x142bbe360
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestClosestGoal;

void atexit_autoRegisterPathingRequestClosestGoal()
{
    autoRegisterPathingRequestClosestGoal = &IBSTCreator_BSPathingRequest_vftable;
}
