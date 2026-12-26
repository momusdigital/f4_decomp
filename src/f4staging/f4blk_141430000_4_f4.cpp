// src/f4staging/f4blk_141430000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <utility>

// @f4 0x141434030
namespace f4m_141434030 {
// src: PC_PDB_2019 0x141434030

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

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

class Actor;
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
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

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
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cf9c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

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

extern "C" GameScript::IHandleReader* DAT_14671e578;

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
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(FUN_1413cf9c0(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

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
        const uint8_t uIsObject = (arSelf.varType.GetRawType() == TypeInfo::kObject) ? 1u : 0u;
        const uint8_t uMask = uIsObject;
        if ((uIsObject & uMask) != 0) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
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


template <class BaseT, class RetT, class P1, class P2, class P3, class P4, class P5>
class NativeFunction5 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2, P3, P4, P5);

    template <class R, class A1, class A2, class A3, class A4, class A5, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class A3, class A4, class A5, class D>
    struct StubHandler<R, A1, A2, A3, A4, A5, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, A3 p3, A4 p4, A5 p5, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2, p3, p4, p5), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class A3, class A4, class A5, class D>
    struct StubHandler<R, A1, A2, A3, A4, A5, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, A3 p3, A4 p4, A5 p5, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2, p3, p4, p5), *apVM);
            return true;
        }
    };
};

template bool NativeFunction5<GameScript::RefrOrInventoryObj, TESObjectREFR *, TESForm *, unsigned int, bool, bool, bool>::StubHandler<TESObjectREFR *, TESForm *, unsigned int, bool, bool, bool, false, NativeFunction5<GameScript::RefrOrInventoryObj, TESObjectREFR *, TESForm *, unsigned int, bool, bool, bool>::DummyStruct>::CallStub(Variable&, TESObjectREFR * (*)(IVirtualMachine*, unsigned int, GameScript::RefrOrInventoryObj*, TESForm *, unsigned int, bool, bool, bool), TESForm *, unsigned int, bool, bool, bool, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_141434030

// @f4 0x1414341b0
namespace f4m_1414341b0 {
// The object the native function is bound to.
struct Self_1414341b0;
// The object the native function returns.
struct Return_1414341b0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1414341b0;
struct VirtualMachine_1414341b0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word.
struct TypeInfo_1414341b0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1414341b0
{
	~Variable_1414341b0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1414341b0& operator=(Variable_1414341b0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1414341b0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_14139fdd0(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* FUN_141418500(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1414341b0(Variable_1414341b0& arSelf,
	Return_1414341b0* (*apStub)(IVirtualMachine_1414341b0*, unsigned int, Self_1414341b0*), VirtualMachine_1414341b0* apVM,
	unsigned int auiStackID, Variable_1414341b0& arRetValue)
{
	Self_1414341b0* pSelf = reinterpret_cast<Self_1414341b0*>(FUN_14139fdd0(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1414341b0 kResult;
		FUN_141418500(&kResult, apStub(reinterpret_cast<IVirtualMachine_1414341b0*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1414341b0

// @f4 0x141434250
namespace f4m_141434250 {
// src: PC_PDB_2019 0x141434250

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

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

class Actor;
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
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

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
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cf9c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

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

extern "C" GameScript::IHandleReader* DAT_14671e578;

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
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(FUN_1413cf9c0(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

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
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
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


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<float>, float, float>::StubHandler<BSScript::ArrayWrapper<float>, float, float, false, NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<float>, float, float>::DummyStruct>::CallStub(Variable&, BSScript::ArrayWrapper<float> (*)(IVirtualMachine*, unsigned int, TESObjectREFR*, float, float), float, float, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_141434250

// @f4 0x141434350
namespace f4m_141434350 {
// src: PC_PDB_2019 0x141434350

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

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

class Actor;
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
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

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
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cf9c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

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

extern "C" GameScript::IHandleReader* DAT_14671e578;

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
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(FUN_1413cf9c0(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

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
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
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


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<Actor * >, BGSKeyword *, BGSKeyword *>::StubHandler<BSScript::ArrayWrapper<Actor * >, BGSKeyword *, BGSKeyword *, false, NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<Actor * >, BGSKeyword *, BGSKeyword *>::DummyStruct>::CallStub(Variable&, BSScript::ArrayWrapper<Actor * > (*)(IVirtualMachine*, unsigned int, TESObjectREFR*, BGSKeyword *, BGSKeyword *), BGSKeyword *, BGSKeyword *, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_141434350

// @f4 0x141434450
namespace f4m_141434450 {
// src: PC_PDB_2019 0x141434450

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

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

class Actor;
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
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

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
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cf9c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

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

extern "C" GameScript::IHandleReader* DAT_14671e578;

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
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(FUN_1413cf9c0(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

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
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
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


template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class D>
    struct StubHandler<R, true, D> {
        static bool CallStub(Variable&, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0), *apVM);
            return true;
        }
    };
};

template bool NativeFunction0<TESObjectREFR, BSScript::ArrayWrapper<BGSLocationRefType * > >::StubHandler<BSScript::ArrayWrapper<BGSLocationRefType * >, false, NativeFunction0<TESObjectREFR, BSScript::ArrayWrapper<BGSLocationRefType * > >::DummyStruct>::CallStub(Variable&, BSScript::ArrayWrapper<BGSLocationRefType * > (*)(IVirtualMachine*, unsigned int, TESObjectREFR*), Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_141434450

// @f4 0x141434530
namespace f4m_141434530 {
// src: PC_PDB_2019 0x141434530

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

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

class Actor;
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
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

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
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cf9c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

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

extern "C" GameScript::IHandleReader* DAT_14671e578;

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
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(FUN_1413cf9c0(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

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
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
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


template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, Actor *>::StubHandler<BSScript::ArrayWrapper<TESObjectREFR * >, Actor *, false, NativeFunction1<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, Actor *>::DummyStruct>::CallStub(Variable&, BSScript::ArrayWrapper<TESObjectREFR * > (*)(IVirtualMachine*, unsigned int, TESObjectREFR*, Actor *), Actor *, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_141434530

// @f4 0x141434620
namespace f4m_141434620 {
// src: PC_PDB_2019 0x141434620

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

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

class Actor;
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
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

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
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cf9c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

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

extern "C" GameScript::IHandleReader* DAT_14671e578;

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
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(FUN_1413cf9c0(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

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
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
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


template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, BGSKeyword *>::StubHandler<BSScript::ArrayWrapper<TESObjectREFR * >, BGSKeyword *, false, NativeFunction1<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, BGSKeyword *>::DummyStruct>::CallStub(Variable&, BSScript::ArrayWrapper<TESObjectREFR * > (*)(IVirtualMachine*, unsigned int, TESObjectREFR*, BGSKeyword *), BGSKeyword *, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_141434620

// @f4 0x141434710
namespace f4m_141434710 {
// src: PC_PDB_2019 0x141434710

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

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

class Actor;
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
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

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
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cf9c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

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

extern "C" GameScript::IHandleReader* DAT_14671e578;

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
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(FUN_1413cf9c0(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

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
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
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


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, BGSKeyword *, unsigned int>::StubHandler<BSScript::ArrayWrapper<TESObjectREFR * >, BGSKeyword *, unsigned int, false, NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, BGSKeyword *, unsigned int>::DummyStruct>::CallStub(Variable&, BSScript::ArrayWrapper<TESObjectREFR * > (*)(IVirtualMachine*, unsigned int, TESObjectREFR*, BGSKeyword *, unsigned int), BGSKeyword *, unsigned int, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_141434710

// @f4 0x141434800
namespace f4m_141434800 {
// src: PC_PDB_2019 0x141434800

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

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

class Actor;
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
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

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
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cf9c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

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

extern "C" GameScript::IHandleReader* DAT_14671e578;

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
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(FUN_1413cf9c0(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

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
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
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


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, BGSKeyword *, BGSKeyword *>::StubHandler<BSScript::ArrayWrapper<TESObjectREFR * >, BGSKeyword *, BGSKeyword *, false, NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, BGSKeyword *, BGSKeyword *>::DummyStruct>::CallStub(Variable&, BSScript::ArrayWrapper<TESObjectREFR * > (*)(IVirtualMachine*, unsigned int, TESObjectREFR*, BGSKeyword *, BGSKeyword *), BGSKeyword *, BGSKeyword *, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_141434800

// @f4 0x141434900
namespace f4m_141434900 {
// src: PC_PDB_2019 0x141434900

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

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

class Actor;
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
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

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
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cf9c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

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

extern "C" GameScript::IHandleReader* DAT_14671e578;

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
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(FUN_1413cf9c0(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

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
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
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


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, TESForm *, float>::StubHandler<BSScript::ArrayWrapper<TESObjectREFR * >, TESForm *, float, false, NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, TESForm *, float>::DummyStruct>::CallStub(Variable&, BSScript::ArrayWrapper<TESObjectREFR * > (*)(IVirtualMachine*, unsigned int, TESObjectREFR*, TESForm *, float), TESForm *, float, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_141434900

// @f4 0x141434a00
namespace f4m_141434a00 {
// src: PC_PDB_2019 0x141434a00

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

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

class Actor;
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
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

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
void* FUN_14139f590(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fa10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_14139fb90(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a7eb0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413a90c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cc290(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413cf9c0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f10a0(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413f6e70(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_1413fb230(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* FUN_141451150(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable FUN_141416aa0(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417150(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141416f20(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417380(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable FUN_141417c40(TESFaction*, BSScript::IVirtualMachine&);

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

extern "C" GameScript::IHandleReader* DAT_14671e578;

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
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return FUN_141416f20(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return FUN_141416aa0(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return FUN_141417150(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(FUN_1413f6e70(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return FUN_141417380(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(FUN_14139fb90(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return FUN_141417c40(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(FUN_14139f590(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(FUN_14139fa10(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(FUN_1413a7eb0(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(FUN_1413a90c0(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(FUN_1413cc290(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(FUN_1413cf9c0(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(FUN_1413f10a0(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(FUN_1413fb230(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(FUN_141451150(arVar, arVM)); } };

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
            if (pObj && DAT_14671e578->IsType(0x40, pObj->GetHandle())) {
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


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, ActorValueInfo const *, unsigned int>::StubHandler<BSScript::ArrayWrapper<TESObjectREFR * >, ActorValueInfo const *, unsigned int, false, NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR * >, ActorValueInfo const *, unsigned int>::DummyStruct>::CallStub(Variable&, BSScript::ArrayWrapper<TESObjectREFR * > (*)(IVirtualMachine*, unsigned int, TESObjectREFR*, ActorValueInfo const *, unsigned int), ActorValueInfo const *, unsigned int, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_141434a00
