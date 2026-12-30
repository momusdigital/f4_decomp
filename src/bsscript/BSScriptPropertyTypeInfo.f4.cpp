// Functions of bsscript/BSScriptPropertyTypeInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x14276d3d0  bsscript/BSScriptPropertyTypeInfo.cpp:415
namespace ns_BSScript_PropertyTypeInfo_GetGetFunction {
typedef uint64_t vfunc_t(...);

class MemoryManager;
void BSScript_PropertyTypeInfo_GetGetFunction(uint8_t *self, uint8_t *a1);
class MemoryManager {
    friend void BSScript_PropertyTypeInfo_GetGetFunction(uint8_t *self, uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t BSScript_Internal_AutoPropGetFunction_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t BSFixedString_ctor_2(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSScript_PropertyTypeInfo_GetGetFunction(uint8_t *self, uint8_t *arkFunction)
{
    int *v1;
    uint32_t v3;
    uint64_t *v4;
    struct { uint64_t v; } w_v5;
    uint64_t *v6;
    bool v8;

    v6 = *(uint64_t **)(self + 0x20);
    if (v6 != (uint64_t *)0x0) {
        v4 = *(uint64_t **)arkFunction;
        if (v6 != v4) {
            _InterlockedIncrement((long *)&*(int *)(v6 + 1));
            *(uint64_t **)arkFunction = v6;
            if (v4 != (uint64_t *)0x0) {
                v1 = (int *)(v4 + 1);
                if (_InterlockedDecrement((long *)&*v1) == 0) {

                    (*(vfunc_t *)(*(vfunc_t **)*v4))(v4,1);
                    return;
                }
            }
        }
    }
    else {
        if (*(int *)(self + 0x30) != -1) {
            v8 = MemoryManager_Instance_uiinitFence != 2;
            MemoryContextScope ctx0(0x12);
            if (v8) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v6 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x30, 0, false))));
            if (v6 != (uint64_t *)0x0) {
                w_v5.v = *(uint64_t *)(self + 0x10);
                v3 = *(uint32_t *)(self + 0x30);
                *(uint32_t *)(v6 + 1) = 0;
                *v6 = (uint64_t)(&BSScript_Internal_AutoPropGetFunction_vftable);
                BSFixedString_ctor_2((uint8_t *)(v6 + 2),self);
                BSFixedString_ctor_2((uint8_t *)(v6 + 3),(uint8_t *)(self + 8));
                v6[4] = w_v5.v;
                *(uint32_t *)(v6 + 5) = v3;
            }
            else {
                v6 = (uint64_t *)0x0;
            }
            v4 = *(uint64_t **)arkFunction;
            if (v6 != v4) {
                if (v6 != (uint64_t *)0x0) {
                    _InterlockedIncrement((long *)&*(int *)(v6 + 1));
                }
                *(uint64_t **)arkFunction = v6;
                if (v4 != (uint64_t *)0x0) {
                    v1 = (int *)(v4 + 1);
                    if (_InterlockedDecrement((long *)&*v1) == 0) {
                        (*(void (**)(uint64_t *, uint64_t))*v4)(v4,1);
                    }
                }
            }
        }
    }
    return;
}
}   // namespace ns_BSScript_PropertyTypeInfo_GetGetFunction

// @f4 0x14276d540  bsscript/BSScriptPropertyTypeInfo.cpp:428
namespace ns_BSScript_PropertyTypeInfo_GetSetFunction {
typedef uint64_t vfunc_t(...);

class MemoryManager;
void BSScript_PropertyTypeInfo_GetSetFunction(uint8_t *self, uint8_t *a1);
class MemoryManager {
    friend void BSScript_PropertyTypeInfo_GetSetFunction(uint8_t *self, uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t BSScript_Internal_AutoPropSetFunction_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t BSFixedString_ctor_2(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSScript_PropertyTypeInfo_GetSetFunction(uint8_t *self, uint8_t *arkFunction)
{
    int *v1;
    uint32_t v3;
    uint64_t *v4;
    struct { uint64_t v; } w_v5;
    uint64_t *v6;
    bool v8;

    v6 = *(uint64_t **)(self + 0x28);
    if (v6 != (uint64_t *)0x0) {
        v4 = *(uint64_t **)arkFunction;
        if (v6 != v4) {
            _InterlockedIncrement((long *)&*(int *)(v6 + 1));
            *(uint64_t **)arkFunction = v6;
            if (v4 != (uint64_t *)0x0) {
                v1 = (int *)(v4 + 1);
                if (_InterlockedDecrement((long *)&*v1) == 0) {

                    (*(vfunc_t *)(*(vfunc_t **)*v4))(v4,1);
                    return;
                }
            }
        }
    }
    else {
        if (*(int *)(self + 0x30) != -1) {
            v8 = MemoryManager_Instance_uiinitFence != 2;
            MemoryContextScope ctx0(0x12);
            if (v8) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            v6 = (uint64_t *)(((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x30, 0, false))));
            if (v6 != (uint64_t *)0x0) {
                w_v5.v = *(uint64_t *)(self + 0x10);
                v3 = *(uint32_t *)(self + 0x30);
                *(uint32_t *)(v6 + 1) = 0;
                *v6 = (uint64_t)(&BSScript_Internal_AutoPropSetFunction_vftable);
                BSFixedString_ctor_2((uint8_t *)(v6 + 2),self);
                BSFixedString_ctor_2((uint8_t *)(v6 + 3),(uint8_t *)(self + 8));
                v6[4] = w_v5.v;
                *(uint32_t *)(v6 + 5) = v3;
            }
            else {
                v6 = (uint64_t *)0x0;
            }
            v4 = *(uint64_t **)arkFunction;
            if (v6 != v4) {
                if (v6 != (uint64_t *)0x0) {
                    _InterlockedIncrement((long *)&*(int *)(v6 + 1));
                }
                *(uint64_t **)arkFunction = v6;
                if (v4 != (uint64_t *)0x0) {
                    v1 = (int *)(v4 + 1);
                    if (_InterlockedDecrement((long *)&*v1) == 0) {
                        (*(void (**)(uint64_t *, uint64_t))*v4)(v4,1);
                    }
                }
            }
        }
    }
    return;
}
}   // namespace ns_BSScript_PropertyTypeInfo_GetSetFunction

// @f4 0x14276d860  bsscript/BSScriptPropertyTypeInfo.cpp:140
namespace ns_BSScript_Internal_AutoPropGetFunction_Call {
// AutoPropGetFunction::Call: ported from the AutoPropSetFunction::Call source (0x14276dcb0) with the hand-written
// noneVar static (BSScript_Variable_QNoneValue_noneVar / guard BSScript_Variable_QNoneValue_local_static_guard / atexit stub atexit_BSScript_Variable_QNoneValue_noneVar).

extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
    };

    class Stack;
    class StackFrame;
    class Object;

    namespace Internal
    {
        class VirtualMachine;
    }

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };

        void PostError(char* apError, Severity aeSeverity);

    private:
        void PostCachedError(const class ICachedErrorMessage& arError, Severity aeSeverity);
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    inline void ErrorLogger::PostError(char* apError, Severity aeSeverity)
    {
        PostCachedError(Internal::CachedErrorMessageImpl<char*>(apError), aeSeverity);
    }

    void FormatError(Stack* apStack, const char* apError, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject,
            kString,
            kInt,
            kFloat,
            kBool,
            kVar,
            kStruct
        };

        TypeInfo() : uiData(0) { eType = 0; }

        RawType GetRawType() const;
        bool IsArray() const { return (eType >= 11 && eType <= 17) || (eType >= 18 && (eType & 1)); }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable();

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }

        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;

        TypeInfo::RawType GetRawType() const { return kType.GetRawType(); }
        bool IsNoneObject() const
        {
            TypeInfo::RawType eRawType = kType.GetRawType();
            return eRawType == TypeInfo::kNone || ((kType.IsArray() || eRawType == TypeInfo::kObject || eRawType == TypeInfo::kVar || eRawType == TypeInfo::kStruct) && !kValue.p);
        }

    private:
        void Assign(const Variable& arOther);

    public:
        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    template <class T>
    struct TypeTraits
    {
        static bool TypeMatches(const Variable& arVar, IVirtualMachine& arVM);
    };

    class Object
    {
    public:
        Variable& GetVariable(unsigned int auiIndex) { return reinterpret_cast<Variable*>(this + 1)[auiIndex]; }

        uint8_t pad00[0x30];
    };

    class StackFrame
    {
    public:
        Stack* pParent;      // 00
        uint8_t pad08[0x28 - 0x08];
        Variable kSelf;      // 28
    };

    class Stack
    {
    public:
        Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);

        uint8_t pad00[0x60];
        StackFrame* pTop;          // 60
        uint8_t pad68[0x70 - 0x68];
        Variable kReturnValue;     // 70
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    class IFunction
    {
    public:
        enum CallResult
        {
            kCompleted = 0,
            kSetupForVM,
            kInProgress,
            kFailedRetry,
            kFailedAbort
        };

        virtual ~IFunction();
    };

    namespace Internal
    {
        class AutoPropGetFunction : public IFunction
        {
        public:
            virtual CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger, VirtualMachine& arkVM, bool abInScriptTasklet) const;

            uint32_t uiRefCount;     // 08
            BSFixedString sObjName;  // 10
            BSFixedString sPropName; // 18
            TypeInfo kRetType;       // 20
            unsigned int uiVarIndex; // 28
        };

        class VirtualMachine : public IVirtualMachine
        {
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

// src: PC_PDB_2019 0x14276d860
BSScript::IFunction::CallResult BSScript::Internal::AutoPropGetFunction::Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger, VirtualMachine& arkVM, bool abInScriptTasklet) const
{
    StackFrame* pframe = apStack->pTop;
    bool bsuccess = false;
    if (TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> >::TypeMatches(pframe->kSelf, arkVM) && !pframe->kSelf.IsNoneObject())
    {
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& spobject = pframe->kSelf.AsObjectReference();
        apStack->kReturnValue = spobject->GetVariable(uiVarIndex);
        bsuccess = true;
    }

    AutoMemContext kContext(0x12);
    if (!bsuccess)
    {
        if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
        {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        apStack->kReturnValue = BSScript_Variable_QNoneValue_noneVar;

        char serrorText[0x400];
        FormatTextBuffer(serrorText, 0x400, "Missing object for getting property");
        char stemp[0x400];
        FormatError(apStack.get(), serrorText, ErrorLogger::kError, stemp, 0x400);
        arkErrorLogger.PostError(stemp, ErrorLogger::kError);
    }
    return kCompleted;
}
}   // namespace ns_BSScript_Internal_AutoPropGetFunction_Call

// @f4 0x14276dcb0  bsscript/BSScriptPropertyTypeInfo.cpp:332
namespace ns_BSScript_Internal_AutoPropSetFunction_Call {
extern __declspec(thread) int etMemContextS;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
    };

    class Stack;
    class StackFrame;
    class Object;

    namespace Internal
    {
        class VirtualMachine;
    }

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo = 0,
            kWarning,
            kError,
            kFatal
        };

        void PostError(char* apError, Severity aeSeverity);

    private:
        void PostCachedError(const class ICachedErrorMessage& arError, Severity aeSeverity);
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
            virtual void GetErrorMessage(BSFixedString& arMessage) const;

            T kMessage;                            // 08
            mutable BSFixedString sCachedMessage;  // 10
        };
    }

    inline void ErrorLogger::PostError(char* apError, Severity aeSeverity)
    {
        PostCachedError(Internal::CachedErrorMessageImpl<char*>(apError), aeSeverity);
    }

    void FormatError(Stack* apStack, const char* apError, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject,
            kString,
            kInt,
            kFloat,
            kBool,
            kVar,
            kStruct
        };

        TypeInfo() : uiData(0) { eType = 0; }

        RawType GetRawType() const;
        bool IsArray() const { return (eType >= 11 && eType <= 17) || (eType >= 18 && (eType & 1)); }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable();

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }

        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;

        TypeInfo::RawType GetRawType() const { return kType.GetRawType(); }
        bool IsNoneObject() const
        {
            TypeInfo::RawType eRawType = kType.GetRawType();
            return eRawType == TypeInfo::kNone || ((kType.IsArray() || eRawType == TypeInfo::kObject || eRawType == TypeInfo::kVar || eRawType == TypeInfo::kStruct) && !kValue.p);
        }

    private:
        void Assign(const Variable& arOther);

    public:
        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };

    template <class T>
    struct TypeTraits
    {
        static bool TypeMatches(const Variable& arVar, IVirtualMachine& arVM);
    };

    class Object
    {
    public:
        Variable& GetVariable(unsigned int auiIndex) { return reinterpret_cast<Variable*>(this + 1)[auiIndex]; }

        uint8_t pad00[0x30];
    };

    class StackFrame
    {
    public:
        Stack* pParent;      // 00
        uint8_t pad08[0x28 - 0x08];
        Variable kSelf;      // 28
    };

    class Stack
    {
    public:
        Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);

        uint8_t pad00[0x60];
        StackFrame* pTop;          // 60
        uint8_t pad68[0x70 - 0x68];
        Variable kReturnValue;     // 70
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    class IFunction
    {
    public:
        enum CallResult
        {
            kCompleted = 0,
            kSetupForVM,
            kInProgress,
            kFailedRetry,
            kFailedAbort
        };

        virtual ~IFunction();
    };

    namespace Internal
    {
        class AutoPropSetFunction : public IFunction
        {
        public:
            virtual CallResult Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger, VirtualMachine& arkVM, bool abInScriptTasklet) const;

            uint32_t uiRefCount;     // 08
            BSFixedString sObjName;  // 10
            BSFixedString sPropName; // 18
            TypeInfo kParamType;     // 20
            unsigned int uiVarIndex; // 28
        };

        class VirtualMachine : public IVirtualMachine
        {
        };
    }
}

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

// src: PC_PDB_2019 0x14276dcb0
BSScript::IFunction::CallResult BSScript::Internal::AutoPropSetFunction::Call(const BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& apStack, ErrorLogger& arkErrorLogger, VirtualMachine& arkVM, bool abInScriptTasklet) const
{
    StackFrame* pframe = apStack->pTop;
    bool bsuccess = false;
    if (TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> >::TypeMatches(pframe->kSelf, arkVM) && !pframe->kSelf.IsNoneObject())
    {
        const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& spobject = pframe->kSelf.AsObjectReference();
        const Variable& rvalue = pframe->pParent->GetStackFrameVariable(pframe, 0, 0);
        spobject->GetVariable(uiVarIndex) = rvalue;
        bsuccess = true;
    }

    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        ::new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable;
        atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    apStack->kReturnValue = BSScript_Variable_QNoneValue_noneVar;

    AutoMemContext kContext(0x12);
    if (!bsuccess)
    {
        char serrorText[0x400];
        FormatTextBuffer(serrorText, 0x400, "Missing object for setting property");
        char stemp[0x400];
        FormatError(apStack.get(), serrorText, ErrorLogger::kError, stemp, 0x400);
        arkErrorLogger.PostError(stemp, ErrorLogger::kError);
    }
    return kCompleted;
}
}   // namespace ns_BSScript_Internal_AutoPropSetFunction_Call

// @f4 0x14276e160  bsscript/bsscripttypetraitsobject.inl:192
namespace ns_BSScript_TypeTraits_TypeMatches_BSTSmartPointer {
extern BSFixedString sBaseObjectNameC_BSScriptPropertyTypeInfo;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        if (apObj)
            apObj->IncRef();
    }
    static void Release(T* apObj)
    {
        if (apObj && apObj->DecRef() == 0)
            delete apObj;
    }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        RefCountPolicy<T>::Release(pObject);
    }

    T* pObject;
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;

    class IComplexType
    {
    public:
        virtual ~IComplexType() {}
        virtual unsigned int GetRawType() const = 0;

        void IncRef() { _InterlockedIncrement(&uiRefCount); }
        long DecRef() { return _InterlockedDecrement(&uiRefCount); }

        volatile long uiRefCount;
    };

    class ObjectTypeInfo : public IComplexType
    {
    };

    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0,
            kObject = 1,
            kArrayStart = 11,
            kArrayEnd = 17,
            kComplexStart = 18
        };

        union Data
        {
            RawType eRawType;
            IComplexType* pComplexType;
            uintptr_t uiRaw;
        };

        TypeInfo() {}
        TypeInfo(RawType aeType) { kData.uiRaw = 0; kData.eRawType = aeType; }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspType, bool abIsArray);

        RawType GetRawType() const;

        bool IsArray() const
        {
            return (static_cast<unsigned int>(kData.eRawType - 11) <= 6) || ((kData.eRawType & 1) != 0);
        }

        IComplexType* GetComplexType() const
        {
            return reinterpret_cast<IComplexType*>(IsArray() ? (kData.uiRaw & ~uintptr_t(1)) : kData.uiRaw);
        }

        RawType GetRawTypeInline() const
        {
            if (kData.eRawType < kComplexStart)
                return kData.eRawType;
            return static_cast<RawType>(GetComplexType()->GetRawType() + (IsArray() ? 10 : 0));
        }

        Data kData;
    };

    class Variable
    {
    public:
        TypeInfo VarType;
        uint64_t uiValue;
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual bool GetScriptObjectType(const BSFixedString& arName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspType);

        volatile long uiRefCount;
    };

    template <class T>
    struct TypeTraits
    {
        static TypeInfo GetTypeInfo(IVirtualMachine& arVM);
        static bool TypeMatches(const Variable& akVar, IVirtualMachine& arVM);
    };

    template <>
    inline TypeInfo TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> >::GetTypeInfo(IVirtualMachine& arVM)
    {
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spObjType;
        return arVM.GetScriptObjectType(sBaseObjectNameC_BSScriptPropertyTypeInfo, spObjType)
            ? TypeInfo(spObjType, false)
            : TypeInfo(TypeInfo::kObject);
    }

    // src: PC_PDB_2019 0x14276e160
    template <>
    bool TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> >::TypeMatches(const Variable& akVar, IVirtualMachine& arVM)
    {
        TypeInfo kExpected = GetTypeInfo(arVM);
        TypeInfo::RawType eExpected = kExpected.GetRawTypeInline();
        return akVar.VarType.GetRawType() == eExpected;
    }
}
}   // namespace ns_BSScript_TypeTraits_TypeMatches_BSTSmartPointer
