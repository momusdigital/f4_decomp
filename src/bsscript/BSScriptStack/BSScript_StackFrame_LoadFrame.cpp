#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include <intrin.h>
#include <functional>

enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12
};

struct AutoMemContext
{
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = (MEM_CONTEXT)etMemContextS;
        etMemContextS = (uint32_t)memContext;
    }
    void Leave() { etMemContextS = (uint32_t)iOldMemContext; }
    ~AutoMemContext() { Leave(); }
    MEM_CONTEXT iOldMemContext;
};

extern const char str_Function_type_is_out_of_range_Stack_fram[];
extern const char str_Object_s_is_flagged_as_invalid_Stack_fra[];
extern const char str_Function_s_s_s_in_stack_frame_u_in_stack_2[];
extern const char str_Function_s_s_s_in_stack_frame_u_in_stack_3[];
extern const char str_Function_s_s_s_in_stack_frame_u_in_stack[];
extern const char str_Variable_u_in_stack_frame_u_in_stack_u_l[];
extern const char str_Failed_to_read_stack_frame_u_in_stack_u[];
extern const char str_Function_s_s_in_s_differs_since_this_sav[];
extern const char str_the_empty_state[];
extern const char str_the_s_state[];
extern const void* const BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator[];
extern const void* const std_Func_impl_vftable_lambda_07eb95b2[];
void BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(void* table);

int BSsprintf(char* buffer, unsigned __int64 bufferSize, const char* format, ...);

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;
    operator const char*() const { return QString(); }
    bool QEmpty() const;
    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;   // 0x0
};

extern BSFixedString sEmptyStateNameC_BSScriptStack;
extern BSFixedString sSaveFilenameC;

inline const BSFixedString& BSFixedString::QEmptyString()
{
    return sEmptyStateNameC_BSScriptStack;
}

inline bool BSFixedString::QEmpty() const
{
    return pData == QEmptyString().pData;
}

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;   // 00
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class TPointerTarget>
    static TPointerTarget* Acquire(TPointerTarget* apObject) { if (apObject) apObject->IncRef(); return apObject; }
    template <class TPointerTarget>
    static void Release(TPointerTarget* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
        {
            delete apObject;
        }
    }
};

template <class TPointerTarget, class TRefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    typedef void (*SafeBoolType)();
    static void SafeBoolTrue() {}

    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(TPointerTarget* apObject) : pPtr(apObject)
    {
        TRefManager::Acquire(apObject);
    }
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        TRefManager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            TRefManager::Release(pPtr);
    }

    const BSTSmartPointer& operator=(TPointerTarget* apObject)
    {
        if (apObject != pPtr)
        {
            TPointerTarget* pOldObject = pPtr;
            if (apObject)
                TRefManager::Acquire(apObject);
            pPtr = apObject;
            if (pOldObject)
                TRefManager::Release(pOldObject);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (other.pPtr != pPtr)
        {
            TPointerTarget* pOldObject = pPtr;
            TPointerTarget* pNewObject = other.pPtr;
            if (pNewObject)
                TRefManager::Acquire(pNewObject);
            pPtr = pNewObject;
            if (pOldObject)
                TRefManager::Release(pOldObject);
        }
        return *this;
    }

    TPointerTarget* operator->() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }
    operator SafeBoolType() const { return (!*this) ? 0 : &SafeBoolTrue; }
    bool operator==(const TPointerTarget* apObject) const { return pPtr == apObject; }
    bool operator!=(const TPointerTarget* apObject) const { return !(*this == apObject); }

    TPointerTarget* pPtr;
};

template <class TStoredElement>
class BSScrapArray
{
public:
    uint8_t unknown000[0x18];
    unsigned int uiSize;
    uint8_t unknown01C[4];
};

template <class TElement, unsigned int ElementCapacity>
class BSTSmallArray
{
public:
    TElement* GetData() { return bLocal ? reinterpret_cast<TElement*>(kLocal) : pHeap; }
    const TElement* GetData() const { return bLocal ? reinterpret_cast<const TElement*>(kLocal) : pHeap; }
    const TElement& operator[](unsigned int auiIndex) const { return GetData()[auiIndex]; }
    unsigned int size() const { return uiSize; }

    unsigned int uiCapacity : 31;   // 00
    unsigned int bLocal : 1;
    union
    {
        TElement* pHeap;
        char kLocal[ElementCapacity * sizeof(TElement)];
    };                              // 08
    unsigned int uiSize;            // 08 + N * sizeof(T)
};

class ScrapHeap;

template <class TAllocatedObject>
class BSTThreadScrapSTLAllocator
{
public:
    typedef TAllocatedObject value_type;
    template <class UReboundType>
    struct rebind { typedef BSTThreadScrapSTLAllocator<UReboundType> other; };

    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class UReboundType>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<UReboundType>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    TAllocatedObject* allocate(unsigned __int64 count) { return static_cast<TAllocatedObject*>(::operator new(count * sizeof(TAllocatedObject))); }
    void deallocate(TAllocatedObject* ptr, unsigned __int64) { ::operator delete(ptr); }
    void destroy(TAllocatedObject* ptr) { ptr->~TAllocatedObject(); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    template <class UReboundType>
    struct rebind { typedef BSTThreadScrapSTLAllocator<UReboundType> other; };

    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<void>&) {}
    template <class UReboundType>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<UReboundType>&) {}
};

template <class Signature>
class BSTThreadScrapFunction;

template <class Ret, class Arg1, class Arg2>
class BSTThreadScrapFunction<Ret(Arg1, Arg2)>
{
public:
    template <class TStoredCallable>
    BSTThreadScrapFunction(TStoredCallable functor)
    {
        _Reset_alloc(functor, BSTThreadScrapSTLAllocator<void>());
    }

    ~BSTThreadScrapFunction()
    {
        if (_Ptr)
            _Ptr->_Delete_this(_Ptr != reinterpret_cast<std::_Func_base<Ret, Arg1, Arg2>*>(storage));
    }

    Ret operator()(Arg1 arg1, Arg2 arg2) const { return _Ptr->_Do_call(arg1, arg2); }

private:
    template <class TStoredCallable, class TAlloc>
    struct Impl
    {
        typedef typename TAlloc::template rebind<Impl>::other MyAlty;
        Impl(const TStoredCallable& f, const MyAlty& a = MyAlty())
            : vtable(reinterpret_cast<const void*>(std_Func_impl_vftable_lambda_07eb95b2)), _Callee(f), _Myal(a) {}
        const void* vtable;
        TStoredCallable _Callee;
        MyAlty _Myal;
    };

    template <class TStoredCallable, class TAlloc>
    void _Reset_alloc(TStoredCallable& functor, TAlloc ax)
    {
        typedef Impl<TStoredCallable, TAlloc> MyImpl;
        void* pMem = 0;
        MyImpl* pImpl = 0;
        if (sizeof(MyImpl) <= sizeof(storage))
        {
            pMem = storage;
            pImpl = ::new (pMem) MyImpl(functor);
        }
        else
        {
            typename TAlloc::template rebind<MyImpl>::other al = ax;
            pMem = al.allocate(1);
            pImpl = ::new (pMem) MyImpl(functor, al);
        }
        _Ptr = reinterpret_cast<std::_Func_base<Ret, Arg1, Arg2>*>(pImpl);
    }

    char storage[0x18];
    std::_Func_base<Ret, Arg1, Arg2>* _Ptr;
};

template <class TMapKey, class TMapValue>
class BSTScrapHashMap
{
public:
    BSTScrapHashMap()
        : unknown00C(0), unknown010(0), unknown014(0), pVtable018(reinterpret_cast<const void*>(BSTScatterTableKernel_deadbeef_BSFixedString_uint_BSTScatterTableScrapAllocator)), pScrapHeap020(MemoryManager::Instance().GetThreadScrapHeap()), unknown028(0)
    {
    }
    ~BSTScrapHashMap() { BSTScatterTableBase_dtor_BSFixedString_uint_BSTScatterTableScrapAllocator(&PatchStackFrame); }

    uint8_t unknown000[8];
    uint8_t PatchStackFrame[4];
    unsigned int unknown00C;
    unsigned int unknown010;
    unsigned int unknown014;
    const void* pVtable018;
    ScrapHeap* pScrapHeap020;
    void* unknown028;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        NONE = 0,
        FAILED = 1,
        NOTSUPPORTED = 2
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(__int64 offset, unsigned int mode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 size, unsigned char* data) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 size, const unsigned char* data);

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arkValue) const
    {
        __declspec(align(8)) unsigned char ucbytes[sizeof(T)];
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), ucbytes);
        if (eError == BSStorageDefs::NONE)
            arkValue = *reinterpret_cast<T*>(ucbytes);
        return eError;
    }
};

namespace BSScript
{
    class IComplexType;

    class TypeInfo
    {
    public:
        enum RawType
        {
            kRawTypeNone = 0
        };

        TypeInfo() { MakeNone(); }
        void MakeNone() { uData.pComplexTypeInfo = 0; uData.eRawType = kRawTypeNone; }

        bool operator==(const TypeInfo& other) const { return uData.pComplexTypeInfo == other.uData.pComplexTypeInfo; }
        bool operator!=(const TypeInfo& other) const { return uData.pComplexTypeInfo != other.uData.pComplexTypeInfo; }

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;   // 00
    };

    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };
    };

    class IVirtualMachine;
    class Stack;
    class StackFrame;
    class Variable;

    namespace Internal
    {
        class ReadableStringTable
        {
        public:
            bool ReadString(const BSStorage& storage, BSFixedString& string) const;

            uint8_t unknown000[0x18];
        };
    }

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
        virtual void PatchStackFrame();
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
        virtual const Internal::ReadableStringTable& GetReadableStringTable() const;
    };

    class ISavePatcherInterface
    {
    public:
        virtual ~ISavePatcherInterface();
        virtual void PatchStackFrame(StackFrame& frame, IVirtualMachine& vm);
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
    };

    namespace Internal
    {
        template <class TMessageValue>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(TMessageValue value) : Message(value) {}

            TMessageValue Message;     // 08
            BSFixedString sCachedValue;   // 10
        };
    }

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void PatchStackFrame();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual bool GetScriptObjectType(const BSFixedString& name, BSTSmartPointer<class ObjectTypeInfo>& type);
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
        virtual void unknown188();
        virtual ErrorLogger& GetErrorLogger() const;
        virtual void unknown198();
        virtual void unknown1a0();
        virtual void unknown1a8();
        virtual void unknown1b0();
        virtual ISavePatcherInterface& GetSavePatcherInterface();
        virtual void unknown1c0();
        virtual void unknown1c8();
        virtual void unknown1d0();
        virtual void unknown1d8();
        virtual void unknown1e0();
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message, ErrorLogger::Severity severity) const;

        template <class T>
        void PostErrorToLogger(T aMessage, ErrorLogger::Severity aSeverity) const
        {
            Internal::CachedErrorMessageImpl<T> kMessage(aMessage);
            PostCachedErrorToLogger(kMessage, aSeverity);
        }
    };

    bool StringAsType(const BSFixedString& name, IVirtualMachine& vm, TypeInfo& type);

    struct lambda_07eb95b259b64dbe637196df0095a500
    {
        lambda_07eb95b259b64dbe637196df0095a500(IVirtualMachine& arkVMInstance) : arkVM(arkVMInstance) {}
        IVirtualMachine& arkVM;
        bool operator()(const BSFixedString& name, TypeInfo& type) const;
    };

    namespace Internal
    {
        class MemoryPage
        {
        public:
            unsigned int uiPageSize;   // 00
            char cMemory[4];           // 04
        };
    }

    class Variable
    {
    public:
        Variable() : uiValue(0) {}
        Variable(const TypeInfo& type) : VarType(type), uiValue(0) {}
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& other)
        {
            Assign(other);
            return *this;
        }

        void Swap(Variable& other)
        {
            TypeInfo type = other.VarType;
            other.VarType = VarType;
            VarType = type;
            unsigned __int64 value = other.uiValue;
            other.uiValue = uiValue;
            uiValue = value;
        }

        const TypeInfo& QType() const { return VarType; }
        bool ReadVariable(const BSStorage& storage, const IVMSaveLoadInterface& saveLoad, IVirtualMachine& vm, bool& valid);

    private:
        void Assign(const Variable& other);
        void Cleanup();

        TypeInfo VarType;          // 00
        unsigned __int64 uiValue;   // 08
    };

    namespace ByteCode
    {
        class PackedInstructionStream
        {
        public:
            unsigned int GetOffsetForInstructionNumber(unsigned int index) const;

            unsigned int uiNumInstructionBits;      // 00
            unsigned short usJumpTargetBitCount;    // 04
            unsigned char ubLocalVariableBitCount;  // 06
            unsigned char ubMemberVariableBitCount; // 07
            void* pkInstructions;                   // 08
        };
    }

    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        enum FunctionType
        {
            FT_NORMAL = 0,
            FT_PROPERTY_GETTER = 1,
            FT_PROPERTY_SETTER = 2,
            FT_COUNT = 3
        };

        virtual ~IFunction();
        virtual const BSFixedString& GetName() const;
        virtual const BSFixedString& GetObjectTypeName() const;
        virtual const BSFixedString& GetStateName() const;
        virtual TypeInfo GetReturnType() const;
        virtual unsigned int GetParamCount() const;
        virtual void GetParam(unsigned int index, BSFixedString& name, TypeInfo& type) const;
        virtual unsigned int GetStackFrameSize() const;
        virtual bool GetIsNative() const;
        virtual bool GetIsStatic() const;
        virtual bool GetIsEmpty() const;
        virtual FunctionType GetFunctionType() const;
        virtual unsigned int GetUserFlags() const;
        virtual const BSFixedString& GetDocString() const;
        virtual void InsertLocals(StackFrame& frame) const;

        uint8_t unknown010[0x38];
        ByteCode::PackedInstructionStream unknown048;   // 48
    };

    class PropertyTypeInfo
    {
    public:
        enum Permissions
        {
            NONE = 0,
            READ_ONLY = 1,
            WRITE_ONLY = 2,
            READ_WRITE = 3
        };

        ~PropertyTypeInfo() {}

        void GetGetFunction(BSTSmartPointer<IFunction>& function) const;
        void GetSetFunction(BSTSmartPointer<IFunction>& function) const;

        BSFixedString sParentObjName;                          // 00
        BSFixedString sPropertyName;                           // 08
        TypeInfo kType;                                        // 10
        Permissions ePermissions;                              // 18
        BSTSmartPointer<IFunction> kGetFunction;               // 20
        BSTSmartPointer<IFunction> kSetFunction;               // 28
        unsigned int uiAutoVarIndex;                           // 30
        unsigned int uiUserFlags;                              // 34
        BSFixedString sDocString;                              // 38
    };

    class ObjectTypeInfo : public BSIntrusiveRefCounted
    {
    public:
        enum LinkValidState
        {
            NOT_LINKED = 0,
            CURRENTLY_LINKING = 1,
            LINKED_INVALID = 2,
            LINKED_VALID = 3
        };

        virtual ~ObjectTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        bool GetStateFunction(const BSFixedString& stateName, const BSFixedString& funcName, BSTSmartPointer<IFunction>& function, bool load) const;
        bool GetStaticFunction(const BSFixedString& funcName, BSTSmartPointer<IFunction>& function, bool load) const;
        bool HasProperty(const BSFixedString& propName, bool load) const;
        PropertyTypeInfo GetProperty(const BSFixedString& propName, bool load) const;
        void GetVariableHash(BSTScrapHashMap<BSFixedString, unsigned int>& hash, bool load) const;
        bool QValid() const { return eLinkedValid == LINKED_VALID; }

        uint8_t unknown00C[0x34];
        unsigned int eLinkedValid : 2;              // 40 bit 0
        unsigned int bConst : 1;                    // 40 bit 2
        unsigned int uiUserFlagCount : 5;           // 40 bit 3
        unsigned int uiVariableCount : 10;          // 40 bit 8
        unsigned int uiVariableUserFlagCount : 6;   // 40 bit 18
    };

    class Stack : public BSIntrusiveRefCounted
    {
    public:
        struct MemoryPageData
        {
            Internal::MemoryPage* pPage;              // 00
            unsigned int uiAvailableMemoryInBytes;    // 08
        };

        unsigned int QStackID() const { return uiStackID; }

        unsigned int GetPageForFrame(const StackFrame* apFrame) const
        {
            unsigned int uiPage = 0;
            bool bFound = false;
            while (uiPage < kPages.size() && !bFound)
            {
                const Internal::MemoryPage* ppage = kPages[uiPage].pPage;
                if (reinterpret_cast<const char*>(apFrame) >= ppage->cMemory && reinterpret_cast<const char*>(apFrame) < ppage->cMemory + ppage->uiPageSize)
                    bFound = true;
                else
                {
                    bFound = false;
                    ++uiPage;
                }
            }
            return uiPage;
        }

        Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint)
        {
            unsigned int uiPage = auiPageHint;
            unsigned int uiOffset = 0;
            CalculateVariablePosition(apFrame, auiIndex, uiPage, uiOffset);
            return *reinterpret_cast<Variable*>(kPages[uiPage].pPage->cMemory + uiOffset);
        }

    private:
        void CalculateVariablePosition(const StackFrame* frame, unsigned int index, unsigned int& page, unsigned int& offset) const;

    public:
        uint8_t unknown004[0x14];
        BSTSmallArray<MemoryPageData, 3> kPages;   // 18
        uint8_t unknown058[0x28];
        unsigned int uiStackID;                    // 80
    };

    class StackFrame
    {
    private:
        bool LoadFrame(const BSStorage& akStorage, IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, const BSTSmartPointer<Stack>& akParentStack, unsigned int auiFrameIndex, bool& arbDataValid);

    public:
        Stack& rkParent;                                   // 00
        StackFrame* pPreviousFrame;                        // 08
        BSTSmartPointer<IFunction> pOwningFunction;        // 10
        BSTSmartPointer<ObjectTypeInfo> pOwningObjectType; // 18
        unsigned int uiIP;                                 // 20
        Variable kSelf;                                    // 28
        unsigned int uiSize;                               // 38
        bool bInstructionsValid;                           // 3C
    };

    namespace
    {
        bool AreFunctionsIdenticalForStack(const BSTSmartPointer<IFunction>& function1, const BSTSmartPointer<IFunction>& function2);
    }

    namespace UnlinkedTypes
    {
        class Function
        {
        public:
            Function();
            ~Function();
            bool ReadFromStorage(const Internal::ReadableStringTable& table, const BSStorage& storage, unsigned char majorVersion, unsigned char minorVersion, bool readDocString, const char* filename, ErrorLogger& logger);
            bool ConvertFunction(const BSFixedString& filename, const BSFixedString& objTypeName, const BSFixedString& stateName, const BSFixedString& funcName, const BSTScrapHashMap<BSFixedString, unsigned int>* memberHash, const BSTThreadScrapFunction<bool(const BSFixedString&, TypeInfo&)>& stringFunc, BSScrapArray<unsigned int>* sizes, ErrorLogger& logger, BSTSmartPointer<IFunction>& function);

            BSFixedString sReturnType;     // 00
            BSFixedString sDocString;      // 08
            bool bNative;                  // 10
            bool bStatic;                  // 11
            uint8_t unknown012[2];
            IFunction::FunctionType eFunctionType;   // 14
            unsigned int uiUserFlags;                // 18
            uint8_t unknown01C[4];
            uint8_t unknown020[3 * 0x20];
            uint8_t unknown080[0x68];
        };
    }
}

// src: PC_PDB_2019 0x142702860
bool BSScript::StackFrame::LoadFrame(const BSStorage& akStorage, IVMSaveLoadInterface& akSaveLoadInterface, IVirtualMachine& arkVM, const BSTSmartPointer<Stack>& akParentStack, unsigned int auiFrameIndex, bool& arbDataValid)
{
    AutoMemContext kContext(MC_VM_SYSTEM, true, __FILE__, __LINE__);
    bInstructionsValid = true;

    unsigned char ucflags = 0;
    bool bsuccess = (akStorage.Read(ucflags) == BSStorageDefs::NONE);
    bool bstatic = (ucflags & 0x01) != 0;

    bool bframeValid = true;
    IFunction::FunctionType efuncType = IFunction::FT_NORMAL;
    unsigned char ucfuncType = 0;
    bsuccess = bsuccess && (akStorage.Read(ucfuncType) == BSStorageDefs::NONE);
    if (ucfuncType < IFunction::FT_COUNT)
        efuncType = static_cast<IFunction::FunctionType>(ucfuncType);
    else
    {
        char serrorText[1024];
        BSsprintf(serrorText, 1024, str_Function_type_is_out_of_range_Stack_fram, auiFrameIndex, akParentStack->QStackID());
        arkVM.PostErrorToLogger(serrorText, ErrorLogger::ERR_WARNING);
        bframeValid = false;
    }

    const Internal::ReadableStringTable& kstringTable = akSaveLoadInterface.GetReadableStringTable();

    BSFixedString sobjTypeName;
    bsuccess = bsuccess && kstringTable.ReadString(akStorage, sobjTypeName);
    bframeValid = arkVM.GetScriptObjectType(sobjTypeName, pOwningObjectType) && pOwningObjectType;

    BSTSmartPointer<ObjectTypeInfo> pobjType;
    bsuccess = bsuccess && kstringTable.ReadString(akStorage, sobjTypeName);
    bframeValid = arkVM.GetScriptObjectType(sobjTypeName, pobjType) && pobjType && bframeValid;

    BSTSmartPointer<IFunction> pinGameFunction;
    BSFixedString sfuncName;
    BSFixedString sstateName(BSFixedString::QEmptyString());
    bsuccess = bsuccess && kstringTable.ReadString(akStorage, sfuncName);
    if (efuncType == IFunction::FT_NORMAL)
    {
        if (!bstatic)
        {
            bsuccess = bsuccess && kstringTable.ReadString(akStorage, sstateName);
            if (bsuccess && pobjType != 0)
                pobjType->GetStateFunction(sstateName, sfuncName, pinGameFunction, true);
        }
        else if (bsuccess && pobjType != 0)
            pobjType->GetStaticFunction(sfuncName, pinGameFunction, true);
    }
    else if (bsuccess && pobjType != 0)
    {
        if (pobjType->HasProperty(sfuncName, true))
        {
            PropertyTypeInfo kpropInfo = pobjType->GetProperty(sfuncName, true);
            if (efuncType == IFunction::FT_PROPERTY_GETTER)
                kpropInfo.GetGetFunction(pinGameFunction);
            else
                kpropInfo.GetSetFunction(pinGameFunction);
        }
    }

    BSTSmartPointer<IFunction> psaveGameFunction;
    if (bsuccess)
    {
        unsigned char ucmajorVersion = 0;
        unsigned char ucminorVersion = 0;
        bool breadVersion = (akStorage.Read(ucmajorVersion) == BSStorageDefs::NONE);
        breadVersion = breadVersion && (akStorage.Read(ucminorVersion) == BSStorageDefs::NONE);

        UnlinkedTypes::Function kunlinkedFunction;
        bsuccess = breadVersion && kunlinkedFunction.ReadFromStorage(kstringTable, akStorage, ucmajorVersion, ucminorVersion, false, sSaveFilenameC, arkVM.GetErrorLogger());
        if (bsuccess)
        {
            if (kunlinkedFunction.bStatic)
            {
                bframeValid = kunlinkedFunction.ConvertFunction(sSaveFilenameC, sobjTypeName, sstateName, sfuncName, 0, BSTThreadScrapFunction<bool(const BSFixedString&, TypeInfo&)>(lambda_07eb95b259b64dbe637196df0095a500(arkVM)), 0, arkVM.GetErrorLogger(), psaveGameFunction);
            }
            else if (pobjType)
            {
                if (pobjType->QValid())
                {
                    BSTScrapHashMap<BSFixedString, unsigned int> kmemberHash;
                    pobjType->GetVariableHash(kmemberHash, true);
                    bframeValid = kunlinkedFunction.ConvertFunction(sSaveFilenameC, sobjTypeName, sstateName, sfuncName, &kmemberHash, BSTThreadScrapFunction<bool(const BSFixedString&, TypeInfo&)>(lambda_07eb95b259b64dbe637196df0095a500(arkVM)), 0, arkVM.GetErrorLogger(), psaveGameFunction);
                }
                else
                {
                    bframeValid = false;
                    char serrorText[1024];
                    BSsprintf(serrorText, 1024, str_Object_s_is_flagged_as_invalid_Stack_fra, static_cast<const char*>(sobjTypeName), auiFrameIndex, akParentStack->QStackID());
                    arkVM.PostErrorToLogger(serrorText, ErrorLogger::ERR_WARNING);
                }
            }
        }
    }

    if (pinGameFunction && !psaveGameFunction)
    {
        pOwningFunction = pinGameFunction;
    }
    else if (!pinGameFunction && psaveGameFunction)
    {
        char serrorText[1024];
        BSsprintf(serrorText, 1024, str_Function_s_s_s_in_stack_frame_u_in_stack, static_cast<const char*>(sobjTypeName), static_cast<const char*>(sstateName), static_cast<const char*>(sfuncName), auiFrameIndex, akParentStack->QStackID());
        arkVM.PostErrorToLogger(serrorText, ErrorLogger::ERR_WARNING);
        pOwningFunction = psaveGameFunction;
    }
    else if (pinGameFunction && psaveGameFunction)
    {
        if (AreFunctionsIdenticalForStack(pinGameFunction, psaveGameFunction))
        {
            pOwningFunction = pinGameFunction;
        }
        else if (!pinGameFunction->GetIsNative() && psaveGameFunction->GetIsNative())
        {
            char serrorText[1024];
            BSsprintf(serrorText, 1024, str_Function_s_s_s_in_stack_frame_u_in_stack_2, static_cast<const char*>(sobjTypeName), static_cast<const char*>(sstateName), static_cast<const char*>(sfuncName), auiFrameIndex, akParentStack->QStackID());
            arkVM.PostErrorToLogger(serrorText, ErrorLogger::ERR_ERROR);
            bInstructionsValid = false;
            pOwningFunction = 0;
        }
        else
        {
            char serrorText[1024];
            BSsprintf(serrorText, 1024, str_Function_s_s_s_in_stack_frame_u_in_stack_3, static_cast<const char*>(sobjTypeName), static_cast<const char*>(sstateName), static_cast<const char*>(sfuncName), auiFrameIndex, akParentStack->QStackID());
            arkVM.PostErrorToLogger(serrorText, ErrorLogger::ERR_WARNING);
            pOwningFunction = psaveGameFunction;
        }
    }
    else
    {
        pOwningFunction = 0;
    }

    bsuccess = bsuccess && (akStorage.Read(uiIP) == BSStorageDefs::NONE);
    if (bsuccess && pOwningFunction != 0 && !pOwningFunction->GetIsNative())
        uiIP = pOwningFunction->unknown048.GetOffsetForInstructionNumber(uiIP);
    bsuccess = bsuccess && kSelf.ReadVariable(akStorage, akSaveLoadInterface, arkVM, bframeValid);

    bool bValid = true;
    unsigned int uiPage = rkParent.GetPageForFrame(this);
    if (bsuccess && pOwningFunction != 0)
    {
        bValid = (uiSize == pOwningFunction->GetStackFrameSize());
        if (bValid)
        {
            BSFixedString sparamName;
            TypeInfo kparamType;
            for (unsigned int i = 0; i < pOwningFunction->GetParamCount(); ++i)
            {
                pOwningFunction->GetParam(i, sparamName, kparamType);
                Variable kNewVar(kparamType);
                rkParent.GetStackFrameVariable(this, i, uiPage).Swap(kNewVar);
            }
            pOwningFunction->InsertLocals(*this);
        }
    }

    Variable knewVar;
    for (unsigned int i = 0; i < uiSize && bsuccess; ++i)
    {
        bsuccess = knewVar.ReadVariable(akStorage, akSaveLoadInterface, arkVM, bframeValid);
        if (bsuccess && bValid)
        {
            Variable& rkFrameVar = rkParent.GetStackFrameVariable(this, i, uiPage);
            bValid = (knewVar.QType() == rkFrameVar.QType());
            if (bValid)
                rkFrameVar = knewVar;
            else
            {
                char serrorText[1024];
                BSsprintf(serrorText, 1024, str_Variable_u_in_stack_frame_u_in_stack_u_l, i, auiFrameIndex, akParentStack->QStackID());
                arkVM.PostErrorToLogger(serrorText, ErrorLogger::ERR_WARNING);
            }
        }
    }

    if (!bsuccess || !bframeValid)
    {
        char serrorText[1024];
        BSsprintf(serrorText, 1024, str_Failed_to_read_stack_frame_u_in_stack_u, auiFrameIndex, akParentStack->QStackID());
        arkVM.PostErrorToLogger(serrorText, ErrorLogger::ERR_ERROR);
    }

    if (!bInstructionsValid || !bValid)
    {
        char sprintableState[1024];
        strcpy_s(sprintableState, 1024, str_the_empty_state);
        if (!sstateName.QEmpty())
            BSsprintf(sprintableState, 1024, str_the_s_state, static_cast<const char*>(sstateName));
        char serrorText[1024];
        BSsprintf(serrorText, 1024, str_Function_s_s_in_s_differs_since_this_sav, static_cast<const char*>(sobjTypeName), static_cast<const char*>(sfuncName), sprintableState);
        arkVM.PostErrorToLogger(serrorText, ErrorLogger::ERR_WARNING);
    }

    arbDataValid = arbDataValid && bframeValid && bValid && bInstructionsValid;

    if (arbDataValid && bsuccess)
    {
        arkVM.GetSavePatcherInterface().PatchStackFrame(*this, arkVM);
    }

    return bsuccess;
}
