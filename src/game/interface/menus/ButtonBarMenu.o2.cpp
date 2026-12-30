// Functions of game/interface/menus/ButtonBarMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "shared/AllocatorStub.h"
#include "shared/BSTArrayIterator.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "BSFixedString.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140b07020  bsmenu/components/BSGFxFunctionHandler.h:88
namespace ns_BSTFunction_ButtonHintDataWithClone_ctor {
extern uint8_t BSTFunction_ButtonHintDataWithClone_vftable[];
void BSGFxFunctionBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
BSTFunction_ButtonHintDataWithClone_ctor(uint64_t *self,int64_t arParentObject,uint64_t *apMemberFunc,uint64_t arFuncName,
             uint64_t arFlashTarget)

{
  int64_t value1;

  value1 = arParentObject;
  if (arParentObject != 0) {
    value1 = arParentObject + 0x20;
  }
  BSGFxFunctionBase_ctor((uint64_t)(self),(uint64_t)(value1),(uint64_t)(arFuncName),(uint64_t)(arFlashTarget));
  *self = (uint64_t)BSTFunction_ButtonHintDataWithClone_vftable;
  self[4] = *apMemberFunc;
  self[5] = apMemberFunc[1];
  self[6] = arParentObject;
  return self;
}
}   // namespace ns_BSTFunction_ButtonHintDataWithClone_ctor

// @f4 0x140b07090  bscore/BSTOptional.h:142
namespace ns_BSTOptional_SaveLoadMessageStringData_ctor_ButtonBarMenu {
// Copy helpers for the two interned name handles the record carries.
// src: reasoned name
extern "C" void BSFixedStringCS_ctor_2(void* destination, const void* source);
extern "C" void BSFixedString_ctor_2(void* destination, const void* source);

// A cached pair of interned engine names, guarded by a validity flag.
// src: reasoned name
struct NameRecord
{
    uint8_t m_auFirst[8];   // 0x00
    uint8_t m_auSecond[8];  // 0x08
    bool m_bValid;          // 0x10
};

// src: reasoned name — copies the names of a valid record into an empty one.
NameRecord* BSTOptional_SaveLoadMessageStringData_ctor_ButtonBarMenu(NameRecord* self, const NameRecord* arRHS)
{
    self->m_bValid = false;

    if (arRHS->m_bValid)
    {
        BSFixedStringCS_ctor_2(self->m_auFirst, arRHS->m_auFirst);
        BSFixedString_ctor_2(self->m_auSecond, arRHS->m_auSecond);
        self->m_bValid = true;
    }

    return self;
}
}   // namespace ns_BSTOptional_SaveLoadMessageStringData_ctor_ButtonBarMenu

// @f4 0x140b07140  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_SaveLoadMessageStringEvent_ctor {
// vtable of BSTValueEventSink<SaveLoadMessageStringEvent> (src: RTTI)
extern const void* const BSTValueEventSink_SaveLoadMessageStringEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_SaveLoadMessageStringEvent_vftable) {}
};

// BSTValueEventSink<SaveLoadMessageStringEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_SaveLoadMessageStringEvent {
public: // members
    BSTValueEventSink_SaveLoadMessageStringEvent();

    SinkVtableSlot vtable;
    uint8_t value[16];
    SinkFlag hasValue;
    uint8_t pad19[7];
    SinkFlag pending;
    uint8_t pad21[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_SaveLoadMessageStringEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_SaveLoadMessageStringEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_SaveLoadMessageStringEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_SaveLoadMessageStringEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_SaveLoadMessageStringEvent_RegisterSink(void* source, BSTValueEventSink_SaveLoadMessageStringEvent* sink);
void BSTEventSource_BSTValueRequestEvent_SaveLoadMessageStringEvent_Notify(void* source, BSTValueEventSink_SaveLoadMessageStringEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<SaveLoadMessageStringEvent> (registers with the value event source)
BSTValueEventSink_SaveLoadMessageStringEvent::BSTValueEventSink_SaveLoadMessageStringEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_SaveLoadMessageStringEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_SaveLoadMessageStringEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent = source;
    }
    BSTEventSource_SaveLoadMessageStringEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_SaveLoadMessageStringEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_SaveLoadMessageStringEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_SaveLoadMessageStringEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_SaveLoadMessageStringEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_SaveLoadMessageStringEvent_ctor

// @f4 0x140b072b0  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_ButtonBarMenu_g_pButtonBarMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_ButtonBarMenu_g_pButtonBarMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the ButtonBarMenu creator with the UI, creating the UI on first use.  src: STRING "ButtonBarMenu"
Registration* TMenuFactory_ButtonBarMenu_g_pButtonBarMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "ButtonBarMenu", TMenuFactory_ButtonBarMenu_g_pButtonBarMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_ButtonBarMenu_g_pButtonBarMenuNameA_ctor

// @f4 0x140b07380
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_SaveLoadMessageStringEvent {
extern "C" void BSFixedStringCS_ctor_2(void* self);
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct Obj {
    uint8_t unk00[8];
    BSFixedString str;
    uint8_t hasStr;
    uint8_t unk11[7];
    uint8_t flag18;
};

extern "C" Obj* BSTValueEventSink_BSTEventValueData_ctor_SaveLoadMessageStringEvent(Obj* self, Obj* other)
{
    self->hasStr = 0;
    if (other->hasStr != 0) {
        BSFixedStringCS_ctor_2(self);
        BSFixedString_ctor_2(&self->str, &other->str);
        self->hasStr = 1;
    }
    self->flag18 = other->flag18;
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_SaveLoadMessageStringEvent

// @f4 0x140b07400  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ButtonBarMenuUpdateEvent {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_dtor_ButtonBarMenuUpdateEvent(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_dtor_ButtonBarMenuUpdateEvent

// @f4 0x140b07440  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ButtonHintDataWithClone {
void BSTArray_Clear_ButtonHintDataWithClone(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_ButtonHintDataWithClone(void* apArg1)
{
    BSTArray_Clear_ButtonHintDataWithClone(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_ButtonHintDataWithClone

// @f4 0x140b074c0  bscore/bstevent.h:109
// Object whose vtable is installed here (src: RTTI BSTEventSink<SaveLoadMessageStringEvent>).
struct BSTEventSink_SaveLoadMessageStringEvent {
    const void* const* vtable;
};

// vtable of BSTEventSink<SaveLoadMessageStringEvent> (src: RTTI .?AV?$BSTEventSink@VSaveLoadMessageStringEvent@@@@)
extern const void* const BSTEventSink_SaveLoadMessageStringEvent_vftable[];

// src: RTTI (constructor of BSTEventSink<SaveLoadMessageStringEvent> with nothing to do but install its vtable)
void ConstructBSTEventSink_SaveLoadMessageStringEvent(BSTEventSink_SaveLoadMessageStringEvent* object)
{
    object->vtable = BSTEventSink_SaveLoadMessageStringEvent_vftable;
}

// @f4 0x140b074d0
namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_dtor {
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
void BSTEventSource_ButtonBarMenuUpdateEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_dtor

// @f4 0x140b07610
namespace ns_BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_ButtonBarMenuUpdateEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_dtor()
{
    BSTEventSource_ButtonBarMenuUpdateEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_dtor

// @f4 0x140b07640  VC/Memory:1398
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void ButtonHintDataVector_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_dtor_ButtonHintDataVector(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        ButtonHintDataVector_dtor(arg1);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, arg1, 0);
    }
}

// @f4 0x140b07690  VC/Memory:1398
namespace ns_std_unique_ptr_dtor_ButtonHintDataWithClone {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void ButtonHintData_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_dtor_ButtonHintDataWithClone(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        ButtonHintData_dtor((value1 + 0x98));
        ButtonHintData_dtor(value1);
        int value4 = MemoryManager_Instance_uiinitFence;
        if (value4 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
    }
}
}   // namespace ns_std_unique_ptr_dtor_ButtonHintDataWithClone

// @f4 0x140b076f0
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_SaveLoadMessageStringEvent {
class BSFixedString
{
public:
	~BSFixedString();
	void* pData;
};
void BSFixedStringCS_dtor(void* apThis);

void BSTValueEventSink_BSTEventValueData_dtor_SaveLoadMessageStringEvent(char* apThis)
{
	if (*(apThis + 0x10))
	{
		reinterpret_cast<BSFixedString*>(apThis + 8)->~BSFixedString();
		BSFixedStringCS_dtor(apThis);
		*(apThis + 0x10) = false;
	}
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_SaveLoadMessageStringEvent

// @f4 0x140b07720
namespace ns_ButtonHintDataVector_dtor {
uint64_t BSTArray_Clear_ButtonHintDataWithClone(uint64_t, uint8_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArray_dtor_BSGFxFunctionBase(uint64_t);
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

void ButtonHintDataVector_dtor(uint64_t self)
{
    BSTArray_Clear_ButtonHintDataWithClone((self + 0x58), 1);
    BSTArrayBase_dtor(self + 0x68);
    BSTArrayHeapAllocator_dtor(self + 0x58);
    const uint32_t value471 = *reinterpret_cast<const uint32_t*>(self + 0x40);
    if (!((static_cast<uint8_t>((value471 >> 6)) & 1) == 0)) {
        const uint64_t value591 = *reinterpret_cast<const uint64_t*>(self + 0x48);
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(self + 0x38);
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value631, self + 0x38, value591);
        *reinterpret_cast<uint64_t*>(self + 0x38) = static_cast<uint64_t>(0);
    }
    *reinterpret_cast<uint32_t*>(self + 0x40) = 0;
    BSTArray_dtor_BSGFxFunctionBase(self + 0x20);
    const uint32_t value921 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    if (!((static_cast<uint8_t>((value921 >> 6)) & 1) == 0)) {
        const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        const uint64_t value1061 = *reinterpret_cast<const uint64_t*>(self);
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value1061, self, value1021);
        *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    }
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
}
}   // namespace ns_ButtonHintDataVector_dtor

// @f4 0x140b077b0
namespace ns_ButtonHintDataWithClone_dtor {
// ButtonHintDataWithClone_dtor: runs ButtonHintData_dtor on its part at +0x98, then ButtonHintData_dtor on itself.
// src: reasoned (name unknown)
struct ButtonHintData {
    uint64_t pObjectInterface;  // 00

    void ButtonHintData_dtor();
};

struct ButtonHintDataWithClone {
    uint64_t pObjectInterface;  // 00
    uint64_t unk08;  // 08
    uint64_t mValue;  // 10
    uint64_t DataAux;  // 18
    uint64_t pFunctionsA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t PCKey;  // 38
    uint64_t ButtonText;  // 40
    uint64_t XenonButton;  // 48
    uint64_t PSNButton;  // 50
    uint64_t SecondaryPCKey;  // 58
    uint64_t SecondaryXenonButton;  // 60
    uint64_t SecondaryPSNButton;  // 68
    uint64_t unk70;  // 70
    uint64_t CallbackFunction;  // 78
    uint64_t SecondaryCallbackFunction;  // 80
    uint64_t DynamicMovieClipName;  // 88
    uint64_t unk90;  // 90
    ButtonHintData part;  // 98

    void ButtonHintData_dtor();
    void ButtonHintDataWithClone_dtor();
};

void ButtonHintDataWithClone::ButtonHintDataWithClone_dtor()
{
    part.ButtonHintData_dtor();
    ButtonHintData_dtor();
}
}   // namespace ns_ButtonHintDataWithClone_dtor

// @f4 0x140b077e0  bscore/BSTOptional.h:200
namespace ns_BSTOptional_SaveLoadMessageStringData_operator_assign {
void BSFixedString_dtor(char*);
void BSFixedStringCS_dtor(char*);
void BSFixedStringCS_ctor_2();
void BSFixedString_ctor_2(char*, char*);
void BSFixedStringCS_operator_assign();
void BSFixedString_operator_assign(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTOptional_SaveLoadMessageStringData_operator_assign(char* self, char* arRHS)
{
    if (arRHS != self) {
        uint8_t value1 = *((arRHS + 0x10));
        if (value1 != 0) {
            uint8_t value5 = *((self + 0x10));
            if (value5 != 0) {
                BSFixedStringCS_operator_assign();
                BSFixedString_operator_assign((self + 0x8), (arRHS + 0x8));
                return self;
            }
            BSFixedStringCS_ctor_2();
            BSFixedString_ctor_2((self + 0x8), (arRHS + 0x8));
            *((self + 0x10)) = 1;
            return self;
        }
        uint8_t value2 = *((self + 0x10));
        if (value2 != 0) {
            BSFixedString_dtor((self + 0x8));
            BSFixedStringCS_dtor(self);
            *((self + 0x10)) = 0;
        }
        return self;
    }
    return self;
}
}   // namespace ns_BSTOptional_SaveLoadMessageStringData_operator_assign

// @f4 0x140b07870  VC/Memory:1381
namespace ns_std_unique_ptr_operator_assign_ButtonHintDataVector {
void std_unique_ptr_reset_ButtonHintDataVector(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_unique_ptr_operator_assign_ButtonHintDataVector(char* self, char* _Right)
{
    if (self != _Right) {
        char* value1 = *reinterpret_cast<char**>(_Right);
        *reinterpret_cast<char**>(_Right) = 0;
        std_unique_ptr_reset_ButtonHintDataVector(self, value1);
    }
    return self;
}
}   // namespace ns_std_unique_ptr_operator_assign_ButtonHintDataVector

// @f4 0x140b07ad0  VC/Memory:1149
namespace ns_std_default_delete_ButtonHintDataVector_operator_call {
struct OwnedObject;

// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void ButtonHintDataVector_dtor(OwnedObject*);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void std_default_delete_ButtonHintDataVector_operator_call(void* unused, void* _Ptr)
{
    if (_Ptr == nullptr)
        return;

    ButtonHintDataVector_dtor((OwnedObject*)_Ptr);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_default_delete_ButtonHintDataVector_operator_call

// @f4 0x140b07b20  VC/Memory:1149
namespace ns_std_default_delete_ButtonHintDataWithClone_operator_call {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void ButtonHintData_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_default_delete_ButtonHintDataWithClone_operator_call(char* self, char* _Ptr)
{
    if (_Ptr != 0) {
        ButtonHintData_dtor((_Ptr + 0x98));
        ButtonHintData_dtor(_Ptr);
        int value3 = MemoryManager_Instance_uiinitFence;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(_Ptr, false);
    }
}
}   // namespace ns_std_default_delete_ButtonHintDataWithClone_operator_call

// @f4 0x140b07b90
namespace ns_BSTEventSink_ButtonBarMenuUpdateEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ButtonBarMenuUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VButtonBarMenuUpdateEvent@@@@)
template <>
class BSTEventSink<ButtonBarMenuUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ButtonBarMenuUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ButtonBarMenuUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ButtonBarMenuUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ButtonBarMenuUpdateEvent_scalar_deleting_dtor

// @f4 0x140b07be0
namespace ns_BSTEventSink_SaveLoadMessageStringEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class SaveLoadMessageStringEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VSaveLoadMessageStringEvent@@@@)
template <>
class BSTEventSink<SaveLoadMessageStringEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<SaveLoadMessageStringEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<SaveLoadMessageStringEvent>* object, unsigned int flags)
{
    object->BSTEventSink<SaveLoadMessageStringEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_SaveLoadMessageStringEvent_scalar_deleting_dtor

// @f4 0x140b07c30
extern const void* const BSTFunction_ButtonHintDataWithClone_vftable[];
void BSGFxFunctionBase_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfButtonHintDataWithClone; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfButtonHintDataWithClone(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSTFunction_ButtonHintDataWithClone_vftable;
    BSGFxFunctionBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x140b07d40
namespace ns_BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ButtonBarMenuUpdateEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfButtonBarMenuUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfButtonBarMenuUpdateEvent(void* object, uint32_t flags) {
    BSTEventSource_ButtonBarMenuUpdateEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_scalar_deleting_dtor

// @f4 0x140b07db0
namespace ns_std_unique_ptr_scalar_deleting_dtor_ButtonHintDataWithClone {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern int32_t MemoryManager_Instance_uiinitFence;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

struct ButtonHintData
{
	~ButtonHintData() { ButtonHintData_dtor(); }

	void ButtonHintData_dtor() throw();  // release

	uint8_t storage[0x98];
};

struct ButtonHintDataWithClone
{
	static void operator delete(void* a_block) { MemoryManager::GetSingleton().Deallocate(a_block, false); }

	ButtonHintData first;   // 00
	ButtonHintData ClonedButton;  // 98
};

// src: reasoned - scalar deleting destructor: frees the owned part set, then itself when bit 0 of a_flags is set.
struct PartSetOwner
{
	~PartSetOwner() { delete parts; }

	PartSetOwner* std_unique_ptr_scalar_deleting_dtor_ButtonHintDataWithClone(uint32_t a_flags);

	ButtonHintDataWithClone* parts;  // 00
};

PartSetOwner* PartSetOwner::std_unique_ptr_scalar_deleting_dtor_ButtonHintDataWithClone(uint32_t a_flags)
{
	this->~PartSetOwner();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_ButtonHintDataWithClone

// @f4 0x140b07e60
extern "C" void ButtonBarMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *ButtonBarMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::ButtonBarMenu_scalar_deleting_dtor(unsigned int flag)
{
    ButtonBarMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x140b07ea0
namespace ns_ButtonHintDataVector_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ButtonHintDataVector_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ButtonHintDataVector_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ButtonHintDataVector_dtor(apArg1, apArg2);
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
}   // namespace ns_ButtonHintDataVector_scalar_deleting_dtor

// @f4 0x140b07f00
namespace ns_ButtonHintDataWithClone_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct ButtonHintData
{
	char data[0x8];
};

struct ButtonHintDataWithClone
{
	char pad00[0x98];
	ButtonHintData ClonedButton;
};
void ButtonHintData_dtor(void* apThis);

ButtonHintDataWithClone* ButtonHintDataWithClone_scalar_deleting_dtor(ButtonHintDataWithClone* apThis, unsigned int auiFlags)
{
	ButtonHintData_dtor(&apThis->ClonedButton);
	ButtonHintData_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ButtonHintDataWithClone_scalar_deleting_dtor

// @f4 0x140b07f70  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ButtonBarMenuUpdateEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ButtonBarMenuUpdateEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_ButtonBarMenuUpdateEvent_BSTArrayHeapAllocator_Add

// @f4 0x140b07fd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ButtonBarMenuUpdateEvent {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkButtonBarMenuUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkButtonBarMenuUpdateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ButtonBarMenuUpdateEvent

// @f4 0x140b08010  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ButtonHintDataWithClone {
struct Std_unique_ptrButtonHintDataWithClone;  // std::unique_ptr<ButtonHintDataWithClone>

// BSTArray<std::unique_ptr<ButtonHintDataWithClone>, BSTArrayHeapAllocator>
struct Std_unique_ptrButtonHintDataWithCloneArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrButtonHintDataWithCloneArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<ButtonHintDataWithClone>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ButtonHintDataWithClone

// @f4 0x140b08060  bsmenu/components/BSGFxFunctionHandler.h:98
struct VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int32_t unk28;
    void* unk30;
};

void BSTFunction_ButtonHintDataWithClone_CallFlashFunction(void* self)
{
    VirtualTable* vtable = static_cast<VirtualTable*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}

// @f4 0x140b08070  bsmenu/IMenu.h:84
// The object whose mask word sits at 0x58.
struct UnkMaskHolder
{
    uint64_t unk000; // 000
    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050

    uint32_t unk058; // 058
};

// Whether any of the given bits is set in the object's mask word.
bool IMenu_CheckFlags(UnkMaskHolder* holder, uint32_t mask)
{
    return (holder->unk058 & mask) > 0;
}

// @f4 0x140b08080  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ButtonBarMenuUpdateEvent {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkButtonBarMenuUpdateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ButtonBarMenuUpdateEvent

// @f4 0x140b080b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ButtonHintDataWithClone {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void ButtonHintData_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_Clear_ButtonHintDataWithClone(int64_t *self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;
  int64_t *value3;

  value3 = (int64_t *)*self;
  if (value3 != (int64_t *)0x0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        value1 = *value3;
        if (value1 != 0) {
          ButtonHintData_dtor((uint64_t)(value1 + 0x98));
          ButtonHintData_dtor((uint64_t)(value1));
          if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
          }
          MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
        }
        value3 = value3 + 1;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_ButtonHintDataWithClone

// @f4 0x140b08300  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ButtonHintDataWithClone {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void*, int*);
extern "C" void ButtonHintData_dtor(void* object);

void MemoryManager_Deallocate(void*, void*, bool);

struct Object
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
};

struct Container
{
    Object** objects;
};

void BSTArray_DestructItems_ButtonHintDataWithClone(Container* container, uint32_t aiStartIndex, uint32_t aiCount)
{
    Object** slot = &container->objects[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        Object* object = *slot;
        if (object != 0)
        {
            ButtonHintData_dtor(&object->unk98);
            ButtonHintData_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_DestructItems_ButtonHintDataWithClone

// @f4 0x140b083c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_ButtonBarMenuUpdateEvent {
// BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
};

extern BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent_global->~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_ButtonBarMenuUpdateEvent

// @f4 0x140b083f0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ButtonBarMenuUpdateEvent {
// BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
};

extern BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ButtonBarMenuUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceButtonBarMenuUpdateEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent_global) {
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent_global->~BSTGlobalEvent_EventSourceButtonBarMenuUpdateEvent();
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ButtonBarMenuUpdateEvent

// @f4 0x140b08420  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ButtonBarMenuUpdateEvent {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkButtonBarMenuUpdateEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkButtonBarMenuUpdateEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ButtonBarMenuUpdateEvent

// @f4 0x140b08450  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_SaveLoadMessageStringEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_SaveLoadMessageStringEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_SaveLoadMessageStringEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_SaveLoadMessageStringEvent_Notify

// @f4 0x140b08750  bscore/bstevent.h:207
namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_Notify {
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

    void BSTEventSource_ButtonBarMenuUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ButtonBarMenuUpdateEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_Notify

// @f4 0x140b08a50  bsmenu/IMenu.h:122
class ButtonBarMenu;

bool IMenu_OnButtonEventRelease(const ButtonBarMenu*)
{
    return false;
}

// @f4 0x140b08ad0  bsmenu/IMenu.h:77
namespace ns_IMenu_PreDisplay {
class ButtonBarMenu;

// src: RTTI (slot 5 of ButtonBarMenu's vtable, shared with 36 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_PreDisplay(ButtonBarMenu* object)
{
}
}   // namespace ns_IMenu_PreDisplay

// @f4 0x140b08ae0  bscore/BSTValueEvent.h:210
void BSTValueEventSink_SaveLoadMessageStringEvent_OnEventReceived();

int BSTValueEventSink_SaveLoadMessageStringEvent_ProcessEvent()
{
    BSTValueEventSink_SaveLoadMessageStringEvent_OnEventReceived();
    return 0;
}

// @f4 0x140b08af0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ProcessEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ProcessEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_ButtonBarMenuUpdateEvent = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ButtonBarMenuUpdateEvent_ProcessEvent

// @f4 0x140b08c20  bscore/bstevent.h:131
namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::RegisterSink  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_RegisterSink

// @f4 0x140b08dd0  bscore/bstevent.h:131
namespace ns_BSTEventSource_SaveLoadMessageStringEvent_RegisterSink {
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
void BSTEventSource_SaveLoadMessageStringEvent_RegisterSink(RegistrationLists* lists, void* pSink)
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
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_SaveLoadMessageStringEvent_RegisterSink

// @f4 0x140b08f80  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ButtonBarMenuUpdateEvent {
void BSTArray_RemoveFast_ButtonBarMenuUpdateEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_ButtonBarMenuUpdateEvent

// @f4 0x140b09010  Scaleform/src/gfx/gfx_player.h:944
namespace ns_Scaleform_GFx_Value_SetUndefined {
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* ptr, void* self, void* arg);

struct Value {
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk0c;
    void* mValue;
};

extern "C" void Scaleform_GFx_Value_SetUndefined(Value* self)
{
    uint32_t bits = self->Type;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->pObjectInterface;
        void* arg = self->mValue;
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ptr, self, arg);
        self->pObjectInterface = nullptr;
        self->Type = 0;
    } else {
        self->Type = 0;
    }
}
}   // namespace ns_Scaleform_GFx_Value_SetUndefined

// @f4 0x140b09050  bscore/bstevent.h:166
namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ButtonBarMenuUpdateEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_ButtonBarMenuUpdateEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ButtonBarMenuUpdateEvent_UnregisterSink

// @f4 0x140b091f0  bscore/bstevent.h:166
namespace ns_BSTEventSource_SaveLoadMessageStringEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_SaveLoadMessageStringEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_SaveLoadMessageStringEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_SaveLoadMessageStringEvent_UnregisterSink

// @f4 0x140b09390  VC/Memory:1442
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void ButtonHintDataVector_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_Delete_ButtonHintDataVector(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        ButtonHintDataVector_dtor(arg1);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, arg1, 0);
    }
}

// @f4 0x140b093e0  VC/Memory:1442
namespace ns_std_unique_ptr_Delete_ButtonHintDataWithClone {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void ButtonHintData_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void std_unique_ptr_Delete_ButtonHintDataWithClone(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        ButtonHintData_dtor((value1 + 0x98));
        ButtonHintData_dtor(value1);
        int value4 = MemoryManager_Instance_uiinitFence;
        if (value4 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
    }
}
}   // namespace ns_std_unique_ptr_Delete_ButtonHintDataWithClone

// @f4 0x140b09510  VC/Memory:1432
namespace ns_std_unique_ptr_reset_ButtonHintDataVector {
extern "C" void ButtonHintDataVector_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct std_unique_ptr_reset_ButtonHintDataVector_Struct
{
    void* unk00;
};

extern "C" void std_unique_ptr_reset_ButtonHintDataVector(std_unique_ptr_reset_ButtonHintDataVector_Struct* self, void* _Ptr)
{
    void* rbx = self->unk00;
    if (_Ptr == rbx) {
        return;
    }
    if (rbx != nullptr) {
        ButtonHintDataVector_dtor(rbx);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
    }
    self->unk00 = _Ptr;
}
}   // namespace ns_std_unique_ptr_reset_ButtonHintDataVector

// @f4 0x142a82b40  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonBarMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonBarMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonBarMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonBarMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonBarMenu

// @f4 0x142a82b70  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ButtonBarMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a82b80  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a82bd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonBarMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonBarMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonBarMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonBarMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonBarMenu

// @f4 0x142a82be0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonBarMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonBarMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonBarMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonBarMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonBarMenu

// @f4 0x142a82bf0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ButtonBarMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ButtonBarMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ButtonBarMenu, 0);
}

// @f4 0x142a82c00  game/interface/menus/ButtonBarMenu.cpp:27
// src: reasoned
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
// src: reasoned
extern uint8_t BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

// src: reasoned
extern void* UI_ctor(void* storage);
// src: reasoned
extern void* TMenuFactory_ButtonBarMenu_g_pButtonBarMenuNameA_CreateMenu();
// src: reasoned
extern void UI_RegisterMenu(void* uiManager, const char* menuName, void* (*creator)(), void* arg);

// src: string in executable
void RegisterButtonBarMenu() {
    void* uiManager = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!uiManager) {
        uiManager = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = uiManager;
    }
    UI_RegisterMenu(uiManager, "ButtonBarMenu", TMenuFactory_ButtonBarMenu_g_pButtonBarMenuNameA_CreateMenu, 0);
}

// @f4 0x142bcba40
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonBarMenu {
extern unsigned char BSTSingletonSDMBase_pinstanceS_Pathing[];

struct AtomicRefCountEntry {
    void* data;
    volatile long refCount;
    long pad;
};

// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'' // src: PDB 1.10.155
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonBarMenu()
{
    int i = 0x1FFFFF;
    unsigned char* entryPtr = BSTSingletonSDMBase_pinstanceS_Pathing;
    const int kEntryStride = 0x10;

    for (; i >= 0; --i) {
        entryPtr -= kEntryStride;

        // Load the entry pointer (8 bytes at entryPtr)
        AtomicRefCountEntry* entry = *reinterpret_cast<AtomicRefCountEntry**>(entryPtr);

        if (entry != nullptr) {
            // Atomic decrement of the reference count at offset +8
            int newRefCount = _InterlockedDecrement(&entry->refCount);

            // If low 10 bits are zero (multiple of 1024), call cleanup
            if ((newRefCount & 0x3FF) == 0) {
                // Get vtable pointer and call the function at offset +8
                void** vtable = *reinterpret_cast<void***>(entry);
                void (*cleanupFunc)(void*) = reinterpret_cast<void (*)(void*)>(vtable[1]);
                cleanupFunc(entry);
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ButtonBarMenu

// @f4 0x142bcbaa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonBarMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonBarMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ButtonBarMenu

// @f4 0x142bcbab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonBarMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonBarMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ButtonBarMenu
