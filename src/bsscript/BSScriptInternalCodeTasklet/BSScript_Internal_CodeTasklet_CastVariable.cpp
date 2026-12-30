// BSScript::Internal::CodeTasklet::CastVariable: converts a script variable to a target type. Equal types copy
// the source; a var source is unwrapped and cast again silently. Otherwise the target's raw type decides: none
// keeps the none result; object casts the source object through the VM; string formats the source into a
// buffer; int, float and bool convert from the matching source kinds; var wraps a non-array source; struct
// accepts a none source. An array target takes a none source, or rebuilds a source array element by element
// through the VM. A failed cast posts a cached error unless silent.
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_ICachedErrorMessage.h"
#include <intrin.h>
#include <stdlib.h>
#include <utility>

// Cached error message vtable for failed variable casts (no PDB name in pack metadata).
extern "C" void* const BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_vftable;

struct BSTSmartPointerIntrusiveRefCount
{
    template <class TPointerTarget>
    static void Acquire(TPointerTarget* apObject)
    {
        if (apObject)
            apObject->IncRef();
    }

    template <class TPointerTarget>
    static void Release(TPointerTarget* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class TPointerTarget, class PointerPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(TPointerTarget* apObject) : pPtr(apObject) { PointerPolicy::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { PointerPolicy::Acquire(pPtr); }
    ~BSTSmartPointer() { PointerPolicy::Release(pPtr); }
    TPointerTarget* get() const { return pPtr; }
    TPointerTarget* operator->() const { return get(); }
    operator bool() const { return get() != 0; }

    TPointerTarget* pPtr;
};

namespace BSScript {

class IComplexType;
class ObjectTypeInfo;
class Object;
class Array;
class Variable;
class IVirtualMachine;
namespace Internal { class CodeTasklet; }

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7
    };

    TypeInfo()
    {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = kNone;
    }
    TypeInfo(RawType aeType)
    {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = aeType;
    }
    bool operator==(const TypeInfo& arOther) const { return uData.pComplexTypeInfo == arOther.uData.pComplexTypeInfo; }
    bool operator!=(const TypeInfo& arOther) const { return !(*this == arOther); }
    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;
    unsigned int GetRawBits() const { return static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(uData.pComplexTypeInfo)); }
    bool IsPrimitiveArray() const { return GetRawBits() - 11 <= 6; }
    bool IsComplex() const { return GetRawBits() >= 0x12; }
    bool IsArray() const   // Q14: stand-in body of the inline array test
    {
        unsigned int uiType = GetRawBits();
        return IsPrimitiveArray() || (IsComplex() && (uiType & 1));
    }
    void SetArray(bool abArray)   // Q14: stand-in body of the array flag setter
    {
        unsigned int uiType = GetRawBits();
        if (IsComplex())
        {
            if (abArray)
                uData.pComplexTypeInfo = reinterpret_cast<IComplexType*>(reinterpret_cast<unsigned __int64>(uData.pComplexTypeInfo) | 1);
            else
                uData.pComplexTypeInfo = reinterpret_cast<IComplexType*>(reinterpret_cast<unsigned __int64>(uData.pComplexTypeInfo) & ~1ull);
        }
        else
        {
            if (abArray)
            {
                if (uiType - 1 <= 6)
                    uiType += 10;
            }
            else if (uiType - 11 <= 6)
            {
                uiType -= 10;
            }
            uData.eRawType = static_cast<RawType>(uiType);
        }
    }

    union
    {
        RawType eRawType;
        IComplexType* pComplexTypeInfo;
    } uData;
};

class IComplexType : public BSIntrusiveRefCounted
{
public:
    virtual ~IComplexType();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
};

class ObjectTypeInfo : public IComplexType
{
public:
    virtual ~ObjectTypeInfo();
};

class Object
{
public:
    ~Object();
    unsigned int DecRef();
    static void operator delete(void* apObject) { MemoryManager::Instance().Deallocate(apObject, false); }
};

class Variable
{
public:
    Variable() : VarType(), uiValue(0) {}
    // Q14: assignment in constructor body instead of member initializer list matches inlined operand order
    Variable(const TypeInfo& arType) { VarType = arType; uiValue = 0; }
    Variable(const Variable& arOther) : VarType(), uiValue(0) { Assign(arOther); }
    ~Variable() { Cleanup(); }
    Variable& operator=(const Variable& arOther)
    {
        Assign(arOther);
        return *this;
    }
    // Q14: swap source fields into destination in reverse member order with explicit references
    Variable& operator=(Variable&& arOther)
    {
        Variable& lhs = *this;
        Variable& rhs = arOther;
        std::swap(rhs.VarType, lhs.VarType);
        std::swap(rhs.uiValue, lhs.uiValue);
        return lhs;
    }

    Variable AsVar() const;
    const BSTSmartPointer<Object>& AsObjectReference() const;
    const BSTSmartPointer<Array>& AsArrayReference() const;
    const BSFixedString& AsStringReference() const;
    void FromObject(const BSTSmartPointer<Object>& arObject, const BSTSmartPointer<ObjectTypeInfo>& arType);
    void FromArray(const BSTSmartPointer<Array>& arArray);
    void FromString(const BSFixedString& asString);
    void CastToString(char* apBuffer, unsigned int auiBufferSize, bool abQuoteStrings, bool abObjectHandles) const;

    // Q14: stand-in bodies of the inline value accessors
    bool IsInt() const { return VarType.GetRawType() == TypeInfo::kInt; }
    bool IsFloat() const { return VarType.GetRawType() == TypeInfo::kFloat; }
    bool IsBool() const { return VarType.GetRawType() == TypeInfo::kBool; }
    int GetInt() const { return IsInt() ? static_cast<int>(uiValue) : 0; }
    float GetFloat() const { return VarType.GetRawType() == TypeInfo::kFloat ? uiValue : 0.0f; }
    bool GetBool() const { return VarType.GetRawType() == TypeInfo::kBool && uiValue != 0; }
    void SetType(const TypeInfo& arType) { VarType = arType; }
    void SetInt(int aiValue)
    {
        if (IsInt())
            uiValue = static_cast<unsigned int>(aiValue);
    }
    void SetFloat(float afValue)
    {
        if (IsFloat())
            uiValue = reinterpret_cast<const unsigned int&>(afValue);
    }
    void SetBool(bool abValue)
    {
        if (IsBool())
            uiValue = abValue ? 1 : 0;
    }

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    friend class Internal::CodeTasklet;
    void Assign(const Variable& arOther);
    void Cleanup();
};

class Array
{
public:
    ~Array();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    static void operator delete(void* apArray) { MemoryManager::Instance().Deallocate(apArray, false); }

    unsigned int uiRefCount;
    TypeInfo ElementType;
    BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> Elements;
};

template <class T>
class TypeTraits;

// Q14: local TypeInfo and value intermediates keep inline operand numbering aligned with the retail object
template <>
class TypeTraits<BSFixedString>
{
public:
    static Variable CreateVarFromValue(const BSFixedString& arValue, IVirtualMachine&)
    {
        Variable kvar;
        TypeInfo ktype(TypeInfo::kString);
        kvar.SetType(ktype);
        kvar.FromString(arValue);
        return kvar;
    }
};

template <>
class TypeTraits<int>
{
public:
    static Variable CreateVarFromValue(int aiValue, IVirtualMachine&)
    {
        Variable kvar;
        TypeInfo ktype(TypeInfo::kInt);
        kvar.SetType(ktype);
        unsigned int uival = static_cast<unsigned int>(aiValue);
        kvar.SetInt(static_cast<int>(uival));
        return kvar;
    }
};

template <>
class TypeTraits<float>
{
public:
    static Variable CreateVarFromValue(float afValue, IVirtualMachine&)
    {
        Variable kvar;
        TypeInfo ktype(TypeInfo::kFloat);
        kvar.SetType(ktype);
        float fval = afValue;
        kvar.SetFloat(fval);
        return kvar;
    }
};

template <>
class TypeTraits<bool>
{
public:
    static Variable CreateVarFromValue(bool abValue, IVirtualMachine&)
    {
        Variable kvar;
        TypeInfo ktype(TypeInfo::kBool);
        kvar.SetType(ktype);
        bool bval = abValue;
        kvar.SetBool(bval);
        return kvar;
    }
};

template <>
class TypeTraits<Variable>
{
public:
    static Variable CreateVarFromValue(Variable aValue, IVirtualMachine& arVM);
};

class IVirtualMachine
{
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
    virtual bool CreateArray(const TypeInfo& arType, unsigned int auiSize, BSTSmartPointer<Array>& arArray);
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual bool CastObject(const BSTSmartPointer<Object>& arObject, const BSTSmartPointer<ObjectTypeInfo>& arType, BSTSmartPointer<Object>& arCastObject);
};

namespace Internal {

struct CastErrorCapture
{
    CastErrorCapture(const CodeTasklet* apTasklet, const Variable& arSource, const TypeInfo& arTargetType)
        : pTasklet(apTasklet), kSource(arSource), kTargetType(arTargetType) {}
    const CodeTasklet* pTasklet;
    Variable kSource;
    TypeInfo kTargetType;
};

struct CachedErrorMessageBase : public ICachedErrorMessage
{
    CachedErrorMessageBase() : ICachedErrorMessage() {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};

struct CachedErrorMessageHead
{
    CachedErrorMessageBase base;
    const void* pData;
    CachedErrorMessageHead(const void* apVtbl, const void* apData)
    {
        *reinterpret_cast<const void**>(&base) = apVtbl;
        pData = apData;
    }
};

struct CachedErrorMessageRaw
{
    CachedErrorMessageHead head;
    BSFixedString sCachedValue;
    CachedErrorMessageRaw(const void* apVtbl, const void* apData) : head(apVtbl, apData) {}
};

class VirtualMachine : public IVirtualMachine
{
};

} // Internal

class ErrorLogger
{
public:
    enum Severity
    {
        ERR_INFO = 0,
        ERR_WARNING = 1,
        ERR_ERROR = 2,
        ERR_FATAL = 3
    };

    void PostErrorRaw(const void* apVtbl, const void* apData, Severity aeSeverity)
    {
        Internal::CachedErrorMessageRaw kmessage(apVtbl, apData);
        PostCachedError(kmessage.head.base, aeSeverity);
    }

private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

class Stack;
class StackFrame;

namespace Internal {

class IFuncCallQuery : public BSIntrusiveRefCounted
{
public:
    virtual ~IFuncCallQuery();
};

class CodeTasklet : public IFuncCallQuery
{
public:
    enum ResumeReason
    {
        kResumeNone = 0
    };

private:
    Variable CastVariable(const TypeInfo& aTargetType, const Variable& aSource, bool abSilent) const;
    bool IsTrue(const Variable& arVar) const;

    Stack* pStack;
    VirtualMachine& rkVM;
    ErrorLogger& rkErrorLogger;
    ResumeReason eResumeReason;
    StackFrame* pTopFrame;
    unsigned int uiFrameMemoryPage;
    unsigned char ubJumpBitCount;
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;
};

// src: PC_PDB_2019 0x142777cf0
Variable CodeTasklet::CastVariable(const TypeInfo& aTargetType, const Variable& aSource, bool abSilent) const
{
    Variable kresult;
    if (aSource.VarType != aTargetType)
    {
        bool bsuccess = false;
        if (aSource.VarType.GetRawType() == TypeInfo::kVar)
        {
            kresult = CastVariable(aTargetType, aSource.AsVar(), true);
            bsuccess = true;
        }
        else
        {
            switch (aTargetType.GetRawType())
            {
            case TypeInfo::kNone:
                bsuccess = true;
                break;

            case TypeInfo::kObject:
                if (aSource.VarType.GetRawType() == TypeInfo::kNone)
                {
                    kresult = std::move(Variable(aTargetType));
                    bsuccess = true;
                }
                else if (aSource.VarType.GetRawType() != TypeInfo::kObject)
                {
                    kresult = std::move(Variable(aTargetType));
                }
                else
                {
                    BSTSmartPointer<ObjectTypeInfo> ptargetType(aTargetType.GetObjectTypeInfo());
                    const BSTSmartPointer<Object>& rsourceObj = aSource.AsObjectReference();
                    if (rsourceObj)
                    {
                        BSTSmartPointer<Object> pcastedObj;
                        if (rkVM.CastObject(rsourceObj, ptargetType, pcastedObj) && pcastedObj)
                            kresult.FromObject(pcastedObj, ptargetType);
                        else
                            kresult = std::move(Variable(aTargetType));
                    }
                    else
                    {
                        kresult = std::move(Variable(aTargetType));
                    }
                    bsuccess = true;
                }
                break;

            case TypeInfo::kStruct:
                if (aSource.VarType.GetRawType() == TypeInfo::kNone)
                {
                    kresult = std::move(Variable(aTargetType));
                    bsuccess = true;
                }
                else
                {
                    kresult = std::move(Variable(aTargetType));
                }
                break;

            case TypeInfo::kString:
            {
                char svarAsString[1024];
                aSource.CastToString(svarAsString, sizeof(svarAsString), false, false);
                kresult = TypeTraits<BSFixedString>::CreateVarFromValue(BSFixedString(svarAsString), rkVM);
                bsuccess = true;
                break;
            }

            case TypeInfo::kInt:
                switch (aSource.VarType.GetRawType())
                {
                case TypeInfo::kString:
                {
                    const BSFixedString& rstr = aSource.AsStringReference();
                    char* pendPtr = 0;
                    int ivalue = static_cast<int>(_strtoi64(rstr.QString(), &pendPtr, 10));
                    kresult = TypeTraits<int>::CreateVarFromValue(ivalue, rkVM);
                    bsuccess = true;
                    break;
                }
                case TypeInfo::kFloat:
                {
                    // Q14: check raw type directly to avoid redundant guard in GetFloat
                    float fvalue = aSource.VarType.GetRawType() == TypeInfo::kFloat ? reinterpret_cast<const float&>(aSource.uiValue) : 0.0f;
                    kresult = TypeTraits<int>::CreateVarFromValue(static_cast<int>(fvalue), rkVM);
                    bsuccess = true;
                    break;
                }
                case TypeInfo::kBool:
                {
                    // Q14: check raw type directly to avoid redundant guard in GetBool
                    bool bvalue = aSource.VarType.GetRawType() == TypeInfo::kBool ? aSource.uiValue != 0 : false;
                    kresult = TypeTraits<int>::CreateVarFromValue(bvalue ? 1 : 0, rkVM);
                    bsuccess = true;
                    break;
                }
                default:
                    break;
                }
                break;

            case TypeInfo::kFloat:
                switch (aSource.VarType.GetRawType())
                {
                case TypeInfo::kString:
                {
                    const BSFixedString& rstr = aSource.AsStringReference();
                    char* pendPtr = 0;
                    double dvalue = strtod(rstr.QString(), &pendPtr);
                    kresult = TypeTraits<float>::CreateVarFromValue(static_cast<float>(dvalue), rkVM);
                    bsuccess = true;
                    break;
                }
                case TypeInfo::kInt:
                {
                    float fvalue = static_cast<float>(aSource.GetInt());
                    kresult = TypeTraits<float>::CreateVarFromValue(fvalue, rkVM);
                    bsuccess = true;
                    break;
                }
                case TypeInfo::kBool:
                {
                    // Q14: check raw type directly to avoid redundant guard in GetBool
                    bool bvalue = aSource.VarType.GetRawType() == TypeInfo::kBool ? aSource.uiValue != 0 : false;
                    float fvalue = bvalue ? 1.0f : 0.0f;
                    kresult = TypeTraits<float>::CreateVarFromValue(fvalue, rkVM);
                    bsuccess = true;
                    break;
                }
                default:
                    break;
                }
                break;

            case TypeInfo::kBool:
            {
                bool bvalue = IsTrue(aSource);
                kresult = TypeTraits<bool>::CreateVarFromValue(bvalue, rkVM);
                bsuccess = true;
                break;
            }

            case TypeInfo::kVar:
                bsuccess = !aSource.VarType.IsArray();
                if (bsuccess)
                    kresult = TypeTraits<Variable>::CreateVarFromValue(aSource, rkVM);
                break;

            }

            // Q14: direct field array tests avoid introducing an extra stack home slot for aTargetType/sourceType
            if (!bsuccess && (static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(aTargetType.uData.pComplexTypeInfo)) - 11 <= 6 || (static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(aTargetType.uData.pComplexTypeInfo)) >= 0x12 && (reinterpret_cast<unsigned __int64>(aTargetType.uData.pComplexTypeInfo) & 1))))
            {
                TypeInfo sourceType = aSource.VarType;
                if (TypeInfo(sourceType).GetRawType() == TypeInfo::kNone)
                {
                    kresult = std::move(Variable(aTargetType));
                    bsuccess = true;
                }
                else if (static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(sourceType.uData.pComplexTypeInfo)) - 11 <= 6 || (static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(sourceType.uData.pComplexTypeInfo)) >= 0x12 && (reinterpret_cast<unsigned __int64>(sourceType.uData.pComplexTypeInfo) & 1)))
                {
                    // Q14: manual acquire/lock/release keeps source array pointer and lock in the same register class
                    Array* psourceArray = aSource.AsArrayReference().pPtr;
                    if (psourceArray)
                        psourceArray->IncRef();
                    bool bemptySource = true;
                    if (psourceArray)
                    {
                        psourceArray->ElementsLock.Lock();
                        if (psourceArray->Elements.size)
                        {
                            BSTSmartPointer<Array> pnewArray;
                            bemptySource = false;
                            if (rkVM.CreateArray(aTargetType, psourceArray->Elements.size, pnewArray))
                            {
                                bsuccess = true;
                                TypeInfo elementType = aTargetType;
                                if (elementType.IsArray())
                                {
                                    // Q14: identical arms merge during late flow optimization, giving elementType stack priority over psourceArray
                                    if (reinterpret_cast<unsigned __int64>(elementType.uData.pComplexTypeInfo) & 1)
                                        elementType.SetArray(false);
                                    else
                                        elementType.SetArray(false);
                                }
                                for (unsigned int uiIndex = 0; uiIndex < psourceArray->Elements.size; ++uiIndex)
                                {
                                    Variable* psrcData = static_cast<Variable*>(psourceArray->Elements.data);
                                    Variable* pnewData = static_cast<Variable*>(pnewArray->Elements.data);
                                    pnewData[uiIndex] = CastVariable(elementType, psrcData[uiIndex], false);
                                }
                                kresult = std::move(Variable(aTargetType));
                                kresult.FromArray(pnewArray);
                            }
                        }
                        psourceArray->ElementsLock.Unlock();
                    }
                    if (bemptySource)
                    {
                        bsuccess = true;
                        kresult = std::move(Variable(aTargetType));
                    }
                    if (psourceArray && psourceArray->DecRef() == 0)
                        delete psourceArray;
                }
            }
        }

        if (!bsuccess && !abSilent)
        {
            CastErrorCapture kcap(this, aSource, aTargetType);
            rkErrorLogger.PostErrorRaw(&BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_vftable, &kcap, ErrorLogger::ERR_ERROR);
        }
    }
    else
    {
        kresult = aSource;
    }
    return kresult;
}

} // Internal
} // BSScript
