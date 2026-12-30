// Functions of game/script/bindings/BGSBGSBaseAliasBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <utility>
#include "BSFixedString.h"

// @f4 0x1413a5da0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESQuest_BGSBGSBaseAliasBindings {
// BSScript_Internal_BindCObject_TESQuest_BGSBGSBaseAliasBindings: binds a script object to the game object it stands for: looks up the type id of the object's script
// type, takes the object's handle from the handle policy, and binds when the handle is of that type or is the empty
// handle. Names after CommonLibF4 (BSScript.h: Object, ObjectTypeInfo, IObjectHandlePolicy, IVirtualMachine,
// ObjectBindPolicy; BSTSmartPointer.h); private stand-ins until include/ has them, unnamed slots by offset.

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    long refCount;
    uint8_t unknown00c[0x4];
    BSFixedString name;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : _ptr(0)
    {
        if (other._ptr)
        {
            _ptr = other._ptr;
            _InterlockedIncrement(&_ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        if (_ptr && _InterlockedDecrement(&_ptr->refCount) == 0)
            delete _ptr;
    }

    T* operator->() const { return _ptr; }

    T* _ptr;
};

class Object
{
public:
    uint8_t unknown000[0x8];
    BSTSmartPointer<ObjectTypeInfo> type;
};

class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t type, size_t handle) const;
    virtual bool GetHandleType(size_t handle, uint32_t& type) const;
    virtual bool IsHandleLoaded(size_t handle) const;
    virtual bool IsHandleObjectAvailable(size_t handle) const;
    virtual bool ShouldAttemptToCleanHandle(size_t handle) const;
    virtual size_t EmptyHandle() const;
    virtual size_t GetHandleForObject(uint32_t type, const void* object) const;
};

class ObjectBindPolicy
{
public:
    void BindObject(const BSTSmartPointer<Object>& object, size_t handle);   // BindObject (src: CommonLibF4 id 709728)
};
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& objectTypeName, uint32_t& typeID) const;
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void CreateStruct();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void BindNativeMethod();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void unknown128();
    virtual void unknown130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void unknown168();
    virtual void unknown170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual ObjectBindPolicy& GetObjectBindPolicy();
};

void BSScript_Internal_BindCObject_TESQuest_BGSBGSBaseAliasBindings(const BSTSmartPointer<Object>& object, const void* akCObj, IObjectHandlePolicy& akHandlePolicy,
                   IVirtualMachine& arVM)
{
    uint32_t typeID = 0;
    BSTSmartPointer<ObjectTypeInfo> typeInfo(object->type);
    if (arVM.GetTypeIDForScriptObject(typeInfo->name, typeID))
    {
        size_t handle = akHandlePolicy.GetHandleForObject(0x50, akCObj);   // kQUST (CommonLibF4 TESForms.h)
        if (akHandlePolicy.HandleIsType(typeID, handle) || handle == akHandlePolicy.EmptyHandle())
            arVM.GetObjectBindPolicy().BindObject(object, handle);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESQuest_BGSBGSBaseAliasBindings

// @f4 0x1413a60b0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSBaseAlias_TESQuest {
// The object the native function is bound to.
struct Self;
// The object the native function returns.
struct Return;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine;
struct VirtualMachine;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct LocalVariable
{
	~LocalVariable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	LocalVariable& operator=(LocalVariable&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* BSScript_TypeTraits_BGSBaseAlias_ExtractFromVariable(const void* apVariable, void* apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_TESQuest_BGSBGSBaseAliasBindings(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSBaseAlias_TESQuest(LocalVariable& arSelf,
	Return* (*apStub)(IVirtualMachine*, unsigned int, Self*), VirtualMachine* apVM,
	unsigned int auiStackID, LocalVariable& arRetValue)
{
	Self* pSelf = static_cast<Self*>(BSScript_TypeTraits_BGSBaseAlias_ExtractFromVariable(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		LocalVariable kResult;
		BSScript_Internal_CreateVarFromValue_TESQuest_BGSBGSBaseAliasBindings(&kResult, apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSBaseAlias_TESQuest
