// src: PC_PDB_2019 0x140533d20
#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "ScriptLocals.h"
#include "types/Script.h"

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

struct BSTSmartPointerIntrusiveRefCount;

struct ConsoleLog {
    void PrintLine(const char* format, ...);
};
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern void* std_Func_impl_vftable_lambda_3265f8f8;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    const char* QString() const;

    void* pData;
};

template <class T, class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* p) : pPtr(0) {
        if (p) {
            pPtr = p;
            _InterlockedIncrement(&pPtr->refCount);
        }
    }
    ~BSTSmartPointer() {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Release(1);
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript {
class TypeInfo {
public:
    TypeInfo() : m_data(0) { m_low = 0; }

    union {
        uint64_t m_data;
        uint32_t m_low;
    };
};

class Variable {
public:
    Variable() : varType(), varData(0) {}
    ~Variable() { Cleanup(); }
    void Cleanup();

    void AssignPublic(const Variable& src) { Assign(src); }

private:
    void Assign(const Variable& src);

public:
    TypeInfo varType;
    uint64_t varData;
};

class Object {
public:
    ~Object();
    uint32_t DecRef();
};

class IFunction {
public:
    virtual void Release(uint32_t flags) = 0;
    virtual BSFixedString* GetName() = 0;
    virtual void* GetObjectTypeName() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual uint32_t GetParamCount() = 0;
    virtual void GetParam(uint32_t index, BSFixedString* name, TypeInfo* type) = 0;

    long refCount;
};

struct CallableBase {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void DeleteThis(bool dealloc) = 0;
};

struct FuncStorage {
    void* vtbl;
    void* paramArray;
    uint64_t pad;
};

struct StdFunc {
    FuncStorage storage;
    CallableBase* impl;

    StdFunc(void* arg) {
        storage.vtbl = &std_Func_impl_vftable_lambda_3265f8f8;
        storage.paramArray = arg;
        impl = reinterpret_cast<CallableBase*>(&storage);
    }
    ~StdFunc() {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<CallableBase*>(&storage));
            impl = 0;
        }
    }
};

class IVirtualMachine {
public:
    virtual void Release(uint32_t flags) = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unkA0() = 0;
    virtual void unkA8() = 0;
    virtual void unkB0() = 0;
    virtual void unkB8() = 0;
    virtual void unkC0() = 0;
    virtual void unkC8() = 0;
    virtual void unkD0() = 0;
    virtual void unkD8() = 0;
    virtual void unkE0() = 0;
    virtual void unkE8() = 0;
    virtual void unkF0() = 0;
    virtual void unkF8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual bool DispatchStaticCall(void* objName, BSFixedString* funcName, const StdFunc& functor, void* result) = 0;
    virtual bool DispatchMethodCall(BSTSmartPointer<Object>* obj, BSFixedString* funcName, const StdFunc& functor, void* result) = 0;

    long refCount;
};
}

template <>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        BSScript::Object* p = pPtr;
        if (p && p->DecRef() == 0) {
            p->~Object();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }
    BSScript::Object* pPtr;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QData() { return reinterpret_cast<T*>(this->data); }
    ~BSTArray() {
        if (this->data) {
            uint32_t n = this->size;
            if (n) {
                size_t count = n;
                T* p = QData();
                do {
                    p->~T();
                    ++p;
                    --count;
                } while (count);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class GameVM {
public:
    uint8_t unk00[0xb0];
    BSScript::IVirtualMachine* m_virtualMachine;
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

struct LoopContext {
    BSTSmartPointer<BSScript::IFunction>* spfunction;
    uint32_t* curParam;
};

bool PapyrusStringToFunction(uint64_t aTargetCObj, const char* const apScriptAndFunctionName,
                   BSScript::IVirtualMachine* vm,
                   BSTSmartPointer<BSScript::Object>& outObject,
                   BSTSmartPointer<BSScript::IFunction>& outFunction);
bool PapyrusStringToVar_lambda_cd91c756(const BSFixedString* paramName, const Script* const apScript,
                   const ScriptLocals* const apScriptLocals, const BSScript::TypeInfo* paramType,
                   BSScript::IVirtualMachine* vm, BSScript::Variable* outVar, LoopContext* ctx);

struct Z0 { ~Z0() {} };
namespace {
bool DispatchPapyrusFunction(uint64_t aTargetCObj, const char* const apScriptAndFunctionName,
                             const BSScrapArray<BSFixedString>& aParameters,
                             const Script* const apScript, const ScriptLocals* const apScriptLocals)
{
    bool result = false;
    BSTSmartPointer<BSScript::IVirtualMachine> vm(BSTSingletonSDMBase_pinstanceS_GameVM->m_virtualMachine);
    BSTSmartPointer<BSScript::Object> spobject;
    BSTSmartPointer<BSScript::IFunction> spfunction;

    if (PapyrusStringToFunction(aTargetCObj, apScriptAndFunctionName, vm, spobject, spfunction)) {
        uint32_t paramCount = spfunction->GetParamCount();
        result = true;

        BSScrapArray<BSScript::Variable> parameters;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&parameters);
            parameters.size = 0;
            if (parameters.InitialReserve(functor, paramCount, sizeof(BSScript::Variable))) {
                if (paramCount != 0) {
                    BSScript::Variable* data = parameters.QData();
                    for (uint32_t j = 0; j < paramCount; ++j)
                        new (&data[j]) BSScript::Variable();
                    parameters.size = paramCount;
                }
            }
        }

        uint32_t curParam = 0;
        if (paramCount != 0) {
            LoopContext loopCtx;
            loopCtx.spfunction = &spfunction;
            loopCtx.curParam = &curParam;

            for (; curParam < paramCount; ++curParam) {
                BSFixedString curParamString;
                if (curParam < aParameters.size)
                    curParamString = reinterpret_cast<const BSFixedString*>(aParameters.data)[curParam];

                BSFixedString paramName;
                BSScript::TypeInfo paramType;
                spfunction->GetParam(curParam, &paramName, &paramType);

                BSScript::Variable curVar;
                result = PapyrusStringToVar_lambda_cd91c756(&curParamString, apScript, apScriptLocals, &paramType, vm, &curVar, &loopCtx);
                if (result)
                    parameters.QData()[curParam].AssignPublic(curVar);
            }
        }

        if (result && (Z0(), true)) {
            bool called = false;
            if (spobject.pPtr == 0) {
                BSScript::StdFunc functor(&parameters);
                BSTSmartPointer<BSScript::IVirtualMachine> callResult;
                called = vm->DispatchStaticCall(spfunction->GetObjectTypeName(), spfunction->GetName(), functor, &callResult);
            } else {
                BSScript::StdFunc functor(&parameters);
                BSTSmartPointer<BSScript::IVirtualMachine> callResult;
                called = vm->DispatchMethodCall(&spobject, spfunction->GetName(), functor, &callResult);
            }

            if (!called)
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Failed calling function %s for unknown reasons", spfunction->GetName()->QString());
        }
    }

    return result;
}
}
