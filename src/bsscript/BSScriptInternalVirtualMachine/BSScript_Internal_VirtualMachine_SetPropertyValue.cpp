#include <functional>
#include <memory>
#include <intrin.h>
#include <stdlib.h>
#include "MemoryManager.h"

inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

extern __declspec(thread) unsigned int etMemContextS;

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const char* s) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();


    const char* data;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();
extern const char str_empty[];
inline void* operator new(size_t, BSFixedString* p) throw() { return p; }
inline const BSFixedString& BSShaderDataEmptyPath() throw()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

extern const char str_s_does_not_have_a_property_named_s[];
extern const char str_Property_s_on_object_s_is_read_only_cann[];
extern const char str_Cannot_set_property_s_on_a_None_object[];
extern const char str_The_type_of_property_s_on_object_s_does_2[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_vftable[];
extern const void* const std_Func_impl_vftable_lambda_b16391e4[];

namespace BSScript
{
    class Object;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static bool ReleaseRef(T* p) throw()
    {
        return _InterlockedDecrement(&p->refCount) == 0;
    }
    static bool ReleaseRef(BSScript::Object* p) throw();

    template <class T>
    static void Acquire(T* p) throw()
    {
        _InterlockedIncrement(&p->refCount);
    }
};

template <class T, class Manager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(T* p) throw() : pPtr(0)
    {
        if (p)
        {
            Manager::Acquire(p);
            pPtr = p;
        }
    }
    void Attach(T* p) throw()
    {
        if (p)
        {
            Manager::Acquire(p);
            pPtr = p;
        }
    }
    BSTSmartPointer(T* p, int) throw() : pPtr(p)
    {
        if (p)
            Manager::Acquire(p);
    }
    BSTSmartPointer(const BSTSmartPointer& other) throw() : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Manager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer() throw()
    {
        T* p = pPtr;
        if (p && Manager::ReleaseRef(p))
            delete p;
    }

    T* pPtr;
};

template <class T>
class BSScrapArray;

template <class T>
class BSTThreadScrapSTLAllocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction(F* f) throw() : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), f)
    {
    }
    ~BSTThreadScrapFunction() throw() {}
};

namespace BSScript
{
    class Variable;

    bool ZeroFunctionArguments(BSScrapArray<Variable>& args);

    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor() throw();
        virtual void v01();
        virtual void v02();
        virtual void OnBegin() throw();
        virtual void OnEnd() throw();

        long refCount;
    };

    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();
        bool GetVariableIsConst(unsigned int index, bool includeParents) const throw();

        long refCount;
        char pad0C[4];
        BSFixedString name;
    };

    class Object
    {
    public:
        ~Object() throw();
        unsigned int DecRef() throw();

        char pad00[8];
        ObjectTypeInfo* type;
        long refCount;
    };

    class IFunction
    {
    public:
        virtual ~IFunction() throw();

        long refCount;
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone,
            kObject
        };

        TypeInfo() throw()
        {
            data.complexType = 0;
            data.rawType = 0;
        }
        RawType GetRawType() const throw();
        ObjectTypeInfo* GetObjectTypeInfo() const throw();

        union
        {
            void* complexType;
            int rawType;
        } data;
    };

}

inline bool BSTSmartPointerIntrusiveRefCount::ReleaseRef(BSScript::Object* p) throw()
{
    return p->DecRef() == 0;
}

namespace BSScript
{
    class Variable
    {
    public:
        Variable(const Variable& rhs) throw()
        {
            value = 0;
            Assign(rhs);
        }
        ~Variable() throw() { Cleanup(); }
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const throw();
        void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& obj,
            const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& type) throw();

        TypeInfo varType;
        unsigned __int64 value;

    private:
        void Assign(const Variable& rhs) throw();
        void Cleanup() throw();
    };

    class PropertyTypeInfo
    {
    public:
        PropertyTypeInfo() throw()
            : mode(0), autoVarIndex(0xFFFFFFFFu), userFlags(0), sourceName(BSShaderDataEmptyPath())
        {
        }

        BSFixedString name;
        BSFixedString docString;
        TypeInfo type;
        int mode;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> getFunction;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> setFunction;
        unsigned int autoVarIndex;
        int userFlags;
        BSFixedString sourceName;
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() throw();
        virtual ~ICachedErrorMessage() throw();
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T value) throw() : message(value) {}

            T message;
            BSFixedString text;
        };
    }

    struct ConstPropLambda
    {
        const char* asPropName;
        const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>* pkactualObjType;
    };

    class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
    {
    public:
        explicit CachedErrorMessageBase(const void* const* apVftable) throw()
        {
            *(const void* const**)this = apVftable;
        }
    };

    class __declspec(novtable) ConstPropCachedError : public CachedErrorMessageBase
    {
    public:
        explicit ConstPropCachedError(const ConstPropLambda& arFunctor) throw()
            : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_lambda_5b5da570_vftable), rFunctor(arFunctor)
        {
        }

        const ConstPropLambda& rFunctor;
        BSFixedString sCachedValue;
    };

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError
        };

        void PostError(char* message, Severity severity)
        {
            Internal::CachedErrorMessageImpl<char*> cached(message);
            PostCachedError(cached, severity);
        }

        void PostConstError(const ConstPropLambda& f, Severity severity)
        {
            ConstPropCachedError cached(f);
            PostCachedError(cached, severity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& message, Severity severity) throw();
    };

    struct FuncImplBase
    {
        virtual void v00();
        virtual void v01();
        virtual void v02();
        virtual void v03();
        virtual void DeleteThis(bool deallocate) throw();
    };

    class SetVarFunction
    {
    public:
        SetVarFunction(Variable& arVar) throw()
        {
            pVftable = std_Func_impl_vftable_lambda_b16391e4;
            pVar = &arVar;
            pImpl = reinterpret_cast<FuncImplBase*>(this);
        }
        ~SetVarFunction() throw()
        {
            if (pImpl)
                pImpl->DeleteThis(pImpl != reinterpret_cast<FuncImplBase*>(this));
        }
        operator const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>&() const throw()
        {
            return *reinterpret_cast<const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>*>(this);
        }

        const void* const* pVftable;
        Variable* pVar;
        void* pPad;
        FuncImplBase* pImpl;
    };

    namespace Internal
    {
        class AutoMemoryContext
        {
        public:
            AutoMemoryContext(unsigned int context) throw() : previous(etMemContextS)
            {
                etMemContextS = context;
            }
            ~AutoMemoryContext() throw() { etMemContextS = previous; }

            unsigned int previous;
        };

        class AutoDispatch
        {
        public:
            AutoDispatch(
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& c) throw()
                : callback(c)
            {
                if (callback.pPtr)
                    callback.pPtr->OnBegin();
            }
            ~AutoDispatch() throw()
            {
                if (callback.pPtr)
                    callback.pPtr->OnEnd();
            }

            BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> callback;
        };

        class VirtualMachine
        {
        public:
            virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
            virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
            virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
            virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
            virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
            virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
            virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33();
            virtual bool CastObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObject,
                const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apTargetType,
                BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apCastedObject) throw();
            virtual bool SetPropertyValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apSelf,
                const char* asPropName, const Variable& akNewValue,
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback);
            __declspec(noalias) bool GetProperty(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& type,
                const char* name, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& owner,
                PropertyTypeInfo& info) const throw();

        private:
            bool DispatchPropCallImpl(bool get,
                const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& self, const BSFixedString& name,
                const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arguments,
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& callback) throw();

            char pad08[0x78];
            ErrorLogger& errorLogger;
        };
    }
}

// src: PC_PDB_2019 0x142734970
bool BSScript::Internal::VirtualMachine::SetPropertyValue(
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apSelf, const char* asPropName,
    const Variable& akNewValue,
    const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback)
{
    AutoMemoryContext memoryContext(0x12);
    AutoDispatch autoDispatch(aspCallback);
    bool result = false;
    struct Z0 { ~Z0() {} };
    if (apSelf.pPtr)
    {
        (void)(apSelf.pPtr ? Z0() : Z0());
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
        pobjType.Attach(apSelf.pPtr->type);
        PropertyTypeInfo kpropInfo;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> kactualObjType;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>* apObj[1] = { &kactualObjType };
        if (!GetProperty(pobjType, asPropName, *apObj[0], kpropInfo))
        {
            char serrorText[1024];
            FormatTextBuffer(serrorText, sizeof(serrorText), str_s_does_not_have_a_property_named_s,
                pobjType.pPtr->name.QString(), asPropName);
            errorLogger.PostError(serrorText, ErrorLogger::kError);
        }
        else if (kpropInfo.mode == 1)
        {
            char serrorText[1024];
            FormatTextBuffer(serrorText, sizeof(serrorText), str_Property_s_on_object_s_is_read_only_cann, asPropName,
                pobjType.pPtr->name.QString());
            errorLogger.PostError(serrorText, ErrorLogger::kError);
        }
        else if (kpropInfo.autoVarIndex != 0xFFFFFFFFu && kactualObjType.pPtr->GetVariableIsConst(kpropInfo.autoVarIndex, true))
        {
            ConstPropLambda kLambda = { asPropName, &pobjType };
            errorLogger.PostConstError(kLambda, ErrorLogger::kError);
        }
        else
        {
            TypeInfo kpropType(kpropInfo.type);
            bool bOK = akNewValue.varType.data.complexType == kpropInfo.type.data.complexType;
            Variable ksetVar(akNewValue);
            if (!bOK)
            {
                if (kpropType.GetRawType() == TypeInfo::kObject && akNewValue.varType.GetRawType() == TypeInfo::kObject)
                {
                    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& kobj = akNewValue.AsObjectReference();
                    BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> kdestObj;
                    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spdestTypeInfo(kpropType.GetObjectTypeInfo(), 0);
                    bOK = CastObject(kobj, spdestTypeInfo, kdestObj);
                    if (bOK)
                        ksetVar.FromObject(kdestObj, spdestTypeInfo);
                }
            }
            if (bOK)
            {
                result = DispatchPropCallImpl(false, apSelf, BSFixedString(asPropName), SetVarFunction(ksetVar), aspCallback);
            }
            else
            {
                char serrorText[1024];
                FormatTextBuffer(serrorText, sizeof(serrorText), str_The_type_of_property_s_on_object_s_does_2, asPropName,
                    pobjType.pPtr->name.QString());
                errorLogger.PostError(serrorText, ErrorLogger::kError);
            }
        }
    }
    else
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), str_Cannot_set_property_s_on_a_None_object,
            asPropName);
        errorLogger.PostError(serrorText, ErrorLogger::kError);
    }
    return result;
}
