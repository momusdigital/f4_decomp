// Functions of shared/ai/BGSProcedurePlayIdle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <utility>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "TESObjectREFR.h"
#include "shared/BGSProcedureParamInfo.h"
#include "BSTEventSink.h"
#include "shared/IProcedureTreeExecState.h"
#include "fields/ActionOutput.h"
#include "types/ActionInput.h"
#include "types/BGSProcedurePlayIdleExecState.h"
#include "types/BGSAction.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140012980  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedurePlayIdle_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1400129a0  bsmain/BSModelDB.h:365
namespace ns_BGSProcedurePlayIdle_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct Node
{
    void* first;
};

struct Holder
{
    Node* m_node;
    void** m_slot;

    bool BGSProcedurePlayIdle_lambda_3763db3e_operator_call(Node* other);
};

bool Holder::BGSProcedurePlayIdle_lambda_3763db3e_operator_call(Node* arEntry)
{
    void* f = BSTSmartPointerPrivate_IfHelperDummy;
    void* a = m_node->first == nullptr ? nullptr : f;
    void* b = arEntry->first == nullptr ? nullptr : f;
    if (b == a)
        *m_slot = arEntry;
    return *m_slot == nullptr;
}
}   // namespace ns_BGSProcedurePlayIdle_lambda_3763db3e_operator_call

// @f4 0x1400129e0  bsmain/BSQueuedResourceCollection.h:216
// Four-byte value wrapper.
struct Value32 {
    uint32_t value;

    Value32& BGSProcedurePlayIdle_lambda_3917b636_ctor(const Value32& other);
};

// Copies the value from another wrapper and returns this one.
Value32& Value32::BGSProcedurePlayIdle_lambda_3917b636_ctor(const Value32& other)
{
    value = other.value;
    return *this;
}

// @f4 0x1400129f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePlayIdle_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedurePlayIdle_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSProcedurePlayIdle_lambda_3917b636_operator_call

// @f4 0x140012a40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePlayIdle_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedurePlayIdle_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedurePlayIdle_lambda_4b841932_operator_call

// @f4 0x140012a90  shared/ai/BGSProcedurePlayIdle.cpp:69
// BGSProcedurePlayIdle_GetNumParamsExpected: virtual function slot 17 of BGSProcedurePlayIdle; answers with a constant.

int BGSProcedurePlayIdle_GetNumParamsExpected()
{
    return 1;
}

// @f4 0x140012aa0  shared/ai/BGSProcedurePlayIdle.cpp:87
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdle_InitExecState()
{
}

// @f4 0x140012ab0  shared/ai/BGSProcedurePlayIdle.cpp:95
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdle_InitActorLocation()
{
}

// @f4 0x140012ac0  shared/ai/BGSProcedurePlayIdle.cpp:106
namespace ns_BGSProcedurePlayIdle_Process {
class BGSProcedurePlayIdle;
struct Entry {
    char pad[0x300];
    void* f300;
};

struct Out {
    char pad[0x10];
    uint32_t f10;
};

void* TESObjectREFR_GetHandle(void*, void*);
uint32_t Actor_GetProcessLevel(Entry*);
void BGSProcedurePlayIdle_ProcessHigh(void*, void*);

void BGSProcedurePlayIdle_Process(void* self, void** arContext)
{
    void* p0 = arContext[0];
    Out* o = (Out*)arContext[1];
    Entry* e = *(Entry**)p0;
    char tmp[8];
    void* r = TESObjectREFR_GetHandle(e, tmp);
    o->f10 = *(uint32_t*)r;
    if (e->f300 && Actor_GetProcessLevel(e) <= 1)
        BGSProcedurePlayIdle_ProcessHigh(self, arContext);
}
}   // namespace ns_BGSProcedurePlayIdle_Process

// @f4 0x140012b40  shared/ai/BGSProcedurePlayIdle.cpp:75
namespace ns_BGSProcedurePlayIdle_InitSDM {
class BGSProcedurePlayIdle; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>     ProcedurePlayIdleCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes;
extern "C" uint64_t      autoRegBGSProcedurePlayIdle;
extern "C" uint32_t      S14_BGSProcedurePlayIdle;
extern "C" void          atexit_BGSProcedurePlayIdle_InitSDM_autoRegBGSProcedurePlayIdle();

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

void RegisterProcedurePlayIdleFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes.Assign( "PlayIdle" );

    if ( ( S14_BGSProcedurePlayIdle & 1 ) == 0 )
    {
        S14_BGSProcedurePlayIdle |= 1;
        void* self = new ( &autoRegBGSProcedurePlayIdle )
            AutoRegisterFactory<ProcedurePlayIdleCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedurePlayIdle ) AutoRegisterCreator<BGSProcedurePlayIdle, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedurePlayIdle_InitSDM_autoRegBGSProcedurePlayIdle );
    }
}
}   // namespace ns_BGSProcedurePlayIdle_InitSDM

// @f4 0x140013170  shared/ai/BGSProcedurePlayIdle.cpp:281
namespace ns_BGSProcedurePlayIdleExecState_ctor {
// BGSProcedurePlayIdleExecState constructor  // src: PDB 1.10.155

class TESIdleForm;
struct BGSProcedurePlayIdleExecState {
    void* _vftable;
    void* _vftable_eventSink;
    int hActorRef_iBits;
    const TESIdleForm* pCurrentIdle;
    unsigned int uiIdlesPlayed;
};

extern const unsigned char BGSProcedurePlayIdleExecState_vftable_BGSTypedItem[];
extern const unsigned char BGSProcedurePlayIdleExecState_vftable_BSTEventSink[];
extern void TESObjectREFR_Events_RegisterForPickNewIdleEvent(void* aSink);

BGSProcedurePlayIdleExecState* __fastcall BGSProcedurePlayIdleExecState_ctor(BGSProcedurePlayIdleExecState* aThis)
{
    void** pEventSink = &aThis->_vftable_eventSink;
    aThis->_vftable = (void*)BGSProcedurePlayIdleExecState_vftable_BGSTypedItem;
    *pEventSink = (void*)BGSProcedurePlayIdleExecState_vftable_BSTEventSink;
    aThis->hActorRef_iBits = 0;
    aThis->pCurrentIdle = nullptr;
    aThis->uiIdlesPlayed = 0;
    TESObjectREFR_Events_RegisterForPickNewIdleEvent(pEventSink);
    return aThis;
}
}   // namespace ns_BGSProcedurePlayIdleExecState_ctor

// @f4 0x1400131c0  shared/ai/BGSProcedurePlayIdle.cpp:306
extern "C" {
extern uint8_t BGSProcedurePlayIdleExecState_vftable_BGSTypedItem;
extern uint8_t BGSProcedurePlayIdleExecState_vftable_BSTEventSink;
extern uint8_t BSTEventSink_TESPickNewIdleEvent_vftable;
extern uint8_t IProcedureTreeExecState_vftable;
void TESObjectREFR_Events_UnregisterForPickNewIdleEvent(void* sink);
}

void TESObjectREFR_Events_UnregisterForPickNewIdleEvent_placeholder();

void BGSProcedurePlayIdleExecState_dtor(void** self)
{
    self[0] = &BGSProcedurePlayIdleExecState_vftable_BGSTypedItem;
    self[1] = &BGSProcedurePlayIdleExecState_vftable_BSTEventSink;
    TESObjectREFR_Events_UnregisterForPickNewIdleEvent(self + 1);
    self[1] = &BSTEventSink_TESPickNewIdleEvent_vftable;
    self[0] = &IProcedureTreeExecState_vftable;
}

// @f4 0x140013220  shared/ai/BGSProcedurePlayIdle.cpp:289
extern "C" void AIProcess_StopCurrentIdle(void* p, void* inner, int zero, bool one);

struct Outer
{
    void* data;
};

struct Inner
{
    uint8_t pad[0x300];
    void* obj;
};

class Caller
{
public:
    void BGSProcedurePlayIdleExecState_CleanUp(Outer* arg2);
};

void Caller::BGSProcedurePlayIdleExecState_CleanUp(Outer* self)
{
    Inner* inner = reinterpret_cast<Inner*>(self->data);
    void* p = inner->obj;
    if (!p)
        return;
    AIProcess_StopCurrentIdle(p, inner, 0, true);
}

// @f4 0x140013250  shared/ai/BGSProcedurePlayIdle.cpp:332
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdleExecState_RecycleChildren()
{
}

// @f4 0x140013260  shared/ai/BGSProcedurePlayIdle.cpp:316
namespace ns_BGSProcedurePlayIdleExecState_ProcessEvent {
// BGSProcedurePlayIdleExecState::ProcessEvent  // src: PDB 1.10.155

struct TESIdleForm;

struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

struct TESPickNewIdleEvent {
    NiPointerTESObjectREFR spSubject;
};

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESObjectREFRRefObject {
    char pad[0x20];
    NiRefObject handleRefObject;
};

struct BGSProcedurePlayIdleExecState {
    void* m_vtable;
    unsigned int hActorRefBits;
    unsigned int m_pad0;
    TESIdleForm* pCurrentIdle;
    unsigned int uiIdlesPlayed;
    unsigned int m_pad1;

    __int64 ProcessEvent(const TESPickNewIdleEvent* arEvt, void* formal);
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned int* handle, NiPointerTESObjectREFR* out);

__int64 BGSProcedurePlayIdleExecState::ProcessEvent(const TESPickNewIdleEvent* arEvt, void* formal)
{
    NiPointerTESObjectREFR spactor;
    spactor.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hActorRefBits, &spactor);
    TESObjectREFR* actor = spactor.m_pObject;
    if (actor != nullptr)
    {
        if (actor == arEvt->spSubject.m_pObject)
        {
            ++uiIdlesPlayed;
            pCurrentIdle = nullptr;
        }
        NiRefObject* refObject = &((TESObjectREFRRefObject*)actor)->handleRefObject;
        if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3FF) == 0)
            refObject->DeleteThis();
    }
    return Continue;
}
}   // namespace ns_BGSProcedurePlayIdleExecState_ProcessEvent

// @f4 0x140013370  shared/ai/BGSProcedurePlayIdle.cpp:263
namespace ns_BGSProcedurePlayIdleExecState_LoadGame {
// src: RTTI
class TESIdleForm : public TESForm
{
public:
    virtual ~TESIdleForm();
};

struct Reader;

void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(Reader* reader, uint64_t* destination);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

static inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct BGSProcedurePlayIdleExecState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TESIdleForm* pCurrentIdle;
    uint32_t uiIdlesPlayed;
};

void BGSProcedurePlayIdleExecState_LoadGame(BGSProcedurePlayIdleExecState* data, Reader* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &data->unk10);
    data->pCurrentIdle = dynamic_cast<TESIdleForm*>(ReadForm(apLoadGameBuffer));
    return BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &data->uiIdlesPlayed);
}
}   // namespace ns_BGSProcedurePlayIdleExecState_LoadGame

// @f4 0x1400133f0  shared/ai/BGSProcedurePlayIdle.cpp:272
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdleExecState_InitLoadGame()
{
}

// @f4 0x140013400  game/ai/AIProcess.h:1380
void* BGSProcedurePlayIdle_lambda_45e52a22_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140013410  game/ai/AIProcess.h:1380
namespace ns_BGSProcedurePlayIdle_lambda_45e52a22_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void*);

int BGSProcedurePlayIdle_lambda_45e52a22_operator_call(void** p)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*p);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePlayIdle_lambda_45e52a22_operator_call

// @f4 0x140013440  game/ai/AIProcess.h:1395
namespace ns_BGSProcedurePlayIdle_lambda_89704493_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);

int BGSProcedurePlayIdle_lambda_89704493_operator_call(void** p)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*p);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePlayIdle_lambda_89704493_operator_call

// @f4 0x140013490  shared/ai/BGSProcedurePlayIdle.cpp:339
namespace ns_UnitTestBGSProcedurePlayIdle {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes;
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
}   // namespace ns_UnitTestBGSProcedurePlayIdle

// @f4 0x140013550  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePlayIdle_lambda_68dd891b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedurePlayIdle_lambda_68dd891b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSProcedurePlayIdle_lambda_68dd891b_operator_call

// @f4 0x1400135d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePlayIdle_lambda_ea5d2950_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProcedurePlayIdle_lambda_ea5d2950_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSProcedurePlayIdle_lambda_ea5d2950_operator_call

// @f4 0x140013680  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePlayIdle_lambda_e169c451_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedurePlayIdle_lambda_e169c451_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedurePlayIdle_lambda_e169c451_operator_call

// @f4 0x1400136d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePlayIdle_lambda_e169c451_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedurePlayIdle_lambda_e169c451_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedurePlayIdle_lambda_e169c451_helper_func_cdecl

// @f4 0x140013750  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSProcedurePlayIdle_lambda_efb08c9a_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140013770  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePlayIdle_lambda_efb08c9a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedurePlayIdle_lambda_efb08c9a_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedurePlayIdle_lambda_efb08c9a_helper_func_cdecl

// @f4 0x1400137c0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedurePlayIdle_lambda_f2020ac5_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePlayIdle_lambda_f2020ac5_operator_call

// @f4 0x140013800  game/ai/AIProcess.h:1453
namespace ns_BGSProcedurePlayIdle_lambda_40ae34ec_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedurePlayIdle_lambda_40ae34ec_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePlayIdle_lambda_40ae34ec_operator_call

// @f4 0x140013840  game/ai/AIProcess.h:1441
namespace ns_BGSProcedurePlayIdle_lambda_11361579_operator_call {
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*, void*, uint8_t, void*);
struct C { void* f0; void* f8; };
int BGSProcedurePlayIdle_lambda_11361579_operator_call(C* self, void** arEquippedItem)
{
    uint8_t x = *(uint8_t*)self->f0;
    uint8_t* b = (uint8_t*)*arEquippedItem;
    if (b[0x1a] == x) {
        void* p = **(void***)self->f8;
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(p, arEquippedItem, x, b);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePlayIdle_lambda_11361579_operator_call

// @f4 0x140013900  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESIdleForm_BGSProcedurePlayIdle {
extern "C" bool BGSLoadGameBuffer_LoadFormID(void*, uint32_t*);
class TESIdleForm : public TESForm { public: virtual ~TESIdleForm() {} };
extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t);
bool BGSLoadGameBuffer_LoadFormID_TESIdleForm_BGSProcedurePlayIdle(void* self, TESIdleForm** out)
{
    uint32_t v = 0;
    bool ok = BGSLoadGameBuffer_LoadFormID(self, &v);
    TESForm* form = TESForm_GetFormByNumericID(v);
    *out = dynamic_cast<TESIdleForm*>(form);
    return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESIdleForm_BGSProcedurePlayIdle

// @f4 0x140013960  bscore/bstarrayalg.inl:471
namespace ns_Shuffle_unsigned_int_BSScrapArrayAllocator {
namespace BSRandom {
    uint32_t UnsignedInt(uint32_t max);
}

struct Array18 {
    uint64_t pad00;
    uint32_t* data;
    uint64_t pad10;
    uint32_t size;
};

extern "C" void Shuffle_unsigned_int_BSScrapArrayAllocator(Array18* arArray) {
    if (arArray->size > 1) {
        for (uint32_t i = arArray->size - 1; i > 0; --i) {
            uint32_t j = BSRandom::UnsignedInt(i + 1);
            uint32_t* a = &arArray->data[i];
            uint32_t* b = &arArray->data[j];
            uint32_t tmp = *a;
            *a = *b;
            *b = tmp;
        }
    }
}
}   // namespace ns_Shuffle_unsigned_int_BSScrapArrayAllocator

// @f4 0x1400139c0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedurePlayIdle {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSProcedurePlayIdle;
// vtable of AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSProcedurePlayIdle;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IProcedure
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSProcedurePlayIdle(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSProcedurePlayIdle;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IProcedure()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_BGSProcedurePlayIdle;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedurePlayIdle

// @f4 0x140013a10  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedurePlayIdle {
class BSFixedString;
struct ProcedureFactoryTable;

struct PlayIdleFactory
{
    const void* dispatch;
};

struct ProcedureFactoryManager
{
    void* dispatch;

    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const uint8_t AutoRegisterFactory_vftable_BGSProcedurePlayIdle[];

ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(ProcedureFactoryTable* registry, const BSFixedString& name,
    PlayIdleFactory* const* factory);

PlayIdleFactory* AutoRegisterFactory_ctor_BGSProcedurePlayIdle(PlayIdleFactory* factory, const BSFixedString& aIdentifier)
{
    factory->dispatch = AutoRegisterFactory_vftable_BGSProcedurePlayIdle;
    PlayIdleFactory* entry = factory;
    ProcedureFactoryManager* manager = BSTSingletonImplicit_QInstance_IProcedure();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(manager->Table(), aIdentifier, &entry);
    return factory;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedurePlayIdle

// @f4 0x140013a70
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedurePlayIdleParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_ctor

// @f4 0x140013ad0  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_unsigned_int_ctor_BGSProcedurePlayIdle {
void BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BGSProcedurePlayIdle(void* object);

void* BSScrapArray_unsigned_int_ctor_BGSProcedurePlayIdle(void* object)
{
    BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BGSProcedurePlayIdle(object);
    return object;
}
}   // namespace ns_BSScrapArray_unsigned_int_ctor_BGSProcedurePlayIdle

// @f4 0x140013af0  bscore/BSTArray.inl:72
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BGSProcedurePlayIdle {
struct ScrapUInt32Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

extern "C" {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base,
                   BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t itemSize);
}

ScrapUInt32Array* BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BGSProcedurePlayIdle(ScrapUInt32Array* self,
                               uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    self->allocator.heap = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);

    self->base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&self->allocator);
    if (BSTArrayBase_InitialReserve(&self->base, allocator,
                     aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, sizeof(uint32_t)) && aiInitialSize) {
        self->base.size = aiInitialSize;
    }

    return self;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BGSProcedurePlayIdle

// @f4 0x140013bc0  shared/misc/BGSActionData.h:121
namespace ns_ActionOutput_ctor {
extern "C" void BSFixedString_ctor(void *obj);

// src: reasoned name - constructs the two leading sub-objects and zeroes the trailing count/pointer fields.
struct ObjStub
{
    void *member0;
    void *member8;
    unsigned int field10;
    void *field18;
    void *field20;
    unsigned int field28;

    void *InitializeMembers();
};

void *ObjStub::InitializeMembers()
{
    BSFixedString_ctor(this);
    BSFixedString_ctor(&this->member8);
    this->field10 = 0;
    this->field18 = 0;
    this->field20 = 0;
    this->field28 = 0;
    return this;
}
}   // namespace ns_ActionOutput_ctor

// @f4 0x140013ce0  shared/ai/BGSProcedurePlayIdle.h:55
namespace ns_BGSProcedurePlayIdle_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedurePlayIdle)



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
class BGSProcedurePlayIdle : public BGSProcedureBase
{
public:
    BGSProcedurePlayIdle();
};

BGSProcedurePlayIdle::BGSProcedurePlayIdle()
{
}
}   // namespace ns_BGSProcedurePlayIdle_ctor

// @f4 0x140013d50  game/ai/TESActionData.h:27
namespace ns_TESActionData_ctor_ActionInput {
class BGSAction;
class TESObjectREFR;
// addr: 0x140013d50
// src: reasoned constructor sequence with a staged subobject address

struct Sub { uint64_t data; };

struct TESActionData {
    void* vtable;
    uint64_t f08, f10, f18, f20;
    Sub sub28;
    Sub sub30;
    int f38;
    void* f40;
    void* f48;
    int f50;
    int f54;
    int f58;
};

extern void ActionInput_ctor(void*, void*, void*, void*, void*, int);
extern void BSFixedString_ctor(void*);
extern void* TESActionData_vftable[];

TESActionData* TESActionData_ctor_ActionInput(TESActionData* self, void* aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, int aActionData) {
    void* arr[1];
    arr[0] = (void*)((char*)self + 0x28);
    ActionInput_ctor(self, aePriority, apRef, apAction, apTargetRef, aActionData);
    BSFixedString_ctor(arr[0]);
    BSFixedString_ctor(&self->sub30);
    self->f38 = 0;
    self->f40 = 0;
    self->f48 = 0;
    self->f50 = 0;
    self->f58 = 0;
    self->vtable = TESActionData_vftable;
    return self;
}
}   // namespace ns_TESActionData_ctor_ActionInput

// @f4 0x140013e10
namespace ns_BSScrapArray_unsigned_int_dtor {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_unsigned_int_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void UintArrayScrap::BSScrapArray_unsigned_int_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_unsigned_int_dtor

// @f4 0x140013e40  bscore/BSTArray.inl:155
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_dtor {
struct Holder
{
    uint8_t unknown000[0x8];
    void* resource;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void BSScrapArrayAllocator_Deallocate(Holder* holder);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_unsigned_int_BSScrapArrayAllocator_dtor(Holder* holder)
{
    if (holder->resource != NULL)
    {
        BSScrapArrayAllocator_Deallocate(holder);
        holder->value = 0;
    }
    BSTArrayBase_dtor(&holder->value);
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x140013eb0
namespace ns_ActionOutput_dtor {
void BSFixedString_dtor(void* object);

struct ActionOutput
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void ActionOutput_dtor(ActionOutput* object)
{
    BSFixedString_dtor(&object->unknown008);
    BSFixedString_dtor(object);
}
}   // namespace ns_ActionOutput_dtor

// @f4 0x140013f30
namespace ns_TESActionData_dtor {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString() throw();

    unsigned char m_pad_0000[8];
};


class ActionOutput
{
public:
    BSFixedString m_first;                                  // +0x00
    BSFixedString m_second;                                 // +0x08
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    virtual ~BGSActionData()
    {
    }

    unsigned char m_pad_0038[0x58 - 0x38];                  // +0x38
    unsigned int uiFlags;                                   // +0x58
};

namespace TESActionData_dtor
{
// src: PC_PDB_2019 0x140013f30
class TESActionData : public BGSActionData
{
public:
    ~TESActionData();
};

TESActionData::~TESActionData()
{
}
}
}   // namespace ns_TESActionData_dtor

// @f4 0x140013fd0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedurePlayIdle {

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
//   AutoRegisterCreator<BGSProcedurePlayIdle, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedurePlayIdle_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedurePlayIdle

// @f4 0x140014020
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedurePlayIdle {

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
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedurePlayIdle

// @f4 0x140014070
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataTargetSelector {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPackageDataTypeCheck_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataTargetSelector(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPackageDataTypeCheck_vftable;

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
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSPackageDataTargetSelector

// @f4 0x1400140c0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedurePlayIdleParamTypes {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSProcedureTyped_scalar_deleting_dtor_kProcedurePlayIdleParamTypes(void* object, uint32_t flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedurePlayIdleParamTypes

// @f4 0x140014120
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedurePlayIdleExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedurePlayIdleExecState(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedurePlayIdleExecState

// @f4 0x140014170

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

// src: RTTI (BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedurePlayIdle_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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

// @f4 0x1400141c0
namespace ns_BSTEventSink_TESPickNewIdleEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_TESPickNewIdleEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_TESPickNewIdleEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_TESPickNewIdleEvent_vftable;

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
}   // namespace ns_BSTEventSink_TESPickNewIdleEvent_scalar_deleting_dtor

// @f4 0x140014290
namespace ns_BGSProcedurePlayIdle_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedurePlayIdle, vtable slot 0 is its scalar deleting destructor)
class BGSProcedurePlayIdle
{
public:
	virtual ~BGSProcedurePlayIdle() { BGSProcedureBase_dtor(this); }

	void* BGSProcedurePlayIdle_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedurePlayIdle::BGSProcedurePlayIdle_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedurePlayIdle::~BGSProcedurePlayIdle();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedurePlayIdle_scalar_deleting_dtor

// @f4 0x1400142f0
namespace ns_BGSProcedurePlayIdleExecState_scalar_deleting_dtor {
struct TESPickNewIdleEvent {};
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
extern char BGSProcedurePlayIdleExecState_vftable_BSTEventSink;
void TESObjectREFR_Events_UnregisterForPickNewIdleEvent(void* a);

void* BGSProcedurePlayIdleExecState_scalar_deleting_dtor(void* self, uint32_t flags)
{
    ((BGSProcedurePlayIdleExecState*)self)->BGSProcedurePlayIdleExecState::BGSProcedurePlayIdleExecState();
    *(void**)((char*)self + 8) = &BGSProcedurePlayIdleExecState_vftable_BSTEventSink;
    TESObjectREFR_Events_UnregisterForPickNewIdleEvent((char*)self + 8);
    ((BSTEventSink<TESPickNewIdleEvent>*)((char*)self + 8))->BSTEventSink::BSTEventSink();
    ((IProcedureTreeExecState*)self)->IProcedureTreeExecState::IProcedureTreeExecState();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BGSProcedurePlayIdleExecState_scalar_deleting_dtor

// @f4 0x140014410  bscore/BSTArray.inl:1188
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Clear {
struct Object
{
    uint8_t unknown000[0x8];
    void* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);

void BSTArray_unsigned_int_BSScrapArrayAllocator_Clear(Object* object, bool abFreeMemory)
{
    if (object->data != NULL)
    {
        if (abFreeMemory)
        {
            BSScrapArrayAllocator_Deallocate(object);
        }
        object->count = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Clear

// @f4 0x140014450  shared/misc/BGSActionData.h:130
class C {
public:
    void* f0;
    void* f8;
    int f10;
    char pad14[4];
    void* f18;
    char pad20[8];
    int f28;
};
void BSFixedString_operator_assign(void* a, void* b);

void ActionOutput_CopyTo(C* src, C* dst)
{
    BSFixedString_operator_assign(dst, src);
    dst->f10 = src->f10;
    int t = src->f28;
    dst->f18 = src->f18;
    dst->f28 = t;
}

// @f4 0x140014490  shared/misc/BGSActionData.h:172
namespace ns_BGSActionData_CopyTo {
class TESIdleForm;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer { T* object; };
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& source);

private:
    BSStringPool::Entry* entry;
};

class ActionInput {
public:
    virtual ~ActionInput();

protected:
    void CopyTo(ActionInput& result) const;

private:
    enum ACTIONPRIORITY : unsigned int;
    struct Data { unsigned int value; };

    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    void CopyTo(ActionOutput& result) const
    {
        result.animEvent = animEvent;
        result.sequenceType = sequenceType;
        const unsigned int index = sequenceIndex;
        result.idleSequence = idleSequence;
        result.sequenceIndex = index;
    }

private:
    enum SequenceType : int;
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    void CopyTo(BGSActionData& result) const;
};

// src: PC_PDB_2019 0x140014490
void BGSActionData::CopyTo(BGSActionData& result) const
{
    ActionInput::CopyTo(result);
    ActionOutput::CopyTo(result);
}
}   // namespace ns_BGSActionData_CopyTo

// @f4 0x140014630  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_Destroy {
class BGSProcedurePlayIdle;

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure> {
    virtual ~BSTDerivedCreator();
    virtual BGSProcedurePlayIdle* Create();
    virtual void Destroy(IProcedure* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>::Destroy(IProcedure* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_Destroy

// @f4 0x140014650  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_unsigned_int_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x140014660  shared/misc/BGSActionData.h:163
// Always false (a trivial override).
bool BGSActionData_DoIt()
{
    return false;
}

// @f4 0x140014670  shared/misc/BGSActionData.h:65
namespace ns_ActionInput_GetActionQueue {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int ActionInput_GetActionQueue();
};

int BGSActionData::ActionInput_GetActionQueue() {
    return 0;
}
}   // namespace ns_ActionInput_GetActionQueue

// @f4 0x140014680  shared/misc/BGSActionData.h:64
// BGSActionData virtual slot 1: stub that returns zero.
int ActionInput_GetActorState()
{
    return 0;
}

// @f4 0x140014690  shared/misc/BGSActionData.h:66
// BGSActionData virtual slot 3: stub that returns zero.
int ActionInput_GetAnimationSequencer()
{
    return 0;
}

// @f4 0x1400146a0  gamebryo/corelibs/nimain/niflags.h:48
// NiTFlags_unsigned_int_Actor_GetBit: true if any mask bit is set in the flags dword.
// src: reasoned â€” test/setne pair is a bool bit test.
bool NiTFlags_unsigned_int_Actor_GetBit(int* self, int mask) { return (*self & mask) != 0; }

// @f4 0x1400146b0  game/ai/Actor.h:568
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unka0;
    unsigned int unka4;
    unsigned int unka8;
    unsigned int unkac;
    unsigned int unkb0;
    unsigned int unkb4;
    unsigned int unkb8;
    unsigned int unkbc;
    unsigned int unkc0;
    unsigned int unkc4;
    unsigned int unkc8;
    unsigned int unkcc;
    unsigned int unkd0;
    unsigned int unkd4;
    unsigned int unkd8;
    unsigned int unkdc;
    unsigned int unke0;
    unsigned int unke4;
    unsigned int unke8;
    unsigned int unkec;
    unsigned int unkf0;
    unsigned int unkf4;
    unsigned int unkf8;
    unsigned int unkfc;
    unsigned int unk100;
    unsigned int unk104;
    unsigned int unk108;
    unsigned int unk10c;
    unsigned int unk110;
    unsigned int unk114;
    unsigned int unk118;
    unsigned int unk11c;
    unsigned int unk120;
    unsigned int unk124;
    unsigned int unk128;
    unsigned int unk12c;
    unsigned int unk130;
    unsigned int unk134;
    unsigned int unk138;
    unsigned int unk13c;
    unsigned int unk140;
    unsigned int unk144;
    unsigned int unk148;
    unsigned int unk14c;
    unsigned int unk150;
    unsigned int unk154;
    unsigned int unk158;
    unsigned int unk15c;
    unsigned int unk160;
    unsigned int unk164;
    unsigned int unk168;
    unsigned int unk16c;
    unsigned int unk170;
    unsigned int unk174;
    unsigned int unk178;
    unsigned int unk17c;
    unsigned int unk180;
    unsigned int unk184;
    unsigned int unk188;
    unsigned int unk18c;
    unsigned int unk190;
    unsigned int unk194;
    unsigned int unk198;
    unsigned int unk19c;
    unsigned int unk1a0;
    unsigned int unk1a4;
    unsigned int unk1a8;
    unsigned int unk1ac;
    unsigned int unk1b0;
    unsigned int unk1b4;
    unsigned int unk1b8;
    unsigned int unk1bc;
    unsigned int unk1c0;
    unsigned int unk1c4;
    unsigned int unk1c8;
    unsigned int unk1cc;
    unsigned int unk1d0;
    unsigned int unk1d4;
    unsigned int unk1d8;
    unsigned int unk1dc;
    unsigned int unk1e0;
    unsigned int unk1e4;
    unsigned int unk1e8;
    unsigned int unk1ec;
    unsigned int unk1f0;
    unsigned int unk1f4;
    unsigned int unk1f8;
    unsigned int unk1fc;
    unsigned int unk200;
    unsigned int unk204;
    unsigned int unk208;
    unsigned int unk20c;
    unsigned int unk210;
    unsigned int unk214;
    unsigned int unk218;
    unsigned int unk21c;
    unsigned int unk220;
    unsigned int unk224;
    unsigned int unk228;
    unsigned int unk22c;
    unsigned int unk230;
    unsigned int unk234;
    unsigned int unk238;
    unsigned int unk23c;
    unsigned int unk240;
    unsigned int unk244;
    unsigned int unk248;
    unsigned int unk24c;
    unsigned int unk250;
    unsigned int unk254;
    unsigned int unk258;
    unsigned int unk25c;
    unsigned int unk260;
    unsigned int unk264;
    unsigned int unk268;
    unsigned int unk26c;
    unsigned int unk270;
    unsigned int unk274;
    unsigned int unk278;
    unsigned int unk27c;
    unsigned int unk280;
    unsigned int unk284;
    unsigned int unk288;
    unsigned int unk28c;
    unsigned int unk290;
    unsigned int unk294;
    unsigned int unk298;
    unsigned int unk29c;
    unsigned int unk2a0;
    unsigned int unk2a4;
    unsigned int unk2a8;
    unsigned int unk2ac;
    unsigned int unk2b0;
    unsigned int unk2b4;
    unsigned int unk2b8;
    unsigned int unk2bc;
    unsigned int unk2c0;
    unsigned int unk2c4;
    unsigned int unk2c8;
    unsigned int unk2cc;
    unsigned int unk2d0;
};
bool Actor_GetBit(const Record* record, unsigned int mask)
{
    return (record->unk2d0 & mask) != 0;
}

// @f4 0x1400146c0  shared/ai/IPackageData.h:148
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataTargetSelector {
// Shared type-check object for target-selector package data.
extern uint8_t kPackageDataTargetSelectorTypeName_2[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckTargetSelector {
    virtual void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataTargetSelector();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetSelector::BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataTargetSelector()
{
    return kPackageDataTargetSelectorTypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSPackageDataTargetSelector

// @f4 0x1400146d0  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedurePlayIdleParamTypes {
struct ByteEntry
{
    uint8_t value;
    uint8_t pad[23];
};

extern "C" ByteEntry kProcedurePlayIdleParamTypes_0_bRequired[];

class ByteTable
{
public:
    uint8_t BGSProcedureTyped_GetParamRequired_kProcedurePlayIdleParamTypes(uint32_t index);
};

uint8_t ByteTable::BGSProcedureTyped_GetParamRequired_kProcedurePlayIdleParamTypes(uint32_t iparamIndex)
{
    return kProcedurePlayIdleParamTypes_0_bRequired[iparamIndex].value;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedurePlayIdleParamTypes

// @f4 0x1400146f0  game/ai/Actor.h:757
struct Actor {
    char m_pad_0x0[0x2d0];
    unsigned m_uFlags;
    unsigned GetShouldRotateToTrack();
};

unsigned Actor::GetShouldRotateToTrack() { return (m_uFlags >> 22) & 1; }

// @f4 0x140014700  shared/ai/IPackageData.h:143
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataTargetSelector {
// Shared type-check object for target-selector package data.
extern uint8_t kPackageDataTargetSelectorTypeName_2[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckTargetSelector {
    virtual void* BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataTargetSelector();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetSelector::BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataTargetSelector()
{
    return kPackageDataTargetSelectorTypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSPackageDataTargetSelector

// @f4 0x140014710  gamebryo/corelibs/nimain/NiAVObject.inl:327
struct UnkObject {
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
    uint8_t unk70;
};

void* NiAVObject_GetWorldRotate(UnkObject* self) {
    return &self->unk70;
}

// @f4 0x140014720  gamebryo/corelibs/nimain/NiAVObject.inl:318
// Returns the address of the object's field at offset 0xa0.
// src: reasoned name from the returned address offset
unsigned char* NiAVObject_GetWorldTranslate(unsigned char* object)
{
    return object + 0xa0;
}

// @f4 0x140014730  bscore/BSTArray.inl:1486
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_InitialReserve {
void BSTArrayBase_InitialReserve(void* a, void* b, uint32_t c, uint32_t d);

void BSTArray_unsigned_int_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    BSTArrayBase_InitialReserve((char*)self + 0x18, &f, aiReserveSize, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_InitialReserve

// @f4 0x140014770  bscore/BSTArray.inl:1495
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_InitialSetup {
class ScrapHeap;        // src: PDB 1.10.155

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<unsigned int, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct UIntScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<unsigned int, BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool BSTArray_unsigned_int_BSScrapArrayAllocator_InitialSetup(UIntScrapArray* this_, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    BSTArrayBase* base = &this_->base;
    unsigned int initial = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;
    base->size = 0;
    ScrapAllocatorFunctor functor;
    functor.pAllocator = &this_->allocator;
    functor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    bool result = BSTArrayBase_InitialReserve(base, &functor, aiInitialSize, 4);
    if (result && initial != 0)
        base->size = initial;
    return result;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_InitialSetup

// @f4 0x140014820  shared/ai/BGSProcedure.h:342
extern void* kProcedurePlayIdleParamTypes_2[];

void* BGSProcedureTyped_QExpectedParamName_kProcedurePlayIdleParamTypes(unsigned int, unsigned int index)
{
    return kProcedurePlayIdleParamTypes_2[(uint64_t)index * 3];
}

// @f4 0x140014840  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedurePlayIdleParamTypes {
extern void* kProcedurePlayIdleParamTypes_0_pTypeCheck[];

void* BGSProcedureTyped_QExpectedParamType_kProcedurePlayIdleParamTypes(unsigned int, unsigned int iparamIndex)
{
    return kProcedurePlayIdleParamTypes_0_pTypeCheck[(uint64_t)iparamIndex * 3];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedurePlayIdleParamTypes

// @f4 0x140014860  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedurePlayIdleParamTypes {
struct IPackageDataTypeCheck
{
    virtual void first() = 0;
    virtual void second() = 0;
};

extern IPackageDataTypeCheck* kProcedurePlayIdleParamTypes_0_pTypeCheck[];

void BGSProcedureTyped_QExpectedParamTypeName_kProcedurePlayIdleParamTypes(unsigned int, unsigned int iparamIndex)
{
    kProcedurePlayIdleParamTypes_0_pTypeCheck[(uint64_t)iparamIndex * 3]->second();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedurePlayIdleParamTypes

// @f4 0x140014880  shared/ai/IPackageData.h:153
namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataTargetSelector {
// src: RTTI vtable ??_7?$BGSPackageDataTypeCheck@VBGSPackageDataTargetSelector@@V1@@@6B@
class BGSPackageDataTargetSelector {};
template<class A, class B> class BGSPackageDataTypeCheck { public: virtual void f() {} };
typedef BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector> T;
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector;
extern char atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
extern T BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
void atexit_atonexit(void* a);

void* BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataTargetSelector()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector.BGSPackageDataTypeCheck::BGSPackageDataTypeCheck();
        atexit_atonexit(&atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
}
}   // namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSPackageDataTargetSelector

// @f4 0x140014900  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedurePlayIdleParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_QType

// @f4 0x140014910  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedurePlayIdleExecState_IProcedureTreeExecState_QType {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState;

class BGSProcedurePlayIdleExecState;
class IProcedureTreeExecState;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState> {
public:
    virtual const void* QType() const;
};

const void* BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>::QType() const
{
    return &BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedurePlayIdleExecState_IProcedureTreeExecState_QType

// @f4 0x140014920  shared/ai/BGSNamedPackageData.h:554
namespace ns_BGSPackageDataPointerTemplate_QTypeS_IPackageData {
extern uint8_t kPackageDataTargetSelectorTypeName_2[];

// Returns the address of a static object.
void* BGSPackageDataPointerTemplate_QTypeS_IPackageData()
{
    return kPackageDataTargetSelectorTypeName_2;
}
}   // namespace ns_BGSPackageDataPointerTemplate_QTypeS_IPackageData

// @f4 0x140014930  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_QTypeS {
extern uint8_t BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes[];

// Returns the address of a static object.
void* BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_QTypeS

// @f4 0x140014940  bscore/BSRandom.h:71
namespace ns_RandomUnsignedInt_BGSProcedurePlayIdle {
namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int aiMax);
}

// src: PC_PDB_2019 0x140014940
unsigned int RandomUnsignedInt(unsigned int aiMax)
{
    return BSRandom::UnsignedInt(aiMax);
}
}   // namespace ns_RandomUnsignedInt_BGSProcedurePlayIdle

// @f4 0x140014950  shared/misc/BGSActionData.h:111
struct DwordSlot {                    // Q5 debt
    char pad0000[0x10];
    unsigned int value;               // 0x10
};

// Stores the caller's word into the slot.
void ActionOutput_SetResult(DwordSlot* slot, unsigned int value)
{
    slot->value = value;
}

// @f4 0x140014960  shared/misc/BGSActionData.h:126
// Unknown object type: stores two fields, one 64-bit value at 0x18 and one 32-bit value at 0x28.
void ActionOutput_SetSequence(void *obj, uint64_t value18, uint32_t value28)
{
    *(uint64_t *)&((fields::ActionOutput *)obj)->pSequence = value18;
    ((fields::ActionOutput *)obj)->uiSequenceIndex = value28;
}

// @f4 0x140014970  bscore/BSTArray.inl:1300
struct ElementList
{
    char pad[8];
    uint32_t* elements;
};

void BSTArray_unsigned_int_BSScrapArrayAllocator_Swap(ElementList* self, uint32_t left, uint32_t right)
{
    uint32_t* elements = self->elements;
    uint32_t* leftSlot = &elements[left];
    uint32_t* rightSlot = &elements[right];
    uint32_t value = *leftSlot;
    *leftSlot = *rightSlot;
    *rightSlot = value;
}

// @f4 0x140014990  bscore/BSTArray.inl:1272
void BSTArrayInternal_SwapItems_unsigned_int_4_Swap(int* apA, int* apB)
{
	int iTmp = *apA;
	*apA = *apB;
	*apB = iTmp;
}

// @f4 0x1400149a0  bscore/BSTArray.inl:286
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_begin {
struct Descriptor
{
    char pad0[8];
    void* value;
    char pad1[8];
    uint32_t count;
};

void** BSTArray_unsigned_int_BSScrapArrayAllocator_begin(Descriptor* self, void** out)
{
    if (self->count == 0)
    {
        *out = nullptr;
        return out;
    }
    *out = self->value;
    return out;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_begin

// @f4 0x1400149c0  bscore/BSTArray.inl:308
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_end {
struct Descriptor
{
    char pad0[8];
    void* value;
    char pad1[8];
    uint32_t count;
};

void** BSTArray_unsigned_int_BSScrapArrayAllocator_end(Descriptor* self, void** out)
{
    uint32_t count = self->count;
    if (count == 0)
    {
        *out = nullptr;
        return out;
    }
    *out = (char*)self->value + (uint64_t)count * 4;
    return out;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_end

// @f4 0x1429a06c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle

// @f4 0x1429a06f0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedurePlayIdle(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429a0700  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePlayIdle {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePlayIdle();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePlayIdle()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePlayIdle

// @f4 0x1429a0710  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePlayIdle {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePlayIdle();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePlayIdle()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePlayIdle

// @f4 0x1429a0720  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePlayIdle {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePlayIdle();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePlayIdle()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePlayIdle

// @f4 0x1429a0730  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePlayIdle {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePlayIdle();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePlayIdle()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePlayIdle

// @f4 0x1429a0740  shared/ai/BGSProcedure.h:361
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePlayIdle();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePlayIdle);
}

// @f4 0x1429a0760  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSProcedurePlayIdle();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSProcedurePlayIdle

// @f4 0x1429a0780  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle

// @f4 0x1429a07a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSProcedurePlayIdle

// @f4 0x1429a07c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeProcedure;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePlayIdle

// @f4 0x1429a07e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x1429a0800  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePlayIdle

// @f4 0x1429a0820  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x1429a0840  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePlayIdle

// @f4 0x1429a0860  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePlayIdle

// @f4 0x1429a0880  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePlayIdle

// @f4 0x1429a08a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x1429a08c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePlayIdle {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePlayIdle();
extern uint64_t BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePlayIdle() {
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePlayIdle);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePlayIdle

// @f4 0x1429a08e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedurePlayIdle {
extern float DEG_1_BGSProcedurePlayIdle;
extern float DEG_15_BGSProcedurePlayIdle;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcedurePlayIdle()
{
    DEG_15_BGSProcedurePlayIdle = DEG_1_BGSProcedurePlayIdle * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSProcedurePlayIdle

// @f4 0x1429a0900  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedurePlayIdle {
extern float DEG_TO_RAD_BGSProcedurePlayIdle;
extern float DEG_1_BGSProcedurePlayIdle;

void init_DEG_1_BGSProcedurePlayIdle()
{
    DEG_1_BGSProcedurePlayIdle = DEG_TO_RAD_BGSProcedurePlayIdle;
}
}   // namespace ns_init_DEG_1_BGSProcedurePlayIdle

// @f4 0x1429a0920  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedurePlayIdle[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedurePlayIdle()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedurePlayIdle, 0);
}

// @f4 0x1429a0930  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSProcedurePlayIdle;
extern float fBS2HkScaleSC_BGSProcedurePlayIdle;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedurePlayIdle()
{
    fBS2HkScaleSC_BGSProcedurePlayIdle = 1.0f / fHk2BSScaleSC_BGSProcedurePlayIdle;
}

// @f4 0x1429a0950  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePlayIdle {
extern float DEG_15_BGSProcedurePlayIdle;
extern float fMaxAngleToConsiderForwardC_BGSProcedurePlayIdle;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePlayIdle()
{
    fMaxAngleToConsiderForwardC_BGSProcedurePlayIdle = DEG_15_BGSProcedurePlayIdle;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePlayIdle

// @f4 0x1429a0970  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePlayIdle {
extern float DEG_15_BGSProcedurePlayIdle;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePlayIdle;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePlayIdle()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePlayIdle = DEG_15_BGSProcedurePlayIdle;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePlayIdle

// @f4 0x1429a0990  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedurePlayIdle {
extern float DEG_1_BGSProcedurePlayIdle;
extern float fSmallAngleS_BGSProcedurePlayIdle;

void init_Movement_Constants_fSmallAngleS_BGSProcedurePlayIdle()
{
    fSmallAngleS_BGSProcedurePlayIdle = DEG_1_BGSProcedurePlayIdle;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedurePlayIdle

// @f4 0x1429a09b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedurePlayIdle {
extern float DEG_1_BGSProcedurePlayIdle;
extern float fSmallAngleSpeedS_BGSProcedurePlayIdle;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedurePlayIdle()
{
    fSmallAngleSpeedS_BGSProcedurePlayIdle = DEG_1_BGSProcedurePlayIdle;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedurePlayIdle

// @f4 0x1429a09d0  shared/ai/BGSProcedurePlayIdle.cpp:64
namespace ns_init_kProcedurePlayIdleParamTypes {
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector;
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector[];
extern unsigned char kProcedurePlayIdleParamTypes_0_bRequired;
extern void* kProcedurePlayIdleParamTypes_0_pTypeCheck;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector();

void* init_kProcedurePlayIdleParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector | 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector = BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector);
    }
    kProcedurePlayIdleParamTypes_0_bRequired = 0;
    kProcedurePlayIdleParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
}
}   // namespace ns_init_kProcedurePlayIdleParamTypes

// @f4 0x1429a0a20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedurePlayIdle {
extern "C" float fBS2HkScaleSC_BGSProcedurePlayIdle;
extern "C" float vBS2HkScaleSC_BGSProcedurePlayIdle;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSProcedurePlayIdle;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSProcedurePlayIdle;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSProcedurePlayIdle()
{
    float v = fBS2HkScaleSC_BGSProcedurePlayIdle;
    vBS2HkScaleSC_BGSProcedurePlayIdle = v;
    vBS2HkScaleSC_m128_f32_1_BGSProcedurePlayIdle = v;
    vBS2HkScaleSC_m128_f32_2_BGSProcedurePlayIdle = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedurePlayIdle

// @f4 0x1429a0a50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedurePlayIdle {
extern "C" float fHk2BSScaleSC_BGSProcedurePlayIdle;
extern "C" float vHk2BSScaleSC_BGSProcedurePlayIdle;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSProcedurePlayIdle;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSProcedurePlayIdle;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSProcedurePlayIdle()
{
    float v = fHk2BSScaleSC_BGSProcedurePlayIdle;
    vHk2BSScaleSC_BGSProcedurePlayIdle = v;
    vHk2BSScaleSC_m128_f32_1_BGSProcedurePlayIdle = v;
    vHk2BSScaleSC_m128_f32_2_BGSProcedurePlayIdle = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedurePlayIdle

// @f4 0x142b51a30
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle {
// Reference-counted object: virtual slots, then a 32-bit count.
struct NiRefObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long m_uiRefCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    NiRefObject* object;
    uint64_t field_8;
};

extern CountedEntry BSTSingletonSDMBase_pinstanceS_Pathing;

// Walks the table backwards from its end, releasing each object reference.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle() {
    int index = 0x1fffff;
    CountedEntry* cursor = &BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; index >= 0; --index) {
        --cursor;
        NiRefObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->m_uiRefCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePlayIdle

// @f4 0x142b51a90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePlayIdle {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePlayIdle()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePlayIdle

// @f4 0x142b51aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePlayIdle {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePlayIdle()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePlayIdle

// @f4 0x142b51ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePlayIdle {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePlayIdle()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePlayIdle

// @f4 0x142b51ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePlayIdle {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePlayIdle()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePlayIdle

// @f4 0x142b51ad0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePlayIdle

// @f4 0x142b51ae0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePlayIdleParamTypes_BGSProcedurePlayIdle

// @f4 0x142b51af0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePlayIdle

// @f4 0x142b51b00
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePlayIdleExecState_BGSProcedurePlayIdle

// @f4 0x142b51b10
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }

// @f4 0x142b51b20
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x142b51b30
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePlayIdle

// @f4 0x142b51b40
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x142b51b50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePlayIdle

// @f4 0x142b51b60
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePlayIdle

// @f4 0x142b51b70
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePlayIdle

// @f4 0x142b51b80
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePlayIdle

// @f4 0x142b51b90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePlayIdle {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePlayIdle() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePlayIdle

// @f4 0x142b51ba0
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;

void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector()
{
    BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector

// @f4 0x142b51bb0
namespace ns_atexit_BGSProcedurePlayIdle_InitSDM_autoRegBGSProcedurePlayIdle {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedurePlayIdle;

void atexit_BGSProcedurePlayIdle_InitSDM_autoRegBGSProcedurePlayIdle()
{
    autoRegBGSProcedurePlayIdle = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedurePlayIdle_InitSDM_autoRegBGSProcedurePlayIdle
