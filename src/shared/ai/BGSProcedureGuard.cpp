// Functions of shared/ai/BGSProcedureGuard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/EntryManager.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "BSFixedString.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/IBSTCreator.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSPathingRequest.h"
#include "shared/IProcedureTreeExecState.h"
#include "TESForm.h"
#include "Actor.h"
#include "types/CustomActorPackageData.h"
#include "types/PackageTarget.h"
#include "shared/IAIWorldLocation.h"
#include "enums/BSContainer.h"
#include "enums/PROCESS_TYPE.h"

// @f4 0x1406e1a80  bsmain/BSModelDB.h:365
namespace ns_BGSProcedureGuard_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureGuard_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_BGSProcedureGuard_lambda_3763db3e_ctor

// @f4 0x1406e1aa0  bsmain/BSModelDB.h:365
namespace ns_BGSProcedureGuard_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureGuard_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureGuard_lambda_3763db3e_operator_call(void **arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*arEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = arEntry;

    return *this->slot == 0;
}
}   // namespace ns_BGSProcedureGuard_lambda_3763db3e_operator_call

// @f4 0x1406e1ae0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureGuard_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureGuard_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}
}   // namespace ns_BGSProcedureGuard_lambda_3917b636_ctor

// @f4 0x1406e1af0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureGuard_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureGuard_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureGuard_lambda_3917b636_operator_call

// @f4 0x1406e1b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureGuard_lambda_4b841932_operator_call {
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
bool BGSProcedureGuard_lambda_4b841932_operator_call(void* unused, Record** aHandle)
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
}   // namespace ns_BGSProcedureGuard_lambda_4b841932_operator_call

// @f4 0x1406e1b90  shared/ai/BGSProcedureGuard.cpp:101
namespace ns_BGSProcedureGuard_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureGuard@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuard {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureGuard_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureGuard::GetNumParamsExpected()
{
    return 5;
}
}   // namespace ns_BGSProcedureGuard_GetNumParamsExpected

// @f4 0x1406e1ba0  shared/ai/BGSProcedureGuard.cpp:120
namespace ns_BGSProcedureGuard_CreateExecState {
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

extern LocalBSFixedString BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName;

struct BGSProcedureGuard { void* pad[7]; IProcedureTreeExecState* BGSProcedureGuard_CreateExecState(); };
IProcedureTreeExecState* BGSProcedureGuard::BGSProcedureGuard_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedureGuard_CreateExecState

// @f4 0x1406e1c40  shared/ai/BGSProcedureGuard.cpp:129
extern "C" {
void* BGSProcedureBase_AllocateLocation(const void*, void*, uint32_t, void**);
void* BGSProcedureBase_ParameterArray_GetParam_2(const void*, uint32_t, void*);
void BGSProcessContext_SetNodeFailed(void*);
}

struct WorldLoc {
    void** vtbl;
    WorldLoc* Clone() {
        typedef WorldLoc* (*Fn)(WorldLoc*);
        return ((Fn)vtbl[1])(this);
    }
    float GetRadius() {
        typedef float (*Fn)(WorldLoc*);
        return ((Fn)vtbl[0x50 / 8])(this);
    }
    bool IsValid() {
        typedef bool (*Fn)(WorldLoc*);
        return ((Fn)vtbl[0x98 / 8])(this);
    }
    void SetRadius(float r) {
        typedef void (*Fn)(WorldLoc*, float);
        ((Fn)vtbl[0xb0 / 8])(this, r);
    }
};

struct FloatParam {
    uint8_t pad0[0x10];
    float value;
};

struct ProcData {
    uint64_t pad0;
    WorldLoc* loc8;
    WorldLoc* loc10;
    WorldLoc* loc18;
    WorldLoc* loc20;
};

struct CtxInner {
    uint8_t pad0[0x10];
    void* pkgData;
};

struct ProcessCtx {
    CtxInner* inner;
    ProcData* data;
    void* GetPkg() const { return inner->pkgData; }
};

struct ProcBase {
    uint64_t pad0;
    uint64_t arr8;
};

extern "C" void BGSProcedureGuard_InitExecState(const ProcBase* self, ProcessCtx* ctx) {
    ProcData* data = ctx->data;
    if (data->loc10 && data->loc10->IsValid()) {
        return;
    }

    BGSProcedureBase_AllocateLocation(self, ctx, 0, (void**)&data->loc10);
    if (data->loc10) {
        WorldLoc* loc1 = data->loc10->Clone();
        WorldLoc* loc2 = data->loc10->Clone();
        float r1 = data->loc10->GetRadius();

        FloatParam* fp2 = (FloatParam*)BGSProcedureBase_ParameterArray_GetParam_2(&self->arr8, 2, ctx->GetPkg());
        if (fp2) {
            r1 = fp2->value;
        }
        FloatParam* fp3 = (FloatParam*)BGSProcedureBase_ParameterArray_GetParam_2(&self->arr8, 3, ctx->GetPkg());
        float r2 = fp3 ? fp3->value : 0.0f;

        loc1->SetRadius(r1);
        loc2->SetRadius(r2);
        data->loc8 = loc1;
        data->loc18 = loc2;

        BGSProcedureBase_AllocateLocation(self, ctx, 4, (void**)&data->loc20);
        if (!data->loc20) {
            data->loc20 = data->loc10;
        }
    } else {
        BGSProcessContext_SetNodeFailed(ctx);
    }
}

// @f4 0x1406e1da0  shared/ai/BGSProcedureGuard.cpp:212
namespace ns_BGSProcedureGuard_Process {
extern "C" int Main_iSceneIsComplex;
extern "C" void BGSProcedureGuard_ProcessHigh(void* self, void* arg);

struct VTable {
    uint64_t unk_field_1[9];
    void (*func48)(void*, void*);
    uint64_t unk_field_2[9];
    bool (*func98)(void*);
};

struct BGSProcedureGuard {
    VTable* vtable;
};

struct Inner {
    uint64_t unk_field_3[2];
    BGSProcedureGuard* obj10;
};

struct Arg {
    uint64_t unk_field_4;
    Inner* inner08;
};

struct BGSProcessParams {
    uint64_t unk_field_5[5];
    uint32_t fSeconds;
    uint32_t eProcessLevel;
};

struct BGSProcessContext {
    BGSProcessParams* rParams;
};

extern "C" void BGSProcedureGuard_Process(BGSProcedureGuard* self, BGSProcessContext* arContext)
{
    if (Main_iSceneIsComplex != 0) {
        return;
    }

    Arg* a = reinterpret_cast<Arg*>(arContext);
    Inner* inner = a->inner08;
    BGSProcedureGuard* obj = inner->obj10;

    bool flag = false;
    if (obj != nullptr) {
        flag = obj->vtable->func98(obj);
    }

    if (!flag) {
        self->vtable->func48(self, arContext);
        obj = inner->obj10;
        if (obj == nullptr) {
            return;
        }
        if (!obj->vtable->func98(obj)) {
            return;
        }
    }

    if (arContext->rParams->eProcessLevel > PROCESS_TYPE_MIDDLE_HIGH) {
        return;
    }

    BGSProcedureGuard_ProcessHigh(self, arContext);
}
}   // namespace ns_BGSProcedureGuard_Process

// @f4 0x1406e1e30  shared/ai/BGSProcedureGuard.cpp:182
namespace ns_BGSProcedureGuard_CheckGuardWarnTargets {
class IAIWorldLocation
{
public:
    virtual void unknown000();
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
    virtual bool IsValid();
};

struct Node
{
    uint8_t unknown000[0x10];
    IAIWorldLocation* unknown010;
};

struct BGSProcessContext
{
    uint8_t unknown000[8];
    Node* rExecState;
};

class BGSProcedureGuard
{
public:
    virtual void unknown000();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(BGSProcessContext* source);
};

bool BGSProcedureGuardExecState_CheckGuardWarnTargets(Node* node, BGSProcessContext* source, void* data);

bool BGSProcedureGuard_CheckGuardWarnTargets(BGSProcedureGuard* object, BGSProcessContext* arContext, void* arFormList)
{
    Node* node = arContext->rExecState;
    IAIWorldLocation* checkable = node->unknown010;
    if (!checkable || !checkable->IsValid())
        object->InitExecState(arContext);
    return BGSProcedureGuardExecState_CheckGuardWarnTargets(node, arContext, arFormList);
}
}   // namespace ns_BGSProcedureGuard_CheckGuardWarnTargets

// @f4 0x1406e1ea0  shared/ai/BGSProcedureGuard.cpp:108
namespace ns_BGSProcedureGuard_InitSDM {
class BGSProcedureGuard; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureGuard, IProcedure>        ProcedureGuardCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes;
extern "C" uint64_t      autoRegBGSProcedureGuard;
extern "C" uint32_t      S31_BGSProcedureGuard;
extern "C" void          atexit_BGSProcedureGuard_InitSDM_autoRegBGSProcedureGuard();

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

void RegisterProcedureGuardFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes.Assign( "Guard" );

    if ( ( S31_BGSProcedureGuard & 1 ) == 0 )
    {
        S31_BGSProcedureGuard |= 1;
        void* self = new ( &autoRegBGSProcedureGuard )
            AutoRegisterFactory<ProcedureGuardCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureGuard ) AutoRegisterCreator<BGSProcedureGuard, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureGuard_InitSDM_autoRegBGSProcedureGuard );
    }
}
}   // namespace ns_BGSProcedureGuard_InitSDM

// @f4 0x1406e1fd0  shared/ai/BGSProcedureGuard.cpp:255
namespace ns_BGSProcedureGuard_ProcessHigh {
void* BGSProcedureBase_ParameterArray_GetParam_2(void** object, int index, void* value);
void BGSProcedureGuardExecState_ProcessHigh(void* object, void* source);

struct Node
{
    uint8_t unknown000[0x10];
    void* unknown010;
    uint8_t unknown018[0x10];
    void* unknown028;
};

void BGSProcedureGuard_ProcessHigh(void** object, Node** arContext)
{
    Node* first = *arContext;
    Node* second = arContext[1];
    void* value = first->unknown010;
    void* result = BGSProcedureBase_ParameterArray_GetParam_2(object + 1, 1, value);
    if (result != nullptr)
        result = ((Node*)result)->unknown010;
    second->unknown028 = result;
    BGSProcedureGuardExecState_ProcessHigh(second, arContext);
}
}   // namespace ns_BGSProcedureGuard_ProcessHigh

// @f4 0x1406e2030  shared/ai/BGSProcedureGuard.cpp:283
namespace ns_BGSProcedureGuardArea_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureGuardArea@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuardArea {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureGuardArea_GetMentalOnly();  // vtable slot 32
};

// Returns the constant 5 for this class.
uint32_t BGSProcedureGuardArea::GetNumParamsExpected()
{
    return 5;
}
}   // namespace ns_BGSProcedureGuardArea_GetNumParamsExpected

// @f4 0x1406e2040  shared/ai/BGSProcedureGuard.cpp:337
namespace ns_BGSProcedureGuardArea_CreateExecState {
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

extern LocalBSFixedString BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName;

struct BGSProcedureGuardArea { void* pad[7]; IProcedureTreeExecState* BGSProcedureGuardArea_CreateExecState(); };
IProcedureTreeExecState* BGSProcedureGuardArea::BGSProcedureGuardArea_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedureGuardArea_CreateExecState

// @f4 0x1406e20e0  shared/ai/BGSProcedureGuard.cpp:302
namespace ns_BGSProcedureGuardArea_InitExecState {
class BGSProcedureGuardArea;
extern "C" void BGSProcedureBase_AllocateLocation(void* self, void* a, uint32_t index, void* out);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

struct BGSProcessContext {
    uint8_t unk00[8];
    Cls* rExecState;
};

extern "C" void BGSProcedureGuardArea_InitExecState(void* self, BGSProcessContext* arContext)
{
    Cls* s = arContext->rExecState;
    void* p = s->unk10;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        bool r = reinterpret_cast<bool(*)(void*)>(vtbl[0x13])(p);
        if (r) {
            return;
        }
    }
    BGSProcedureBase_AllocateLocation(self, arContext, 0, &s->unk10);
    BGSProcedureBase_AllocateLocation(self, arContext, 2, &s->unk08);
    BGSProcedureBase_AllocateLocation(self, arContext, 3, &s->unk18);
    BGSProcedureBase_AllocateLocation(self, arContext, 4, &s->unk20);
    if (s->unk20 == nullptr) {
        s->unk20 = s->unk10;
    }
}
}   // namespace ns_BGSProcedureGuardArea_InitExecState

// @f4 0x1406e2190  shared/ai/BGSProcedureGuard.cpp:377
namespace ns_BGSProcedureGuardArea_Process {
extern "C" int Main_iSceneIsComplex;
extern "C" void BGSProcedureGuardArea_ProcessHigh(void* self, void* arg);

struct VTable {
    uint64_t unk_field_1[9];
    void (*func48)(void*, void*);
    uint64_t unk_field_2[9];
    bool (*func98)(void*);
};

struct BGSProcedureGuardArea {
    VTable* vtable;
};

struct Inner {
    uint64_t unk_field_3[2];
    BGSProcedureGuardArea* obj10;
};

struct Arg {
    uint64_t unk_field_4;
    Inner* inner08;
};

struct BGSProcessParams {
    uint64_t unk_field_5[5];
    uint32_t fSeconds;
    uint32_t eProcessLevel;
};

struct BGSProcessContext {
    BGSProcessParams* rParams;
};

extern "C" void BGSProcedureGuardArea_Process(BGSProcedureGuardArea* self, BGSProcessContext* arContext)
{
    if (Main_iSceneIsComplex != 0) {
        return;
    }

    Arg* a = reinterpret_cast<Arg*>(arContext);
    Inner* inner = a->inner08;
    BGSProcedureGuardArea* obj = inner->obj10;

    bool flag = false;
    if (obj != nullptr) {
        flag = obj->vtable->func98(obj);
    }

    if (!flag) {
        self->vtable->func48(self, arContext);
        obj = inner->obj10;
        if (obj == nullptr) {
            return;
        }
        if (!obj->vtable->func98(obj)) {
            return;
        }
    }

    if (arContext->rParams->eProcessLevel > PROCESS_TYPE_MIDDLE_HIGH) {
        return;
    }

    BGSProcedureGuardArea_ProcessHigh(self, arContext);
}
}   // namespace ns_BGSProcedureGuardArea_Process

// @f4 0x1406e2220  shared/ai/BGSProcedureGuard.cpp:348
namespace ns_BGSProcedureGuardArea_CheckGuardWarnTargets {
class IAIWorldLocation
{
public:
    virtual void unknown000();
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
    virtual bool IsValid();
};

struct Node
{
    uint8_t unknown000[0x10];
    IAIWorldLocation* unknown010;
};

struct BGSProcessContext
{
    uint8_t unknown000[8];
    Node* rExecState;
};

class BGSProcedureGuardArea
{
public:
    virtual void unknown000();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(BGSProcessContext* source);
};

bool BGSProcedureGuardExecState_CheckGuardWarnTargets(Node* node, BGSProcessContext* source, void* data);

bool BGSProcedureGuardArea_CheckGuardWarnTargets(BGSProcedureGuardArea* object, BGSProcessContext* arContext, void* arFormList)
{
    Node* node = arContext->rExecState;
    IAIWorldLocation* checkable = node->unknown010;
    if (!checkable || !checkable->IsValid())
        object->InitExecState(arContext);
    return BGSProcedureGuardExecState_CheckGuardWarnTargets(node, arContext, arFormList);
}
}   // namespace ns_BGSProcedureGuardArea_CheckGuardWarnTargets

// @f4 0x1406e2290  shared/ai/BGSProcedureGuard.cpp:290
namespace ns_BGSProcedureGuardArea_InitSDM {
class BGSProcedureGuardArea; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>    ProcedureGuardAreaCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes;
extern "C" uint64_t      autoRegBGSProcedureGuardArea;
extern "C" uint32_t      S32_BGSProcedureGuard;
extern "C" void          atexit_BGSProcedureGuardArea_InitSDM_autoRegBGSProcedureGuardArea();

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

void RegisterProcedureGuardAreaFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes.Assign( "GuardArea" );

    if ( ( S32_BGSProcedureGuard & 1 ) == 0 )
    {
        S32_BGSProcedureGuard |= 1;
        void* self = new ( &autoRegBGSProcedureGuardArea )
            AutoRegisterFactory<ProcedureGuardAreaCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureGuardArea ) AutoRegisterCreator<BGSProcedureGuardArea, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureGuardArea_InitSDM_autoRegBGSProcedureGuardArea );
    }
}
}   // namespace ns_BGSProcedureGuardArea_InitSDM

// @f4 0x1406e23c0  shared/ai/BGSProcedureGuard.cpp:420
namespace ns_BGSProcedureGuardArea_ProcessHigh {
void* BGSProcedureBase_ParameterArray_GetParam_2(void** object, int index, void* value);
void BGSProcedureGuardExecState_ProcessHigh(void* object, void* source);

struct Node
{
    uint8_t unknown000[0x10];
    void* unknown010;
    uint8_t unknown018[0x10];
    void* unknown028;
};

void BGSProcedureGuardArea_ProcessHigh(void** object, Node** arContext)
{
    Node* first = *arContext;
    Node* second = arContext[1];
    void* value = first->unknown010;
    void* result = BGSProcedureBase_ParameterArray_GetParam_2(object + 1, 1, value);
    if (result != nullptr)
        result = ((Node*)result)->unknown010;
    second->unknown028 = result;
    BGSProcedureGuardExecState_ProcessHigh(second, arContext);
}
}   // namespace ns_BGSProcedureGuardArea_ProcessHigh

// @f4 0x1406e2420  shared/ai/BGSProcedureGuard.cpp:657
namespace ns_BGSProcedureGuardExecState_ctor {
struct BGSProcedureGuardExecState
{
	void** pVtable;
	unsigned __int64 pWarnOnlyArea;
	unsigned __int64 pWarnAndAttackArea;
	unsigned __int64 pAttackImmediatelyArea;
	unsigned __int64 pWarnFromLoc;
	unsigned __int64 pSuspiciousOf;
};
extern void* BGSProcedureGuardExecState_vftable[];

BGSProcedureGuardExecState* BGSProcedureGuardExecState_ctor(BGSProcedureGuardExecState* apThis)
{
	apThis->pVtable = BGSProcedureGuardExecState_vftable;
	apThis->pWarnOnlyArea = 0;
	apThis->pWarnAndAttackArea = 0;
	apThis->pAttackImmediatelyArea = 0;
	apThis->pWarnFromLoc = 0;
	apThis->pSuspiciousOf = 0;
	return apThis;
}
}   // namespace ns_BGSProcedureGuardExecState_ctor

// @f4 0x1406e2760  shared/ai/BGSProcedureGuard.cpp:662
namespace ns_BGSProcedureGuardExecState_dtor {
extern void* BGSProcedureGuardExecState_vftable[];
extern void* IProcedureTreeExecState_vftable[];
void BGSProcedureGuardExecState_RecycleChildren(void* apThis);

void BGSProcedureGuardExecState_dtor(void** apThis)
{
	*apThis = BGSProcedureGuardExecState_vftable;
	BGSProcedureGuardExecState_RecycleChildren(apThis);
	*apThis = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureGuardExecState_dtor

// @f4 0x1406e2790  shared/ai/BGSProcedureGuard.cpp:672
namespace ns_BGSProcedureGuardExecState_RecycleChildren {
class IAIWorldLocation
{
public:
	virtual void Unk00();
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
	virtual const uint64_t& GetKey();  // B8
};

class Handler
{
public:
	virtual void Unk00();
	virtual void Create();
	virtual void OnRemoved(IAIWorldLocation* a_object);  // 10
};

struct Owner;

Owner* BSTSingletonImplicit_QInstance_IAIWorldLocation();
void* ScatterTableFindValue(Owner* a_owner, const uint64_t& a_key);

inline void NotifyRemoved(IAIWorldLocation* a_object)
{
	if (a_object) {
		Handler* handler = static_cast<Handler*>(ScatterTableFindValue(BSTSingletonImplicit_QInstance_IAIWorldLocation(), a_object->GetKey()));
		if (handler)
			handler->OnRemoved(a_object);
	}
}

class BGSProcedureGuardExecState
{
public:
	void BGSProcedureGuardExecState_RecycleChildren();

	uint8_t  unk00[0x10];
	IAIWorldLocation* pWarnAndAttackArea;   // 10
	uint64_t pAttackImmediatelyArea;   // 18
	IAIWorldLocation* pWarnFromLoc;  // 20
};

void BGSProcedureGuardExecState::BGSProcedureGuardExecState_RecycleChildren()
{
	bool different = pWarnAndAttackArea != pWarnFromLoc;
	NotifyRemoved(pWarnAndAttackArea);
	if (different)
		NotifyRemoved(pWarnFromLoc);
	pWarnAndAttackArea = 0;
	pWarnFromLoc = 0;
}
}   // namespace ns_BGSProcedureGuardExecState_RecycleChildren

// @f4 0x1406e2850  shared/ai/BGSProcedureGuard.cpp:634
namespace ns_BGSProcedureGuardExecState_CleanUp {
struct BGSProcedureGuardExecState_CleanUp_Process;
void AIProcess_SetHostileGuard(BGSProcedureGuardExecState_CleanUp_Process* process, void* argument);

struct BGSProcedureGuardExecState_CleanUp_Actor
{
    uint8_t                 unk000[0x300];
    BGSProcedureGuardExecState_CleanUp_Process* process; // 0x300
};

// Reasoned: a visitor: runs AIProcess_SetHostileGuard on the actor's process (the visitor itself is not used).
struct BGSProcedureGuardExecState
{
    void BGSProcedureGuardExecState_CleanUp(BGSProcedureGuardExecState_CleanUp_Actor* const* actor);
};

void BGSProcedureGuardExecState::BGSProcedureGuardExecState_CleanUp(BGSProcedureGuardExecState_CleanUp_Actor* const* arContext)
{
    if (BGSProcedureGuardExecState_CleanUp_Process* p = (*arContext)->process)
        AIProcess_SetHostileGuard(p, NULL);
}
}   // namespace ns_BGSProcedureGuardExecState_CleanUp

// @f4 0x1406e2870  shared/ai/BGSProcedureGuard.cpp:561
namespace ns_BGSProcedureGuardExecState_SaveGame {
struct BGSSaveGameBuffer;
class IAIWorldLocation;

void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* aBuffer, const char* aString, unsigned int aUnusedMetaData);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* aBuffer, unsigned int aMinSize);
const char* BSFixedString_QString(const BSFixedString* aString);


struct BGSSaveGameBuffer
{
    void** __vftable;              // 00
    BGSSaveLoadBuffer Buffer;      // 08
    unsigned int iBufferSize;      // 10
    unsigned int iBufferPosition;  // 14

    template <class T>
    void SaveSimpleData(T aData, unsigned int& rPosition)
    {
        rPosition = iBufferPosition + 1;
        if (rPosition > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, rPosition);
        *(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = rPosition;
    }

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aUnusedMetaData, unsigned int& rPosition)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData, rPosition);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aUnusedMetaData);
    }

    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

struct IAIWorldLocation_vtbl
{
    void* reservedSlots[23];
    const BSFixedString* (*QType)(const IAIWorldLocation* apThis);
    void (*SaveGame)(const IAIWorldLocation* apThis, BGSSaveFormBuffer* apBuffer);
};

class IAIWorldLocation
{
public:
    IAIWorldLocation_vtbl* __vftable;   // 00
};

namespace IAIWorldLocationSaveLoadUtils
{
    void SaveGame(BGSSaveFormBuffer* apBuffer, const IAIWorldLocation* apLocation);
}

class BGSProcedureGuardExecState
{
public:
    // src: PC_PDB_2019 0x1406e2870 - SaveGame, virtual function slot 6 (RTTI).
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apPackageData);

    const IAIWorldLocation* pWarnOnlyArea;           // 08
    const IAIWorldLocation* pWarnAndAttackArea;      // 10
    const IAIWorldLocation* pAttackImmediatelyArea;  // 18
    const IAIWorldLocation* pWarnFromLoc;            // 20
    PackageTarget* pSuspiciousOf;                    // 28
};

void BGSProcedureGuardExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasGuardedArea = pWarnAndAttackArea != nullptr;
    bool bhasWarnFromLocation = pWarnFromLoc != nullptr && pWarnFromLoc != pWarnAndAttackArea;

    unsigned int uiPosition;
    apSaveGameBuffer->SaveData(&bhasGuardedArea, 1, 0, uiPosition);
    apSaveGameBuffer->SaveData(&bhasWarnFromLocation, 1, 0, uiPosition);

    if (bhasGuardedArea)
    {
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(pWarnAndAttackArea->__vftable->QType(pWarnAndAttackArea)), 0);
        pWarnAndAttackArea->__vftable->SaveGame(pWarnAndAttackArea, apSaveGameBuffer);
    }
    if (bhasWarnFromLocation)
    {
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(pWarnFromLoc->__vftable->QType(pWarnFromLoc)), 0);
        pWarnFromLoc->__vftable->SaveGame(pWarnFromLoc, apSaveGameBuffer);
    }

    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pWarnOnlyArea);
    IAIWorldLocationSaveLoadUtils::SaveGame(apSaveGameBuffer, pAttackImmediatelyArea);
}
}   // namespace ns_BGSProcedureGuardExecState_SaveGame

// @f4 0x1406e2990  shared/ai/BGSProcedureGuard.cpp:584
namespace ns_BGSProcedureGuardExecState_LoadGame {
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


// src: symbol map (IAIWorldLocationSaveLoadUtils::LoadGame)
namespace IAIWorldLocationSaveLoadUtils
{
    void LoadGame(BGSLoadFormBuffer* buffer, const IAIWorldLocation*& location);
}


// src: PC_PDB_2019 (BGSProcedureGuardExecState)
class BGSProcedureGuardExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pWarnOnlyArea;                  // 08
    const IAIWorldLocation* pWarnAndAttackArea;             // 10
    const IAIWorldLocation* pAttackImmediatelyArea;         // 18
    const IAIWorldLocation* pWarnFromLoc;                   // 20
    PackageTarget* pSuspiciousOf;                           // 28
};

// src: PC_PDB_2019 0x1406e2990
void BGSProcedureGuardExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasWarnFromLocation = false;
    bool bhasGuardedArea;
    apLoadGameBuffer->LoadDataEndian(&bhasGuardedArea, sizeof(bhasGuardedArea), sizeof(bhasGuardedArea));
    apLoadGameBuffer->LoadDataEndian(&bhasWarnFromLocation, sizeof(bhasWarnFromLocation), sizeof(bhasWarnFromLocation));
    if (bhasGuardedArea) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pWarnAndAttackArea = location;
        string.BSFixedString_dtor();
    }
    if (bhasWarnFromLocation) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pWarnFromLoc = location;
        string.BSFixedString_dtor();
    } else {
        pWarnFromLoc = pWarnAndAttackArea;
    }
    IAIWorldLocationSaveLoadUtils::LoadGame(apLoadGameBuffer, pWarnOnlyArea);
    IAIWorldLocationSaveLoadUtils::LoadGame(apLoadGameBuffer, pAttackImmediatelyArea);
}
}   // namespace ns_BGSProcedureGuardExecState_LoadGame

// @f4 0x1406e2ba0  shared/ai/BGSProcedureGuard.cpp:617
namespace ns_BGSProcedureGuardExecState_InitLoadGame {
struct BGSProcedureGuardExecState;
class IAIWorldLocation;
class Type2_20;
class Type3_8;
class Type4_18;

struct BGSProcedureGuardExecState
{
	char pad00[0x8];
	Type3_8* pWarnOnlyArea;
	IAIWorldLocation* pWarnAndAttackArea;
	Type4_18* pAttackImmediatelyArea;
	Type2_20* pWarnFromLoc;
};

class IAIWorldLocation
{

public:
	virtual void V0();
	virtual void Clone();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void IsRefAt();
	virtual void GetOrientation();
	virtual void GetLocationCoord();
	virtual void GetParentCell();
	virtual void GetWorldSpace();
	virtual void RecycleChildren();
	virtual void GetRadius();
	virtual void IsMobile();
	virtual void GetPathingShouldOrientAtEnd();
	virtual void GetPreferSoftPathing();
	virtual void GetPathingOrientAtEndTolerance();
	virtual void GetWorldLocation();
	virtual void IsSpherical();
	virtual void IsInSameSpaceAs();
	virtual void IsValid();
	virtual void GetRefDistanceSqFrom();
	virtual void GetHeight();
	virtual void SetRadius();
	virtual void QType();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
};

class Type2_20
{

public:
	virtual void V0();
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
	virtual void InitLoadGame(unsigned __int64);
};

class Type3_8
{

public:
	virtual void V0();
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
	virtual void InitLoadGame(unsigned __int64);
};

class Type4_18
{

public:
	virtual void V0();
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
	virtual void InitLoadGame(unsigned __int64);
};

void BGSProcedureGuardExecState_InitLoadGame(BGSProcedureGuardExecState* apThis, unsigned __int64 apLoadGameBuffer)
{
	IAIWorldLocation* p102 = apThis->pWarnAndAttackArea;
	if (p102)
	{
	p102->InitLoadGame();
	}
	Type2_20* p202 = apThis->pWarnFromLoc;
	if (p202)
	{
	p202->InitLoadGame(apLoadGameBuffer);
	}
	Type3_8* v2 = apThis->pWarnOnlyArea;
	if (v2)
	{
	v2->InitLoadGame(apLoadGameBuffer);
	}
	Type4_18* p182 = apThis->pAttackImmediatelyArea;
	if (p182)
	{
	p182->InitLoadGame(apLoadGameBuffer);
	}
}
}   // namespace ns_BGSProcedureGuardExecState_InitLoadGame

// @f4 0x1406e2c20  shared/ai/BGSProcedureGuard.cpp:453
#pragma push_macro("LocalBGSListForm")
#pragma push_macro("LocalBGSProcedureGuardExecState")
#pragma push_macro("LocalBSHandleRefObject")
#pragma push_macro("LocalIAIWorldLocation")
#pragma push_macro("LocalSmartPtr")
namespace ns_BGSProcedureGuardExecState_CheckGuardWarnTargets {
// addr: 0x1406e2c20
// src: Fallout BGSProcedureGuardExecState::CheckGuardWarnTargets (PC_PDB_2019 0x1406e2c20)

#define LocalBSHandleRefObject BSHandleRefObject
#define LocalSmartPtr SmartPtr
#define LocalIAIWorldLocation IAIWorldLocation
#define LocalBGSListForm BGSListForm
#define LocalBGSProcedureGuardExecState BGSProcedureGuardExecState

class BGSProcessContext;

class LocalBSHandleRefObject
{
public:
    virtual ~LocalBSHandleRefObject();
    volatile long uiRefCountAndHandle;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }
    virtual void DeleteThis();
};

class TESObjectREFR
{
public:
    uint8_t pad00[0x20];
    LocalBSHandleRefObject kHandleRef;
    uint8_t pad30[0xe0 - 0x30];
    TESForm* pBaseForm;
};

struct LocalSmartPtr
{
    TESObjectREFR* pPtr;
};

bool ResolveHandle(const uint32_t* apHandle, LocalSmartPtr& arPtr);

struct ObjectRefHandle
{
    uint32_t uiHandle;
    ObjectRefHandle() : uiHandle(0) {}
    const uint32_t* GetPtr() const { return &uiHandle; }
};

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
    virtual TESForm* GetForm() const;
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual ObjectRefHandle GetRefHandle() const;
};

inline LocalSmartPtr GetSmartPointer(const ObjectRefHandle& arHandle)
{
    LocalSmartPtr spResult;
    spResult.pPtr = 0;
    ResolveHandle(arHandle.GetPtr(), spResult);
    return spResult;
}

class BGSListForm
{
public:
    int GetItemIndex(const TESForm* apForm) const;
};

class PackageTarget;

class BGSProcedureGuardExecState
{
public:
    virtual ~BGSProcedureGuardExecState();
    const IAIWorldLocation* pWarnOnlyArea;
    const IAIWorldLocation* pWarnAndAttackArea;
    const IAIWorldLocation* pAttackImmediatelyArea;
    const IAIWorldLocation* pWarnFromLoc;
    PackageTarget* pSuspiciousOf;

    bool CheckGuardWarnTargets(BGSProcessContext& arContext, BGSListForm& arFormList) const;
};

bool BGSProcedureGuardExecState::CheckGuardWarnTargets(BGSProcessContext& arContext, BGSListForm& arFormList) const
{
    bool bResult = false;
    const IAIWorldLocation* pArea = pWarnAndAttackArea;
    if (pArea)
    {
        LocalSmartPtr spguardedRef = GetSmartPointer(pArea->GetRefHandle());
        if (spguardedRef.pPtr)
        {
            bResult = arFormList.GetItemIndex((TESForm*)spguardedRef.pPtr) >= 0 || arFormList.GetItemIndex(spguardedRef.pPtr->pBaseForm) >= 0;
            spguardedRef.pPtr->kHandleRef.DecRefCount();
        }
        else
            bResult = arFormList.GetItemIndex(pArea->GetForm()) >= 0;
    }
    return bResult;
}
}   // namespace ns_BGSProcedureGuardExecState_CheckGuardWarnTargets
#pragma pop_macro("LocalBGSListForm")
#pragma pop_macro("LocalBGSProcedureGuardExecState")
#pragma pop_macro("LocalBSHandleRefObject")
#pragma pop_macro("LocalIAIWorldLocation")
#pragma pop_macro("LocalSmartPtr")

// @f4 0x1406e2d20  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureGuard_lambda_3841c968_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureGuard_lambda_3841c968_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureGuard_lambda_3841c968_operator_call

// @f4 0x1406e2d50  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureGuard_lambda_bdcc92db_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureGuard_lambda_bdcc92db_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureGuard_lambda_bdcc92db_operator_call

// @f4 0x1406e2d70  shared/ai/BGSProcedureGuard.cpp:686
namespace ns_UnitTestBGSProcedureGuard {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureGuard

// @f4 0x1406e2e30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureGuard_lambda_d71aeccb_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureGuard_lambda_d71aeccb_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureGuard_lambda_d71aeccb_operator_call

// @f4 0x1406e2eb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureGuard_lambda_fc7fab7d_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureGuard_lambda_fc7fab7d_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureGuard_lambda_fc7fab7d_operator_call

// @f4 0x1406e2fa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureGuard_lambda_853cd040_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureGuard_lambda_853cd040_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureGuard_lambda_853cd040_operator_call

// @f4 0x1406e2fc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureGuard_lambda_853cd040_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureGuard_lambda_853cd040_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureGuard_lambda_853cd040_helper_func_cdecl

// @f4 0x1406e3010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureGuard_lambda_d5628ab9_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureGuard_lambda_d5628ab9_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSProcedureGuard_lambda_d5628ab9_operator_call

// @f4 0x1406e3060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureGuard_lambda_d5628ab9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureGuard_lambda_d5628ab9_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureGuard_lambda_d5628ab9_helper_func_cdecl

// @f4 0x1406e30e0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureGuard_lambda_d9ca0027_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureGuard_lambda_d9ca0027_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureGuard_lambda_d9ca0027_operator_call

// @f4 0x1406e3120  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureGuard_lambda_bee513c8_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureGuard_lambda_bee513c8_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureGuard_lambda_bee513c8_operator_call

// @f4 0x1406e3190  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureGuard_lambda_94075058_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureGuard_lambda_94075058_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureGuard_lambda_94075058_operator_call

// @f4 0x1406e31c0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_5beed36b {
struct Element
{
    uint32_t unknown000;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
};

class FindActorToWarn
{
public:
    uint32_t GuardUtils_FindActorToWarn_operator_call(uint32_t value, uint8_t* data);
};

struct Context
{
    FindActorToWarn* visitor;
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_5beed36b(Context* context);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_5beed36b(Context* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        uint32_t value = element->unknown000;
        result = functor->visitor->GuardUtils_FindActorToWarn_operator_call(value, element->unknown008);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5beed36b

// @f4 0x1406e3240  game/ai/AIProcess.h:1724
namespace ns_AIProcess_ForEachActorKnowledge_GuardUtils_FindActorToWarn {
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
    Actor* pGuardedRef;
    Actor* rActor;
    bool bNeedToRepeat;
    ForEachResult GuardUtils_FindActorToWarn_operator_call(unsigned int aeHandle, const KnowledgePtr& aspKnowledge) throw();   // operator()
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
    void AIProcess_ForEachActorKnowledge_GuardUtils_FindActorToWarn(FindActorToWarn& arFunctor);   // ForEachActorKnowledge<LockUtils::FindActorToWarn>

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// addr: 0x1406e93f0
// src: reasoned from PC_PDB_2019 0x1406e93f0 (AIProcess::ForEachActorKnowledge<LockUtils::FindActorToWarn>)
void AIProcess::AIProcess_ForEachActorKnowledge_GuardUtils_FindActorToWarn(FindActorToWarn& arFunctor)
{
    if (pHigh)
    {
        BSAutoReadLock lock(AIProcess_QKnowledgeLock());
        KnowledgeArray* pKnowledge = AIProcess_QKnowledgeArray(this);
        KnowledgeIter it = pKnowledge->begin();
        KnowledgeIter last = pKnowledge->end();
        for (; it != last; ++it)
        {
            if (arFunctor.GuardUtils_FindActorToWarn_operator_call(it->uiHandle, it->spKnowledge) != kContinue)
                break;
        }
    }
}
}   // namespace ns_AIProcess_ForEachActorKnowledge_GuardUtils_FindActorToWarn

// @f4 0x1406e32e0  shared/ai/BGSProcedure.h:192
namespace ns_BGSProcedureBase_GetParam_BGSPackageDataTargetSelector_PackageTarget {
struct BGSProcessParams
{
    uint8_t m_auGap00[0x10];
    void*   PackageData;
};

struct BGSProcessContext
{
    BGSProcessParams* rParams;
};

extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* c, uint32_t index, void* fallback, void* a4);

void* BGSProcedureBase_GetParam_BGSPackageDataTargetSelector_PackageTarget(void* self, BGSProcessContext* arContext, uint32_t auiParamIndex, void* aDefault)
{
    void* fb = arContext->rParams->PackageData;
    void* r = BGSProcedureBase_ParameterArray_GetParam_2((char*)self + 8, auiParamIndex, fb, aDefault);
    if (r)
        return *(void**)((char*)r + 0x10);
    return aDefault;
}
}   // namespace ns_BGSProcedureBase_GetParam_BGSPackageDataTargetSelector_PackageTarget

// @f4 0x1406e3320  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureGuard {
class BGSProcedureGuard;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureGuard, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuard, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureGuard

// @f4 0x1406e3370  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureGuardArea {
class BGSProcedureGuardArea;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureGuardArea, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureGuardArea, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureGuardArea, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureGuardArea

// @f4 0x1406e33c0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureGuard {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureGuard;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureGuard(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureGuard;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureGuard

// @f4 0x1406e3410  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureGuardArea {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureGuardArea;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureGuardArea(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureGuardArea;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureGuardArea

// @f4 0x1406e3460
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureGuardAreaParamTypes_ctor {
struct ProcedureCondition;
struct ConditionArrayStorage
{
    ProcedureCondition* entries;
    uint32_t capacity;
    uint32_t count;
};

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes[];

ConditionArrayStorage* BSTArrayHeapAllocator_ctor(ConditionArrayStorage* storage);
uint32_t* BSTArrayBase_ctor(uint32_t* count);

struct ConditionArray
{
    ConditionArrayStorage storage;
    uint32_t count;
};

struct ParameterArray
{
    ConditionArray array;
    bool bPointerMode;

    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&array.storage);
        BSTArrayBase_ctor(&array.count);
        bPointerMode = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : procedureFlags(0), parent(0) {}

    virtual void Execute();

    ParameterArray conditions;
    uint32_t procedureFlags;
    BGSProcedureBase* parent;
};

template<class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped : public Base
{
public:
    BGSProcedureTyped() {}
    BGSProcedureTyped* BGSProcedureTyped_BGSProcedureBase_kProcedureGuardAreaParamTypes_ctor();
};

template<>
BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>*
BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::BGSProcedureTyped_BGSProcedureBase_kProcedureGuardAreaParamTypes_ctor()
{
    this->BGSProcedureTyped::BGSProcedureTyped();
    return this;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureGuardAreaParamTypes_ctor

// @f4 0x1406e34b0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureGuardParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureGuardParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureGuardParamTypes_ctor

// @f4 0x1406e3530  shared/ai/BGSProcedureGuard.h:53
namespace ns_BGSProcedureGuard_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureGuard)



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
class BGSProcedureGuard : public BGSProcedureBase
{
public:
    BGSProcedureGuard();
};

BGSProcedureGuard::BGSProcedureGuard()
{
}
}   // namespace ns_BGSProcedureGuard_ctor

// @f4 0x1406e3580  shared/ai/BGSProcedureGuard.h:81
namespace ns_BGSProcedureGuardArea_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureGuardArea)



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
class BGSProcedureGuardArea : public BGSProcedureBase
{
public:
    BGSProcedureGuardArea();
};

BGSProcedureGuardArea::BGSProcedureGuardArea()
{
}
}   // namespace ns_BGSProcedureGuardArea_ctor

// @f4 0x1406e3680
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureGuard {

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
//   AutoRegisterCreator<BGSProcedureGuard, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureGuard_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureGuard

// @f4 0x1406e36d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureGuardArea {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureGuardArea(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureGuardArea

// @f4 0x1406e3720
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureGuard {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureGuard(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureGuard

// @f4 0x1406e3770
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureGuardArea {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureGuardArea(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureGuardArea

// @f4 0x1406e37c0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureGuardAreaParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureGuardAreaParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureGuardAreaParamTypes

// @f4 0x1406e3820
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureGuardParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureGuardParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureGuardParamTypes

// @f4 0x1406e3880
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureGuardExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureGuardExecState(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureGuardExecState

// @f4 0x1406e38d0
namespace ns_BSTDerivedCreator_BGSProcedureGuard_IProcedure_scalar_deleting_dtor {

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
//   BSTDerivedCreator<BGSProcedureGuard, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureGuard_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureGuard_IProcedure_scalar_deleting_dtor

// @f4 0x1406e3920
namespace ns_BSTDerivedCreator_BGSProcedureGuardArea_IProcedure_scalar_deleting_dtor {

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
//   BSTDerivedCreator<BGSProcedureGuardArea, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureGuardArea_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureGuardArea_IProcedure_scalar_deleting_dtor

// @f4 0x1406e3970
namespace ns_BGSProcedureGuard_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureGuard, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureGuard
{
public:
	virtual ~BGSProcedureGuard() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureGuard_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureGuard::BGSProcedureGuard_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureGuard::~BGSProcedureGuard();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureGuard_scalar_deleting_dtor

// @f4 0x1406e39d0
namespace ns_BGSProcedureGuardArea_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureGuardArea, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureGuardArea
{
public:
	virtual ~BGSProcedureGuardArea() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureGuardArea_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureGuardArea::BGSProcedureGuardArea_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureGuardArea::~BGSProcedureGuardArea();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureGuardArea_scalar_deleting_dtor

// @f4 0x1406e3a30
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char BGSProcedureGuardExecState_vftable[];
    extern char IProcedureTreeExecState_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void BGSProcedureGuardExecState_RecycleChildren(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSProcedureGuardExecState_scalar_deleting_dtor {
    void* vptr;

    BGSProcedureGuardExecState_scalar_deleting_dtor(int flag);
};

BGSProcedureGuardExecState_scalar_deleting_dtor::BGSProcedureGuardExecState_scalar_deleting_dtor(int flag)
{
    vptr = BGSProcedureGuardExecState_vftable;
    BGSProcedureGuardExecState_RecycleChildren(this);
    vptr = IProcedureTreeExecState_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

// @f4 0x1406e3be0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureGuard_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e3c00  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureGuardArea_IProcedure_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureGuardArea_IProcedure_Destroy(void*, IProcedure* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureGuardArea_IProcedure_Destroy
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406e3c20  shared/ai/BGSProcedureGuard.h:62
namespace ns_BGSProcedureGuard_GetMentalOnly {
// src: RTTI .?AVBGSProcedureGuard@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuard {
public:
    virtual uint32_t BGSProcedureGuard_GetNumParamsExpected();  // vtable slot 17
    virtual bool GetMentalOnly();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureGuard::GetMentalOnly()
{
    return true;
}
}   // namespace ns_BGSProcedureGuard_GetMentalOnly

// @f4 0x1406e3c30  shared/ai/BGSProcedureGuard.h:90
namespace ns_BGSProcedureGuardArea_GetMentalOnly {
// src: RTTI .?AVBGSProcedureGuardArea@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureGuardArea {
public:
    virtual uint32_t BGSProcedureGuardArea_GetNumParamsExpected();  // vtable slot 17
    virtual bool GetMentalOnly();  // vtable slot 32
};

// Always answers true for this class.
bool BGSProcedureGuardArea::GetMentalOnly()
{
    return true;
}
}   // namespace ns_BGSProcedureGuardArea_GetMentalOnly

// @f4 0x1406e3c40  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureGuardAreaParamTypes {
extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureGuardAreaParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureGuardAreaParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureGuardAreaParamTypes

// @f4 0x1406e3c60  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureGuardParamTypes {
extern const BGSProcedureParamInfo kProcedureGuardParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureGuardParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureGuardParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureGuardParamTypes

// @f4 0x1406e3c80  shared/ai/BGSAIGuardUtils.h:76
namespace ns_GuardUtils_FindActorToWarn_QActorToWarn {
class Actor;
struct FindActorToWarn {
    uint64_t pGuardedRef;
    uint64_t rActor;
    uint64_t pQuest;
    void* pActorToWarn;
    void* QActorToWarn();
};

void* FindActorToWarn::QActorToWarn() {
    return pActorToWarn;
}
}   // namespace ns_GuardUtils_FindActorToWarn_QActorToWarn

// @f4 0x1406e3c90  shared/ai/BGSProcedureGuard.h:129
struct BGSProcedureGuardExecState {
    uint64_t unk00;
    uint64_t pWarnOnlyArea;
    uint64_t pWarnAndAttackArea;
    IAIWorldLocation* pAttackImmediatelyArea;
    const IAIWorldLocation* QAttackImmediatelyArea();
};

const IAIWorldLocation* BGSProcedureGuardExecState::QAttackImmediatelyArea() {
    return pAttackImmediatelyArea;
}

// @f4 0x1406e3ca0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureGuardAreaParamTypes {
extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureGuardAreaParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureGuardAreaParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureGuardAreaParamTypes

// @f4 0x1406e3cc0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureGuardParamTypes {
extern const BGSProcedureParamInfo kProcedureGuardParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureGuardParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureGuardParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureGuardParamTypes

// @f4 0x1406e3ce0  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureGuardAreaParamTypes {
extern "C" {
    extern void* kProcedureGuardAreaParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureGuardAreaParamTypes(void* unused_rcx, uint32_t iparamIndex) {
    uint64_t index = (uint64_t)iparamIndex * 3;
    return kProcedureGuardAreaParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureGuardAreaParamTypes

// @f4 0x1406e3d00  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureGuardParamTypes {
extern "C" {
    extern void* kProcedureGuardParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureGuardParamTypes(void* unused_rcx, uint32_t iparamIndex) {
    uint64_t index = (uint64_t)iparamIndex * 3;
    return kProcedureGuardParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureGuardParamTypes

// @f4 0x1406e3d20  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureGuardAreaParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureGuardAreaParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureGuardAreaParamTypes_0_pTypeCheck.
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

extern Entry kProcedureGuardAreaParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureGuardAreaParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureGuardAreaParamTypes(uint32_t iparamIndex)
{
    kProcedureGuardAreaParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureGuardAreaParamTypes

// @f4 0x1406e3d40  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureGuardParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureGuardParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureGuardParamTypes_0_pTypeCheck.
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

extern Entry kProcedureGuardParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureGuardParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureGuardParamTypes(uint32_t iparamIndex)
{
    kProcedureGuardParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureGuardParamTypes

// @f4 0x1406e3d60  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureGuardAreaParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureGuardAreaParamTypes_QType

// @f4 0x1406e3d70  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureGuardParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureGuardParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureGuardParamTypes_QType

// @f4 0x1406e3d80  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName;

class BGSProcedureGuardExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_QType

// @f4 0x1406e3d90  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureGuardAreaParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureGuardAreaParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureGuardAreaParamTypes_QTypeS

// @f4 0x1406e3da0  shared/ai/BGSProcedure.h:314
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureGuardParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes;
}

// @f4 0x1406e3db0  shared/ai/BGSProcedureGuard.h:128
namespace ns_BGSProcedureGuardExecState_QWarnAndAttackArea {
class IAIWorldLocation;
struct BGSProcedureGuardExecState {
    uint64_t unk00;
    uint64_t pWarnOnlyArea;
    IAIWorldLocation* pWarnAndAttackArea;
    const IAIWorldLocation* QWarnAndAttackArea();
};

const IAIWorldLocation* BGSProcedureGuardExecState::QWarnAndAttackArea() {
    return pWarnAndAttackArea;
}
}   // namespace ns_BGSProcedureGuardExecState_QWarnAndAttackArea

// @f4 0x1406e3dc0  shared/ai/BGSProcedureGuard.h:127
namespace ns_BGSProcedureGuardExecState_QWarnOnlyArea {
class IAIWorldLocation;
struct BGSProcedureGuardExecState {
    uint64_t unk00;
    IAIWorldLocation* pWarnOnlyArea;
    const IAIWorldLocation* QWarnOnlyArea();
};

const IAIWorldLocation* BGSProcedureGuardExecState::QWarnOnlyArea() {
    return pWarnOnlyArea;
}
}   // namespace ns_BGSProcedureGuardExecState_QWarnOnlyArea

// @f4 0x142a5c040  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureGuard {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureGuard();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureGuard() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureGuard);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureGuard

// @f4 0x142a5c070  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureGuard(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5c080  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureGuard {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureGuard;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureGuard(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureGuard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureGuard

// @f4 0x142a5c090  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureGuard {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureGuard;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureGuard(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureGuard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureGuard

// @f4 0x142a5c0a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureGuard {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureGuard;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureGuard(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureGuard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureGuard

// @f4 0x142a5c0b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureGuard {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureGuard;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureGuard(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureGuard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureGuard

// @f4 0x142a5c0c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureGuard {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureGuard;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureGuard(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureGuard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureGuard

// @f4 0x142a5c0d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureGuard {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureGuard;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureGuard(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureGuard);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureGuard

// @f4 0x142a5c0e0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureGuard {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureGuard();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureGuard);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureGuard

// @f4 0x142a5c100  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSProcedureGuard {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSProcedureGuard();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSProcedureGuard);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSProcedureGuard

// @f4 0x142a5c120  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSProcedureGuard {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSProcedureGuard();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSProcedureGuard);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSProcedureGuard

// @f4 0x142a5c140  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureGuard {
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureGuard();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureGuard);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureGuard

// @f4 0x142a5c160  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureGuard {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureGuard();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureGuard);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureGuard

// @f4 0x142a5c180  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName {
extern unsigned char BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName();

void init_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName

// @f4 0x142a5c1a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureGuard {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureGuard();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureGuard);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureGuard

// @f4 0x142a5c1c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard

// @f4 0x142a5c1e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureGuard {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureGuard();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureGuard);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureGuard

// @f4 0x142a5c200  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard

// @f4 0x142a5c220  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureGuard {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureGuard();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureGuard);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureGuard

// @f4 0x142a5c240  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureGuard {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureGuard();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureGuard);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureGuard

// @f4 0x142a5c260  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureGuard {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureGuard();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureGuard);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureGuard

// @f4 0x142a5c280  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard

// @f4 0x142a5c2a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureGuard {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureGuard();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureGuard()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureGuard);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureGuard

// @f4 0x142a5c2c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureGuard {
extern float DEG_1_BGSProcedureGuard;
extern float real_41700000;
extern float DEG_15_BGSProcedureGuard;

// Scales the stored value by the shared factor.
void init_DEG_15_BGSProcedureGuard()
{
    DEG_15_BGSProcedureGuard = real_41700000 * DEG_1_BGSProcedureGuard;
}
}   // namespace ns_init_DEG_15_BGSProcedureGuard

// @f4 0x142a5c2e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureGuard {
extern float DEG_TO_RAD_BGSProcedureGuard;
extern float DEG_1_BGSProcedureGuard;

void init_DEG_1_BGSProcedureGuard()
{
    DEG_1_BGSProcedureGuard = DEG_TO_RAD_BGSProcedureGuard;
}
}   // namespace ns_init_DEG_1_BGSProcedureGuard

// @f4 0x142a5c300  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureGuard[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureGuard()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureGuard, 0);
}

// @f4 0x142a5c310  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureGuard {
extern float fHk2BSScaleSC_BGSProcedureGuard;
extern float fBS2HkScaleSC_BGSProcedureGuard;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureGuard()
{
    fBS2HkScaleSC_BGSProcedureGuard = 1.0f / fHk2BSScaleSC_BGSProcedureGuard;
    return 1.0f / fHk2BSScaleSC_BGSProcedureGuard;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureGuard

// @f4 0x142a5c330  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureGuard {
extern float DEG_15_BGSProcedureGuard;
extern float fMaxAngleToConsiderForwardC_BGSProcedureGuard;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureGuard()
{
    fMaxAngleToConsiderForwardC_BGSProcedureGuard = DEG_15_BGSProcedureGuard;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureGuard

// @f4 0x142a5c350  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureGuard {
extern float DEG_15_BGSProcedureGuard;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureGuard;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureGuard()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureGuard = DEG_15_BGSProcedureGuard;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureGuard

// @f4 0x142a5c370  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureGuard {
extern float DEG_1_BGSProcedureGuard;
extern float fSmallAngleS_BGSProcedureGuard;

void init_Movement_Constants_fSmallAngleS_BGSProcedureGuard()
{
    fSmallAngleS_BGSProcedureGuard = DEG_1_BGSProcedureGuard;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureGuard

// @f4 0x142a5c390  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureGuard {
extern float DEG_1_BGSProcedureGuard;
extern float fSmallAngleSpeedS_BGSProcedureGuard;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureGuard()
{
    fSmallAngleSpeedS_BGSProcedureGuard = DEG_1_BGSProcedureGuard;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureGuard

// @f4 0x142a5c3b0  shared/ai/BGSProcedureGuard.cpp:91
extern const char* kProcedureGuardAreaParamTypes_1_pParamName;
extern const char* kProcedureGuardAreaParamTypes_2_pParamName;
extern const char* kProcedureGuardAreaParamTypes_3_pParamName;
extern const char* kProcedureGuardAreaParamTypes_4_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation[];
extern unsigned char kProcedureGuardAreaParamTypes_0_bRequired;
extern unsigned char kProcedureGuardAreaParamTypes_1_bRequired;
extern unsigned char kProcedureGuardAreaParamTypes_2_bRequired;
extern unsigned char kProcedureGuardAreaParamTypes_3_bRequired;
extern unsigned char kProcedureGuardAreaParamTypes_4_bRequired;
extern void* kProcedureGuardAreaParamTypes_0_pTypeCheck;
extern void* kProcedureGuardAreaParamTypes_1_pTypeCheck;
extern void* kProcedureGuardAreaParamTypes_2_pTypeCheck;
extern void* kProcedureGuardAreaParamTypes_3_pTypeCheck;
extern void* kProcedureGuardAreaParamTypes_4_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

void init_kProcedureGuardAreaParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureGuardAreaParamTypes_0_bRequired = 1;
    kProcedureGuardAreaParamTypes_1_pParamName = "SuspiciousOf";
    kProcedureGuardAreaParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector);
    }
    kProcedureGuardAreaParamTypes_1_bRequired = 0;
    kProcedureGuardAreaParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
    kProcedureGuardAreaParamTypes_2_pParamName = "WarnOnlyArea";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureGuardAreaParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureGuardAreaParamTypes_2_bRequired = 0;
    kProcedureGuardAreaParamTypes_3_pParamName = "ImmediateAttackArea";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureGuardAreaParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureGuardAreaParamTypes_3_bRequired = 0;
    kProcedureGuardAreaParamTypes_4_pParamName = "WarnFromLoc";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureGuardAreaParamTypes_4_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureGuardAreaParamTypes_4_bRequired = 0;
}

// @f4 0x142a5c530  shared/ai/BGSProcedureGuard.cpp:79
namespace ns_init_kProcedureGuardParamTypes {
extern const char* kProcedureGuardParamTypes_1_pParamName;
extern const char* kProcedureGuardParamTypes_2_pParamName;
extern const char* kProcedureGuardParamTypes_3_pParamName;
extern const char* kProcedureGuardParamTypes_4_pParamName;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector[];
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation[];
extern unsigned char kProcedureGuardParamTypes_0_bRequired;
extern unsigned char kProcedureGuardParamTypes_1_bRequired;
extern unsigned char kProcedureGuardParamTypes_2_bRequired;
extern unsigned char kProcedureGuardParamTypes_3_bRequired;
extern unsigned char kProcedureGuardParamTypes_4_bRequired;
extern void* kProcedureGuardParamTypes_0_pTypeCheck;
extern void* kProcedureGuardParamTypes_1_pTypeCheck;
extern void* kProcedureGuardParamTypes_2_pTypeCheck;
extern void* kProcedureGuardParamTypes_3_pTypeCheck;
extern void* kProcedureGuardParamTypes_4_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector();
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

void init_kProcedureGuardParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureGuardParamTypes_0_bRequired = 1;
    kProcedureGuardParamTypes_1_pParamName = "SuspiciousOf";
    kProcedureGuardParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector);
    }
    kProcedureGuardParamTypes_1_bRequired = 0;
    kProcedureGuardParamTypes_1_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
    kProcedureGuardParamTypes_2_pParamName = "WarnOnlyRadius";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureGuardParamTypes_2_bRequired = 0;
    kProcedureGuardParamTypes_2_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureGuardParamTypes_3_pParamName = "ImmediateAttackRadius";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1) == 0)
    {
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat | 1;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureGuardParamTypes_3_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureGuardParamTypes_3_bRequired = 0;
    kProcedureGuardParamTypes_4_pParamName = "WarnFromLoc";
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureGuardParamTypes_4_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureGuardParamTypes_4_bRequired = 0;
}
}   // namespace ns_init_kProcedureGuardParamTypes

// @f4 0x142a5c6c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureGuard {
extern float fBS2HkScaleSC_BGSProcedureGuard;
extern float vBS2HkScaleSC_BGSProcedureGuard;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureGuard;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureGuard;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureGuard()
{
	vBS2HkScaleSC_BGSProcedureGuard = fBS2HkScaleSC_BGSProcedureGuard;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureGuard = fBS2HkScaleSC_BGSProcedureGuard;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureGuard = fBS2HkScaleSC_BGSProcedureGuard;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureGuard

// @f4 0x142a5c6f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureGuard {
extern float fHk2BSScaleSC_BGSProcedureGuard;
extern float vHk2BSScaleSC_BGSProcedureGuard;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureGuard;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureGuard;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureGuard()
{
	vHk2BSScaleSC_BGSProcedureGuard = fHk2BSScaleSC_BGSProcedureGuard;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureGuard = fHk2BSScaleSC_BGSProcedureGuard;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureGuard = fHk2BSScaleSC_BGSProcedureGuard;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureGuard

// @f4 0x142bba7d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureGuard {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureGuard()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureGuard

// @f4 0x142bba830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureGuard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureGuard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureGuard

// @f4 0x142bba840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureGuard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureGuard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureGuard

// @f4 0x142bba850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureGuard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureGuard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureGuard

// @f4 0x142bba860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureGuard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureGuard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureGuard

// @f4 0x142bba870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureGuard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureGuard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureGuard

// @f4 0x142bba880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureGuard {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureGuard()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureGuard

// @f4 0x142bba890
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureGuard() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureGuard

// @f4 0x142bba8a0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSProcedureGuard() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardAreaParamTypes_BGSProcedureGuard

// @f4 0x142bba8b0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSProcedureGuard() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureGuardParamTypes_BGSProcedureGuard

// @f4 0x142bba8c0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureGuard() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureGuard

// @f4 0x142bba8d0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureGuard() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureGuard

// @f4 0x142bba8e0
namespace ns_atexit_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureGuardExecState_IProcedureTreeExecState_TypeName

// @f4 0x142bba8f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureGuard() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureGuard

// @f4 0x142bba900
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard

// @f4 0x142bba910
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureGuard() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureGuard

// @f4 0x142bba920
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard

// @f4 0x142bba930
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureGuard() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureGuard

// @f4 0x142bba940
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureGuard() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureGuard

// @f4 0x142bba950
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureGuard() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureGuard

// @f4 0x142bba960
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureGuard

// @f4 0x142bba970
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureGuard {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureGuard() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureGuard

// @f4 0x142bba980
namespace ns_atexit_BGSProcedureGuard_InitSDM_autoRegBGSProcedureGuard {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureGuard;

void atexit_BGSProcedureGuard_InitSDM_autoRegBGSProcedureGuard()
{
    autoRegBGSProcedureGuard = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureGuard_InitSDM_autoRegBGSProcedureGuard

// @f4 0x142bba990
namespace ns_atexit_BGSProcedureGuardArea_InitSDM_autoRegBGSProcedureGuardArea {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureGuardArea;

void atexit_BGSProcedureGuardArea_InitSDM_autoRegBGSProcedureGuardArea()
{
    autoRegBGSProcedureGuardArea = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureGuardArea_InitSDM_autoRegBGSProcedureGuardArea
