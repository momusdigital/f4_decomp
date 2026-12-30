// Functions of game/script/bindings/BGSBGSMessageBindings in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>
#include <intrin.h>
#include "shared/VMRefHandle.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSIntrusiveRefCounted.h"
#include "Actor.h"
#include "shared/BGSLocalizedString.h"
#include "types/TESConditionItem.h"
#include "shared/TESCondition.h"

// @f4 0x1413af080  game/script/bindings/BGSBGSMessageBindings.cpp:61
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_latentMem_Message_Show {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }

// Private stand-in (the shared header's class is incomplete): layout and
// members from the recorded class layout.
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* QString() const;
    unsigned int QLength() const;
    BSStringPool::Entry* pData;
};

template <class T, int N, class P>
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) {}
    BSStringT(const char* text) : data(0), length(0), capacity(0) { Set(text, 0); }
    bool Set(const char* text, size_t length);
    int SPrintF(const char* format, ...);
    char* data;
    uint16_t length;
    uint16_t capacity;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
    void Add(const char* text)
    {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<A> functor(this);
            index = AddUninitialized(functor, A::capacity, sizeof(T));
        }
        if (index != 0xffffffff) {
            T* element = reinterpret_cast<T*>(A::data) + index;
            if (element)
                new (element) T(text);
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};



struct MESSAGEBOX_BUTTON {
    BGSLocalizedString text;
    TESCondition conditions;
};


class BGSMessage : public TESForm {
public:
    unsigned int GetConvertedDescription(BSFixedString& description) const;
    static bool IsValidMessageText(const char* text);
    uint8_t unknown020[0x38];
    BSSimpleList<MESSAGEBOX_BUTTON*> ButtonList;
    uint8_t unknown068[0x10];
    unsigned int Flags;
    unsigned int DisplayTime;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() { uiRefCount = 0; }
    long uiRefCount;
};

class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char button) = 0;
};

namespace BSScript {
class IComplexType;
class TypeInfo {
public:
    enum RawType { Integer = 3 };
    TypeInfo(RawType rawType) { uData.pComplexTypeInfo = 0; uData.eRawType = rawType; }
    RawType GetRawType() const;
    union {
        RawType eRawType;
        IComplexType* pComplexTypeInfo;
    } uData;
};
class Variable {
public:
    Variable(const TypeInfo& type) : VarType(type), uiValue(0) {}
    void FromInt(int value)
    {
        if (VarType.GetRawType() == TypeInfo::Integer)
            uiValue = static_cast<unsigned int>(value);
    }
    void Cleanup();
    TypeInfo VarType;
    uint64_t uiValue;
};
class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void ReturnFromLatent(unsigned int stackID, const Variable& result);
};
namespace ErrorLogger { enum Severity { unknownSeverity = 2 }; }
}

enum WARNING_TYPES { unknownWarning = 0x1a };

class MessageMenuManager {
public:
    void Create_VariableButtons(const char* title, const char* text, IMessageBoxCallback* callback, WARNING_TYPES warning, const BSScrapArray<BSString>& buttons, bool first, bool second);
};

namespace SendHUDMessage { void ShowHUDMessage(const char* text, const char* title, bool first, bool second); }

// Empty string literal; the message for the error log; the default button caption; the reference for a button condition; the menu manager instance.
extern const char str_empty[];
extern const char str_contains_an_invalid_message_format_strin[];
extern const char str_empty_11[];
extern const char* sOk_uValue_str;
extern TESObjectREFR* pPlayer_2;
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

namespace GameScript {
void LogFormError(const TESForm* form, const char* message, BSScript::IVirtualMachine* vm, unsigned int stackID, BSScript::ErrorLogger::Severity severity);

namespace {

template <class T> class BSTSmartPointer {
public:
    BSTSmartPointer(T* a) : pPtr(a) { if (a) _InterlockedIncrement(&a->uiRefCount); }
    ~BSTSmartPointer() { T* p = pPtr; if (p && _InterlockedDecrement(&p->uiRefCount) == 0) delete p; }
    T* pPtr;
};
class ScriptMessageBoxCallback : public IMessageBoxCallback {
public:
    ScriptMessageBoxCallback(BSScript::IVirtualMachine* apVM, unsigned int auiStackID) : uiStackID(auiStackID), spVM(apVM) {}
    void operator()(char button) {}
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};


// src: PC_PDB_2019 0x1413af080
bool latentMem_Message_Show(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSMessage* apSelf, float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
{
    BSFixedString smessage;
    apSelf->GetConvertedDescription(smessage);
    if (BGSMessage::IsValidMessageText(smessage.QString())) {
        BSString messtext;
        messtext.SPrintF(smessage.QString(), (double)arg1, (double)arg2, (double)arg3, (double)arg4, (double)arg5, (double)arg6, (double)arg7, (double)arg8, (double)arg9);
        char* text = messtext.data;   // Q14: the formatted text, kept for the bytes (the PDB lists no such local)
        smessage = text ? text : str_empty;
        if (text)
            MemoryManager::Instance().Deallocate(text, false);
    } else {
        LogFormError(apSelf, str_contains_an_invalid_message_format_strin, apVM, auiStackID, static_cast<BSScript::ErrorLogger::Severity>(2));
    }

    if (apSelf->Flags & 1) {
        BSScrapArray<BSString> kbuttonText;
        bool needDefault = true;   // Q14: whether the default button is still needed, kept for the bytes (the PDB lists no such local)
        for (BSSimpleList<MESSAGEBOX_BUTTON*>* node = &apSelf->ButtonList; node; node = node->m_pkNext) {
            if (!node->m_item)
                break;
            if (node->m_item->conditions.IsTrue(pPlayer_2, 0)) {
                kbuttonText.Add(node->m_item->text.QString());
                needDefault = false;
            } else {
                kbuttonText.Add(str_empty_11);
            }
        }
        if (needDefault)
            kbuttonText.Add(sOk_uValue_str);
        void* memory = MemoryManager::Instance().Allocate(0x20, 0, false);
        IMessageBoxCallback* callback = memory ? new (memory) ScriptMessageBoxCallback(apVM, auiStackID) : 0;
        MessageMenuManager* manager = BSTSingletonSDMBase_pinstanceS_MessageMenuManager;   // Q14: the menu manager, kept for the bytes (the PDB lists no such local)
        manager->Create_VariableButtons(str_empty, smessage.QString(), callback, static_cast<WARNING_TYPES>(0x1a), kbuttonText, true, false);
    } else {
        if (smessage.QLength())
            SendHUDMessage::ShowHUDMessage(smessage.QString(), 0, true, true);
        BSScript::Variable result(BSScript::TypeInfo::Integer);
        result.FromInt(-1);
        apVM->ReturnFromLatent(auiStackID, result);
        result.Cleanup();
    }
    return true;
}

}
}
}   // namespace ns_GameScript_latentMem_Message_Show
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1413b0820  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction9_StubHandler_CallStub_BGSMessage {
// src: PC_PDB_2019 0x1414398b0



template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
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
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<BGSMessage*> {
    static BGSMessage* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};
template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT, class P1, class P2, class P3, class P4, class P5, class P6, class P7, class P8, class P9>
class NativeFunction9 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2, P3, P4, P5, P6, P7, P8, P9);

    template <class R, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, class D>
    struct StubHandler<R, A1, A2, A3, A4, A5, A6, A7, A8, A9, false, D>
    {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, A3 p3, A4 p4, A5 p5, A6 p6, A7 p7, A8 p8, A9 p9, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2, p3, p4, p5, p6, p7, p8, p9), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, class D>
    struct StubHandler<R, A1, A2, A3, A4, A5, A6, A7, A8, A9, true, D>
    {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, A3 p3, A4 p4, A5 p5, A6 p6, A7 p7, A8 p8, A9 p9, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2, p3, p4, p5, p6, p7, p8, p9), *apVM);
            return true;
        }
    };
};

template bool NativeFunction9<BGSMessage, bool, float, float, float, float, float, float, float, float, float>::StubHandler<bool, float, float, float, float, float, float, float, float, float, false, NativeFunction9<BGSMessage, bool, float, float, float, float, float, float, float, float, float>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BGSMessage*, float, float, float, float, float, float, float, float, float), float, float, float, float, float, float, float, float, float, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction9_StubHandler_CallStub_BGSMessage
