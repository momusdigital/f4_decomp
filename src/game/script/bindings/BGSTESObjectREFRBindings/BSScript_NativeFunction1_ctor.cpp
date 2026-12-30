#include "f4_common.h"
#include <intrin.h>

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSScript {

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();
    volatile long refCount;     // 0x08
};

}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((_InterlockedDecrement(&p->refCount)) == 0)
                delete p;
        }
    }
    T* pObject;
};

class TESObjectREFR;
class Actor;

namespace BSScript {

class TypeInfo
{
public:
    TypeInfo() { uData.raw = 0; }
    explicit TypeInfo(uint32_t t) { uData.raw = 0; uData.type = t; }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspObject, bool abIsArray) throw();

    union
    {
        uint64_t raw;
        uint32_t type;
    } uData;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool GetScriptObjectType(uint32_t aeTypeID, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspObjectType);
};

template <class T>
class ArrayWrapper
{
public:
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

struct ParameterInfo
{
    void* name;      // 0x00
    TypeInfo type;   // 0x08
};

class BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
{
public:
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
    virtual ~BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_();

    char pad08[0x20];
    TypeInfo returnType;         // 0x28
    ParameterInfo* parameters;   // 0x30
    char pad38[0x18];
};

template <class Base, class R, class A1>
class NativeFunction1 : public BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
{
public:
    typedef R (*Stub)(IVirtualMachine*, uint32_t, TESObjectREFR*, Actor*);
    NativeFunction1(const char* asName, const char* asObjName, Stub apStub, const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM);
    virtual ~NativeFunction1();

    Stub callback;              // 0x50
};

}

inline BSScript::TypeInfo QTypeInfoOf(BSScript::IVirtualMachine& arVM)
{
    BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spInfo;
    return arVM.GetScriptObjectType(0x41, spInfo) ? BSScript::TypeInfo(spInfo, false) : BSScript::TypeInfo(1);
}

// src: PC_PDB_2019 0x1414243b0
template <>
BSScript::NativeFunction1<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR*>, Actor*>::NativeFunction1(const char* asName, const char* asObjName, Stub apStub, const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM)
    : BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(asName, asObjName, false, 1), callback(apStub)
{
    ScopedMemoryContext context(0x12);
    TypeInfo ret = ArrayWrapper<TESObjectREFR*>::QTypeInfo(*apVM.pObject);
    returnType = ret;
    parameters[0].type = ::QTypeInfoOf(*apVM.pObject);
}
