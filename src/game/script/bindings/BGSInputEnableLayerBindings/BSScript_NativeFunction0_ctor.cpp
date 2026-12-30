#include "f4_common.h"
#include <intrin.h>
#include <new>

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class BSFixedString;
namespace BSScript { struct StaticFunctionTag; }
class BSInputEnableLayer;

namespace BSScript
{
    // src: RTTI (BSScript::ObjectTypeInfo, intrusively ref-counted)
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        volatile long refCount;  // 08
    };

    // The intrusive smart pointer the VM hands type info back through.  src: RTTI (BSTSmartPointer)
    template <class T>
    class BSTSmartPointer
    {
    public:
        BSTSmartPointer() : ptr(0) {}
        ~BSTSmartPointer() throw()
        {
            T* object = ptr;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }

        T* ptr;
    };

    // src: RTTI (BSScript::TypeInfo)
    class TypeInfo
    {
    public:
        enum RawType { kNoneType = 0, kObject = 1 };

        TypeInfo() {}
        TypeInfo(RawType type) : data(0) { rawType = type; }

        union {
            uint64_t data;
            uint32_t rawType;
        };
    };

    // Builds the type info of an object type (or an array of it) in place; returns it.
    TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* typeInfo, const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray) throw();

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& typeInfo) throw();
    };

    namespace NF_util
    {
        void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* function, const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount) throw();

        // src: RTTI (BSScript::NF_util::NativeFunctionBase)
        class __declspec(novtable) NativeFunctionBase
        {
        public:
            NativeFunctionBase(const BSFixedString& name, const BSFixedString& objectName, bool isStatic, uint32_t paramCount)
            {
                BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, objectName, isStatic, paramCount);
            }
            virtual ~NativeFunctionBase() throw();

            void* unknown08[4];
            TypeInfo returnType;  // 28
            void* unknown30[4];
        };
    }

    // The VM type of a form pointer: the object type registered for the form type, or None.
    inline TypeInfo GetFormTypeInfo(uint32_t formType, IVirtualMachine& vm) throw()
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        TypeInfo objectTypeInfo;
        TypeInfo noneTypeInfo;
        TypeInfo result = *(vm.GetScriptObjectType(formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectTypeInfo, objectType, false) : new (&noneTypeInfo) TypeInfo(TypeInfo::kObject));
        return result;
    }

    // src: RTTI (BSScript::NativeFunction0<Base, Result>)
    template <class Base, class Result>
    class NativeFunction0 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(Base* self);

        NativeFunction0(const BSFixedString& name, const BSFixedString& objectName, Callback callback, IVirtualMachine*& vm)
            : NF_util::NativeFunctionBase(name, objectName, true, 0), callback(callback)
        {
            MemoryContextScope scope(0x12);
            returnType = GetFormTypeInfo(0xa4, *vm);
        }

        virtual ~NativeFunction0() throw() {}

        Callback callback;  // 50
    };

    template NativeFunction0<::BSScript::StaticFunctionTag, ::BSInputEnableLayer*>::NativeFunction0(const BSFixedString&, const BSFixedString&, Callback, IVirtualMachine*&);
}
