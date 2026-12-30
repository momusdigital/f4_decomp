// Functions of game/script/bindings/BGSTESPackageBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141447d70  game/script/bindings/BGSTESPackageBindings.cpp:48
extern __declspec(thread) unsigned int etMemContextS;

struct MemoryContextScope {
    unsigned int uiPrev;
    MemoryContextScope(unsigned int auiContext) {
        uiPrev = etMemContextS;
        etMemContextS = auiContext;
    }
    ~MemoryContextScope() {
        etMemContextS = uiPrev;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) {
        if (apPtr) {
            apPtr->IncRef();
        }
    }
    static void Release(T* apPtr) {
        if (apPtr && apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCount<T>::Release(pPtr); }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESPackage;
class TESQuest;

namespace BSScript {
    class ObjectTypeInfo {
    public:
        virtual ~ObjectTypeInfo();
        void IncRef() { _InterlockedIncrement(&iRefCount); }
        long DecRef() { return _InterlockedDecrement(&iRefCount); }
        volatile long iRefCount; // 0x08
    };

    class TypeInfo {
    public:
        TypeInfo() : uiRawType(0) {}
        explicit TypeInfo(uint32_t auiType) : uiRawType(0) { eType = auiType; }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arType, bool abIsArray);

        union {
            uint64_t uiRawType;
            uint32_t eType;
        };
    };

    class IFunction;

    class IVirtualMachine {
    public:
        virtual ~IVirtualMachine();
        virtual void VFunc01();
        virtual void VFunc02();
        virtual void VFunc03();
        virtual void VFunc04();
        virtual void VFunc05();
        virtual void VFunc06();
        virtual void VFunc07();
        virtual void VFunc08();
        virtual bool GetObjectTypeInfoByFormType(uint32_t auiFormType, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arOut) const;
        virtual void VFunc0A();
        virtual void VFunc0B();
        virtual void VFunc0C();
        virtual void VFunc0D();
        virtual void VFunc0E();
        virtual void VFunc0F();
        virtual void VFunc10();
        virtual void VFunc11();
        virtual void VFunc12();
        virtual void VFunc13();
        virtual void VFunc14();
        virtual void VFunc15();
        virtual void VFunc16();
        virtual void VFunc17();
        virtual void VFunc18();
        virtual void VFunc19();
        virtual void VFunc1A();
        virtual void BindNativeMethod(IFunction* apFunc);
    };

    namespace NF_util {
        class NativeFunctionBase {
        protected:
            NativeFunctionBase(const char* apFuncName, const char* apClassName, bool abIsStatic, uint32_t auiNumParams);
        public:
            virtual ~NativeFunctionBase();
            uint8_t pad08[0x28 - 0x08];
            TypeInfo kReturnType; // 0x28
            uint8_t pad30[0x50 - 0x30];
        };
    }

    template <class TClass, class TRet>
    class NativeFunction0 : public NF_util::NativeFunctionBase {
    public:
        typedef TRet (*FuncPtr)(IVirtualMachine*, uint32_t, TClass*);

        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }

        NativeFunction0(const char* apFuncName, const char* apClassName, FuncPtr apFunc,
                        const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM);

        FuncPtr pFunc; // 0x50
    };

    inline TypeInfo GetQuestTypeInfo(IVirtualMachine* apVM) {
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;
        return apVM->GetObjectTypeInfoByFormType(0x50, spType)
            ? TypeInfo(spType, false)
            : TypeInfo(1);
    }

    template <>
    inline NativeFunction0<TESPackage, TESQuest*>::NativeFunction0(
        const char* apFuncName, const char* apClassName, FuncPtr apFunc,
        const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM)
        : NF_util::NativeFunctionBase(apFuncName, apClassName, false, 0)
        , pFunc(apFunc)
    {
        MemoryContextScope kScope(0x12);
        kReturnType = GetQuestTypeInfo(arVM.pPtr);
    }
}

extern TESQuest* GameScript_BindTESPackageToScript_mem_Package_GetOwningQuest_Package_GetOwningQuest(BSScript::IVirtualMachine*, uint32_t, TESPackage*);
extern const TESPackage* GameScript_mem_Package_GetTemplate(BSScript::IVirtualMachine*, uint32_t, TESPackage*);

namespace GameScript {
    void BindTESPackageToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM);
}

void GameScript::BindTESPackageToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM) {
    MemoryContextScope kScope(0x17);
    apVM->BindNativeMethod(
        reinterpret_cast<BSScript::IFunction*>(
            new BSScript::NativeFunction0<TESPackage, TESQuest*>(
                "GetOwningQuest", "Package", &GameScript_BindTESPackageToScript_mem_Package_GetOwningQuest_Package_GetOwningQuest, apVM)));
    apVM->BindNativeMethod(
        reinterpret_cast<BSScript::IFunction*>(
            new BSScript::NativeFunction0<TESPackage, const TESPackage*>(
                "GetTemplate", "Package", &GameScript_mem_Package_GetTemplate, apVM)));
}
