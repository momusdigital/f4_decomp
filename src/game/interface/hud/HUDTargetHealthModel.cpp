// Functions of game/interface/hud/HUDTargetHealthModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <atomic>
#include <type_traits>
#include <stdlib.h>
#include "TESForm.h"
#include "shared/HeldLazyCache.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/BSTValueEvent.h"
#include "BSTEventSink.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/Sink.h"
#include "types/HUDEnemyHealthDisplayData.h"
#include "types/VATSForcedEnemyHealthPercentEvent.h"
#include "types/BGSScene.h"
#include "types/HUDEnemyHealthDisplayEvent.h"
#include "enums/EnemyHealthTargetType.h"

// @f4 0x140ad99d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDTargetHealthModel_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDTargetHealthModel_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_3917b636_operator_call

// @f4 0x140ad9a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDTargetHealthModel_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDTargetHealthModel_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDTargetHealthModel_lambda_4b841932_operator_call

// @f4 0x140ad9a90  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int HUDTargetHealthModel_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140ad9af0  bsmain/Setting.h:728
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t HUDTargetHealthModel_lambda_8070c6ed_operator_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}

// @f4 0x140ada630  game/interface/hud/HUDTargetHealthModel.cpp:100
namespace ns_HUDTargetHealthModel_lambda_ab606b13_operator_call {
// src: PC_PDB_2019 0x140ada630

template <class T>
struct BSTOptional {
    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }

    T m_value;
    bool m_hasValue;
};

struct Out {
    Out(const BSTOptional<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
};

struct Target {
    uint64_t m_unk00;
    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
    BSSpinLock m_lock;
};

class Host {
public:
    Out ReadAndClear();
    Target* m_target;
};

Out Host::ReadAndClear() {
    Target* t = m_target;
    BSAutoLock<BSSpinLock> guard(t->m_lock);
    Out out(t->m_opt);
    out.m_dirty = t->m_dirty;
    t->m_dirty = false;
    return out;
}
}   // namespace ns_HUDTargetHealthModel_lambda_ab606b13_operator_call

// @f4 0x140ada6e0  game/interface/hud/HUDTargetHealthModel.cpp:101
namespace ns_HUDTargetHealthModel_lambda_07c84d5f_operator_call {
uint64_t BSTCachedCalculation_lambda_ab606b13_operator_call(uint64_t);

uint8_t HUDTargetHealthModel_lambda_07c84d5f_operator_call(int64_t *self)

{

  int64_t value1;

  if (*(int *)(*self + 0xa0) == 0) {

    value1 = BSTCachedCalculation_lambda_ab606b13_operator_call((uint64_t)(self[1]));

    if (*(char *)(value1 + 8) != '\0') {

      value1 = BSTCachedCalculation_lambda_ab606b13_operator_call((uint64_t)(self[1]));

      if (*(char *)(value1 + 4) == '\0') {

        return static_cast<uint8_t>(1);

      }

    }

  }

  return static_cast<uint8_t>(0);

}
}   // namespace ns_HUDTargetHealthModel_lambda_07c84d5f_operator_call

// @f4 0x140ada740  game/interface/hud/HUDTargetHealthModel.cpp:103
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct FlagByte {
    uint8_t byte;
    FlagByte& operator=(uint8_t v) { byte = v; return *this; }
};

struct OutputData {
    uint32_t value;
    FlagByte valid;
};


uint32_t * HUDTargetHealthModel_lambda_b43d9181_operator_call(int64_t *argument1,uint32_t *argument2)
{
  uint32_t *value1;
  int64_t value2;
  OutputData *out = (OutputData *)argument2;

  value2 = *argument1;
  value1 = (uint32_t *)(value2 + 0x34);
  SpinLockGuard guard((BSSpinLock *)(value1));
  out->valid = 0;
  if (*(char *)(value2 + 0x2c) != '\0') {
    out->value = *(uint32_t *)(value2 + 0x28);
    out->valid = 1;
  }
  *(uint8_t *)(argument2 + 2) = *(uint8_t *)(value2 + 0x30);
  *(uint8_t *)(value2 + 0x30) = 0;

  return argument2;
}

// @f4 0x140ada7e0  game/interface/hud/HUDTargetHealthModel.cpp:104
namespace ns_HUDTargetHealthModel_lambda_6660e3ce_operator_call {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x8.
struct LookupRecord {
    char unk00[0x8];
    uint8_t value;  // 8
};

LookupRecord* BSTCachedCalculation_lambda_b43d9181_operator_call(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x8 of the record found for
// the held key.
uint8_t HUDTargetHealthModel_lambda_6660e3ce_operator_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_lambda_b43d9181_operator_call(holder->key)->value;
}
}   // namespace ns_HUDTargetHealthModel_lambda_6660e3ce_operator_call

// @f4 0x140ada810  game/interface/hud/HUDTargetHealthModel.cpp:105
namespace ns_HUDTargetHealthModel_lambda_399cb6fa_operator_call {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the invalid handle

// src: reasoned name. A handle and whether it is valid.
struct FlaggedHandle {
    uint32_t handle;  // 00
    bool valid;       // 04
};

FlaggedHandle* BSTCachedCalculation_lambda_b43d9181_operator_call(void* source);  // the handle for the source

// src: reasoned name. Holds the source.
struct HandleSourceHolder {
    void* source;  // 00
};

// src: reasoned name (one instance of a condition template). Whether the source's handle is valid and not the
// invalid handle.
bool HUDTargetHealthModel_lambda_399cb6fa_operator_call(HandleSourceHolder* holder)
{
    return BSTCachedCalculation_lambda_b43d9181_operator_call(holder->source)->valid && BSTCachedCalculation_lambda_b43d9181_operator_call(holder->source)->handle != BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_HUDTargetHealthModel_lambda_399cb6fa_operator_call

// @f4 0x140ada870  game/interface/hud/HUDTargetHealthModel.cpp:106
namespace ns_HUDTargetHealthModel_lambda_e1ca7b0c_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object5* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object4
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    unsigned char m8; // +0x8
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

extern int BSUntypedPointerHandle_21_5_hNull;
Object4* BSTCachedCalculation_lambda_b43d9181_operator_call(void*);

bool HUDTargetHealthModel_lambda_e1ca7b0c_operator_call(Object* apArg1)
{
    Object3* value4;
    Object3* value;
    Object4* result;
    int value3;
    void* value11;
    Object5* value10;
    Object5* value5;
    Object4* result2;
    Object4* result3;
    if (apArg1->m0->ma0 == 1)
    {
        value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            value = apArg1->m8;
            result = BSTCachedCalculation_lambda_b43d9181_operator_call(apArg1->m8->m8);
            value->m0 = result->m8;
            if (value->m1 == 0)
            {
                value3 = result->m8;
                value->m1 = 1;
            }
            value4 = value;
        }
        value11 = value4;
        if (value4->m0 != 0)
        {
            value10 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                value5 = apArg1->m10;
                result2 = BSTCachedCalculation_lambda_b43d9181_operator_call(apArg1->m10->m8);
                unsigned char value9;
                if (result2->m4 != 0)
                {
                    result3 = BSTCachedCalculation_lambda_b43d9181_operator_call(value5->m8);
                    if (result3->m0 == BSUntypedPointerHandle_21_5_hNull)
                    {
                        goto L_71;
                    }
                    value9 = 1;
                }
                else
                {
                    L_71: ;
                    value9 = 0;
                }
                value5->m0 = value9;
                if (value5->m1 == 0)
                {
                    value5->m1 = 1;
                }
                value10 = value5;
            }
            if (value10->m0 == 0)
            {
                return true;
            }
            value11 = value10;
        }
    }
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_e1ca7b0c_operator_call

// @f4 0x140ada940  game/interface/hud/HUDTargetHealthModel.cpp:112
namespace ns_HUDTargetHealthModel_lambda_165293f3_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object6* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x9c];
    unsigned char m9c; // +0x9c
    uint8_t pad9d[0x3];
    int ma0; // +0xa0
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object5
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object6
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object7* m8; // +0x8
    void* m10; // +0x10
};

struct Object7
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object8
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    unsigned char m8; // +0x8
};

extern void* appTimer_uiLastTime;
Object8* BSTCachedCalculation_lambda_ab606b13_operator_call(void*);

bool HUDTargetHealthModel_lambda_165293f3_operator_call(Object* apArg1)
{
    Object3* value4;
    Object5* sub;
    Object3* value3;
    Object6* value7;
    Object6* value5;
    if (apArg1->m0->m9c != 0)
    {
        value4 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            sub = (Object5*)&apArg1->m8->m8->m80;
            unsigned char value2;
            if (sub->m10 != 0 && appTimer_uiLastTime >= sub->m8)
            {
                value2 = 1;
            }
            else
            {
                value2 = 0;
            }
            value3 = apArg1->m8;
            apArg1->m8->m0 = value2;
            value3->m1 = 1;
            value4 = value3;
        }
        if (value4->m0 == 0)
        {
            value7 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                value5 = apArg1->m10;
                unsigned char value6;
                if ((apArg1->m10->m8->ma0 == 0 && BSTCachedCalculation_lambda_ab606b13_operator_call(apArg1->m10->m10)->m8 != 0) && BSTCachedCalculation_lambda_ab606b13_operator_call(value5->m10)->m4 == 0)
                {
                    value6 = 1;
                }
                else
                {
                    value6 = 0;
                }
                value5->m0 = value6;
                if (value5->m1 == 0)
                {
                    value5->m1 = 1;
                }
                value7 = value5;
            }
            if (!(value7->m0 != 0 || apArg1->m0->ma0 == 2))
            {
                goto L_b9;
            }
        }
        return true;
    }
    L_b9: ;
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_165293f3_operator_call

// @f4 0x140adaa20  game/interface/hud/HUDTargetHealthModel.cpp:121
namespace ns_HUDTargetHealthModel_lambda_c5b5acc7_operator_call {
// HUDTargetHealthModel.cpp: reads the model's target health under the model's
// spin lock and copies it into the caller's result.
// src: PC_PDB_2019 0x140adaa20

struct HUDTargetHealthModel {
    uint8_t     pad0[0x48];
    uint32_t    health;          // 0x48
    bool        hasHealth;       // 0x4c
    uint8_t     pad4d[3];
    bool        pendingVisible;  // 0x50
    uint8_t     pad51[3];
    BSSpinLock  lock;            // 0x54
};

struct Closure {
    HUDTargetHealthModel* model;
};

struct TargetHealth {
    uint32_t      value;
    volatile bool valid;
    uint8_t       pad5[3];
    bool          visible;
};

TargetHealth* ReadTargetHealth(Closure* self, TargetHealth* out)
{
    BSSpinLock* lock = &self->model->lock;
    HUDTargetHealthModel* model = self->model;

    lock->Lock();
    out->valid = false;
    if (model->hasHealth) {
        out->value = model->health;
        out->valid = true;
    }
    out->visible = model->pendingVisible;
    model->pendingVisible = false;
    if (lock)
        lock->Unlock();
    return out;
}
}   // namespace ns_HUDTargetHealthModel_lambda_c5b5acc7_operator_call

// @f4 0x140adaac0  game/interface/hud/HUDTargetHealthModel.cpp:123
namespace ns_HUDTargetHealthModel_lambda_4df57953_operator_call {
class LookupGetterKey;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct LookupGetterRecord {
    uint32_t field;  // 0
};

LookupGetterRecord* BSTCachedCalculation_lambda_ab606b13_operator_call(LookupGetterKey* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter {
public:
    LookupGetterValue HUDTargetHealthModel_lambda_4df57953_operator_call();

    LookupGetterKey* key;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue LookupGetter::HUDTargetHealthModel_lambda_4df57953_operator_call()
{
    LookupGetterValue result;
    result.value = BSTCachedCalculation_lambda_ab606b13_operator_call(key)->field;
    return result;
}
}   // namespace ns_HUDTargetHealthModel_lambda_4df57953_operator_call

// @f4 0x140adab00  game/interface/hud/HUDTargetHealthModel.cpp:124
namespace ns_HUDTargetHealthModel_lambda_b540a6ac_operator_call {
class LookupGetterKey;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct LookupGetterRecord {
    uint32_t field;  // 0
};

LookupGetterRecord* BSTCachedCalculation_lambda_b43d9181_operator_call(LookupGetterKey* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter {
public:
    LookupGetterValue HUDTargetHealthModel_lambda_b540a6ac_operator_call();

    LookupGetterKey* key;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue LookupGetter::HUDTargetHealthModel_lambda_b540a6ac_operator_call()
{
    LookupGetterValue result;
    result.value = BSTCachedCalculation_lambda_b43d9181_operator_call(key)->field;
    return result;
}
}   // namespace ns_HUDTargetHealthModel_lambda_b540a6ac_operator_call

// @f4 0x140adab40  game/interface/hud/HUDTargetHealthModel.cpp:125
namespace ns_HUDTargetHealthModel_lambda_689881a7_operator_call {
class LookupGetterKey;

// src: reasoned name. The record the lookup returns; the getter reads its 32-bit field at +0x0.
struct LookupGetterRecord {
    uint32_t field;  // 0
};

LookupGetterRecord* BSTCachedCalculation_lambda_c5b5acc7_operator_call(LookupGetterKey* key);  // finds the record for the key

// src: reasoned name. The 32-bit value handed back.
struct LookupGetterValue {
    uint32_t value;
};

// src: reasoned name (the class exists only to make the target a member; one instance of a getter template).
class LookupGetter {
public:
    LookupGetterValue HUDTargetHealthModel_lambda_689881a7_operator_call();

    LookupGetterKey* key;  // 00
};

// Looks the key up and returns the record's field at +0x0.
LookupGetterValue LookupGetter::HUDTargetHealthModel_lambda_689881a7_operator_call()
{
    LookupGetterValue result;
    result.value = BSTCachedCalculation_lambda_c5b5acc7_operator_call(key)->field;
    return result;
}
}   // namespace ns_HUDTargetHealthModel_lambda_689881a7_operator_call

// @f4 0x140adab80  game/interface/hud/HUDTargetHealthModel.cpp:127
namespace ns_HUDTargetHealthModel_lambda_b6076428_operator_call {
extern "C" uint32_t* BSTCachedCalculation_lambda_ab606b13_operator_call(void* self);
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void* out);

struct HUDRolloverModel_lambda_18a986fe_operator_call_Struct
{
    uint32_t unk00;
    uint8_t unk04;
    uint64_t unk08;
};

extern "C" void* HUDTargetHealthModel_lambda_b6076428_operator_call(HUDRolloverModel_lambda_18a986fe_operator_call_Struct** self, void* out)
{
    HUDRolloverModel_lambda_18a986fe_operator_call_Struct* obj = *self;
    if (obj->unk04 == 0) {
        uint32_t* val = BSTCachedCalculation_lambda_ab606b13_operator_call((void*)obj->unk08);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        obj->unk00 = *val;
        if (obj->unk04 == 0) {
            obj->unk04 = 1;
        }
    }
    *(uint64_t*)out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(obj, out);
    return out;
}
}   // namespace ns_HUDTargetHealthModel_lambda_b6076428_operator_call

// @f4 0x140adabf0  game/interface/hud/HUDTargetHealthModel.cpp:128
namespace ns_HUDTargetHealthModel_lambda_773cb59d_operator_call {
struct TargetHandle
{
    uint32_t bits;
};

struct TargetSmartPtr
{
    void* ptr;
};

const TargetHandle& BSTCachedCalculation_lambda_b43d9181_operator_call(void* calculation);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const TargetHandle* handle, TargetSmartPtr& outPtr);

struct CachedTargetHandle
{
    TargetHandle handle;
    bool hasValue;
    void* sourceCalculation;
};

struct TargetHealthLambda
{
    CachedTargetHandle* cache;

    TargetSmartPtr& HUDTargetHealthModel_lambda_773cb59d_operator_call(TargetSmartPtr& outPtr);
};

// src: PC_PDB_2019 0x140adabf0
TargetSmartPtr& TargetHealthLambda::HUDTargetHealthModel_lambda_773cb59d_operator_call(TargetSmartPtr& outPtr)
{
    CachedTargetHandle* entry = cache;
    if (!entry->hasValue)
    {
        const TargetHandle& val = BSTCachedCalculation_lambda_b43d9181_operator_call(entry->sourceCalculation);
        if (entry->hasValue)
        {
            entry->handle = val;
        }
        else
        {
            entry->handle = val;
            entry->hasValue = true;
        }
    }

    TargetHandle resolvedHandle = entry->handle;
    outPtr.ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&resolvedHandle, outPtr);
    return outPtr;
}
}   // namespace ns_HUDTargetHealthModel_lambda_773cb59d_operator_call

// @f4 0x140adace0  game/interface/hud/HUDTargetHealthModel.cpp:131
namespace ns_HUDTargetHealthModel_lambda_26f1cecd_operator_call {
extern "C" void* BSTCachedCalculation_lambda_ab606b13_operator_call(void* self);
extern "C" void* BSTCachedCalculation_lambda_b6076428_operator_call(void* self);

struct HUDTargetHealthModel_lambda_26f1cecd_operator_call_Struct {
    void* unk00;
    void* unk08;
};

extern "C" bool HUDTargetHealthModel_lambda_26f1cecd_operator_call(HUDTargetHealthModel_lambda_26f1cecd_operator_call_Struct* self)
{
    void* a = BSTCachedCalculation_lambda_ab606b13_operator_call(self->unk00);
    if (*(reinterpret_cast<uint8_t*>(a) + 4) != 0) {
        void* b = BSTCachedCalculation_lambda_b6076428_operator_call(self->unk08);
        if (*reinterpret_cast<void**>(b) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_26f1cecd_operator_call

// @f4 0x140adad40  game/interface/hud/HUDTargetHealthModel.cpp:132
namespace ns_HUDTargetHealthModel_lambda_3d5bff63_operator_call {
extern "C" void* BSTCachedCalculation_lambda_b43d9181_operator_call(void* self);
extern "C" void* BSTCachedCalculation_lambda_773cb59d_operator_call(void* self);

struct HUDTargetHealthModel_lambda_26f1cecd_operator_call_Struct {
    void* unk00;
    void* unk08;
};

extern "C" bool HUDTargetHealthModel_lambda_3d5bff63_operator_call(HUDTargetHealthModel_lambda_26f1cecd_operator_call_Struct* self)
{
    void* a = BSTCachedCalculation_lambda_b43d9181_operator_call(self->unk00);
    if (*(reinterpret_cast<uint8_t*>(a) + 4) != 0) {
        void* b = BSTCachedCalculation_lambda_773cb59d_operator_call(self->unk08);
        if (*reinterpret_cast<void**>(b) != nullptr) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_3d5bff63_operator_call

// @f4 0x140adad90  game/interface/hud/HUDTargetHealthModel.cpp:134
namespace ns_HUDTargetHealthModel_lambda_aa5ded43_operator_call {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* BSTCachedCalculation_lambda_ba986178_operator_call(ChainKey* key);    // finds the link for the key
void* GetAsActor_TESForm(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* HUDTargetHealthModel_lambda_aa5ded43_operator_call(const ChainHolder* holder)
{
    return GetAsActor_TESForm(BSTCachedCalculation_lambda_ba986178_operator_call(holder->key)->target);
}
}   // namespace ns_HUDTargetHealthModel_lambda_aa5ded43_operator_call

// @f4 0x140adadc0  game/interface/hud/HUDTargetHealthModel.cpp:135
namespace ns_HUDTargetHealthModel_lambda_d13a8730_operator_call {
CachedObject** BSTCachedCalculation_lambda_ba986178_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_ba986178_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool HUDTargetHealthModel_lambda_d13a8730_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return GetCached(cache) != 0;
}
}   // namespace ns_HUDTargetHealthModel_lambda_d13a8730_operator_call

// @f4 0x140adae20  game/interface/hud/HUDTargetHealthModel.cpp:136
namespace ns_HUDTargetHealthModel_lambda_a6951061_operator_call {
CachedObject** BSTCachedCalculation_lambda_ba986178_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

struct FlagsView_2d0 {
    char unk[0x2d0];
    uint32_t flags;  // 2d0
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_ba986178_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
uint32_t HUDTargetHealthModel_lambda_a6951061_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_2d0*>(GetCached(cache))->flags >> 26) & 1;
}
}   // namespace ns_HUDTargetHealthModel_lambda_a6951061_operator_call

// @f4 0x140adaee0  game/interface/hud/HUDTargetHealthModel.cpp:138
namespace ns_HUDTargetHealthModel_lambda_026517e8_operator_call {
CachedObject** BSTCachedCalculation_lambda_ba986178_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_ba986178_operator_call(cache->source)));
    }
    return cache->value;
}

class LazyGlobalSource;
extern LazyGlobalSource* pPlayer_2;  // the object the second value comes from

void* PlayerCharacter_GetActorDoingPlayerCommand(LazyGlobalSource* owner);  // computes the second value

// src: reasoned name. A pointer computed on first use from the global owner.
struct GlobalLazyCache {
    void* value;          // 00
    bool present;         // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(GlobalLazyCache* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the global-sourced cache on first use and returns its value.
inline void* GetCached(GlobalLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2));
    }
    return cache->value;
}

// src: reasoned name. A functor comparing two lazily cached objects.
struct TwoLazyCaches {
    HeldLazyCache* first;     // 00
    GlobalLazyCache* second;  // 08
};

// src: reasoned name (one instance of a functor template). Whether both caches hold the same object.
bool HUDTargetHealthModel_lambda_026517e8_operator_call(TwoLazyCaches* functor)
{
    HeldLazyCache* first = functor->first;
    GetCached(first);
    return first->value == GetCached(functor->second);
}
}   // namespace ns_HUDTargetHealthModel_lambda_026517e8_operator_call

// @f4 0x140adaf70  game/interface/hud/HUDTargetHealthModel.cpp:139
namespace ns_HUDTargetHealthModel_lambda_6ad64a4d_operator_call {
CachedObject** BSTCachedCalculation_lambda_ba986178_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds
bool Actor_GetCanDoFavor(CachedObject* object, bool flag);  // the call

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_ba986178_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool HUDTargetHealthModel_lambda_6ad64a4d_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return Actor_GetCanDoFavor(GetCached(cache), true);
}
}   // namespace ns_HUDTargetHealthModel_lambda_6ad64a4d_operator_call

// @f4 0x140adafd0  game/interface/hud/HUDTargetHealthModel.cpp:140
namespace ns_HUDTargetHealthModel_lambda_bb52476c_operator_call {
CachedObject** BSTCachedCalculation_lambda_ba986178_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

struct FlagsView_130 {
    char unk[0x130];
    uint32_t flags;  // 130
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_ba986178_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool HUDTargetHealthModel_lambda_bb52476c_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return (reinterpret_cast<FlagsView_130*>(GetCached(cache))->flags & 0x1e0000) == 0xe0000;
}
}   // namespace ns_HUDTargetHealthModel_lambda_bb52476c_operator_call

// @f4 0x140adb050  game/interface/hud/HUDTargetHealthModel.cpp:143
namespace ns_HUDTargetHealthModel_lambda_0c5868dc_operator_call {
// The engine types this unit reads. The shared headers do not carry them yet.

struct CachedRef
{
    TESObjectREFR* m_ref;   // 0x00
};

struct Actor
{
    uint8_t  m_gap00[0x2D0];   // 0x0000
    uint32_t m_flags;          // 0x2D0

    bool GetCanDoFavor(bool a_wantToDoFavor) const;
};

extern bool HUDTargetHealthModel_lambda_026517e8_operator_call(const void* a_calc);
extern Actor* GetAsActor_TESForm(TESObjectREFR* a_ref);

struct SubjectCache;   // the memoised subject reference, computed out of line

extern CachedRef* BSTCachedCalculation_lambda_ba986178_operator_call(SubjectCache* a_cache);

// The storage the external first calculation reads.
struct FirstCalc
{
    const void* m_state;   // 0x00
};

// True when the external test passes; computed at most once.
struct FirstCache
{
    bool      m_value;      // 0x00
    bool      m_valid;      // 0x01
    uint8_t   m_gap02[6];   // 0x02
    FirstCalc m_calc;       // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = HUDTargetHealthModel_lambda_026517e8_operator_call(&m_calc);
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// The target actor, resolved at most once.
struct TargetActorCache
{
    Actor*        m_actor;      // 0x00
    bool          m_valid;      // 0x08
    uint8_t       m_gap09[7];   // 0x09
    SubjectCache* m_subject;    // 0x10

    __forceinline Actor*& operator()()
    {
        if (!m_valid)
        {
            m_actor = GetAsActor_TESForm(BSTCachedCalculation_lambda_ba986178_operator_call(m_subject)->m_ref);
            if (!m_valid)
                m_valid = true;
        }
        return m_actor;
    }
};

// True when the target carries the flag tested by bit 26; computed at most once.
struct TargetFlagCache
{
    bool              m_value;    // 0x00
    bool              m_valid;    // 0x01
    uint8_t           m_gap02[6]; // 0x02
    TargetActorCache* m_target;   // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = ((*m_target)()->m_flags >> 26) & 1;
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// True when the player may do a favour for the target; computed at most once.
struct TargetFavorCache
{
    bool              m_value;    // 0x00
    bool              m_valid;    // 0x01
    uint8_t           m_gap02[6]; // 0x02
    TargetActorCache* m_target;   // 0x08

    __forceinline bool& operator()()
    {
        if (!m_valid)
        {
            m_value = (*m_target)()->GetCanDoFavor(true);
            if (!m_valid)
                m_valid = true;
        }
        return m_value;
    }
};

// What the callback captured: the three memoised tests.
struct TargetTests
{
    FirstCache*       m_first;   // 0x00
    TargetFlagCache*  m_flag;    // 0x08
    TargetFavorCache* m_favor;   // 0x10
};

// src: PC_PDB_2019 0x140adb050
bool HUDTargetHealthModel_lambda_0c5868dc_operator_call(TargetTests* a_self)
{
    return (*a_self->m_first)() || (*a_self->m_flag)() || (*a_self->m_favor)();
}
}   // namespace ns_HUDTargetHealthModel_lambda_0c5868dc_operator_call

// @f4 0x140adb180  game/interface/hud/HUDTargetHealthModel.cpp:144
namespace ns_HUDTargetHealthModel_lambda_1dcd6e1e_operator_call {
// The lazily resolved first value.  src: reasoned name
struct LazyFirst
{
    uint8_t m_bValue;       // 0x00
    uint8_t m_bValid;       // 0x01
    uint8_t m_auUnk002[6];  // 0x02
    uint8_t m_kData[0x20];  // 0x08
};

// The inner record behind the second value.  src: reasoned name
struct InnerRecord
{
    void* m_pValue;         // 0x00
    uint8_t m_bValid;       // 0x08
    uint8_t m_auUnk009[7];  // 0x09
    void* m_pHandle;        // 0x10
};

// The lazily resolved second value.  src: reasoned name
struct LazySecond
{
    uint8_t m_bValue;       // 0x00
    uint8_t m_bValid;       // 0x01
    uint8_t m_auUnk002[6];  // 0x02
    InnerRecord* m_pInner;  // 0x08
};

// The object with the flags at 0x130.  src: reasoned name
struct FlaggedObject
{
    uint8_t m_auUnk000[0x130];
    uint32_t m_uiFlags;     // 0x130
};

// The owning object.  src: reasoned name
struct OwnerObject
{
    LazyFirst* m_pFirst;    // 0x00
    LazySecond* m_pSecond;  // 0x08
};

// Resolves the first lazy value.  src: reasoned name
extern "C" uint8_t HUDTargetHealthModel_lambda_0c5868dc_operator_call(void* pData);

// Resolves the inner handle.  src: reasoned name
extern "C" void** BSTCachedCalculation_lambda_ba986178_operator_call(void* pHandle);

// Resolves the flagged object.  src: reasoned name
extern "C" FlaggedObject* GetAsActor_TESForm(void* pValue);

// Tests both lazily resolved values.  src: reasoned name
bool HUDTargetHealthModel_lambda_1dcd6e1e_operator_call(OwnerObject* pOwner)
{
    LazyFirst* pFirst = pOwner->m_pFirst;
    if (!pFirst->m_bValid)
    {
        pFirst->m_bValue = HUDTargetHealthModel_lambda_0c5868dc_operator_call(pFirst->m_kData);
        if (!pFirst->m_bValid)
            pFirst->m_bValid = 1;
    }
    if (!pFirst->m_bValue)
        goto fail;

    LazySecond* pSecond = pOwner->m_pSecond;
    if (!pSecond->m_bValid)
    {
        InnerRecord* pInner = pSecond->m_pInner;
        if (!pInner->m_bValid)
        {
            pInner->m_pValue = GetAsActor_TESForm(*BSTCachedCalculation_lambda_ba986178_operator_call(pInner->m_pHandle));
            if (!pInner->m_bValid)
                pInner->m_bValid = 1;
        }

        FlaggedObject* pValue = (FlaggedObject*)pInner->m_pValue;
        pSecond->m_bValue = (pValue->m_uiFlags & 0x1E0000) == 0xE0000;
        if (!pSecond->m_bValid)
            pSecond->m_bValid = 1;
    }
    if (!pSecond->m_bValue)
        goto fail;
    return true;
fail:
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_1dcd6e1e_operator_call

// @f4 0x140adb250  game/interface/hud/HUDTargetHealthModel.cpp:145
namespace ns_HUDTargetHealthModel_lambda_0decbe5d_operator_call {
struct EventData
{
    uint8_t pad0[4];
    uint8_t valid;
};

struct BSTOptional_EventData
{
    EventData data;
};

struct TargetNode
{
    uint8_t pad0[0x1a];
    uint8_t kind;
};

struct TargetCache
{
    bool value;
    uint8_t initialized;
    uint8_t pad02[6];
    void* source;
};

struct LambdaContext
{
    void* sink;
    void* calculation;
    TargetCache* cache;
};

extern "C" BSTOptional_EventData* BSTCachedCalculation_lambda_c5b5acc7_operator_call(void* sink);
extern "C" void* BSTCachedCalculation_lambda_ba986178_operator_call(void* calculation);
extern "C" bool HUDTargetHealthModel_lambda_1dcd6e1e_operator_call(void* source);

// src: PC_PDB_2019 0x140adb250
bool lambda_0decbe5db9670466415220d42eed41b6_operator(LambdaContext* self)
{
    if (BSTCachedCalculation_lambda_c5b5acc7_operator_call(self->sink)->data.valid == 0)
        goto fail;

    if (*(void**)BSTCachedCalculation_lambda_ba986178_operator_call(self->calculation) == nullptr)
        goto fail;

    TargetNode* node = (TargetNode*)*(void**)BSTCachedCalculation_lambda_ba986178_operator_call(self->calculation);
    TargetNode* matched = node->kind == 0x41 ? node : nullptr;
    if (matched == nullptr)
        goto fail;

    TargetCache* cache = self->cache;
    if (cache->initialized == 0)
    {
        bool result = HUDTargetHealthModel_lambda_1dcd6e1e_operator_call(&cache->source);
        cache->value = result;
        if (cache->initialized == 0)
            cache->initialized = 1;
    }

    if (cache->value == 0)
        goto fail;

    return true;

fail:
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_0decbe5d_operator_call

// @f4 0x140adb300  game/interface/hud/HUDTargetHealthModel.cpp:148
namespace ns_HUDTargetHealthModel_lambda_80ecd673_operator_call {
struct UnkFlagResult
{
    uint32_t unk00;
    bool set;
};

struct UnkHandle
{
    void* ptr;
};

UnkFlagResult* BSTCachedCalculation_lambda_ab606b13_operator_call(void* object);
UnkHandle* BSTCachedCalculation_lambda_b6076428_operator_call(void* object);
UnkFlagResult* BSTCachedCalculation_lambda_b43d9181_operator_call(void* object);
UnkHandle* BSTCachedCalculation_lambda_773cb59d_operator_call(void* object);
UnkHandle* BSTCachedCalculation_lambda_ba986178_operator_call(void* object);
bool HUDTargetHealthModel_lambda_0decbe5d_operator_call(void* data);

// Lazily evaluated condition: computed on first query, then cached.
struct UnkConditionA
{
    bool value;
    bool evaluated;
    void* flagSource;
    void* handleSource;

    bool Evaluate() const
    {
        if (BSTCachedCalculation_lambda_ab606b13_operator_call(flagSource)->set && BSTCachedCalculation_lambda_b6076428_operator_call(handleSource)->ptr != 0)
            return true;
        return false;
    }

    bool Get()
    {
        if (!evaluated)
        {
            value = Evaluate();
            if (!evaluated)
                evaluated = true;
        }
        return value;
    }
};

struct UnkConditionB
{
    bool value;
    bool evaluated;
    void* flagSource;
    void* handleSource;

    bool Evaluate() const
    {
        if (BSTCachedCalculation_lambda_b43d9181_operator_call(flagSource)->set && BSTCachedCalculation_lambda_773cb59d_operator_call(handleSource)->ptr != 0)
            return true;
        return false;
    }

    bool Get()
    {
        if (!evaluated)
        {
            value = Evaluate();
            if (!evaluated)
                evaluated = true;
        }
        return value;
    }
};

struct UnkConditionC
{
    bool value;
    bool evaluated;
    uint64_t data;

    bool Get()
    {
        if (!evaluated)
        {
            value = HUDTargetHealthModel_lambda_0decbe5d_operator_call(&data);
            if (!evaluated)
                evaluated = true;
        }
        return value;
    }
};

struct UnkConditionSet
{
    UnkConditionA* first;
    UnkConditionB* second;
    UnkConditionC* third;
    void* handleSourceA;
    void* handleSourceB;
};

uint32_t HUDTargetHealthModel_lambda_80ecd673_operator_call(UnkConditionSet* set)
{
    uint32_t result = 3;
    if (set->first->Get())
        return VATS;
    if (set->second->Get())
    {
        if (!set->third->Get() || BSTCachedCalculation_lambda_773cb59d_operator_call(set->handleSourceA)->ptr != BSTCachedCalculation_lambda_ba986178_operator_call(set->handleSourceB)->ptr)
            return AUTO_AIM;
    }
    if (set->third->Get())
        result = 2;
    return result;
}
}   // namespace ns_HUDTargetHealthModel_lambda_80ecd673_operator_call

// @f4 0x140adb480  game/interface/hud/HUDTargetHealthModel.cpp:167
namespace ns_HUDTargetHealthModel_lambda_ebed50ea_operator_call {
struct Source;
int HUDTargetHealthModel_lambda_80ecd673_operator_call(Source* source);

struct Cache {
    int value;                  // 0x00
    bool valid;                 // 0x04
    Source* source;   // 0x08
};

struct Limit {
    char pad[0xa0];
    int limit;                  // 0xa0
};

struct Check {
    Cache* cache;     // 0x00
    Limit* limit;     // 0x08
};

bool HUDTargetHealthModel_lambda_ebed50ea_operator_call(Check* self)
{
    Cache* cache = self->cache;
    if (!cache->valid) {
        cache->value = HUDTargetHealthModel_lambda_80ecd673_operator_call(cache->source);
        if (!cache->valid)
            cache->valid = true;
    }
    return cache->value <= self->limit->limit;
}
}   // namespace ns_HUDTargetHealthModel_lambda_ebed50ea_operator_call

// @f4 0x140adb4f0  game/interface/hud/HUDTargetHealthModel.cpp:170
namespace ns_HUDTargetHealthModel_lambda_bf636fe8_operator_call {
// src: PDB 1.10.155 0x140adb4f0 (function name and captures; class, struct, member, method and layout of the
// stand-in types; untouched ranges are gaps named by their offset)


struct PlayerActivatePickRefEvent;
struct PlayerAutoAimActorEvent;
struct VATSCommandTargetEvent;

// src: PDB 1.10.155 (enumeration EnemyHealthTargetType)
enum EnemyHealthTargetType
{
    VATS = 0,
    AUTO_AIM = 1,
    ACTIVATE = 2,
    NO_TARGET = 3
};

// src: PDB 1.10.155 (class template, member)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the null handle: one instance of a class-template static the
// shared map does not name, read through its placeholder
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (class template instance, base, the constructors and the assignments)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
    BSPointerHandle(const Handle& arHandle) : Handle(arHandle) {}
    BSPointerHandle(unsigned int auiBits) { this->iBits = auiBits; }

    const BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        this->iBits = arHandle.iBits;
        return *this;
    }

    const BSPointerHandle& operator=(const Handle& arHandle)
    {
        this->iBits = arHandle.iBits;
        return *this;
    }

    const BSPointerHandle& operator=(unsigned int auiBits)
    {
        this->iBits = auiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type AlignedBuffer;   // 00
    bool hasValue;
};

template <class TEvent>
class BSTValueEventSink;

// src: PDB 1.10.155 (class template instance, the nested class BSTEventValueData: its members and QValue)
template <>
class BSTValueEventSink<VATSCommandTargetEvent>
{
public:
    class BSTEventValueData
    {
    public:
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& QValue() const { return OptionalValue.QValue(); }

        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > OptionalValue;   // 00
        bool EventReceived;                                                                           // 08
    };
};

// src: PDB 1.10.155 (class template instance, the nested class BSTEventValueData: its members and QValue)
template <>
class BSTValueEventSink<PlayerAutoAimActorEvent>
{
public:
    class BSTEventValueData
    {
    public:
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& QValue() const { return OptionalValue.QValue(); }

        BSTOptional<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > OptionalValue;   // 00
        bool EventReceived;                                                                    // 08
    };
};

// src: PDB 1.10.155 (class template instance, the nested class BSTEventValueData: its members and QValue)
template <>
class BSTValueEventSink<PlayerActivatePickRefEvent>
{
public:
    class BSTEventValueData
    {
    public:
        const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& QValue() const { return OptionalValue.QValue(); }

        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > OptionalValue;   // 00
        bool EventReceived;                                                                           // 08
    };
};

template <class TFunctor>
class BSTCachedCalculation;

class lambda_019abd0bc022d0a18453230dafb8e532;
class lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76;
class lambda_3d5bff639011fd1b561cacfefb8f98cd;
class lambda_0decbe5db9670466415220d42eed41b6;
class lambda_773cb59d12b1684b87f2ff5af1ca4804;
class lambda_ba98617837fa1a780a8bad2ae1e3d4b8;
class lambda_ab606b13b4bfb5741054d8316ffc9709;
class lambda_b43d918144cfba4af110d37f6d4c807e;
class lambda_c5b5acc74751226b440a3634d1a93d8b;
class HUDTargetHealthModel;

// The lambda of another function in this unit, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda returning the next target type: its captures and its call operator)
class lambda_80ecd6738a783c80c41aaeeb489e71f4
{
public:
    EnemyHealthTargetType operator()() const;

    BSTCachedCalculation<lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76>& hasVatsTarget;
    BSTCachedCalculation<lambda_3d5bff639011fd1b561cacfefb8f98cd>& hasAutoAimTarget;
    BSTCachedCalculation<lambda_0decbe5db9670466415220d42eed41b6>& hasActivateTarget;
    BSTCachedCalculation<lambda_773cb59d12b1684b87f2ff5af1ca4804>& spAutoAimTarget;
    BSTCachedCalculation<lambda_ba98617837fa1a780a8bad2ae1e3d4b8>& spActivateTarget;
};

// lambda_80ecd6738a783c80c41aaeeb489e71f4::operator() (src: PDB 1.10.155): the shared map has no name at this address.
EnemyHealthTargetType HUDTargetHealthModel_lambda_80ecd673_operator_call(const lambda_80ecd6738a783c80c41aaeeb489e71f4& arFunctor);

// The lambda of this function's cached calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the next-possible-type calculation: its capture and its call operator)
class lambda_019abd0bc022d0a18453230dafb8e532
{
public:
    EnemyHealthTargetType operator()() const { return HUDTargetHealthModel_lambda_80ecd673_operator_call(nextTargetTypeCandidate); }

    lambda_80ecd6738a783c80c41aaeeb489e71f4& nextTargetTypeCandidate;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532> : protected BSTOptional<EnemyHealthTargetType>
{
public:
    EnemyHealthTargetType& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_019abd0bc022d0a18453230dafb8e532 Functor;   // 08
};

// src: PDB 1.10.155 (the vats event functor lambda: its capture and its call operator)
class lambda_ab606b13b4bfb5741054d8316ffc9709
{
public:
    BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_ab606b13b4bfb5741054d8316ffc9709>
    : protected BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>
{
public:
    // BSTCachedCalculation<lambda_ab606b13b4bfb5741054d8316ffc9709>::operator() (src: PDB 1.10.155): the shared map's
    // only name at this address is a placeholder.
    BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData& BSTCachedCalculation_lambda_ab606b13_operator_call();

    lambda_ab606b13b4bfb5741054d8316ffc9709 Functor;   // 10
};

// The lambda of the vats-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the vats-target calculation: its capture and its call operator)
class lambda_4df57953af3ca9ca31134a26b37202ea
{
public:
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > operator()() const { return copyVatsEvent.BSTCachedCalculation_lambda_ab606b13_operator_call().QValue(); }

    BSTCachedCalculation<lambda_ab606b13b4bfb5741054d8316ffc9709>& copyVatsEvent;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_4df57953af3ca9ca31134a26b37202ea>
    : protected BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_4df57953af3ca9ca31134a26b37202ea Functor;   // 08
};

// src: PDB 1.10.155 (the auto-aim event functor lambda: its capture and its call operator)
class lambda_b43d918144cfba4af110d37f6d4c807e
{
public:
    BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_b43d918144cfba4af110d37f6d4c807e>
    : protected BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>
{
public:
    // BSTCachedCalculation<lambda_b43d918144cfba4af110d37f6d4c807e>::operator() (src: PDB 1.10.155): the shared map's
    // only name at this address is a placeholder.
    BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData& BSTCachedCalculation_lambda_b43d9181_operator_call();

    lambda_b43d918144cfba4af110d37f6d4c807e Functor;   // 10
};

// The lambda of the auto-aim-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the auto-aim-target calculation: its capture and its call operator)
class lambda_b540a6ac14bfc19a20875d5f4f9a8dbf
{
public:
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > operator()() const { return copyAutoAimEvent.BSTCachedCalculation_lambda_b43d9181_operator_call().QValue(); }

    BSTCachedCalculation<lambda_b43d918144cfba4af110d37f6d4c807e>& copyAutoAimEvent;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_b540a6ac14bfc19a20875d5f4f9a8dbf> : protected BSTOptional<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_b540a6ac14bfc19a20875d5f4f9a8dbf Functor;   // 08
};

// src: PDB 1.10.155 (the activate event functor lambda: its capture and its call operator)
class lambda_c5b5acc74751226b440a3634d1a93d8b
{
public:
    BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_c5b5acc74751226b440a3634d1a93d8b>
    : protected BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>
{
public:
    // BSTCachedCalculation<lambda_c5b5acc74751226b440a3634d1a93d8b>::operator() (src: PDB 1.10.155): the shared map's
    // only name at this address is a placeholder.
    BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData& BSTCachedCalculation_lambda_c5b5acc7_operator_call();

    lambda_c5b5acc74751226b440a3634d1a93d8b Functor;   // 10
};

// The lambda of the activate-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the activate-target calculation: its capture and its call operator)
class lambda_689881a7ac8b4fc8f5f93f5b993a3b5b
{
public:
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > operator()() const { return copyActivateEvent.BSTCachedCalculation_lambda_c5b5acc7_operator_call().QValue(); }

    BSTCachedCalculation<lambda_c5b5acc74751226b440a3634d1a93d8b>& copyActivateEvent;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_689881a7ac8b4fc8f5f93f5b993a3b5b>
    : protected BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_689881a7ac8b4fc8f5f93f5b993a3b5b Functor;   // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside HUDTargetHealthModel::UpdateHUDModel: its captures in their order and its call operator)
class lambda_bf636fe8b821fab1baf9a941dda72909
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > operator()() const;

    BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532>& nextPossibleType;
    BSTCachedCalculation<lambda_4df57953af3ca9ca31134a26b37202ea>& hVatsTarget;
    BSTCachedCalculation<lambda_b540a6ac14bfc19a20875d5f4f9a8dbf>& hAutoAimTarget;
    BSTCachedCalculation<lambda_689881a7ac8b4fc8f5f93f5b993a3b5b>& hActivateTarget;
};

// src: PDB 1.10.155 0x140adb4f0 (the lambda's call operator)
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > lambda_bf636fe8b821fab1baf9a941dda72909::operator()() const
{
    // Q14: the handle the lambda returns, kept for the bytes (the PDB lists no such local)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget = BSUntypedPointerHandle_21_5_hNull;
    switch (nextPossibleType())
    {
    case VATS:
        hTarget = hVatsTarget();
        break;

    case AUTO_AIM:
        hTarget = hAutoAimTarget();
        break;

    case ACTIVATE:
        hTarget = hActivateTarget();
        break;
    }
    return hTarget;
}
}   // namespace ns_HUDTargetHealthModel_lambda_bf636fe8_operator_call

// @f4 0x140adb5c0  game/interface/hud/HUDTargetHealthModel.cpp:193
namespace ns_HUDTargetHealthModel_lambda_fc4892b8_operator_call {
template <class T>
class BSTOptional
{
public:
	T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
	const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

	int HasEqualValue(const T& arValue) const
	{
		if (hasValue && Value() == arValue)
			return 1;
		return 0;
	}

	bool SetValueIfDifferent(const T& arValue)
	{
		uint8_t bSame = HasEqualValue(arValue);
		bool bDifferent = bSame == 0;
		if (bDifferent)
		{
			if (hasValue)
			{
				Value() = arValue;
			}
			else
			{
				T* pValue = &Value();
				*pValue = arValue;
				hasValue = true;
			}
		}
		return bDifferent;
	}

	typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type AlignedBuffer;
	bool hasValue;
};

// Target identity reported by the health meter.
struct TargetValue
{
	TargetValue() {}

	bool operator==(const TargetValue& arOther) const { return uiValue == arOther.uiValue; }

	uint32_t uiValue;
};

struct HUDTargetHealthModel
{
	const void* const* vtable;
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
	uint64_t HealthDisplayTimer_StartTime;
	uint64_t HealthDisplayTimer_EndTime;
	uint64_t unk90;
	BSTOptional<TargetValue> kTarget;  // 98
};

struct CachedVisibility
{
	const bool& BSTCachedCalculation_lambda_ebed50ea_operator_call();
};

struct TargetValueGetter
{
	TargetValue HUDTargetHealthModel_lambda_bf636fe8_operator_call() const;
};

struct UpdateTargetClosure
{
	CachedVisibility* pVisible;
	HUDTargetHealthModel* pModel;
	const TargetValueGetter* pGetTarget;

	bool HUDTargetHealthModel_lambda_fc4892b8_operator_call() const;
};

// Refreshes the cached target when the meter is visible; true if it changed.
bool UpdateTargetClosure::HUDTargetHealthModel_lambda_fc4892b8_operator_call() const
{
	return pVisible->BSTCachedCalculation_lambda_ebed50ea_operator_call() && pModel->kTarget.SetValueIfDifferent(pGetTarget->HUDTargetHealthModel_lambda_bf636fe8_operator_call());
}
}   // namespace ns_HUDTargetHealthModel_lambda_fc4892b8_operator_call

// @f4 0x140adb660  game/interface/hud/HUDTargetHealthModel.cpp:195
namespace ns_HUDTargetHealthModel_lambda_bf069a7c_operator_call {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned __int64);

Arg1* HUDTargetHealthModel_lambda_bf069a7c_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	apArg1->u0 = 0;
	BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(v0 + 0x98);
	return apArg1;
}
}   // namespace ns_HUDTargetHealthModel_lambda_bf069a7c_operator_call

// @f4 0x140adb6a0  game/interface/hud/HUDTargetHealthModel.cpp:196
namespace ns_HUDTargetHealthModel_lambda_55370293_operator_call {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* BSTCachedCalculation_lambda_bf069a7c_operator_call(ChainKey* key);    // finds the link for the key
void* GetAsActor_TESForm(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* HUDTargetHealthModel_lambda_55370293_operator_call(const ChainHolder* holder)
{
    return GetAsActor_TESForm(BSTCachedCalculation_lambda_bf069a7c_operator_call(holder->key)->target);
}
}   // namespace ns_HUDTargetHealthModel_lambda_55370293_operator_call

// @f4 0x140adb6d0  game/interface/hud/HUDTargetHealthModel.cpp:198
namespace ns_HUDTargetHealthModel_lambda_dbafc51c_operator_call {
CachedObject** BSTCachedCalculation_lambda_bf069a7c_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cache->source)));
    }
    return cache->value;
}

class LazyGlobalSource;
extern LazyGlobalSource* pPlayer_2;  // the second argument

bool Actor_IsInCombatWithActor(CachedObject* object, LazyGlobalSource* owner);  // the test

// src: reasoned name (one instance of a functor template). Tests the lazily cached object with the global owner
// (read before the cache is filled).
bool HUDTargetHealthModel_lambda_dbafc51c_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    LazyGlobalSource* owner = pPlayer_2;
    return Actor_IsInCombatWithActor(GetCached(cache), owner);
}
}   // namespace ns_HUDTargetHealthModel_lambda_dbafc51c_operator_call

// @f4 0x140adb740  game/interface/hud/HUDTargetHealthModel.cpp:199
namespace ns_HUDTargetHealthModel_lambda_dd470f01_operator_call {
CachedObject** BSTCachedCalculation_lambda_bf069a7c_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cache->source)));
    }
    return cache->value;
}

class LazyGlobalSource;
extern LazyGlobalSource* pPlayer_2;  // the second argument

bool Actor_GetHostileToActor(CachedObject* object, LazyGlobalSource* owner);  // the test

// src: reasoned name (one instance of a functor template). Tests the lazily cached object with the global owner
// (read before the cache is filled).
bool HUDTargetHealthModel_lambda_dd470f01_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    LazyGlobalSource* owner = pPlayer_2;
    return Actor_GetHostileToActor(GetCached(cache), owner);
}
}   // namespace ns_HUDTargetHealthModel_lambda_dd470f01_operator_call

// @f4 0x140adb7b0  game/interface/hud/HUDTargetHealthModel.cpp:202
namespace ns_HUDTargetHealthModel_lambda_3c71c23d_operator_call {
CachedObject** BSTCachedCalculation_lambda_bf069a7c_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

class Actor {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk70();
    virtual void Unk71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool Call(bool flag);  // C0 (reasoned name)
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool HUDTargetHealthModel_lambda_3c71c23d_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return reinterpret_cast<Actor*>(GetCached(cache))->Call(true);
}
}   // namespace ns_HUDTargetHealthModel_lambda_3c71c23d_operator_call

// @f4 0x140adb950  game/interface/hud/HUDTargetHealthModel.cpp:206
namespace ns_HUDTargetHealthModel_lambda_b80b6739_operator_call {
extern int32_t iEnemyHealthDisplayAngle_uValue_str;  // the threshold

int32_t HUDTargetHealthModel_lambda_0369d940_operator_call(void* part);  // computes the value

// src: reasoned name. A value computed once from the part at +8, and whether it has been.
struct LazyLevel {
    int32_t value;  // 00
    bool isSet;     // 04
    char unk05[3];
    char part[8];   // 08
};

// src: reasoned name. A functor holding the lazy value.
struct LazyLevelHolder {
    LazyLevel* lazy;  // 00
};

// src: reasoned name (one instance of a condition template). Computes the value the first time; whether its size is
// above the threshold.
bool HUDTargetHealthModel_lambda_b80b6739_operator_call(LazyLevelHolder* holder)
{
    LazyLevel* lazy = holder->lazy;
    if (!lazy->isSet) {
        lazy->value = HUDTargetHealthModel_lambda_0369d940_operator_call(lazy->part);
        if (!lazy->isSet) {
            lazy->isSet = true;
        }
    }
    return abs(lazy->value) > iEnemyHealthDisplayAngle_uValue_str;
}
}   // namespace ns_HUDTargetHealthModel_lambda_b80b6739_operator_call

// @f4 0x140adb9b0  game/interface/hud/HUDTargetHealthModel.cpp:207
namespace ns_HUDTargetHealthModel_lambda_fccb8c66_operator_call {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);
extern "C" void* BSTCachedCalculation_lambda_bf069a7c_operator_call(void* self);
extern "C" void* GetAsActor_TESForm(void* self);
extern "C" void Actor_IsActorValueDamaged(void* a, void* b);

struct Cls {
    void* unk00;
    uint8_t unk08;
};

extern "C" void HUDTargetHealthModel_lambda_fccb8c66_operator_call(Cls* self)
{
    void* r = BSTSingletonImplicit_ActorValue_QInstance(self);
    Cls* p = static_cast<Cls*>(self->unk00);
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0xd8);
    if (p->unk08 == 0) {
        void* q = BSTCachedCalculation_lambda_bf069a7c_operator_call(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10));
        void* v = GetAsActor_TESForm(*reinterpret_cast<void**>(q));
        p->unk00 = v;
        if (p->unk08 == 0) {
            p->unk08 = 1;
        }
    }
    Actor_IsActorValueDamaged(p->unk00, rdi);
}
}   // namespace ns_HUDTargetHealthModel_lambda_fccb8c66_operator_call

// @f4 0x140adba70  game/interface/hud/HUDTargetHealthModel.cpp:209
namespace ns_HUDTargetHealthModel_lambda_711500ec_operator_call {
CachedObject** BSTCachedCalculation_lambda_bf069a7c_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

class Actor {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual bool Call();  // 5C (reasoned name)
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool HUDTargetHealthModel_lambda_711500ec_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return reinterpret_cast<Actor*>(GetCached(cache))->Call();
}
}   // namespace ns_HUDTargetHealthModel_lambda_711500ec_operator_call

// @f4 0x140adbae0  game/interface/hud/HUDTargetHealthModel.cpp:212
namespace ns_HUDTargetHealthModel_lambda_3e26f1f2_operator_call {
// The cached id record held by the object.  src: reasoned name
struct CachedId {
    uint32_t id;      // 0x00
    uint8_t cached;   // 0x04
};

// The object compared against the cached id.  src: reasoned name
struct ComparedObject {
    unsigned char unknown00[0x98];  // 0x00
    uint32_t field98;               // 0x98
};

// The owning object.  src: reasoned name
struct OwnerObject {
    CachedId* cachedId;         // 0x00
    ComparedObject* compared;   // 0x08
    void* handle;               // 0x10
};

// The singleton the id comes from.  src: reasoned name
struct IdSource {
    unsigned char unknown00[0x14];  // 0x00
    uint32_t field14;               // 0x14
};


extern "C" IdSource* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern "C" BGSScene** BSTCachedCalculation_lambda_711500ec_operator_call(void* handle);
extern "C" bool BGSScene_QPlayerDialogueScene(BGSScene* node);

// Checks that the cached id matches the compared object and that the chain node
// derived from the handle is flagged.  src: reasoned name
bool CheckCachedNode(OwnerObject* self)
{
    ComparedObject* compared = self->compared;
    CachedId* cached = self->cachedId;
    if (!cached->cached) {
        self->cachedId->id = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->field14;
        cached->cached = 1;
    }
    if (cached->id != compared->field98)
        return false;
    if (*BSTCachedCalculation_lambda_711500ec_operator_call(self->handle) == 0)
        goto fail;
    {
        BGSScene* node = *BSTCachedCalculation_lambda_711500ec_operator_call(self->handle);
        bool ok;
        if (node->pTemplateScene) {
            ok = BGSScene_QPlayerDialogueScene(node->pTemplateScene);
            goto done;
        }
        ok = (node->uiFlags >> 5) & 1;
done:
        if (!ok)
            goto fail;
    }
    return true;
fail:
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_3e26f1f2_operator_call

// @f4 0x140adbc20  game/interface/hud/HUDTargetHealthModel.cpp:221
namespace ns_HUDTargetHealthModel_lambda_5dbb9043_operator_call {
// addr: 0x140adbc20
// src: PC_PDB_2019 0x140adbc20
// src: public symbol name, PC_PDB_2019 0x140adbc20
// <lambda_5dbb9043a061e768e2d1006b8cb894c0>::operator() in HUDTargetHealthModel.cpp

struct OwnerObject
{
    char pad00[8];
};

struct TargetState
{
    char pad00[0x9c];
    bool valid;
    char pad9d[3];
    int  mode;
};

struct LazyRef
{
    void* value;
    bool  set;
    void* getter;
};

struct LazyModeFlag
{
    bool                   value;
    bool                   set;
    TargetState* state;
};

struct LazyNodeFlag
{
    bool                  value;
    bool                  set;
    char                  pad02[6];
    OwnerObject node;
};

struct LazyDataFlag
{
    bool value;
    bool set;
    char pad02[6];
    char data[8];
};

struct Lambda
{
    TargetState*  state;
    LazyRef*      ref;
    LazyModeFlag* modeFlag;
    void*                   getterA;
    void*                   getterB;
    LazyNodeFlag* nodeFlag;
    void*                   getterC;
    LazyDataFlag* dataFlag;
};

bool HUDTargetHealthModel_lambda_3e26f1f2_operator_call(OwnerObject* a_node);
void** BSTCachedCalculation_lambda_bf069a7c_operator_call(void* a_getter);
void* GetAsActor_TESForm(void* a_ref);
bool* BSTCachedCalculation_lambda_3c71c23d_operator_call(void* a_getter);
bool* BSTCachedCalculation_lambda_b80b6739_operator_call(void* a_getter);
bool* BSTCachedCalculation_lambda_dbafc51c_operator_call(void* a_getter);
bool HUDTargetHealthModel_lambda_0decbe5d_operator_call(void* a_data);

bool HUDTargetHealthModel_lambda_5dbb9043_operator_call(Lambda* a_this)
{
    auto getRef = [](LazyRef* a_lazy) -> void* {
        if (!a_lazy->set) {
            void* v = GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(a_lazy->getter));
            a_lazy->value = v;
            if (!a_lazy->set) {
                a_lazy->set = true;
            }
        }
        return a_lazy->value;
    };
    auto getModeFlag = [](LazyModeFlag* a_lazy) -> bool {
        if (!a_lazy->set) {
            bool& r = a_lazy->value;
            r = a_lazy->state->mode == 0;
            a_lazy->set = true;
        }
        return a_lazy->value;
    };
    auto getNodeFlag = [](LazyNodeFlag* a_lazy) -> bool {
        if (!a_lazy->set) {
            bool v = HUDTargetHealthModel_lambda_3e26f1f2_operator_call(&a_lazy->node);
            a_lazy->value = v;
            if (!a_lazy->set) {
                a_lazy->set = true;
            }
        }
        return a_lazy->value;
    };
    auto getDataFlag = [](LazyDataFlag* a_lazy) -> bool {
        if (!a_lazy->set) {
            bool v = HUDTargetHealthModel_lambda_0decbe5d_operator_call(a_lazy->data);
            a_lazy->value = v;
            if (!a_lazy->set) {
                a_lazy->set = true;
            }
        }
        return a_lazy->value;
    };

    return a_this->state->valid && a_this->state->mode != 3 && getRef(a_this->ref)
        && (getModeFlag(a_this->modeFlag)
            || (!*BSTCachedCalculation_lambda_3c71c23d_operator_call(a_this->getterA) && !*BSTCachedCalculation_lambda_b80b6739_operator_call(a_this->getterB) && !getNodeFlag(a_this->nodeFlag) && *BSTCachedCalculation_lambda_dbafc51c_operator_call(a_this->getterC))
            || getDataFlag(a_this->dataFlag));
}
}   // namespace ns_HUDTargetHealthModel_lambda_5dbb9043_operator_call

// @f4 0x140adbd50  game/interface/hud/HUDTargetHealthModel.cpp:224
namespace ns_HUDTargetHealthModel_lambda_db3130bb_operator_call {
CachedObject** BSTCachedCalculation_lambda_bf069a7c_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cache->source)));
    }
    return cache->value;
}

// src: modding community (BSFixedString: one pooled string handle).
struct PooledNameResult {
    void* handle;  // 00
};

const char* TESObjectREFR_GetDisplayFullName(CachedObject* object);  // the object's name
void BSFixedString_ctor_char(PooledNameResult* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name (one instance of a functor template). Makes a BSFixedString of the lazily cached object's
// name in the result and returns it.
PooledNameResult* HUDTargetHealthModel_lambda_db3130bb_operator_call(HeldLazyCache** holder, PooledNameResult* result)
{
    HeldLazyCache* cache = *holder;
    BSFixedString_ctor_char(result, TESObjectREFR_GetDisplayFullName(GetCached(cache)));
    return result;
}
}   // namespace ns_HUDTargetHealthModel_lambda_db3130bb_operator_call

// @f4 0x140adbdd0  game/interface/hud/HUDTargetHealthModel.cpp:227
namespace ns_HUDTargetHealthModel_lambda_2af2aa84_operator_call {
// src: PDB 1.10.155 0x140adbdd0 (function name and captures; class, struct, member, method and layout of the
// stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class TESObjectREFR;

// src: PDB 1.10.155 (enumeration EnemyHealthTargetType)
enum EnemyHealthTargetType
{
    VATS = 0,
    AUTO_AIM = 1,
    ACTIVATE = 2,
    NO_TARGET = 3
};

namespace BSStringPool
{
    class Entry;
}


// src: PDB 1.10.155 (class template, the buffer, the flag and the accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *&AlignedBuffer; }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<T, sizeof(T)> AlignedBuffer;   // 00
    bool hasValue;
};

template <class TEvent>
class BSTValueEventSource;

// src: PDB 1.10.155 (class template instance, the optional value and the data lock)
template <>
class BSTValueEventSource<HUDEnemyHealthDisplayEvent>
{
public:
    bool QHasValue() const
    {
        BSAutoLock<BSSpinLock> dataLock(DataLock);
        return OptionalValue.QHasValue();
    }

    BSSpinLock& QDataLock() const { return DataLock; }

    uint8_t unknown000[0x8];
    BSTOptional<HUDEnemyHealthDisplayData> OptionalValue;   // 08
    mutable BSSpinLock DataLock;                            // 28
};

// src: PDB 1.10.155 (class, members)
class HUDTargetHealthModel
{
public:
    uint8_t unknown000[0xa0];
    EnemyHealthTargetType eCurrentTargetType;                                  // a0
    uint8_t unknown0a4[0x4];
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;   // a8
};

// src: PDB 1.10.155 (bases, IsDead in slot 192 and its parameter; the size, 0x110); its other slots by their offset
class TESObjectREFR : public TESForm
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unknown260();
    virtual void unknown268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unknown380();
    virtual void unknown388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unknown508();
    virtual void unknown510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();

    virtual bool IsDead(bool abNotEssential) const;
};

// src: PDB 1.10.155 (base)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 0x140154ea0 (GetAsActor, the shared map has no name at this address)
Actor* GetAsActor_TESForm(TESForm* apForm);


// src: PDB 1.10.155 (class template, the dereference and the conversion)
template <class T>
class BSPointerHandleSmartPointer
{
public:
    operator TESObjectREFR*() const { return pPtr; }

    TESObjectREFR* pPtr;
};

template <class TFunctor>
class BSTCachedCalculation;

class lambda_019abd0bc022d0a18453230dafb8e532;
class lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76;
class lambda_3d5bff639011fd1b561cacfefb8f98cd;
class lambda_0decbe5db9670466415220d42eed41b6;
class lambda_773cb59d12b1684b87f2ff5af1ca4804;
class lambda_ba98617837fa1a780a8bad2ae1e3d4b8;
class lambda_bf636fe8b821fab1baf9a941dda72909;

// The lambda of another function in this unit, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda returning the next target type: its captures and its call operator)
class lambda_80ecd6738a783c80c41aaeeb489e71f4
{
public:
    EnemyHealthTargetType operator()() const;

    BSTCachedCalculation<lambda_26f1cecd7c21a5c3f02e9f1fe3c5ce76>& hasVatsTarget;
    BSTCachedCalculation<lambda_3d5bff639011fd1b561cacfefb8f98cd>& hasAutoAimTarget;
    BSTCachedCalculation<lambda_0decbe5db9670466415220d42eed41b6>& hasActivateTarget;
    BSTCachedCalculation<lambda_773cb59d12b1684b87f2ff5af1ca4804>& spAutoAimTarget;
    BSTCachedCalculation<lambda_ba98617837fa1a780a8bad2ae1e3d4b8>& spActivateTarget;
};

// lambda_80ecd6738a783c80c41aaeeb489e71f4::operator() (src: PDB 1.10.155): the shared map has no name at this address.
EnemyHealthTargetType HUDTargetHealthModel_lambda_80ecd673_operator_call(const lambda_80ecd6738a783c80c41aaeeb489e71f4& arFunctor);

// The lambda of the next-possible-type calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the next-possible-type calculation: its capture and its call operator)
class lambda_019abd0bc022d0a18453230dafb8e532
{
public:
    EnemyHealthTargetType operator()() const { return HUDTargetHealthModel_lambda_80ecd673_operator_call(nextTargetTypeCandidate); }

    lambda_80ecd6738a783c80c41aaeeb489e71f4& nextTargetTypeCandidate;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532> : protected BSTOptional<EnemyHealthTargetType>
{
public:
    EnemyHealthTargetType& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_019abd0bc022d0a18453230dafb8e532 Functor;   // 08
};

// The lambda of the current-health-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the current-health-target calculation: its capture and its call operator)
class lambda_bf069a7c8ec8c216d9da7291f1c17014
{
public:
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > operator()() const;

    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member)
template <>
class BSTCachedCalculation<lambda_bf069a7c8ec8c216d9da7291f1c17014>
    : protected BSTOptional<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > >
{
public:
    // BSTCachedCalculation<lambda_bf069a7c8ec8c216d9da7291f1c17014>::operator() (src: PDB 1.10.155): the shared map
    // has no name at this address.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& BSTCachedCalculation_lambda_bf069a7c_operator_call();

    lambda_bf069a7c8ec8c216d9da7291f1c17014 Functor;   // 10
};

// The lambda of the actor calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the actor calculation: its capture and its call operator)
class lambda_5537029308285350b9ffb8471d0feb65
{
public:
    Actor* operator()() const { return GetAsActor_TESForm(spCurrentHealthTarget.BSTCachedCalculation_lambda_bf069a7c_operator_call()); }

    BSTCachedCalculation<lambda_bf069a7c8ec8c216d9da7291f1c17014>& spCurrentHealthTarget;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_5537029308285350b9ffb8471d0feb65> : protected BSTOptional<Actor*>
{
public:
    Actor*& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_5537029308285350b9ffb8471d0feb65 Functor;   // 10
};

// The lambda of the is-dead calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the is-dead calculation: its capture and its call operator)
class lambda_3c71c23d98439dedd5bd28defcc5be83
{
public:
    bool operator()() const { return pactor()->IsDead(true); }

    BSTCachedCalculation<lambda_5537029308285350b9ffb8471d0feb65>& pactor;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_3c71c23d98439dedd5bd28defcc5be83> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_3c71c23d98439dedd5bd28defcc5be83 Functor;   // 08
};

// The lambda of the update-health-target calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the update-health-target calculation: its captures in their order and its call operator)
class lambda_ebed50ea2226a122736c4908991c3de8
{
public:
    bool operator()() const { return nextPossibleType() <= __this->eCurrentTargetType; }

    BSTCachedCalculation<lambda_019abd0bc022d0a18453230dafb8e532>& nextPossibleType;
    HUDTargetHealthModel* __this;
};

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_ebed50ea2226a122736c4908991c3de8> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(Functor());
        return this->QValue();
    }

    lambda_ebed50ea2226a122736c4908991c3de8 Functor;   // 08
};

// The lambda of the health-target-changed calculation, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the functor of the health-target-changed calculation: its captures in their order and its call operator)
class lambda_fc4892b8dd79df846bd920ec7491852e
{
public:
    bool operator()() const;

    BSTCachedCalculation<lambda_ebed50ea2226a122736c4908991c3de8>& updateHealthTarget;
    HUDTargetHealthModel* __this;
    lambda_bf636fe8b821fab1baf9a941dda72909& getNextHealthTarget;
};

// lambda_fc4892b8dd79df846bd920ec7491852e::operator() (src: PDB 1.10.155): the shared map has no name at this address.
bool HUDTargetHealthModel_lambda_fc4892b8_operator_call(const lambda_fc4892b8dd79df846bd920ec7491852e& arFunctor);

// src: PDB 1.10.155 (class template instance, base, the functor member and the call operator the game inlines here)
template <>
class BSTCachedCalculation<lambda_fc4892b8dd79df846bd920ec7491852e> : protected BSTOptional<bool>
{
public:
    bool& operator()()
    {
        if (!this->QHasValue()) this->SetValue(HUDTargetHealthModel_lambda_fc4892b8_operator_call(Functor));
        return this->QValue();
    }

    lambda_fc4892b8dd79df846bd920ec7491852e Functor;   // 08
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside HUDTargetHealthModel::UpdateHUDModel: its captures in their order and its call operator)
class lambda_2af2aa84daa689d434709a8e5ee82d7e
{
public:
    bool operator()() const;

    HUDTargetHealthModel* __this;
    BSTCachedCalculation<lambda_fc4892b8dd79df846bd920ec7491852e>& healthTargetChanged;
    BSTCachedCalculation<lambda_ebed50ea2226a122736c4908991c3de8>& updateHealthTarget;
    BSTCachedCalculation<lambda_3c71c23d98439dedd5bd28defcc5be83>& isDead;
};

// src: PDB 1.10.155 0x140adbdd0 (the lambda's call operator)
bool lambda_2af2aa84daa689d434709a8e5ee82d7e::operator()() const
{
    return !__this->CurrentEnemyHealthData.QHasValue() || healthTargetChanged() || updateHealthTarget() || !isDead();
}
}   // namespace ns_HUDTargetHealthModel_lambda_2af2aa84_operator_call

// @f4 0x140adbf30  game/interface/hud/HUDTargetHealthModel.cpp:228
namespace ns_HUDTargetHealthModel_lambda_592c41d3_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    Object2* m0;
    Object4* m8;
    Object7* m10;
};

struct Object2
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object3* m8;
};

struct Object3
{
    uint8_t pad0[0xa0];
    int ma0;
};

struct Object4
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object5* m8;
};

struct Object5
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object8* m8;
};

struct Object8
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object9
{
    unsigned char m0;
    unsigned char m1;
};

extern void* pPlayer_2;
void* GetAsActor_TESForm(void*);
Object6* BSTCachedCalculation_lambda_bf069a7c_operator_call(void*, void*);
unsigned char Actor_GetHostileToActor(void*, void*);
unsigned char Actor_IsInCombatWithActor(void*, void*);

unsigned char HUDTargetHealthModel_lambda_592c41d3_operator_call(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        (&apArg1->m0->m0)[0] = (apArg1->m0->m8->ma0 == 0);
        value->m1 = 1;
        value3 = value;
    }
    Object9* value23;
    if (value3->m0 != 0)
    {
        Object4* value9 = apArg1->m8;
        if (apArg1->m8->m1 != 0)
        {
            return apArg1->m8->m0;
        }
        Object5* value10 = apArg1->m8->m8;
        void* value11 = pPlayer_2;
        if (apArg1->m8->m8->m8 == 0)
        {
            Object4* value4 = apArg1->m8;
            Object5* value5 = apArg1->m8->m8;
            void* value6 = pPlayer_2;
            Object6* result = (Object6*)(BSTCachedCalculation_lambda_bf069a7c_operator_call(apArg1->m8->m8->m10, value3));
            void* result2 = GetAsActor_TESForm(result->m0);
            (&value5->m0)[0] = result2;
            if (value5->m8 == 0)
            {
                value5->m8 = 1;
            }
            value9 = value4;
            value10 = value5;
            value11 = value6;
        }
        (&value9->m0)[0] = Actor_GetHostileToActor(value10->m0, value11);
        value23 = (Object9*)value9;
    }
    else
    {
        Object7* value18 = apArg1->m10;
        if (apArg1->m10->m1 != 0)
        {
            return apArg1->m10->m0;
        }
        Object8* value19 = apArg1->m10->m8;
        void* value20 = pPlayer_2;
        if (apArg1->m10->m8->m8 == 0)
        {
            Object7* value13 = apArg1->m10;
            Object8* value14 = apArg1->m10->m8;
            void* value15 = pPlayer_2;
            Object6* result4 = (Object6*)(BSTCachedCalculation_lambda_bf069a7c_operator_call(apArg1->m10->m8->m10, value3));
            void* result5 = GetAsActor_TESForm(result4->m0);
            (&value14->m0)[0] = result5;
            if (value14->m8 == 0)
            {
                value14->m8 = 1;
            }
            value18 = value13;
            value19 = value14;
            value20 = value15;
        }
        (&value18->m0)[0] = Actor_IsInCombatWithActor(value19->m0, value20);
        value23 = (Object9*)value18;
    }
    if (value23->m1 == 0)
    {
        value23->m1 = 1;
    }
    return value23->m0;
}
}   // namespace ns_HUDTargetHealthModel_lambda_592c41d3_operator_call

// @f4 0x140adc040  game/interface/hud/HUDTargetHealthModel.cpp:229
namespace ns_HUDTargetHealthModel_lambda_f736af1e_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

struct Type3_10
{
	char pad00[0xc0];
	unsigned char uc0;
};

unsigned char HUDTargetHealthModel_lambda_2af2aa84_operator_call(void*);
unsigned char HUDTargetHealthModel_lambda_592c41d3_operator_call(void*);

unsigned int HUDTargetHealthModel_lambda_f736af1e_operator_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = HUDTargetHealthModel_lambda_2af2aa84_operator_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u1)
	{
	unsigned char r1 = HUDTargetHealthModel_lambda_592c41d3_operator_call(&apThis->p8->k8);
	v1->u0 = (unsigned char)r1;
	if (!v1->u1)
	{
	v1->u1 = 1;
	}
	}
	return v1->u0;
	}
	return apThis->p10->uc0;
}
}   // namespace ns_HUDTargetHealthModel_lambda_f736af1e_operator_call

// @f4 0x140adc0e0  game/interface/hud/HUDTargetHealthModel.cpp:232
namespace ns_HUDTargetHealthModel_lambda_a988cd2d_operator_call {
// Closure: 0 when the cached condition holds (BSTCachedCalculation_lambda_3c71c23d_operator_call); otherwise the value Actor_GetActorValuePercentage computes for the
// lazily cached object (looked up once via BSTCachedCalculation_lambda_bf069a7c_operator_call and GetAsActor_TESForm) and the singleton's (BSTSingletonImplicit_ActorValue_QInstance)
// object at +0xd8. Real names unknown.

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    bool has_value() const { return hasValue; }
    T& value() { return storedValue; }

    BSTOptional& operator=(const T& newValue)
    {
        storedValue = newValue;
        if (!hasValue)
            hasValue = true;
        return *this;
    }

    T storedValue;
    bool hasValue;
};

struct Singleton
{
    char unk00[0xd8];
    void* object;   // d8
};

Singleton* BSTSingletonImplicit_ActorValue_QInstance();

struct Target;
float Actor_GetActorValuePercentage(Target* target, void* object);
Target* GetAsActor_TESForm(void* handle);

struct Source;
void** BSTCachedCalculation_lambda_bf069a7c_operator_call(Source* source);

struct LazyCondition
{
    const bool& BSTCachedCalculation_lambda_3c71c23d_operator_call();
};

struct LazyTarget
{
    Target*& Get()
    {
        if (!cached.has_value())
            cached = GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(source));
        return cached.value();
    }

    BSTOptional<Target*> cached;   // 00
    Source* source;                // 10
};

struct LocalClosure
{
    float operator()() const;

    LazyCondition* condition;   // 00
    LazyTarget* target;         // 08
};

float LocalClosure::operator()() const
{
    if (condition->BSTCachedCalculation_lambda_3c71c23d_operator_call())
        return 0.0f;
    void* object = BSTSingletonImplicit_ActorValue_QInstance()->object;
    return Actor_GetActorValuePercentage(target->Get(), object);
}
}   // namespace ns_HUDTargetHealthModel_lambda_a988cd2d_operator_call

// @f4 0x140adc210  game/interface/hud/HUDTargetHealthModel.cpp:234
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x60.
struct ValueSource60 {
    char unk00[0x60];
    char value[1];  // 60
};

void BSTValueEventSink_VATSForcedEnemyHealthPercentEvent_CopyEventData(const void* value, CopiedValue* out);  // fills the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder60 {
    ValueSource60* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source's value and returns it.
CopiedValue* HUDTargetHealthModel_lambda_d2ce6ae4_operator_call(const ValueSourceHolder60* holder, CopiedValue* out)
{
    BSTValueEventSink_VATSForcedEnemyHealthPercentEvent_CopyEventData(holder->source->value, out);
    return out;
}

// @f4 0x140adc250  game/interface/hud/HUDTargetHealthModel.cpp:235
namespace ns_HUDTargetHealthModel_lambda_5a03e611_operator_call {
class LookupKeyC250;
float* BSTCachedCalculation_lambda_d2ce6ae4_operator_call(LookupKeyC250* key);  // finds the value for the key

// src: reasoned name. Looks the held key up and returns the float found.
float HUDTargetHealthModel_lambda_5a03e611_operator_call(LookupKeyC250* const* holder)
{
    return *BSTCachedCalculation_lambda_d2ce6ae4_operator_call(*holder);
}
}   // namespace ns_HUDTargetHealthModel_lambda_5a03e611_operator_call

// @f4 0x140adc280  game/interface/hud/HUDTargetHealthModel.cpp:236
namespace ns_HUDTargetHealthModel_lambda_3b525078_operator_call {
class LookupKey;

// src: reasoned name. The record the lookup returns; the walk reads its byte at +0x4.
struct LookupRecord {
    char unk00[0x4];
    uint8_t value;  // 4
};

LookupRecord* BSTCachedCalculation_lambda_d2ce6ae4_operator_call(LookupKey* key);  // finds the record for the key

// src: reasoned name. Holds the key of a record.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a field getter template). Returns the byte at +0x4 of the record found for
// the held key.
uint8_t HUDTargetHealthModel_lambda_3b525078_operator_call(const LookupHolder* holder)
{
    return BSTCachedCalculation_lambda_d2ce6ae4_operator_call(holder->key)->value;
}
}   // namespace ns_HUDTargetHealthModel_lambda_3b525078_operator_call

// @f4 0x140adc2c0  game/interface/hud/HUDTargetHealthModel.cpp:237
namespace ns_HUDTargetHealthModel_lambda_ff05af96_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object3* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0x4];
    unsigned char m4; // +0x4
};

Object5* BSTCachedCalculation_lambda_d2ce6ae4_operator_call(void*, void*);

bool HUDTargetHealthModel_lambda_ff05af96_operator_call(Object* apArg1)
{
    Object2* value3 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        apArg1->m0->m0 = (apArg1->m0->m8->ma0 == 0);
        value->m1 = 1;
        value3 = value;
    }
    if (value3->m0 != 0)
    {
        Object4* value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object4* value4 = apArg1->m8;
            Object5* result = (Object5*)(BSTCachedCalculation_lambda_d2ce6ae4_operator_call(apArg1->m8->m8, value3));
            value4->m0 = result->m4;
            if (value4->m1 == 0)
            {
                value4->m1 = 1;
            }
            value7 = value4;
        }
        if (value7->m0 != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_ff05af96_operator_call

// @f4 0x140adc350  game/interface/hud/HUDTargetHealthModel.cpp:238
namespace ns_HUDTargetHealthModel_lambda_d21961f4_operator_call {
struct Value
{
    volatile float m0; // +0x0
    volatile unsigned char m4; // +0x4
};

struct Flags
{
    float m0; // +0x0
    unsigned char m4; // +0x4
};

float HUDTargetHealthModel_lambda_41816e3c_operator_call(uint64_t *a1);
uint64_t HUDTargetHealthModel_lambda_ff05af96_operator_call(uint64_t *a1);
uint32_t * BSTCachedCalculation_lambda_d2ce6ae4_operator_call(uint32_t *a1);

float HUDTargetHealthModel_lambda_d21961f4_operator_call(uint64_t *self)
{
  char *pc1;
  Value *pf2;
  char c3;
  Value *pf4;
  float f5;

  pc1 = (char *)*self;
  if (pc1[1] == '\0') {
    c3 = (char)(HUDTargetHealthModel_lambda_ff05af96_operator_call((uint64_t *)(pc1 + 8)));
    *pc1 = c3;
    if (pc1[1] == '\0') {
      pc1[1] = '\x01';
    }
  }
  if (!(*pc1 == '\0')) {
    pf4 = (Value *)self[1];
    if (((Flags *)pf4)->m4 != '\0') return pf4->m0;
    pf2 = (Value *)BSTCachedCalculation_lambda_d2ce6ae4_operator_call((uint32_t *)(*(uint64_t *)((char *)pf4 + 8)));
    f5 = pf2->m0;
  } else {
    pf4 = (Value *)self[2];
    if (((Flags *)pf4)->m4 != '\0') return pf4->m0;
    f5 = HUDTargetHealthModel_lambda_41816e3c_operator_call((uint64_t *)((char *)pf4 + 8));
  }
  (&pf4->m0)[0] = f5;
  std::atomic_signal_fence(std::memory_order_seq_cst);
  if (((Flags *)pf4)->m4 == '\0') {
    pf4->m4 = 1;
  }
  return pf4->m0;
}
}   // namespace ns_HUDTargetHealthModel_lambda_d21961f4_operator_call

// @f4 0x140adc3f0  game/interface/hud/HUDTargetHealthModel.cpp:239
namespace ns_HUDTargetHealthModel_lambda_3d413924_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	float f0;
	unsigned char u4;
	char pad05[0x3];
	Member8_Type2_8 k8;
};

unsigned char HUDTargetHealthModel_lambda_ff05af96_operator_call(void*);
float HUDTargetHealthModel_lambda_41816e3c_operator_call(void*);

float HUDTargetHealthModel_lambda_3d413924_operator_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = HUDTargetHealthModel_lambda_ff05af96_operator_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Type2_8* v1 = apThis->p8;
	if (!v1->u4)
	{
	float r1 = HUDTargetHealthModel_lambda_41816e3c_operator_call(&v1->k8);
	v1->f0 = r1;
	if (!v1->u4)
	{
	v1->u4 = 1;
	}
	}
	return v1->f0;
	}
	return 0.0f;
}
}   // namespace ns_HUDTargetHealthModel_lambda_3d413924_operator_call

// @f4 0x140adc4a0  game/interface/hud/HUDTargetHealthModel.cpp:244
namespace ns_HUDTargetHealthModel_lambda_ede42fd1_operator_call {
// addr: 0x140adc4a0
// src: public symbol PC_PDB_2019 0x140adc4a0
// <lambda_ede42fd1b33188d4439000a6405fdf7e>::operator()
// HUDTargetHealthModel: combines four lazily evaluated, cached conditions.

struct HUDTargetHealthSource
{
    uint8_t pad0[0xa0];
    int m_a0;
};

struct HUDTargetHealthValue
{
    bool m0;
    uint8_t pad1[0x3];
    bool m4;
    uint8_t pad5[0x3];
    bool m8;
};

extern "C" bool HUDTargetHealthModel_lambda_5dbb9043_operator_call(void*);
extern "C" HUDTargetHealthValue* BSTCachedCalculation_lambda_b43d9181_operator_call(void*);
extern "C" void** BSTCachedCalculation_lambda_773cb59d_operator_call(void*);

// Optional-style cache: the value is constructed on first assignment.
struct CachedBool
{
    bool value;
    bool hasValue;

    void Assign(bool v) {
        if (hasValue) {
            value = v;
        } else {
            new (&value) bool(v);
            hasValue = true;
        }
    }
};

struct LazyBoolA
{
    CachedBool cache;
    uint8_t pad2[0x6];
    uint8_t capture[1];

    bool Compute() { return HUDTargetHealthModel_lambda_5dbb9043_operator_call(capture); }
};

struct LazyBoolB
{
    CachedBool cache;
    uint8_t pad2[0x6];
    HUDTargetHealthSource* source;

    bool Compute() { return source->m_a0 == 0; }
};

struct LazyBoolC
{
    CachedBool cache;
    uint8_t pad2[0x6];
    void* m8;
    void* m10;
};

struct LazyBoolD
{
    CachedBool cache;
    uint8_t pad2[0x6];
    void* m8;

    bool Compute() { return BSTCachedCalculation_lambda_b43d9181_operator_call(m8)->m8; }
};

struct HUDTargetHealthLambda
{
    LazyBoolA* m0;
    LazyBoolB* m8;
    HUDTargetHealthSource* m10;
    LazyBoolC* m18;
    LazyBoolD* m20;

    bool HUDTargetHealthModel_lambda_ede42fd1_operator_call();
};

bool HUDTargetHealthLambda::HUDTargetHealthModel_lambda_ede42fd1_operator_call()
{
    LazyBoolA* a = m0;
    if (!a->cache.hasValue)
        a->cache.Assign(a->Compute());
    if (a->cache.value)
    {
        LazyBoolB* b = m8;
        if (!b->cache.hasValue)
            b->cache.Assign(b->Compute());
        if (!b->cache.value)
        {
            if (m10->m_a0 == 1)
            {
                LazyBoolC* c = m18;
                if (!c->cache.hasValue)
                {
                    bool r;
                    if (BSTCachedCalculation_lambda_b43d9181_operator_call(c->m8)->m4 && *BSTCachedCalculation_lambda_773cb59d_operator_call(c->m10) != 0)
                        r = true;
                    else
                        r = false;
                    c->cache.Assign(r);
                }
                if (c->cache.value)
                {
                    LazyBoolD* d = m20;
                    if (!d->cache.hasValue)
                        d->cache.Assign(d->Compute());
                    if (d->cache.value)
                        return true;
                }
            }
            return false;
        }
    }
    return true;
}
}   // namespace ns_HUDTargetHealthModel_lambda_ede42fd1_operator_call

// @f4 0x140adc5b0  game/interface/hud/HUDTargetHealthModel.cpp:246
namespace ns_HUDTargetHealthModel_lambda_52100ce3_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    Object6* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object4* m8; // +0x8
    Object5* m10; // +0x10
};

struct Object4
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    void* m8; // +0x8
};

struct Object5
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object6
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

unsigned char HUDTargetHealthModel_lambda_e1ca7b0c_operator_call(void*);
int HUDTargetHealthModel_lambda_80ecd673_operator_call(void*);
unsigned char HUDTargetHealthModel_lambda_ede42fd1_operator_call(void*);

bool HUDTargetHealthModel_lambda_52100ce3_operator_call(Object* apArg1)
{
    Object2* value2 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        value->m0 = HUDTargetHealthModel_lambda_ede42fd1_operator_call(&apArg1->m0->m8);
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value2 = value;
    }
    if (value2->m0 == 0)
    {
        Object3* value9 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            Object3* value5 = apArg1->m8;
            Object4* value6 = apArg1->m8->m8;
            if (apArg1->m8->m8->m4 == 0)
            {
                void* value3 = apArg1->m8;
                Object4* value4 = apArg1->m8->m8;
                value4->m0 = HUDTargetHealthModel_lambda_80ecd673_operator_call(apArg1->m8->m8->m8);
                if (value4->m4 == 0)
                {
                    value4->m4 = 1;
                }
                value5 = (Object3*)value3;
                value6 = value4;
            }
            value5->m0 = (value6->m0 <= value5->m10->ma0);
            if (value5->m1 == 0)
            {
                value5->m1 = 1;
            }
            value9 = value5;
        }
        void* value12 = value9;
        if (value9->m0 == 0)
        {
            Object6* value11 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object6* value10 = apArg1->m10;
                value10->m0 = HUDTargetHealthModel_lambda_e1ca7b0c_operator_call(&apArg1->m10->m8);
                if (value10->m1 == 0)
                {
                    value10->m1 = 1;
                }
                value11 = value10;
            }
            if (value11->m0 == 0)
            {
                return false;
            }
            value12 = value11;
        }
        return true;
    }
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_52100ce3_operator_call

// @f4 0x140adc690  game/interface/hud/HUDTargetHealthModel.cpp:257
namespace ns_HUDTargetHealthModel_lambda_de98560c_operator_call {
CachedObject** BSTCachedCalculation_lambda_bf069a7c_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds
bool ActorUtils_IsLegendaryNPC(CachedObject* object);  // the call

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a functor template over a lazily cached object).
bool HUDTargetHealthModel_lambda_de98560c_operator_call(HeldLazyCache** holder)
{
    HeldLazyCache* cache = *holder;
    return ActorUtils_IsLegendaryNPC(GetCached(cache));
}
}   // namespace ns_HUDTargetHealthModel_lambda_de98560c_operator_call

// @f4 0x140adc6e0  game/interface/hud/HUDTargetHealthModel.cpp:258
namespace ns_HUDTargetHealthModel_lambda_c802a36f_operator_call {
class StampSource;
class StampKey;

StampKey** BSTCachedCalculation_lambda_bf069a7c_operator_call(void* owner);       // the key slot of the owner
StampSource* GetAsActor_TESForm(StampKey* key);   // the source for the key
uint16_t Actor_GetLevel(StampSource* source);  // the source's 16-bit stamp

extern StampSource* pPlayer_2;  // the reference source the stamps are measured against
extern int32_t iHUDEnemyHealthSkullIconLevelDifference_uValue_str;       // how far ahead a stamp must be

// src: reasoned name. A source looked up on first use from the owner at +0x10.
struct CachedStampSource {
    StampSource* value;  // 00
    bool present;        // 08
    char unk09[7];       // 09
    void* owner;         // 10
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCachedSource(CachedStampSource* cache, StampSource* value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name. Holds the cached source.
struct StampSourceHolder {
    CachedStampSource* cache;  // 00
};

// src: reasoned name. Looks up the cached source on first use, then whether its stamp is at least the
// threshold ahead of the reference source's stamp.
bool HUDTargetHealthModel_lambda_c802a36f_operator_call(StampSourceHolder* holder)
{
    CachedStampSource* cache = holder->cache;
    if (!cache->present) {
        AssignCachedSource(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cache->owner)));
    }
    StampSource* reference = pPlayer_2;
    int32_t threshold = iHUDEnemyHealthSkullIconLevelDifference_uValue_str;
    int32_t ahead = Actor_GetLevel(cache->value);
    return ahead - Actor_GetLevel(reference) >= threshold;
}
}   // namespace ns_HUDTargetHealthModel_lambda_c802a36f_operator_call

// @f4 0x140adc770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDTargetHealthModel_lambda_0fcf9aec_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDTargetHealthModel_lambda_0fcf9aec_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_0fcf9aec_operator_call

// @f4 0x140adc7f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDTargetHealthModel_lambda_de02b083_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDTargetHealthModel_lambda_de02b083_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDTargetHealthModel_lambda_de02b083_operator_call

// @f4 0x140adc880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDTargetHealthModel_lambda_ddfaa0c1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDTargetHealthModel_lambda_ddfaa0c1_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDTargetHealthModel_lambda_ddfaa0c1_operator_call

// @f4 0x140adc8d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDTargetHealthModel_lambda_ddfaa0c1_helper_func_cdecl {
struct QueuedForm {
    char pad00[0xC];
    volatile uint32_t flags;
};

struct FormQueue {
    void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(QueuedForm* form);
};

struct FormQueueOwner {
    char pad000[0x100];
    FormQueue queue;
};

extern FormQueueOwner* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// src: reasoned name (queues the form when its state bits are 1 or 2)
bool HUDTargetHealthModel_lambda_ddfaa0c1_helper_func_cdecl(QueuedForm** aHandle)
{
    FormQueueOwner* owner = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    QueuedForm* form = *aHandle;
    uint32_t state = form->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        owner->queue.BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(form);
        form->flags;
    }
    return true;
}
}   // namespace ns_HUDTargetHealthModel_lambda_ddfaa0c1_helper_func_cdecl

// @f4 0x140adc950  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDTargetHealthModel_lambda_23cc784d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140adc970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDTargetHealthModel_lambda_23cc784d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDTargetHealthModel_lambda_23cc784d_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDTargetHealthModel_lambda_23cc784d_helper_func_cdecl

// @f4 0x140add640
void BSFixedString_ctor(void* apThis);

void* HUDEnemyHealthDisplayData_ctor_HUDTargetHealthModel(void* apThis)
{
	BSFixedString_ctor(apThis);
	return apThis;
}

// @f4 0x140add830
namespace ns_BSTCachedCalculation_lambda_773cb59d_dtor {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    NiRefObject handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_lambda_773cb59d_dtor(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            NiRefObject* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_773cb59d_dtor

// @f4 0x140add900
// BSTCachedCalculation_lambda_b6076428_dtor: resets an optional reference: when it holds one, drops the reference and
// marks it empty.

struct HandleRefCount
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long refCount;
};

struct HandleTarget
{
    unsigned char pad00[0x20];
    HandleRefCount handleRef;
};

struct OptionalTarget
{
    void BSTCachedCalculation_lambda_b6076428_dtor();

    HandleTarget* target;
    bool hasValue;
};

void OptionalTarget::BSTCachedCalculation_lambda_b6076428_dtor()
{
    if (hasValue) {
        HandleTarget* held = target;
        if (held) {
            HandleRefCount* ref = &held->handleRef;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
        hasValue = false;
    }
}

// @f4 0x140add950
namespace ns_BSTCachedCalculation_lambda_ba986178_dtor {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    NiRefObject handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_lambda_ba986178_dtor(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            NiRefObject* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_ba986178_dtor

// @f4 0x140add9a0
namespace ns_BSTCachedCalculation_lambda_bf069a7c_dtor {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    NiRefObject handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_lambda_bf069a7c_dtor(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            NiRefObject* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_bf069a7c_dtor

// @f4 0x140adda60
namespace ns_BSTCachedCalculation_lambda_db3130bb_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTCachedCalculation_lambda_db3130bb_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_db3130bb_dtor

// @f4 0x140addd10  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_019abd0b_operator_call {
class LazyWordSource;

uint32_t HUDTargetHealthModel_lambda_80ecd673_operator_call(LazyWordSource* source);  // computes the value from the source

// src: reasoned name. A 32-bit value computed on first use from the source held at +8.
struct LazySourcedWord {
    uint32_t value;           // 00
    bool present;             // 04
    char unk05[3];
    LazyWordSource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySourcedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazySourcedWord* BSTCachedCalculation_lambda_019abd0b_operator_call(LazySourcedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDTargetHealthModel_lambda_80ecd673_operator_call(cache->source));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_019abd0b_operator_call

// @f4 0x140addd50  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_026517e8_operator_call {
extern "C" unsigned char HUDTargetHealthModel_lambda_026517e8_operator_call(void *obj);

// src: reasoned name - lazily computes the cached byte once, marking the object initialized.
struct ObjStub
{
    unsigned char field0;
    unsigned char field1;

    void *EnsureInitialized();
};

void *ObjStub::EnsureInitialized()
{
    if (this->field1 == 0) {
        this->field0 = HUDTargetHealthModel_lambda_026517e8_operator_call((char *)this + 8);
        if (this->field1 == 0)
            this->field1 = 1;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_026517e8_operator_call

// @f4 0x140addd90  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_0369d940_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t HUDTargetHealthModel_lambda_0369d940_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_lambda_0369d940_operator_call(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDTargetHealthModel_lambda_0369d940_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_0369d940_operator_call

// @f4 0x140adddd0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_07c84d5f_operator_call {
struct HealthInfo { char pad0[4]; bool bFlag4; char pad5[3]; bool bValid; };
struct HealthCalc;
HealthInfo& BSTCachedCalculation_lambda_ab606b13_operator_call(HealthCalc* apCalc);

struct TargetData { char pad0[0xa0]; uint32_t uiCount; };

struct HiddenCalc
{
    bool bValue;
    bool bCached;
    TargetData* pTarget;
    HealthCalc* pHealth;

    bool& BSTCachedCalculation_lambda_07c84d5f_operator_call();
};

bool& HiddenCalc::BSTCachedCalculation_lambda_07c84d5f_operator_call()
{
    if (!bCached)
    {
        bool bHidden;
        if (pTarget->uiCount == 0 && BSTCachedCalculation_lambda_ab606b13_operator_call(pHealth).bValid && !BSTCachedCalculation_lambda_ab606b13_operator_call(pHealth).bFlag4)
            bHidden = true;
        else
            bHidden = false;
        bValue = bHidden;
        if (!bCached)
            bCached = true;
    }
    return bValue;
}
}   // namespace ns_BSTCachedCalculation_lambda_07c84d5f_operator_call

// @f4 0x140adde30  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_0c5868dc_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_0c5868dc_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_0c5868dc_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_0c5868dc_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_0c5868dc_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_0c5868dc_operator_call

// @f4 0x140adde70  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_0decbe5d_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_0decbe5d_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_0decbe5d_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_0decbe5d_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_0decbe5d_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_0decbe5d_operator_call

// @f4 0x140addeb0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_165293f3_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_165293f3_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_165293f3_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_165293f3_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_165293f3_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_165293f3_operator_call

// @f4 0x140addef0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_1dcd6e1e_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_1dcd6e1e_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_1dcd6e1e_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_1dcd6e1e_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_1dcd6e1e_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_1dcd6e1e_operator_call

// @f4 0x140addf30  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_26f1cecd_operator_call {
struct LazyProbe {
    bool cached;      // +0x00
    bool computed;    // +0x01
    void* source08;   // +0x08
    void* source10;   // +0x10
};

struct ProbeA {
    unsigned char pad0[4];
    bool ready;       // +0x04
};

struct ProbeB {
    void* first;      // +0x00
};

ProbeA* BSTCachedCalculation_lambda_ab606b13_operator_call(void* p);
ProbeB* BSTCachedCalculation_lambda_b6076428_operator_call(void* p);

static bool ProbeCheck(LazyProbe* self)
{
    ProbeA* a = BSTCachedCalculation_lambda_ab606b13_operator_call(self->source08);
    if (a->ready) {
        ProbeB* b = BSTCachedCalculation_lambda_b6076428_operator_call(self->source10);
        if (b->first != 0) {
            return true;
        }
    }
    return false;
}

LazyProbe* BSTCachedCalculation_lambda_26f1cecd_operator_call(LazyProbe* self)
{
    if (!self->computed) {
        self->cached = ProbeCheck(self);
        if (!self->computed) {
            self->computed = true;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_26f1cecd_operator_call

// @f4 0x140addf90  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_2af2aa84_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_2af2aa84_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_2af2aa84_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_2af2aa84_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_2af2aa84_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_2af2aa84_operator_call

// @f4 0x140addfd0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_399cb6fa_operator_call {
extern "C" void* BSTCachedCalculation_lambda_b43d9181_operator_call(void* self);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Cls {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    void* ptr08;
};

extern "C" Cls* BSTCachedCalculation_lambda_399cb6fa_operator_call(Cls* self)
{
    if (self->flag1 == 0) {
        void* p = BSTCachedCalculation_lambda_b43d9181_operator_call(self->ptr08);
        uint8_t result;
        if (*(reinterpret_cast<uint8_t*>(p) + 4) != 0
            && *reinterpret_cast<uint32_t*>(BSTCachedCalculation_lambda_b43d9181_operator_call(self->ptr08)) != BSUntypedPointerHandle_21_5_hNull) {
            result = 1;
        } else {
            result = 0;
        }
        self->flag0 = result;
        if (self->flag1 == 0) {
            self->flag1 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_399cb6fa_operator_call

// @f4 0x140ade030  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_3b525078_operator_call {
// src: reasoned name. The record the lookup returns; its byte at +0x4 is cached.
struct CachedByteSourceRecord4 {
    char unk00[0x4];
    uint8_t value;   // 4
};

class CachedByteKey;

CachedByteSourceRecord4* BSTCachedCalculation_lambda_d2ce6ae4_operator_call(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_lambda_3b525078_operator_call(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_lambda_d2ce6ae4_operator_call(cache->key)->value);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_3b525078_operator_call

// @f4 0x140ade070  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_3c71c23d_operator_call {
// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_lambda_bf069a7c_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

class Actor {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk70();
    virtual void Unk71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool Call(bool flag);  // C0 (reasoned name)
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_lambda_3c71c23d_operator_call(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, reinterpret_cast<Actor*>(GetCached(cache))->Call(true));
    }
    return test;
}
}   // namespace ns_BSTCachedCalculation_lambda_3c71c23d_operator_call

// @f4 0x140ade0e0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_3d413924_operator_call {
class LazySource;

float HUDTargetHealthModel_lambda_3d413924_operator_call(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_addr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    char key[8];  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_addr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_addr8* BSTCachedCalculation_lambda_3d413924_operator_call(LazyValue_f32_4_addr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDTargetHealthModel_lambda_3d413924_operator_call(cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_3d413924_operator_call

// @f4 0x140ade120  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_3d5bff63_operator_call {
// A bool that may not have been set yet.
struct OptionalBool {
    OptionalBool& operator=(bool newValue)
    {
        value = newValue;
        if (!hasValue) {
            hasValue = true;
        }
        return *this;
    }

    bool value;
    bool hasValue;
};

struct StateSource;
struct ItemSource;

struct State {
    uint32_t unk00;
    bool ready;
};

State* BSTCachedCalculation_lambda_b43d9181_operator_call(StateSource* source);
void** BSTCachedCalculation_lambda_773cb59d_operator_call(ItemSource* source);

// A condition that is worked out the first time it is asked for.
struct CachedCondition {
    CachedCondition* BSTCachedCalculation_lambda_3d5bff63_operator_call();

    OptionalBool cached;
    StateSource* state;
    ItemSource* item;
};

// Makes sure the condition has been worked out (the state is ready and the item is present) and returns it.
CachedCondition* CachedCondition::BSTCachedCalculation_lambda_3d5bff63_operator_call()
{
    if (!cached.hasValue) {
        cached = BSTCachedCalculation_lambda_b43d9181_operator_call(state)->ready && *BSTCachedCalculation_lambda_773cb59d_operator_call(item) != 0;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_3d5bff63_operator_call

// @f4 0x140ade180  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_3e26f1f2_operator_call {
unsigned char HUDTargetHealthModel_lambda_3e26f1f2_operator_call(void* source);

// Caches a lazily computed byte result: computes it from the data at +8 on the
// first call and marks the cache as filled.
struct CachedFlag
{
    unsigned char value;
    bool valid;
    char pad[6];
    char source[8];

    CachedFlag* BSTCachedCalculation_lambda_3e26f1f2_operator_call();
};

CachedFlag* CachedFlag::BSTCachedCalculation_lambda_3e26f1f2_operator_call()
{
    if (!valid)
    {
        value = HUDTargetHealthModel_lambda_3e26f1f2_operator_call(source);
        if (!valid)
            valid = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_3e26f1f2_operator_call

// @f4 0x140ade1c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_41816e3c_operator_call {
class LazySource;

float HUDTargetHealthModel_lambda_41816e3c_operator_call(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_addr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    char key[8];  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_addr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_addr8* BSTCachedCalculation_lambda_41816e3c_operator_call(LazyValue_f32_4_addr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDTargetHealthModel_lambda_41816e3c_operator_call(cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_41816e3c_operator_call

// @f4 0x140ade200  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_4df57953_operator_call {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* BSTCachedCalculation_lambda_ab606b13_operator_call(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_0 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_0* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_0* BSTCachedCalculation_lambda_4df57953_operator_call(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_lambda_ab606b13_operator_call(cache->source)->field);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_4df57953_operator_call

// @f4 0x140ade240  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_52100ce3_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_52100ce3_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_52100ce3_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_52100ce3_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_52100ce3_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_52100ce3_operator_call

// @f4 0x140ade280  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_55370293_operator_call {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_lambda_bf069a7c_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the value up the first time and returns the
// cache.
CachedLookup* BSTCachedCalculation_lambda_55370293_operator_call(CachedLookup* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cache->source)));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_55370293_operator_call

// @f4 0x140ade2c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_592c41d3_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_592c41d3_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_592c41d3_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_592c41d3_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_592c41d3_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_592c41d3_operator_call

// @f4 0x140ade300  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_5a03e611_operator_call {
const float* BSTCachedCalculation_lambda_d2ce6ae4_operator_call(Sink* source);

struct Cached
{
    float value;
    uint8_t cached;
    Sink* source;
};

Cached* BSTCachedCalculation_lambda_5a03e611_operator_call(Cached* self)
{
    if (self->cached == 0)
    {
        self->value = _mm_cvtss_f32(_mm_load_ss(BSTCachedCalculation_lambda_d2ce6ae4_operator_call(self->source)));
        if (self->cached == 0)
            self->cached = 1;
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_5a03e611_operator_call

// @f4 0x140ade340  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_5b196d12_operator_call {
class LazyGlobalSource;

extern LazyGlobalSource* pPlayer_2;  // the object the value comes from

void* PlayerCharacter_GetActorDoingPlayerCommand(LazyGlobalSource* source);  // computes the value

// src: reasoned name. A value computed once from the global source, and whether it has been.
struct LazyGlobalValue_ptr_8 {
    void* value;  // 00
    bool present;  // 8
};

// Stores the value, constructing it when the cache was empty (an optional-style assignment).
inline void AssignCached(LazyGlobalValue_ptr_8* cache, void* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyGlobalValue_ptr_8* BSTCachedCalculation_lambda_5b196d12_operator_call(LazyGlobalValue_ptr_8* cache)
{
    if (!cache->present) {
        AssignCached(cache, PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_5b196d12_operator_call

// @f4 0x140ade3a0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_5dbb9043_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_5dbb9043_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_5dbb9043_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_5dbb9043_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_5dbb9043_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_5dbb9043_operator_call

// @f4 0x140ade3e0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_6660e3ce_operator_call {
// src: reasoned name. The record the lookup returns; its byte at +0x8 is cached.
struct CachedByteSourceRecord8 {
    char unk00[0x8];
    uint8_t value;   // 8
};

class CachedByteKey;

CachedByteSourceRecord8* BSTCachedCalculation_lambda_b43d9181_operator_call(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_lambda_6660e3ce_operator_call(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_lambda_b43d9181_operator_call(cache->key)->value);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_6660e3ce_operator_call

// @f4 0x140ade420  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_689881a7_operator_call {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* BSTCachedCalculation_lambda_c5b5acc7_operator_call(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_0 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_0* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_0* BSTCachedCalculation_lambda_689881a7_operator_call(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_lambda_c5b5acc7_operator_call(cache->source)->field);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_689881a7_operator_call

// @f4 0x140ade460  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_6ad64a4d_operator_call {
// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_lambda_ba986178_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

bool Actor_GetCanDoFavor(CachedObject* object, bool flag);  // the test

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_ba986178_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_lambda_6ad64a4d_operator_call(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, Actor_GetCanDoFavor(GetCached(cache), true));
    }
    return test;
}
}   // namespace ns_BSTCachedCalculation_lambda_6ad64a4d_operator_call

// @f4 0x140ade4d0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_711500ec_operator_call {
typedef uint64_t (*MemberCallback_42)(uint64_t);
uint64_t BSTCachedCalculation_lambda_bf069a7c_operator_call(uint64_t);
uint64_t GetAsActor_TESForm(uint64_t);

uint64_t BSTCachedCalculation_lambda_711500ec_operator_call(uint64_t self)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0x8);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
        if (!(value241 != 0)) {
            const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value201 + 0x10);
            const uint64_t callResult341 = BSTCachedCalculation_lambda_bf069a7c_operator_call(value301);
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(callResult341);
            const uint64_t callResult421 = GetAsActor_TESForm(value391);
            const uint8_t value471 = *reinterpret_cast<const uint8_t*>(value201 + 0x8);
            *reinterpret_cast<uint64_t*>(value201) = callResult421;
            if (!(value471 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x8) = 1;
            }
        }
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value201);
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value601);
        const uint64_t callResult661 = (*reinterpret_cast<const MemberCallback_42*>(value631 + 0x2e0))(value601);
        const uint8_t value721 = *reinterpret_cast<const uint8_t*>(self + 0x8);
        *reinterpret_cast<uint64_t*>(self) = callResult661;
        if (!(value721 != 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x8) = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_711500ec_operator_call

// @f4 0x140ade540  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_773cb59d_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct NiRefObject;
struct Object7;

struct Object
{
    Object5* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object7
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
Object3* BSTCachedCalculation_lambda_b43d9181_operator_call(void*);

Object* BSTCachedCalculation_lambda_773cb59d_operator_call(Object* apArg1)
{
    Object4* tmp;
    int tmp2;
    Object2* value4;
    Object2* value;
    Object3* result;
    void* result2;
    Object5* value8;
    void* value7;
    NiRefObject* sub;
    long result3;
    void* result4;
    int value15;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = BSTCachedCalculation_lambda_b43d9181_operator_call(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->m0;
            }
            else
            {
                value->m0 = result->m0;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp2 = value4->m0;
        tmp = 0;
        result2 = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&tmp2, &tmp);
        if (apArg1->m8 != 0)
        {
            if (apArg1->m0 == (void*)tmp)
            {
                goto L_bc;
            }
            value8 = apArg1->m0;
            if (tmp != 0)
            {
                value7 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value8 = (Object5*)value7;
            }
            apArg1->m0 = (Object5*)tmp;
            if (value8 == 0)
            {
                goto L_bc;
            }
            sub = (NiRefObject*)&value8->m20;
            result3 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
            if (((result3) & 0x3ff) == 0)
            {
                result4 = sub->DeleteThis();
            }
        }
        else
        {
            apArg1->m0 = (Object5*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object5*)tmp;
            apArg1->m8 = 1;
        }
        L_bc: ;
        value15 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m_uiRefCount);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->DeleteThis();
            }
            value15 = result5;
        }
    }
    return apArg1;
}
}   // namespace ns_BSTCachedCalculation_lambda_773cb59d_operator_call

// @f4 0x140ade680  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_a6951061_operator_call {
// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_lambda_ba986178_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

struct FlagsView_2d0 {
    char unk[0x2d0];
    uint32_t flags;  // 2d0
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_ba986178_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_lambda_a6951061_operator_call(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, ((reinterpret_cast<FlagsView_2d0*>(GetCached(cache))->flags >> 26) & 1) != 0);
    }
    return test;
}
}   // namespace ns_BSTCachedCalculation_lambda_a6951061_operator_call

// @f4 0x140ade6f0  bscore/bstcachedcalculation.h:54
struct OptionalFloat
{
    float value;
    bool hasValue;

    void Set(float newValue)
    {
        if (hasValue)
        {
            value = newValue;
        }
        else
        {
            value = newValue;
            hasValue = true;
        }
    }
};

struct FloatSource
{
    void* owner;
    void* settings;
};

struct CachedFloat
{
    OptionalFloat result;
    FloatSource source;
};

float HUDTargetHealthModel_lambda_a988cd2d_operator_call(FloatSource* source);

const OptionalFloat& BSTCachedCalculation_lambda_a988cd2d_operator_call(CachedFloat* cache)
{
    if (!cache->result.hasValue)
        cache->result.Set(HUDTargetHealthModel_lambda_a988cd2d_operator_call(&cache->source));
    return cache->result;
}

// @f4 0x140ade730  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_aa5ded43_operator_call {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_lambda_ba986178_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the value up the first time and returns the
// cache.
CachedLookup* BSTCachedCalculation_lambda_aa5ded43_operator_call(CachedLookup* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_ba986178_operator_call(cache->source)));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_aa5ded43_operator_call

// @f4 0x140ade950  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_b540a6ac_operator_call {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x0.
struct CacheRecord_0 {
    uint32_t field;  // 0
};

CacheRecord_0* BSTCachedCalculation_lambda_b43d9181_operator_call(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_0 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08

    // Stores the value, constructing it when the cache was empty (an optional-style assignment).
    void Assign(const uint32_t& value)
    {
        if (present) {
            this->value = value;
        } else {
            this->value = value;
            present = true;
        }
    }
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_0* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_0* BSTCachedCalculation_lambda_b540a6ac_operator_call(CachedFieldU32_0* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_lambda_b43d9181_operator_call(cache->source)->field);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_b540a6ac_operator_call

// @f4 0x140ade990  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_b6076428_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct NiRefObject;
struct Object7;

struct Object
{
    Object5* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object7
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
Object3* BSTCachedCalculation_lambda_ab606b13_operator_call(void*);

Object* BSTCachedCalculation_lambda_b6076428_operator_call(Object* apArg1)
{
    Object4* tmp;
    void* value4;
    Object2* value;
    Object3* result;
    void* result2;
    Object5* value7;
    void* value6;
    NiRefObject* sub;
    long result3;
    void* result4;
    int value14;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = BSTCachedCalculation_lambda_ab606b13_operator_call(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->m0;
            }
            else
            {
                value->m0 = result->m0;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp = 0;
        result2 = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(value4, &tmp);
        if (apArg1->m8 != 0)
        {
            if (apArg1->m0 == (void*)tmp)
            {
                goto L_b4;
            }
            value7 = apArg1->m0;
            if (tmp != 0)
            {
                value6 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value7 = (Object5*)value6;
            }
            apArg1->m0 = (Object5*)tmp;
            if (value7 == 0)
            {
                goto L_b4;
            }
            sub = (NiRefObject*)&value7->m20;
            result3 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
            if (((result3) & 0x3ff) == 0)
            {
                result4 = sub->DeleteThis();
            }
        }
        else
        {
            apArg1->m0 = (Object5*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object5*)tmp;
            apArg1->m8 = 1;
        }
        L_b4: ;
        value14 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m_uiRefCount);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->DeleteThis();
            }
            value14 = result5;
        }
    }
    return apArg1;
}
}   // namespace ns_BSTCachedCalculation_lambda_b6076428_operator_call

// @f4 0x140adea80  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_b80b6739_operator_call {
struct CachedValue
{
    int value;
    bool initialized;
    void *source;
};

struct CachedResult
{
    bool value;
    bool initialized;
    CachedValue *source;
};

extern int iEnemyHealthDisplayAngle_uValue_str;
int HUDTargetHealthModel_lambda_0369d940_operator_call(void **source);

CachedResult *BSTCachedCalculation_lambda_b80b6739_operator_call(CachedResult *result)
{
    if (!result->initialized) {
        CachedValue *source = result->source;
        if (!source->initialized) {
            source->value = HUDTargetHealthModel_lambda_0369d940_operator_call(&source->source);
            if (!source->initialized)
                source->initialized = true;
        }
        result->value = abs(source->value) > iEnemyHealthDisplayAngle_uValue_str;
        if (!result->initialized)
            result->initialized = true;
    }
    return result;
}
}   // namespace ns_BSTCachedCalculation_lambda_b80b6739_operator_call

// @f4 0x140adeaf0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ba986178_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct NiRefObject;
struct Object7;

struct Object
{
    Object5* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object7
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
Object3* BSTCachedCalculation_lambda_c5b5acc7_operator_call(void*);

Object* BSTCachedCalculation_lambda_ba986178_operator_call(Object* apArg1)
{
    Object4* tmp;
    void* value4;
    Object2* value;
    Object3* result;
    void* result2;
    Object5* value7;
    void* value6;
    NiRefObject* sub;
    long result3;
    void* result4;
    int value14;
    Object7* sub2;
    long result5;
    void* result6;
    if (apArg1->m8 == 0)
    {
        value4 = apArg1->m10;
        if (apArg1->m10->m4 == 0)
        {
            value = apArg1->m10;
            result = BSTCachedCalculation_lambda_c5b5acc7_operator_call(apArg1->m10->m8);
            if (value->m4 != 0)
            {
                value->m0 = result->m0;
            }
            else
            {
                value->m0 = result->m0;
                value->m4 = 1;
            }
            value4 = value;
        }
        tmp = 0;
        result2 = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(value4, &tmp);
        if (apArg1->m8 != 0)
        {
            if (apArg1->m0 == (void*)tmp)
            {
                goto L_b4;
            }
            value7 = apArg1->m0;
            if (tmp != 0)
            {
                value6 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value7 = (Object5*)value6;
            }
            apArg1->m0 = (Object5*)tmp;
            if (value7 == 0)
            {
                goto L_b4;
            }
            sub = (NiRefObject*)&value7->m20;
            result3 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
            if (((result3) & 0x3ff) == 0)
            {
                result4 = sub->DeleteThis();
            }
        }
        else
        {
            apArg1->m0 = (Object5*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object5*)tmp;
            apArg1->m8 = 1;
        }
        L_b4: ;
        value14 = -1;
        if (tmp != 0)
        {
            sub2 = (Object7*)&tmp->m20;
            result5 = _InterlockedDecrement((long*)&sub2->m_uiRefCount);
            if (((result5) & 0x3ff) == 0)
            {
                result6 = sub2->DeleteThis();
            }
            value14 = result5;
        }
    }
    return apArg1;
}
}   // namespace ns_BSTCachedCalculation_lambda_ba986178_operator_call

// @f4 0x140adebe0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_bb52476c_operator_call {
struct Form {
    char pad[0x130];
    uint32_t flags;
};

struct Src {};

Form** BSTCachedCalculation_lambda_ba986178_operator_call(Src* src);
Form* GetAsActor_TESForm(Form* form);

struct LazyForm {
    Form* value;
    bool valid;
    Src* src;

    Form* Get()
    {
        if (!valid) {
            Form* v = GetAsActor_TESForm(*BSTCachedCalculation_lambda_ba986178_operator_call(src));
            value = v;
            if (!valid)
                valid = true;
        }
        return value;
    }
};

struct LazyFlag {
    bool value;
    bool valid;
    LazyForm* form;
};

LazyFlag* BSTCachedCalculation_lambda_bb52476c_operator_call(LazyFlag* self)
{
    if (!self->valid) {
        self->value = (self->form->Get()->flags & 0x1e0000) == 0xe0000;
        if (!self->valid)
            self->valid = true;
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_bb52476c_operator_call

// @f4 0x140adec60  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_bf069a7c_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct NiRefObject;
struct Object6;

struct Object
{
    Object4* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x98];
    unsigned char m98;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object6
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);

Object* BSTCachedCalculation_lambda_bf069a7c_operator_call(Object* apArg1)
{
    Object3* tmp;
    void* value;
    void* result;
    Object4* value4;
    void* value3;
    NiRefObject* sub;
    long result2;
    void* result3;
    Object6* sub2;
    void* result5;
    if (apArg1->m8 == 0)
    {
        value = &apArg1->m10->m98;
        tmp = 0;
        result = BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(value, &tmp);
        if (apArg1->m8 != 0)
        {
            if (apArg1->m0 == (void*)tmp)
            {
                goto L_9b;
            }
            value4 = apArg1->m0;
            if (tmp != 0)
            {
                value3 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value4 = (Object4*)value3;
            }
            apArg1->m0 = (Object4*)tmp;
            if (value4 == 0)
            {
                goto L_9b;
            }
            sub = (NiRefObject*)&value4->m20;
            result2 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
            if (((result2 - 1) & 0x3ff) == 0)
            {
                result3 = sub->DeleteThis();
            }
        }
        else
        {
            apArg1->m0 = (Object4*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object4*)tmp;
            apArg1->m8 = 1;
        }
        L_9b: ;
        if (tmp != 0)
        {
            sub2 = (Object6*)&tmp->m20;
            if (((_InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            {
                result5 = sub2->DeleteThis();
            }
        }
    }
    return apArg1;
}
}   // namespace ns_BSTCachedCalculation_lambda_bf069a7c_operator_call

// @f4 0x140adee20  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_c802a36f_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_c802a36f_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_c802a36f_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_c802a36f_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_c802a36f_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_c802a36f_operator_call

// @f4 0x140adee80  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_d21961f4_operator_call {
class LazySource;

float HUDTargetHealthModel_lambda_d21961f4_operator_call(void* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_addr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    char key[8];  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_addr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_addr8* BSTCachedCalculation_lambda_d21961f4_operator_call(LazyValue_f32_4_addr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDTargetHealthModel_lambda_d21961f4_operator_call(cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_d21961f4_operator_call

// @f4 0x140adefc0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_db3130bb_operator_call {
uint64_t GetAsActor_TESForm(uint64_t);
uint64_t TESObjectREFR_GetDisplayFullName(uint64_t);
uint64_t BSTCachedCalculation_lambda_bf069a7c_operator_call(uint64_t);
void BSFixedString_ctor_char(uint64_t, uint64_t);
void BSFixedString_ctor_3(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);
void BSFixedString_operator_assign_2(uint64_t, uint64_t);

int64_t BSTCachedCalculation_lambda_db3130bb_operator_call(int64_t self)
{
  uint64_t *value1;
  uint64_t *value2;
  uint64_t value3;
  uint8_t value4 [8];

  if (*(char *)(self + 8) == 0) {
    value1 = *(uint64_t **)(self + 0x10);
    if (*(char *)(value1 + 1) == 0) {
      value2 = (uint64_t *)BSTCachedCalculation_lambda_bf069a7c_operator_call((uint64_t)(value1[2]));
      value3 = GetAsActor_TESForm((uint64_t)(*value2));
      *value1 = value3;
      if (*(char *)(value1 + 1) == 0) {
        *(uint8_t *)(value1 + 1) = 1;
      }
    }
    value3 = TESObjectREFR_GetDisplayFullName((uint64_t)(*value1));
    BSFixedString_ctor_char((uint64_t)(value4), (uint64_t)(value3));
    if (*(char *)(self + 8) != 0) {
      BSFixedString_operator_assign_2((uint64_t)(self), (uint64_t)(value4));
      BSFixedString_dtor((uint64_t)(value4));
      return self;
    }
    BSFixedString_ctor_3((uint64_t)(self), (uint64_t)(value4));
    *(uint8_t *)(self + 8) = 1;
    BSFixedString_dtor((uint64_t)(value4));
  }
  return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_db3130bb_operator_call

// @f4 0x140adf060  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_dbafc51c_operator_call {
uint64_t Actor_IsInCombatWithActor(uint64_t, uint64_t);
uint64_t BSTCachedCalculation_lambda_bf069a7c_operator_call(uint64_t);
uint64_t GetAsActor_TESForm(uint64_t);

extern uint64_t pPlayer_2;

uint64_t BSTCachedCalculation_lambda_dbafc51c_operator_call(uint64_t self)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = pPlayer_2;
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
        if (!(value361 != 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value321 + 0x10);
            const uint64_t callResult461 = BSTCachedCalculation_lambda_bf069a7c_operator_call(value421);
            const uint64_t value511 = *reinterpret_cast<const uint64_t*>(callResult461);
            const uint64_t callResult541 = GetAsActor_TESForm(value511);
            const uint8_t value591 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
            *reinterpret_cast<uint64_t*>(value321) = callResult541;
            if (!(value591 != 0)) {
                *reinterpret_cast<uint8_t*>(value321 + 0x8) = 1;
            }
        }
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value321);
        const uint64_t callResult781 = Actor_IsInCombatWithActor(value721, value201);
        const uint8_t value831 = *reinterpret_cast<const uint8_t*>(self + 0x1);
        *reinterpret_cast<uint8_t*>(self) = static_cast<uint8_t>(callResult781);
        if (!(value831 != 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x1) = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_dbafc51c_operator_call

// @f4 0x140adf0e0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_dd470f01_operator_call {
uint64_t Actor_GetHostileToActor(uint64_t, uint64_t);
uint64_t BSTCachedCalculation_lambda_bf069a7c_operator_call(uint64_t);
uint64_t GetAsActor_TESForm(uint64_t);

extern uint64_t pPlayer_2;

uint64_t BSTCachedCalculation_lambda_dd470f01_operator_call(uint64_t self)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = pPlayer_2;
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint8_t value361 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
        if (!(value361 != 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value321 + 0x10);
            const uint64_t callResult461 = BSTCachedCalculation_lambda_bf069a7c_operator_call(value421);
            const uint64_t value511 = *reinterpret_cast<const uint64_t*>(callResult461);
            const uint64_t callResult541 = GetAsActor_TESForm(value511);
            const uint8_t value591 = *reinterpret_cast<const uint8_t*>(value321 + 0x8);
            *reinterpret_cast<uint64_t*>(value321) = callResult541;
            if (!(value591 != 0)) {
                *reinterpret_cast<uint8_t*>(value321 + 0x8) = 1;
            }
        }
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value321);
        const uint64_t callResult781 = Actor_GetHostileToActor(value721, value201);
        const uint8_t value831 = *reinterpret_cast<const uint8_t*>(self + 0x1);
        *reinterpret_cast<uint8_t*>(self) = static_cast<uint8_t>(callResult781);
        if (!(value831 != 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x1) = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_dd470f01_operator_call

// @f4 0x140adf160  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_de98560c_operator_call {
// src: reasoned name. A bool computed on first use from the object of the inner cache held at +8.
struct LazyObjectTest {
    bool value;              // 00
    bool present;            // 01
    char unk02[6];           // 02
    HeldLazyCache* inner;    // 08
};

CachedObject** BSTCachedCalculation_lambda_bf069a7c_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* GetAsActor_TESForm(CachedObject* object);  // resolves what the slot holds

bool ActorUtils_IsLegendaryNPC(CachedObject* object);  // the test

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(HeldLazyCache* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyObjectTest* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// Fills the cache on first use and returns the cached object.
inline CachedObject* GetCached(HeldLazyCache* cache)
{
    if (!cache->present) {
        AssignCached(cache, GetAsActor_TESForm(*BSTCachedCalculation_lambda_bf069a7c_operator_call(cache->source)));
    }
    return cache->value;
}

// src: reasoned name (one instance of a lazy cache template). Tests the inner cache's object the first time and
// returns the cache.
LazyObjectTest* BSTCachedCalculation_lambda_de98560c_operator_call(LazyObjectTest* test)
{
    if (!test->present) {
        HeldLazyCache* cache = test->inner;
        AssignCached(test, ActorUtils_IsLegendaryNPC(GetCached(cache)));
    }
    return test;
}
}   // namespace ns_BSTCachedCalculation_lambda_de98560c_operator_call

// @f4 0x140adf1d0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_e1ca7b0c_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_e1ca7b0c_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_e1ca7b0c_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_e1ca7b0c_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_e1ca7b0c_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_e1ca7b0c_operator_call

// @f4 0x140adf210  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ebed50ea_operator_call {
uint64_t HUDTargetHealthModel_lambda_80ecd673_operator_call(uint64_t);

uint64_t BSTCachedCalculation_lambda_ebed50ea_operator_call(uint64_t self)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value201 + 0x4);
        if (!(value241 != 0)) {
            const uint64_t value301 = *reinterpret_cast<const uint64_t*>(value201 + 0x8);
            const uint64_t callResult341 = HUDTargetHealthModel_lambda_80ecd673_operator_call(value301);
            const uint8_t value391 = *reinterpret_cast<const uint8_t*>(value201 + 0x4);
            *reinterpret_cast<uint32_t*>(value201) = static_cast<uint32_t>(callResult341);
            if (!(value391 != 0)) {
                *reinterpret_cast<uint8_t*>(value201 + 0x4) = 1;
            }
        }
        const uint64_t value511 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        const uint32_t value551 = *reinterpret_cast<const uint32_t*>(value511 + 0xa0);
        const uint32_t value611 = *reinterpret_cast<const uint32_t*>(value201);
        const uint8_t value711 = *reinterpret_cast<const uint8_t*>(self + 0x1);
        *reinterpret_cast<uint8_t*>(self) = static_cast<uint8_t>(static_cast<int32_t>(value611) <= static_cast<int32_t>(value551));
        if (!(value711 != 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x1) = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_ebed50ea_operator_call

// @f4 0x140adf280  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ede42fd1_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_ede42fd1_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_ede42fd1_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_ede42fd1_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_ede42fd1_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_ede42fd1_operator_call

// @f4 0x140adf2c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f736af1e_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_f736af1e_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_f736af1e_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_f736af1e_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_f736af1e_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_f736af1e_operator_call

// @f4 0x140adf300  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_fc4892b8_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_fc4892b8_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_fc4892b8_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_fc4892b8_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_fc4892b8_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_fc4892b8_operator_call

// @f4 0x140adf340  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ff05af96_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_ff05af96_operator_call();
};

uint8_t HUDTargetHealthModel_lambda_ff05af96_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_ff05af96_operator_call()
{
    if (!ready) {
        value = HUDTargetHealthModel_lambda_ff05af96_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_ff05af96_operator_call

// @f4 0x140adf380
namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerActivatePickRefEvent {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerActivatePickRefEvent: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerActivatePickRefEvent(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerActivatePickRefEvent

// @f4 0x140adf3d0
namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerAutoAimActorEvent {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerAutoAimActorEvent: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerAutoAimActorEvent(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_PlayerAutoAimActorEvent

// @f4 0x140adf420
namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_VATSCommandTargetEvent {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_VATSCommandTargetEvent: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_VATSCommandTargetEvent(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_VATSCommandTargetEvent

// @f4 0x140adf470
namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_VATSForcedEnemyHealthPercentEvent {
extern "C" {
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct Sink {
    uint32_t pad;
    uint8_t initialized;
};

// BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_VATSForcedEnemyHealthPercentEvent: clear the init flag and optionally register the sink.
void* BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_VATSForcedEnemyHealthPercentEvent(Sink* self, uint8_t flags)
{
    if (self->initialized) self->initialized = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_VATSForcedEnemyHealthPercentEvent

// @f4 0x140adf560  bscore/BSTValueEvent.h:400
namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_ClearValueIfHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSFixedString_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x18 bytes): destroying it releases what it holds.
struct KeptSourceValue_18 {
    ~KeptSourceValue_18() { BSFixedString_dtor(this); }

    char unk[0x18];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x20) under its spin lock at +0x28.
struct LockedValueSource_28_20 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_18> value;  // 8
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

void BSTValueEventSource_HUDEnemyHealthDisplayEvent_BroadcastEvent(LockedValueSource_28_20* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value and, when there was one, tells the sinks.
void BSTValueEventSource_HUDEnemyHealthDisplayEvent_ClearValueIfHasValue(LockedValueSource_28_20* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->value.present) {
        source->value.Reset();
        BSTValueEventSource_HUDEnemyHealthDisplayEvent_BroadcastEvent(source);
    }
}
}   // namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_ClearValueIfHasValue

// @f4 0x140adf5d0  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_PlayerActivatePickRefEvent_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}


template <int N, int M>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};


template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};


class PlayerActivatePickRefEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> {};


template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140adf5d0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData
BSTValueEventSink<PlayerActivatePickRefEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_PlayerActivatePickRefEvent_CopyEventData

// @f4 0x140adf670  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_PlayerAutoAimActorEvent_CopyEventData {
// The snapshot the function fills in.  src: reasoned name
struct StateSnapshot
{
    int m_iValue;              // +0x00
    volatile unsigned char m_bValid;    // +0x04
    char pad05[0x03];
    unsigned char m_ucFlags;   // +0x08
};

// The state being read.  src: reasoned name
struct StateObject
{
    char pad0[0x08];
    int m_iField8;              // +0x08
    unsigned char m_bFieldC;    // +0x0C
    char pad0D[0x03];
    unsigned char m_ucField10;  // +0x10
    char pad11[0x03];
    BSSpinLock m_lock;          // +0x14
};

// Takes the spin lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* aLock, int aMode);

// Atomically decrements.  src: reasoned name
extern "C" long _InterlockedDecrement(volatile long* aValue);

// Atomically exchanges when equal.  src: reasoned name
extern "C" long _InterlockedCompareExchange(volatile long* aValue, long aExchange, long aComparand);

// Reads a snapshot of the state under the lock.
// src: reasoned name
StateSnapshot& BSTValueEventSink_PlayerAutoAimActorEvent_CopyEventData(StateObject* self, StateSnapshot* aOut, int eActionFlag)
{
    BSSpinLock* lock = &self->m_lock;
    BSSpinLock_Lock(lock, 0);

    aOut->m_bValid = 0;
    if (self->m_bFieldC)
    {
        aOut->m_iValue = self->m_iField8;
        aOut->m_bValid = 1;
    }
    aOut->m_ucFlags = self->m_ucField10;

    if (0 != (eActionFlag & 1))
        self->m_ucField10 = 0;

    if (0 != (eActionFlag & 2))
    {
        if (self->m_bFieldC)
            self->m_bFieldC = 0;
    }

    if (lock)
    {
        long count = lock->lockCount;
        long next = count - 1;
        if (next == 0)
        {
            lock->owningThread = (unsigned int)next;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return *aOut;
}
}   // namespace ns_BSTValueEventSink_PlayerAutoAimActorEvent_CopyEventData

// @f4 0x140adf710  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_VATSCommandTargetEvent_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}


template <int N, int M>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};


template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};


class VATSCommandTargetEvent : public BSTValueEvent<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> {};


template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x140adf710
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData
BSTValueEventSink<VATSCommandTargetEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_VATSCommandTargetEvent_CopyEventData

// @f4 0x140adf7b0  bscore/BSTValueEvent.h:218
namespace ns_BSTValueEventSink_VATSForcedEnemyHealthPercentEvent_CopyEventData {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (&value) T(other.value);
            hasValue = true;
        }
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)

// The value type an event carries.  src: reasoned (4 bytes, from the copy)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<VATSForcedEnemyHealthPercentEvent> {
    typedef uint32_t Type;
};

// Receives a value event and keeps the latest value.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    // The latest value and whether an event came in since it was last read.  src: modding community (Buffout 4 PDB)
    struct BSTEventValueData {
        BSTOptional<typename BSTValueEventValue<Event>::Type> optionalValue;
        bool eventReceived;
    };

    virtual ~BSTValueEventSink();

    BSTEventValueData CopyEventData();

    BSTEventValueData eventData;
    BSSpinLock dataLock;
};

// A copy of the event data, taken under the lock.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::CopyEventData()
{
    BSAutoLock locker(dataLock);
    return eventData;
}
}   // namespace ns_BSTValueEventSink_VATSForcedEnemyHealthPercentEvent_CopyEventData

// @f4 0x140adfb90  bscore/BSTValueEvent.h:385
namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_QHasValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object with a flag at +0x20 guarded by the lock at +0x28.
struct LockedFlagF20L28 {
    char unk00[0x20];
    bool flag;            // 20
    char pad[0x7];
    BSSpinLock lock;      // 28
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_HUDEnemyHealthDisplayEvent_QHasValue(LockedFlagF20L28* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_QHasValue

// @f4 0x142a81b50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDTargetHealthModel {
extern float DEG_1_HUDTargetHealthModel;
extern float DEG_15_HUDTargetHealthModel;

// Derives one global setting from another at startup.
void init_DEG_15_HUDTargetHealthModel()
{
    DEG_15_HUDTargetHealthModel = DEG_1_HUDTargetHealthModel * 15.0f;
}
}   // namespace ns_init_DEG_15_HUDTargetHealthModel

// @f4 0x142a81b70  bscore/bscoremath.h:44
extern float DEG_TO_RAD_HUDTargetHealthModel;
extern float DEG_1_HUDTargetHealthModel;

void init_DEG_1_HUDTargetHealthModel()
{
    DEG_1_HUDTargetHealthModel = DEG_TO_RAD_HUDTargetHealthModel;
}

// @f4 0x142a81b90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDTargetHealthModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDTargetHealthModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDTargetHealthModel, 0);
}

// @f4 0x142a81ba0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDTargetHealthModel {
extern float fHk2BSScaleSC_HUDTargetHealthModel;
extern float fBS2HkScaleSC_HUDTargetHealthModel;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_HUDTargetHealthModel()
{
    fBS2HkScaleSC_HUDTargetHealthModel = 1.0f / fHk2BSScaleSC_HUDTargetHealthModel;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDTargetHealthModel

// @f4 0x142a81bc0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDTargetHealthModel {
extern float DEG_15_HUDTargetHealthModel;
extern float fMaxAngleToConsiderForwardC_HUDTargetHealthModel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDTargetHealthModel()
{
    fMaxAngleToConsiderForwardC_HUDTargetHealthModel = DEG_15_HUDTargetHealthModel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDTargetHealthModel

// @f4 0x142a81be0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDTargetHealthModel {
extern float DEG_1_HUDTargetHealthModel;
extern float fSmallAngleS_HUDTargetHealthModel;

void init_Movement_Constants_fSmallAngleS_HUDTargetHealthModel()
{
    fSmallAngleS_HUDTargetHealthModel = DEG_1_HUDTargetHealthModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDTargetHealthModel

// @f4 0x142a81c00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDTargetHealthModel {
extern float DEG_1_HUDTargetHealthModel;
extern float fSmallAngleSpeedS_HUDTargetHealthModel;

void init_Movement_Constants_fSmallAngleSpeedS_HUDTargetHealthModel()
{
    fSmallAngleSpeedS_HUDTargetHealthModel = DEG_1_HUDTargetHealthModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDTargetHealthModel

// @f4 0x142a81ce0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDTargetHealthModel {
extern float fBS2HkScaleSC_HUDTargetHealthModel;
extern float vBS2HkScaleSC_HUDTargetHealthModel;
extern float vBS2HkScaleSC_m128_f32_1_HUDTargetHealthModel;
extern float vBS2HkScaleSC_m128_f32_2_HUDTargetHealthModel;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_HUDTargetHealthModel()
{
    vBS2HkScaleSC_HUDTargetHealthModel = fBS2HkScaleSC_HUDTargetHealthModel;
    vBS2HkScaleSC_m128_f32_1_HUDTargetHealthModel = fBS2HkScaleSC_HUDTargetHealthModel;
    vBS2HkScaleSC_m128_f32_2_HUDTargetHealthModel = fBS2HkScaleSC_HUDTargetHealthModel;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDTargetHealthModel

// @f4 0x142a81d10  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDTargetHealthModel {
extern float fHk2BSScaleSC_HUDTargetHealthModel;
extern float vHk2BSScaleSC_HUDTargetHealthModel;
extern float vHk2BSScaleSC_m128_f32_1_HUDTargetHealthModel;
extern float vHk2BSScaleSC_m128_f32_2_HUDTargetHealthModel;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_HUDTargetHealthModel()
{
    vHk2BSScaleSC_HUDTargetHealthModel = fHk2BSScaleSC_HUDTargetHealthModel;
    vHk2BSScaleSC_m128_f32_1_HUDTargetHealthModel = fHk2BSScaleSC_HUDTargetHealthModel;
    vHk2BSScaleSC_m128_f32_2_HUDTargetHealthModel = fHk2BSScaleSC_HUDTargetHealthModel;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDTargetHealthModel

// @f4 0x142bcb320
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
