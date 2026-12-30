// Functions of game/ai/movement/MovementMessageActorCollision in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/DispatchObject.h"
#include "shared/Factory.h"
#include "shared/MovementMessage.h"
#include "shared/BSTDerivedCreator.h"
#include "enums/BSCRC32.h"

// @f4 0x140f3b140  game/ai/movement/MovementMessageActorCollision.cpp:30
namespace ns_MovementMessageActorCollision_ctor {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct MovementMessageActorCollision : RC { virtual ~MovementMessageActorCollision(); unsigned int pad0c; W<unsigned int> m10; MovementMessageActorCollision(); };
// src: RTTI
MovementMessageActorCollision::MovementMessageActorCollision() : m10(0) {}
}   // namespace ns_MovementMessageActorCollision_ctor

// @f4 0x140f3b160  game/ai/movement/MovementMessageActorCollision.cpp:39
namespace ns_MovementMessageActorCollision_ctor_BSPointerHandle {
struct MovementMessageActorCollision;
struct Arg1;

struct MovementMessageActorCollision
{
	void** pVtable;
	unsigned int uiRefCount;
	char pad0c[0x4];
	unsigned int hOtherActor;
};

struct Arg1
{
	unsigned int u0;
};

extern void* MovementMessageActorCollision_vftable[];

MovementMessageActorCollision* MovementMessageActorCollision_ctor(MovementMessageActorCollision* apThis, Arg1* ahOtherActor)
{
	apThis->uiRefCount = 0;
	apThis->pVtable = MovementMessageActorCollision_vftable;
	apThis->hOtherActor = ahOtherActor->u0;
	return apThis;
}
}   // namespace ns_MovementMessageActorCollision_ctor_BSPointerHandle

// @f4 0x140f3b180  game/ai/movement/MovementMessageActorCollision.cpp:45
namespace ns_MovementMessageActorCollision_dtor {
extern const char MovementMessageActorCollision_vftable[];
void MovementMessage_dtor(DispatchObject* self);

void MovementMessageActorCollision_dtor(DispatchObject* self)
{
    self->dispatch = MovementMessageActorCollision_vftable;
    MovementMessage_dtor(self);
}
}   // namespace ns_MovementMessageActorCollision_dtor

// @f4 0x140f3b1a0  game/ai/movement/MovementMessageActorCollision.cpp:52
namespace ns_MovementMessageActorCollision_GetType {
extern uint32_t icrc_MovementMessageActorCollision;
extern uint32_t S2_MovementMessageActorCollision;

uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

uint32_t MovementMessageActorCollision_GetType()
{
    if ((S2_MovementMessageActorCollision & 1) == 0) {
        S2_MovementMessageActorCollision |= 1;
        icrc_MovementMessageActorCollision = BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageActorCollision, "MovementMessageActorCollision", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessageActorCollision;
}
}   // namespace ns_MovementMessageActorCollision_GetType

// @f4 0x140f3b1f0  game/ai/movement/MovementMessageActorCollision.cpp:60
namespace ns_MovementMessageActorCollision_GetClassType {
extern uint32_t icrc_MovementMessageActorCollision;
extern uint32_t S2_MovementMessageActorCollision;

uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

uint32_t MovementMessageActorCollision_GetClassType()
{
    if ((S2_MovementMessageActorCollision & 1) == 0) {
        S2_MovementMessageActorCollision |= 1;
        icrc_MovementMessageActorCollision = BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageActorCollision, "MovementMessageActorCollision", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_MovementMessageActorCollision;
}
}   // namespace ns_MovementMessageActorCollision_GetClassType

// @f4 0x140f3b240  game/ai/movement/MovementMessageActorCollision.cpp:69
class MovementMessageActorCollision;

// src: RTTI (slot 3 of MovementMessageActorCollision's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementMessageActorCollision_Write(MovementMessageActorCollision* object)
{
}

// @f4 0x140f3b250  game/ai/movement/MovementMessageActorCollision.cpp:77
namespace ns_MovementMessageActorCollision_Read {
class MovementMessageActorCollision;

// src: RTTI (slot 4 of MovementMessageActorCollision's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementMessageActorCollision_Read(MovementMessageActorCollision* object)
{
}
}   // namespace ns_MovementMessageActorCollision_Read

// @f4 0x140f3b260  game/ai/movement/MovementMessageActorCollision.cpp:85
namespace ns_MovementMessageActorCollision_FixupNumericID {
class MovementMessageActorCollision;

// src: RTTI (slot 5 of MovementMessageActorCollision's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementMessageActorCollision_FixupNumericID(MovementMessageActorCollision* object)
{
}
}   // namespace ns_MovementMessageActorCollision_FixupNumericID

// @f4 0x140f3b270  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_MovementMessage(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MovementMessage(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision

// @f4 0x140f3b3e0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash_MovementMessage(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision(char* map, unsigned int* aKey, void* aValue, bool* arPreviousValue)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, *aKey, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(map, *(void**)(map + 0x618), hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_MovementMessage(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision

// @f4 0x140f3b480  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementMessageActorCollision {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessageActorCollision;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementMessageActorCollision

// @f4 0x140f3b4d0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementMessageActorCollision {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageActorCollision;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessageActorCollision

// @f4 0x140f3b520  bspathfinding/bstpathingfactory.h:116
namespace ns_AutoRegisterPathing_ctor_MovementMessageActorCollision {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessageActorCollision;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessageActorCollision;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_MovementMessage();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_MovementMessage(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor_MovementMessageActorCollision(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessageActorCollision;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessageActorCollision;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessageActorCollision

// @f4 0x140f3b6b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageActorCollision {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementMessageActorCollision@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageActorCollision

// @f4 0x140f3b700
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageActorCollision {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageActorCollision

// @f4 0x140f3b750
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageActorCollision {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1> struct AutoRegisterPathing;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementMessageActorCollision@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterPathing@VMovementMessageActorCollision@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
struct AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> {
public:
    virtual ~AutoRegisterPathing() {}
};

// src: RTTI (slot 0 of AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>* object, unsigned int flags)
{
    object->AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageActorCollision

// @f4 0x140f3b7a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageActorCollision {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageActorCollision

// @f4 0x140f3b7f0
namespace ns_IBSTCreator_MovementMessage_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementMessage;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<MovementMessage>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<MovementMessage>* object, unsigned int flags)
{
    object->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IBSTCreator_MovementMessage_scalar_deleting_dtor

// @f4 0x140f3b840
namespace ns_MovementMessage_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementMessage;

void MovementMessage_dtor(MovementMessage* object);  // MovementMessage's destructor

// src: RTTI (slot 0 of MovementMessage's vtable, .?AVMovementMessage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementMessage* object, unsigned int flags)
{
    MovementMessage_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MovementMessage_scalar_deleting_dtor

// @f4 0x140f3b8a0
namespace ns_MovementMessageActorCollision_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessage_dtor(void* object);

// src: RTTI (MovementMessageActorCollision, vtable slot 0 is its scalar deleting destructor)
class MovementMessageActorCollision
{
public:
	virtual ~MovementMessageActorCollision() { MovementMessage_dtor(this); }

	void* MovementMessageActorCollision_scalar_deleting_dtor(unsigned int flags);
};

void* MovementMessageActorCollision::MovementMessageActorCollision_scalar_deleting_dtor(unsigned int flags)
{
	this->MovementMessageActorCollision::~MovementMessageActorCollision();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementMessageActorCollision_scalar_deleting_dtor

// @f4 0x140f3b930  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementMessageActorCollision_MovementMessage_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct MessageHeader {
    MessageHeader() : type(0) {}

    uint32_t type;
};

struct ActorRef {
    ActorRef() : handle(0) {}

    uint32_t handle;
};

class MovementMessageActorCollision : public MessageHeader {
public:
    MovementMessageActorCollision() {}
    virtual ~MovementMessageActorCollision();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint32_t unk0c;
    ActorRef actor;
};

// Creates an actor-collision movement message.
MovementMessageActorCollision* BSTDerivedCreator_MovementMessageActorCollision_MovementMessage_Create() {
    return new MovementMessageActorCollision();
}
}   // namespace ns_BSTDerivedCreator_MovementMessageActorCollision_MovementMessage_Create

// @f4 0x140f3b990  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_MovementMessageActorCollision_MovementMessage_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementMessageActorCollision;




// src: RTTI (slot 2 of BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>* creator, MovementMessage* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_MovementMessageActorCollision_MovementMessage_Destroy

// @f4 0x140f3b9b0  bspathfinding/MovementMessage.h:53
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void MovementMessage_GetMessageType(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s2();
    return;
}

// @f4 0x140f3b9c0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<uint, IBSTCreator<MovementMessage>*>: one slot of the hash table.
struct UintIBSTCreatorMovementMessageEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorMovementMessageEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<MovementMessage>*: the counts of a hash table.
struct UintIBSTCreatorMovementMessageEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorMovementMessageEntry* GetNewEntry(UintIBSTCreatorMovementMessageEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorMovementMessageEntry* UintIBSTCreatorMovementMessageEntryKernel::GetNewEntry(UintIBSTCreatorMovementMessageEntry* entries)
{
    UintIBSTCreatorMovementMessageEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x140f3ba60  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_MovementMessage {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_MovementMessage(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_MovementMessage(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_MovementMessage

// @f4 0x140f3ba80  bscore/BSTScatterTable.h:916
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_MovementMessage(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision_2(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}

// @f4 0x140f3bb40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision_2 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_MovementMessage(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MovementMessage(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision_2

// @f4 0x140f3bc90  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2 {
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_MovementMessage(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(char* a_map, const uint32_t* aKey, void* aValue)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *aKey, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, aKey, aValue, &inserted)) {
		BSTScatterTableBase_Rehash_MovementMessage(a_map);
	}
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2

// @f4 0x142aaf660  game/ai/movement/MovementMessageActorCollision.cpp:24
namespace ns_init_autoRegisterMovementMessageActorCollision {
extern unsigned char autoRegisterMovementMessageActorCollision[];
extern uint32_t icrc_MovementMessageActorCollision;
extern uint32_t S2_MovementMessageActorCollision;

void AutoRegisterPathing_ctor_MovementMessageActorCollision(void*, uint32_t);
uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementMessageActorCollision();

void init_autoRegisterMovementMessageActorCollision()
{
    if ((S2_MovementMessageActorCollision & 1) == 0) {
        S2_MovementMessageActorCollision |= 1;
        icrc_MovementMessageActorCollision = BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageActorCollision, "MovementMessageActorCollision", BSCRC32::FORCE_CASE_NONE, 0);
    }
    AutoRegisterPathing_ctor_MovementMessageActorCollision(autoRegisterMovementMessageActorCollision, icrc_MovementMessageActorCollision);
    atexit_atonexit(atexit_autoRegisterMovementMessageActorCollision);
}
}   // namespace ns_init_autoRegisterMovementMessageActorCollision

// @f4 0x142be54b0
namespace ns_atexit_autoRegisterMovementMessageActorCollision {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessageActorCollision;

void atexit_autoRegisterMovementMessageActorCollision()
{
    autoRegisterMovementMessageActorCollision = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementMessageActorCollision
