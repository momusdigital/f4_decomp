// Functions of bsmenu/components/BSGFxFunctionHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>
#include "types/BSGFxFunctionBase.h"

// @f4 0x1420f0290  bsmenu/components/BSGFxFunctionHandler.cpp:42
namespace ns_BSGFxFunctionHandler_InitFunctionHandler {
namespace BSStringPool { class Entry; }

class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    const char* QString() const;
private:
    BSStringPool::Entry* pData;
};

namespace Scaleform {
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();
private:
    int RefCount;
};

namespace GFx {
class FunctionHandler : public RefCountImplCore {};
class Value;
class Movie
{
public:
    void CreateFunction(Value*, FunctionHandler*, void* = 0);
};
class MovieImpl : public Movie {};

class Value
{
public:
    enum ValueType {
        TypeUndefined = 0, TypeDisplayObject = 10, ManagedFlag = 0x40, TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        virtual ~ObjectInterface();
        bool HasMember(void*, const char*, bool) const;
        bool GetMember(void*, const char*, Value*, bool) const;
        bool SetMember(void*, const char*, const Value&, bool);
        void ObjectRelease(Value*, void*);
        MovieImpl* pMovie;
    };

    Value() : pObjectInterface(0), Type(TypeUndefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }
    const Value& operator=(const Value&);
    Movie* GetMovie() const { return pObjectInterface->pMovie; }
    bool HasMember(const char* name) const
    {
        return pObjectInterface->HasMember(mValue.pData, name, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* result) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, result, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

private:
    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    bool IsDisplayObject() const { return (Type & TypeMask) == TypeDisplayObject; }
    union ValueUnion { void* pData; };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    void InitFunctionHandler(BSGFxFunctionBase&, const BSFixedStringCS&, const Scaleform::GFx::Value&);
private:
    Scaleform::GFx::Value FlashTarget;
    Scaleform::GFx::Value OriginalFunctionDefinition;
    BSFixedStringCS FuncName;
    BSGFxFunctionBase* pOwner;
};

// src: PC_PDB_2019 0x1420f0290
void BSGFxFunctionHandler::InitFunctionHandler(BSGFxFunctionBase& arOwner,
    const BSFixedStringCS& arFuncName, const Scaleform::GFx::Value& arFlashTarget)
{
    FlashTarget = arFlashTarget;
    FuncName = arFuncName;
    Scaleform::GFx::Value gfxNewFunction;
    FlashTarget.GetMovie()->CreateFunction(&gfxNewFunction, this);
    if (FlashTarget.HasMember(arFuncName.QString()))
        FlashTarget.GetMember(arFuncName.QString(), &OriginalFunctionDefinition);
    FlashTarget.SetMember(arFuncName.QString(), gfxNewFunction);
    pOwner = &arOwner;
}
}   // namespace ns_BSGFxFunctionHandler_InitFunctionHandler
