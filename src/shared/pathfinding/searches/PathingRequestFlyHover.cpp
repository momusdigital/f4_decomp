// Functions of shared/pathfinding/searches/PathingRequestFlyHover in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <cstdint>
#include <float.h>
#include <atomic>
#include "shared/Factory.h"
#include "shared/FixedString.h"
#include "shared/PolymorphicObject.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSPathingRequest.h"
#include "types/BSPathingGoal.h"
#include "BSPathingLocation.h"
#include "enums/BSCRC32.h"

// @f4 0x140793d20  shared/pathfinding/searches/PathingRequestFlyHover.cpp:33
namespace ns_PathingRequestFlyHover_ctor_2 {
struct Arg1;
struct PathingRequestFlyHover;

struct Member170_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
	unsigned int u168;
	char pad16c[0x4];
	Member170_Arg1 k170;
};

struct Member170_Object
{
	char data[0x8];
};

struct PathingRequestFlyHover
{
	void** pVtable;
	char pad08[0x158];
	unsigned int HoverLocation_x;
	unsigned int HoverLocation_y;
	unsigned int HoverLocation_z;
	char pad16c[0x4];
	Member170_Object ProspectiveGoalsA;
};

extern void* PathingRequestFlyHover_vftable[];
void PathingRequestFly_ctor_2();
void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover(void*, void*);

PathingRequestFlyHover* PathingRequestFlyHover_ctor_2(PathingRequestFlyHover* apThis, Arg1* arRequest)
{
	PathingRequestFly_ctor_2();
	apThis->pVtable = PathingRequestFlyHover_vftable;
	apThis->HoverLocation_x = arRequest->u160;
	apThis->HoverLocation_y = arRequest->u164;
	apThis->HoverLocation_z = arRequest->u168;
	BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover(&apThis->ProspectiveGoalsA, &arRequest->k170);
	return apThis;
}
}   // namespace ns_PathingRequestFlyHover_ctor_2

// @f4 0x140793d90  shared/pathfinding/searches/PathingRequestFlyHover.cpp:38
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyHover_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}

// @f4 0x140793dc0  shared/pathfinding/searches/PathingRequestFlyHover.cpp:47
namespace ns_PathingRequestFlyHover_CopyTo {
struct PathingRequestFlyHover;
struct Arg1;

struct Member170_Object
{
	char data[0x8];
};

struct PathingRequestFlyHover
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
	unsigned int u168;
	char pad16c[0x4];
	Member170_Object ProspectiveGoalsA;
};

struct Member170_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
	unsigned int u168;
	char pad16c[0x4];
	Member170_Arg1 k170;
};

void BSTArray_CopyTo_BSPathingGoal(void*, void*);
void PathingRequestFly_CopyTo(PathingRequestFlyHover*, Arg1*);

void PathingRequestFlyHover_CopyTo(PathingRequestFlyHover* apThis, Arg1* apDest)
{
	apDest->u160 = apThis->u160;
	apDest->u164 = apThis->u164;
	apDest->u168 = apThis->u168;
	BSTArray_CopyTo_BSPathingGoal(&apThis->ProspectiveGoalsA, &apDest->k170);
	PathingRequestFly_CopyTo(apThis, apDest);
}
}   // namespace ns_PathingRequestFlyHover_CopyTo

// @f4 0x140793e20  shared/pathfinding/searches/PathingRequestFlyHover.cpp:56
namespace ns_PathingRequestFlyHover_GetType {
extern int icrc_PathingRequestFlyHover;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFlyHover_GetType()
{
    if (icrc_PathingRequestFlyHover == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyHover, "PathingRequestFlyHover", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestFlyHover;
}
}   // namespace ns_PathingRequestFlyHover_GetType

// @f4 0x140793e60  shared/pathfinding/searches/PathingRequestFlyHover.cpp:62
namespace ns_PathingRequestFlyHover_GetClassType {
extern int icrc_PathingRequestFlyHover;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFlyHover_GetClassType()
{
    if (icrc_PathingRequestFlyHover == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyHover, "PathingRequestFlyHover", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestFlyHover;
}
}   // namespace ns_PathingRequestFlyHover_GetClassType

// @f4 0x140793ea0  shared/pathfinding/searches/PathingRequestFlyHover.cpp:72
namespace ns_PathingRequestFlyHover_Write {
class BSPathingStreamWrite {
public:
    virtual void unk00();
    virtual void unk08(float value);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(int count);
};

struct Element {
    uint8_t unk00[0x50];
};

struct PathingRequestFlyHover {
    uint8_t unk00[0x160];
    float HoverLocation_x;
    float HoverLocation_y;
    float HoverLocation_z;
    uint8_t unk16c[4];
    Element* ProspectiveGoalsA_pBuffer;
    uint8_t unk178[8];
    uint32_t ProspectiveGoalsA_iSize;
};

void PathingRequestFly_Write(PathingRequestFlyHover* object);
void BSPathingGoal_Write(Element* element, BSPathingStreamWrite* sink);

void PathingRequestFlyHover_Write(PathingRequestFlyHover* object, BSPathingStreamWrite* arStream)
{
    PathingRequestFly_Write(object);
    arStream->unk08(object->HoverLocation_x);
    arStream->unk08(object->HoverLocation_y);
    arStream->unk08(object->HoverLocation_z);

    uint32_t count = object->ProspectiveGoalsA_iSize;
    arStream->unk20(count);

    for (uint32_t i = 0; i < count; i++)
        BSPathingGoal_Write(&object->ProspectiveGoalsA_pBuffer[i], arStream);
}
}   // namespace ns_PathingRequestFlyHover_Write

// @f4 0x140793f50  shared/pathfinding/searches/PathingRequestFlyHover.cpp:82
namespace ns_PathingRequestFlyHover_Read {
// PathingRequestFlyHover::Read  // src: PDB 1.10.155

struct BSPathingStreamRead  // src: PDB 1.10.155
{
    virtual bool DoRead(void* value) = 0;
    virtual bool DoRead_2(float* value) = 0;
};

struct PathingRequestFlyHover;

extern void PathingRequestFly_Read(PathingRequestFlyHover* self, BSPathingStreamRead* stream);
extern void BSPathingStream_Trait_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Read(BSPathingStreamRead* stream, void* goals);

struct PathingRequestFlyHover  // src: PDB 1.10.155
{
    char inherited[0x160];
    float HoverX;
    float HoverY;
    float HoverZ;
    char pad[4];
    void* ProspectiveGoalsA;
};

void PathingRequestFlyHover_Read(PathingRequestFlyHover* self, BSPathingStreamRead& arStream)
{
    float* px = &self->HoverX;
    void* goals = &self->ProspectiveGoalsA;
    PathingRequestFly_Read(self, &arStream);
    arStream.DoRead_2(px);
    arStream.DoRead_2(px + 1);
    arStream.DoRead_2(px + 2);
    BSPathingStream_Trait_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Read(&arStream, goals);
}
}   // namespace ns_PathingRequestFlyHover_Read

// @f4 0x140793fc0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSPathingGoal {
class BSPathingLocation;
extern void BSPathingLocation_ctor_2(BSPathingLocation* destination, const BSPathingLocation& source) throw();

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other) { BSPathingLocation_ctor_2(this, other); }
private:
    float position[3];
    BSNavmeshInfo* world;
    void* cell;
    BSPathingCell* navmesh;
    unsigned short triangle;
    unsigned char locationType, flags;
};


class BSPathingGoal {
    NiPoint3 position;
    float radius;
    BSPathingLocation Location;
    float tangent, tolerance, weight;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x140793fc0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::ConstructItems<const BSPathingGoal&>(
    unsigned, unsigned, const BSPathingGoal&);
}   // namespace ns_BSTArray_ConstructItems_BSPathingGoal

// @f4 0x140794040  bscore/BSTArray.inl:166
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BSPathingGoal {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140794040 (function name; class, base, member, method and parameter names, layouts)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts of the stand-in types that follow)

class BSNavmeshInfo;
template <class T, class TAllocator> class BSTArray;

// src: PDB 1.10.155 (members, the copy assignment with its parameter, the size 0x30); a private stand-in because the
// kit's BSPathingLocation.h carries data members only, and the element copy calls this assignment out of line
class BSPathingLocation
{
public:
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the copy assignment with its parameter, the size 0x50)
class BSPathingGoal
{
public:
    BSPathingGoal(const BSPathingGoal& arGoal);
    BSPathingGoal();
    ~BSPathingGoal();

    const BSPathingGoal& operator=(const BSPathingGoal& arGoal)
    {
        Location = arGoal.Location;
        fZDelta = arGoal.fZDelta;
        fGoalRadius = arGoal.fGoalRadius;
        TargetPoint = arGoal.TargetPoint;
        fTargetAngleTolerance = arGoal.fTargetAngleTolerance;
        fNormalizedSpeedAtGoal = arGoal.fNormalizedSpeedAtGoal;
        return *this;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};


// src: PDB 1.10.155 (class template over the kit's BSTArrayHeapAllocator and BSTArrayBase: bases, begin, end,
// operator[] with its parameter, QAllocSize, SetSize with its parameter, SetAllocSize with its parameter, Add
// with its parameter, and the member template CopyTo with its parameter); SetSize and Add are declared only,
// the game calls them
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return this->QBuffer()[aiIndex]; }

    unsigned int QAllocSize() const { return TAllocator::QAllocSize(); }

    bool SetSize(unsigned int aiNewSize);

    unsigned int Add(const T& aValue);

    bool SetAllocSize(unsigned int aiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), aiAllocSize, sizeof(T));
    }

    template <class TOther, class TAllocatorOther>
    bool CopyTo(BSTArray<TOther, TAllocatorOther>& arDestArray) const
    {
        bool bResult = false;
        if (arDestArray.size >= size)
        {
            unsigned int uiIndex = 0;
            for (BSTArrayConstIterator<T> srcIt = begin(), srcItEnd = end(); srcIt != srcItEnd; ++srcIt)
                arDestArray[uiIndex++] = *srcIt;
            arDestArray.SetSize(size);
            bResult = true;
        }
        else if (arDestArray.QAllocSize() >= size || arDestArray.SetAllocSize(size))
        {
            unsigned int uiIndex = 0;
            const unsigned int uiDestSize = arDestArray.size;
            for (BSTArrayConstIterator<T> srcIt = begin(), srcItEnd = end(); srcIt != srcItEnd; ++srcIt)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = *srcIt;
                else
                    arDestArray.Add(*srcIt);
            }
            bResult = true;
        }
        return bResult;
    }
};

template bool BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::CopyTo<BSPathingGoal, BSTArrayHeapAllocator>(
    BSTArray<BSPathingGoal, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_CopyTo_BSPathingGoal
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140794220  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSTArray_BSPathingGoal_BSTArrayHeapAllocator {
extern "C" void BSPathingGoal_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_BSTArray_BSPathingGoal_BSTArrayHeapAllocator(void* dst, uint8_t* arVal)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arVal + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSPathingGoal_Write(*reinterpret_cast<uint8_t**>(arVal) + off, dst);
            off += 80;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSTArray_BSPathingGoal_BSTArrayHeapAllocator

// @f4 0x140794280  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyHover {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_PathingRequestFlyHover[];
extern const void* const AutoRegisterCreator_vftable_PathingRequestFlyHover[];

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

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_PathingRequestFlyHover(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_PathingRequestFlyHover(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_PathingRequestFlyHover;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(BSTSingletonImplicit_QInstance_BSPathingRequest()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_PathingRequestFlyHover;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyHover

// @f4 0x1407942d0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyHover {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyHover;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyHover

// @f4 0x140794320  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyHover {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestFlyHover;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFlyHover;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyHover(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestFlyHover;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFlyHover;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyHover

// @f4 0x1407943e0  bscore/BSTArray.inl:102
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover {

// The engine's array of ArrayElement: the shared heap allocator followed by the
// shared element count.  The allocator is at offset 0, the count at 0x10.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    // Empty arrays hand out a null pair, so one size test builds both ends.
    BSPathingGoal* begin() const {
        return base.size == 0 ? 0 : static_cast<BSPathingGoal*>(allocator.data);
    }
    BSPathingGoal* end() const {
        return base.size == 0 ? 0 : static_cast<BSPathingGoal*>(allocator.data) + base.size;
    }
};

// Constructors the shared header does not declare yet.  src: PDB 1.10.155
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
// BSTArrayBase::InitialReserve, called by placeholder until the header declares it.
extern void BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& functor,
                          uint32_t count, uint32_t itemSize);
// Appends a copy of one element to the array.
extern void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Add(ElementArray* self, BSPathingGoal& item);

ElementArray* BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover(ElementArray* self, const ElementArray* aCopy) {
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    BSTArrayBase_InitialReserve(&self->base, functor, aCopy->base.size, sizeof(BSPathingGoal));
    for (BSPathingGoal& element : *aCopy) {
        BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Add(self, element);
    }
    return self;
}
}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover

// @f4 0x140794480  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_ctor_PathingRequestFlyHover_2

// @f4 0x1407944c0  bspathfinding/BSPathingGoal.h:88
namespace ns_BSPathingGoal_ctor_PathingRequestFlyHover {
struct Arg1;
struct BSPathingGoal;


struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	BSPathingLocation k10;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct BSPathingLocation
{
	char data[0x30];
};

struct BSPathingGoal
{
	unsigned int TargetPoint_x;
	unsigned int TargetPoint_y;
	unsigned int TargetPoint_z;
	unsigned int fTargetAngleTolerance;
	BSPathingLocation Location;
	unsigned int fZDelta;
	unsigned int fGoalRadius;
	unsigned int fNormalizedSpeedAtGoal;
};

void BSPathingLocation_ctor_2(void*, void*);

BSPathingGoal* BSPathingGoal_ctor_PathingRequestFlyHover(BSPathingGoal* apThis, Arg1* arGoal)
{
	apThis->TargetPoint_x = arGoal->u0;
	apThis->TargetPoint_y = arGoal->u4;
	apThis->TargetPoint_z = arGoal->u8;
	apThis->fTargetAngleTolerance = arGoal->uc;
	BSPathingLocation_ctor_2(&apThis->Location, &arGoal->k10);
	apThis->fZDelta = arGoal->u40;
	apThis->fGoalRadius = arGoal->u44;
	apThis->fNormalizedSpeedAtGoal = arGoal->u48;
	return apThis;
}
}   // namespace ns_BSPathingGoal_ctor_PathingRequestFlyHover

// @f4 0x140794520  bspathfinding/BSPathingGoal.h:69
namespace ns_BSPathingGoal_ctor_PathingRequestFlyHover_2 {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

// Position with a squared-distance bound, an embedded record, and two more bounds.
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    uint8_t record[0x2b]; // built by its own constructor
    bool Location_uiClientData;
    float unknown3C;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

extern NiPoint3 NiPoint3_ZERO; // the zero point

void BSPathingLocation_ctor(void* record);

// src: reasoned name (constructor: zero position, every bound at FLT_MAX)
BSPathingGoal* BSPathingGoal_ctor_PathingRequestFlyHover_2(BSPathingGoal* object)
{
    object->TargetPoint = NiPoint3_ZERO;
    object->fTargetAngleTolerance = FLT_MAX;
    BSPathingLocation_ctor(object->record);
    object->fZDelta = FLT_MAX;
    object->fGoalRadius = FLT_MAX;
    object->fNormalizedSpeedAtGoal = 0.0f;
    object->Location_uiClientData = false;
    return object;
}
}   // namespace ns_BSPathingGoal_ctor_PathingRequestFlyHover_2

// @f4 0x1407945b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class Member_BSPathingLocation_dtor
{
public:
    ~Member_BSPathingLocation_dtor() throw();
    char storage[0x40];
};

struct Element
{
    ~Element() throw() {}
    char head[0x10];
    Member_BSPathingLocation_dtor member;
};

class Array : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~Array() throw();
};

Array::~Array() throw()
{
    Element* elems = (Element*)data;
    if (elems)
    {
        uint32_t n = size;
        if (n != 0)
        {
            for (uint64_t i = n; i > 0; --i)
            {
                elems->~Element();
                ++elems;
            }
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor

// @f4 0x140794650
namespace ns_PathingRequestFlyHover_dtor {
// PathingRequestFlyHover_dtor: runs BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor on its part at +0x170, then PathingRequest_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor();
};

struct PathingRequestFlyHover {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t Start_Location_pNavMesh;  // 20
    uint64_t Start_Location_pNavMeshes;  // 28
    uint64_t Start_Location_spCell;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t Goal_Location_pNavMesh;  // 68
    uint64_t Goal_Location_pNavMeshes;  // 70
    uint64_t Goal_Location_spCell;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t Restrictions_spAvoidNodeArray;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t ActorAttributes_spLockData;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spDefaultParameters;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t OptionalStartArray_pBuffer;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t pIdle;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    Inner part;  // 170

    void PathingRequest_dtor();
    void PathingRequestFlyHover_dtor();
};

void PathingRequestFlyHover::PathingRequestFlyHover_dtor()
{
    part.BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor();
    PathingRequest_dtor();
}
}   // namespace ns_PathingRequestFlyHover_dtor

// @f4 0x140794680  bspathfinding/BSPathingGoal.h:93
namespace ns_BSPathingGoal_operator_assign {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x30];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Arg1 k10;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

struct Member10_Object
{
	char data[0x30];
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	Member10_Object k10;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};

void BSPathingLocation_operator_assign(void*, void*);

Object* BSPathingGoal_operator_assign(Object* apThis, Arg1* arGoal)
{
	BSPathingLocation_operator_assign(&apThis->k10, &arGoal->k10);
	apThis->u40 = arGoal->u40;
	apThis->u44 = arGoal->u44;
	apThis->u0 = arGoal->u0;
	apThis->u4 = arGoal->u4;
	apThis->u8 = arGoal->u8;
	apThis->uc = arGoal->uc;
	apThis->u48 = arGoal->u48;
	return apThis;
}
}   // namespace ns_BSPathingGoal_operator_assign

// @f4 0x140794730
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyHover {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyHover(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyHover

// @f4 0x140794780
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyHover {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyHover(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyHover

// @f4 0x1407947d0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyHover {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyHover(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyHover

// @f4 0x140794820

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
//   BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyHover_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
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

// @f4 0x140794870
namespace ns_BSPathingGoal_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_dtor(void*);

void* BSPathingGoal_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathingLocation_dtor((char*)apArg1 + 0x10);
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
}   // namespace ns_BSPathingGoal_scalar_deleting_dtor

// @f4 0x1407948d0
namespace ns_PathingRequestFlyHover_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Member_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor
{
public:
    ~Member_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor() throw();

    char data[0x10];
};

class Base_PathingRequest_dtor
{
public:
    ~Base_PathingRequest_dtor() throw();

    char pad000[0x170];
};

class Owner : public Base_PathingRequest_dtor
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* PathingRequestFlyHover_scalar_deleting_dtor(uint32_t flags);

    Member_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_dtor member;    // 0x170
};

void* Owner::PathingRequestFlyHover_scalar_deleting_dtor(uint32_t flags)
{
    this->Owner::~Owner();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_PathingRequestFlyHover_scalar_deleting_dtor

// @f4 0x140794a10  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_AddUninitialized {
struct BSPathingGoal;  // BSPathingGoal

// BSTArray<BSPathingGoal, BSTArrayHeapAllocator>
struct BSPathingGoalArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingGoalArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(BSPathingGoal) */);
}
}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140794a50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Clear {
extern "C" void BSPathingLocation_dtor(void* member);

struct Elem {
    uint8_t pad00[0x10];
    uint8_t member[0x40];
    ~Elem() { BSPathingLocation_dtor(member); }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~Elem();
            ++p;
        }
    }

    void ClearElements(bool dealloc);
};

// Destroys all array elements via BSPathingLocation_dtor and optionally frees the buffer.
// src: reasoned name
void ElementArray::ClearElements(bool abFreeMemory) {
    if (data) {
        if (size) {
            DestroyItems((Elem*)data, size);
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Clear

// @f4 0x140794b50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequestFlyHover_BSPathingRequest_Create {
class MemoryManager;
class PathingRequestFlyHover;
class BSPathingRequest;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestFlyHover* PathingRequestFlyHover_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestFlyHover* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestFlyHover* BSTDerivedCreator<PathingRequestFlyHover, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x188;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return PathingRequestFlyHover_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFlyHover_BSPathingRequest_Create

// @f4 0x140794ba0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestFlyHover_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140794bc0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_DestructItems {
struct BSPathingLocation;
extern void BSPathingLocation_dtor(BSPathingLocation* location);

struct BSPathingLocation {
    float position[3];
    unsigned char locationData[36];
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }
};

class BSPathingGoal {
    unsigned char goalData[16];
    BSPathingLocation location;
    unsigned char remainingData[16];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140794bc0
void BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSPathingGoal* first = static_cast<BSPathingGoal*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSPathingGoal();
}
}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_DestructItems

// @f4 0x140794c00  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSPathingGoal_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 80);
}
}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140794c50  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Read {
// The object that reports the entry count.  src: reasoned name
struct BSPathingStreamRead {
    virtual void slot0();                     // +0x00
    virtual void slot1();                     // +0x08
    virtual void slot2();                     // +0x10
    virtual void slot3();                     // +0x18
    virtual void GetCount(uint32_t* pCount);  // +0x20
};

// One 0x50-byte entry.  src: reasoned name
struct Entry {
    uint8_t m_auData[0x50];
};

// The entry array: the data block at +0x00.  src: reasoned name
struct EntryArray {
    Entry* m_pData;   // +0x00
};

// Prepares the array for the requested entry count.  src: traced callee
extern "C" void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_SetSize(EntryArray* pArray, uint32_t uiCount);
// Builds one entry.  src: traced callee
extern "C" void BSPathingGoal_Read(Entry* pEntry, BSPathingStreamRead* pSource);

// Rebuilds every entry from the source.  src: reasoned name
bool BSPathingStream_Trait_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Read(BSPathingStreamRead* pSource, EntryArray* arRetVal)
{
    uint32_t uiCount;
    pSource->GetCount(&uiCount);

    BSTArray_BSPathingGoal_BSTArrayHeapAllocator_SetSize(arRetVal, uiCount);

    for (uint32_t i = 0; i < uiCount; ++i)
        BSPathingGoal_Read(&arRetVal->m_pData[i], pSource);

    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Read

// @f4 0x140794cc0  bspathfinding/bspathingstream.h:69
namespace ns_BSPathingStream_Trait_BSPathingGoal_Read {
// src: reasoned name

void BSPathingGoal_Read(void*, void*);

bool BSPathingStream_Trait_BSPathingGoal_Read(char* arStream, char* arVal)
{
    BSPathingGoal_Read(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingGoal_Read

// @f4 0x140794ce0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSPathingGoal_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSPathingGoal_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 80);
}
}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140794d20  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: PC_PDB_2019 (class name)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019
    ~BSPathingLocation();

    uint64_t unk00;
};

// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class BSPathingGoal
{
public:
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation unk10;
    uint64_t unk18;
    uint64_t Location_pNavMesh;
    uint64_t Location_pNavMeshes;
    uint64_t Location_spCell_pPtr;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x140794d20
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

template bool BSTArray<BSPathingGoal, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_SetSize

// @f4 0x140794e10  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Write {
extern "C" void BSPathingGoal_Write(void* elem, void* dst);

uint8_t BSPathingStream_Trait_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Write(void* arStream, uint8_t* arVal)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arVal + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(arStream))[32 / 8](arStream, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSPathingGoal_Write(*reinterpret_cast<uint8_t**>(arVal) + off, arStream);
            off += 80;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_BSPathingGoal_BSTArrayHeapAllocator_Write

// @f4 0x140794e70  bspathfinding/bspathingstream.h:64
namespace ns_BSPathingStream_Trait_BSPathingGoal_Write {
// src: reasoned name

void BSPathingGoal_Write(void*, void*);

bool BSPathingStream_Trait_BSPathingGoal_Write(char* arStream, char* arVal)
{
    BSPathingGoal_Write(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingGoal_Write

// @f4 0x142a662b0  shared/pathfinding/searches/PathingRequestFlyHover.cpp:18
namespace ns_init_autoRegisterPathingRequestFlyHover {
extern int icrc_PathingRequestFlyHover;
extern unsigned char autoRegisterPathingRequestFlyHover[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyHover(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestFlyHover();

void init_autoRegisterPathingRequestFlyHover()
{
    if (icrc_PathingRequestFlyHover == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyHover, "PathingRequestFlyHover", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyHover(autoRegisterPathingRequestFlyHover, icrc_PathingRequestFlyHover);
    atexit_atonexit(atexit_autoRegisterPathingRequestFlyHover);
}
}   // namespace ns_init_autoRegisterPathingRequestFlyHover

// @f4 0x142bbe4d0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestFlyHover;

void atexit_autoRegisterPathingRequestFlyHover()
{
    autoRegisterPathingRequestFlyHover = &IBSTCreator_BSPathingRequest_vftable;
}
