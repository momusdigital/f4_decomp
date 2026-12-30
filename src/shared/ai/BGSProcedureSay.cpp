// Functions of shared/ai/BGSProcedureSay in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/EntryManager.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/IProcedure.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/Member8_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolState.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "BSFixedString.h"
#include "enums/BSContainer.h"

// @f4 0x1406fdc50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureSay_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSay_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureSay_lambda_3917b636_operator_call

// @f4 0x1406fdca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSay_lambda_4b841932_operator_call {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};



extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool BGSProcedureSay_lambda_4b841932_operator_call(void* unused, Record** aHandle)
{
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureSay_lambda_4b841932_operator_call

// @f4 0x1406fdcf0  shared/ai/BGSProcedureSay.cpp:54
namespace ns_BGSProcedureSay_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureSay@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSay {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureSay_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureSay::GetNumParamsExpected()
{
    return 5;
}
}   // namespace ns_BGSProcedureSay_GetNumParamsExpected

// @f4 0x1406fe100  shared/ai/BGSProcedureSay.cpp:61
namespace ns_BGSProcedureSay_InitSDM {
class BGSProcedureSay; // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureSay, IProcedure>          ProcedureSayCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" const char    str_Say[];
extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes;
extern "C" uint64_t      autoRegBGSProcedureSay;
extern "C" uint32_t      S14_BGSProcedureSay;
extern "C" void          atexit_BGSProcedureSay_InitSDM_autoRegBGSProcedureSay();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureSayFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes.Assign( str_Say );

    if ( ( S14_BGSProcedureSay & 1 ) == 0 )
    {
        S14_BGSProcedureSay |= 1;
        void* self = new ( &autoRegBGSProcedureSay )
            AutoRegisterFactory<ProcedureSayCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureSay ) AutoRegisterCreator<BGSProcedureSay, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureSay_InitSDM_autoRegBGSProcedureSay );
    }
}
}   // namespace ns_BGSProcedureSay_InitSDM

// @f4 0x1406fe230  shared/ai/BGSProcedureSay.cpp:214
// The destructor of IProcedureTreeExecState: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

IProcedureTreeExecState::~IProcedureTreeExecState()
{
}

// @f4 0x1406fe250  shared/ai/BGSProcedureSay.cpp:221
namespace ns_BGSProcedureSayExecState_RecycleChildren {
// src: RTTI .?AVBGSProcedureSayExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSayExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureSayExecState::RecycleChildren()
{
}
}   // namespace ns_BGSProcedureSayExecState_RecycleChildren

// @f4 0x1406fe260  shared/ai/BGSProcedureSay.cpp:193
struct BoolSource {
    void* unk00;
    uint8_t value;
};

struct ByteBufferWriter {
    void* vtable;
    char* data;
    uint32_t size;
    uint32_t position;
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBufferWriter* buffer, uint32_t newSize);

void BGSProcedureSayExecState_SaveGame(BoolSource* source, ByteBufferWriter* buffer)
{
    uint32_t newPosition = buffer->position + 1;
    uint8_t value = source->value;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    buffer->data[buffer->position] = value;
    buffer->position = newPosition;
}

// @f4 0x1406fe2b0  shared/ai/BGSProcedureSay.cpp:200
namespace ns_BGSProcedureSayExecState_LoadGame {
struct BGSProcedureSayExecState;

struct BGSProcedureSayExecState
{
	char pad00[0x8];
	Member8_Object k8;
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BGSProcedureSayExecState_LoadGame(BGSProcedureSayExecState* apThis, unsigned __int64 apLoadGameBuffer)
{
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k8, 1, 1);
}
}   // namespace ns_BGSProcedureSayExecState_LoadGame

// @f4 0x1406fe2d0  shared/ai/BGSProcedureSay.cpp:207
// src: RTTI .?AVBGSProcedureSayExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSayExecState {
public:
    virtual void RecycleChildren();  // vtable slot 2
    virtual void InitLoadGame();  // vtable slot 8
};

// Does nothing in this class.
void BGSProcedureSayExecState::InitLoadGame()
{
}

// @f4 0x1406fe2e0  game/ai/AIProcess.h:1380
void* BGSProcedureSay_lambda_0ca4d36f_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1406fe2f0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureSay_lambda_0ca4d36f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureSay_lambda_0ca4d36f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSay_lambda_0ca4d36f_operator_call

// @f4 0x1406fe320  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureSay_lambda_ff79dc25_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureSay_lambda_ff79dc25_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSay_lambda_ff79dc25_operator_call

// @f4 0x1406fe340  shared/ai/BGSProcedureSay.cpp:228
namespace ns_UnitTestBGSProcedureSay {
struct BSFixedString {
    const char* data;
};

struct Obj {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct Val {
    void** vtbl;
    Obj* GetObj() {
        typedef Obj* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct Entry {
    const char* key;
    Val* val;
    Entry* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct Table {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    Entry* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    Entry* entries;

    Entry* Find(uint32_t h, const BSFixedString& key) {
        Entry* res = 0;
        if (entries) {
            Entry* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" Table* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    Table* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    Entry* found = tbl->Find(h, k);
    if (found && found->val) {
        Obj* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureSay

// @f4 0x1406fe400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureSay_lambda_c23edfac_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSay_lambda_c23edfac_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureSay_lambda_c23edfac_operator_call

// @f4 0x1406fe480  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureSay_lambda_30a9e1b9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSay_lambda_30a9e1b9_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureSay_lambda_30a9e1b9_operator_call

// @f4 0x1406fe530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSay_lambda_934ffd2c_operator_call {
// Global manager object passed to the handler below.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* arg);

// Forwards the argument to the global manager's handler and reports success.
bool BGSProcedureSay_lambda_934ffd2c_operator_call(void* unused, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureSay_lambda_934ffd2c_operator_call

// @f4 0x1406fe550  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSay_lambda_934ffd2c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureSay_lambda_934ffd2c_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureSay_lambda_934ffd2c_helper_func_cdecl

// @f4 0x1406fe5a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSay_lambda_d2412b12_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureSay_lambda_d2412b12_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureSay_lambda_d2412b12_operator_call

// @f4 0x1406fe5f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSay_lambda_d2412b12_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureSay_lambda_d2412b12_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedureSay_lambda_d2412b12_helper_func_cdecl

// @f4 0x1406fe670  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureSay_lambda_b03f5823_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureSay_lambda_b03f5823_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSay_lambda_b03f5823_operator_call

// @f4 0x1406fe6b0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureSay_lambda_5894083a_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureSay_lambda_5894083a_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSay_lambda_5894083a_operator_call

// @f4 0x1406fe6f0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureSay_lambda_f4a57777_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureSay_lambda_f4a57777_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSay_lambda_f4a57777_operator_call

// @f4 0x1406fe720  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureSay {
class BGSProcedureSay;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSay, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSay, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureSay, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSay, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSay, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSay, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureSay

// @f4 0x1406fe770  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureSay {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureSay;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureSay(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureSay;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureSay

// @f4 0x1406fe7c0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSayParamTypes_ctor {
struct ProcedureCondition;
struct ProcedureParameter;

struct ConditionList
{
    ProcedureCondition* entries;
    uint32_t count;

    ConditionList();
};

struct ConditionLock
{
    uint32_t state;
    uint32_t ownerThread;

    ConditionLock();
};

void BSTArrayHeapAllocator_ctor(ConditionList* conditions);
void BSTArrayBase_ctor(ConditionLock* lock);

inline ConditionList::ConditionList()
{
    BSTArrayHeapAllocator_ctor(this);
}

inline ConditionLock::ConditionLock()
{
    BSTArrayBase_ctor(this);
}

struct ParameterArray
{
    ConditionList ParametersA;
    ConditionLock lock;
    bool enabled;

    ParameterArray() : enabled(false) {}
};

class BGSProcedureBase
{
public:
    virtual void Execute();

    ParameterArray conditions;
    uint32_t parameterCount;
    ProcedureParameter* parameters;

    BGSProcedureBase() : parameterCount(0), parameters(0) {}
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSayParamTypes[];

template <class Base, const BGSProcedureParamInfo* ParameterTypes>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() {}
    BGSProcedureTyped* BGSProcedureTyped_BGSProcedureBase_kProcedureSayParamTypes_ctor();
};

template <>
BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>*
BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::BGSProcedureTyped_BGSProcedureBase_kProcedureSayParamTypes_ctor()
{
    this->BGSProcedureTyped::BGSProcedureTyped();
    return this;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSayParamTypes_ctor

// @f4 0x1406fe820  shared/ai/BGSProcedureSay.h:49
namespace ns_BGSProcedureSay_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSay)



void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ParameterArray
{
    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : Parameters_bPointerMode(false)
    {
    }
    virtual ~BGSProcedureBase();

    ParameterArray unknown08;
    bool Parameters_bPointerMode;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureSay : public BGSProcedureBase
{
public:
    BGSProcedureSay();
};

BGSProcedureSay::BGSProcedureSay()
{
}
}   // namespace ns_BGSProcedureSay_ctor

// @f4 0x1406fe8c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureSay {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureSay(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureSay

// @f4 0x1406fe910
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSay {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSay(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSay

// @f4 0x1406fe960
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureSayParamTypes {
// BGSProcedureTyped_scalar_deleting_dtor_kProcedureSayParamTypes: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatValueNode
{
public:
    virtual CombatValueNode* BGSProcedureTyped_scalar_deleting_dtor_kProcedureSayParamTypes(unsigned int a_flags);

    void BGSProcedureBase_dtor();
};

CombatValueNode* CombatValueNode::BGSProcedureTyped_scalar_deleting_dtor_kProcedureSayParamTypes(unsigned int a_flags)
{
    BGSProcedureBase_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureSayParamTypes

// @f4 0x1406fe9c0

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
//   BSTDerivedCreator<BGSProcedureSay, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureSay_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1406fea10
namespace ns_BGSProcedureSay_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureSay, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureSay
{
public:
	virtual ~BGSProcedureSay() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureSay_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureSay::BGSProcedureSay_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureSay::~BGSProcedureSay();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureSay_scalar_deleting_dtor

// @f4 0x1406feb10  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureSay_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406feb30  shared/ai/BGSProcedureSay.h:56
namespace ns_BGSProcedureSay_GetMentalOnly {
class BGSProcedureSay;

bool BGSProcedureSay_GetMentalOnly(const BGSProcedureSay*)
{
    return true;
}
}   // namespace ns_BGSProcedureSay_GetMentalOnly

// @f4 0x1406feb40  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureSayParamTypes {
extern const BGSProcedureParamInfo kProcedureSayParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureSayParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureSayParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureSayParamTypes

// @f4 0x1406feb60  shared/tesforms/world/TESObjectREFR.h:840
// TESObjectREFR_GetSayToTopic: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct ExtraDataList {
    uint64_t unk00;  // 00

    void ExtraDataList_GetExtraSayToTopic();
};

struct TESObjectREFR {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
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
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    ExtraDataList* inner;  // 100

    void TESObjectREFR_GetSayToTopic();
};

void TESObjectREFR::TESObjectREFR_GetSayToTopic()
{
    inner->ExtraDataList_GetExtraSayToTopic();
}

// @f4 0x1406feb70  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureSayParamTypes {
extern const BGSProcedureParamInfo kProcedureSayParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureSayParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureSayParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureSayParamTypes

// @f4 0x1406feb90  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureSayParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureSayParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureSayParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406febb0  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureSayParamTypes {
class BGSProcedureBase;

class IPackageDataTypeCheck
{
public:
    virtual ~IPackageDataTypeCheck();
    virtual uint32_t GetType() const;
};

struct ProcedureParameterInfo
{
    const IPackageDataTypeCheck* parameter;
    const char* name;
    const char* description;
};

extern const ProcedureParameterInfo kProcedureSayParamTypes_0_pTypeCheck[];

uint32_t BGSProcedureTyped_QExpectedParamTypeName_kProcedureSayParamTypes(const BGSProcedureBase*, uint32_t iparamIndex)
{
    return kProcedureSayParamTypes_0_pTypeCheck[iparamIndex].parameter->GetType();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureSayParamTypes

// @f4 0x1406febd0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSayParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSayParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSayParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSayParamTypes_QType

// @f4 0x1406febe0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSayParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureSayParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSayParamTypes_QTypeS

// @f4 0x142a5f4b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSay {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSay();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSay() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSay);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSay

// @f4 0x142a5f4e0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureSay()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5f4f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSay {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSay();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSay()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSay);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSay

// @f4 0x142a5f500  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSay {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSay();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSay()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSay);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSay

// @f4 0x142a5f510  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSay {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSay();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSay()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSay);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSay

// @f4 0x142a5f520  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSay {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSay();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSay()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSay);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSay

// @f4 0x142a5f530  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSay {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSay();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSay()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSay);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSay

// @f4 0x142a5f550  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSProcedureSay {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSProcedureSay();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSProcedureSay()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSProcedureSay);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSProcedureSay

// @f4 0x142a5f570  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSay {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSay();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSay()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSay);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSay

// @f4 0x142a5f590  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName {
extern unsigned char BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName();

void init_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName

// @f4 0x142a5f5b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSay {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSay();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSay()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSay);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSay

// @f4 0x142a5f5d0  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSay();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSay()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSay);
}

// @f4 0x142a5f5f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSay {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSay();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSay()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSay);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSay

// @f4 0x142a5f610  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSay {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSay();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSay()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSay);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSay

// @f4 0x142a5f630  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSay {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSay();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSay()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSay);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSay

// @f4 0x142a5f650  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSay {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSay();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSay()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSay);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSay

// @f4 0x142a5f670  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSay {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSay();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSay()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSay);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSay

// @f4 0x142a5f690  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSay {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSay();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSay()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSay);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSay

// @f4 0x142a5f6b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSay {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSay();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSay()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSay);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSay

// @f4 0x142a5f6d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureSay {
extern float DEG_1_BGSProcedureSay;
extern float real_41700000;
extern float DEG_15_BGSProcedureSay;

void init_DEG_15_BGSProcedureSay()
{
	DEG_15_BGSProcedureSay = real_41700000 * DEG_1_BGSProcedureSay;
}
}   // namespace ns_init_DEG_15_BGSProcedureSay

// @f4 0x142a5f6f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureSay {
extern float DEG_TO_RAD_BGSProcedureSay;
extern float DEG_1_BGSProcedureSay;

void init_DEG_1_BGSProcedureSay()
{
    DEG_1_BGSProcedureSay = DEG_TO_RAD_BGSProcedureSay;
}
}   // namespace ns_init_DEG_1_BGSProcedureSay

// @f4 0x142a5f710  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureSay[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureSay()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureSay, 0);
}

// @f4 0x142a5f720  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureSay {
extern float fHk2BSScaleSC_BGSProcedureSay;
extern float fBS2HkScaleSC_BGSProcedureSay;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureSay()
{
    fBS2HkScaleSC_BGSProcedureSay = 1.0f / fHk2BSScaleSC_BGSProcedureSay;
    return 1.0f / fHk2BSScaleSC_BGSProcedureSay;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureSay

// @f4 0x142a5f740  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSay {
extern float DEG_15_BGSProcedureSay;
extern float fMaxAngleToConsiderForwardC_BGSProcedureSay;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSay()
{
    fMaxAngleToConsiderForwardC_BGSProcedureSay = DEG_15_BGSProcedureSay;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSay

// @f4 0x142a5f760  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSay {
extern float DEG_15_BGSProcedureSay;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSay;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSay()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSay = DEG_15_BGSProcedureSay;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSay

// @f4 0x142a5f780  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureSay {
extern float DEG_1_BGSProcedureSay;
extern float fSmallAngleS_BGSProcedureSay;

void init_Movement_Constants_fSmallAngleS_BGSProcedureSay()
{
    fSmallAngleS_BGSProcedureSay = DEG_1_BGSProcedureSay;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureSay

// @f4 0x142a5f7a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSay {
extern float DEG_1_BGSProcedureSay;
extern float fSmallAngleSpeedS_BGSProcedureSay;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSay()
{
    fSmallAngleSpeedS_BGSProcedureSay = DEG_1_BGSProcedureSay;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSay

// @f4 0x142a5f7c0  shared/ai/BGSProcedureSay.cpp:44
namespace ns_init_kProcedureSayParamTypes {
extern const char* kProcedureSayParamTypes_1_pParamName;
extern const char* kProcedureSayParamTypes_2_pParamName;
extern const char* kProcedureSayParamTypes_3_pParamName;
extern const char* kProcedureSayParamTypes_4_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataTopic_BGSPackageDataTopic_vftable[];
extern unsigned char kProcedureSayParamTypes_0_bRequired;
extern unsigned char kProcedureSayParamTypes_1_bRequired;
extern unsigned char kProcedureSayParamTypes_2_bRequired;
extern unsigned char kProcedureSayParamTypes_3_bRequired;
extern unsigned char kProcedureSayParamTypes_4_bRequired;
extern void* kProcedureSayParamTypes_0_pTypeCheck;
extern void* kProcedureSayParamTypes_1_pTypeCheck;
extern void* kProcedureSayParamTypes_2_pTypeCheck;
extern void* kProcedureSayParamTypes_3_pTypeCheck;
extern void* kProcedureSayParamTypes_4_pTypeCheck;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic();

void init_kProcedureSayParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic = BGSPackageDataTypeCheck_BGSPackageDataTopic_BGSPackageDataTopic_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic);
    }
    kProcedureSayParamTypes_0_bRequired = 1;
    kProcedureSayParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;
    kProcedureSayParamTypes_1_pParamName = "Target";
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef | 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureSayParamTypes_1_bRequired = 0;
    kProcedureSayParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureSayParamTypes_2_pParamName = "FinishSpeaking";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureSayParamTypes_2_bRequired = 1;
    kProcedureSayParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureSayParamTypes_3_pParamName = "LookAtTarget";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureSayParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureSayParamTypes_3_bRequired = 1;
    kProcedureSayParamTypes_4_pParamName = "ForceSubtitle";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureSayParamTypes_4_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureSayParamTypes_4_bRequired = 1;
}
}   // namespace ns_init_kProcedureSayParamTypes

// @f4 0x142a5f940  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureSay {
extern float fBS2HkScaleSC_BGSProcedureSay;
extern float vBS2HkScaleSC_BGSProcedureSay;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureSay;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureSay;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureSay()
{
	vBS2HkScaleSC_BGSProcedureSay = fBS2HkScaleSC_BGSProcedureSay;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureSay = fBS2HkScaleSC_BGSProcedureSay;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureSay = fBS2HkScaleSC_BGSProcedureSay;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureSay

// @f4 0x142a5f970  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureSay {
extern float fHk2BSScaleSC_BGSProcedureSay;
extern float vHk2BSScaleSC_BGSProcedureSay;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureSay;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureSay;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureSay()
{
	vHk2BSScaleSC_BGSProcedureSay = fHk2BSScaleSC_BGSProcedureSay;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureSay = fHk2BSScaleSC_BGSProcedureSay;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureSay = fHk2BSScaleSC_BGSProcedureSay;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureSay

// @f4 0x142bbb890
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bbb8f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSay {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSay()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSay

// @f4 0x142bbb900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSay {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSay()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSay

// @f4 0x142bbb910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSay {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSay()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSay

// @f4 0x142bbb920
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSay {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSay()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSay

// @f4 0x142bbb930
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSay() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSay

// @f4 0x142bbb940
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSProcedureSay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSProcedureSay() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSayParamTypes_BGSProcedureSay

// @f4 0x142bbb950
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSay() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSay

// @f4 0x142bbb960
namespace ns_atexit_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureSayExecState_IProcedureTreeExecState_TypeName

// @f4 0x142bbb970
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSay() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSay

// @f4 0x142bbb980
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSay() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSay

// @f4 0x142bbb990
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSay() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSay

// @f4 0x142bbb9a0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSay() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSay

// @f4 0x142bbb9b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSay() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }

// @f4 0x142bbb9c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSay() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSay

// @f4 0x142bbb9d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSay() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSay

// @f4 0x142bbb9e0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSay() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSay

// @f4 0x142bbb9f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSay() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSay

// @f4 0x142bbba00
namespace ns_atexit_BGSProcedureSay_InitSDM_autoRegBGSProcedureSay {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureSay;

void atexit_BGSProcedureSay_InitSDM_autoRegBGSProcedureSay()
{
    autoRegBGSProcedureSay = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureSay_InitSDM_autoRegBGSProcedureSay
