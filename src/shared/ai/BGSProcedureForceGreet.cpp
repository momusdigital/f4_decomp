// Functions of shared/ai/BGSProcedureForceGreet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "BSHandleRefObject.h"
#include "shared/IAIWorldLocation.h"
#include "shared/IProcedureTreeExecState.h"
#include "BSFixedString.h"
#include "AIProcess.h"
#include "types/TESPackage.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "shared/HandleTarget.h"
#include "Actor.h"
#include "enums/BSContainer.h"

// @f4 0x1406e0c10  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureForceGreet_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406e0c30  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureForceGreet_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureForceGreet_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406e0c70  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureForceGreet_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406e0c80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureForceGreet_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureForceGreet_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_3917b636_operator_call

// @f4 0x1406e0cd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureForceGreet_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureForceGreet_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_4b841932_operator_call

// @f4 0x1406e0d20  shared/ai/BGSProcedureForceGreet.cpp:62
namespace ns_BGSProcedureForceGreet_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureForceGreet@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureForceGreet {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureForceGreet_IsForceGreet();  // vtable slot 26
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureForceGreet::GetNumParamsExpected()
{
    return 3;
}
}   // namespace ns_BGSProcedureForceGreet_GetNumParamsExpected

// @f4 0x1406e0d30  shared/ai/BGSProcedureForceGreet.cpp:81
namespace ns_BGSProcedureForceGreet_CreateExecState {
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
void BGSLoadGameBuffer_LoadStringA_BSFixedString(LocalBGSLoadGameBuffer* apBuffer, void* apString) throw();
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

extern LocalBSFixedString BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;

struct BGSProcedureForceGreet { void* pad[7]; IProcedureTreeExecState* BGSProcedureForceGreet_CreateExecState(); };
IProcedureTreeExecState* BGSProcedureForceGreet::BGSProcedureForceGreet_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedureForceGreet_CreateExecState

// @f4 0x1406e0dd0  shared/ai/BGSProcedureForceGreet.cpp:90
namespace ns_BGSProcedureForceGreet_ValidateExecState {
class BGSProcedureForceGreet;
struct Result
{
    void* unknown000;
};

struct IProcedureTreeExecState
{
    virtual void unknown000();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual Result* QType();
};

extern void* BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;

bool BGSProcedureForceGreet_ValidateExecState(const BGSProcedureForceGreet* context, IProcedureTreeExecState* arState)
{
    Result* result = arState->QType();
    return result->unknown000 == BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;
}
}   // namespace ns_BGSProcedureForceGreet_ValidateExecState

// @f4 0x1406e0e00  shared/ai/BGSProcedureForceGreet.cpp:101
namespace ns_BGSProcedureForceGreet_InitExecState {

class Actor
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t pDialogueExecState[0x300 - 0x30];
    AIProcess* currentProcess; // 0x300
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        ptr->handleRef.DecRefCount();
    }
};


struct BGSProcessParams
{
    Actor* actor;        // 0x00
    uint64_t pQuest;      // 0x08
    TESPackage* package; // 0x10
};


class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;

    TESPackage* GetPackage() const { return rParams.package; }
};

struct BGSProcedureDialogueActivateExecState : IProcedureTreeExecState
{
    const IAIWorldLocation* loc1; // 0x08
    const IAIWorldLocation* loc2; // 0x10
    uint64_t spPathRequest_pPtr;               // 0x18
    uint32_t targetHandle;        // 0x20
    uint32_t pad24;
    void* topic;                  // 0x28
    uint64_t pDialogueExecState;               // 0x30
    bool active;                  // 0x38

    void Process(BGSProcessContext& arContext);
};

struct TopicParam
{
    uint64_t unk00;
    uint64_t unk08;
    void* topic; // 0x10
};

struct MenuTopicManager
{
    uint8_t unk00[0x5a];
    bool forceGreet; // 0x5a
};

extern uint32_t hPlayer_2;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t& handle, Actor*& outActor);
TopicParam* BGSProcedureBase_ParameterArray_GetParam_2(const void* paramArray, uint32_t index, TESPackage* package);

class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(BGSProcessContext& arContext) const;

    IPackageDataAIWorldLocationHandle* AllocateLocation(
        BGSProcessContext& arContext,
        uint32_t paramIndex,
        const IAIWorldLocation*& outLocation) const;

    uint64_t paramArray[6]; // +0x08
};

class BGSProcedureForceGreet : public BGSProcedureBase
{
public:
    virtual void InitExecState(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406e0e00
void BGSProcedureForceGreet::InitExecState(BGSProcessContext& arContext) const
{
    if (arContext.rParams.actor->currentProcess)
    {
        BGSProcedureDialogueActivateExecState& state =
            static_cast<BGSProcedureDialogueActivateExecState&>(arContext.rExecState);

        Actor* sptarget = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(state.targetHandle, sptarget);
        NiPointerHolder<Actor> target = { sptarget };
        if (target.ptr)
        {
            state.Process(arContext);
            target.Release();
        }
        else
        {
            state.targetHandle = hPlayer_2;
            AllocateLocation(arContext, 1, state.loc1);
            AllocateLocation(arContext, 2, state.loc2);
            state.active = true;
            TopicParam* param = BGSProcedureBase_ParameterArray_GetParam_2(&paramArray, 0, arContext.GetPackage());
            state.topic = param->topic;
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->forceGreet = true;
        }
    }
}
}   // namespace ns_BGSProcedureForceGreet_InitExecState

// @f4 0x1406e0f00  shared/ai/BGSProcedureForceGreet.cpp:150
namespace ns_BGSProcedureForceGreet_InitActorLocation {
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* self, void* ptr);

struct VTable {
    uint64_t unk_field_1[9];
    void* (__fastcall* func48)(void* self);
};

struct BGSProcedureForceGreet {
    VTable* vtable;
};

struct Inner {
    uint64_t unk_field_2;
    void* ptr;
};

struct BGSProcessContext {
    uint64_t rParams;
    Inner* rExecState;
};

extern "C" void BGSProcedureForceGreet_InitActorLocation(BGSProcedureForceGreet* self, BGSProcessContext& arContext, void* arVisitor)
{
    Inner* inner = arContext.rExecState;
    if (inner->ptr == nullptr) {
        self->vtable->func48(self);
    }
    void* ptr = inner->ptr;
    if (ptr != nullptr) {
        BGSVisitProceduresInitActorLocation_SetInitialLocation(arVisitor, ptr);
    }
}
}   // namespace ns_BGSProcedureForceGreet_InitActorLocation

// @f4 0x1406e0f40  shared/ai/BGSProcedureForceGreet.cpp:179
namespace ns_BGSProcedureForceGreet_Process {
// addr: 0x1406e0f40
// src: reasoned name, force greet procedure process from PC_PDB_2019 0x1406e0f40

struct HandleObject
{
    void* vtbl;
    unsigned int uiHandleBits;
};

struct HandleEntry
{
    unsigned int uiBits;
    unsigned int uiPad;
    HandleObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct ObjectRefHandle
{
    unsigned int uiHandle;
    bool IsValid() const
    {
        unsigned int idx = uiHandle & 0x1fffff;
        HandleEntry& e = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx];
        unsigned int bits = e.uiBits;
        if ((bits & 0x4000000) && !((uiHandle ^ bits) & 0x3e00000))
            return (e.pObject->uiHandleBits >> 11) == idx;
        return false;
    }
};

class BGSProcessContext;

class BGSProcedureDialogueActivateExecState
{
public:
    char pad00[0x20];
    ObjectRefHandle hActorToSpeakTo;  // 0x20
};

void BGSProcedureDialogueActivateExecState_Process(BGSProcedureDialogueActivateExecState* pState, BGSProcessContext& arContext);


struct BGSProcessParams
{
    Actor* pOwner;
};

class BGSProcessContext
{
public:
    BGSProcessParams* pParams;
    BGSProcedureDialogueActivateExecState* pExecState;
};

class BGSProcedureForceGreet
{
public:
    virtual void V0();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void Prepare(BGSProcessContext& arContext);
    void BGSProcedureForceGreet_Process(BGSProcessContext& arContext);
};

void BGSProcedureForceGreet::BGSProcedureForceGreet_Process(BGSProcessContext& arContext)
{
    if (arContext.pParams->pOwner->pCurrentProcess)
    {
        BGSProcedureDialogueActivateExecState* pState = arContext.pExecState;
        if (pState->hActorToSpeakTo.IsValid())
        {
            BGSProcedureDialogueActivateExecState_Process(pState, arContext);
            return;
        }
        Prepare(arContext);
        if (pState->hActorToSpeakTo.IsValid())
            BGSProcedureDialogueActivateExecState_Process(pState, arContext);
    }
}
}   // namespace ns_BGSProcedureForceGreet_Process

// @f4 0x1406e1020  shared/ai/BGSProcedureForceGreet.cpp:69
namespace ns_BGSProcedureForceGreet_InitSDM {
class BGSProcedureForceGreet; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>   ProcedureForceGreetCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes;
extern "C" uint64_t      autoRegBGSProcedureForceGreet;
extern "C" uint32_t      S14_BGSProcedureForceGreet;
extern "C" void          atexit_BGSProcedureForceGreet_InitSDM_autoRegBGSProcedureForceGreet();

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

void RegisterProcedureForceGreetFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes.Assign( "ForceGreet" );

    if ( ( S14_BGSProcedureForceGreet & 1 ) == 0 )
    {
        S14_BGSProcedureForceGreet |= 1;
        void* self = new ( &autoRegBGSProcedureForceGreet )
            AutoRegisterFactory<ProcedureForceGreetCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureForceGreet )
            AutoRegisterCreator<BGSProcedureForceGreet, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureForceGreet_InitSDM_autoRegBGSProcedureForceGreet );
    }
}
}   // namespace ns_BGSProcedureForceGreet_InitSDM

// @f4 0x1406e1160  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureForceGreet_lambda_d1445dc6_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureForceGreet_lambda_d1445dc6_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_d1445dc6_operator_call

// @f4 0x1406e1190  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureForceGreet_lambda_011dd629_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x1406e11b0  shared/ai/BGSProcedureForceGreet.cpp:211
namespace ns_UnitTestBGSProcedureForceGreet {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureForceGreet

// @f4 0x1406e1270  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureForceGreet_lambda_ef457517_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureForceGreet_lambda_ef457517_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_ef457517_operator_call

// @f4 0x1406e12f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureForceGreet_lambda_354d1bf3_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureForceGreet_lambda_354d1bf3_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_354d1bf3_operator_call

// @f4 0x1406e13a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureForceGreet_lambda_035f0817_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureForceGreet_lambda_035f0817_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_035f0817_operator_call

// @f4 0x1406e13c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureForceGreet_lambda_035f0817_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureForceGreet_lambda_035f0817_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_035f0817_helper_func_cdecl

// @f4 0x1406e1410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureForceGreet_lambda_749864dd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureForceGreet_lambda_749864dd_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureForceGreet_lambda_749864dd_operator_call

// @f4 0x1406e1460  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureForceGreet_lambda_749864dd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureForceGreet_lambda_749864dd_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureForceGreet_lambda_749864dd_helper_func_cdecl

// @f4 0x1406e14e0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureForceGreet_lambda_9e5c0428_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureForceGreet_lambda_9e5c0428_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_9e5c0428_operator_call

// @f4 0x1406e1520  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureForceGreet_lambda_245c9307_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x1406e1560  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureForceGreet_lambda_37d78912_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureForceGreet_lambda_37d78912_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_37d78912_operator_call

// @f4 0x1406e15a0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureForceGreet {
class BGSProcedureForceGreet;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureForceGreet, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureForceGreet

// @f4 0x1406e15f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureForceGreet {
class BGSProcedureForceGreet;


template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    struct FactoryMap
    {
        void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();
    void* dispatch;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance_IProcedure()->factories.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, factory);
    }

    AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureForceGreet(const BSFixedString& key);
};

typedef AutoRegisterFactory<BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>,
    BSTCreateFactoryManager<BSFixedString, IProcedure, 256> > ForceGreetFactory;

template <>
ForceGreetFactory* ForceGreetFactory::AutoRegisterFactory_ctor_BGSProcedureForceGreet(const BSFixedString& aIdentifier)
{
    this->AutoRegisterFactory::AutoRegisterFactory(aIdentifier);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureForceGreet

// @f4 0x1406e1640
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureForceGreetParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureForceGreetParamTypes_ctor

// @f4 0x1406e16a0  shared/ai/BGSProcedureForceGreet.h:49
namespace ns_BGSProcedureForceGreet_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureForceGreet)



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
class BGSProcedureForceGreet : public BGSProcedureBase
{
public:
    BGSProcedureForceGreet();
};

BGSProcedureForceGreet::BGSProcedureForceGreet()
{
}
}   // namespace ns_BGSProcedureForceGreet_ctor

// @f4 0x1406e1740
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureForceGreet {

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
//   AutoRegisterCreator<BGSProcedureForceGreet, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureForceGreet_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureForceGreet

// @f4 0x1406e1790
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureForceGreet {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureForceGreet(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureForceGreet

// @f4 0x1406e17e0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureForceGreetParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureForceGreetParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureForceGreetParamTypes

// @f4 0x1406e1840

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
//   BSTDerivedCreator<BGSProcedureForceGreet, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureForceGreet_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1406e1890
namespace ns_BGSProcedureForceGreet_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureForceGreet, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureForceGreet
{
public:
	virtual ~BGSProcedureForceGreet() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureForceGreet_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureForceGreet::BGSProcedureForceGreet_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureForceGreet::~BGSProcedureForceGreet();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureForceGreet_scalar_deleting_dtor

// @f4 0x1406e1990  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureForceGreet_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e19b0  shared/ai/BGSProcedure.h:354
extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureForceGreetParamTypes(const void*, uint32_t index)
{
    return kProcedureForceGreetParamTypes_2[index].type;
}

// @f4 0x1406e19d0  shared/ai/BGSProcedureForceGreet.h:59
namespace ns_BGSProcedureForceGreet_IsForceGreet {
// src: RTTI .?AVBGSProcedureForceGreet@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureForceGreet {
public:
    virtual uint32_t BGSProcedureForceGreet_GetNumParamsExpected();  // vtable slot 17
    virtual bool IsForceGreet();  // vtable slot 26
};

// Always answers true for this class.
bool BGSProcedureForceGreet::IsForceGreet()
{
    return true;
}
}   // namespace ns_BGSProcedureForceGreet_IsForceGreet

// @f4 0x1406e19e0  shared/ai/BGSPackageDataTopic.h:65
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BGSPackageDataTopic_QData(UnkObject* self) {
    return &self->unk10;
}

// @f4 0x1406e19f0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureForceGreetParamTypes {
extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureForceGreetParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureForceGreetParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureForceGreetParamTypes

// @f4 0x1406e1a10  shared/ai/BGSProcedure.h:336
extern "C" {
    extern void* kProcedureForceGreetParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureForceGreetParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureForceGreetParamTypes_0_pTypeCheck[index];
}

// @f4 0x1406e1a30  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureForceGreetParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureForceGreetParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureForceGreetParamTypes_0_pTypeCheck.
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

extern Entry kProcedureForceGreetParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureForceGreetParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureForceGreetParamTypes(uint32_t iparamIndex)
{
    kProcedureForceGreetParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureForceGreetParamTypes

// @f4 0x1406e1a50  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureForceGreetParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureForceGreetParamTypes_QType

// @f4 0x1406e1a60  shared/ai/BGSProcedure.h:314
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureForceGreetParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes;
}

// @f4 0x1406e1a70  game/dialogue/MenuTopic.h:145
// An object with a byte field at 0x5a; the words below it are not read here.
struct FlagSetter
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
    uint16_t unk58;
    uint8_t value;   // 0x5a
};

// Stores a byte into the object's field at 0x5a.
void MenuTopicManager_SetForceCameraRotation(FlagSetter* target, uint8_t value)
{
    target->value = value;
}

// @f4 0x142a5bbc0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet {

struct HandleEntry {
    HandleTarget* target;
    uint32_t generation;
    uint32_t state;
};

enum { kHandleCount = 0x200000 };
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[kHandleCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet();
int atexit_atonexit(void (*cleanup)());

int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet()
{
    int remaining = kHandleCount - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do {
        --remaining;
        entry->target = 0;
        ++entry;
    } while (remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet

// @f4 0x142a5bbf0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureForceGreet(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5bc00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet

// @f4 0x142a5bc10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet

// @f4 0x142a5bc20  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet);
}

// @f4 0x142a5bc30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet

// @f4 0x142a5bc40  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureForceGreet {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureForceGreet();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureForceGreet

// @f4 0x142a5bc60  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureForceGreet {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureForceGreet();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureForceGreet

// @f4 0x142a5bc80  shared/ai/BGSProcedure.h:361
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSProcedureForceGreet();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSProcedureForceGreet);
}

// @f4 0x142a5bca0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet

// @f4 0x142a5bcc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet

// @f4 0x142a5bce0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet

// @f4 0x142a5bd00  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet);
}

// @f4 0x142a5bd20  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet

// @f4 0x142a5bd40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet

// @f4 0x142a5bd60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet

// @f4 0x142a5bd80  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet);
}

// @f4 0x142a5bda0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet

// @f4 0x142a5bdc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet

// @f4 0x142a5bde0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet

// @f4 0x142a5be00  bscore/bscoremath.h:47
extern float DEG_1_BGSProcedureForceGreet;
extern float real_41700000;
extern float DEG_15_BGSProcedureForceGreet;

void init_DEG_15_BGSProcedureForceGreet()
{
	DEG_15_BGSProcedureForceGreet = real_41700000 * DEG_1_BGSProcedureForceGreet;
}

// @f4 0x142a5be20  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureForceGreet {
extern float DEG_TO_RAD_BGSProcedureForceGreet;
extern float DEG_1_BGSProcedureForceGreet;

void init_DEG_1_BGSProcedureForceGreet()
{
    DEG_1_BGSProcedureForceGreet = DEG_TO_RAD_BGSProcedureForceGreet;
}
}   // namespace ns_init_DEG_1_BGSProcedureForceGreet

// @f4 0x142a5be40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureForceGreet[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureForceGreet()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureForceGreet, 0);
}

// @f4 0x142a5be50  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureForceGreet {
extern float fHk2BSScaleSC_BGSProcedureForceGreet;
extern float fBS2HkScaleSC_BGSProcedureForceGreet;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureForceGreet()
{
    fBS2HkScaleSC_BGSProcedureForceGreet = 1.0f / fHk2BSScaleSC_BGSProcedureForceGreet;
    return 1.0f / fHk2BSScaleSC_BGSProcedureForceGreet;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureForceGreet

// @f4 0x142a5be70  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSProcedureForceGreet;
extern float fMaxAngleToConsiderForwardC_BGSProcedureForceGreet;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureForceGreet()
{
    fMaxAngleToConsiderForwardC_BGSProcedureForceGreet = DEG_15_BGSProcedureForceGreet;
}

// @f4 0x142a5be90  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureForceGreet {
extern float DEG_15_BGSProcedureForceGreet;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureForceGreet;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureForceGreet()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureForceGreet = DEG_15_BGSProcedureForceGreet;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureForceGreet

// @f4 0x142a5beb0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureForceGreet {
extern float DEG_1_BGSProcedureForceGreet;
extern float fSmallAngleS_BGSProcedureForceGreet;

void init_Movement_Constants_fSmallAngleS_BGSProcedureForceGreet()
{
    fSmallAngleS_BGSProcedureForceGreet = DEG_1_BGSProcedureForceGreet;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureForceGreet

// @f4 0x142a5bed0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureForceGreet {
extern float DEG_1_BGSProcedureForceGreet;
extern float fSmallAngleSpeedS_BGSProcedureForceGreet;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureForceGreet()
{
    fSmallAngleSpeedS_BGSProcedureForceGreet = DEG_1_BGSProcedureForceGreet;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureForceGreet

// @f4 0x142a5bef0  shared/ai/BGSProcedureForceGreet.cpp:54
namespace ns_init_kProcedureForceGreetParamTypes {
class BGSPackageDataTopic;
class IPackageDataAIWorldLocationHandle;
class BGSPackageDataLocation;

// src: RTTI
template <class Handle, class Data>
struct BGSPackageDataTypeCheck {
    virtual ~BGSPackageDataTypeCheck() {}
};

struct PackageDataType {
    void* checker;
    bool enabled;
    const char* name;
};

extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic;
extern BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic> BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern PackageDataType kProcedureForceGreetParamTypes_0_pTypeCheck;
extern PackageDataType kProcedureForceGreetParamTypes_1_pTypeCheck;
extern PackageDataType kProcedureForceGreetParamTypes_2_pTypeCheck;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic();
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

int atexit_atonexit(void (*callback)());

void init_kProcedureForceGreetParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic) BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic);
    }
    kProcedureForceGreetParamTypes_0_pTypeCheck.checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;
    kProcedureForceGreetParamTypes_0_pTypeCheck.enabled = true;
    kProcedureForceGreetParamTypes_0_pTypeCheck.name = "NpcWaitLocation";

    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation) BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureForceGreetParamTypes_1_pTypeCheck.checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureForceGreetParamTypes_1_pTypeCheck.enabled = true;
    kProcedureForceGreetParamTypes_1_pTypeCheck.name = "TargetTriggerLocation";

    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation) BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureForceGreetParamTypes_2_pTypeCheck.checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureForceGreetParamTypes_2_pTypeCheck.enabled = true;
}
}   // namespace ns_init_kProcedureForceGreetParamTypes

// @f4 0x142a5bfe0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSProcedureForceGreet;
extern float vBS2HkScaleSC_BGSProcedureForceGreet;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureForceGreet;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureForceGreet;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureForceGreet()
{
	vBS2HkScaleSC_BGSProcedureForceGreet = fBS2HkScaleSC_BGSProcedureForceGreet;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureForceGreet = fBS2HkScaleSC_BGSProcedureForceGreet;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureForceGreet = fBS2HkScaleSC_BGSProcedureForceGreet;
}

// @f4 0x142a5c010  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureForceGreet {
extern float fHk2BSScaleSC_BGSProcedureForceGreet;
extern float vHk2BSScaleSC_BGSProcedureForceGreet;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureForceGreet;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureForceGreet;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureForceGreet()
{
	vHk2BSScaleSC_BGSProcedureForceGreet = fHk2BSScaleSC_BGSProcedureForceGreet;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureForceGreet = fHk2BSScaleSC_BGSProcedureForceGreet;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureForceGreet = fHk2BSScaleSC_BGSProcedureForceGreet;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureForceGreet

// @f4 0x142bba640
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet

// @f4 0x142bba6a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet

// @f4 0x142bba6b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet()
{
}

// @f4 0x142bba6c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet

// @f4 0x142bba6d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet

// @f4 0x142bba6e0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDialogueActivateParamTypes_BGSProcedureForceGreet

// @f4 0x142bba6f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }

// @f4 0x142bba700
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes_BGSProcedureForceGreet

// @f4 0x142bba710
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet

// @f4 0x142bba720
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet

// @f4 0x142bba730
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }

// @f4 0x142bba740
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet

// @f4 0x142bba750
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet

// @f4 0x142bba760
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet

// @f4 0x142bba770
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }

// @f4 0x142bba780
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet

// @f4 0x142bba790
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet

// @f4 0x142bba7a0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet

// @f4 0x142bba7b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }

// @f4 0x142bba7c0
namespace ns_atexit_BGSProcedureForceGreet_InitSDM_autoRegBGSProcedureForceGreet {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureForceGreet;

void atexit_BGSProcedureForceGreet_InitSDM_autoRegBGSProcedureForceGreet()
{
    autoRegBGSProcedureForceGreet = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureForceGreet_InitSDM_autoRegBGSProcedureForceGreet
