// Functions of shared/ai/BGSProcedureLockUnlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IProcedure.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "BSFixedString.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IBSTCreator.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSPathingRequest.h"
#include "Actor.h"
#include "types/CustomActorPackageData.h"
#include "types/BGSVisitProceduresInitActorLocation.h"
#include "enums/BSContainer.h"

// @f4 0x1406e8250  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureLockUnlock_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406e8270  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureLockUnlock_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureLockUnlock_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406e82b0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureLockUnlock_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406e82c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureLockUnlock_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureLockUnlock_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureLockUnlock_lambda_3917b636_operator_call

// @f4 0x1406e8310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureLockUnlock_lambda_4b841932_operator_call {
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
bool BGSProcedureLockUnlock_lambda_4b841932_operator_call(void* unused, Record** aHandle)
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
}   // namespace ns_BGSProcedureLockUnlock_lambda_4b841932_operator_call

// @f4 0x1406e8360  shared/ai/BGSProcedureLockUnlock.cpp:68
namespace ns_BGSProcedureLock_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureLock@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureLock {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureLock_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 2 for this class.
uint32_t BGSProcedureLock::GetNumParamsExpected()
{
    return 2;
}
}   // namespace ns_BGSProcedureLock_GetNumParamsExpected

// @f4 0x1406e8370  shared/ai/BGSProcedureLockUnlock.cpp:109
namespace ns_BGSProcedureLock_InitActorLocation {
// src: RTTI - BGSProcedureLock, virtual function slot 10 (vtable offset 0x48)

struct IAIWorldLocation;

struct ObjectVtbl
{
    char unknown[0x98];
    bool (*is_usable)(IAIWorldLocation *self);
};

struct IAIWorldLocation
{
    ObjectVtbl *vtbl;
};

struct LockVtbl
{
    char unknown[0x48];
    void (*run)(void *self, void *argument);
};

struct BGSProcedureLock
{
    LockVtbl *vtbl;
};

struct Holder
{
    char unknown[0x08];
    IAIWorldLocation *object;
};

struct BGSProcessContext
{
    char unknown[0x08];
    Holder *rExecState;
};


void BGSVisitProceduresInitActorLocation_SetInitialLocation(BGSVisitProceduresInitActorLocation *result, IAIWorldLocation *object);

void BGSProcedureLock_InitActorLocation(BGSProcedureLock *self, BGSProcessContext *arContext, BGSVisitProceduresInitActorLocation& arVisitor)
{
    Holder *holder = arContext->rExecState;
    if (holder->object == 0 || !holder->object->vtbl->is_usable(holder->object))
    {
        self->vtbl->run(self, arContext);
    }

    if (holder->object != 0 && holder->object->vtbl->is_usable(holder->object))
    {
        BGSVisitProceduresInitActorLocation_SetInitialLocation(&arVisitor, holder->object);
        arVisitor.bRandomizeLocationInInterior = true;
    }
}
}   // namespace ns_BGSProcedureLock_InitActorLocation

// @f4 0x1406e8400  shared/ai/BGSProcedureLockUnlock.cpp:139
namespace ns_BGSProcedureLock_InitExecState {
uint64_t BGSProcedureBase_AllocateLocation(uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t BGSProcedureBase_ParameterArray_GetParam_2(uint64_t, uint32_t, uint64_t);

void BGSProcedureLock_InitExecState(uint64_t self, uint64_t arContext)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arContext + 0x8);
    BGSProcedureBase_AllocateLocation(self, arContext, 0, value1 + 0x8);
    *reinterpret_cast<uint8_t*>(value1 + 0x10) = 1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arContext);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x10);
    const uint64_t callResult2 = BGSProcedureBase_ParameterArray_GetParam_2(self + 0x8, 1, value5);
    if (!(callResult2 == 0)) {
        const uint8_t value7 = *reinterpret_cast<const uint8_t*>(callResult2 + 0x8);
        *reinterpret_cast<uint8_t*>(value1 + 0x12) = ((static_cast<uint8_t>(static_cast<uint32_t>(value7)) >> 1) & 1);
        return;
    }
    *reinterpret_cast<uint8_t*>(value1 + 0x12) = 1;
    return;
}
}   // namespace ns_BGSProcedureLock_InitExecState

// @f4 0x1406e8480  shared/ai/BGSProcedureLockUnlock.cpp:167
namespace ns_BGSProcedureLock_Process {
extern "C" void BGSProcedureLockUnlockExecState_Process(void* self, void* arg);

struct VTable {
    uint64_t unk_field_1[9];
    void (*func48)(void* self, void* arg);
    uint64_t unk_field_2[9];
    bool (*func98)(void* self);
};

struct BGSProcedureLock {
    VTable* vtable;
};

struct Inner {
    uint64_t unk_field_3;
    BGSProcedureLock* obj;
};

struct BGSProcessContext {
    uint64_t rParams;
    Inner* rExecState;
};

extern "C" void BGSProcedureLock_Process(BGSProcedureLock* self, BGSProcessContext* arContext)
{
    Inner* inner = arContext->rExecState;
    BGSProcedureLock* obj = inner->obj;
    if (obj == nullptr || !obj->vtable->func98(obj)) {
        self->vtable->func48(self, arContext);
        obj = inner->obj;
        if (obj == nullptr || !obj->vtable->func98(obj)) {
            return;
        }
    }
    BGSProcedureLockUnlockExecState_Process(inner, arContext);
}
}   // namespace ns_BGSProcedureLock_Process

// @f4 0x1406e8500  shared/ai/BGSProcedureLockUnlock.cpp:87
namespace ns_BGSProcedureLock_CreateExecState {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class LocalBGSLoadGameBuffer;
class IProcedureTreeExecState;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(LocalBGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void LoadStringA(LocalBGSLoadGameBuffer* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC_uint64(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class LocalBSFixedString
{
public:
    LocalBSFixedString() { BSFixedString_ctor(this); }
    ~LocalBSFixedString() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState
{
public:
    virtual void Unk00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame();
    virtual void LoadGame(LocalBGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData) throw();
};

struct LocalIBSTCreator
{
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    LocalBSFixedString key;
    LocalIBSTCreator* value;
    FactoryEntry* next;
};

class LocalBSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const LocalBSFixedString& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IProcedureTreeExecState() throw();

extern LocalBSFixedString BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState;

struct BGSProcedureLock { void* pad[7]; IProcedureTreeExecState* BGSProcedureLock_CreateExecState(); };
IProcedureTreeExecState* BGSProcedureLock::BGSProcedureLock_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedureLock_CreateExecState

// @f4 0x1406e85a0  shared/ai/BGSProcedureLockUnlock.cpp:75
namespace ns_BGSProcedureLock_InitSDM {
class BGSProcedureLock; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureLock, IProcedure>         ProcedureLockCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes;
extern "C" uint64_t      autoRegBGSProcedureLock;
extern "C" uint32_t      S14_BGSProcedureLockUnlock;
extern "C" void          atexit_BGSProcedureLock_InitSDM_autoRegBGSProcedureLock();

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

void RegisterProcedureLockFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes.Assign( "LockDoors" );

    if ( ( S14_BGSProcedureLockUnlock & 1 ) == 0 )
    {
        S14_BGSProcedureLockUnlock |= 1;
        void* self = new ( &autoRegBGSProcedureLock )
            AutoRegisterFactory<ProcedureLockCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureLock ) AutoRegisterCreator<BGSProcedureLock, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureLock_InitSDM_autoRegBGSProcedureLock );
    }
}
}   // namespace ns_BGSProcedureLock_InitSDM

// @f4 0x1406e86d0  shared/ai/BGSProcedureLockUnlock.cpp:212
namespace ns_BGSProcedureUnlock_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureUnlock@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureUnlock {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureUnlock_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureUnlock::GetNumParamsExpected()
{
    return 1;
}
}   // namespace ns_BGSProcedureUnlock_GetNumParamsExpected

// @f4 0x1406e86e0  shared/ai/BGSProcedureLockUnlock.cpp:232
namespace ns_BGSProcedureUnlock_InitExecState {
uint64_t BGSProcedureBase_AllocateLocation(uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t BGSProcedureUnlock_InitExecState(uint64_t self, uint64_t arContext)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arContext + 0x8);
    const uint64_t callResult1 = BGSProcedureBase_AllocateLocation(self, arContext, 0, value1 + 0x8);
    *reinterpret_cast<uint8_t*>(value1 + 0x10) = 0;
    *reinterpret_cast<uint8_t*>(value1 + 0x12) = 0;
    return callResult1;
}
}   // namespace ns_BGSProcedureUnlock_InitExecState

// @f4 0x1406e8710  shared/ai/BGSProcedureLockUnlock.cpp:264
namespace ns_BGSProcedureUnlock_Process {
extern "C" void BGSProcedureLockUnlockExecState_Process(void* self, void* arg);

struct VTable {
    uint64_t unk_field_1[9];
    void (*func48)(void* self, void* arg);
    uint64_t unk_field_2[9];
    bool (*func98)(void* self);
};

struct BGSProcedureUnlock {
    VTable* vtable;
};

struct Inner {
    uint64_t unk_field_3;
    BGSProcedureUnlock* obj;
};

struct BGSProcessContext {
    uint64_t rParams;
    Inner* rExecState;
};

extern "C" void BGSProcedureUnlock_Process(BGSProcedureUnlock* self, BGSProcessContext* arContext)
{
    Inner* inner = arContext->rExecState;
    BGSProcedureUnlock* obj = inner->obj;
    if (obj == nullptr || !obj->vtable->func98(obj)) {
        self->vtable->func48(self, arContext);
        obj = inner->obj;
        if (obj == nullptr || !obj->vtable->func98(obj)) {
            return;
        }
    }
    BGSProcedureLockUnlockExecState_Process(inner, arContext);
}
}   // namespace ns_BGSProcedureUnlock_Process

// @f4 0x1406e8790  shared/ai/BGSProcedureLockUnlock.cpp:254
namespace ns_BGSProcedureUnlock_CreateExecState {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class LocalBGSLoadGameBuffer;
class IProcedureTreeExecState;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(LocalBGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void LoadStringA(LocalBGSLoadGameBuffer* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC_uint64(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class LocalBSFixedString
{
public:
    LocalBSFixedString() { BSFixedString_ctor(this); }
    ~LocalBSFixedString() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState
{
public:
    virtual void Unk00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame();
    virtual void LoadGame(LocalBGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData) throw();
};

struct LocalIBSTCreator
{
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    LocalBSFixedString key;
    LocalIBSTCreator* value;
    FactoryEntry* next;
};

class LocalBSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const LocalBSFixedString& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IProcedureTreeExecState() throw();

extern LocalBSFixedString BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState;

struct BGSProcedureUnlock { void* pad[7]; IProcedureTreeExecState* BGSProcedureUnlock_CreateExecState(); };
IProcedureTreeExecState* BGSProcedureUnlock::BGSProcedureUnlock_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedureUnlock_CreateExecState

// @f4 0x1406e8830  shared/ai/BGSProcedureLockUnlock.cpp:219
namespace ns_BGSProcedureUnlock_InitSDM {
class BGSProcedureUnlock; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureUnlock, IProcedure>       ProcedureUnlockCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes;
extern "C" uint64_t      autoRegBGSProcedureUnlock;
extern "C" uint32_t      S15_BGSProcedureLockUnlock;
extern "C" void          atexit_BGSProcedureUnlock_InitSDM_autoRegBGSProcedureUnlock();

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

void RegisterProcedureUnlockFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes.Assign( "UnlockDoors" );

    if ( ( S15_BGSProcedureLockUnlock & 1 ) == 0 )
    {
        S15_BGSProcedureLockUnlock |= 1;
        void* self = new ( &autoRegBGSProcedureUnlock )
            AutoRegisterFactory<ProcedureUnlockCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureUnlock ) AutoRegisterCreator<BGSProcedureUnlock, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureUnlock_InitSDM_autoRegBGSProcedureUnlock );
    }
}
}   // namespace ns_BGSProcedureUnlock_InitSDM

// @f4 0x1406e8960  shared/ai/BGSProcedureLockUnlock.cpp:100
namespace ns_BGSProcedureLockUnlockExecState_ctor {
class BGSProcedureLockUnlockExecState_ctor_Base
{
public:
    BGSProcedureLockUnlockExecState_ctor_Base() : data(NULL), a(1), b(0) {}
    virtual ~BGSProcedureLockUnlockExecState_ctor_Base();

    void*   data; // 0x08
    uint8_t a;    // 0x10
    uint8_t b;    // 0x11
    uint8_t lock; // 0x12
};

// Reasoned: constructor of the lock/unlock procedure state.
class BGSProcedureLockUnlockExecState : public BGSProcedureLockUnlockExecState_ctor_Base
{
public:
    BGSProcedureLockUnlockExecState();
    virtual ~BGSProcedureLockUnlockExecState();
};

BGSProcedureLockUnlockExecState::BGSProcedureLockUnlockExecState()
{
    lock = 1;
}
}   // namespace ns_BGSProcedureLockUnlockExecState_ctor

// @f4 0x1406e8990  shared/ai/BGSProcedureLockUnlock.cpp:438
namespace ns_BGSProcedureLockUnlockExecState_dtor {
extern void* BGSProcedureLockUnlockExecState_vftable[];
extern void* IProcedureTreeExecState_vftable[];
void BGSProcedureLockUnlockExecState_RecycleChildren(void* apThis);

void BGSProcedureLockUnlockExecState_dtor(void** apThis)
{
	*apThis = BGSProcedureLockUnlockExecState_vftable;
	BGSProcedureLockUnlockExecState_RecycleChildren(apThis);
	*apThis = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureLockUnlockExecState_dtor

// @f4 0x1406e89c0  shared/ai/BGSProcedureLockUnlock.cpp:448
namespace ns_BGSProcedureLockUnlockExecState_RecycleChildren {
extern "C" void* BSTSingletonImplicit_QInstance_IAIWorldLocation();
extern "C" void* BSTFactoryManager_GetFactory_IAIWorldLocation(void* a, void* b);

class IAIWorldLocation;
struct BGSProcedureLockUnlockExecState {
    uint64_t unk00;
    IAIWorldLocation* pLocation;
};

extern "C" void BGSProcedureLockUnlockExecState_RecycleChildren(BGSProcedureLockUnlockExecState* self)
{
    void* p = self->pLocation;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void* (*FnB8)(void*);
        void* r = reinterpret_cast<FnB8>(vtable[0x17])(p);
        void* a = BSTSingletonImplicit_QInstance_IAIWorldLocation();
        void* b = BSTFactoryManager_GetFactory_IAIWorldLocation(a, r);
        if (b != nullptr) {
            void** vt = *reinterpret_cast<void***>(b);
            typedef void (*Fn10)(void*, void*);
            reinterpret_cast<Fn10>(vt[2])(b, p);
        }
        self->pLocation = nullptr;
    } else {
        self->pLocation = nullptr;
    }
}
}   // namespace ns_BGSProcedureLockUnlockExecState_RecycleChildren

// @f4 0x1406e8c80  shared/ai/BGSProcedureLockUnlock.cpp:394
namespace ns_BGSProcedureLockUnlockExecState_SaveGame {
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveString(const char* apString, unsigned auiLength);
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const bool* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            bool bValue = *apValues;
            unsigned uiEnd = uiPosition + 1;
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            pBuffer[uiPosition] = bValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, 1, auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual BSFixedString* GetName() const;   // return type is a guess
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
};

class BGSProcedureLockUnlockExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

    const IAIWorldLocation* pLocation;
    bool bLock;
    bool bDone;
    bool bWarnBeforeLocking;
};

// src: PC_PDB_2019 0x1406e8c80
void BGSProcedureLockUnlockExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, 1, 0);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetName()->QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->SaveData(&bLock, 1, 0);
    apSaveGameBuffer->SaveData(&bDone, 1, 0);
}
}   // namespace ns_BGSProcedureLockUnlockExecState_SaveGame

// @f4 0x1406e8d70  shared/ai/BGSProcedureLockUnlock.cpp:410
namespace ns_BGSProcedureLockUnlockExecState_LoadGame {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    void LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};


// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual void QType();
    virtual void SaveGame();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};


// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};


typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;


// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    void reset()
    {
        T* pointer = m_pointer;
        if (pointer) {
            m_pointer = 0;
            if (_InterlockedDecrement(&pointer->m_refCount) == 0)
                delete pointer;
        }
    }

    T* m_pointer;
};


// src: PC_PDB_2019 (BGSProcedureLockUnlockExecState)
class BGSProcedureLockUnlockExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pLocation;      // 08
    bool bLock;                             // 10
    bool bDone;                             // 11
    bool bWarnBeforeLocking;                // 12
};

// src: PC_PDB_2019 0x1406e8d70
void BGSProcedureLockUnlockExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasLocation;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.BSFixedString_dtor();
    }
    apLoadGameBuffer->LoadDataEndian(&bLock, sizeof(bLock), sizeof(bLock));
    apLoadGameBuffer->LoadDataEndian(&bDone, sizeof(bDone), sizeof(bDone));
}
}   // namespace ns_BGSProcedureLockUnlockExecState_LoadGame

// @f4 0x1406e8ea0  shared/ai/BGSProcedureLockUnlock.cpp:429
namespace ns_BGSProcedureLockUnlockExecState_InitLoadGame {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct IAIWorldLocation {
    virtual void Unknown00();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual void QType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Handle(Arg* arg) = 0;  // vtable +0xd0
};

// An object with an optional part at +0x8.  src: reasoned name
struct BGSProcedureLockUnlockExecState {
    char unknown000[0x8];
    IAIWorldLocation* part;

    void BGSProcedureLockUnlockExecState_InitLoadGame(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void BGSProcedureLockUnlockExecState::BGSProcedureLockUnlockExecState_InitLoadGame(Arg* apLoadGameBuffer)
{
    if (part)
        part->Handle(apLoadGameBuffer);
}
}   // namespace ns_BGSProcedureLockUnlockExecState_InitLoadGame

// @f4 0x1406e8ec0  game/ai/AIProcess.h:1380
void* BGSProcedureLockUnlock_lambda_b5a7b34a_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1406e8ed0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureLockUnlock_lambda_b5a7b34a_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureLockUnlock_lambda_b5a7b34a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureLockUnlock_lambda_b5a7b34a_operator_call

// @f4 0x1406e8f00  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureLockUnlock_lambda_9fb07f3e_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureLockUnlock_lambda_9fb07f3e_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureLockUnlock_lambda_9fb07f3e_operator_call

// @f4 0x1406e8f20  shared/ai/BGSProcedureLockUnlock.cpp:456
namespace ns_UnitTestBGSProcedureLock {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureLock

// @f4 0x1406e8fe0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureLockUnlock_lambda_3f6b9605_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureLockUnlock_lambda_3f6b9605_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureLockUnlock_lambda_3f6b9605_operator_call

// @f4 0x1406e9060  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureLockUnlock_lambda_7c460183_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureLockUnlock_lambda_7c460183_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureLockUnlock_lambda_7c460183_operator_call

// @f4 0x1406e9130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureLockUnlock_lambda_6052dca4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureLockUnlock_lambda_6052dca4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureLockUnlock_lambda_6052dca4_operator_call

// @f4 0x1406e9150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureLockUnlock_lambda_6052dca4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureLockUnlock_lambda_6052dca4_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureLockUnlock_lambda_6052dca4_helper_func_cdecl

// @f4 0x1406e91a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureLockUnlock_lambda_7c68bce0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureLockUnlock_lambda_7c68bce0_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureLockUnlock_lambda_7c68bce0_operator_call

// @f4 0x1406e91f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureLockUnlock_lambda_7c68bce0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureLockUnlock_lambda_7c68bce0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureLockUnlock_lambda_7c68bce0_helper_func_cdecl

// @f4 0x1406e9290  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureLockUnlock_lambda_7bd1ead6_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureLockUnlock_lambda_7bd1ead6_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureLockUnlock_lambda_7bd1ead6_operator_call

// @f4 0x1406e92d0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureLockUnlock_lambda_af82ce8b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureLockUnlock_lambda_af82ce8b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureLockUnlock_lambda_af82ce8b_operator_call

// @f4 0x1406e9340  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureLockUnlock_lambda_a3e61ed0_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureLockUnlock_lambda_a3e61ed0_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureLockUnlock_lambda_a3e61ed0_operator_call

// @f4 0x1406e9370  bscore/BSTArray.h:700
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class Visitor
{
public:
    uint32_t LockUtils_FindActorToWarn_operator_call(uint32_t value, uint8_t* data);
};

struct Context
{
    Visitor* visitor;
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_5479f243(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_5479f243(Context* context)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = context->visitor->LockUtils_FindActorToWarn_operator_call(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x1406e93f0  game/ai/AIProcess.h:1724
namespace ns_AIProcess_ForEachActorKnowledge_LockUtils_FindActorToWarn {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

class BSReadWriteLock
{
public:
    void BSReadWriteLock_LockForRead() throw();   // LockForRead
    void BSReadWriteLock_UnlockRead() throw();   // UnlockRead
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock* pLock;
};

class ActorKnowledge;

struct KnowledgePtr
{
    ActorKnowledge* m_pObject;
};

struct FindActorToWarn
{
    Actor* pActor;
    Actor* pActorToWarn;
    bool bNeedToRepeat;
    ForEachResult LockUtils_FindActorToWarn_operator_call(unsigned int aeHandle, const KnowledgePtr& aspKnowledge) throw();   // operator()
};

struct KnowledgeEntry
{
    unsigned int uiHandle;
    KnowledgePtr spKnowledge;
};

struct KnowledgeIter
{
    KnowledgeEntry* p;
    KnowledgeIter(KnowledgeEntry* ap) : p(ap) {}
    bool operator!=(const KnowledgeIter& o) const { return p != o.p; }
    void operator++() { ++p; }
    KnowledgeEntry* operator->() const { return p; }
};

struct KnowledgeArray
{
    KnowledgeEntry* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;

    KnowledgeIter begin() { return KnowledgeIter(size == 0 ? 0 : data); }
    KnowledgeIter end() { return KnowledgeIter(size == 0 ? 0 : data + size); }
};

class AIProcess;

BSReadWriteLock* AIProcess_QKnowledgeLock() throw();
KnowledgeArray* AIProcess_QKnowledgeArray(AIProcess* apProcess) throw();

class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess
{
public:
    void AIProcess_ForEachActorKnowledge_LockUtils_FindActorToWarn(FindActorToWarn& arFunctor);   // ForEachActorKnowledge<LockUtils::FindActorToWarn>

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// addr: 0x1406e93f0
// src: reasoned from PC_PDB_2019 0x1406e93f0 (AIProcess::ForEachActorKnowledge<LockUtils::FindActorToWarn>)
void AIProcess::AIProcess_ForEachActorKnowledge_LockUtils_FindActorToWarn(FindActorToWarn& arFunctor)
{
    if (pHigh)
    {
        BSAutoReadLock lock(AIProcess_QKnowledgeLock());
        KnowledgeArray* pKnowledge = AIProcess_QKnowledgeArray(this);
        KnowledgeIter it = pKnowledge->begin();
        KnowledgeIter last = pKnowledge->end();
        for (; it != last; ++it)
        {
            if (arFunctor.LockUtils_FindActorToWarn_operator_call(it->uiHandle, it->spKnowledge) != kContinue)
                break;
        }
    }
}
}   // namespace ns_AIProcess_ForEachActorKnowledge_LockUtils_FindActorToWarn

// @f4 0x1406e9490  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureLock {

// BSTCreateFactoryManager<BSFixedString,IProcedure,256> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterCreator<BGSProcedureLock,BSTCreateFactoryManager<BSFixedString,IProcedure,256> > // src: PDB 1.10.155
struct Creator
{
    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterCreator specializations.
extern char AutoRegisterFactory_vftable_BGSProcedureLock[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char AutoRegisterCreator_vftable_BGSProcedureLock[];    // src: PDB 1.10.155 — AutoRegisterCreator vftable

extern "C" FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();                                    // src: PDB 1.10.155 — QInstance
extern "C" void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* table, const BSFixedString* id, Creator** outCreator); // src: PDB 1.10.155 — SetAtImpl

// AutoRegisterCreator<BGSProcedureLock,...>::AutoRegisterCreator // src: PDB 1.10.155
Creator* AutoRegisterCreator_ctor_BGSProcedureLock(Creator* thisObj, const BSFixedString* arIdentifier)
{
    thisObj->vftable = &AutoRegisterFactory_vftable_BGSProcedureLock;
    Creator* registeredCreator = thisObj;

    FactoryManager* instance = BSTSingletonImplicit_QInstance_IProcedure();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&instance->factories, arIdentifier, &registeredCreator);

    thisObj->vftable = &AutoRegisterCreator_vftable_BGSProcedureLock;
    return thisObj;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureLock

// @f4 0x1406e94e0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureUnlock {
struct FixedString;
struct ProcedureFactoryTable;
struct UnlockProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;
    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* AutoRegisterFactory_vftable_BGSProcedureUnlock[];
extern const void* AutoRegisterCreator_vftable_BGSProcedureUnlock[];

ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(ProcedureFactoryTable* table, const FixedString& name,
                   UnlockProcedureCreator* const& creator);

struct UnlockProcedureCreator
{
    const void* dispatch;
    UnlockProcedureCreator* AutoRegisterCreator_ctor_BGSProcedureUnlock(const FixedString& name);
};

UnlockProcedureCreator* UnlockProcedureCreator::AutoRegisterCreator_ctor_BGSProcedureUnlock(const FixedString& arIdentifier)
{
    dispatch = AutoRegisterFactory_vftable_BGSProcedureUnlock;
    UnlockProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = BSTSingletonImplicit_QInstance_IProcedure();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(manager->Table(), arIdentifier, creator);
    dispatch = AutoRegisterCreator_vftable_BGSProcedureUnlock;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureUnlock

// @f4 0x1406e9530  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureLock {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureLock;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureLock(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureLock;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureLock

// @f4 0x1406e9580  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureUnlock {
// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUnlock,IProcedure>,
// BSTCreateFactoryManager<BSFixedString,IProcedure,256> >::AutoRegisterFactory  // src: PDB 1.10.155
// Registers the creator for the BGSProcedureUnlock identifier in the shared factory manager.

extern const unsigned char AutoRegisterFactory_vftable_BGSProcedureUnlock[];  // vftable  // src: PDB 1.10.155


// Singleton that owns the factory scatter table; the table begins just past the header.
struct BSTFactoryManager {
    const void* header;
    char factories[1];
};

extern BSTFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();  // BSTFactoryManager::QInstance  // src: PDB 1.10.155
extern void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* table, const BSFixedString* id, const void** creator);  // SetAtImpl  // src: PDB 1.10.155

struct AutoRegisterFactoryUnlock {
    const unsigned char* vftable;
};

AutoRegisterFactoryUnlock* AutoRegisterFactory_ctor_BGSProcedureUnlock(AutoRegisterFactoryUnlock* pThis, const BSFixedString* aIdentifier)
{
    pThis->vftable = AutoRegisterFactory_vftable_BGSProcedureUnlock;
    const void* pCreator = pThis;
    BSTFactoryManager* manager = BSTSingletonImplicit_QInstance_IProcedure();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&manager->factories, aIdentifier, &pCreator);
    return pThis;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureUnlock

// @f4 0x1406e95d0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureLockParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureLockParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParameterArray {
    ParameterArray() { bPointerMode = false; }

    ParamArray ParametersA;  // 00
    bool                 bPointerMode;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray  params;  // 08
    uint32_t             uiFlags;   // 28
    uint64_t             pFlagOverrides;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureLockParamTypes_ctor

// @f4 0x1406e9620
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUnlockParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureUnlockParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParameterArray {
    ParameterArray() { bPointerMode = false; }

    ParamArray ParametersA;  // 00
    bool                 bPointerMode;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray  params;  // 08
    uint32_t             uiFlags;   // 28
    uint64_t             pFlagOverrides;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUnlockParamTypes_ctor

// @f4 0x1406e96a0  shared/ai/BGSProcedureLockUnlock.h:50
namespace ns_BGSProcedureLock_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureLock)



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
class BGSProcedureLock : public BGSProcedureBase
{
public:
    BGSProcedureLock();
};

BGSProcedureLock::BGSProcedureLock()
{
}
}   // namespace ns_BGSProcedureLock_ctor

// @f4 0x1406e96f0  shared/ai/BGSProcedureLockUnlock.h:74
namespace ns_BGSProcedureUnlock_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);

struct ParameterArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    ParameterArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};

struct ProcedureRuntimeState {
    ProcedureRuntimeState() : state(0), target(0) {}
    uint32_t state;
    void* target;
};

class BGSProcedureBase {
public:
    BGSProcedureBase() : enabled(false) {}
    virtual ~BGSProcedureBase();

    ParameterArray storage;
    bool enabled;
    ProcedureRuntimeState runtime;
};

class BGSProcedureUnlock : public BGSProcedureBase {
public:
    BGSProcedureUnlock();
};

// src: RTTI BGSProcedureBase and BGSProcedureUnlock; constructor initialization.
BGSProcedureUnlock::BGSProcedureUnlock() {}
}   // namespace ns_BGSProcedureUnlock_ctor

// @f4 0x1406e99c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureLock {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureLock(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureLock

// @f4 0x1406e9a10
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureUnlock {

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
//   AutoRegisterCreator<BGSProcedureUnlock, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureUnlock_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureUnlock

// @f4 0x1406e9a60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureLock {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureLock(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureLock

// @f4 0x1406e9ab0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUnlock {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUnlock(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureUnlock

// @f4 0x1406e9b00
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureLockParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureLockParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureLockParamTypes

// @f4 0x1406e9b60
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureUnlockParamTypes {
extern void BGSProcedureBase_dtor(void*, int);
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureUnlockParamTypes(void* p1, int flags)
{
    BGSProcedureBase_dtor(p1, flags);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p1, 0);
    }
    return p1;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureUnlockParamTypes

// @f4 0x1406e9bc0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureLockUnlockExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureLockUnlockExecState(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureLockUnlockExecState

// @f4 0x1406e9c10
namespace ns_BSTDerivedCreator_BGSProcedureLock_IProcedure_scalar_deleting_dtor {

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
//   BSTDerivedCreator<BGSProcedureLock, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureLock_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureLock_IProcedure_scalar_deleting_dtor

// @f4 0x1406e9c60
namespace ns_BSTDerivedCreator_BGSProcedureUnlock_IProcedure_scalar_deleting_dtor {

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
//   BSTDerivedCreator<BGSProcedureUnlock, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureUnlock_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureUnlock_IProcedure_scalar_deleting_dtor

// @f4 0x1406e9cb0
namespace ns_BGSProcedureLock_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureLock, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureLock
{
public:
	virtual ~BGSProcedureLock() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureLock_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureLock::BGSProcedureLock_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureLock::~BGSProcedureLock();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureLock_scalar_deleting_dtor

// @f4 0x1406e9d10
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char BGSProcedureLockUnlockExecState_vftable[];
    extern char IProcedureTreeExecState_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void BGSProcedureLockUnlockExecState_RecycleChildren(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSProcedureLockUnlockExecState_scalar_deleting_dtor {
    void* vptr;

    BGSProcedureLockUnlockExecState_scalar_deleting_dtor(int flag);
};

BGSProcedureLockUnlockExecState_scalar_deleting_dtor::BGSProcedureLockUnlockExecState_scalar_deleting_dtor(int flag)
{
    vptr = BGSProcedureLockUnlockExecState_vftable;
    BGSProcedureLockUnlockExecState_RecycleChildren(this);
    vptr = IProcedureTreeExecState_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

// @f4 0x1406e9d80
namespace ns_BGSProcedureUnlock_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureUnlock, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureUnlock
{
public:
	virtual ~BGSProcedureUnlock() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureUnlock_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureUnlock::BGSProcedureUnlock_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureUnlock::~BGSProcedureUnlock();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureUnlock_scalar_deleting_dtor

// @f4 0x1406e9f20  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureLock_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e9f40  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureUnlock_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e9f60  shared/ai/BGSProcedureLockUnlock.h:59
namespace ns_BGSProcedureLock_GetMentalOnly {
class BGSProcedureLock;

bool BGSProcedureLock_GetMentalOnly(const BGSProcedureLock*)
{
    return true;
}
}   // namespace ns_BGSProcedureLock_GetMentalOnly

// @f4 0x1406e9f70  shared/ai/BGSProcedureLockUnlock.h:82
namespace ns_BGSProcedureUnlock_GetMentalOnly {
class BGSProcedureUnlock;

bool BGSProcedureUnlock_GetMentalOnly(const BGSProcedureUnlock*)
{
    return true;
}
}   // namespace ns_BGSProcedureUnlock_GetMentalOnly

// @f4 0x1406e9f80  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureLockParamTypes {
extern const BGSProcedureParamInfo kProcedureLockParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureLockParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureLockParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureLockParamTypes

// @f4 0x1406e9fa0  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureUnlockParamTypes {
extern const BGSProcedureParamInfo kProcedureUnlockParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureUnlockParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureUnlockParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureUnlockParamTypes

// @f4 0x1406e9fc0  shared/ai/bgsailockutils.h:93
namespace ns_LockUtils_FindActorToWarn_QActorToWarn {
class Actor;
struct FindActorToWarn {
    uint64_t pActor;
    void* pActorToWarn;
    void* QActorToWarn();
};

void* FindActorToWarn::QActorToWarn() {
    return pActorToWarn;
}
}   // namespace ns_LockUtils_FindActorToWarn_QActorToWarn

// @f4 0x1406e9fd0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureLockParamTypes {
extern const BGSProcedureParamInfo kProcedureLockParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureLockParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureLockParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureLockParamTypes

// @f4 0x1406e9ff0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureUnlockParamTypes {
extern const BGSProcedureParamInfo kProcedureUnlockParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureUnlockParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureUnlockParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureUnlockParamTypes

// @f4 0x1406ea010  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureLockParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureLockParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureLockParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406ea030  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureUnlockParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureUnlockParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureUnlockParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406ea050  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureLockParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureLockParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureLockParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class IPackageDataTypeCheck {
public:
    virtual void Unk00();
    virtual void GetTypeName();  // 08
};

struct Entry {
    IPackageDataTypeCheck* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureLockParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureLockParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureLockParamTypes(uint32_t iparamIndex)
{
    kProcedureLockParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureLockParamTypes

// @f4 0x1406ea070  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureUnlockParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureUnlockParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureUnlockParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class IPackageDataTypeCheck {
public:
    virtual void Unk00();
    virtual void GetTypeName();  // 08
};

struct Entry {
    IPackageDataTypeCheck* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureUnlockParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureUnlockParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureUnlockParamTypes(uint32_t iparamIndex)
{
    kProcedureUnlockParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureUnlockParamTypes

// @f4 0x1406ea090  shared/ai/bgsailockutils.h:94
namespace ns_LockUtils_FindActorToWarn_QNeedToRepeat {
struct FindActorToWarn {
    uint64_t pActor;
    uint64_t pActorToWarn;
    uint8_t bNeedToRepeat;
    unsigned int QNeedToRepeat();
};

unsigned int FindActorToWarn::QNeedToRepeat() {
    return bNeedToRepeat;
}
}   // namespace ns_LockUtils_FindActorToWarn_QNeedToRepeat

// @f4 0x1406ea0a0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureLockParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureLockParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureLockParamTypes_QType

// @f4 0x1406ea0b0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUnlockParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureUnlockParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureUnlockParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUnlockParamTypes_QType

// @f4 0x1406ea0c0  shared/ai/BGSTypedItem.h:46
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState;

class BGSProcedureLockUnlockExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureLockUnlockExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState;
}

// @f4 0x1406ea0d0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureLockParamTypes_QTypeS {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes;

const char* BGSProcedureTyped_BGSProcedureBase_kProcedureLockParamTypes_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureLockParamTypes_QTypeS

// @f4 0x1406ea0e0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUnlockParamTypes_QTypeS {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes;

const char* BGSProcedureTyped_BGSProcedureBase_kProcedureUnlockParamTypes_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureUnlockParamTypes_QTypeS

// @f4 0x1406ea0f0  shared/ai/BGSProcessContext.h:105
// Stores a byte into the object at offset 0x1c.
// src: reasoned name from the stored field offset
void BGSVisitProceduresInitActorLocation_SetRandomizeLocation(unsigned char* object, unsigned char value)
{
    object[0x1c] = value;
}

// @f4 0x142a5d420  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureLockUnlock {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureLockUnlock();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureLockUnlock() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureLockUnlock

// @f4 0x142a5d450  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureLockUnlock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5d460  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureLockUnlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureLockUnlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureLockUnlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureLockUnlock

// @f4 0x142a5d470  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureLockUnlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureLockUnlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureLockUnlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureLockUnlock

// @f4 0x142a5d480  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureLockUnlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureLockUnlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureLockUnlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureLockUnlock

// @f4 0x142a5d490  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureLockUnlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureLockUnlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureLockUnlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureLockUnlock

// @f4 0x142a5d4a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureLockUnlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureLockUnlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureLockUnlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureLockUnlock

// @f4 0x142a5d4b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureLockUnlock {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureLockUnlock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureLockUnlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureLockUnlock

// @f4 0x142a5d4c0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureLockUnlock {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureLockUnlock();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureLockUnlock

// @f4 0x142a5d4e0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSProcedureLockUnlock {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSProcedureLockUnlock();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSProcedureLockUnlock

// @f4 0x142a5d500  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSProcedureLockUnlock {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSProcedureLockUnlock();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSProcedureLockUnlock

// @f4 0x142a5d520  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureLockUnlock {
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureLockUnlock();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureLockUnlock

// @f4 0x142a5d540  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureLockUnlock {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureLockUnlock();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureLockUnlock

// @f4 0x142a5d560  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSProcedureLockUnlock {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSProcedureLockUnlock();

void init_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSProcedureLockUnlock

// @f4 0x142a5d580  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureLockUnlock {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureLockUnlock();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureLockUnlock

// @f4 0x142a5d5a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock

// @f4 0x142a5d5c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureLockUnlock {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureLockUnlock();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureLockUnlock

// @f4 0x142a5d5e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock {
struct GlobalState;
extern GlobalState BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalState* state);

typedef void (*CleanupCallback)();
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock();
int atexit_atonexit(CleanupCallback callback);

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock

// @f4 0x142a5d600  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureLockUnlock {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureLockUnlock();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureLockUnlock

// @f4 0x142a5d620  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureLockUnlock {
// dynamic initializer for BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName  // src: PDB 1.10.155

extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];                 // TypeName storage

void BSFixedString_ctor(void* self);                        // BSFixedString::BSFixedString  // src: PDB 1.10.155
__int64 atexit_atonexit(__int64 callback);               // register an atexit callback
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureLockUnlock();                                  // atexit destructor for TypeName  // src: PDB 1.10.155

__int64 init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    return atexit_atonexit((__int64)&atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureLockUnlock

// @f4 0x142a5d640  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureLockUnlock {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureLockUnlock();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureLockUnlock

// @f4 0x142a5d660  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock

// @f4 0x142a5d680  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureLockUnlock {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureLockUnlock();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureLockUnlock()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureLockUnlock);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureLockUnlock

// @f4 0x142a5d6a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureLockUnlock {
extern float DEG_1_BGSProcedureLockUnlock;
extern float real_41700000;
extern float DEG_15_BGSProcedureLockUnlock;

void init_DEG_15_BGSProcedureLockUnlock()
{
	DEG_15_BGSProcedureLockUnlock = real_41700000 * DEG_1_BGSProcedureLockUnlock;
}
}   // namespace ns_init_DEG_15_BGSProcedureLockUnlock

// @f4 0x142a5d6c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureLockUnlock {
extern float DEG_TO_RAD_BGSProcedureLockUnlock;
extern float DEG_1_BGSProcedureLockUnlock;

void init_DEG_1_BGSProcedureLockUnlock()
{
    DEG_1_BGSProcedureLockUnlock = DEG_TO_RAD_BGSProcedureLockUnlock;
}
}   // namespace ns_init_DEG_1_BGSProcedureLockUnlock

// @f4 0x142a5d6e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureLockUnlock[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureLockUnlock()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureLockUnlock, 0);
}

// @f4 0x142a5d6f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureLockUnlock {
extern float fHk2BSScaleSC_BGSProcedureLockUnlock;
extern float fBS2HkScaleSC_BGSProcedureLockUnlock;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureLockUnlock()
{
    fBS2HkScaleSC_BGSProcedureLockUnlock = 1.0f / fHk2BSScaleSC_BGSProcedureLockUnlock;
    return 1.0f / fHk2BSScaleSC_BGSProcedureLockUnlock;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureLockUnlock

// @f4 0x142a5d710  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureLockUnlock {
extern float DEG_15_BGSProcedureLockUnlock;
extern float fMaxAngleToConsiderForwardC_BGSProcedureLockUnlock;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureLockUnlock()
{
    fMaxAngleToConsiderForwardC_BGSProcedureLockUnlock = DEG_15_BGSProcedureLockUnlock;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureLockUnlock

// @f4 0x142a5d730  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureLockUnlock {
extern float DEG_15_BGSProcedureLockUnlock;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureLockUnlock;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureLockUnlock()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureLockUnlock = DEG_15_BGSProcedureLockUnlock;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureLockUnlock

// @f4 0x142a5d750  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSProcedureLockUnlock;
extern float fSmallAngleS_BGSProcedureLockUnlock;

void init_Movement_Constants_fSmallAngleS_BGSProcedureLockUnlock()
{
    fSmallAngleS_BGSProcedureLockUnlock = DEG_1_BGSProcedureLockUnlock;
}

// @f4 0x142a5d770  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureLockUnlock {
extern float DEG_1_BGSProcedureLockUnlock;
extern float fSmallAngleSpeedS_BGSProcedureLockUnlock;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureLockUnlock()
{
    fSmallAngleSpeedS_BGSProcedureLockUnlock = DEG_1_BGSProcedureLockUnlock;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureLockUnlock

// @f4 0x142a5d790  shared/ai/BGSProcedureLockUnlock.cpp:61
namespace ns_init_kProcedureLockParamTypes {
extern const char* kProcedureLockParamTypes_1_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation[];
extern unsigned char kProcedureLockParamTypes_0_bRequired;
extern unsigned char kProcedureLockParamTypes_1_bRequired;
extern void* kProcedureLockParamTypes_0_pTypeCheck;
extern void* kProcedureLockParamTypes_1_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

void* init_kProcedureLockParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureLockParamTypes_0_bRequired = 1;
    kProcedureLockParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureLockParamTypes_1_pParamName = "WarnBeforeLocking";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureLockParamTypes_1_bRequired = 0;
    kProcedureLockParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
}
}   // namespace ns_init_kProcedureLockParamTypes

// @f4 0x142a5d830  shared/ai/BGSProcedureLockUnlock.cpp:206
namespace ns_init_kProcedureUnlockParamTypes {
// Checks that a package data value is a location usable as an AI world location handle.
struct PackageDataTypeCheck
{
    const void* const* vtable;  // 00
};

int atexit_atonexit(void (*func)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

extern const void* BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation[];
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern PackageDataTypeCheck* kProcedureUnlockParamTypes_0_pTypeCheck;
extern bool kProcedureUnlockParamTypes_0_bRequired;

// Builds the function-local type check on first use and stores it, enabled, in the package data type entry.
void init_kProcedureUnlockParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation.vtable = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureUnlockParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureUnlockParamTypes_0_bRequired = true;
}
}   // namespace ns_init_kProcedureUnlockParamTypes

// @f4 0x142a5d880  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureLockUnlock {
extern float fBS2HkScaleSC_BGSProcedureLockUnlock;
extern float vBS2HkScaleSC_BGSProcedureLockUnlock;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureLockUnlock;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureLockUnlock;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureLockUnlock()
{
	vBS2HkScaleSC_BGSProcedureLockUnlock = fBS2HkScaleSC_BGSProcedureLockUnlock;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureLockUnlock = fBS2HkScaleSC_BGSProcedureLockUnlock;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureLockUnlock = fBS2HkScaleSC_BGSProcedureLockUnlock;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureLockUnlock

// @f4 0x142a5d8b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureLockUnlock {
extern float fHk2BSScaleSC_BGSProcedureLockUnlock;
extern float vHk2BSScaleSC_BGSProcedureLockUnlock;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureLockUnlock;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureLockUnlock;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureLockUnlock()
{
	vHk2BSScaleSC_BGSProcedureLockUnlock = fHk2BSScaleSC_BGSProcedureLockUnlock;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureLockUnlock = fHk2BSScaleSC_BGSProcedureLockUnlock;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureLockUnlock = fHk2BSScaleSC_BGSProcedureLockUnlock;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureLockUnlock

// @f4 0x142bbae40
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureLockUnlock {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureLockUnlock()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureLockUnlock

// @f4 0x142bbaea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureLockUnlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureLockUnlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureLockUnlock

// @f4 0x142bbaeb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureLockUnlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureLockUnlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureLockUnlock

// @f4 0x142bbaec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureLockUnlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureLockUnlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureLockUnlock

// @f4 0x142bbaed0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureLockUnlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureLockUnlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureLockUnlock

// @f4 0x142bbaee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureLockUnlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureLockUnlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureLockUnlock

// @f4 0x142bbaef0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureLockUnlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureLockUnlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureLockUnlock

// @f4 0x142bbaf00
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureLockUnlock

// @f4 0x142bbaf10
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureLockParamTypes_BGSProcedureLockUnlock

// @f4 0x142bbaf20
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUnlockParamTypes_BGSProcedureLockUnlock

// @f4 0x142bbaf30
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureLockUnlock

// @f4 0x142bbaf40
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureLockUnlock

// @f4 0x142bbaf50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureLockUnlockExecState_BGSProcedureLockUnlock

// @f4 0x142bbaf60
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureLockUnlock

// @f4 0x142bbaf70
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock

// @f4 0x142bbaf80
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureLockUnlock

// @f4 0x142bbaf90
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock

// @f4 0x142bbafa0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureLockUnlock

// @f4 0x142bbafb0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureLockUnlock

// @f4 0x142bbafc0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureLockUnlock

// @f4 0x142bbafd0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureLockUnlock

// @f4 0x142bbafe0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureLockUnlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureLockUnlock() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureLockUnlock

// @f4 0x142bbaff0
namespace ns_atexit_BGSProcedureLock_InitSDM_autoRegBGSProcedureLock {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureLock;

void atexit_BGSProcedureLock_InitSDM_autoRegBGSProcedureLock()
{
    autoRegBGSProcedureLock = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureLock_InitSDM_autoRegBGSProcedureLock

// @f4 0x142bbb000
namespace ns_atexit_BGSProcedureUnlock_InitSDM_autoRegBGSProcedureUnlock {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureUnlock;

void atexit_BGSProcedureUnlock_InitSDM_autoRegBGSProcedureUnlock()
{
    autoRegBGSProcedureUnlock = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureUnlock_InitSDM_autoRegBGSProcedureUnlock
