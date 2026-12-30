// Functions of game/script/bindings/BGSTESObjectWEAPBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <utility>
#include "shared/BGSEquipIndex.h"
#include "shared/TESObjectWEAP.h"
#include "Actor.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSListForm.h"
#include "types/BGSCameraShot.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSLocation.h"
#include "types/BGSMessage.h"
#include "types/BGSOutfit.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/BGSBaseAlias.h"
#include "types/BGSSoundDescriptorForm.h"

// @f4 0x141446900  game/script/bindings/BGSTESObjectWEAPBindings.cpp:31
namespace ns_GameScript_mem_Weapon_Fire {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    template <class T> void PostErrorToLogger(const T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
};
} // namespace BSScript

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    unsigned int uiRefCount;
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    ~NiPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* pObject;
};

class TESObjectWEAP : public TESForm
{
};

class TESAmmo : public TESForm
{
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    NiPointer<TBO_InstanceData> spInstanceData;
};

// src: PC_PDB_2019 (BGSObjectInstanceT)
template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData = 0) : BGSObjectInstance(apObject, apInstanceData) {}
};


// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
};

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueWeaponFire(TESObjectWEAP* apWeapon, TESObjectREFR* apSource, BGSEquipIndex aEquipIndex, TESAmmo* apAmmo);
};

bool TESObjectREFR_IsCellLoaded(TESObjectREFR* apRef);

extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern const BGSEquipIndex BGSEquipIndex_DEFAULT;

namespace GameScript
{
// src: PC_PDB_2019 0x141446900
void mem_Weapon_Fire(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESObjectWEAP* apSelf, TESObjectREFR* arg1, TESAmmo* arg2)
{
    if (arg1)
    {
        if (TESObjectREFR_IsCellLoaded(arg1))
        {
            Actor* pActor = arg1->cFormType == 0x41 ? static_cast<Actor*>(arg1) : 0;
            TaskQueueInterface_pInstance->QueueWeaponFire(apSelf, arg1, (apSelf && pActor) ? pActor->GetWeaponEquipIndex(apSelf) : BGSEquipIndex_DEFAULT, arg2);
        }
        else
        {
            apVM->PostErrorToLogger("Cannot fire a weapon in an unloaded cell", auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot fire a weapon from a None source"), auiStackID, BSScript::ErrorLogger::kError);
    }
}
} // namespace GameScript
}   // namespace ns_GameScript_mem_Weapon_Fire

// @f4 0x141446aa0  game/script/bindings/BGSTESObjectWEAPBindings.cpp:70
namespace ns_GameScript_BindTESObjectWEAPToScript {
extern __declspec(thread) unsigned int etMemContextS;

struct MemoryContextScope {
    unsigned int uiPrev;
    MemoryContextScope(unsigned int auiContext) {
        uiPrev = etMemContextS;
        etMemContextS = auiContext;
    }
    ~MemoryContextScope() {
        etMemContextS = uiPrev;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) {
        if (apPtr) {
            apPtr->IncRef();
        }
    }
    static void Release(T* apPtr) {
        if (apPtr && apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCount<T>::Release(pPtr); }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESObjectWEAP;
class TESObjectREFR;
class TESAmmo;

namespace BSScript {
    class ObjectTypeInfo {
    public:
        virtual ~ObjectTypeInfo();
        void IncRef() { _InterlockedIncrement(&iRefCount); }
        long DecRef() { return _InterlockedDecrement(&iRefCount); }
        volatile long iRefCount; // 0x08
    };

    class TypeInfo {
    public:
        TypeInfo() : uiRawType(0) {}
        explicit TypeInfo(uint32_t auiType) : uiRawType(0) { eType = auiType; }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arType, bool abIsArray);

        union {
            uint64_t uiRawType;
            uint32_t eType;
        };
    };

    class IFunction;

    class IVirtualMachine {
    public:
        virtual ~IVirtualMachine();
        virtual void VFunc01();
        virtual void VFunc02();
        virtual void VFunc03();
        virtual void VFunc04();
        virtual void VFunc05();
        virtual void VFunc06();
        virtual void VFunc07();
        virtual void VFunc08();
        virtual bool GetObjectTypeInfoByFormType(uint32_t auiFormType, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arOut) const;
        virtual void VFunc0A();
        virtual void VFunc0B();
        virtual void VFunc0C();
        virtual void VFunc0D();
        virtual void VFunc0E();
        virtual void VFunc0F();
        virtual void VFunc10();
        virtual void VFunc11();
        virtual void VFunc12();
        virtual void VFunc13();
        virtual void VFunc14();
        virtual void VFunc15();
        virtual void VFunc16();
        virtual void VFunc17();
        virtual void VFunc18();
        virtual void VFunc19();
        virtual void VFunc1A();
        virtual void BindNativeMethod(IFunction* apFunc);
    };

    namespace NF_util {
        class NativeFunctionBase {
        protected:
            NativeFunctionBase(const char* apFuncName, const char* apClassName, bool abIsStatic, uint32_t auiNumParams);
        public:
            virtual ~NativeFunctionBase();
            uint8_t pad08[0x28 - 0x08];
            TypeInfo kReturnType; // 0x28
            uint8_t pad30[0x50 - 0x30];
        };
    }

    template <class TClass, class TRet>
    class NativeFunction0 : public NF_util::NativeFunctionBase {
    public:
        typedef TRet (*FuncPtr)(IVirtualMachine*, uint32_t, TClass*);

        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        NativeFunction0(const char* apFuncName, const char* apClassName, FuncPtr apFunc,
                        const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM);

        FuncPtr pFunc; // 0x50
    };

    template <class TClass, class TRet, class TArg1, class TArg2>
    class NativeFunction2 : public NF_util::NativeFunctionBase {
    public:
        typedef TRet (*FuncPtr)(IVirtualMachine*, uint32_t, TClass*, TArg1, TArg2);

        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        NativeFunction2(const char* apFuncName, const char* apClassName, FuncPtr apFunc,
                        const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM);

        FuncPtr pFunc; // 0x50
    };

    inline TypeInfo GetAmmoTypeInfo(IVirtualMachine* apVM) {
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;
        return apVM->GetObjectTypeInfoByFormType(0x2c, spType)
            ? TypeInfo(spType, false)
            : TypeInfo(1);
    }

    template <>
    __forceinline NativeFunction0<TESObjectWEAP, TESAmmo*>::NativeFunction0(
        const char* apFuncName, const char* apClassName, FuncPtr apFunc,
        const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM)
        : NF_util::NativeFunctionBase(apFuncName, apClassName, false, 0)
        , pFunc(apFunc)
    {
        MemoryContextScope kScope(0x12);
        kReturnType = GetAmmoTypeInfo(arVM.pPtr);
    }
}

extern TESAmmo* GameScript_mem_Weapon_GetAmmo(BSScript::IVirtualMachine*, uint32_t, TESObjectWEAP*);

namespace GameScript {
    // src: PC_PDB_2019 0x141446900
    void mem_Weapon_Fire(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, TESObjectWEAP* apWeapon, TESObjectREFR* apSource, TESAmmo* apAmmo);
    void BindTESObjectWEAPToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM);
}

// src: PC_PDB_2019 0x141446aa0
void GameScript::BindTESObjectWEAPToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM) {
    MemoryContextScope kScope(0x17);
    apVM->BindNativeMethod(
        reinterpret_cast<BSScript::IFunction*>(
            new BSScript::NativeFunction2<TESObjectWEAP, void, TESObjectREFR*, TESAmmo*>(
                "Fire", "Weapon", &mem_Weapon_Fire, apVM)));
    apVM->BindNativeMethod(
        reinterpret_cast<BSScript::IFunction*>(
            new BSScript::NativeFunction0<TESObjectWEAP, TESAmmo*>(
                "GetAmmo", "Weapon", &GameScript_mem_Weapon_GetAmmo, apVM)));
}
}   // namespace ns_GameScript_BindTESObjectWEAPToScript

// @f4 0x141447280  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_TESObjectWEAP_void_TESObjectREFR_TESAmmo_ctor {
// src: PC_PDB_2019 0x141447280

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<TESObjectWEAP, void, TESObjectREFR*, TESAmmo*>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, TESObjectWEAP*, TESObjectREFR*, TESAmmo*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_TESObjectWEAP_void_TESObjectREFR_TESAmmo_ctor

// @f4 0x1414474f0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectWEAP {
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
void* BSScript_TypeTraits_TESObjectWEAP_ExtractFromVariable(const void* apVariable, void* apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_TESAmmo(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectWEAP(LocalVariable& arSelf,
	Return* (*apStub)(IVirtualMachine*, unsigned int, Self*), VirtualMachine* apVM,
	unsigned int auiStackID, LocalVariable& arRetValue)
{
	Self* pSelf = static_cast<Self*>(BSScript_TypeTraits_TESObjectWEAP_ExtractFromVariable(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		LocalVariable kResult;
		BSScript_Internal_CreateVarFromValue_TESAmmo(&kResult, apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectWEAP
