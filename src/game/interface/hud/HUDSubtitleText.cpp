// Functions of game/interface/hud/HUDSubtitleText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEvent.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/FixedString.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalSourceValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/ShowingLongSubtitleEvent.h"
#include "shared/ShowingWideSubtitleEvent.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "shared/UsesBSGFXFunctionHandler.h"
#include "BSTEventSource.h"
#include "MemoryManager.h"
#include "BSTEventSink.h"
#include "types/HUDSubtitleDisplayData.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140ad5aa0  game/interface/hud/HUDSubtitleText.cpp:144
extern "C" void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(void* self, int a, float b);
extern "C" void BSGFxShaderFXTarget_SetUseAlphaForDropshadow(void* self, bool a);
extern "C" void BSGFxShaderFXTarget_CreateAndSetFiltersToColor_uint(void* self, int a, int b, int c, float d);
extern "C" float real_3f800000;
extern "C" int uSubtitleB_uValue_str;
extern "C" int uSubtitleG_uValue_str;
extern "C" int uSubtitleR_uValue_str;

struct Cls {
    uint8_t unk00[0xf8];
    uint8_t unk_f8[0xb0];
    uint8_t unk_1a8[0x8];
};

extern "C" void HUDSubtitleText_SetColor(Cls* self)
{
    float f = real_3f800000;
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(&self->unk_f8, 2, f);
    BSGFxShaderFXTarget_SetUseAlphaForDropshadow(&self->unk_f8, true);
    BSGFxShaderFXTarget_CreateAndSetFiltersToColor_uint(&self->unk_1a8, uSubtitleR_uValue_str, uSubtitleG_uValue_str, uSubtitleB_uValue_str, f);
    BSGFxShaderFXTarget_SetUseAlphaForDropshadow(&self->unk_1a8, true);
}

// @f4 0x140ad5b30  game/interface/hud/HUDSubtitleText.cpp:34
namespace ns_GetDefaultFontSize {
struct Value
{
    void* value;
    uint32_t flags;
    uint32_t unk0C;
    void* object;
    uint64_t unk18;
};

struct Host
{
    uint64_t unk00;
    Value element;
};

struct Locals
{
    Value format;
    Value copy;
    Value scratch;
};

extern char str_defaultTextFormat[];
extern char str_size[];

extern "C" Value* BSGFxObject_GetMember(Value* parent, Value& out, const char* name);
extern "C" void BSGFxObject_ctor_Scaleform_Value(Value* dest, Value* src);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* first, Value* value, void* third);
extern "C" int BSGFxObject_GetMemberUInt(Value* value, const char* name);
extern "C" void BSTArray_dtor_BSGFxFunctionBase(void* out);

int GetDefaultFontSize(Host* arTextField)
{
    Locals locals;

    BSGFxObject_ctor_Scaleform_Value(&locals.copy, BSGFxObject_GetMember(&arTextField->element, locals.format, str_defaultTextFormat));

    bool formatEnabled = (locals.format.flags >> 6) & 1;
    if (formatEnabled)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(locals.format.value, &locals.format, locals.format.object);

    int result = BSGFxObject_GetMemberUInt(&locals.copy, str_size);

    BSTArray_dtor_BSGFxFunctionBase(&locals.scratch);

    bool copyEnabled = (locals.copy.flags >> 6) & 1;
    if (copyEnabled)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(locals.copy.value, &locals.copy, locals.copy.object);

    return result;
}
}   // namespace ns_GetDefaultFontSize

// @f4 0x140ad5be0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDSubtitleText_lambda_163d97e3_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDSubtitleText_lambda_163d97e3_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDSubtitleText_lambda_163d97e3_operator_call

// @f4 0x140ad5c60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDSubtitleText_lambda_d050b252_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDSubtitleText_lambda_d050b252_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDSubtitleText_lambda_d050b252_operator_call

// @f4 0x140ad5cf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDSubtitleText_lambda_d75a3172_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDSubtitleText_lambda_d75a3172_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDSubtitleText_lambda_d75a3172_operator_call

// @f4 0x140ad5d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDSubtitleText_lambda_d75a3172_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDSubtitleText_lambda_d75a3172_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDSubtitleText_lambda_d75a3172_helper_func_cdecl

// @f4 0x140ad5dc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDSubtitleText_lambda_efdf427d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDSubtitleText_lambda_efdf427d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDSubtitleText_lambda_efdf427d_operator_call

// @f4 0x140ad5de0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDSubtitleText_lambda_efdf427d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDSubtitleText_lambda_efdf427d_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDSubtitleText_lambda_efdf427d_helper_func_cdecl

// @f4 0x140ad5e90  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HUDSubtitleDisplayEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_HUDSubtitleDisplayEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDSubtitleDisplayEvent_ArrayEqualFunctor

// @f4 0x140ad5ee0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDSubtitleDisplayEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDSubtitleDisplayEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad5f30  bscore/bstarrayalg.h:197
namespace ns_Find_HUDSubtitleDisplayEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDSubtitleDisplayEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDSubtitleDisplayEvent_ArrayEqualFunctor

// @f4 0x140ad5f80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDSubtitleDisplayEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HUDSubtitleDisplayEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDSubtitleDisplayEvent

// @f4 0x140ad5fd0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDSubtitleDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDSubtitleDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDSubtitleDisplayEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDSubtitleDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDSubtitleDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDSubtitleDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad6000  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDSubtitleDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDSubtitleDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent;
void* BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDSubtitleDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent = BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDSubtitleDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad6030  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDSubtitleDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDSubtitleDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent;
void* BSTGlobalEvent_EventSource_ctor_HUDSubtitleDisplayEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDSubtitleDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDSubtitleDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDSubtitleDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad6060  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDSubtitleDisplayEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDSubtitleDisplayEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent;
void* BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_HUDSubtitleDisplayEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent = BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDSubtitleDisplayEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDSubtitleDisplayEvent

// @f4 0x140ad6090  bsmenu/components/BSGFxObject.h:193
namespace ns_BSGFxObject_InvokeAndReturnT_Scaleform_GFx_Value {
namespace Scaleform
{
namespace GFx
{

struct Value
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t pad0C;
    uint64_t mValue;
    uint64_t DataAux;
};

}
}


class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler
{
public:
    Scaleform::GFx::Value InvokeAndReturnT(const char* apMemberName);
};

extern "C" void BSTArray_dtor_BSGFxFunctionBase(void* array);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* objectInterface, Scaleform::GFx::Value* value, void* data);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objectInterface, Scaleform::GFx::Value* value, void* data);
extern "C" void BSGFxObject_ctor(Scaleform::GFx::Value* value);
extern "C" bool BSGFxObject_Invoke(BSGFxObject* obj, const char* memberName, Scaleform::GFx::Value* value);

// src: PC_PDB_2019 0x140ad6090
Scaleform::GFx::Value BSGFxObject::InvokeAndReturnT(const char* apMemberName)
{
    Scaleform::GFx::Value gfxReturn;
    uint8_t reserved[0x20];
    BSGFxObject_ctor(&gfxReturn);
    BSGFxObject_Invoke(this, apMemberName, &gfxReturn);

    Scaleform::GFx::Value result;
    uint32_t type = gfxReturn.Type;
    uint64_t value = gfxReturn.mValue;
    uint64_t dataAux = gfxReturn.DataAux;

    result.Type = type;
    result.pObjectInterface = nullptr;
    result.mValue = value;
    result.DataAux = dataAux;

    uint32_t flags = type;
    flags >>= 6;
    if (static_cast<uint8_t>(flags) & 1)
    {
        result.pObjectInterface = gfxReturn.pObjectInterface;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(gfxReturn.pObjectInterface, &result, reinterpret_cast<void*>(gfxReturn.mValue));
    }

    BSTArray_dtor_BSGFxFunctionBase(reserved);

    flags = gfxReturn.Type;
    flags >>= 6;
    if (static_cast<uint8_t>(flags) & 1)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(gfxReturn.pObjectInterface, &gfxReturn, reinterpret_cast<void*>(gfxReturn.mValue));
    }

    return result;
}
}   // namespace ns_BSGFxObject_InvokeAndReturnT_Scaleform_GFx_Value

// @f4 0x140ad6210  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HUDSubtitleDisplayEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent* a, const BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*& arValue, BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDSubtitleDisplayEvent_ArrayEqualFunctor

// @f4 0x140ad6270  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDSubtitleDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad62d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDSubtitleDisplayEvent_ArrayEqualFunctor {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTEventSink<HUDSubtitleDisplayEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDSubtitleDisplayEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDSubtitleDisplayEvent* a, const BSTEventSinkHUDSubtitleDisplayEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDSubtitleDisplayEventPtrArray& arArray, BSTEventSinkHUDSubtitleDisplayEvent*& arValue, BSTEventSinkHUDSubtitleDisplayEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHUDSubtitleDisplayEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HUDSubtitleDisplayEvent_ArrayEqualFunctor

// @f4 0x140ad6330  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDSubtitleDisplayEvent {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHUDSubtitleDisplayEventPtrArray& arArray, BSTEventSinkHUDSubtitleDisplayEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHUDSubtitleDisplayEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDSubtitleDisplayEvent

// @f4 0x140ad6390  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDSubtitleDisplayEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDSubtitleDisplayEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_HUDSubtitleDisplayEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDSubtitleDisplayEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_HUDSubtitleDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDSubtitleDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad63e0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ShowingLongSubtitleEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingLongSubtitleEvent[];
Manager* BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ctor(void* storage, void* source);
void BSTEventSource_ShowingLongSubtitleEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_ShowingLongSubtitleEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingLongSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent = manager;
    }
    BSTEventSource_ShowingLongSubtitleEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ShowingLongSubtitleEvent

// @f4 0x140ad6430  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ShowingWideSubtitleEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingWideSubtitleEvent[];
Manager* BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor(void* storage, void* source);
void BSTEventSource_ShowingWideSubtitleEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_ShowingWideSubtitleEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingWideSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent = manager;
    }
    BSTEventSource_ShowingWideSubtitleEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ShowingWideSubtitleEvent

// @f4 0x140ad6480  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_ShowingLongSubtitleEvent_HUDSubtitleText {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(void* storage, void* source);
void BSTEventSource_RegisterSink_ShowingLongSubtitleEvent(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_ShowingLongSubtitleEvent(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent = manager;
    }
    BSTEventSource_RegisterSink_ShowingLongSubtitleEvent(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_ShowingLongSubtitleEvent_HUDSubtitleText

// @f4 0x140ad65d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDSubtitleDisplayEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_HUDSubtitleDisplayEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_HUDSubtitleDisplayEvent

// @f4 0x140ad65f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HUDSubtitleDisplayEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HUDSubtitleDisplayEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDSubtitleDisplayEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140ad66a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AD66A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AD66A0();
};

// Starts unlocked with empty lists.
LockedLists140AD66A0::LockedLists140AD66A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_ctor

// @f4 0x140ad6710  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140AD6710 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AD6710();
};

// Starts unlocked with empty lists.
LockedLists140AD6710::LockedLists140AD6710() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_ctor

// @f4 0x140ad6780  bscore/BSTOptional.h:142
namespace ns_BSTOptional_HUDSubtitleDisplayData_ctor_HUDSubtitleText {
// src: reasoned name. An optional pair of strings: both strings and whether there are any (+0x10).
struct OptionalStringPairCopy {
    void* first;   // 00
    void* second;  // 08
    bool present;  // 10
};

void BSFixedStringCS_ctor_2(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of an optional's copy constructor, written out as a free function). Copies both
// strings when the other has a value; returns the copy.
OptionalStringPairCopy* BSTOptional_HUDSubtitleDisplayData_ctor_HUDSubtitleText(OptionalStringPairCopy* optional, const OptionalStringPairCopy* arRHS)
{
    optional->present = false;
    if (arRHS->present) {
        BSFixedStringCS_ctor_2(&optional->first, &arRHS->first);
        BSFixedStringCS_ctor_2(&optional->second, &arRHS->second);
        optional->present = true;
    }
    return optional;
}
}   // namespace ns_BSTOptional_HUDSubtitleDisplayData_ctor_HUDSubtitleText

// @f4 0x140ad68b0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_HUDSubtitleDisplayEvent_ctor {
// vtable of BSTValueEventSink<HUDSubtitleDisplayEvent> (src: RTTI)
extern const void* const BSTValueEventSink_HUDSubtitleDisplayEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_HUDSubtitleDisplayEvent_vftable) {}
};

// BSTValueEventSink<HUDSubtitleDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDSubtitleDisplayEvent {
public: // members
    BSTValueEventSink_HUDSubtitleDisplayEvent();

    SinkVtableSlot vtable;
    uint8_t value[16];
    SinkFlag hasValue;
    uint8_t pad19[7];
    SinkFlag pending;
    uint8_t pad21[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDSubtitleDisplayEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDSubtitleDisplayEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_HUDSubtitleDisplayEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_HUDSubtitleDisplayEvent_RegisterSink(void* source, BSTValueEventSink_HUDSubtitleDisplayEvent* sink);
void BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_Notify(void* source, BSTValueEventSink_HUDSubtitleDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDSubtitleDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDSubtitleDisplayEvent::BSTValueEventSink_HUDSubtitleDisplayEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDSubtitleDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent = source;
    }
    BSTEventSource_HUDSubtitleDisplayEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDSubtitleDisplayEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_HUDSubtitleDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDSubtitleDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_HUDSubtitleDisplayEvent_ctor

// @f4 0x140ad6960  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_ctor {
// The event type the source holds.  src: RTTI
class ShowingLongSubtitleEvent {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent;
extern HubKey* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
EventHub* BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(void* storage, void* key);
void BSTEventSource_RegisterSink_ShowingLongSubtitleEvent(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_ShowingLongSubtitleEvent_BroadcastEvent(BSTValueEventSource<ShowingLongSubtitleEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<ShowingLongSubtitleEvent>::BSTValueEventSource(const ShowingLongSubtitleEvent& initial)
    : current(initial)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent = BSTGlobalEvent_EventSource_ctor_ShowingLongSubtitleEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingLongSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->key);
    BSTEventSource_RegisterSink_ShowingLongSubtitleEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent->dispatcher, this);
    BSTValueEventSource_ShowingLongSubtitleEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_ctor

// @f4 0x140ad69e0  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_ctor {
// The event type the source holds.  src: RTTI
class ShowingWideSubtitleEvent {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingWideSubtitleEvent;
extern HubKey* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
EventHub* BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent(void* storage, void* key);
void BSTEventSource_RegisterSink_ShowingWideSubtitleEvent(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_ShowingWideSubtitleEvent_BroadcastEvent(BSTValueEventSource<ShowingWideSubtitleEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<ShowingWideSubtitleEvent>::BSTValueEventSource(const ShowingWideSubtitleEvent& initial)
    : current(initial)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent = BSTGlobalEvent_EventSource_ctor_ShowingWideSubtitleEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingWideSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->key);
    BSTEventSource_RegisterSink_ShowingWideSubtitleEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent->dispatcher, this);
    BSTValueEventSource_ShowingWideSubtitleEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_ctor

// @f4 0x140ad6bd0
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDSubtitleDisplayEvent {
// src: reasoned name. An optional pair of strings (flag at +0x10) followed by a byte at +0x18.
struct OptionalStringPairWithByte {
    void* first;      // 00
    void* second;     // 08
    bool present;     // 10
    char unk11[7];    // 11
    uint8_t trailing; // 18
};

void BSFixedStringCS_ctor_2(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings when
// the other has a value, then the trailing byte; returns the copy.
OptionalStringPairWithByte* BSTValueEventSink_BSTEventValueData_ctor_HUDSubtitleDisplayEvent(OptionalStringPairWithByte* optional, const OptionalStringPairWithByte* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedStringCS_ctor_2(&optional->first, &other->first);
        BSFixedStringCS_ctor_2(&optional->second, &other->second);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDSubtitleDisplayEvent

// @f4 0x140ad6c30
namespace ns_HUDSubtitleDisplayData_ctor_HUDSubtitleText {
void BSFixedStringCS_ctor_2(NiObject* object1, NiObject* object2);

NiObject* HUDSubtitleDisplayData_ctor_HUDSubtitleText(NiObject* object1, NiObject* object2)
{
    BSFixedStringCS_ctor_2(object1, object2);
    BSFixedStringCS_ctor_2(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace ns_HUDSubtitleDisplayData_ctor_HUDSubtitleText

// @f4 0x140ad6ca0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDSubtitleDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HUDSubtitleDisplayEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::BSTArray_dtor_HUDSubtitleDisplayEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HUDSubtitleDisplayEvent

// @f4 0x140ad6ce0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HUDSubtitleDisplayEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HUDSubtitleDisplayEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDSubtitleDisplayEventPtrArray::BSTArray_BSTEventSink_HUDSubtitleDisplayEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HUDSubtitleDisplayEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140ad6db0
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_dtor

// @f4 0x140ad6e50
namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_HUDSubtitleDisplayEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_dtor

// @f4 0x140ad6ef0  bscore/BSTOptional.h:178
namespace ns_BSTOptional_HUDSubtitleDisplayData_dtor {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTOptional_HUDSubtitleDisplayData_dtor(char* self)
{
    uint8_t value1 = *((self + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((self + 0x8));
        BSFixedStringCS_dtor(self);
        *((self + 0x10)) = 0;
    }
}
}   // namespace ns_BSTOptional_HUDSubtitleDisplayData_dtor

// @f4 0x140ad6fe0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_dtor {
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


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingLongSubtitleEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent;  // where requests come from

void BSTEventSource_UnregisterSink_ShowingLongSubtitleEvent(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_ShowingLongSubtitleEvent_BroadcastEvent(BSTValueEventSource<ShowingLongSubtitleEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingLongSubtitleEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent) {
        BSTEventSource_UnregisterSink_ShowingLongSubtitleEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingLongSubtitleEvent->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_ShowingLongSubtitleEvent_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingLongSubtitleEvent>'s destructor, written out as a free function).
void BSTValueEventSource_ShowingLongSubtitleEvent_dtor(BSTValueEventSource<ShowingLongSubtitleEvent>* source)
{
    source->BSTValueEventSource<ShowingLongSubtitleEvent>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_dtor

// @f4 0x140ad7070  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_dtor {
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


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingWideSubtitleEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent;  // where requests come from

void BSTEventSource_UnregisterSink_ShowingWideSubtitleEvent(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_ShowingWideSubtitleEvent_BroadcastEvent(BSTValueEventSource<ShowingWideSubtitleEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingWideSubtitleEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent) {
        BSTEventSource_UnregisterSink_ShowingWideSubtitleEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingWideSubtitleEvent->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_ShowingWideSubtitleEvent_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingWideSubtitleEvent>'s destructor, written out as a free function).
void BSTValueEventSource_ShowingWideSubtitleEvent_dtor(BSTValueEventSource<ShowingWideSubtitleEvent>* source)
{
    source->BSTValueEventSource<ShowingWideSubtitleEvent>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_dtor

// @f4 0x140ad7100
namespace ns_BSTGlobalEvent_EventSource_dtor_HUDSubtitleDisplayEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_dtor_HUDSubtitleDisplayEvent();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_dtor_HUDSubtitleDisplayEvent()
{
    BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_HUDSubtitleDisplayEvent

// @f4 0x140ad7130
namespace ns_BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_HUDSubtitleDisplayEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_dtor()
{
    BSTEventSource_HUDSubtitleDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_dtor

// @f4 0x140ad7160
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDSubtitleDisplayEvent {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEventSink_BSTEventValueData_dtor_HUDSubtitleDisplayEvent(char* self)
{
    uint8_t value1 = *((self + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((self + 0x8));
        BSFixedStringCS_dtor(self);
        *((self + 0x10)) = 0;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDSubtitleDisplayEvent

// @f4 0x140ad7190
namespace ns_HUDSubtitleDisplayData_dtor {

void BSFixedStringCS_dtor(HUDSubtitleDisplayData* obj);

void HUDSubtitleDisplayData_dtor(HUDSubtitleDisplayData* obj)
{
    BSFixedStringCS_dtor(reinterpret_cast<HUDSubtitleDisplayData*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedStringCS_dtor(obj);
}
}   // namespace ns_HUDSubtitleDisplayData_dtor

// @f4 0x140ad7280  bscore/BSTOptional.h:200
namespace ns_BSTOptional_HUDSubtitleDisplayData_operator_assign {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringPair {
    void* first;   // 00 (a BSFixedString)
    void* second;  // 08 (a BSFixedString)
};

void BSFixedStringCS_operator_assign(void* string, const void* other);  // BSFixedString::operator=
void BSFixedStringCS_ctor_2(void* string, const void* other);  // BSFixedString's copy constructor
void BSFixedStringCS_dtor(void* string);                     // BSFixedString's destructor

// src: reasoned name. An optional pair of strings: the value and whether there is one.
struct OptionalStringPair {
    PooledStringPair value;  // 00
    bool present;            // 10
};

// src: reasoned name (the copy assignment of an optional two-string event value, one instance of the template).
// Copies or constructs both strings from the other value, or destroys them (second first) when the other is
// empty; returns this.
OptionalStringPair* BSTOptional_HUDSubtitleDisplayData_operator_assign(OptionalStringPair* self, const OptionalStringPair* arRHS)
{
    if (arRHS != self) {
        if (arRHS->present) {
            if (self->present) {
                BSFixedStringCS_operator_assign(&self->value.first, &arRHS->value.first);
                BSFixedStringCS_operator_assign(&self->value.second, &arRHS->value.second);
            } else {
                BSFixedStringCS_ctor_2(&self->value.first, &arRHS->value.first);
                BSFixedStringCS_ctor_2(&self->value.second, &arRHS->value.second);
                self->present = true;
            }
        } else if (self->present) {
            BSFixedStringCS_dtor(&self->value.second);
            BSFixedStringCS_dtor(&self->value.first);
            self->present = false;
        }
    }
    return self;
}
}   // namespace ns_BSTOptional_HUDSubtitleDisplayData_operator_assign

// @f4 0x140ad7310
namespace ns_HUDSubtitleDisplayData_operator_assign {
void BSFixedStringCS_operator_assign(NiObject* object1, NiObject* object2);

NiObject* HUDSubtitleDisplayData_operator_assign(NiObject* object1, NiObject* object2)
{
    BSFixedStringCS_operator_assign(object1, object2);
    BSFixedStringCS_operator_assign(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace ns_HUDSubtitleDisplayData_operator_assign

// @f4 0x140ad7420
namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingLongSubtitleEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_ShowingLongSubtitleEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_ShowingLongSubtitleEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_ShowingLongSubtitleEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_ShowingLongSubtitleEvent

// @f4 0x140ad7470
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_ShowingWideSubtitleEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_ShowingWideSubtitleEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_ShowingWideSubtitleEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140ad74c0
namespace ns_BSTEventSink_HUDSubtitleDisplayEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDSubtitleDisplayEvent;

// src: RTTI (BSTEventSink<HUDSubtitleDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDSubtitleDisplayEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDSubtitleDisplayEvent>::BSTEventSink_HUDSubtitleDisplayEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDSubtitleDisplayEvent_scalar_deleting_dtor

// @f4 0x140ad75c0
namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_ShowingLongSubtitleEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_ShowingLongSubtitleEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_ShowingLongSubtitleEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_scalar_deleting_dtor

// @f4 0x140ad7620
namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_ShowingWideSubtitleEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_ShowingWideSubtitleEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_ShowingWideSubtitleEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_scalar_deleting_dtor

// @f4 0x140ad7680
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDSubtitleDisplayEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDSubtitleDisplayEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDSubtitleDisplayEvent(uint32_t flags)
{
    BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDSubtitleDisplayEvent

// @f4 0x140ad76f0
namespace ns_BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_HUDSubtitleDisplayEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDSubtitleDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDSubtitleDisplayEvent(void* object, uint32_t flags) {
    BSTEventSource_HUDSubtitleDisplayEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_scalar_deleting_dtor

// @f4 0x140ad7760
namespace ns_HUDSubtitleDisplayData_scalar_deleting_dtor {
// HUDSubtitleDisplayData_scalar_deleting_dtor  // src: reasoned name from the call pattern (unregister/lock release)
void BSFixedStringCS_dtor(void* object);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

struct HUDSubtitleDisplayData {
    int unk00;
    int unk04;
    int unk08;
};

HUDSubtitleDisplayData* HUDSubtitleDisplayData_scalar_deleting_dtor(HUDSubtitleDisplayData* self, int flags)
{
    BSFixedStringCS_dtor(&self->unk08);
    BSFixedStringCS_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_HUDSubtitleDisplayData_scalar_deleting_dtor

// @f4 0x140ad77d0
namespace ns_HUDSubtitleText_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDSubtitleText_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDSubtitleText_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDSubtitleText_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDSubtitleText_scalar_deleting_dtor

// @f4 0x140ad7830  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HUDSubtitleDisplayEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_HUDSubtitleDisplayEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_HUDSubtitleDisplayEvent

// @f4 0x140ad7890  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDSubtitleDisplayEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDSubtitleDisplayEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDSubtitleDisplayEvent_BSTArrayHeapAllocator_Add

// @f4 0x140ad78f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDSubtitleDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad7930  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDSubtitleDisplayEvent {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDSubtitleDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDSubtitleDisplayEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDSubtitleDisplayEvent

// @f4 0x140ad7970  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_BroadcastEvent {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingLongSubtitleEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ctor(void* table, char* name);
void BSTEventSource_ShowingLongSubtitleEvent_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_ShowingLongSubtitleEvent_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent = BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingLongSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingLongSubtitleEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent = BSTGlobalEvent_EventSource_ShowingLongSubtitleEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingLongSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ShowingLongSubtitleEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ShowingLongSubtitleEvent->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_BroadcastEvent

// @f4 0x140ad7a40  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_BroadcastEvent {
// BSTOptional<bool>  // src: PDB 1.10.155
struct BSTOptionalBool {
    char value;      // +0x00
    bool hasValue;   // +0x01
};

// ShowingWideSubtitleEvent : BSTValueEvent<bool>  // src: PDB 1.10.155
struct ShowingWideSubtitleEvent {
    BSTOptionalBool OptionalValue;   // +0x00
};

// BSTValueEventSource<ShowingWideSubtitleEvent>  // src: PDB 1.10.155
struct ShowingWideSubtitleEventSource {
    void* vftable;                        // +0x00
    BSTOptionalBool OptionalValue;        // +0x08
    BSSpinLock DataLock;                  // +0x0C
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingWideSubtitleEvent[];

void BSSpinLock_Lock(BSSpinLock* lock, bool wait);                       // BSSpinLock::Lock
unsigned __int64 BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor(unsigned char* buffer, unsigned __int64 killer); // BSTGlobalEvent::EventSource ctor
void BSTEventSource_ShowingWideSubtitleEvent_Notify(unsigned __int64 source, const ShowingWideSubtitleEvent* event); // BSTEventSource::Notify

// BSTValueEventSource<ShowingWideSubtitleEvent>::BroadcastEvent  // src: PDB 1.10.155
void BSTValueEventSource_ShowingWideSubtitleEvent_BroadcastEvent(ShowingWideSubtitleEventSource* source)
{
    BSSpinLock* lock = &source->DataLock;
    BSSpinLock_Lock(lock, false);
    if (source->OptionalValue.hasValue) {
        ShowingWideSubtitleEvent event;
        event.OptionalValue.hasValue = true;
        event.OptionalValue.value = source->OptionalValue.value;
        unsigned __int64 sender = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
        if (sender == 0) {
            sender = BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingWideSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent = sender;
        }
        BSTEventSource_ShowingWideSubtitleEvent_Notify(sender + 0x10, &event);
    } else {
        ShowingWideSubtitleEvent event;
        event.OptionalValue.hasValue = false;
        unsigned __int64 sender = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent;
        if (sender == 0) {
            sender = BSTGlobalEvent_EventSource_ShowingWideSubtitleEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingWideSubtitleEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_ShowingWideSubtitleEvent = sender;
        }
        BSTEventSource_ShowingWideSubtitleEvent_Notify(sender + 0x10, &event);
    }
    if (lock != 0) {
        uint32_t count = lock->lockCount;
        uint32_t updated = count - 1;
        if (updated == 0) {
            lock->owningThread = updated;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount,
                                        static_cast<long>(updated), static_cast<long>(count));
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_BroadcastEvent

// @f4 0x140ad7b10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDSubtitleDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad7b40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_HUDSubtitleDisplayEvent {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDSubtitleDisplayEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_HUDSubtitleDisplayEvent

// @f4 0x140ad7b70  bscore/BSTOptional.h:187
namespace ns_BSTOptional_HUDSubtitleDisplayData_ClearValue {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTOptional_HUDSubtitleDisplayData_ClearValue(char* self)
{
    uint8_t value1 = *((self + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((self + 0x8));
        BSFixedStringCS_dtor(self);
        *((self + 0x10)) = 0;
    }
}
}   // namespace ns_BSTOptional_HUDSubtitleDisplayData_ClearValue

// @f4 0x140ad7ba0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_ClearValue {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_ShowingLongSubtitleEvent_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ShowingLongSubtitleEvent_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_ShowingLongSubtitleEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_ClearValue

// @f4 0x140ad7c00  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_ClearValue {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_ShowingWideSubtitleEvent_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ShowingWideSubtitleEvent_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_ShowingWideSubtitleEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_ClearValue

// @f4 0x140ad7d40  bscore/BSTOptional.h:348
namespace ns_BSTOptional_HUDSubtitleDisplayData_Create {
// BSFixedString copy constructor.
void BSFixedStringCS_ctor_2(FixedString* string, const FixedString* source);

// A pair of names and a "set" flag.
struct NamePair {
    FixedString first;   // 00
    FixedString second;  // 08
    bool set;                     // 10
};

// Copy-construct the names of `source` into `pair` (when there is storage) and mark it set.
void BSTOptional_HUDSubtitleDisplayData_Create(NamePair* pair, const NamePair* arValue)
{
    if (pair != NULL)
    {
        BSFixedStringCS_ctor_2(&pair->first, &arValue->first);
        BSFixedStringCS_ctor_2(&pair->second, &arValue->second);
    }
    pair->set = true;
}
}   // namespace ns_BSTOptional_HUDSubtitleDisplayData_Create

// @f4 0x140ad7dd0  bscore/BSTOptional.h:368
namespace ns_BSTOptional_HUDSubtitleDisplayData_DestructValue {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringValue {
    void* handle;  // 00
};

// src: reasoned name. An optional value made of two BSFixedStrings, and whether there is one.
struct OptionalPooledStringPair10 {
    PooledStringValue first;   // 00
    PooledStringValue second;  // 08
    bool present;              // 10
};

void BSFixedStringCS_dtor(PooledStringValue* string);  // BSFixedString's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases both
// strings (last first) and marks the optional empty.
void BSTOptional_HUDSubtitleDisplayData_DestructValue(OptionalPooledStringPair10* optional)
{
    BSFixedStringCS_dtor(&optional->second);
    BSFixedStringCS_dtor(&optional->first);
    optional->present = false;
}
}   // namespace ns_BSTOptional_HUDSubtitleDisplayData_DestructValue

// @f4 0x140ad7e00  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDSubtitleDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad7e30  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDSubtitleDisplayEvent {
// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent_global->~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad7e60  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDSubtitleDisplayEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad7e90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDSubtitleDisplayEvent {
// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent_global->~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDSubtitleDisplayEvent

// @f4 0x140ad7ec0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDSubtitleDisplayEvent {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad7ef0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_HUDSubtitleDisplayEvent {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDSubtitleDisplayEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDSubtitleDisplayEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HUDSubtitleDisplayEvent

// @f4 0x140ad7f20  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_Notify

// @f4 0x140ad8220  bscore/bstevent.h:207
namespace ns_BSTEventSource_ShowingLongSubtitleEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ShowingLongSubtitleEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ShowingLongSubtitleEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ShowingLongSubtitleEvent_Notify

// @f4 0x140ad8520  bscore/bstevent.h:207
namespace ns_BSTEventSource_ShowingWideSubtitleEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ShowingWideSubtitleEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ShowingWideSubtitleEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ShowingWideSubtitleEvent_Notify

// @f4 0x140ad8840  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_HUDSubtitleDisplayEvent_OnEventReceived {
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

// src: reasoned name. A value-event sink or source with a 0x18-byte optional value at +8, a flag at +0x20 and its
// lock at +0x28, seen as its fields.
struct LockedValueFields18 {
    void* vtable;      // 00
    char value[0x18];  // 08  the optional value (its flag is part of it)
    bool changed;      // 20
    char pad21[7];     // 21
    BSSpinLock lock;   // 28
};

void BSTOptional_HUDSubtitleDisplayData_operator_assign(void* value, const void* event) throw();  // assigns the optional value from the event

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, stores the value sent and marks it changed.
void BSTValueEventSink_HUDSubtitleDisplayEvent_OnEventReceived(LockedValueFields18* sink, const void* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    BSTOptional_HUDSubtitleDisplayData_operator_assign(sink->value, arRHS);
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_HUDSubtitleDisplayEvent_OnEventReceived

// @f4 0x140ad88b0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_HUDSubtitleDisplayEvent_ProcessEvent {
void BSTValueEventSink_HUDSubtitleDisplayEvent_OnEventReceived();

int BSTValueEventSink_HUDSubtitleDisplayEvent_ProcessEvent()
{
    BSTValueEventSink_HUDSubtitleDisplayEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_HUDSubtitleDisplayEvent_ProcessEvent

// @f4 0x140ad88c0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_ProcessEvent {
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



// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<ShowingLongSubtitleEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ShowingLongSubtitleEvent_ProcessEvent(BSTValueEventSource<ShowingLongSubtitleEvent>* source, const BSTValueRequestEvent<ShowingLongSubtitleEvent>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<ShowingLongSubtitleEvent>* requester = static_cast<ValueEventReceiver<ShowingLongSubtitleEvent>*>(arEvent->requester);
    if (source->value.present) {
        ValueEventReceiver<ShowingLongSubtitleEvent>::Send(requester, BSTValueEvent<ShowingLongSubtitleEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<ShowingLongSubtitleEvent>::Send(requester, BSTValueEvent<ShowingLongSubtitleEvent>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_ShowingLongSubtitleEvent_ProcessEvent

// @f4 0x140ad8960  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_ProcessEvent {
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



// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<ShowingWideSubtitleEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ShowingWideSubtitleEvent_ProcessEvent(BSTValueEventSource<ShowingWideSubtitleEvent>* source, const BSTValueRequestEvent<ShowingWideSubtitleEvent>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<ShowingWideSubtitleEvent>* requester = static_cast<ValueEventReceiver<ShowingWideSubtitleEvent>*>(arEvent->requester);
    if (source->value.present) {
        ValueEventReceiver<ShowingWideSubtitleEvent>::Send(requester, BSTValueEvent<ShowingWideSubtitleEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<ShowingWideSubtitleEvent>::Send(requester, BSTValueEvent<ShowingWideSubtitleEvent>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_ShowingWideSubtitleEvent_ProcessEvent

// @f4 0x140ad8a00  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDSubtitleDisplayEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDSubtitleDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDSubtitleDisplayEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDSubtitleDisplayEvent

// @f4 0x140ad8a40  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class HUDSubtitleDisplayEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDSubtitleDisplayEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDSubtitleDisplayEvent_ProcessEvent

// @f4 0x140ad8bb0  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_ShowingLongSubtitleEvent {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_ShowingLongSubtitleEvent(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_RegisterSink_ShowingLongSubtitleEvent

// @f4 0x140ad8d60  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_ShowingWideSubtitleEvent {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_RegisterSink_ShowingWideSubtitleEvent(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_RegisterSink_ShowingWideSubtitleEvent

// @f4 0x140ad8f10  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_HUDSubtitleDisplayEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_RegisterSink

// @f4 0x140ad90c0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDSubtitleDisplayEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140ad9120  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDSubtitleDisplayEvent {
void BSTArray_RemoveFast_BSTEventSink_HUDSubtitleDisplayEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDSubtitleDisplayEvent

// @f4 0x140ad9180  bscore/BSTOptional.h:242
namespace ns_BSTOptional_HUDSubtitleDisplayData_SetValue {
// src: reasoned name. Copies or moves a two-part object depending on a flag.
void BSFixedStringCS_operator_assign(void* a, void* b);
void BSFixedStringCS_ctor_2(void* a, void* b);

struct Pair
{
    uint8_t first[8];    // 0x00
    uint8_t second[8];   // 0x08
    bool flag;           // 0x10
    uint8_t pad[7];
};

void BSTOptional_HUDSubtitleDisplayData_SetValue(Pair* dst, Pair* arValue)
{
    if (dst->flag)
    {
        BSFixedStringCS_operator_assign(dst, arValue);
        BSFixedStringCS_operator_assign(&dst->second, &arValue->second);
    }
    else
    {
        BSFixedStringCS_ctor_2(dst, arValue);
        BSFixedStringCS_ctor_2(&dst->second, &arValue->second);
        dst->flag = true;
    }
}
}   // namespace ns_BSTOptional_HUDSubtitleDisplayData_SetValue

// @f4 0x140ad9340  bsmenu/components/BSGFxObject.h:44
namespace ns_BSGFxObject_ToGFxValue {
extern "C" void __fastcall Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct Tail {
    uint64_t f10;
    uint64_t f18;
};

struct Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    Obj(const Obj& o);
};

Obj::Obj(const Obj& arValue) {
    ptr = 0;
    flags = arValue.flags;
    tail = arValue.tail;
    if (arValue.IsOwned()) {
        void* p = arValue.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace ns_BSGFxObject_ToGFxValue

// @f4 0x140ad9390  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_ShowingLongSubtitleEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingLongSubtitleEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_ShowingLongSubtitleEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_ShowingLongSubtitleEvent

// @f4 0x140ad9530  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_ShowingWideSubtitleEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingWideSubtitleEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTValueRequestEvent_ShowingWideSubtitleEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_ShowingWideSubtitleEvent

// @f4 0x140ad96d0  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_HUDSubtitleDisplayEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_HUDSubtitleDisplayEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDSubtitleDisplayEvent_UnregisterSink

// @f4 0x142a81710  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDSubtitleText {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDSubtitleText();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDSubtitleText() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDSubtitleText);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDSubtitleText

// @f4 0x142a81740  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDSubtitleText()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a81750  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a817a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDSubtitleText {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDSubtitleText;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDSubtitleText()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDSubtitleText);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDSubtitleText

// @f4 0x142a817b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDSubtitleText {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDSubtitleText;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDSubtitleText()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDSubtitleText);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDSubtitleText

// @f4 0x142a817c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDSubtitleText[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDSubtitleText()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDSubtitleText, 0);
}

// @f4 0x142bcb0e0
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

// @f4 0x142bcb140
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDSubtitleText()
{
}

// @f4 0x142bcb150
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDSubtitleText {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDSubtitleText()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDSubtitleText
