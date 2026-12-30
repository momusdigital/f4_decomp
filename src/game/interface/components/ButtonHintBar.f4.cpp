// Functions of game/interface/components/ButtonHintBar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "BSTEventSink.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x140a01430  game/interface/components/ButtonHintBar.cpp:27
namespace ns_ButtonHintBar_ctor_char {
namespace Scaleform { namespace GFx {
class Value
{
public:
    Value() : pObjectInterface(0), Type(0) {}

    void* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
class FunctionHandler { public: struct Params; };
} }

class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* s) throw();
    ~BSFixedStringCS() throw();
    void* pNode;
};

class BSGFxObject
{
public:
    bool Invoke(const char* name, Scaleform::GFx::Value* result) throw();
    bool GetMemberBool(const char* name) const throw();

    Scaleform::GFx::Value value;
};

class ButtonHintBar;

class UsesBSGFXFunctionHandler
{
public:
    template <class T>
    void AddFunction(T& obj, void (T::*func)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& name) throw();

    unsigned char state[0x28];
};

class BSGFxDisplayObject : public BSGFxObject, public UsesBSGFXFunctionHandler
{
public:
    virtual void UpdateDisplay() = 0;
};



class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

    unsigned char effects[0x58];
};

class ButtonHintBar : public BSGFxShaderFXTarget
{
public:
    ButtonHintBar(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName);

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

    Scaleform::GFx::Value SourceButtons;    // 0xb0
    bool bRedirectToButtonBarMenu;          // 0xd0
    bool bIsTopButtonBar;                   // 0xd1

private:
    void Redirect_SetButtonHintData(const Scaleform::GFx::FunctionHandler::Params& params);
};

// src: PC_PDB_2019 0x140a01430
ButtonHintBar::ButtonHintBar(const Scaleform::GFx::Value& arFlashObject, const char* pMemberName)
    : BSGFxShaderFXTarget(arFlashObject, pMemberName)
{
    bRedirectToButtonBarMenu = GetMemberBool("bRedirectToButtonBarMenu");
    bIsTopButtonBar = false;
    if (bRedirectToButtonBarMenu) {
        AddFunction(*this, &ButtonHintBar::Redirect_SetButtonHintData, BSFixedStringCS("SetButtonHintData"));
        Invoke("onAcquiredByNativeCode", 0);
    }
}
}   // namespace ns_ButtonHintBar_ctor_char

// @f4 0x140a01820  bsmenu/components/BSGFxFunctionHandler.h:116
#pragma push_macro("LocalBSFixedStringCS")
#pragma push_macro("LocalBSGFxFunctionBase")
#pragma push_macro("LocalBSTFunction")
#pragma push_macro("LocalButtonHintBar")
#pragma push_macro("LocalFunctionHandler")
#pragma push_macro("LocalMemoryManager")
#pragma push_macro("LocalParams")
#pragma push_macro("LocalUsesBSGFXFunctionHandler")
#pragma push_macro("LocalValue")
namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintBar {
// addr: 0x140a01820
// src: Fallout UsesBSGFXFunctionHandler AddFunction for ButtonHintBar (PC_PDB_2019 0x140a01820)

#define LocalMemoryManager MemoryManager
#define LocalValue Value
#define LocalParams Params
#define LocalFunctionHandler FunctionHandler
#define LocalBSFixedStringCS BSFixedStringCS
#define LocalBSGFxFunctionBase BSGFxFunctionBase
#define LocalUsesBSGFXFunctionHandler UsesBSGFXFunctionHandler
#define LocalButtonHintBar ButtonHintBar
#define LocalBSTFunction BSTFunction

class LocalMemoryManager
{
    friend class LocalBSGFxFunctionBase;
protected:
    static void UpdateInitState(char* aManager, unsigned int* aState);
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

namespace Scaleform
{
    namespace GFx
    {
        class LocalValue
        {
        public:
            char pad00[0x18];
        };

        class LocalFunctionHandler
        {
        public:
            struct LocalParams
            {
                char pad00[0x8];
            };
        };
    }
}

class LocalBSFixedStringCS
{
public:
    void* pData;
};

class UsesBSGFXFunctionHandler;

class LocalBSGFxFunctionBase
{
public:
    LocalBSGFxFunctionBase(UsesBSGFXFunctionHandler& arHandler, const LocalBSFixedStringCS& arName, const Scaleform::GFx::LocalValue& arValue);
    virtual ~LocalBSGFxFunctionBase();
    virtual void Call(const Scaleform::GFx::LocalFunctionHandler::LocalParams& arParams);

    static void* operator new(unsigned __int64 auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
    }

    char pad08[0x18];
};

// One slot of the handler's function array (an owning pointer).
template <class T>
struct UniquePtr
{
    T* pPtr;
};

class UsesBSGFXFunctionHandler
{
public:
    template <class T>
    void UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::LocalFunctionHandler::LocalParams&), const LocalBSFixedStringCS& arFuncName);

    void PushFunction(LocalBSGFxFunctionBase* apFunction)
    {
        unsigned int capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = base.AddUninitialized(functor, capacity, sizeof(UniquePtr<LocalBSGFxFunctionBase>));
        if (index != 0xffffffff)
        {
            UniquePtr<LocalBSGFxFunctionBase>* pSlot = (UniquePtr<LocalBSGFxFunctionBase>*)allocator.data + index;
            if (pSlot)
                pSlot->pPtr = apFunction;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ButtonHintBarBase
{
public:
    virtual ~ButtonHintBarBase();

    Scaleform::GFx::LocalValue value;
    char pad20[0x8];
};

class LocalButtonHintBar : public ButtonHintBarBase, public UsesBSGFXFunctionHandler
{
};

template <class T>
class LocalBSTFunction : public LocalBSGFxFunctionBase
{
public:
    typedef void (T::*MemberFunc)(const Scaleform::GFx::LocalFunctionHandler::LocalParams&);

    LocalBSTFunction(T* apOwner, MemberFunc apFunc, const LocalBSFixedStringCS& arName)
        : LocalBSGFxFunctionBase(*apOwner, arName, apOwner->value)
    {
        pOwner = apOwner;
        pFunc = apFunc;
    }
    virtual ~LocalBSTFunction();
    virtual void Call(const Scaleform::GFx::LocalFunctionHandler::LocalParams& arParams);

    MemberFunc pFunc;
    T* pOwner;
};

template <class T>
void UsesBSGFXFunctionHandler::UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::LocalFunctionHandler::LocalParams&), const LocalBSFixedStringCS& arFuncName)
{
    LocalBSGFxFunctionBase* pFunction = new LocalBSTFunction<T>(&arOwner, pMemberFunc, arFuncName);
    PushFunction(pFunction);
}

template void UsesBSGFXFunctionHandler::UsesBSGFXFunctionHandler_AddFunction_HUDPerkVaultBoy<LocalButtonHintBar>(LocalButtonHintBar&, void (LocalButtonHintBar::*)(const Scaleform::GFx::LocalFunctionHandler::LocalParams&), const LocalBSFixedStringCS&);
}   // namespace ns_UsesBSGFXFunctionHandler_AddFunction_ButtonHintBar
#pragma pop_macro("LocalBSFixedStringCS")
#pragma pop_macro("LocalBSGFxFunctionBase")
#pragma pop_macro("LocalBSTFunction")
#pragma pop_macro("LocalButtonHintBar")
#pragma pop_macro("LocalFunctionHandler")
#pragma pop_macro("LocalMemoryManager")
#pragma pop_macro("LocalParams")
#pragma pop_macro("LocalUsesBSGFXFunctionHandler")
#pragma pop_macro("LocalValue")
