// src/f4staging/f4blk_1413d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1413d61d0
namespace f4m_1413d61d0 {
// src: PC_PDB_2019 0x1414398b0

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
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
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

template bool NativeFunction1<StaticFunctionTag, float, float>::StubHandler<float, float, true, NativeFunction1<StaticFunctionTag, float, float>::DummyStruct>::CallStub(Variable&, float (*)(IVirtualMachine*, unsigned int, void*, float), float, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413d61d0

// @f4 0x1413d6260
namespace f4m_1413d6260 {
// src: PC_PDB_2019 0x1414398b0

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
    static Actor* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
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

template bool NativeFunction2<StaticFunctionTag, float, float, float>::StubHandler<float, float, float, true, NativeFunction2<StaticFunctionTag, float, float, float>::DummyStruct>::CallStub(Variable&, float (*)(IVirtualMachine*, unsigned int, void*, float, float), float, float, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413d6260

// @f4 0x1413d66c0
namespace f4m_1413d66c0 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d66c0;

void FUN_14270a120(CachedErrorMessageBase_1413d66c0* message);
void FUN_14270a140(CachedErrorMessageBase_1413d66c0* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0800[];

struct CachedErrorMessageBase_1413d66c0
{
    CachedErrorMessageBase_1413d66c0() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d66c0() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d66c0 : CachedErrorMessageBase_1413d66c0
{
    CachedErrorMessageString_1413d66c0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d66c0Arg;

class VirtualMachine_1413d66c0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d66c0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d66c0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d66c0Object;
class Unknown1413d66c0Type;

void FUN_1426ed160(Unknown1413d66c0Object* object);
int FUN_1426ed210(Unknown1413d66c0Object* object);
void FUN_1426ebfa0(Unknown1413d66c0Object* object);
Unknown1413d66c0Type* FUN_1426ec110(Unknown1413d66c0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d66c0Object.
class Unknown1413d66c0Ref {
public:
    explicit Unknown1413d66c0Ref(Unknown1413d66c0Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d66c0Ref()
    {
        Unknown1413d66c0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d66c0Object* object;
};

class Unknown1413d66c0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d66c0Type* GetType() = 0;
};

extern Unknown1413d66c0TypeSource* DAT_14671e578;

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145adcde0;
bool FUN_141327600(Unknown145adcde0* handler, Unknown1413d66c0Arg* argument);
void FUN_141327160(Unknown145adcde0* handler, Unknown1413d66c0Ref* ref, Unknown1413d66c0Arg* argument);
void FUN_141359110(Unknown1413d66c0Arg* argument, const char* text, VirtualMachine_1413d66c0* vm, uint32_t stackID, uint32_t severity);

void FUN_1413d66c0(VirtualMachine_1413d66c0* vm, uint32_t stackID, Unknown1413d66c0Object* object, Unknown1413d66c0Arg* argument)
{
    Unknown1413d66c0Type* expected = DAT_14671e578->GetType();
    if (FUN_1426ec110(object) != expected) {
        Unknown145adcde0* handler = DAT_145adcde0;
        if (FUN_141327600(handler, argument)) {
            Unknown1413d66c0Ref ref(object);
            FUN_141327160(handler, &ref, argument);
        } else {
            FUN_141359110(argument, "is not a valid inventory item or form list", vm, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d66c0 message(DAT_142da0800);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d66c0

// @f4 0x1413d6df0
namespace f4m_1413d6df0 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d6df0;

void FUN_14270a120(CachedErrorMessageBase_1413d6df0* message);
void FUN_14270a140(CachedErrorMessageBase_1413d6df0* message);
void FUN_141b41ca0(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];

struct CachedErrorMessageBase_1413d6df0
{
    CachedErrorMessageBase_1413d6df0() { FUN_14270a120(this); }
    ~CachedErrorMessageBase_1413d6df0() { FUN_14270a140(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d6df0 : CachedErrorMessageBase_1413d6df0
{
    CachedErrorMessageString_1413d6df0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        FUN_141b41ca0(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};



// A reference-counted object; the class is not identified yet.
class Unknown1413d6df0Object;

void FUN_1426ed160(Unknown1413d6df0Object* object);
int FUN_1426ed210(Unknown1413d6df0Object* object);
void FUN_1426ebfa0(Unknown1413d6df0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d6df0Object.
class Unknown1413d6df0Ref {
public:
    explicit Unknown1413d6df0Ref(Unknown1413d6df0Object* object) : object(object)
    {
        if (object) {
            FUN_1426ed160(object);
        }
    }
    ~Unknown1413d6df0Ref()
    {
        Unknown1413d6df0Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d6df0Object* object;
};

// Script type information, reference counted.  src: modding community (BSScript::ObjectTypeInfo)
class ObjectTypeInfo_1413d6df0
{
public:
    virtual ~ObjectTypeInfo_1413d6df0();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;
};

// Owning pointer to an ObjectTypeInfo.
struct ObjectTypeInfoPtr_1413d6df0
{
    ObjectTypeInfoPtr_1413d6df0() : info(0) {}
    ~ObjectTypeInfoPtr_1413d6df0()
    {
        ObjectTypeInfo_1413d6df0* held = info;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    ObjectTypeInfo_1413d6df0* info;
};

class ScriptObject_1413d6df0;

// Owning pointer to a script object.
struct ScriptObjectPtr_1413d6df0
{
    ScriptObjectPtr_1413d6df0() : object(0) {}

    ScriptObject_1413d6df0* object;
};

class VirtualMachine_1413d6df0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual bool GetScriptObjectType(const BSFixedString& name, ObjectTypeInfoPtr_1413d6df0* type) = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual bool CastObject(Unknown1413d6df0Ref* object, ObjectTypeInfoPtr_1413d6df0* type, ScriptObjectPtr_1413d6df0* result) = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d6df0* message, uint32_t stackID, uint32_t severity) = 0;
};

int FUN_141b42170(const BSFixedString& name);

ScriptObjectPtr_1413d6df0 FUN_1413d6df0(VirtualMachine_1413d6df0* vm, uint32_t stackID, Unknown1413d6df0Object* object, const BSFixedString& name)
{
    ScriptObjectPtr_1413d6df0 result;
    if (FUN_141b42170(name)) {
        ObjectTypeInfoPtr_1413d6df0 type;
        if (vm->GetScriptObjectType(name, &type)) {
            if (type.info && (type.info->flags & 3) == 3) {
                Unknown1413d6df0Ref ref(object);
                vm->CastObject(&ref, &type, &result);
            }
        }
    } else {
        CachedErrorMessageString_1413d6df0 message("Cannot cast to a script with no name");
        vm->ReportError(&message, stackID, 2);
    }
    return result;
}
}   // namespace f4m_1413d6df0
