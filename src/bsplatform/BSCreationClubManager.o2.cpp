// Functions of bsplatform/BSCreationClubManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <functional>
#include <new>
#include <xutility>
#include <xmemory>
#include <memory>
#include <stdint.h>
#include <vector>
#include "Setting.h"
#include <stdlib.h>
#include "shared/CallbackSlot.h"
#include "shared/CopyableBlock.h"
#include "shared/SettingLifetime.h"

// @f4 0x1425d7690  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_72b2a867 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_72b2a867...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda72b2a867FuncImpl
{
    virtual Lambda72b2a867FuncImpl* _Copy(void* where) = 0;
    virtual Lambda72b2a867FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda72b2a867FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda72b2a867FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_72b2a867

// @f4 0x1425d76f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_7f629fda {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_7f629fda...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda7f629fdaFuncImpl
{
    virtual Lambda7f629fdaFuncImpl* _Copy(void* where) = 0;
    virtual Lambda7f629fdaFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda7f629fdaFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda7f629fdaFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_7f629fda

// @f4 0x1425d7750  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_95f5adb3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_95f5adb3...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda95f5adb3FuncImpl
{
    virtual Lambda95f5adb3FuncImpl* _Copy(void* where) = 0;
    virtual Lambda95f5adb3FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda95f5adb3FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda95f5adb3FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_95f5adb3

// @f4 0x1425d77b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_a48f425a {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a48f425a...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdaa48f425aFuncImpl
{
    virtual Lambdaa48f425aFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa48f425aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa48f425aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa48f425aFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_a48f425a

// @f4 0x1425d7810  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_a4dff8ae {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a4dff8ae...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdaa4dff8aeFuncImpl
{
    virtual Lambdaa4dff8aeFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa4dff8aeFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa4dff8aeFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa4dff8aeFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_a4dff8ae

// @f4 0x1425d7870  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_a9ebd384 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a9ebd384...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdaa9ebd384FuncImpl
{
    virtual Lambdaa9ebd384FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa9ebd384FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa9ebd384FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa9ebd384FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_a9ebd384

// @f4 0x1425d78d0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ac270bf7 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ac270bf7...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdaac270bf7FuncImpl
{
    virtual Lambdaac270bf7FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaac270bf7FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaac270bf7FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaac270bf7FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ac270bf7

// @f4 0x1425d7930  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_d0a2a575 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d0a2a575...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdad0a2a575FuncImpl
{
    virtual Lambdad0a2a575FuncImpl* _Copy(void* where) = 0;
    virtual Lambdad0a2a575FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad0a2a575FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdad0a2a575FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_d0a2a575

// @f4 0x1425d7990  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_e3889e3f {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_e3889e3f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdae3889e3fFuncImpl
{
    virtual Lambdae3889e3fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdae3889e3fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdae3889e3fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdae3889e3fFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_e3889e3f

// @f4 0x1425d79f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_f0b55f18 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f0b55f18...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdaf0b55f18FuncImpl
{
    virtual Lambdaf0b55f18FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf0b55f18FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf0b55f18FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaf0b55f18FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_f0b55f18

// @f4 0x1425d7a50  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_fe01bf3e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fe01bf3e...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdafe01bf3eFuncImpl
{
    virtual Lambdafe01bf3eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdafe01bf3eFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafe01bf3eFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdafe01bf3eFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_fe01bf3e

// @f4 0x1425d7ab0  VC/functional:239
struct Captures {
    void* vtable;
    int* result;
    void* target;
};

void BSPlatform_BSCreation_operator_assign(void* target, void* value);

// Stores the result code; on success (0) also hands the value to the captured target (BSPlatform_BSCreation_operator_assign).
void std_Func_impl_Do_call_lambda_0334f482(Captures* captures, const int* code, void* unused, void* value)
{
    int result = *code;
    *captures->result = result;
    if (result == 0) {
        BSPlatform_BSCreation_operator_assign(captures->target, value);
    }
}

// @f4 0x1425d7ad0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_07bd1a2a {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* unknown008;
};

void std_Func_impl_Do_call_lambda_07bd1a2a(Object* object, const uint32_t& _V0)
{
    *object->unknown008 = _V0;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_07bd1a2a

// @f4 0x1425d7ae0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_0bac696f {
struct Object
{
    void std_Func_impl_Do_call_lambda_0bac696f(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_lambda_0bac696f(const uint32_t& _V0) const
{
    *target = _V0;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_0bac696f

// @f4 0x1425d7af0  VC/functional:239
void BSCreationClubManager_lambda_0fb5607c_operator_call(void* self, int value, void* ptr);

void std_Func_impl_Do_call_lambda_0fb5607c(void* self, int* _V0, void** _V1)
{
    BSCreationClubManager_lambda_0fb5607c_operator_call((char*)self + 8, *_V0, *_V1);
}

// @f4 0x1425d7b00  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_19d063ef {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_BSCreation(void* context, void* data);

void std_Func_impl_Do_call_lambda_19d063ef(Object* object, const uint32_t& _V0, uint32_t _V1, void* _V2)
{
    uint32_t current = _V0;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_BSCreation(_V2, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_19d063ef

// @f4 0x1425d7b20  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_4af6dde3 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_BSCreation(void* context, void* data);

void std_Func_impl_Do_call_lambda_4af6dde3(Object* object, const uint32_t& _V0, uint32_t _V1, void* _V2)
{
    uint32_t current = _V0;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_BSCreation(_V2, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_4af6dde3

// @f4 0x1425d7b40  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_5168267b {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_BSCreation(void* context, void* data);

void std_Func_impl_Do_call_lambda_5168267b(Object* object, const uint32_t& _V0, uint32_t _V1, void* _V2)
{
    uint32_t current = _V0;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_BSCreation(_V2, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_5168267b

// @f4 0x1425d7b60  VC/functional:239
struct std_Func_impl_Do_call_lambda_5e1d7808_Target;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(std_Func_impl_Do_call_lambda_5e1d7808_Target* target, void* value, void* extra);

// Reasoned: stores the result code; on success (0) forwards the value to the target (0x10).
struct std_Func_impl_Do_call_lambda_5e1d7808_Object
{
    void std_Func_impl_Do_call_lambda_5e1d7808(const int32_t* result, void* unused, void* const* value);

    uint64_t              unk00;
    int32_t*              out;    // 0x08
    std_Func_impl_Do_call_lambda_5e1d7808_Target* target; // 0x10
};

void std_Func_impl_Do_call_lambda_5e1d7808_Object::std_Func_impl_Do_call_lambda_5e1d7808(const int32_t* result, void* unused, void* const* value)
{
    void* v = *value;
    int32_t r = *result;
    *out = r;
    if (r == 0)
        BSStringT_char_1_DynamicMemoryManagementPol_Set(target, v, NULL);
}

// @f4 0x1425d7b90  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_686312c7 {
struct Object
{
    void std_Func_impl_Do_call_lambda_686312c7(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_lambda_686312c7(const uint32_t& _V0) const
{
    *target = _V0;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_686312c7

// @f4 0x1425d7ba0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_72b2a867 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_BSCreation(void* context, void* data);

void std_Func_impl_Do_call_lambda_72b2a867(Object* object, const uint32_t& _V0, uint32_t _V1, void* _V2)
{
    uint32_t current = _V0;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_BSCreation(_V2, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_72b2a867

// @f4 0x1425d7bc0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_7f629fda {
struct Object
{
    void std_Func_impl_Do_call_lambda_7f629fda(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_lambda_7f629fda(const uint32_t& _V0) const
{
    *target = _V0;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_7f629fda

// @f4 0x1425d7bd0  VC/functional:239
void std_Func_impl_Do_call_lambda_95f5adb3(void *object, const uint32_t *source) {
  char *bytes = static_cast<char *>(object);
  uint32_t *destination = *reinterpret_cast<uint32_t **>(bytes + 8);
  *destination = *source;
}

// @f4 0x1425d7be0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_a48f425a {
struct Object
{
    void std_Func_impl_Do_call_lambda_a48f425a(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_lambda_a48f425a(const uint32_t& _V0) const
{
    *target = _V0;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_a48f425a

// @f4 0x1425d7bf0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_a4dff8ae {
struct Object
{
    void std_Func_impl_Do_call_lambda_a4dff8ae(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_lambda_a4dff8ae(const uint32_t& _V0) const
{
    *target = _V0;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_a4dff8ae

// @f4 0x1425d7c00  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_a9ebd384 {
struct Object
{
    void std_Func_impl_Do_call_lambda_a9ebd384(const uint32_t& value) const;

    uint8_t unk00[0x8];
    uint32_t* target; // 0x08
};

// Stores the value through the pointer.
void Object::std_Func_impl_Do_call_lambda_a9ebd384(const uint32_t& _V0) const
{
    *target = _V0;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_a9ebd384

// @f4 0x1425d7c10  VC/functional:239
struct Context {
    void* unk00;
    int32_t* result;
    void* target;
};

void BSTArray_CopyTo_BSStringT(void* owner, void* target);

// Stores the result and, when it is zero, hands the target on to the owner.
void std_Func_impl_Do_call_lambda_ac270bf7(Context* context, const int32_t* result, void* unused, void* owner)
{
    int32_t value = *result;
    *context->result = value;
    if (value == 0)
        BSTArray_CopyTo_BSStringT(owner, context->target);
}

// @f4 0x1425d7c30  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_d0a2a575 {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_BSCreation(void* context, void* data);

void std_Func_impl_Do_call_lambda_d0a2a575(Object* object, const uint32_t& _V0, uint32_t _V1, void* _V2)
{
    uint32_t current = _V0;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_BSCreation(_V2, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_d0a2a575

// @f4 0x1425d7c50  VC/functional:239
// Virtual slot 2 (call) of a std::function holding a lambda that records a BNet result through its first capture
// and, on success, the reported value through its second.

struct ResultLambda
{
	void operator()(int32_t a_result, uint64_t, int32_t a_value) const
	{
		*resultOut = a_result;
		if (a_result == 0)
			*valueOut = a_value;
	}

	int32_t* resultOut;  // 00
	int32_t* valueOut;   // 08
};

struct ResultCallback
{
	virtual void Unk00();

	void std_Func_impl_Do_call_lambda_e3889e3f(const int32_t& a_result, const uint64_t& a_unused, const int32_t& a_value);

	ResultLambda callable;  // 08
};

void ResultCallback::std_Func_impl_Do_call_lambda_e3889e3f(const int32_t& a_result, const uint64_t& a_unused, const int32_t& a_value)
{
	callable(a_result, a_unused, a_value);
}

// @f4 0x1425d7c70  VC/functional:239
void BSCreationClubManager_lambda_f0b55f18_operator_call(void* self, int value, void* ptr);

void std_Func_impl_Do_call_lambda_f0b55f18(void* self, int* _V0, void** _V1)
{
    BSCreationClubManager_lambda_f0b55f18_operator_call((char*)self + 8, *_V0, *_V1);
}

// @f4 0x1425d7c80  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_fe01bf3e {
struct Object
{
    uint8_t unknown000[8];
    uint32_t* valuePointer;
    void* unknown010;
};

void BSTArray_CopyTo_uint(void* context, void* data);

void std_Func_impl_Do_call_lambda_fe01bf3e(Object* object, const uint32_t& _V0, uint32_t _V1, void* _V2)
{
    uint32_t current = _V0;
    *object->valuePointer = current;
    if (current == 0)
        BSTArray_CopyTo_uint(_V2, object->unknown010);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_fe01bf3e

// @f4 0x1425d7ca0  VC/functional:516
namespace ns_std_Func_class_Empty_uint {
class NiRefObject {
public:
    bool std_Func_class_Empty_uint();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_uint()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_uint

// @f4 0x1425d7cb0  VC/functional:516
namespace ns_std_Func_class_Empty_BSTArray_BSCreation {
class NiRefObject {
public:
    bool std_Func_class_Empty_BSTArray_BSCreation();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_BSTArray_BSCreation()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSTArray_BSCreation

// @f4 0x1425d7cc0  VC/functional:516
namespace ns_std_Func_class_Empty_BSPlatform_BSCreation {
class NiRefObject {
public:
    bool std_Func_class_Empty_BSPlatform_BSCreation();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_BSPlatform_BSCreation()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSPlatform_BSCreation

// @f4 0x1425d7cd0  VC/functional:516
namespace ns_std_Func_class_Empty_int {
class NiRefObject {
public:
    bool std_Func_class_Empty_int();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_int()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_int

// @f4 0x1425d7ce0  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager {
struct Holder;

Holder *std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager(Holder *self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager

// @f4 0x1425d7cf0  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager_2 {
struct Holder;

Holder *std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager_2(Holder *self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_0334f482_0_Get_BSCreationClubManager_2

// @f4 0x1425d7d00  VC/xrefwrap:326
void* std_Callable_base_lambda_07bd1a2a_0_Get_BSCreationClubManager(void* value)
{
    return value;
}

// @f4 0x1425d7d10  VC/xrefwrap:321
void* std_Callable_base_lambda_07bd1a2a_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7d20  VC/xrefwrap:326
void* std_Callable_base_lambda_0bac696f_0_Get_BSCreationClubManager(void* value)
{
    return value;
}

// @f4 0x1425d7d30  VC/xrefwrap:321
// Returns its argument unchanged.
void* std_Callable_base_lambda_0bac696f_0_Get_BSCreationClubManager_2(void* object)
{
    return object;
}

// @f4 0x1425d7d40  VC/xrefwrap:326
void* std_Callable_base_lambda_0fb5607c_0_Get_BSCreationClubManager(void* value)
{
    return value;
}

// @f4 0x1425d7d50  VC/xrefwrap:321
void* std_Callable_base_lambda_0fb5607c_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7d60  VC/xrefwrap:326
// Returns its argument unchanged.
void* std_Callable_base_lambda_19d063ef_0_Get_BSCreationClubManager(void* object)
{
    return object;
}

// @f4 0x1425d7d70  VC/xrefwrap:321
void* std_Callable_base_lambda_19d063ef_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7d80  VC/xrefwrap:326
void* std_Callable_base_lambda_4af6dde3_0_Get_BSCreationClubManager(void* value)
{
    return value;
}

// @f4 0x1425d7d90  VC/xrefwrap:321
// Returns the pointer it is given (an identity accessor).
void* std_Callable_base_lambda_4af6dde3_0_Get_BSCreationClubManager_2(void* object)
{
    return object;
}

// @f4 0x1425d7da0  VC/xrefwrap:326
void* std_Callable_base_lambda_5168267b_0_Get_BSCreationClubManager(void* value)
{
    return value;
}

// @f4 0x1425d7db0  VC/xrefwrap:321
// Returns its argument unchanged.
void* std_Callable_base_lambda_5168267b_0_Get_BSCreationClubManager_2(void* object)
{
    return object;
}

// @f4 0x1425d7dc0  VC/xrefwrap:326
namespace ns_std_Callable_base_lambda_5e1d7808_0_Get_BSCreationClubManager {
struct Holder;

// Returns the object pointer unchanged.
Holder* std_Callable_base_lambda_5e1d7808_0_Get_BSCreationClubManager(Holder* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_5e1d7808_0_Get_BSCreationClubManager

// @f4 0x1425d7dd0  VC/xrefwrap:321
void* std_Callable_base_lambda_5e1d7808_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7de0  VC/xrefwrap:326
void* std_Callable_base_lambda_686312c7_0_Get_BSCreationClubManager(void* value)
{
    return value;
}

// @f4 0x1425d7df0  VC/xrefwrap:321
void* std_Callable_base_lambda_686312c7_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7e00  VC/xrefwrap:326
// Returns its argument unchanged.
void* std_Callable_base_lambda_72b2a867_0_Get_BSCreationClubManager(void* object)
{
    return object;
}

// @f4 0x1425d7e10  VC/xrefwrap:321
void* std_Callable_base_lambda_72b2a867_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7e20  VC/xrefwrap:326
// src: reasoned name unavailable; returns its argument unchanged
void* std_Callable_base_lambda_7f629fda_0_Get_BSCreationClubManager(void* object)
{
    return object;
}

// @f4 0x1425d7e30  VC/xrefwrap:321
void* std_Callable_base_lambda_7f629fda_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7e40  VC/xrefwrap:326
// Returns its argument unchanged.
void* std_Callable_base_lambda_95f5adb3_0_Get_BSCreationClubManager(void* object)
{
    return object;
}

// @f4 0x1425d7e50  VC/xrefwrap:321
void* std_Callable_base_lambda_95f5adb3_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7e60  VC/xrefwrap:326
// Returns the pointer it is handed, unchanged: an identity accessor.  src: reasoned name
void* IdentityPointer(void* object)
{
    return object;
}

// @f4 0x1425d7e70  VC/xrefwrap:321
void* std_Callable_base_lambda_a48f425a_0_Get(void* value)
{
    return value;
}

// @f4 0x1425d7e80  VC/xrefwrap:326
void* std_Callable_base_lambda_a4dff8ae_0_Get_BSCreationClubManager(void* value)
{
    return value;
}

// @f4 0x1425d7e90  VC/xrefwrap:321
// Returns its argument unchanged.
void* std_Callable_base_lambda_a4dff8ae_0_Get_BSCreationClubManager_2(void* object)
{
    return object;
}

// @f4 0x1425d7ea0  VC/xrefwrap:326
void* std_Callable_base_lambda_a9ebd384_0_Get_BSCreationClubManager(void* value)
{
    return value;
}

// @f4 0x1425d7eb0  VC/xrefwrap:321
void* std_Callable_base_lambda_a9ebd384_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7ec0  VC/xrefwrap:326
void* std_Callable_base_lambda_ac270bf7_0_Get_BSCreationClubManager(void* value)
{
    return value;
}

// @f4 0x1425d7ed0  VC/xrefwrap:321
// Returns its argument unchanged.
void* std_Callable_base_lambda_ac270bf7_0_Get_BSCreationClubManager_2(void* object)
{
    return object;
}

// @f4 0x1425d7ee0  VC/xrefwrap:326
void* std_Callable_base_lambda_d0a2a575_0_Get_BSCreationClubManager(void* value)
{
    return value;
}

// @f4 0x1425d7ef0  VC/xrefwrap:321
void* std_Callable_base_lambda_d0a2a575_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7f00  VC/xrefwrap:326
// Returns its argument unchanged.
void* std_Callable_base_lambda_e3889e3f_0_Get_BSCreationClubManager(void* object)
{
    return object;
}

// @f4 0x1425d7f10  VC/xrefwrap:321
void* std_Callable_base_lambda_e3889e3f_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7f20  VC/xrefwrap:326
void* std_Callable_base_lambda_f0b55f18_0_Get_BSCreationClubManager(void* value)
{
    return value;
}

// @f4 0x1425d7f30  VC/xrefwrap:321
void* std_Callable_base_lambda_f0b55f18_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7f40  VC/xrefwrap:326
// Returns its argument unchanged.
void* std_Callable_base_lambda_fe01bf3e_0_Get_BSCreationClubManager(void* object)
{
    return object;
}

// @f4 0x1425d7f50  VC/xrefwrap:321
void* std_Callable_base_lambda_fe01bf3e_0_Get_BSCreationClubManager_2(void* value)
{
    return value;
}

// @f4 0x1425d7f60  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_0334f482 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_0334f482(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_0334f482

// @f4 0x1425d7f70  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_07bd1a2a {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_07bd1a2a(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_07bd1a2a

// @f4 0x1425d7f80  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_0bac696f {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_0bac696f(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_0bac696f

// @f4 0x1425d7f90  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_0fb5607c {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_0fb5607c(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_0fb5607c

// @f4 0x1425d7fa0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_19d063ef {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_19d063ef(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_19d063ef

// @f4 0x1425d7fb0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_4af6dde3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_4af6dde3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_4af6dde3

// @f4 0x1425d7fc0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_5168267b {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_5168267b(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_5168267b

// @f4 0x1425d7fd0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_5e1d7808 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_5e1d7808(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_5e1d7808

// @f4 0x1425d7fe0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_686312c7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_686312c7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_686312c7

// @f4 0x1425d7ff0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_72b2a867 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_72b2a867(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_72b2a867

// @f4 0x1425d8000  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_7f629fda {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_7f629fda(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_7f629fda

// @f4 0x1425d8010  VC/functional:239
// std::_Func_impl holding a BSPlatform::BNetResult(uint64_t) completion lambda.
class BNetResultCallbackImpl_95f5adb3 {
public:
    const void* _Get() const;

    const void* const* vtable; // 00
    void* callable;            // 08 (the stored lambda)
};

// src: RTTI std::_Func_impl<...BNetResult...>::_Get (virtual slot 6): address of the stored callable
const void* BNetResultCallbackImpl_95f5adb3::_Get() const
{
    return &callable;
}

// @f4 0x1425d8020  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_a48f425a {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_a48f425a(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_a48f425a

// @f4 0x1425d8030  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_a4dff8ae {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_a4dff8ae(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_a4dff8ae

// @f4 0x1425d8040  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_a9ebd384 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_a9ebd384(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_a9ebd384

// @f4 0x1425d8050  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ac270bf7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ac270bf7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ac270bf7

// @f4 0x1425d8060  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_d0a2a575 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_d0a2a575(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_d0a2a575

// @f4 0x1425d8070  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_e3889e3f {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_e3889e3f(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_e3889e3f

// @f4 0x1425d8080  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_f0b55f18 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_f0b55f18(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_f0b55f18

// @f4 0x1425d8090  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_fe01bf3e {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_fe01bf3e(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_fe01bf3e

// @f4 0x1425d80a0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_0334f482 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_0334f482;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_0334f482(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_0334f482(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_0334f482;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_0334f482

// @f4 0x1425d8120  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_07bd1a2a {
extern char std_Func_impl_vftable_lambda_07bd1a2a;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_07bd1a2a(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_07bd1a2a;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_07bd1a2a

// @f4 0x1425d8190  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_0bac696f {
extern char std_Func_impl_vftable_lambda_0bac696f;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_0bac696f(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_0bac696f;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_0bac696f

// @f4 0x1425d8200  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_0fb5607c {
// src: PC_PDB_2019 0x1425d8200

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool aligned);   // 0x141b0efd0
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return (MemoryManager*)MemoryManager_Instance_cbuffer;
    }

protected:
    static void UpdateInitState(char* manager, unsigned int* state);                 // 0x141b0f450
};

namespace std {
__declspec(dllimport, noreturn) void _Xbad_alloc();
}

// std::function storage as VC2012 lays it out: the local space, then the pointer to the implementation.
struct FuncBase {
    virtual FuncBase* Copy(void* where) = 0;
    virtual void Delete(bool deallocate) = 0;
};

struct FunctionBase {
    FunctionBase() {}
    ~FunctionBase()
    {
        if (impl != 0) {
            impl->Delete(!Local());
            impl = 0;
        }
    }

    void Set(FuncBase* value)
    {
        impl = value;
    }
    bool Local() const
    {
        return impl == (void*)&space;
    }
    void Reset(const FunctionBase& right)
    {
        if (right.impl == 0)
            Set(0);
        else if (right.Local())
            Set(right.impl->Copy((void*)&space));
        else
            Set(right.impl->Copy(0));
    }

    void* space[3];
    FuncBase* impl;
};

struct Function : FunctionBase {
    Function(const Function& right)
    {
        Reset(right);
    }
};

struct Lambda {
    Function next;
    unsigned __int64 value;
};


struct Callable {
    Lambda callee;
};

struct Allocator {
    void* allocate(unsigned __int64 count)
    {
        void* ptr = MemoryManager::GetInstance()->Allocate(count * 0x38, 0, false);
        if (ptr == 0)
            std::_Xbad_alloc();
        return ptr;
    }
};

struct ImplBase {
    ImplBase() {}
    virtual ~ImplBase();
};

struct FuncImpl : ImplBase {
    FuncImpl(Callable&& value, const Allocator& al = Allocator()) : callee(value), alloc(al) {}

    virtual ~FuncImpl();

    Callable callee;
    Allocator alloc;
};

void* std_Func_impl_Move_lambda_0fb5607c(FuncImpl* self, void* _Where)
{
    if (_Where == 0)
        _Where = self->alloc.allocate(1);
    ::new (_Where) FuncImpl(static_cast<Callable&&>(self->callee));
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_0fb5607c

// @f4 0x1425d82c0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_19d063ef {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_19d063ef;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_19d063ef(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_19d063ef(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_19d063ef;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_19d063ef

// @f4 0x1425d8340  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_4af6dde3 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_4af6dde3;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_4af6dde3(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_4af6dde3(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_4af6dde3;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_4af6dde3

// @f4 0x1425d83c0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_5168267b {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_5168267b;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_5168267b(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_5168267b(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_5168267b;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_5168267b

// @f4 0x1425d8440  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_5e1d7808 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_5e1d7808;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_5e1d7808(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_5e1d7808(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_5e1d7808;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_5e1d7808

// @f4 0x1425d84c0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_686312c7 {
extern char std_Func_impl_vftable_lambda_686312c7;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_686312c7(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_686312c7;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_686312c7

// @f4 0x1425d8530  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_72b2a867 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_72b2a867;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_72b2a867(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_72b2a867(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_72b2a867;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_72b2a867

// @f4 0x1425d85b0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_7f629fda {
extern char std_Func_impl_vftable_lambda_7f629fda;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_7f629fda(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_7f629fda;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_7f629fda

// @f4 0x1425d8620  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_95f5adb3 {
extern char std_Func_impl_vftable_lambda_95f5adb3;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_95f5adb3(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_95f5adb3;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_95f5adb3

// @f4 0x1425d8690  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_a48f425a {
extern char std_Func_impl_vftable_lambda_a48f425a;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_a48f425a(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_a48f425a;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_a48f425a

// @f4 0x1425d8700  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_a4dff8ae {
extern char std_Func_impl_vftable_lambda_a4dff8ae;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_a4dff8ae(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_a4dff8ae;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_a4dff8ae

// @f4 0x1425d8770  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_a9ebd384 {
struct MemoryManager;
struct RequestContext;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_a9ebd384[];

void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);

struct CompletionCallable {
    const void* dispatch;
    RequestContext* context;
    size_t allocatorState;

    explicit CompletionCallable(const CompletionCallable& source)
        : dispatch(std_Func_impl_vftable_lambda_a9ebd384), context(source.context)
    {
    }
};

CompletionCallable* std_Func_impl_Move_lambda_a9ebd384(const CompletionCallable* source, void* _Where)
{
    if (!_Where) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        _Where = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CompletionCallable), 0, false);
        if (!_Where)
            std::_Xbad_alloc();
    }
    return new (_Where) CompletionCallable(*source);
}
}   // namespace ns_std_Func_impl_Move_lambda_a9ebd384

// @f4 0x1425d87e0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ac270bf7 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_ac270bf7;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_ac270bf7(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_ac270bf7(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_ac270bf7;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_ac270bf7

// @f4 0x1425d8860  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_d0a2a575 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_d0a2a575;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_d0a2a575(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_d0a2a575(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_d0a2a575;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_d0a2a575

// @f4 0x1425d88e0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_e3889e3f {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_e3889e3f;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_e3889e3f(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_e3889e3f(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_e3889e3f;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_e3889e3f

// @f4 0x1425d8a30  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_fe01bf3e {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_fe01bf3e;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_fe01bf3e(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_fe01bf3e(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_fe01bf3e;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_fe01bf3e

// @f4 0x1425d8ab0  VC/functional:516
namespace ns_std_Func_class_Resetm_uint {
class Impl
{
public:
    virtual void _Copy();
    virtual Impl* Copy(void* buffer);                 // slot 1 (0x08)
    virtual Impl* CopyHeap();
    virtual void Move(void* buffer);
    virtual void Destroy(bool freeMemory);                      // slot 4 (0x20)
};

struct Function
{
    char buffer[0x18];
    Impl* impl;       // 0x18

    void std_Func_class_Resetm_uint(Function* other);
};

void Function::std_Func_class_Resetm_uint(Function* _Right)
{
    if (!_Right->impl)
    {
        impl = 0;
    }
    else if (_Right->impl == (Impl*)_Right)
    {
        impl = _Right->impl->Copy(this);
        if (_Right->impl)
        {
            _Right->impl->Destroy(_Right->impl != (Impl*)_Right);
            _Right->impl = 0;
        }
    }
    else
    {
        impl = _Right->impl;
        _Right->impl = 0;
    }
}
}   // namespace ns_std_Func_class_Resetm_uint

// @f4 0x1425d8b30  VC/functional:516
namespace ns_std_Func_class_Resetm_BSTArray_BSCreation {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSTArray_BSCreation(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        Node* sc = _Right->child;
        if (sc) {
            sc->Destroy(sc != _Right);
            _Right->child = 0;
        }
        return;
    }
    dst->child = c;
    _Right->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSTArray_BSCreation

// @f4 0x1425d8bb0  VC/functional:516
namespace ns_std_Func_class_Resetm_BSPlatform_BSCreation {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_BSPlatform_BSCreation(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        Node* sc = _Right->child;
        if (sc) {
            sc->Destroy(sc != _Right);
            _Right->child = 0;
        }
        return;
    }
    dst->child = c;
    _Right->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_BSPlatform_BSCreation

// @f4 0x1425d8c30  VC/functional:516
namespace ns_std_Func_class_Resetm_int {
struct Node {
    virtual Node* U0();
    virtual Node* Clone(Node* parent);
    virtual void U10();
    virtual void U18();
    virtual void Destroy(bool freeSelf);
    uint64_t u8;
    uint64_t u10;
    Node* child;
};
void std_Func_class_Resetm_int(Node* dst, Node* _Right) {
    Node* c = _Right->child;
    if (!c) {
        dst->child = 0;
        return;
    }
    if (c == _Right) {
        dst->child = c->Clone(dst);
        Node* sc = _Right->child;
        if (sc) {
            sc->Destroy(sc != _Right);
            _Right->child = 0;
        }
        return;
    }
    dst->child = c;
    _Right->child = 0;
}
}   // namespace ns_std_Func_class_Resetm_int

// @f4 0x1425d8cb0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_0334f482_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_0334f482()
{
    return lambda_0334f482_RTTI_Type_Descriptor;
}

// @f4 0x1425d8cc0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_07bd1a2a_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_07bd1a2a()
{
    return lambda_07bd1a2a_RTTI_Type_Descriptor;
}

// @f4 0x1425d8cd0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_0bac696f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_0bac696f()
{
    return lambda_0bac696f_RTTI_Type_Descriptor;
}

// @f4 0x1425d8ce0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_0fb5607c_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_0fb5607c()
{
    return lambda_0fb5607c_RTTI_Type_Descriptor;
}

// @f4 0x1425d8cf0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_19d063ef_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_19d063ef()
{
    return lambda_19d063ef_RTTI_Type_Descriptor;
}

// @f4 0x1425d8d00  VC/functional:239
// src: reasoned name

extern unsigned char lambda_4af6dde3_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_4af6dde3()
{
    return lambda_4af6dde3_RTTI_Type_Descriptor;
}

// @f4 0x1425d8d10  VC/functional:239
// src: reasoned name

extern unsigned char lambda_5168267b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_5168267b()
{
    return lambda_5168267b_RTTI_Type_Descriptor;
}

// @f4 0x1425d8d20  VC/functional:239
// src: reasoned name

extern unsigned char lambda_5e1d7808_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_5e1d7808()
{
    return lambda_5e1d7808_RTTI_Type_Descriptor;
}

// @f4 0x1425d8d30  VC/functional:239
// src: reasoned name

extern unsigned char lambda_686312c7_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_686312c7()
{
    return lambda_686312c7_RTTI_Type_Descriptor;
}

// @f4 0x1425d8d40  VC/functional:239
// src: RTTI â€” type descriptor ??_R0?AV<lambda_72b2a86752ade662ef1830fca3318a49>@@@8
// std::_Func_impl::_Target_type(): hands back the stored callable's type descriptor.
extern "C" const char lambda_72b2a867_RTTI_Type_Descriptor;

const char* std_Func_impl_Target_type_lambda_72b2a867()
{
    return &lambda_72b2a867_RTTI_Type_Descriptor;
}

// @f4 0x1425d8d50  VC/functional:239
// src: reasoned name

extern unsigned char lambda_7f629fda_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_7f629fda()
{
    return lambda_7f629fda_RTTI_Type_Descriptor;
}

// @f4 0x1425d8d60  VC/functional:239
// src: reasoned name

extern unsigned char lambda_95f5adb3_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_95f5adb3()
{
    return lambda_95f5adb3_RTTI_Type_Descriptor;
}

// @f4 0x1425d8d70  VC/functional:239
// src: reasoned name

extern unsigned char lambda_a48f425a_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_a48f425a()
{
    return lambda_a48f425a_RTTI_Type_Descriptor;
}

// @f4 0x1425d8d80  VC/functional:239
// src: reasoned name

extern unsigned char lambda_a4dff8ae_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_a4dff8ae()
{
    return lambda_a4dff8ae_RTTI_Type_Descriptor;
}

// @f4 0x1425d8d90  VC/functional:239
// src: reasoned name

extern unsigned char lambda_a9ebd384_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_a9ebd384()
{
    return lambda_a9ebd384_RTTI_Type_Descriptor;
}

// @f4 0x1425d8da0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_ac270bf7_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_ac270bf7()
{
    return lambda_ac270bf7_RTTI_Type_Descriptor;
}

// @f4 0x1425d8db0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_d0a2a575_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_d0a2a575()
{
    return lambda_d0a2a575_RTTI_Type_Descriptor;
}

// @f4 0x1425d8dc0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_e3889e3f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_e3889e3f()
{
    return lambda_e3889e3f_RTTI_Type_Descriptor;
}

// @f4 0x1425d8dd0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_f0b55f18_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_f0b55f18()
{
    return lambda_f0b55f18_RTTI_Type_Descriptor;
}

// @f4 0x1425d8de0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_fe01bf3e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_fe01bf3e()
{
    return lambda_fe01bf3e_RTTI_Type_Descriptor;
}

// @f4 0x1425d8df0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_0334f482 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_lambda_0334f482(void* self, size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_lambda_0334f482

// @f4 0x1425d8e60  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_07bd1a2a {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_lambda_07bd1a2a

// @f4 0x1425d8ed0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_0bac696f {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_lambda_0bac696f

// @f4 0x1425d8f40  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_0fb5607c {
// std_allocator_allocate_lambda_0fb5607c: allocates room for a_count 56-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_0fb5607c(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_0fb5607c(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_0fb5607c

// @f4 0x1425d8fb0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_19d063ef {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_lambda_19d063ef(void* self, size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_lambda_19d063ef

// @f4 0x1425d9020  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_4af6dde3 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_lambda_4af6dde3(void* self, size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_lambda_4af6dde3

// @f4 0x1425d9090  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_5168267b {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Allocates storage for the given number of 32-byte elements; throws std::bad_alloc when too large or out of memory.
void* std_allocator_allocate_lambda_5168267b(void* unused, size_t _Count)
{
    void* result = 0;
    if (_Count) {
        if (_Count <= 0x7ffffffffffffff) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * 32, 0, 0);
        }
        if (!result) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace ns_std_allocator_allocate_lambda_5168267b

// @f4 0x1425d9100  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_5e1d7808 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_lambda_5e1d7808(void* self, size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_lambda_5e1d7808

// @f4 0x1425d9170  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_686312c7 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_lambda_686312c7

// @f4 0x1425d91e0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_72b2a867 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_lambda_72b2a867(void* self, size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_lambda_72b2a867

// @f4 0x1425d9250  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_7f629fda {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_lambda_7f629fda

// @f4 0x1425d92c0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_95f5adb3 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_lambda_95f5adb3

// @f4 0x1425d9330  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_a48f425a {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_lambda_a48f425a

// @f4 0x1425d93a0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_a4dff8ae {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_lambda_a4dff8ae

// @f4 0x1425d9410  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_a9ebd384 {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_lambda_a9ebd384

// @f4 0x1425d9480  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_ac270bf7 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_lambda_ac270bf7(void* self, size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_lambda_ac270bf7

// @f4 0x1425d94f0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_d0a2a575 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_lambda_d0a2a575(void* self, size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_lambda_d0a2a575

// @f4 0x1425d9560  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_e3889e3f {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);
static inline void* Alloc32(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(n * 32, 0, false);
}
void* std_allocator_allocate_lambda_e3889e3f(void* self, size_t _Count) {
    void* ptr = 0;
    if (_Count) {
        if (_Count > 0x7ffffffffffffffULL || (ptr = Alloc32(_Count)) == 0) {
            std::_Xbad_alloc();
        }
    }
    return ptr;
}
}   // namespace ns_std_allocator_allocate_lambda_e3889e3f

// @f4 0x1425d95d0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_f0b55f18 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Returns the memory manager, setting it up first if needed.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

// A 0x38-byte element kept in a standard container.
struct Element
{
    uint8_t data[0x38];
};

// Standard-library allocator backed by the game heap.
struct GameHeapAllocator
{
    Element* std_allocator_allocate_lambda_f0b55f18(size_t count);
};

// allocate: room for count elements; throws bad_alloc on overflow or when the heap is exhausted.
Element* GameHeapAllocator::std_allocator_allocate_lambda_f0b55f18(size_t _Count)
{
    void* memory = 0;
    if (_Count != 0 && ((size_t)-1 / sizeof(Element) < _Count ||
                       (memory = MemoryManager_Allocate(GetMemoryManager(), _Count * sizeof(Element), 0, false)) == 0))
        std::_Xbad_alloc();
    return static_cast<Element*>(memory);
}
}   // namespace ns_std_allocator_allocate_lambda_f0b55f18

// @f4 0x1425d9640  VC/xmemory0:590
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void* MemoryManager_Allocate(void* allocator, size_t size, unsigned int alignment, bool aligned);

// src: REASONED allocates storage for fixed-size elements and throws on failure.
void* AllocateElements32(void*, size_t count) {
    const size_t elementSize = 32;
    void* storage = nullptr;
    if (count != 0) {
        if (count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            storage = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
        }
        if (!storage) {
            std::_Xbad_alloc();
        }
    }
    return storage;
}

// @f4 0x1425d9710  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_0334f482 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_0334f482(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_0334f482

// @f4 0x1425d9750  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_07bd1a2a {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_07bd1a2a(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_07bd1a2a

// @f4 0x1425d9790  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_0bac696f {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_0bac696f(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_0bac696f

// @f4 0x1425d97d0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_0fb5607c {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_0fb5607c(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_0fb5607c

// @f4 0x1425d9810  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_19d063ef {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_19d063ef(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_19d063ef

// @f4 0x1425d9850  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_4af6dde3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_4af6dde3(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_4af6dde3

// @f4 0x1425d9890  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_5168267b {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_5168267b(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_5168267b

// @f4 0x1425d98d0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_5e1d7808 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_5e1d7808(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_5e1d7808

// @f4 0x1425d9910  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_686312c7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_686312c7(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_686312c7

// @f4 0x1425d9950  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_72b2a867 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_72b2a867(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_72b2a867

// @f4 0x1425d9990  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_7f629fda {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_7f629fda(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_7f629fda

// @f4 0x1425d99d0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_95f5adb3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_95f5adb3(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_95f5adb3

// @f4 0x1425d9a10  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_a48f425a {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_a48f425a(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_a48f425a

// @f4 0x1425d9a50  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_a4dff8ae {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_a4dff8ae(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_a4dff8ae

// @f4 0x1425d9a90  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_a9ebd384 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_a9ebd384(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_a9ebd384

// @f4 0x1425d9ad0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_ac270bf7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_ac270bf7(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_ac270bf7

// @f4 0x1425d9b10  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_d0a2a575 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_d0a2a575(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_d0a2a575

// @f4 0x1425d9b50  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_e3889e3f {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_e3889e3f(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_e3889e3f

// @f4 0x1425d9b90  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_f0b55f18 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_f0b55f18(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_f0b55f18

// @f4 0x1425d9bd0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_fe01bf3e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_fe01bf3e(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_fe01bf3e

// @f4 0x1425d9c50  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_VCCS_Wallet_Balance_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d9c90  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_VCCS_Catalog_Item_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d9cd0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_VCCS_Wallet_PurchaseResult_HttpResponseInfo(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d9d10  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_bnet_std_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d9d50  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_UgcContent_25_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d9d90  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_VCCS_Wallet_Balance_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d9dd0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
void bnet_UniquePtr_reset_VCCS_Catalog_Item_BSCreationClubManager(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}

// @f4 0x1425d9e10  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void bnet_UniquePtr_reset_VCCS_Wallet_PurchaseResult_BSCreationClubManager(CleanupObject* object)
{
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}

// @f4 0x1425d9e50  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_UgcContent_BSCreationClubManager {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_UgcContent_BSCreationClubManager(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_UgcContent_BSCreationClubManager

// @f4 0x1425d9e90  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_UgcCreationResult_BSCreationClubManager {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_UgcCreationResult_BSCreationClubManager(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_UgcCreationResult_BSCreationClubManager

// @f4 0x1425d9ed0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_UgcListCategoriesResult_BSCreationClubManager {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_UgcListCategoriesResult_BSCreationClubManager(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_UgcListCategoriesResult_BSCreationClubManager

// @f4 0x1425d9f10  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_reset_UgcPagedContentListResult_BSCreationClubManager {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_UgcPagedContentListResult_BSCreationClubManager(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_reset_UgcPagedContentListResult_BSCreationClubManager

// @f4 0x1425d9f50  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_Balance_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Wallet_Balance_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_Balance_reset

// @f4 0x1425d9f90  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_Item_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Catalog_Item_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Catalog_Item_reset

// @f4 0x1425d9fd0  sdk/bethesdanet/bnet-sdk-cpp/include/UniquePtr.h:196
namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_reset {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace ns_bnet_UniquePtr_bnet_VCCS_Wallet_PurchaseResult_reset

// @f4 0x142b42d30  bscore/bscoremath.h:46
namespace ns_init_DEG_10_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_41200000;
extern float DEG_10_BSCreationClubManager;

void init_DEG_10_BSCreationClubManager()
{
	DEG_10_BSCreationClubManager = real_41200000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_10_BSCreationClubManager

// @f4 0x142b42d50  bscore/bscoremath.h:53
namespace ns_init_DEG_120_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_42f00000;
extern float DEG_120_BSCreationClubManager;

void init_DEG_120_BSCreationClubManager()
{
	DEG_120_BSCreationClubManager = real_42f00000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_120_BSCreationClubManager

// @f4 0x142b42d70  bscore/bscoremath.h:54
namespace ns_init_DEG_135_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_43070000;
extern float DEG_135_BSCreationClubManager;

void init_DEG_135_BSCreationClubManager()
{
	DEG_135_BSCreationClubManager = real_43070000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_135_BSCreationClubManager

// @f4 0x142b42d90  bscore/bscoremath.h:55
namespace ns_init_DEG_150_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_43160000;
extern float DEG_150_BSCreationClubManager;

void init_DEG_150_BSCreationClubManager()
{
	DEG_150_BSCreationClubManager = real_43160000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_150_BSCreationClubManager

// @f4 0x142b42db0  bscore/bscoremath.h:47
extern float DEG_1_BSCreationClubManager;
extern float real_41700000;
extern float DEG_15_BSCreationClubManager;

void init_DEG_15_BSCreationClubManager()
{
	DEG_15_BSCreationClubManager = real_41700000 * DEG_1_BSCreationClubManager;
}

// @f4 0x142b42dd0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_43340000;
extern float DEG_180_BSCreationClubManager;

void init_DEG_180_BSCreationClubManager()
{
	DEG_180_BSCreationClubManager = real_43340000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_180_BSCreationClubManager

// @f4 0x142b42df0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSCreationClubManager {
extern float DEG_TO_RAD_BSCreationClubManager;
extern float DEG_1_BSCreationClubManager;

void init_DEG_1_BSCreationClubManager()
{
    DEG_1_BSCreationClubManager = DEG_TO_RAD_BSCreationClubManager;
}
}   // namespace ns_init_DEG_1_BSCreationClubManager

// @f4 0x142b42e10  bscore/bscoremath.h:57
namespace ns_init_DEG_270_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float DEG_270_BSCreationClubManager;

// Dynamic initializer: derives the scaled value from its base (times 270).
void init_DEG_270_BSCreationClubManager()
{
    DEG_270_BSCreationClubManager = DEG_1_BSCreationClubManager * 270.0f;
}
}   // namespace ns_init_DEG_270_BSCreationClubManager

// @f4 0x142b42e30  bscore/bscoremath.h:48
namespace ns_init_DEG_30_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_41f00000;
extern float DEG_30_BSCreationClubManager;

void init_DEG_30_BSCreationClubManager()
{
	DEG_30_BSCreationClubManager = real_41f00000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_30_BSCreationClubManager

// @f4 0x142b42e50  bscore/bscoremath.h:58
namespace ns_init_DEG_360_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_43b40000;
extern float DEG_360_BSCreationClubManager;

void init_DEG_360_BSCreationClubManager()
{
	DEG_360_BSCreationClubManager = real_43b40000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_360_BSCreationClubManager

// @f4 0x142b42e70  bscore/bscoremath.h:49
namespace ns_init_DEG_45_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_42340000;
extern float DEG_45_BSCreationClubManager;

void init_DEG_45_BSCreationClubManager()
{
	DEG_45_BSCreationClubManager = real_42340000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_45_BSCreationClubManager

// @f4 0x142b42e90  bscore/bscoremath.h:45
namespace ns_init_DEG_5_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_40a00000;
extern float DEG_5_BSCreationClubManager;

void init_DEG_5_BSCreationClubManager()
{
	DEG_5_BSCreationClubManager = real_40a00000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_5_BSCreationClubManager

// @f4 0x142b42eb0  bscore/bscoremath.h:50
namespace ns_init_DEG_60_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_42700000;
extern float DEG_60_BSCreationClubManager;

void init_DEG_60_BSCreationClubManager()
{
	DEG_60_BSCreationClubManager = real_42700000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_60_BSCreationClubManager

// @f4 0x142b42ed0  bscore/bscoremath.h:51
namespace ns_init_DEG_75_BSCreationClubManager {
// dynamic initializer for 'DEG_75' // src: PDB 1.10.155
extern float DEG_1_BSCreationClubManager;
extern float DEG_75_BSCreationClubManager;

void init_DEG_75_BSCreationClubManager()
{
    DEG_75_BSCreationClubManager = DEG_1_BSCreationClubManager * 75.0f;
}
}   // namespace ns_init_DEG_75_BSCreationClubManager

// @f4 0x142b42ef0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSCreationClubManager {
extern float DEG_1_BSCreationClubManager;
extern float real_42b40000;
extern float DEG_90_BSCreationClubManager;

void init_DEG_90_BSCreationClubManager()
{
	DEG_90_BSCreationClubManager = real_42b40000 * DEG_1_BSCreationClubManager;
}
}   // namespace ns_init_DEG_90_BSCreationClubManager

// @f4 0x142b42f10  bsplatform/BSCreationClubManager.cpp:36
namespace ns_init_uiEditorNumSearchResults {
// src: placeholder name init_uiEditorNumSearchResults (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42f10)

extern SettingT<INISettingCollection> uiEditorNumSearchResults;
extern void atexit_uiEditorNumSearchResults();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&uiEditorNumSearchResults);
    }
};

int init_uiEditorNumSearchResults()
{
    reinterpret_cast<SettingInit &>(uiEditorNumSearchResults).SettingInit::SettingInit();
    return atexit(atexit_uiEditorNumSearchResults);
}
}   // namespace ns_init_uiEditorNumSearchResults

// @f4 0x142c04ba0
namespace ns_atexit_uiEditorNumSearchResults {
// `dynamic atexit destructor for 'uiEditorNumSearchResults'' (BSModsManager.cpp)
// src: PC_PDB_2019 0x142c04ba0
// The object (key "uiEditorNumSearchResults:Bethesda.net") is not in the shared symbol map yet, so it is referenced by address.
extern SettingT<INISettingCollection> uiEditorNumSearchResults;

void atexit_uiEditorNumSearchResults()
{
    uiEditorNumSearchResults.~SettingT<INISettingCollection>();
}
}   // namespace ns_atexit_uiEditorNumSearchResults
