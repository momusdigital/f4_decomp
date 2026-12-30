#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <functional>
#include <new>
#include <intrin.h>
#include "types/ScrapHeap.h"

// src: PC_PDB_2019 0x142796430


namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString& operator=(const char* str);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol {
public:
    char buffer[1024];
};

template <class CharT, uint32_t Size, class Policy>
class BSStringT : public Policy {
public:
    BSStringT() : pData(0), size(0) {}
    int SPrintF(const char* fmt, ...);
    operator const char*() const { return pData ? pData : ""; }

    CharT* pData;
    uint32_t size;
};

// The callable a std::function<bool(BSScrapArray<Variable>&)> holds (std::_Func_base): its five virtual slots.
class ArgumentCallableBase {
public:
    virtual ArgumentCallableBase* _Copy(void* where) = 0;                 // 0x00
    virtual ArgumentCallableBase* _Move(void* where) = 0;                 // 0x08
    virtual bool _Do_call(void* arguments) = 0;                           // 0x10
    virtual const void* _Target_type() const = 0;                         // 0x18
    virtual void _Delete_this(bool deallocate) = 0;                       // 0x20
};

// std::function<bool(BSScrapArray<Variable>&)>: three pointers of in-place storage, then the callable.
struct ArgumentFunction {
    explicit ArgumentFunction(ArgumentCallableBase* apImpl) : pImpl(apImpl) {}
    ~ArgumentFunction()
    {
        if (pImpl) {
            pImpl->_Delete_this(pImpl != reinterpret_cast<ArgumentCallableBase*>(this));
            pImpl = 0;
        }
    }

    void* space[3];                 // 0x00
    ArgumentCallableBase* pImpl;    // 0x18
};

template <class T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}

    pointer allocate(size_type count, const void* = 0) {
        return static_cast<pointer>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(count * sizeof(T), __alignof(T)));
    }
    void deallocate(pointer, size_type) {}
    void construct(pointer p, const T& val) { ::new (p) T(val); }
    template <class U>
    void construct(pointer p, U&& val) { ::new (p) T(std::forward<U>(val)); }
    void destroy(pointer p) { p->~T(); }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    template <class U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        T* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }

    T* ptr;
};

template <class T>
class BSScrapArray : public BSTArrayBase, public BSScrapArrayAllocator {};

namespace BSScript {
    class Variable {};
    class Object {};
    class IStackCallbackFunctor;

    class ObjectTypeInfo {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
        BSFixedString name;
    };

    class IObjectHandlePolicy {
    public:
        virtual void v0();
        virtual void v1();
        virtual bool GetHandleType(uint64_t handle, uint32_t& typeOut);
    };

    namespace Internal {
        class VirtualMachine {
        public:
            virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
            virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
            virtual void v08();
            virtual bool GetScriptObjectType(uint32_t handleType, BSTSmartPointer<ObjectTypeInfo>& typeOut);
            virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
            virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
            virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
            virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
            virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
            virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
            virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
            virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
            virtual void v42(); virtual void v43(); virtual void v44();
            virtual void SendEvent(const BSTSmartPointer<Object>& target, const BSFixedString& eventName, const ArgumentFunction& argBuilder, const BSTSmartPointer<IStackCallbackFunctor>& callback);
            virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
            virtual void v50();
            virtual IObjectHandlePolicy* GetObjectHandlePolicy();
        };

        namespace {
            bool FindTypeForFunctionDefinition(const BSTSmartPointer<ObjectTypeInfo>& typeInfo, const BSFixedString& funcName, BSTSmartPointer<ObjectTypeInfo>& outType);
        }
    }
}

// The argument builder handed to the dispatched call (its body is compiled on its own).
struct lambda_52f4adbee5e1ab1b20c95afc65b99ad1 {
    BSTSmartPointer<BSScript::Object>& obj;
    BSScript::Internal::VirtualMachine* vm;
    const uint64_t& handle;
    BSTSmartPointer<BSScript::ObjectTypeInfo>& aspObjType;
    const std::function<bool(BSScrapArray<BSScript::Variable>&)>& argBuilder;

    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;
};

// The vtables of the function-object callable that builds the event's arguments: std::_Func_base's, which its
// constructor sets first, and the std::_Func_impl of the argument lambda.
extern "C" const void* const std_Func_base_vftable_BSScrapArray[];
extern "C" const void* const std_Func_impl_vftable_lambda_52f4adbe[];

// std::_Callable_obj: the stored lambda.
struct BuildArgsCallee {
    BuildArgsCallee(const lambda_52f4adbee5e1ab1b20c95afc65b99ad1& arLambda) : object(arLambda) {}

    lambda_52f4adbee5e1ab1b20c95afc65b99ad1 object;    // 0x00
};

// std::_Func_base: the callable's vtable pointer.
struct ArgumentCallableHeader {
    ArgumentCallableHeader() : pVftable(std_Func_base_vftable_BSScrapArray) {}

    const void* const* pVftable;                       // 0x00
};

// std::_Func_impl up to its own vtable.
struct BuildArgsCallableHeader : ArgumentCallableHeader {
    BuildArgsCallableHeader() { pVftable = std_Func_impl_vftable_lambda_52f4adbe; }
};

// That callable: the lambda and the allocator it came from.
struct BuildArgsCallable : BuildArgsCallableHeader {
    typedef BSTThreadScrapSTLAllocator<BuildArgsCallable> Allocator;

    BuildArgsCallable(const lambda_52f4adbee5e1ab1b20c95afc65b99ad1& arLambda, const Allocator& arAllocator)
        : callee(arLambda), allocator(arAllocator)
    {
    }

    BuildArgsCallee callee;                            // 0x08
    Allocator allocator;                               // 0x30
};

namespace BSContainer {
    // What a for-each callback tells the container loop.  src: reasoned (returns 1 to go on)
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

// Stands in for a check the release build compiles out: the game still zeroes the flag word of a conditional
// temporary on entry, which only a temporary inside such a dead condition leaves behind.
static inline bool TraceEnabled() { return false; }

struct lambda_abf463d387a6ff67dfaaf71451f5c192 {
    const std::function<bool(const BSTSmartPointer<BSScript::Object>&)>& filter;
    BSTSmartPointer<BSScript::ObjectTypeInfo>& aspObjType;
    BSScript::Internal::VirtualMachine* vm;
    const uint64_t& handle;
    const BSFixedString& funcName;
    BSFixedString& eventName;
    BSTSmartPointer<BSScript::Object>& obj;
    const std::function<bool(BSScrapArray<BSScript::Variable>&)>& argBuilder;
    const BSTSmartPointer<BSScript::IStackCallbackFunctor>& callback;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object>& aspTargetObj) const;
};

// src: PC_PDB_2019 0x142796430
BSContainer::ForEachResult lambda_abf463d387a6ff67dfaaf71451f5c192::operator()(const BSTSmartPointer<BSScript::Object>& aspTargetObj) const {
    if (TraceEnabled() && BSTSmartPointer<BSScript::ObjectTypeInfo>().ptr) {
    }
    if (!filter || filter(aspTargetObj)) {
        if (!aspObjType) {
            uint32_t handleType = 0;
            if (vm->GetObjectHandlePolicy()->GetHandleType(handle, handleType)) {
                BSTSmartPointer<BSScript::ObjectTypeInfo> sphandleObjType;
                if (vm->GetScriptObjectType(handleType, sphandleObjType) && sphandleObjType) {
                    if (BSScript::Internal::FindTypeForFunctionDefinition(sphandleObjType, funcName, aspObjType) && aspObjType) {
                        BSStringT<char, 1024, FixedLengthMemoryManagementPol> nameBuffer;
                        nameBuffer.SPrintF("::remote_%s_%s", aspObjType.ptr->name.QString(), funcName.QString());
                        eventName = nameBuffer;
                    }
                }
            }
        }
        if (aspObjType) {
            lambda_52f4adbee5e1ab1b20c95afc65b99ad1 buildArgs = { obj, vm, handle, aspObjType, argBuilder };
            BuildArgsCallable::Allocator allocator = BSTThreadScrapSTLAllocator<void>();
            void* pmemory = allocator.allocate(1);
            vm->SendEvent(aspTargetObj, eventName,
                ArgumentFunction(reinterpret_cast<ArgumentCallableBase*>(::new (pmemory) BuildArgsCallable(buildArgs, allocator))),
                callback);
        }
    }
    return BSContainer::Continue;
}
