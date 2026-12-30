// Functions of game/script/bindings/BGSTESNPCBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSScript_IVirtualMachine.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include <utility>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandlePolicy.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"
#include "types/TESActorBaseData.h"

// @f4 0x1413f4080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESNPCBindings_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSTESNPCBindings_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSTESNPCBindings_lambda_3917b636_operator_call

// @f4 0x1413f40d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESNPCBindings_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSTESNPCBindings_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSTESNPCBindings_lambda_4b841932_operator_call

// @f4 0x1413f4120  game/script/bindings/BGSTESNPCBindings.cpp:32
extern void* tes_2;

uint16_t TES_GetDeadCount(void*, void*);

uint32_t GameScript_mem_ActorBase_GetDeadCount(void*, void*, void* object)
{
    return TES_GetDeadCount(tes_2, object);
}

// @f4 0x1413f4150  game/script/bindings/BGSTESNPCBindings.cpp:44
extern uint8_t str_Cannot_GetUniqueActor_for_an_NPC_not_fla;
uint32_t TESNPC_GetUniqueActor(void *object);
void GameScript_LogFormError_TESForm(void *object, void *data, void *first, uint32_t second,
                   int mode);

uint32_t GameScript_mem_ActorBase_GetUniqueActor(void *first, uint32_t second, void *third) {
  uint32_t flags =
      *reinterpret_cast<uint32_t *>(static_cast<char *>(third) + 0x70);
  bool enabled = static_cast<bool>((flags >> 5) & 1);
  if (enabled) {
    return TESNPC_GetUniqueActor(third);
  }
  GameScript_LogFormError_TESForm(third, &str_Cannot_GetUniqueActor_for_an_NPC_not_fla, first, second, 2);
  return 0;
}

// @f4 0x1413f41a0  game/script/bindings/BGSTESNPCBindings.cpp:65
namespace ns_GameScript_mem_ActorBase_SetOutfit {
class BGSOutfit;
class TESNPC : public TESForm
{
};
void TESNPC_SetSleepOutfit(TESNPC* apBase, BGSOutfit* apSleepOutfit);
void TESNPC_SetDefaultOutfit(TESNPC* apBase, BGSOutfit* apDefaultOutfit);

namespace GameScript {

void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: STRING "SetOutfit" (native function of the script class ActorBase)
void mem_ActorBase_SetOutfit(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESNPC* apSelf, BGSOutfit* arg1, bool arg2)
{
    if (arg1)
    {
        if (arg2)
            TESNPC_SetSleepOutfit(apSelf, arg1);
        else
            TESNPC_SetDefaultOutfit(apSelf, arg1);
    }
    else
        LogFormError(apSelf, "Cannot set sleep or default outfit to None", apVM, auiStackID, BSScript::ErrorLogger::ERR_ERROR);
}

}
}   // namespace ns_GameScript_mem_ActorBase_SetOutfit

// @f4 0x1413f41f0  game/script/bindings/BGSTESNPCBindings.cpp:83
namespace ns_GameScript_BindTESNPCTypeToScript {
struct Holder {
    Sink* sink;
};

// Reports entry 45 as "ActorBase".  src: STRING "ActorBase"
void GameScript_BindTESNPCTypeToScript(Holder* apVM)
{
    apVM->sink->Report(45, "ActorBase");
}
}   // namespace ns_GameScript_BindTESNPCTypeToScript

// @f4 0x1413f4d20  game/script/bindings/BGSTESNPCBindings.cpp:92
namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_GetClass_ActorBase_GetClass {
struct Record
{
    unsigned char unknown[0x240];
    unsigned __int64 value;
};

unsigned __int64 GameScript_BindTESNPCToScript_mem_ActorBase_GetClass_ActorBase_GetClass(void*, void*, const Record* apSelf)
{
    return apSelf->value;
}
}   // namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_GetClass_ActorBase_GetClass

// @f4 0x1413f4d30  game/script/bindings/BGSTESNPCBindings.cpp:94
namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_GetGiftFilter_ActorBase_GetGiftFilter {
struct Record
{
    unsigned char unknown[0x250];
    unsigned __int64 value;
};

unsigned __int64 GameScript_BindTESNPCToScript_mem_ActorBase_GetGiftFilter_ActorBase_GetGiftFilter(void*, void*, const Record* apSelf)
{
    return apSelf->value;
}
}   // namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_GetGiftFilter_ActorBase_GetGiftFilter

// @f4 0x1413f4d40  game/script/bindings/BGSTESNPCBindings.cpp:95
namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_GetRace_ActorBase_GetRace {
struct Record
{
    unsigned char unknown[0x1b8];
    unsigned __int64 value;
};

unsigned __int64 GameScript_BindTESNPCToScript_mem_ActorBase_GetRace_ActorBase_GetRace(void*, void*, const Record* apSelf)
{
    return apSelf->value;
}
}   // namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_GetRace_ActorBase_GetRace

// @f4 0x1413f4d50  game/script/bindings/BGSTESNPCBindings.cpp:96
class ScriptFormValue;
class FormValueData;

uint16_t TESActorBaseData_GetLevel(const FormValueData* data);

// src: reasoned name from returning the scaled 16-bit value in the form data.
uint32_t ReadScaledFormValue(void*, void*, const ScriptFormValue* form)
{
    const FormValueData* data = reinterpret_cast<const FormValueData*>(
        reinterpret_cast<const unsigned char*>(form) + 0x68);
    return TESActorBaseData_GetLevel(data);
}

// @f4 0x1413f4d70  game/script/bindings/BGSTESNPCBindings.cpp:97
namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_GetLevelExact_ActorBase_GetLevelExact {
struct Record
{
    unsigned char unknown[0x76];
    unsigned short value;
};

unsigned short GameScript_BindTESNPCToScript_mem_ActorBase_GetLevelExact_ActorBase_GetLevelExact(void*, void*, const Record* apSelf)
{
    return apSelf->value;
}
}   // namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_GetLevelExact_ActorBase_GetLevelExact

// @f4 0x1413f4d80  game/script/bindings/BGSTESNPCBindings.cpp:98
// Same code as 0x14088d7f0 (matched). Original name unknown.

void TESActorBase_GetSex(void*, void*, void*);

void GameScript_BindTESNPCToScript_mem_ActorBase_GetSex_ActorBase_GetSex(void* apArg1, void* apArg2, void* apArg3)
{
    TESActorBase_GetSex(apArg3, apArg2, apArg3);
}

// @f4 0x1413f4d90  game/script/bindings/BGSTESNPCBindings.cpp:100
namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_IsEssential_ActorBase_IsEssential {
namespace BSScript { class IVirtualMachine; }
class TESBoundAnimObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t SoundTagComponent;
};

enum { ACTOR_BASE_ESSENTIAL = 0x2 };

class TESActorBaseData : public BaseFormComponent
{
public:
    virtual void CopyFromTemplateForms();   // slot 7
    virtual bool GetIsGhost() const;        // slot 8
    virtual bool GetInvulnerable() const;   // slot 9
    void SetFlag(unsigned int auiFlag, bool abSet, bool abMarkChanged);

    unsigned int uiActorBaseFlags;   // 0x8
    short sUnk0C;                    // 0xc
    unsigned short usLevel;          // 0xe
};

class TESNPC : public TESBoundAnimObject, public TESActorBaseData
{
public:
};

namespace GameScript {

// src: STRING "IsEssential" (native function of the script class ActorBase)
bool mem_ActorBase_IsEssential(BSScript::IVirtualMachine*, unsigned int, TESNPC* apSelf)
{
    return (apSelf->uiActorBaseFlags & ACTOR_BASE_ESSENTIAL) ? true : false;
}

}
}   // namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_IsEssential_ActorBase_IsEssential

// @f4 0x1413f4da0  game/script/bindings/BGSTESNPCBindings.cpp:101
namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_IsInvulnerable_ActorBase_IsInvulnerable {
namespace BSScript { class IVirtualMachine; }
class TESBoundAnimObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t SoundTagComponent;
};


class TESNPC : public TESBoundAnimObject, public TESActorBaseData
{
public:
};

namespace GameScript {

// src: STRING "IsInvulnerable" (native function of the script class ActorBase)
bool mem_ActorBase_IsInvulnerable(BSScript::IVirtualMachine*, unsigned int, TESNPC* apSelf)
{
    return apSelf->GetInvulnerable();
}

}
}   // namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_IsInvulnerable_ActorBase_IsInvulnerable

// @f4 0x1413f4dc0  game/script/bindings/BGSTESNPCBindings.cpp:102
namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_IsProtected_ActorBase_IsProtected {
struct Record
{
    unsigned char unknown[0x70];
    unsigned value;
};

unsigned char GameScript_BindTESNPCToScript_mem_ActorBase_IsProtected_ActorBase_IsProtected(void*, void*, const Record* apSelf)
{
    return (apSelf->value & 0x800u) != 0;
}
}   // namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_IsProtected_ActorBase_IsProtected

// @f4 0x1413f4dd0  game/script/bindings/BGSTESNPCBindings.cpp:103
namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_IsUnique_ActorBase_IsUnique {
struct Record
{
    unsigned char unknown[0x70];
    unsigned value;
};

unsigned char GameScript_BindTESNPCToScript_mem_ActorBase_IsUnique_ActorBase_IsUnique(void*, void*, const Record* apSelf)
{
    return (apSelf->value & 0x20u) != 0;
}
}   // namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_IsUnique_ActorBase_IsUnique

// @f4 0x1413f4de0  game/script/bindings/BGSTESNPCBindings.cpp:104
namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_SetEssential_ActorBase_SetEssential {
// Updates the mask in the object's flags word.  src: reasoned name
extern "C" void TESActorBaseData_SetFlagBit(void* aObject, unsigned int aMask,
                              unsigned char aValue, bool aFlag);

// Sets or clears the two option bits on the object's flags word.
// src: reasoned name
void GameScript_BindTESNPCToScript_mem_ActorBase_SetEssential_ActorBase_SetEssential(void* aUnused, void* aUnused2, char* apSelf, bool arg1)
{
    void* flags = apSelf + 0x68;

    if (arg1)
        TESActorBaseData_SetFlagBit(flags, 0x800, 0, true);

    return TESActorBaseData_SetFlagBit(flags, 2, arg1, true);
}
}   // namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_SetEssential_ActorBase_SetEssential

// @f4 0x1413f4e30  game/script/bindings/BGSTESNPCBindings.cpp:105
namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_SetInvulnerable_ActorBase_SetInvulnerable {
namespace BSScript { class IVirtualMachine; }
class TESBoundAnimObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t SoundTagComponent;
};

class TESActorBaseData : public BaseFormComponent
{
public:
    virtual void CopyFromTemplateForms();   // slot 7
    virtual bool GetIsGhost() const;        // slot 8
    virtual bool GetInvulnerable() const;   // slot 9
    void SetFlag(unsigned int auiFlag, bool abSet, bool abMarkChanged);
    void SetInvulnerable(bool abInvulnerable) { SetFlag(0x80000000, abInvulnerable, true); }

    unsigned int uiActorBaseFlags;   // 0x8
    short sUnk0C;                    // 0xc
    unsigned short usLevel;          // 0xe
};

class TESNPC : public TESBoundAnimObject, public TESActorBaseData
{
public:
};

namespace GameScript {

// src: STRING "SetInvulnerable" (native function of the script class ActorBase)
void mem_ActorBase_SetInvulnerable(BSScript::IVirtualMachine*, unsigned int, TESNPC* apSelf, bool arg1)
{
    apSelf->SetInvulnerable(arg1);
}

}
}   // namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_SetInvulnerable_ActorBase_SetInvulnerable

// @f4 0x1413f4e50  game/script/bindings/BGSTESNPCBindings.cpp:106
namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_SetProtected_ActorBase_SetProtected {
// The flag update.  src: traced callee
extern "C" void TESActorBaseData_SetFlagBit(void* sub, uint32_t mask, bool value, bool force);

// The owner.  src: reasoned name
struct TESNPC {
    uint8_t m_pad000[0x68];
    uint8_t m_sub68;   // +0x68
};

// Updates the sub-object flags, twice when forced.  src: reasoned name
void GameScript_BindTESNPCToScript_mem_ActorBase_SetProtected_ActorBase_SetProtected(void* a1, void* a2, TESNPC* apSelf, bool arg1)
{
    void* sub = &apSelf->m_sub68;

    if (arg1)
        TESActorBaseData_SetFlagBit(sub, 2, false, true);

    TESActorBaseData_SetFlagBit(sub, 0x800, arg1, true);
}
}   // namespace ns_GameScript_BindTESNPCToScript_mem_ActorBase_SetProtected_ActorBase_SetProtected

// @f4 0x1413f4eb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTESNPCBindings_lambda_0ada0e8e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESNPCBindings_lambda_0ada0e8e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSTESNPCBindings_lambda_0ada0e8e_operator_call

// @f4 0x1413f4f30  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSTESNPCBindings_lambda_483c2cf1_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1413f4fc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESNPCBindings_lambda_5830d661_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESNPCBindings_lambda_5830d661_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTESNPCBindings_lambda_5830d661_operator_call

// @f4 0x1413f5010  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESNPCBindings_lambda_5830d661_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTESNPCBindings_lambda_5830d661_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTESNPCBindings_lambda_5830d661_helper_func_cdecl

// @f4 0x1413f5090  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESNPCBindings_lambda_1c265fda_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTESNPCBindings_lambda_1c265fda_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESNPCBindings_lambda_1c265fda_operator_call

// @f4 0x1413f50b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTESNPCBindings_lambda_1c265fda_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSTESNPCBindings_lambda_1c265fda_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTESNPCBindings_lambda_1c265fda_helper_func_cdecl

// @f4 0x1413f50e0  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESClass {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_TESClass(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0xd: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESClass(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0xd, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0xd, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_TESClass(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESClass

// @f4 0x1413f5540  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESRace_BGSTESNPCBindings {
namespace BSScript {
class Object;
class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    long refCount;
    unsigned int flags;
    BSFixedString name;
};

union TypeInfo {
    enum RawType { kNone, kObject };

    TypeInfo() {}
    explicit TypeInfo(RawType type) : taggedType(0) { rawType = type; }

    uintptr_t taggedType;
    RawType rawType;
};

struct Variable {
    Variable() : type(TypeInfo::kNone), object(nullptr) {}

    TypeInfo type;
    Object* object;
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void ReservedVirtual1();
    virtual void ReservedVirtual2();
    virtual void ReservedVirtual3();
    virtual void ReservedVirtual4();
    virtual void ReservedVirtual5();
    virtual void ReservedVirtual6();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* nativeObject);
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void ReservedVirtual1();
    virtual void ReservedVirtual2();
    virtual void ReservedVirtual3();
    virtual void ReservedVirtual4();
    virtual void ReservedVirtual5();
    virtual void ReservedVirtual6();
    virtual void ReservedVirtual7();
    virtual void ReservedVirtual8();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfo*& type);
    virtual void ReservedVirtual10();
    virtual void ReservedVirtual11();
    virtual void ReservedVirtual12();
    virtual void ReservedVirtual13();
    virtual void ReservedVirtual14();
    virtual void ReservedVirtual15();
    virtual void ReservedVirtual16();
    virtual void ReservedVirtual17();
    virtual void ReservedVirtual18();
    virtual void ReservedVirtual19();
    virtual void ReservedVirtual20();
    virtual void ReservedVirtual21();
    virtual void ReservedVirtual22();
    virtual bool CreateObject(const BSFixedString& className, Object*& object);
    virtual void ReservedVirtual24();
    virtual void ReservedVirtual25();
    virtual void ReservedVirtual26();
    virtual void ReservedVirtual27();
    virtual void ReservedVirtual28();
    virtual void ReservedVirtual29();
    virtual void ReservedVirtual30();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowDerived, Object*& object,
                                 bool allowConst);
    virtual void ReservedVirtual32();
    virtual void ReservedVirtual33();
    virtual void ReservedVirtual34();
    virtual void ReservedVirtual35();
    virtual void ReservedVirtual36();
    virtual void ReservedVirtual37();
    virtual void ReservedVirtual38();
    virtual void ReservedVirtual39();
    virtual void ReservedVirtual40();
    virtual void ReservedVirtual41();
    virtual void ReservedVirtual42();
    virtual void ReservedVirtual43();
    virtual void ReservedVirtual44();
    virtual void ReservedVirtual45();
    virtual void ReservedVirtual46();
    virtual void ReservedVirtual47();
    virtual void ReservedVirtual48();
    virtual void ReservedVirtual49();
    virtual void ReservedVirtual50();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};
} // namespace BSScript

using namespace BSScript;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initializationState);

void BSScript_Internal_BindCObject_TESRace_BGSTESNPCBindings(Object*& object, const void* nativeObject, IObjectHandlePolicy* policy, IVirtualMachine* vm);
const char* BSFixedString_QString(const BSFixedString* string);
void BSScript_Object_dtor(Object* object);
int BSScript_Object_DecRef(Object* object);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* destination, Object* const* object);
void BSScript_Variable_Cleanup(Variable* variable);
TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* const* objectType, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* objectType, bool isArray);
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// src: reasoned name from packing a native form into a script variable.
Variable PackFormValue(const void* nativeObject, IVirtualMachine* arVM)
{
    Variable result;
    if (nativeObject) {
        const uint32_t formType = 0x11;
        TypeInfo type;
        {
            ObjectTypeInfo* scriptType = nullptr;
            TypeInfo resolvedType;
            TypeInfo defaultType;
            const TypeInfo* sourceType;
            if (arVM->GetScriptObjectType(formType, scriptType)) {
                sourceType = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&resolvedType, &scriptType, false);
            } else {
                defaultType.taggedType = 0;
                defaultType.rawType = TypeInfo::kObject;
                sourceType = &defaultType;
            }
            type = *sourceType;
            ObjectTypeInfo* releaseType = scriptType;
            if (releaseType && _InterlockedDecrement(&releaseType->refCount) == 0)
                delete releaseType;
        }

        ObjectTypeInfo* objectType = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        Object* pnewObj = nullptr;
        const uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(formType, nativeObject);
        const char* className = BSFixedString_QString(&objectType->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false) &&
            arVM->CreateObject(objectType->name, pnewObj) && pnewObj) {
            BSScript_Internal_BindCObject_TESRace_BGSTESNPCBindings(pnewObj, nativeObject, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj) {
            TypeInfo packedType;
            const TypeInfo* replacementType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&packedType, objectType, false);
            const TypeInfo previousType = result.type;
            const TypeInfo newType = *replacementType;
            Variable previous;
            previous.type = previousType;
            result.type = newType;
            previous.object = result.object;
            result.object = nullptr;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }

        Object* releasedObject = pnewObj;
        if (releasedObject && BSScript_Object_DecRef(releasedObject) == 0) {
            BSScript_Object_dtor(releasedObject);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(releasedObject, false);
        }
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESRace_BGSTESNPCBindings

// @f4 0x1413f59a0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESClass {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_TESClass(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->vm12(&held->sName, &id)) {
        void* handle = akHandlePolicy->vm07(0xd, akCObj);
        if (akHandlePolicy->vm01(id, handle) || handle == akHandlePolicy->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESClass

// @f4 0x1413f5a70  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSListForm {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_BGSListForm(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->vm12(&held->sName, &id)) {
        void* handle = akHandlePolicy->vm07(0x5e, akCObj);
        if (akHandlePolicy->vm01(id, handle) || handle == akHandlePolicy->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSListForm

// @f4 0x1413f5b40  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESRace_BGSTESNPCBindings {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_TESRace_BGSTESNPCBindings(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->vm12(&held->sName, &id)) {
        void* handle = akHandlePolicy->vm07(0x11, akCObj);
        if (akHandlePolicy->vm01(id, handle) || handle == akHandlePolicy->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESRace_BGSTESNPCBindings

// @f4 0x1413f5c10  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_Actor_BGSTESNPCBindings {
struct ObjectTypeInfo;
struct SharedCountedVTable {
    void (*destroy)(ObjectTypeInfo* self, uint32_t flags);
};
struct ObjectTypeInfo {
    SharedCountedVTable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
    void* sName;
};

struct Object {
    void* field_00;
    ObjectTypeInfo* pType;
};

struct Holder {
    Object* pair;
};

struct IObjectHandlePolicy;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(IObjectHandlePolicy* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(IObjectHandlePolicy* self);
    void* (*open)(IObjectHandlePolicy* self, uint32_t kind, void* context);
};
struct IObjectHandlePolicy {
    SinkVTable* vtable;
};

struct IVirtualMachine;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(IVirtualMachine* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(IVirtualMachine* self);
};
struct IVirtualMachine {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_Actor_BGSTESNPCBindings(Holder* holder, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* held = 0;
    uint32_t value = 0;
    if (holder->pair->pType) {
        held = holder->pair->pType;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->uiRefCount));
    }
    if (arVM->vtable->probe(arVM, &held->sName, &value)) {
        void* item = akHandlePolicy->vtable->open(akHandlePolicy, 0x41, akCObj);
        if (akHandlePolicy->vtable->accept(akHandlePolicy, value, item) || item == akHandlePolicy->vtable->current(akHandlePolicy)) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vtable->target(arVM), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_Actor_BGSTESNPCBindings

// @f4 0x1413f5ce0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESNPC_int_ctor {
struct TESNPC;
struct NativeNpcFunction;

typedef int32_t (*NpcCallback)(TESNPC*);

extern void* BSScript_NativeFunction0_TESNPC_int_vftable;
extern __declspec(thread) int32_t etMemContextS;

NativeNpcFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeNpcFunction* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct TypeInfo
{
    enum PrimitiveKind { kInteger = 3 };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit TypeInfo(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = etMemContextS; }
    void Leave() { etMemContextS = previous; }
};

struct NativeNpcFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    TypeInfo returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    NpcCallback predicate;

    NativeNpcFunction* BSScript_NativeFunction0_TESNPC_int_ctor(const char* name, const char* scriptClass, NpcCallback callback);
};

NativeNpcFunction* NativeNpcFunction::BSScript_NativeFunction0_TESNPC_int_ctor(const char* asName, const char* asObjName,
                                                          NpcCallback apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, asName, asObjName, false, 0);
    predicate = apStub;
    dispatch = &BSScript_NativeFunction0_TESNPC_int_vftable;

    AllocationContextScope scope;
    scope.Enter();
    returnType = TypeInfo(TypeInfo::kInteger);
    scope.Leave();
    return this;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_int_ctor

// @f4 0x1413f5d60  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESNPC_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_TESNPC_unsigned_int_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_TESNPC_unsigned_int_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_TESNPC_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_unsigned_int_ctor

// @f4 0x1413f6160  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_TESNPC_bool_ctor {
extern char BSScript_NativeFunction0_TESNPC_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeInfo() { uData = 0; }
    union {
        uint64_t uData;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeInfo returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_TESNPC_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_TESNPC_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_bool_ctor

// @f4 0x1413f61e0  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESNPC_void_bool_ctor {
extern char BSScript_NativeFunction1_TESNPC_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        uData = 0;
        value.type = code;
    }

    ~TypeInfo() { uData = 0; }
    TypeInfo& operator=(const TypeInfo& other) { uData = other.uData; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeInfo type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeInfo field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_TESNPC_void_bool_ctor(ScopeObject* object, void* asName, void* asObjName, void* apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 1);
    object->vtable = &BSScript_NativeFunction1_TESNPC_void_bool_vftable;
    object->field_50 = apStub;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeInfo(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeInfo(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_TESNPC_void_bool_ctor

// @f4 0x1413f6430
namespace ns_BSScript_NativeFunction0_TESNPC_int_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESNPC_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_TESNPC_int_scalar_deleting_dtor

// @f4 0x1413f6490
namespace ns_BSScript_NativeFunction0_TESNPC_unsigned_int_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESNPC_unsigned_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_TESNPC_unsigned_int_scalar_deleting_dtor

// @f4 0x1413f64f0
namespace ns_BSScript_NativeFunction0_TESNPC_Actor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESNPC_Actor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_TESNPC_Actor_scalar_deleting_dtor

// @f4 0x1413f6550
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESNPC_BGSListForm_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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

// @f4 0x1413f65b0
namespace ns_BSScript_NativeFunction0_TESNPC_TESClass_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_TESNPC_TESClass_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_TESNPC_TESClass_scalar_deleting_dtor

// @f4 0x1413f6610
namespace ns_BSScript_NativeFunction0_TESNPC_TESRace_scalar_deleting_dtor {
// Destructor work, then the heap block is released when the low flag bit asks for it.
void BSScript_NF_util_NativeFunctionBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, void* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t size);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void* BSScript_NativeFunction0_TESNPC_TESRace_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_TESRace_scalar_deleting_dtor

// @f4 0x1413f6670
namespace ns_BSScript_NativeFunction0_TESNPC_bool_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class NativeFunctionObject
{
public:
    NativeFunctionObject* BSScript_NativeFunction0_TESNPC_bool_scalar_deleting_dtor(uint32_t flags);
};

void BSScript_NF_util_NativeFunctionBase_dtor(NativeFunctionObject* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
NativeFunctionObject* NativeFunctionObject::BSScript_NativeFunction0_TESNPC_bool_scalar_deleting_dtor(uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_bool_scalar_deleting_dtor

// @f4 0x1413f66d0
namespace ns_BSScript_NativeFunction1_TESNPC_void_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_TESNPC_void_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_TESNPC_void_bool_scalar_deleting_dtor

// @f4 0x1413f6730
namespace ns_BSScript_NativeFunction2_TESNPC_void_BGSOutfit_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_TESNPC_void_BGSOutfit_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction2_TESNPC_void_BGSOutfit_bool_scalar_deleting_dtor

// @f4 0x1413f6b90  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESNPC_BGSOutfit {
// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        uData = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeInfo type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct Context {
    uint64_t field_00;
};

typedef void (*Callback)(void* target, uint32_t index, void* found, void* extra, bool flag);

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern Variable BSScript_Variable_QNoneValue_noneVar;
extern void atexit_BSScript_Variable_QNoneValue_noneVar_address();

void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(Context* context, void* target);
void BSScript_Variable_Assign(Variable* variable, Variable* source);
void BSScript_Variable_Cleanup(Variable* variable);
void atexit_atonexit(void (*function)());

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

// Looks up an entry, calls the callback when found, and returns a default-valued variable through the output.
bool BSScript_NativeFunction2_StubHandler_CallStub_TESNPC_BGSOutfit(Context* arSelf, Callback apStub, void* p1, bool p2, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_TESNPC_ExtractFromVariable(arSelf, apVM);
    if (entry) {
        apStub(apVM, auiStackID, entry, p1, p2);
    } else {
        found = false;
    }
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.uData = 0;
        BSScript_Variable_QNoneValue_noneVar.type.value.type = 0;
        BSScript_Variable_QNoneValue_noneVar.data = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    Variable value;
    BSScript_Variable_Assign(&value, &BSScript_Variable_QNoneValue_noneVar);
    Swap(value.type, arRetValue->type);
    Swap(value.data, arRetValue->data);
    BSScript_Variable_Cleanup(&value);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESNPC_BGSOutfit

// @f4 0x1413f6c90  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESNPC_bool {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* BSScript_TypeTraits_TESNPC_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESNPC_bool(ItemSource* arSelf, ItemCallback apStub, bool p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESNPC_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESNPC_bool

// @f4 0x1413f6d70  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_bool {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct LocalVariable;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo
{
	TypeInfo() {}
	explicit TypeInfo(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct VariableCopy
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit VariableCopy(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~VariableCopy() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	VariableCopy& operator=(VariableCopy&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_bool(LocalVariable& arSelf, bool (*apStub)(IVirtualMachine*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, VariableCopy& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_TESNPC_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		VariableCopy kResult(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_bool

// @f4 0x1413f6e30  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_BGSListForm(void* apThis);

void* BSScript_TypeTraits_BGSListForm_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSListForm(apThis);
	return apThis;
}

// @f4 0x1413f6e50  bsscript/bsscripttypetraitsobject.inl:349
namespace ns_BSScript_TypeTraits_TESClass_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_TESClass(void* apThis);

void* BSScript_TypeTraits_TESClass_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESClass(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_TESClass_CreateVarFromValue

// @f4 0x1413f6e70  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESNPC_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x2d)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x2du, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x2du, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESNPC_ExtractFromVariable

// @f4 0x1413f6f30  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESNPC_int_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESNPC_int_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESNPC_int_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_int_HasStub

// @f4 0x1413f6f40  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESNPC_unsigned_int_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESNPC_unsigned_int_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESNPC_unsigned_int_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_unsigned_int_HasStub

// @f4 0x1413f6f50  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESNPC_Actor_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESNPC_Actor_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_Actor_HasStub

// @f4 0x1413f6f60  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESNPC_BGSListForm_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESNPC_BGSListForm_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESNPC_BGSListForm_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_BGSListForm_HasStub

// @f4 0x1413f6f70  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESNPC_TESClass_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESNPC_TESClass_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_TESClass_HasStub

// @f4 0x1413f6f80  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESNPC_TESRace_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESNPC_TESRace_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESNPC_TESRace_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_TESRace_HasStub

// @f4 0x1413f6f90  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESNPC_bool_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESNPC_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESNPC_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESNPC_bool_HasStub

// @f4 0x1413f6fa0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESNPC_void_bool_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction1_TESNPC_void_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction1_TESNPC_void_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction1_TESNPC_void_bool_HasStub

// @f4 0x1413f6fb0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESNPC_void_BGSOutfit_bool_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction2_TESNPC_void_BGSOutfit_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction2_TESNPC_void_BGSOutfit_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_TESNPC_void_BGSOutfit_bool_HasStub

// @f4 0x1413f6fc0  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_TESNPC_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_TESNPC_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413f6fd0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESNPC_int_MarshallAndDispatch {
class TESNPC;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_int(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_int(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESNPC, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESNPC_int_MarshallAndDispatch

// @f4 0x1413f7030  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESNPC_unsigned_int_MarshallAndDispatch {
class TESNPC;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_0(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESNPC, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESNPC_unsigned_int_MarshallAndDispatch

// @f4 0x1413f7090  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESNPC_Actor_MarshallAndDispatch {
class Actor;
class TESNPC;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_Actor(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, Actor*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_Actor(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESNPC, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESNPC_Actor_MarshallAndDispatch

// @f4 0x1413f70f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESNPC_BGSListForm_MarshallAndDispatch {
class BGSListForm;
class TESNPC;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_BGSListForm(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, BGSListForm*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_BGSListForm(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESNPC, BGSListForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESNPC_BGSListForm_MarshallAndDispatch

// @f4 0x1413f7150  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESNPC_TESClass_MarshallAndDispatch {
class TESClass;
class TESNPC;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESClass(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, TESClass*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESClass(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESNPC, TESClass*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESNPC_TESClass_MarshallAndDispatch

// @f4 0x1413f71b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESNPC_TESRace_MarshallAndDispatch {
class TESNPC;
class TESRace;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_TESRace(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, TESRace*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_TESRace(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESNPC, TESRace*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESNPC_TESRace_MarshallAndDispatch

// @f4 0x1413f7210  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESNPC_bool_MarshallAndDispatch {
class TESNPC;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESNPC_bool(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESNPC, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESNPC_bool_MarshallAndDispatch

// @f4 0x1413f7270  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESNPC_void_bool_MarshallAndDispatch {
class TESNPC;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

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
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESNPC_bool(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESNPC, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESNPC_bool(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESNPC, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESNPC_void_bool_MarshallAndDispatch

// @f4 0x1413f7320  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_TESNPC_void_BGSOutfit_bool_MarshallAndDispatch {
class BGSOutfit;
class TESNPC;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSOutfit* BSScript_TypeTraits_BGSOutfit_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESNPC_BGSOutfit(BSScript::Variable& baseValue, void* callback, BGSOutfit* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESNPC, void, BGSOutfit*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSOutfit* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSOutfit_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    bool arg2 = 1 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESNPC_BGSOutfit(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_TESNPC_void_BGSOutfit_bool_MarshallAndDispatch

// @f4 0x1413f7420  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESClass_QTypeInfo_BGSTESNPCBindings {
// Pair struct (8B qword-zero forms).
struct LocalE {
    int a;
    int b;
};

// 10-virtual class so Slot9 sits at vtable+0x48.
class LocalV9 {
public:
    virtual void Slot0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot8();
    virtual bool Slot9(int, void*);
};

// Release target: vptr + refc@8, slot0(int).
class ObjectTypeInfo {
public:
    virtual void Slot0(int);
    long uiRefCount;
};

extern LocalE* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(LocalE*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class IVirtualMachine {
public:
    LocalE f00;         // +0x00 result store

    IVirtualMachine* BSScript_TypeTraits_TESClass_QTypeInfo_BGSTESNPCBindings(LocalV9* p2);
};

IVirtualMachine* IVirtualMachine::BSScript_TypeTraits_TESClass_QTypeInfo_BGSTESNPCBindings(LocalV9* arVM)
{
    uint64_t slot = 0;
    bool ok = arVM->Slot9(13, &slot);
    LocalE* src;
    if (ok) {
        LocalE dst;
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&dst, &slot, 0);
    } else {
        uint64_t e = 0;
        src = (LocalE*)&e;
        src->a = 1;
    }
    uint64_t rel = slot;
    f00 = *src;
    if (rel) {
        if (_InterlockedDecrement(&((ObjectTypeInfo*)rel)->uiRefCount) == 0) {
            ((ObjectTypeInfo*)rel)->Slot0(1);
        }
    }
    return this;
}
}   // namespace ns_BSScript_TypeTraits_TESClass_QTypeInfo_BGSTESNPCBindings

// @f4 0x1413f74a0  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_BGSListForm_QTypeInfo_BGSTESNPCBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSListForm_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 94, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSListForm_QTypeInfo_BGSTESNPCBindings

// @f4 0x1413f7520  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESClass_QTypeInfo_BGSTESNPCBindings_2 {
// Pair struct (8B qword-zero forms).
struct LocalE {
    int a;
    int b;
};

// 10-virtual class so Slot9 sits at vtable+0x48.
class LocalV9 {
public:
    virtual void Slot0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot8();
    virtual bool Slot9(int, void*);
};

// Release target: vptr + refc@8, slot0(int).
class ObjectTypeInfo {
public:
    virtual void Slot0(int);
    long uiRefCount;
};

extern LocalE* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(LocalE*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class IVirtualMachine {
public:
    LocalE f00;         // +0x00 result store

    IVirtualMachine* BSScript_TypeTraits_TESClass_QTypeInfo_BGSTESNPCBindings_2(LocalV9* p2);
};

IVirtualMachine* IVirtualMachine::BSScript_TypeTraits_TESClass_QTypeInfo_BGSTESNPCBindings_2(LocalV9* arVM)
{
    uint64_t slot = 0;
    bool ok = arVM->Slot9(13, &slot);
    LocalE* src;
    if (ok) {
        LocalE dst;
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&dst, &slot, 0);
    } else {
        uint64_t e = 0;
        src = (LocalE*)&e;
        src->a = 1;
    }
    uint64_t rel = slot;
    f00 = *src;
    if (rel) {
        if (_InterlockedDecrement(&((ObjectTypeInfo*)rel)->uiRefCount) == 0) {
            ((ObjectTypeInfo*)rel)->Slot0(1);
        }
    }
    return this;
}
}   // namespace ns_BSScript_TypeTraits_TESClass_QTypeInfo_BGSTESNPCBindings_2

// @f4 0x1413f75c0  shared/formcomponents/TESActorBaseData.h:248
void TESActorBaseData_SetFlagBit(void *object, unsigned int flag, bool enabled, bool update);

void TESActorBaseData_SetProtected(void *object, bool enabled)
{
    if (enabled)
        TESActorBaseData_SetFlagBit(object, 2, false, true);
    TESActorBaseData_SetFlagBit(object, 0x800, enabled, true);
}

// @f4 0x1413f7610  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_TESNPC_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x2d, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESNPC_TypeMatches

// @f4 0x142adb1b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSTESNPCBindings {
extern float DEG_1_BGSTESNPCBindings;
extern float DEG_15_BGSTESNPCBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSTESNPCBindings()
{
    DEG_15_BGSTESNPCBindings = DEG_1_BGSTESNPCBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSTESNPCBindings

// @f4 0x142adb1d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSTESNPCBindings {
extern float DEG_TO_RAD_BGSTESNPCBindings;
extern float DEG_1_BGSTESNPCBindings;

void init_DEG_1_BGSTESNPCBindings()
{
    DEG_1_BGSTESNPCBindings = DEG_TO_RAD_BGSTESNPCBindings;
}
}   // namespace ns_init_DEG_1_BGSTESNPCBindings

// @f4 0x142adb1f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSTESNPCBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTESNPCBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTESNPCBindings, 0);
}

// @f4 0x142adb200  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTESNPCBindings {
extern float fHk2BSScaleSC_BGSTESNPCBindings;
extern float fBS2HkScaleSC_BGSTESNPCBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSTESNPCBindings()
{
    fBS2HkScaleSC_BGSTESNPCBindings = 1.0f / fHk2BSScaleSC_BGSTESNPCBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSTESNPCBindings

// @f4 0x142adb220  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESNPCBindings {
extern float DEG_15_BGSTESNPCBindings;
extern float fMaxAngleToConsiderForwardC_BGSTESNPCBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESNPCBindings()
{
    fMaxAngleToConsiderForwardC_BGSTESNPCBindings = DEG_15_BGSTESNPCBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTESNPCBindings

// @f4 0x142adb240  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESNPCBindings {
extern float DEG_1_BGSTESNPCBindings;
extern float fSmallAngleS_BGSTESNPCBindings;

void init_Movement_Constants_fSmallAngleS_BGSTESNPCBindings()
{
    fSmallAngleS_BGSTESNPCBindings = DEG_1_BGSTESNPCBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSTESNPCBindings

// @f4 0x142adb260  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESNPCBindings {
extern float DEG_1_BGSTESNPCBindings;
extern float fSmallAngleSpeedS_BGSTESNPCBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSTESNPCBindings()
{
    fSmallAngleSpeedS_BGSTESNPCBindings = DEG_1_BGSTESNPCBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTESNPCBindings

// @f4 0x142adb280  bsscript/bsscriptconstants.h:46
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSTESNPCBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESNPCBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSTESNPCBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSTESNPCBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSTESNPCBindings);
}

// @f4 0x142adb2b0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESNPCBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSTESNPCBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESNPCBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSTESNPCBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSTESNPCBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSTESNPCBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSTESNPCBindings

// @f4 0x142adb2e0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESNPCBindings {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSTESNPCBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSTESNPCBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSTESNPCBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSTESNPCBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSTESNPCBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSTESNPCBindings

// @f4 0x142adb310  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESNPCBindings {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSTESNPCBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSTESNPCBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSTESNPCBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSTESNPCBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSTESNPCBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSTESNPCBindings

// @f4 0x142adb340  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESNPCBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSTESNPCBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESNPCBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESNPCBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSTESNPCBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESNPCBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESNPCBindings

// @f4 0x142adb370  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESNPCBindings {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSTESNPCBindings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSTESNPCBindings();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSTESNPCBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSTESNPCBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSTESNPCBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSTESNPCBindings

// @f4 0x142adb3a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTESNPCBindings {
extern float fBS2HkScaleSC_BGSTESNPCBindings;
extern float vBS2HkScaleSC_BGSTESNPCBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSTESNPCBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSTESNPCBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSTESNPCBindings()
{
	vBS2HkScaleSC_BGSTESNPCBindings = fBS2HkScaleSC_BGSTESNPCBindings;
	vBS2HkScaleSC_m128_f32_1_BGSTESNPCBindings = fBS2HkScaleSC_BGSTESNPCBindings;
	vBS2HkScaleSC_m128_f32_2_BGSTESNPCBindings = fBS2HkScaleSC_BGSTESNPCBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSTESNPCBindings

// @f4 0x142adb3d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTESNPCBindings {
extern float fHk2BSScaleSC_BGSTESNPCBindings;
extern float vHk2BSScaleSC_BGSTESNPCBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSTESNPCBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSTESNPCBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSTESNPCBindings()
{
	vHk2BSScaleSC_BGSTESNPCBindings = fHk2BSScaleSC_BGSTESNPCBindings;
	vHk2BSScaleSC_m128_f32_1_BGSTESNPCBindings = fHk2BSScaleSC_BGSTESNPCBindings;
	vHk2BSScaleSC_m128_f32_2_BGSTESNPCBindings = fHk2BSScaleSC_BGSTESNPCBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTESNPCBindings

// @f4 0x142bfa340
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTESNPCBindings()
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

// @f4 0x142bfa3d0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESNPCBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESNPCBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESNPCBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESNPCBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESNPCBindings

// @f4 0x142bfa3e0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESNPCBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESNPCBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESNPCBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESNPCBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESNPCBindings

// @f4 0x142bfa3f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESNPCBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESNPCBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESNPCBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESNPCBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESNPCBindings

// @f4 0x142bfa400
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESNPCBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESNPCBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESNPCBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESNPCBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESNPCBindings

// @f4 0x142bfa410
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESNPCBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESNPCBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESNPCBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESNPCBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESNPCBindings

// @f4 0x142bfa420
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESNPCBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSTESNPCBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSTESNPCBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSTESNPCBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSTESNPCBindings
