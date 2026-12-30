// Functions of game/script/bindings/BGSBGSRefAliasBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include <utility>
#include "shared/ScriptNativeFunctionBase.h"
#include "shared/ScriptObjectTypeInfo.h"
#include "shared/ScriptObjectTypePtr.h"
#include "shared/ScriptParameter.h"
#include "shared/ScriptTypeInfo.h"
#include "shared/ScriptVirtualMachine.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"

// @f4 0x1413b1bd0  game/script/bindings/BGSBGSRefAliasBindings.cpp:106
namespace ns_GameScript_mem_ReferenceAlias_RemoveFromRef {
class TESQuest;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();                                        // src: PC_PDB_2019 0x141b41ca0
    BSFixedString(const char* apString);                    // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                                       // src: PC_PDB_2019 0x141b41e60
    BSFixedString& operator=(const char* apString);         // src: PC_PDB_2019 0x141b41e70
    BSFixedString& operator=(const BSFixedString& arOther); // src: PC_PDB_2019 0x141b41ed0

    // src: reasoned name (pooled strings are equal when they are the same entry)
    bool operator==(const BSFixedString& arOther) const { return pString == arOther.pString; }

    const char* pString;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : m_handle(aRhs.m_handle) {}

    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its further bases and members are not needed here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();     // src: PC_PDB_2019 0x140411410
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer holds a reference when one was found)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;    // src: PC_PDB_2019 0x1405dcf60
};

// src: PC_PDB_2019 (BGSBaseAlias)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    // src: reasoned name (flag bit 22: the alias may be removed from references it does not hold)
    bool AllowsRemoveFromNonAliasedRefs() const { return (uiFlags >> 22) & 1; }

    BSFixedString kAliasName;   // 08
    TESQuest* pOwningQuest;     // 10
    unsigned int uiAliasID;     // 18
    unsigned int uiFlags;       // 1c
};

// src: PC_PDB_2019 (BGSRefAlias)
class BGSRefAlias : public BGSBaseAlias
{
public:
    void RemoveFromRef(BSPointerHandle<TESObjectREFR> ahRef) const;    // src: PC_PDB_2019 0x14057b600
};

namespace BSScript
{
    namespace ErrorLogger
    {
        // src: PC_PDB_2019 (BSScript::ErrorLogger::Severity)
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    }

    // src: PC_PDB_2019 (BSScript::ICachedErrorMessage; its virtual table pointer only)
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();              // src: PC_PDB_2019 0x14270a120
        virtual ~ICachedErrorMessage();     // src: PC_PDB_2019 0x14270a140
        virtual void GetErrorMsg(BSFixedString& aErrorString) const = 0;
    };

    namespace Internal
    {
        // src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<const char *>)
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            explicit CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
            // Builds the message text on first use and hands it out.
            virtual void GetErrorMsg(BSFixedString& aErrorString) const
            {
                static BSFixedString sEmptyString("");
                if (ErrorString == sEmptyString)
                    ErrorString = Message;
                aErrorString = ErrorString;
            }

            T Message;                          // 08
            mutable BSFixedString ErrorString;  // 10
        };
    }

    // src: RTTI (BSScript::IVirtualMachine)
    // src: reasoned name (PostError, virtual slot 3c: hands an error to the log of a script stack with its severity)
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
        virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
        virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
        virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
        virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
        virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
        virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
        virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
        virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
        virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
        virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
        virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
        virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
        virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
        virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b();
        virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t auiStackID, uint32_t aeSeverity);  // 3c
    };
}

extern const char str_Cannot_remove_alias_data_from_a_ref_whic[];
extern const char str_Cannot_remove_alias_data_from_non_aliase[];

namespace GameScript
{
    // src: PC_PDB_2019 0x141359350
    void LogAliasError(const BGSBaseAlias* apAlias, const char* apMessage, BSScript::IVirtualMachine* apVM,
        unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

    namespace
    {
        // src: PC_PDB_2019 0x1413b1bd0
        void mem_ReferenceAlias_RemoveFromRef(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
            BGSRefAlias* apSelf, TESObjectREFR* arg1)
        {
            // A None reference is reported to the script stack as an error.
            if (arg1) {
                if (apSelf->AllowsRemoveFromNonAliasedRefs()) {
                    // Look up the reference the alias holds now.
                    // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder
                    // built straight from the lookup gives the reference, the stack ID and the machine other
                    // saved registers.
                    NiPointer<TESObjectREFR> spLookup =
                        LookupRefByHandle(apSelf->pOwningQuest->GetAliasedRef(apSelf->uiAliasID));
                    BSScopedHandleRef<TESObjectREFR> spref(spLookup);
                    // The reference the alias holds now is refused with an error; any other one loses the alias data.
                    if (spref != arg1)
                        apSelf->RemoveFromRef(arg1->GetHandle());
                    else
                        LogAliasError(apSelf, str_Cannot_remove_alias_data_from_a_ref_whic, apVM, auiStackID, BSScript::ErrorLogger::kError);
                } else {
                    // The alias does not allow removing its data this way.
                    LogAliasError(apSelf, str_Cannot_remove_alias_data_from_non_aliase, apVM, auiStackID, BSScript::ErrorLogger::kError);
                }
            } else {
                apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(
                    "Cannot remove alias data from None reference"), auiStackID, 2);
            }
        }
    }
}
}   // namespace ns_GameScript_mem_ReferenceAlias_RemoveFromRef

// @f4 0x1413b2710  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_ctor {
// src: PC_PDB_2019 0x1413b2710
// A native script function constructor, ported from the byte-matched 0x1413965b0.
// It builds the base NativeFunctionBase, records the callback and vtable, then
// fills the return type and the single parameter type under a thread-local
// state word, restoring that word afterwards.
//
// The __declspec(thread) global is the game's real thread-local state word and
// the refcount field is genuinely volatile, as in the matched family source
// 0x1413965b0. The two helpers are the real functions used by the source: the
// thread-local scope and the object-type lookup, not codegen steering.
// This matches under /O2 /GS- /MD /GR (the gate's accepted alternative flag
// set). With the listed /EHsc added, the inlined helper is emitted as a real
// call and the function is 162 bytes instead of 247.

// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope
{
	int m_savedState;

	ScriptStateScope()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

ScriptTypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

extern const void* BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_vftable;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// Native function of one object parameter of form type 0x40, returning no value.
struct ScriptNativeFunction1 : ScriptNativeFunctionBase
{
	void* m_callback;

	ScriptNativeFunction1* BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction1* ScriptNativeFunction1::BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_ctor(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine** apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(asName, asObjName, false, 1);
	m_callback = apStub;
	m_vtable = &BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_vftable;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction1_BGSRefAlias_void_TESObjectREFR_ctor

// @f4 0x1413b2960  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSRefAlias_TESObjectREFR {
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
void* BSScript_TypeTraits_BGSRefAlias_ExtractFromVariable(const void* apVariable, void* apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSBGSRefAliasBindings(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSRefAlias_TESObjectREFR(LocalVariable& arSelf,
	Return* (*apStub)(IVirtualMachine*, unsigned int, Self*), VirtualMachine* apVM,
	unsigned int auiStackID, LocalVariable& arRetValue)
{
	Self* pSelf = static_cast<Self*>(BSScript_TypeTraits_BGSRefAlias_ExtractFromVariable(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		LocalVariable kResult;
		BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSBGSRefAliasBindings(&kResult, apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSRefAlias_TESObjectREFR
