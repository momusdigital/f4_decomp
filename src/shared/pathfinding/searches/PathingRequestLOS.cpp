// Functions of shared/pathfinding/searches/PathingRequestLOS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "shared/Factory.h"
#include "shared/PolymorphicObject.h"
#include "BSTArray_inst.h"
#include "shared/BSPathingRequest.h"
#include "enums/BSCRC32.h"

// @f4 0x140796cd0  shared/pathfinding/searches/PathingRequestLOS.cpp:36
namespace ns_PathingRequestLOS_ctor_2 {
struct BSPathingLOSGridMap
{
    uint8_t reserved0[0x80];
    long refCount;
};

struct ArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct PathingRequestLOS
{
    void* vftable;
    uint8_t reserved0[0x138];
    BSPathingLOSGridMap* spLOSGridMap;
    ArrayStorage IgnoreLocations;
    float fIgnoreLocationRadius;
    NiPoint3 SearchCenter;
    float fSearchCenterRadius;

    PathingRequestLOS* PathingRequestLOS_ctor_2(const PathingRequestLOS& aRequest);
};

extern unsigned char PathingRequestLOS_vftable[];

extern "C" {
void PathingRequest_ctor_2(PathingRequestLOS*, const PathingRequestLOS*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
bool BSTArray_CopyTo_NiPoint3(const void*, void*);
}

PathingRequestLOS* PathingRequestLOS::PathingRequestLOS_ctor_2(const PathingRequestLOS& aRequest)
{
    PathingRequest_ctor_2(this, &aRequest);
    this->vftable = PathingRequestLOS_vftable;
    this->spLOSGridMap = aRequest.spLOSGridMap;
    if (aRequest.spLOSGridMap != 0)
        _InterlockedIncrement(&aRequest.spLOSGridMap->refCount);
    BSTArrayHeapAllocator_ctor(&this->IgnoreLocations.allocator);
    BSTArrayBase_ctor(&this->IgnoreLocations.base);
    this->fIgnoreLocationRadius = aRequest.fIgnoreLocationRadius;
    BSTArray_CopyTo_NiPoint3(&aRequest.IgnoreLocations, &this->IgnoreLocations);

    __m128 v0 = _mm_load_ss(&aRequest.SearchCenter.x);
    __m128 v1 = _mm_load_ss(&aRequest.SearchCenter.y);
    __m128 v2 = _mm_load_ss(&aRequest.SearchCenter.z);
    __m128 fSearchCenterRadius2 = _mm_load_ss(&aRequest.fSearchCenterRadius);
    _mm_store_ss(&this->SearchCenter.x, v0);
    _mm_store_ss(&this->SearchCenter.y, v1);
    _mm_store_ss(&this->SearchCenter.z, v2);
    _mm_store_ss(&this->fSearchCenterRadius, fSearchCenterRadius2);
    return this;
}
}   // namespace ns_PathingRequestLOS_ctor_2

// @f4 0x140796db0  shared/pathfinding/searches/PathingRequestLOS.cpp:44
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestLOS_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}

// @f4 0x140796de0  shared/pathfinding/searches/PathingRequestLOS.cpp:52
namespace ns_PathingRequestLOS_CopyTo {
struct BSPathingLOSGridMap
{
    virtual void unk00(uint32_t flags) = 0;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t NavMeshToLOSGridMap_pTerminator;
    uint64_t unk28;
    uint64_t NavMeshToLOSGridMap_pTable;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t Center_pNavMesh;
    uint64_t Center_pNavMeshes;
    uint64_t Center_spCell;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t Lock;
    long iRefCount;
};

struct SubObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FloatGroup
{
    float x;
    float y;
    float z;
    float w;
};

struct State
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    BSPathingLOSGridMap* refObject;
    SubObject subObject;
    uint32_t unk160;
    FloatGroup floatGroup;
};

void BSPathingRequest_CopyTo(State* source, State* destination);
void BSTArray_CopyTo_NiPoint3(SubObject* source, SubObject* destination);

void PathingRequestLOS_CopyTo(State* source, State* apDest)
{
    BSPathingRequest_CopyTo(source, apDest);

    BSPathingLOSGridMap* incoming = source->refObject;
    BSPathingLOSGridMap* previous = apDest->refObject;
    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->iRefCount);

        apDest->refObject = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->iRefCount) == 0)
            previous->unk00(1);
    }

    BSTArray_CopyTo_NiPoint3(&source->subObject, &apDest->subObject);

    apDest->unk160 = source->unk160;

    __m128 f0 = _mm_load_ss(&source->floatGroup.x);
    __m128 f1 = _mm_load_ss(&source->floatGroup.y);
    __m128 f2 = _mm_load_ss(&source->floatGroup.z);
    __m128 f3 = _mm_load_ss(&source->floatGroup.w);
    _mm_store_ss(&apDest->floatGroup.x, f0);
    _mm_store_ss(&apDest->floatGroup.y, f1);
    _mm_store_ss(&apDest->floatGroup.z, f2);
    _mm_store_ss(&apDest->floatGroup.w, f3);
}
}   // namespace ns_PathingRequestLOS_CopyTo

// @f4 0x140796eb0  shared/pathfinding/searches/PathingRequestLOS.cpp:65
namespace ns_PathingRequestLOS_GetType {
extern int icrc_PathingRequestLOS;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestLOS_GetType()
{
    if (icrc_PathingRequestLOS == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestLOS, "PathingRequestLOS", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestLOS;
}
}   // namespace ns_PathingRequestLOS_GetType

// @f4 0x140796ef0  shared/pathfinding/searches/PathingRequestLOS.cpp:72
namespace ns_PathingRequestLOS_GetClassType {
extern int icrc_PathingRequestLOS;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestLOS_GetClassType()
{
    if (icrc_PathingRequestLOS == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestLOS, "PathingRequestLOS", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingRequestLOS;
}
}   // namespace ns_PathingRequestLOS_GetClassType

// @f4 0x140796f30  shared/pathfinding/searches/PathingRequestLOS.cpp:83
namespace ns_PathingRequestLOS_Write {
uint64_t PathingRequest_Write();
uint64_t BSPathingStream_Trait_BSTArray_NiPoint3_BSTArrayHeapAllocator_Write(uint64_t, uint64_t);
class BSPathingStreamWrite {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_65 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface_80 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t PathingRequestLOS_Write(uint64_t self, uint64_t arStream)
{
    PathingRequest_Write();
    BSPathingStream_Trait_BSTArray_NiPoint3_BSTArrayHeapAllocator_Write(arStream, self + 0x148);
    const float value4 = *reinterpret_cast<const float*>(self + 0x160);
    reinterpret_cast<BSPathingStreamWrite*>(arStream)->Invoke(value4);
    const float value7 = *reinterpret_cast<const float*>(self + 0x164);
    reinterpret_cast<DispatchInterface_43*>(arStream)->Invoke(value7);
    const float value10 = *reinterpret_cast<const float*>(self + 0x168);
    reinterpret_cast<DispatchInterface_54*>(arStream)->Invoke(value10);
    const float value13 = *reinterpret_cast<const float*>(self + 0x16c);
    reinterpret_cast<DispatchInterface_65*>(arStream)->Invoke(value13);
    const float value16 = *reinterpret_cast<const float*>(self + 0x170);
    return reinterpret_cast<DispatchInterface_80*>(arStream)->Invoke(value16);
}
}   // namespace ns_PathingRequestLOS_Write

// @f4 0x140796fc0  shared/pathfinding/searches/PathingRequestLOS.cpp:98
namespace ns_PathingRequestLOS_Read {

class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual bool Read(float& arValue);

    void ReadPoint(NiPoint3& arPoint) {
        Read(arPoint.x);
        Read(arPoint.y);
        Read(arPoint.z);
    }
};

class BSPathingLOSGridMap;

template <class T, class RefCountPolicy = void>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSTSmartPointerIntrusiveRefCount;

class PathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read(BSPathingStreamRead& arStream);

    uint8_t pad08[0x138];
};

class PathingRequestLOS : public PathingRequest {
public:
    virtual void Read(BSPathingStreamRead& arStream);

    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocations;
    float fIgnoreLocationRadius;
    NiPoint3 SearchCenter;
    float fSearchCenterRadius;
};

extern "C" void PathingRequest_Read(PathingRequest* self, BSPathingStreamRead& arStream);
extern "C" bool BSPathingStream_Trait_BSTArray_NiPoint3_BSTArrayHeapAllocator_Read(BSPathingStreamRead& arStream, BSTArray<NiPoint3, BSTArrayHeapAllocator>& arr);

// src: PC_PDB_2019 0x140796fc0
void PathingRequestLOS::Read(BSPathingStreamRead& arStream) {
    PathingRequest_Read(this, arStream);
    BSPathingStream_Trait_BSTArray_NiPoint3_BSTArrayHeapAllocator_Read(arStream, IgnoreLocations);
    arStream.Read(fIgnoreLocationRadius);
    arStream.ReadPoint(SearchCenter);
    arStream.Read(fSearchCenterRadius);
}
}   // namespace ns_PathingRequestLOS_Read

// @f4 0x1407971d0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingRequestLOS {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestLOS;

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

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestLOS, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestLOS, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestLOS, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestLOS

// @f4 0x140797220  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingRequestLOS {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestLOS;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestLOS, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestLOS

// @f4 0x140797270  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestLOS {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestLOS;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestLOS;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestLOS(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestLOS;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestLOS;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestLOS

// @f4 0x1407973f0
namespace ns_PathingRequestLOS_dtor {
// Stand-ins for the BSTArray destructors, which BSTArray.h does not declare yet (see its notes).
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

// Reference-counted object (count at +0x80, virtual destructor first).
class BSPathingLOSGridMap
{
public:
    virtual ~BSPathingLOSGridMap();

    char pad08[0x80 - 0x8];
    uint32_t iRefCount;      // 0x80
};

template <class T>
class SmartPointer
{
public:
    ~SmartPointer() throw()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement((long*)&object->iRefCount) == 0)
            delete object;
    }

    T* pointer;
};

// Stand-in for the base class; its destructor is PathingRequest_dtor.
class Base_PathingRequest_dtor
{
public:
    ~Base_PathingRequest_dtor() throw();

    char pad000[0x140];
};

class Owner_PathingRequestLOS_dtor : public Base_PathingRequest_dtor
{
public:
    ~Owner_PathingRequestLOS_dtor() throw();

    SmartPointer<BSPathingLOSGridMap> shared;    // 0x140
    LocalBSTArray<void*> items;                    // 0x148
};

Owner_PathingRequestLOS_dtor::~Owner_PathingRequestLOS_dtor() throw()
{
}
}   // namespace ns_PathingRequestLOS_dtor

// @f4 0x140797470  bssystem/BSTSmartPointer.h:194
class ReferenceCountedObject
{
public:
    virtual ~ReferenceCountedObject();

    long& References()
    {
        const size_t referencesOffset = 0x80;
        return *reinterpret_cast<long*>(reinterpret_cast<char*>(this) + referencesOffset);
    }
};

struct ObjectReference
{
    ReferenceCountedObject* object;

    ObjectReference& BSTSmartPointer_operator_assign_BSPathingLOSGridMap_PathingRequestLOS(const ObjectReference& source);
};

ObjectReference& ObjectReference::BSTSmartPointer_operator_assign_BSPathingLOSGridMap_PathingRequestLOS(const ObjectReference& source)
{
    ReferenceCountedObject* replacement = source.object;
    ReferenceCountedObject* previous = object;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->References());
        object = replacement;
        if (previous && _InterlockedDecrement(&previous->References()) == 0)
            delete previous;
    }
    return *this;
}

// @f4 0x1407974f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestLOS {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestLOS(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestLOS

// @f4 0x140797540
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestLOS {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestLOS(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestLOS

// @f4 0x140797590
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestLOS {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestLOS(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestLOS

// @f4 0x1407975e0

// Interface for factory creators producing objects of type T.
template <class T>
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
//   BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestLOS_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x140797630
namespace ns_PathingRequestLOS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequestLOS_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestLOS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PathingRequestLOS_dtor(apArg1, apArg2);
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
}   // namespace ns_PathingRequestLOS_scalar_deleting_dtor

// @f4 0x1407976b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingRequestLOS_BSPathingRequest_Create {
class MemoryManager;
class PathingRequestLOS;
class BSPathingRequest;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestLOS* PathingRequestLOS_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestLOS, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestLOS* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestLOS* BSTDerivedCreator<PathingRequestLOS, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x178;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return PathingRequestLOS_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestLOS_BSPathingRequest_Create

// @f4 0x140797710  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingRequestLOS_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140797730  bspathfinding/BSPathingLOSGridMap.h:193
// src: unknown; atomically increments a reference count kept at +0x80.
struct RefCountedAt80
{
    uint8_t data[0x80];
    long    refCount;   // +0x80
};

void BSPathingLOSGridMap_IncRef(RefCountedAt80* object)
{
    _InterlockedIncrement(&object->refCount);
}

// @f4 0x140797740  bscore/BSTArray.inl:367
// An object with a 32-bit field at 0x08; the words below it are not read here.
struct Word08Holder
{
    uint64_t unk00;
    uint32_t word08;   // 0x08
};

// Reads the object's 32-bit field at 0x08.
uint32_t BSTArray_NiPoint3_BSTArrayHeapAllocator_QAllocSize(Word08Holder* target)
{
    return target->word08;
}

// @f4 0x140797750  bspathfinding/bspathingstreamhelper.h:239
// The visitor whose virtual slots are called for each field.  src: reasoned name
struct Visitor;

// The visitor's virtual table: slot 1 visits one field, slot 4 reports the
// element count.  src: reasoned name
struct VisitorVtable {
    void (*slot0)(Visitor*);                    // 0x00
    void (*visit)(Visitor*, int32_t*);          // 0x08
    void (*slot2)(Visitor*);                    // 0x10
    void (*slot3)(Visitor*);                    // 0x18
    void (*getCount)(Visitor*, int32_t*);       // 0x20
};

// The visitor object.  src: reasoned name
struct Visitor {
    VisitorVtable* vtable;  // 0x00
};

// One entry of the array: three 32-bit fields.  src: reasoned name
struct Entry {
    int32_t field0;  // 0x00
    int32_t field4;  // 0x04
    int32_t field8;  // 0x08
};

// The container whose first word points at the entry array.  src: reasoned name
struct Container {
    Entry* entries;  // 0x00
};

// Prepares the container for the reported number of entries.  src: traced callee
extern "C" void BSTArray_NiPoint3_BSTArrayHeapAllocator_SetSize(Container* container, uint32_t count);

// Visits all three fields of every entry.
// src: reasoned name
bool Visitor_VisitEntries(Visitor* visitor, Container* container)
{
    int32_t count;
    visitor->vtable->getCount(visitor, &count);
    BSTArray_NiPoint3_BSTArrayHeapAllocator_SetSize(container, (uint32_t)count);

    for (uint32_t i = 0; i < (uint32_t)count; ++i) {
        Entry* entry = &container->entries[i];
        visitor->vtable->visit(visitor, &entry->field0);
        visitor->vtable->visit(visitor, &entry->field4);
        visitor->vtable->visit(visitor, &entry->field8);
    }

    return true;
}

// @f4 0x140797810  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_NiPoint3_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_NiPoint3_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 12);
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140797880  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_BSTArray_NiPoint3_BSTArrayHeapAllocator_Write {
// An element of the source data: three consecutive floats.
struct Vector3Data {
    float x;
    float y;
    float z;
};

// Stand-in for the source array: data pointer at 0x00, element count at 0x10.
struct SourceArray {
    const Vector3Data* data;
    uint32_t reserved0;
    uint32_t reserved1;
    uint32_t count;
};

// Stand-in sink: virtual add(float) lives in vtable slot 1 (+0x08),
// reserve(uint32_t) lives in vtable slot 4 (+0x20).
class BSPathingStreamWrite {
public:
    virtual void slot00() = 0;
    virtual void add(float value) = 0;
    virtual void slot10() = 0;
    virtual void slot18() = 0;
    virtual void reserve(uint32_t count) = 0;
};

bool BSPathingStream_Trait_BSTArray_NiPoint3_BSTArrayHeapAllocator_Write(BSPathingStreamWrite* arStream, const SourceArray* arVal) {
    uint32_t count = arVal->count;
    arStream->reserve(count);
    if (count == 0)
        return true;
    for (uint32_t i = 0; i < count; ++i) {
        const Vector3Data& v = arVal->data[i];
        arStream->add(v.x);
        arStream->add(v.y);
        arStream->add(v.z);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_NiPoint3_BSTArrayHeapAllocator_Write

// @f4 0x142a664b0  shared/pathfinding/searches/PathingRequestLOS.cpp:19
namespace ns_init_autoRegisterPathingRequestLOS {
extern int icrc_PathingRequestLOS;
extern unsigned char autoRegisterPathingRequestLOS[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestLOS(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestLOS();

void init_autoRegisterPathingRequestLOS()
{
    if (icrc_PathingRequestLOS == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestLOS, "PathingRequestLOS", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestLOS(autoRegisterPathingRequestLOS, icrc_PathingRequestLOS);
    atexit_atonexit(atexit_autoRegisterPathingRequestLOS);
}
}   // namespace ns_init_autoRegisterPathingRequestLOS

// @f4 0x142bbe5a0
namespace ns_atexit_autoRegisterPathingRequestLOS {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestLOS;

void atexit_autoRegisterPathingRequestLOS()
{
    autoRegisterPathingRequestLOS = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestLOS
