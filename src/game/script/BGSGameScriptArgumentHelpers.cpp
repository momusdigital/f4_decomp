// Functions of game/script/BGSGameScriptArgumentHelpers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "TESObjectREFR.h"
#include "types/ScrapHeap.h"

// @f4 0x1412c57a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptArgumentHelpers_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptArgumentHelpers_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptArgumentHelpers_lambda_3917b636_operator_call

// @f4 0x1412c57f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptArgumentHelpers_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptArgumentHelpers_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptArgumentHelpers_lambda_4b841932_operator_call

// @f4 0x1412c5840  game/script/BGSGameScriptArgumentHelpers.cpp:22
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_SingleObjectRefrHandleArgument_ctor_NiPointer(char* self, char* apArg, char* arVM)
{
    char* value1 = *reinterpret_cast<char**>(apArg);
    *reinterpret_cast<char**>(self) = value1;
    char* value2 = *reinterpret_cast<char**>(apArg);
    if (value2 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(self) = value2;
    *reinterpret_cast<char**>((self + 0x8)) = arVM;
    return self;
}

// @f4 0x1412c5870  game/script/BGSGameScriptArgumentHelpers.cpp:31
struct RefObj {
    char pad[0x28];
    volatile long ref;
};

struct Handle {
    RefObj* object;
    uint64_t extra;
    Handle* GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(const Handle* src);
};

Handle* Handle::GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(const Handle* src)
{
    object = src->object;
    RefObj* o = src->object;
    if (o)
        _InterlockedIncrement(&o->ref);
    object = o;
    extra = src->extra;
    return this;
}

// @f4 0x1412c58a0  game/script/BGSGameScriptArgumentHelpers.cpp:39
namespace ns_GameScript_SingleObjectRefrHandleArgument_operator_call {
// Thread-local allocation tag (.tls + 0x9c0).  // src: PDB 1.10.155
extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;


// Saves the thread-local allocation tag on construction.  // src: PDB 1.10.155
struct AllocationTagScope
{
	int saved;
	AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

namespace BSScript
{
	class IComplexType;
	class IVirtualMachine;

	class TypeInfo
	{
	public:
		enum RawType : unsigned int
		{
			kNone = 0
		};

		union UData
		{
			RawType eRawType;
			IComplexType* pComplexTypeInfo;
		};

		UData uData;  // 00
	};

	// One script value: its type tag and a 64-bit payload.  // src: PDB 1.10.155
	class Variable
	{
	public:
		TypeInfo VarType;           // 00
		unsigned __int64 uiValue;   // 08

		// Exchanges the type tag and payload with another variable.  // src: PDB 1.10.155
		void Swap(Variable& a_other)
		{
			TypeInfo savedType = VarType;
			VarType = a_other.VarType;
			a_other.VarType = savedType;
			unsigned __int64 savedValue = uiValue;
			uiValue = a_other.uiValue;
			a_other.uiValue = savedValue;
		}
	};
}

// BSScrapArray<BSScript::Variable>: the array of script call arguments.  // src: PDB 1.10.155
struct BSScrapArray
{
	ScrapHeap* pScrapHeap;            // 00  BSScrapArrayAllocator::pScrapHeap
	BSScript::Variable* pBuffer;      // 08  BSScrapArrayAllocator::pBuffer
	unsigned int uiAllocSize;         // 10  BSScrapArrayAllocator::uiAllocSize
	unsigned int pad_14;
	unsigned int iSize;               // 18  BSTArrayBase::iSize
};

// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::SetSize  // src: PDB 1.10.155
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(BSScrapArray* apArgs, unsigned int auiSize);

// BSScript::Internal::CreateVarFromValue<TESObjectREFR>  // src: PDB 1.10.155
void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptArgumentHelpers(BSScript::Variable* apVar, TESObjectREFR* apObject, BSScript::IVirtualMachine* apVM);

// BSScript::Variable::Cleanup  // src: PDB 1.10.155
void BSScript_Variable_Cleanup(BSScript::Variable* a_var);

namespace GameScript
{
	// The callable that turns the held object reference into one script argument.  // src: PDB 1.10.155
	struct SingleObjectRefrHandleArgument
	{
		NiPointer<TESObjectREFR> pArg;   // 00
		BSScript::IVirtualMachine* rVM;  // 08
	};
}

// GameScript::SingleObjectRefrHandleArgument::operator()  // src: PDB 1.10.155
bool GameScript_SingleObjectRefrHandleArgument_operator_call(GameScript::SingleObjectRefrHandleArgument* pThis, BSScrapArray* arArgs)
{
	BSScript::Variable varValue;
	AllocationTagScope scope(18);

	BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, 1);

	BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptArgumentHelpers(&varValue, pThis->pArg.m_pObject, pThis->rVM);
	BSScript::Variable& dest = arArgs->pBuffer[0];
	varValue.Swap(dest);
	BSScript_Variable_Cleanup(&varValue);

	etMemContextS = scope.saved;
	return true;
}
}   // namespace ns_GameScript_SingleObjectRefrHandleArgument_operator_call

// @f4 0x1412c5950  game/script/BGSGameScriptArgumentHelpers.cpp:52
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_SingleActorArgument_ctor_NiPointer(char* self, char* apArg, char* arVM)
{
    char* value1 = *reinterpret_cast<char**>(apArg);
    *reinterpret_cast<char**>(self) = value1;
    char* value2 = *reinterpret_cast<char**>(apArg);
    if (value2 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(self) = value2;
    *reinterpret_cast<char**>((self + 0x8)) = arVM;
    return self;
}

// @f4 0x1412c5980  game/script/BGSGameScriptArgumentHelpers.cpp:61
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* GameScript_SingleActorArgument_ctor_BGSGameScriptArgumentHelpers(char* self, char* aOther)
{
    char* value1 = *reinterpret_cast<char**>(aOther);
    *reinterpret_cast<char**>(self) = value1;
    char* value2 = *reinterpret_cast<char**>(aOther);
    if (value2 != 0) {
        long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value2 + 0x28)));
    }
    *reinterpret_cast<char**>(self) = value2;
    char* value4 = *reinterpret_cast<char**>((aOther + 0x8));
    *reinterpret_cast<char**>((self + 0x8)) = value4;
    return self;
}

// @f4 0x1412c59b0  game/script/BGSGameScriptArgumentHelpers.cpp:69
namespace ns_GameScript_SingleActorArgument_operator_call {
// src: PC_PDB_2019 0x1412c59b0

extern "C" uint32_t _tls_index;
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
}

struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Variable
{
    uint64_t first;
    uint64_t second;
};

struct U64W { uint64_t v; };

struct GlobalVar
{
    union
    {
        uint64_t all;
        uint32_t low;
    };
    uint64_t second;
};

struct Source
{
    RefObject* pArg;
    void* pVM;
};

struct Target
{
    void* unk00;
    Variable* pVar;
};

extern "C" {
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern GlobalVar BSScript_Variable_QNoneValue_noneVar;
    extern char atexit_BSScript_Variable_QNoneValue_noneVar[];
    bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(Target* target, uint32_t count);
    void BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptArgumentHelpers(Variable* result, RefObject* object, void* vm);
    void BSScript_Variable_Cleanup(Variable* var);
    void BSScript_Variable_Assign(Variable* var, GlobalVar* global);
    int atexit_atonexit(void* fn);
}

struct AutoAllocContext {
    unsigned int prev;
    AutoAllocContext() { prev = etMemContextS; etMemContextS = 0x12; }
    ~AutoAllocContext() { etMemContextS = prev; }
};

static inline void swap64(uint64_t& a, uint64_t& b)
{
    uint64_t tmp = a;
    a = b;
    b = tmp;
}

bool GameScript_SingleActorArgument_operator_call(Source* source, Target* arArgs)
{
    AutoAllocContext ctx;

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, 1);

    RefObject* object = source->pArg;
    RefObject* form = 0;
    if (object)
        form = (object->formType == 0x41) ? object : 0;

    if (form != 0)
    {
        Variable local;
        BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptArgumentHelpers(&local, object, source->pVM);

        Variable* pair = arArgs->pVar;
        U64W keep = { local.first };
        local.first = pair->first;
        pair->first = keep.v;
        swap64(local.second, pair->second);
        BSScript_Variable_Cleanup(&local);
    }
    else
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        if ((flags & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.all = 0;
            BSScript_Variable_QNoneValue_noneVar.second = 0;
            BSScript_Variable_QNoneValue_noneVar.low = 0;
            flags |= 1;
            BSScript_Variable_QNoneValue_local_static_guard = flags;
            atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        BSScript_Variable_Assign(arArgs->pVar, &BSScript_Variable_QNoneValue_noneVar);
    }

    return true;
}
}   // namespace ns_GameScript_SingleActorArgument_operator_call

// @f4 0x1412c5ad0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptArgumentHelpers_lambda_5e5e42c5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptArgumentHelpers_lambda_5e5e42c5_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptArgumentHelpers_lambda_5e5e42c5_operator_call

// @f4 0x1412c5b50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptArgumentHelpers_lambda_38fc3407_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptArgumentHelpers_lambda_38fc3407_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptArgumentHelpers_lambda_38fc3407_operator_call

// @f4 0x1412c5bc0  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptArgumentHelpers {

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
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void CreateStruct();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void BindNativeMethod();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void ForEachBoundObject();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk128();
    virtual void Unk130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk168();
    virtual void Unk170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptArgumentHelpers(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptArgumentHelpers(const void* form, IVirtualMachine* arVM)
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
            if (arVM->GetScriptObjectType(0x40, typeInfo))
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
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptArgumentHelpers(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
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
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptArgumentHelpers

// @f4 0x1412c6040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptArgumentHelpers_lambda_11def1fa_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSGameScriptArgumentHelpers_lambda_11def1fa_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSGameScriptArgumentHelpers_lambda_11def1fa_operator_call

// @f4 0x1412c6090  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptArgumentHelpers_lambda_11def1fa_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1412c6110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptArgumentHelpers_lambda_f92d2823_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptArgumentHelpers_lambda_f92d2823_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptArgumentHelpers_lambda_f92d2823_operator_call

// @f4 0x1412c6130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptArgumentHelpers_lambda_f92d2823_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameScriptArgumentHelpers_lambda_f92d2823_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSGameScriptArgumentHelpers_lambda_f92d2823_helper_func_cdecl

// @f4 0x1412c6160  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptArgumentHelpers {
struct ObjectTypeInfo
{
    virtual void* destroy(uint32_t flags);
    uint32_t uiRefCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Object
{
    void* field_00;
    ObjectTypeInfo* pType;
};

struct Wrapper
{
    Object* node;
};

struct IObjectHandlePolicy
{
    virtual void slot_00();
    virtual bool HandleIsType(uint32_t value, void* item);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct IVirtualMachine
{
    virtual void slot_00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool GetTypeIDForScriptObject(void* key, uint32_t* result);
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void CreateStruct();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void BindNativeMethod();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void slot_128();
    virtual void slot_130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void slot_168();
    virtual void slot_170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptArgumentHelpers(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->pType) {
        shared = wrapper->node->pType;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->uiRefCount));
    }
    if (arVM->GetTypeIDForScriptObject(&shared->field_10, &value)) {
        void* item = akHandlePolicy->GetHandleForObject(0x40, akCObj);
        if (akHandlePolicy->HandleIsType(value, item) || item == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->uiRefCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptArgumentHelpers

// @f4 0x1412c6230  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_Actor_BGSGameScriptArgumentHelpers {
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
void BSScript_Internal_BindCObject_Actor_BGSGameScriptArgumentHelpers(Holder* holder, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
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
}   // namespace ns_BSScript_Internal_BindCObject_Actor_BGSGameScriptArgumentHelpers

// @f4 0x1412c6300  bsscript/bsscripttypetraitsobject.inl:605
namespace ns_BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptArgumentHelpers {
void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptArgumentHelpers(void* apThis);

void* BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptArgumentHelpers(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptArgumentHelpers

// @f4 0x1412c6320  bsscript/bsscripttypetraitsobject.inl:433
namespace ns_BSScript_TypeTraits_Actor_CreateVarFromValue_BGSGameScriptArgumentHelpers {
void BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptArgumentHelpers(void* apThis);

void* BSScript_TypeTraits_Actor_CreateVarFromValue_BGSGameScriptArgumentHelpers(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptArgumentHelpers(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_Actor_CreateVarFromValue_BGSGameScriptArgumentHelpers

// @f4 0x142ad1a50  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptArgumentHelpers {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptArgumentHelpers();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptArgumentHelpers() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptArgumentHelpers);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptArgumentHelpers

// @f4 0x142ad1a80  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameScriptArgumentHelpers()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ad1a90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptArgumentHelpers {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptArgumentHelpers();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptArgumentHelpers()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptArgumentHelpers);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptArgumentHelpers

// @f4 0x142ad1aa0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptArgumentHelpers();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptArgumentHelpers()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptArgumentHelpers);
}

// @f4 0x142ad1ab0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptArgumentHelpers {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptArgumentHelpers();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptArgumentHelpers()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptArgumentHelpers);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptArgumentHelpers

// @f4 0x142ad1ac0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSGameScriptArgumentHelpers {
extern float DEG_1_BGSGameScriptArgumentHelpers;
extern float DEG_15_BGSGameScriptArgumentHelpers;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameScriptArgumentHelpers()
{
    DEG_15_BGSGameScriptArgumentHelpers = DEG_1_BGSGameScriptArgumentHelpers * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameScriptArgumentHelpers

// @f4 0x142ad1ae0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSGameScriptArgumentHelpers {
extern float DEG_TO_RAD_BGSGameScriptArgumentHelpers;
extern float DEG_1_BGSGameScriptArgumentHelpers;

void init_DEG_1_BGSGameScriptArgumentHelpers()
{
    DEG_1_BGSGameScriptArgumentHelpers = DEG_TO_RAD_BGSGameScriptArgumentHelpers;
}
}   // namespace ns_init_DEG_1_BGSGameScriptArgumentHelpers

// @f4 0x142ad1b00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptArgumentHelpers[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptArgumentHelpers()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptArgumentHelpers, 0);
}

// @f4 0x142ad1b10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptArgumentHelpers {
extern float fHk2BSScaleSC_BGSGameScriptArgumentHelpers;
extern float fBS2HkScaleSC_BGSGameScriptArgumentHelpers;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptArgumentHelpers()
{
    fBS2HkScaleSC_BGSGameScriptArgumentHelpers = 1.0f / fHk2BSScaleSC_BGSGameScriptArgumentHelpers;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptArgumentHelpers

// @f4 0x142ad1b30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptArgumentHelpers {
extern float DEG_15_BGSGameScriptArgumentHelpers;
extern float fMaxAngleToConsiderForwardC_BGSGameScriptArgumentHelpers;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptArgumentHelpers()
{
    fMaxAngleToConsiderForwardC_BGSGameScriptArgumentHelpers = DEG_15_BGSGameScriptArgumentHelpers;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptArgumentHelpers

// @f4 0x142ad1b50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptArgumentHelpers {
extern float DEG_1_BGSGameScriptArgumentHelpers;
extern float fSmallAngleS_BGSGameScriptArgumentHelpers;

void init_Movement_Constants_fSmallAngleS_BGSGameScriptArgumentHelpers()
{
    fSmallAngleS_BGSGameScriptArgumentHelpers = DEG_1_BGSGameScriptArgumentHelpers;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptArgumentHelpers

// @f4 0x142ad1b70  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSGameScriptArgumentHelpers;
extern float fSmallAngleSpeedS_BGSGameScriptArgumentHelpers;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptArgumentHelpers()
{
    fSmallAngleSpeedS_BGSGameScriptArgumentHelpers = DEG_1_BGSGameScriptArgumentHelpers;
}

// @f4 0x142ad1b90  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptArgumentHelpers {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptArgumentHelpers;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptArgumentHelpers();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptArgumentHelpers()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptArgumentHelpers, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptArgumentHelpers);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptArgumentHelpers

// @f4 0x142ad1bc0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptArgumentHelpers {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptArgumentHelpers[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptArgumentHelpers();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptArgumentHelpers()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptArgumentHelpers, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptArgumentHelpers);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptArgumentHelpers

// @f4 0x142ad1bf0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptArgumentHelpers {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptArgumentHelpers;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptArgumentHelpers();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_BGSGameScriptArgumentHelpers()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptArgumentHelpers, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptArgumentHelpers);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptArgumentHelpers

// @f4 0x142ad1c20  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptArgumentHelpers {
struct BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptArgumentHelpers;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptArgumentHelpers();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_BGSGameScriptArgumentHelpers()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptArgumentHelpers, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptArgumentHelpers);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptArgumentHelpers

// @f4 0x142ad1c50  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers

// @f4 0x142ad1c80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptArgumentHelpers {
extern float fBS2HkScaleSC_BGSGameScriptArgumentHelpers;
extern float vBS2HkScaleSC_BGSGameScriptArgumentHelpers;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptArgumentHelpers;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptArgumentHelpers;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptArgumentHelpers()
{
	vBS2HkScaleSC_BGSGameScriptArgumentHelpers = fBS2HkScaleSC_BGSGameScriptArgumentHelpers;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptArgumentHelpers = fBS2HkScaleSC_BGSGameScriptArgumentHelpers;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptArgumentHelpers = fBS2HkScaleSC_BGSGameScriptArgumentHelpers;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptArgumentHelpers

// @f4 0x142ad1cb0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptArgumentHelpers {
extern float fHk2BSScaleSC_BGSGameScriptArgumentHelpers;
extern float vHk2BSScaleSC_BGSGameScriptArgumentHelpers;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptArgumentHelpers;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptArgumentHelpers;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptArgumentHelpers()
{
	vHk2BSScaleSC_BGSGameScriptArgumentHelpers = fHk2BSScaleSC_BGSGameScriptArgumentHelpers;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptArgumentHelpers = fHk2BSScaleSC_BGSGameScriptArgumentHelpers;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptArgumentHelpers = fHk2BSScaleSC_BGSGameScriptArgumentHelpers;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptArgumentHelpers

// @f4 0x142bf6b10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptArgumentHelpers {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct ReferenceSlot
{
    NiRefObject* object;
    uint64_t handle;
};

const int32_t slotCount = 0x200000;
extern ReferenceSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[slotCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptArgumentHelpers()
{
    int32_t index = slotCount - 1;
    ReferenceSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + slotCount;
    do
    {
        NiRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->references) & 0x3ff) == 0)
            object->DeleteThis();
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptArgumentHelpers

// @f4 0x142bf6b70
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptArgumentHelpers()
{
}

// @f4 0x142bf6b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptArgumentHelpers {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptArgumentHelpers()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptArgumentHelpers

// @f4 0x142bf6b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptArgumentHelpers {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptArgumentHelpers()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameScriptArgumentHelpers

// @f4 0x142bf6ba0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptArgumentHelpers {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptArgumentHelpers;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptArgumentHelpers() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptArgumentHelpers); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptArgumentHelpers

// @f4 0x142bf6bb0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptArgumentHelpers {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptArgumentHelpers;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptArgumentHelpers() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptArgumentHelpers); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptArgumentHelpers

// @f4 0x142bf6bc0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptArgumentHelpers {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptArgumentHelpers;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptArgumentHelpers() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptArgumentHelpers); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptArgumentHelpers

// @f4 0x142bf6bd0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptArgumentHelpers {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptArgumentHelpers;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptArgumentHelpers() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptArgumentHelpers); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptArgumentHelpers

// @f4 0x142bf6be0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptArgumentHelpers
