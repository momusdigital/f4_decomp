// Functions of bsscript/BSScriptStruct in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include "shared/ScriptArrayCallbackFunction.h"
#include "shared/ThreadScrapAllocatorCopy.h"
#include "shared/StreamBuffer.h"

// @f4 0x14271b7e0  bsscript/BSScriptStruct.cpp:36
namespace ns_BSScript_Struct_dtor {
extern void BSScript_Variable_Cleanup(void* var);

namespace BSScript {

class StructTypeInfo {
public:
    virtual ~StructTypeInfo();

    volatile long refCount;
    void* name;
    void* containingObjType;
    BSTArrayHeapAllocator varAlloc;
    BSTArrayBase variables;
};

struct Variable {
    uint64_t type;
    uint64_t value;
};

// src: modding community
class Struct {
public:
    ~Struct();

    BSSpinLock structLock;
    uint32_t refCount;
    StructTypeInfo* type;
    bool constructed;
    bool valid;
    Variable variables[1];
};

// src: modding community
Struct::~Struct() {
    if (constructed) {
        uint32_t count = type->variables.size;
        for (uint32_t i = 0; i < count; ++i) {
            BSScript_Variable_Cleanup(&variables[i]);
        }
        constructed = false;
    }

    StructTypeInfo* t = type;
    if (t && _InterlockedDecrement(&t->refCount) == 0) {
        delete t;
    }
}

} // namespace BSScript
}   // namespace ns_BSScript_Struct_dtor

// @f4 0x14271baf0  bsscript/BSScriptStruct.cpp:125
namespace ns_BSScript_Struct_PreSave {
struct Stream;
struct TypeInfo;

// Serialization interface; slot 23 gives the stream the object writes through.
class IVMSaveLoadInterface
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void Function05();
    virtual void Function06();
    virtual void Function07();
    virtual void Function08();
    virtual void Function09();
    virtual void Function10();
    virtual void Function11();
    virtual void Function12();
    virtual void Function13();
    virtual void Function14();
    virtual void Function15();
    virtual void Function16();
    virtual void Function17();
    virtual void Function18();
    virtual void Function19();
    virtual void Function20();
    virtual void Function21();
    virtual void Function22();
    virtual Stream* GetStream();
};

// Type description: the number of value slots at 0x30.
struct TypeInfo
{
    uint8_t pad00[0x30];
    uint32_t slotCount;  // 0x30
};

// One 16-byte value slot.
struct Variable
{
    uint64_t data[2];
};

// Typed object: its type, a flag saying the slots are valid, and the slots inline.
struct TypedObject
{
    uint8_t pad00[0x10];
    TypeInfo* type;      // 0x10
    bool hasSlots;       // 0x18
    Variable slots[1];  // 0x20

    void BSScript_Struct_PreSave(IVMSaveLoadInterface* serializer);
};

void BSScript_Internal_WritableTypeTable_AddToTypeTable_StructTypeInfo(Stream* stream, TypeInfo** type, IVMSaveLoadInterface* serializer);
void BSScript_Variable_PreSave(Variable* slot, IVMSaveLoadInterface* serializer);

// Serializes the type, then every value slot when the object has them.
void TypedObject::BSScript_Struct_PreSave(IVMSaveLoadInterface* arSaveLoadInterface)
{
    BSScript_Internal_WritableTypeTable_AddToTypeTable_StructTypeInfo(arSaveLoadInterface->GetStream(), &type, arSaveLoadInterface);
    if (hasSlots)
    {
        uint32_t count = type->slotCount;
        for (uint32_t i = 0; i < count; ++i)
        {
            BSScript_Variable_PreSave(&slots[i], arSaveLoadInterface);
        }
    }
}
}   // namespace ns_BSScript_Struct_PreSave

// @f4 0x14271be00  bsscript/BSScriptStruct.cpp:186
namespace ns_BSScript_Struct_SaveEmptyStruct {

// Output stream: writes go straight into the buffer when direct access is on, else through Write.
class BSStorage
{
public:
    virtual void Unk00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int Write(uint32_t size, const void* data);    // 0x28

    int BSStorage_PrepareStreamBuffer(uint32_t size);                      // makes room for size bytes

    template <class T>
    int WriteValue(T value)
    {
        if (UseStreamBuffer && buffer)
        {
            int error = BSStorage_PrepareStreamBuffer(sizeof(T));
            if (error)
                return error;
            StreamBuffer* target = buffer;
            *(T*)target->cursor = value;
            target->cursor += sizeof(T);
            return 0;
        }
        return Write(sizeof(T), &value);
    }

    bool BSScript_Struct_SaveEmptyStruct();

    char pad08[0x10 - 0x8];
    StreamBuffer* buffer;    // 0x10
    bool UseStreamBuffer;                       // 0x18
};

// Writes an empty record: a zero byte and a zero count.
bool BSStorage::BSScript_Struct_SaveEmptyStruct()
{
    if (WriteValue<char>(0) == 0 && WriteValue<uint32_t>(0) == 0)
        return true;
    return false;
}
}   // namespace ns_BSScript_Struct_SaveEmptyStruct

// @f4 0x14271c440  bsscript/BSScriptStruct.cpp:32
namespace ns_BSScript_Struct_ctor {
struct StructTypeInfo {
    void* vptr;
    volatile long refCount;
};

struct TypePtr { StructTypeInfo* ptr; };
struct Struct { unsigned int refCount; BSSpinLock lock; TypePtr pType; bool bConstructed; bool bValid; };

#pragma pack(push, 4)
struct LockView { unsigned int refCount; volatile uint64_t lockWord; };
#pragma pack(pop)

// BSScript::Struct::Struct — src: PC_PDB_2019 0x14271c440
Struct* BSScript_Struct_ctor(Struct* self, const TypePtr* apType)
{
    self->refCount = 0;
    self->lock.owningThread = 0;
    self->lock.lockCount = 0;
    (void)((LockView*)self)->lockWord;
    self->pType.ptr = apType->ptr;
    if (apType->ptr != nullptr)
        _InterlockedIncrement(&apType->ptr->refCount);
    self->bConstructed = false;
    self->bValid = true;
    return self;
}
}   // namespace ns_BSScript_Struct_ctor

// @f4 0x14271c470  bsscript/BSScriptStruct.cpp:308
namespace ns_BSScript_Struct_Construct {
struct Source {
    char pad00[0x68];
    int32_t state;  // 68
};
struct Object {
    char pad00[0x10];
    Source* source;  // 10
    bool done;                 // 18
    bool ready;                // 19
    char pad1a[6];
    char result[8];            // 20
};
void BSScript_StructTypeInfo_ConstructInstanceVars(Source* source, void* result);

// Marks the object ready when its source is in state 3, then fetches the result through BSScript_StructTypeInfo_ConstructInstanceVars.
void BSScript_Struct_Construct(Object* object)
{
    object->ready = object->source->state == 3;
    if (object->ready) {
        BSScript_StructTypeInfo_ConstructInstanceVars(object->source, object->result);
        object->done = true;
    }
}
}   // namespace ns_BSScript_Struct_Construct

// @f4 0x14271c4b0  bsscript/BSScriptStruct.cpp:323
namespace ns_BSScript_Struct_Reset {
void BSScript_Variable_Cleanup(uint64_t);
void BSScript_StructTypeInfo_ConstructInstanceVars(uint64_t, uint64_t);

void BSScript_Struct_Reset(int64_t self)

{

  uint32_t value1;

  int64_t value2;

  uint64_t value3;

  bool value4;

  if (*(char *)(self + 0x18) != '\0') {

    value1 = *(uint32_t *)(*(int64_t *)(self + 0x10) + 0x30);

    if (value1 != 0) {

      value3 = (uint64_t)value1;

      value2 = self + 0x20;

      do {

        BSScript_Variable_Cleanup((uint64_t)(value2));

        value2 = value2 + 0x10;

        value3 = value3 - 1;

      } while (value3 != 0);

    }

    *(uint8_t *)(self + 0x18) = 0;

  }

  value4 = *(int *)(*(int64_t *)(self + 0x10) + 0x68) == 3;

  *(bool *)(self + 0x19) = value4;

  if (value4) {

    BSScript_StructTypeInfo_ConstructInstanceVars((uint64_t)(*(int64_t *)(self + 0x10)),(uint64_t)(self + 0x20));

    *(uint8_t *)(self + 0x18) = 1;

  }

  return;

}
}   // namespace ns_BSScript_Struct_Reset

// @f4 0x14271c530  bsscript/BSScriptStruct.cpp:333
namespace ns_BSScript_Struct_DestructVariables {
uint64_t BSScript_Variable_Cleanup(uint64_t);

void BSScript_Struct_DestructVariables(uint64_t self)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0x18);
    if (value61 == 0) {
        return;
    } else {
        const uint64_t value151 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(value151 + 0x30);
        if (value191 == 0) {
            *reinterpret_cast<uint8_t*>(self + 0x18) = 0;
            return;
        } else {
            uint64_t loopValue1 = self + 0x20;
            uint64_t loopValue2 = static_cast<uint64_t>(value191);
            for (;;) {
                BSScript_Variable_Cleanup(loopValue1);
                loopValue1 = (loopValue1 + 16);
                loopValue2 = (loopValue2 - 1);
                if (loopValue2 != 0) {
                    continue;
                } else {
                    *reinterpret_cast<uint8_t*>(self + 0x18) = 0;
                    return;
                }
            }
        }
    }
}
}   // namespace ns_BSScript_Struct_DestructVariables

// @f4 0x14271c670  bsscript/BSScriptStruct.cpp:361
uint64_t BSScript_Variable_ClearIfRefTo(uint64_t, uint64_t);

uint64_t BSScript_Struct_ClearCircularRefsToSelf(uint64_t self)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint32_t value131 = *reinterpret_cast<const uint32_t*>(value61 + 0x30);
    if (value131 == 0) {
        return value61;
    } else {
        uint64_t loopValue1 = self + 0x20;
        uint64_t loopValue2 = static_cast<uint64_t>(value131);
        for (;;) {
            const uint64_t callResult421 = BSScript_Variable_ClearIfRefTo(loopValue1, self);
            loopValue1 = (loopValue1 + 16);
            loopValue2 = (loopValue2 - 1);
            if (loopValue2 != 0) {
                continue;
            } else {
                return callResult421;
            }
        }
    }
}

// @f4 0x14271c6c0  bsscript/BSScriptStruct.cpp:369
namespace ns_BSScript_Struct_ClearRefVariables {
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};


namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IComplexType: its raw type in vtable slot 1)
    class IComplexType
    {
    public:
        virtual ~IComplexType();
        virtual int GetRawType() const;
    };

    // src: PC_PDB_2019 (BSScript::TypeInfo: one word, a raw type below kTypeCount or a complex type pointer whose low bit
    // marks an array of it)
    class TypeInfo
    {
    public:
        enum RawType : unsigned int
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kArrayObject = 11,
            kArrayString = 12,
            kArrayInt = 13,
            kArrayFloat = 14,
            kArrayBool = 15,
            kArrayVar = 16,
            kArrayStruct = 17,
            kTypeCount = 18,
        };

        enum
        {
            kArrayOffset = kArrayObject - kObject,
        };

        bool IsArray() const
        {
            return (eRawType >= kArrayObject && eRawType <= kArrayStruct) || (eRawType >= kTypeCount && (uiData & 1) != 0);
        }

        IComplexType* GetComplexType() const
        {
            return reinterpret_cast<IComplexType*>(IsArray() ? uiData & ~(uintptr_t)1 : uiData);
        }

        RawType GetRawType() const
        {
            if (eRawType < kTypeCount)
                return eRawType;
            return (RawType)(GetComplexType()->GetRawType() + (IsArray() ? kArrayOffset : 0));
        }

        union
        {
            RawType eRawType;
            uintptr_t uiData;
        };
    };

    // src: PC_PDB_2019 (BSScript::Variable: its type, then its value at 0x08)
    class Variable
    {
    public:
        // Whether the variable's value can hold references to other script data (objects, arrays, variants, structs).
        bool QHoldsReferences(TypeInfo::RawType aeRawType) const
        {
            return kVarType.IsArray() || aeRawType == TypeInfo::kObject || aeRawType == TypeInfo::kVar || aeRawType == TypeInfo::kStruct;
        }

    private:
        friend class Struct;

        void ClearRefVariables();

    public:
        TypeInfo kVarType;   // 0x00
        void* pValue;        // 0x08
    };

    // src: PC_PDB_2019 (BSScript::StructTypeInfo: its variable count at 0x30)
    class StructTypeInfo
    {
    public:
        char cData00[0x30];
        unsigned int uiVariableCount;   // 0x30
    };

    // src: PC_PDB_2019 (BSScript::Struct, 32 bytes; its variables follow it)
    class Struct
    {
    private:
        void ClearRefVariables();

        Variable* QVariables() { return reinterpret_cast<Variable*>(this + 1); }

        unsigned int uiRefCount;                    // 0x00
        BSSpinLock StructLock;                      // 0x04
        BSTSmartPointer<StructTypeInfo> pType;      // 0x10
        bool bConstructed;                          // 0x18
        bool bValid;                                // 0x19
    };

    // Clears the references the struct's variables hold.
    // src: PC_PDB_2019 0x14271c6c0
    void Struct::ClearRefVariables()
    {
        const unsigned int uiCount = pType->uiVariableCount;
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            Variable& rVariable = QVariables()[i];
            const TypeInfo::RawType eRawType = rVariable.kVarType.GetRawType();
            if (eRawType != TypeInfo::kNone && (!rVariable.QHoldsReferences(eRawType) || rVariable.pValue))
                rVariable.ClearRefVariables();
        }
    }
}
}   // namespace ns_BSScript_Struct_ClearRefVariables

// @f4 0x14271cd50  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_7f4e4e03 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_7f4e4e03;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_7f4e4e03 {
    explicit ScriptArrayCallbackImpl_7f4e4e03(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_7f4e4e03), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_7f4e4e03826a9abe37163875e4a1e5f3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_7f4e4e03_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_7f4e4e03));
    function->impl = new (block) ScriptArrayCallbackImpl_7f4e4e03(*_Val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_7f4e4e03

// @f4 0x14271cdf0  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_7f4e4e03 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_7f4e4e03;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_7f4e4e03 {
    explicit ScriptArrayCallbackImpl_7f4e4e03(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_7f4e4e03), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_7f4e4e03826a9abe37163875e4a1e5f3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_7f4e4e03_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* _Val)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_7f4e4e03));
    function->impl = new (block) ScriptArrayCallbackImpl_7f4e4e03(*_Val);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_7f4e4e03

// @f4 0x14271cf60
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_7f4e4e03 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSFixedString[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_7f4e4e03(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSFixedString;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_7f4e4e03

// @f4 0x14271cfd0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_7f4e4e03 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_7f4e4e03;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_7f4e4e03826a9abe37163875e4a1e5f3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_7f4e4e03_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_7f4e4e03;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_7f4e4e03

// @f4 0x14271d060  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_7f4e4e03 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_7f4e4e03...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda7f4e4e03FuncImpl
{
    virtual Lambda7f4e4e03FuncImpl* _Copy(void* where) = 0;
    virtual Lambda7f4e4e03FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda7f4e4e03FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda7f4e4e03FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_7f4e4e03

// @f4 0x14271d0c0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_7f4e4e03 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSScriptStruct_lambda_7f4e4e03_operator_call(void*);

void std_Func_impl_Do_call_lambda_7f4e4e03(Object* apArg1)
{
    BSScriptStruct_lambda_7f4e4e03_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_7f4e4e03

// @f4 0x14271d0d0  VC/xrefwrap:326
struct Obj;

Obj* std_Callable_base_lambda_7f4e4e03_0_Get_BSScriptStruct(Obj* self)
{
    return self;
}

// @f4 0x14271d0e0  VC/xrefwrap:321
namespace ns_std_Callable_base_lambda_7f4e4e03_0_Get_BSScriptStruct_2 {
// Returns its argument unchanged.
void* std_Callable_base_lambda_7f4e4e03_0_Get_BSScriptStruct_2(void* object)
{
    return object;
}
}   // namespace ns_std_Callable_base_lambda_7f4e4e03_0_Get_BSScriptStruct_2

// @f4 0x14271d0f0  VC/functional:239
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_7f4e4e03(UnkObject* self) {
    return &self->unk08;
}

// @f4 0x14271d100  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_7f4e4e03 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_7f4e4e03;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_7f4e4e03826a9abe37163875e4a1e5f3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_7f4e4e03_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_7f4e4e03;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_7f4e4e03

// @f4 0x14271d190  VC/functional:239
// src: reasoned name

extern unsigned char lambda_7f4e4e03_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_7f4e4e03()
{
    return lambda_7f4e4e03_RTTI_Type_Descriptor;
}

// @f4 0x14271d1a0  bscore/bstscrapstlallocator.h:105
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_7f4e4e03(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}

// @f4 0x14271d1f0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_7f4e4e03 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_7f4e4e03(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_7f4e4e03

// @f4 0x142b487a0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptStruct {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptStruct;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptStruct();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptStruct()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptStruct, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptStruct);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptStruct

// @f4 0x142b487d0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptStruct {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptStruct[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStruct();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptStruct()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptStruct, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStruct);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptStruct

// @f4 0x142b48800  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptStruct {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptStruct;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptStruct();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptStruct()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptStruct, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptStruct);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptStruct

// @f4 0x142b48830  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptStruct {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptStruct;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptStruct();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptStruct()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptStruct, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptStruct);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptStruct

// @f4 0x142b48860  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStruct {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptStruct[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStruct();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStruct()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptStruct, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStruct);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStruct

// @f4 0x142b48890  bsscript/BSScriptStruct.cpp:28
extern unsigned __int64 uiEllipsisLenC;
extern unsigned __int64 uiTerminatorLenC;

void init_BSScript_uiTerminatorLenC()
{
	unsigned __int64 v0 = uiEllipsisLenC + 2;
	uiTerminatorLenC = v0;
}

// @f4 0x142c078e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptStruct;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptStruct() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptStruct); }

// @f4 0x142c078f0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStruct {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptStruct;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStruct() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptStruct); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptStruct

// @f4 0x142c07900
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptStruct {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptStruct;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptStruct() { BSFixedString_dtor(&sSelfVarNameC_BSScriptStruct); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptStruct

// @f4 0x142c07910
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptStruct {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptStruct;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptStruct() { BSFixedString_dtor(&sStateVarNameC_BSScriptStruct); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptStruct

// @f4 0x142c07920
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStruct {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptStruct;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStruct() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptStruct); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptStruct
