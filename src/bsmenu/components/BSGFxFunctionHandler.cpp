// Functions of bsmenu/components/BSGFxFunctionHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>
#include "shared/AllocatorStub.h"
#include "fields/BSGFxFunctionBase.h"
#include "types/BSFixedStringCS.h"
#include "types/BSGFxFunctionBase.h"

// @f4 0x1420f0190  bsmenu/components/BSGFxFunctionHandler.cpp:30
namespace ns_BSGFxFunctionHandler_ctor {
extern "C" {
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t BSGFxFunctionHandler_vftable[];
}

extern "C" void BSFixedStringCS_ctor(void*);

struct FunctionHandler
{
    void* volatile vftable;
    uint32_t volatile refCount;
};

struct Value
{
    void* volatile m0;
    uint32_t volatile m8;
    uint64_t volatile m10;
    uint64_t volatile m18;
};


struct BSGFxFunctionHandler : FunctionHandler
{
    Value FlashTarget;
    Value OriginalFunctionDefinition;
    BSFixedStringCS FuncName;
    void* volatile pOwner;

    BSGFxFunctionHandler* BSGFxFunctionHandler_ctor();
};

BSGFxFunctionHandler* BSGFxFunctionHandler::BSGFxFunctionHandler_ctor()
{
    vftable = Scaleform_RefCountImplCore_vftable;
    refCount = 1;
    vftable = BSGFxFunctionHandler_vftable;
    FlashTarget.m0 = 0;
    FlashTarget.m8 = 0;
    OriginalFunctionDefinition.m0 = 0;
    OriginalFunctionDefinition.m8 = 0;
    BSFixedStringCS_ctor(&FuncName);
    pOwner = 0;
    return this;
}
}   // namespace ns_BSGFxFunctionHandler_ctor

// @f4 0x1420f01f0  bsmenu/components/BSGFxFunctionHandler.cpp:35
namespace ns_BSGFxFunctionHandler_dtor {
class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    void* pData;
};


namespace Scaleform {

class RefCountVImpl_Scaleform_RefCountImplCore_dtor
{
public:
    virtual ~RefCountVImpl_Scaleform_RefCountImplCore_dtor();
    uint64_t refCount;
};

namespace GFx {

class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* data) throw();
    };

    ~Value() throw()
    {
        if (IsManagedValue())
        {
            pObjectInterface->ObjectRelease(this, mData);
            pObjectInterface = 0;
        }
        Type = 0;
    }

    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }

    ObjectInterface* pObjectInterface;  // 0x00
    uint32_t Type;                      // 0x08
    void* mData;                        // 0x10
    uint64_t dataAux;                   // 0x18
};

class FunctionHandler : public RefCountVImpl_Scaleform_RefCountImplCore_dtor
{
public:
    virtual ~FunctionHandler() throw() {}
    virtual void Call(void* params);
};

}
}

class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    virtual ~BSGFxFunctionHandler() throw();
    virtual void Call(void* params);

    Scaleform::GFx::Value FlashTarget;                  // 0x10
    Scaleform::GFx::Value OriginalFunctionDefinition;   // 0x30
    BSFixedStringCS FuncName;                           // 0x50
    BSGFxFunctionBase* pOwner;                          // 0x58
};

// src: PC_PDB_2019 0x1420f01f0
BSGFxFunctionHandler::~BSGFxFunctionHandler() throw()
{
}
}   // namespace ns_BSGFxFunctionHandler_dtor

// @f4 0x1420f03c0  bsmenu/components/BSGFxFunctionHandler.cpp:62
namespace ns_BSGFxFunctionHandler_ClearFunctionHandler {
// src: PC_PDB_2019 0x1420f03c0

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask   = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
        VT_Undefined     = 0x00,
        VT_DisplayObject = 0x0A
    };

    union ValueUnion
    {
        int          IValue;
        unsigned int UIValue;
        double       NValue;
        bool         BValue;
        void*        pData;
    };

    class ObjectInterface
    {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    ValueType GetType() const      { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const   { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const    { return ((Type >> 6) & 1) != 0; }

    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    void SetUndefined() { ChangeType(VT_Undefined); }

private:
    void ChangeType(ValueType type)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = type;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    ObjectInterface* pObjectInterface;  // 0x00
    unsigned int     Type;              // 0x08
    ValueUnion       mValue;            // 0x10
    void*            DataAux;           // 0x18
};

// RefCountBase<FunctionHandler>: vtable + refcount.
class FunctionHandler
{
public:
    virtual ~FunctionHandler();
    int RefCount;  // 0x08
};

}} // namespace Scaleform::GFx



class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    void ClearFunctionHandler();

    Scaleform::GFx::Value FlashTarget;                 // 0x10
    Scaleform::GFx::Value OriginalFunctionDefinition;  // 0x30
    BSFixedStringCS       FuncName;                    // 0x50
    BSGFxFunctionBase*    pOwner;                      // 0x58
};

void BSGFxFunctionHandler::ClearFunctionHandler()
{
    FlashTarget.SetMember(FuncName.QString(), OriginalFunctionDefinition);
    pOwner = nullptr;
    FlashTarget.SetUndefined();
    OriginalFunctionDefinition.SetUndefined();
}
}   // namespace ns_BSGFxFunctionHandler_ClearFunctionHandler

// @f4 0x1420f0470  bsmenu/components/BSGFxFunctionHandler.cpp:71
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x8
};

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    void BSGFxFunctionHandler_Call(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSGFxFunctionHandler_Call(Arg* arg)
{
    if (part)
        part->Handle(arg);
}

// @f4 0x1420f0490  bsmenu/components/BSGFxFunctionHandler.cpp:80
namespace ns_BSGFxFunctionBase_ctor {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1420f0490 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t BSGFxFunctionHandler_vftable[];
extern uint8_t BSGFxFunctionBase_vftable[];
void BSFixedStringCS_ctor(uint8_t*);
void BSFixedStringCS_ctor_2(uint8_t*, uint8_t*);
void BSGFxFunctionHandler_InitFunctionHandler(uint8_t*, uint8_t*, uint8_t*, uint8_t*);

struct Vol_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

struct Vol_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t BSGFxFunctionBase_ctor(uint8_t* self, uint64_t arOwner, uint64_t arFuncName, uint64_t arFlashTarget)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    *(uint64_t*)(self) = (uint64_t)BSGFxFunctionBase_vftable;
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, (0 + 0x60), 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)Scaleform_RefCountImplCore_vftable;
        ((Vol_8_uint32_t*)((uint8_t*)(uint8_t*)r2))->f = 1;
        ((Vol_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)BSGFxFunctionHandler_vftable;
        ((uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x10))[0] = (uint64_t)0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x18) = 0;
        *(uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x30) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x38) = 0;
        BSFixedStringCS_ctor((uint8_t*)(r2 + (uint64_t)0x50));
        *(uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x58) = (uint64_t)0;
        v0 = r2;
    } else {
        v0 = 0;
    }
    *(uint64_t *)&((fields::BSGFxFunctionBase *)self)->pHandler_pObject = v0;
    BSFixedStringCS_ctor_2((self + 0x10), (uint8_t*)arFuncName);
    t4 = *(uint64_t *)&((fields::BSGFxFunctionBase *)self)->pHandler_pObject;
    *(uint64_t *)&((fields::BSGFxFunctionBase *)self)->rOwner = arOwner;
    BSGFxFunctionHandler_InitFunctionHandler((uint8_t*)t4, self, (uint8_t*)arFuncName, (uint8_t*)arFlashTarget);
    return (uint64_t)self;
}
}   // namespace ns_BSGFxFunctionBase_ctor

// @f4 0x1420f0560  bsmenu/components/BSGFxFunctionHandler.cpp:85
namespace ns_BSGFxFunctionBase_dtor {
extern "C" void* BSGFxFunctionBase_vftable;
extern "C" void BSGFxFunctionHandler_ClearFunctionHandler(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);

class BSGFxFunctionHandler;
struct BSGFxFunctionBase {
    void* vtable;
    BSGFxFunctionHandler* pHandler_pObject;
    uint64_t FuncName_pData;
};

extern "C" void BSGFxFunctionBase_dtor(BSGFxFunctionBase* self)
{
    self->vtable = &BSGFxFunctionBase_vftable;
    BSGFxFunctionHandler_ClearFunctionHandler(self->pHandler_pObject);
    BSFixedStringCS_dtor(&self->FuncName_pData);
    if (self->pHandler_pObject != nullptr) {
        Scaleform_RefCountImpl_Release(self->pHandler_pObject);
    }
}
}   // namespace ns_BSGFxFunctionBase_dtor

// @f4 0x1420f05c0
namespace ns_BSGFxFunctionBase_scalar_deleting_dtor {
struct BSGFxFunctionBase;

class BSGFxFunctionHandler;
struct BSGFxFunctionBase
{
    void* m0; // +0x0
    BSGFxFunctionHandler* pHandler; // +0x8
    unsigned char m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSGFxFunctionBase_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedStringCS_dtor(void*);
void* BSGFxFunctionHandler_ClearFunctionHandler(void*, int);
void* Scaleform_RefCountImpl_Release(void*);

void* BSGFxFunctionBase_scalar_deleting_dtor(BSGFxFunctionBase* apArg1, int apArg2)
{
    apArg1->m0 = BSGFxFunctionBase_vftable;
    BSGFxFunctionHandler_ClearFunctionHandler(apArg1->pHandler, apArg2);
    BSFixedStringCS_dtor(&apArg1->m10);
    if (apArg1->pHandler != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pHandler);
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSGFxFunctionBase_scalar_deleting_dtor

// @f4 0x1420f0640
namespace ns_BSGFxFunctionHandler_scalar_deleting_dtor {
extern "C" void BSGFxFunctionHandler_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct BSGFxFunctionHandler
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *BSGFxFunctionHandler_scalar_deleting_dtor(unsigned int flag);
};

void *BSGFxFunctionHandler::BSGFxFunctionHandler_scalar_deleting_dtor(unsigned int flag)
{
    BSGFxFunctionHandler_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_BSGFxFunctionHandler_scalar_deleting_dtor

// @f4 0x142b151d0  Scaleform/src/kernel/sf_array.h:61
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
