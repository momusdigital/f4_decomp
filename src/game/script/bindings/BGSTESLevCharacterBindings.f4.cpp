// Functions of game/script/bindings/BGSTESLevCharacterBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/TESObjectWEAP.h"
#include "TESObjectREFR.h"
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

// @f4 0x1413f2350  game/script/bindings/BGSTESLevCharacterBindings.cpp:50
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
extern const char str_LeveledActor[];
extern const char str_AddForm[];
void GameScript_mem_LeveledActor_AddForm();
void* __fastcall BSScript_NativeFunction2_TESLevCharacter_void_TESForm_unsigned_int_ctor(void* obj, const char* fnName, const char* clsName, void (*cb)(), void* vmHolder);
extern const char str_Revert[];
extern void* BSScript_NativeFunction0_TESLevCharacter_void_vftable[];
void GameScript_BindTESLevCharacterToScript_mem_LeveledActor_Revert_LeveledActor_Revert();
void __fastcall BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* obj, const char* fnName, const char* clsName, bool isStatic, uint32_t numParams);
}

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct ParamEntry {
    uint64_t name;
    uint64_t type;
};

struct NativeFn {
    void* vtbl;
    uint8_t pad08[0x20];
    uint64_t retType;
    ParamEntry* params;
    uint8_t pad38[0x0a];
    uint8_t flag42;
    uint8_t pad43[0x0d];
    void (*cb)();
};

struct LocalVM {
    virtual void Pad0() = 0; virtual void Pad1() = 0; virtual void Pad2() = 0; virtual void Pad3() = 0;
    virtual void Pad4() = 0; virtual void Pad5() = 0; virtual void Pad6() = 0; virtual void Pad7() = 0;
    virtual void Pad8() = 0; virtual void Pad9() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0; virtual void Pad19() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual void RegisterFunction(NativeFn* fn) = 0;
    virtual void Pad28() = 0;
    virtual void SetFunctionFlag(const char* clsName, const char* fnName, bool flag) = 0;
};

struct VMHolder {
    LocalVM* vm;
};

// Registers TESLevCharacter native functions with the Papyrus virtual machine.
// src: PC_PDB_2019 0x1413f2350
void BindTESLevCharacterToScript(VMHolder* holder) {
    AutoTag guard(0x17);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NativeFn* obj0 = reinterpret_cast<NativeFn*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (obj0) {
        obj0 = reinterpret_cast<NativeFn*>(BSScript_NativeFunction2_TESLevCharacter_void_TESForm_unsigned_int_ctor(obj0, str_AddForm, str_LeveledActor, &GameScript_mem_LeveledActor_AddForm, holder));
    } else {
        obj0 = 0;
    }
    holder->vm->RegisterFunction(obj0);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NativeFn* obj1 = reinterpret_cast<NativeFn*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (obj1) {
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(obj1, str_Revert, str_LeveledActor, false, 0);
        obj1->vtbl = BSScript_NativeFunction0_TESLevCharacter_void_vftable;
        obj1->cb = &GameScript_BindTESLevCharacterToScript_mem_LeveledActor_Revert_LeveledActor_Revert;
        union { uint64_t raw; uint32_t lo; } ti;
        ti.raw = 0;
        ti.lo = 0;
        uint32_t curTag = etMemContextS;
        obj1->retType = ti.raw;
        etMemContextS = curTag;
    } else {
        obj1 = 0;
    }
    holder->vm->RegisterFunction(obj1);
}

// @f4 0x1413f2550  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction2_TESLevCharacter_void_TESForm_unsigned_int_ctor {
// src: PC_PDB_2019 0x1413f2550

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

template NativeFunction2<TESLevCharacter, void, TESForm*, unsigned int>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, TESLevCharacter*, TESForm*, unsigned int),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_TESLevCharacter_void_TESForm_unsigned_int_ctor
