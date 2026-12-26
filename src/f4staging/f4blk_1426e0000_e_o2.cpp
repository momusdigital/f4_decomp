// src/f4staging/f4blk_1426e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1426ee0e0
namespace f4m_1426ee0e0 {
extern "C" {
    uint64_t FUN_1426ec110(void* param);
}

bool FUN_1426ee0e0(void* self, void* param) {
    uint64_t result = FUN_1426ec110(param);
    return result == *(uint64_t*)self;
}
}   // namespace f4m_1426ee0e0

// @f4 0x1426ee130
namespace f4m_1426ee130 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b48;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_c4dfd8b8 {
    explicit ScriptArrayCallbackImpl_c4dfd8b8(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_143079b48), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_c4dfd8b8_ResetAlloc_1426ee130(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_c4dfd8b8));
    function->impl = new (block) ScriptArrayCallbackImpl_c4dfd8b8(*lambda);
}
}   // namespace f4m_1426ee130

// @f4 0x1426ee200
namespace f4m_1426ee200 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b48;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_c4dfd8b8 {
    explicit ScriptArrayCallbackImpl_c4dfd8b8(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&DAT_143079b48), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_c4dfd8b8_ResetAlloc_1426ee200(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_c4dfd8b8));
    function->impl = new (block) ScriptArrayCallbackImpl_c4dfd8b8(*lambda);
}
}   // namespace f4m_1426ee200

// @f4 0x1426ee410
namespace f4m_1426ee410 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void FUN_142703a20(RefCountedBlock* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void FUN_1426ee410(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    FUN_142703a20(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1426ee410

// @f4 0x1426ee470
namespace f4m_1426ee470 {
struct F4Child {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Detach(bool notOwner);
};

struct F4Owner {
    uint8_t pad00[0x18];
    F4Child* child;         // +0x18
};

void FUN_1426ee470(F4Owner* self)
{
    if (self->child != nullptr) {
        self->child->Detach(self->child != reinterpret_cast<F4Child*>(self));
        self->child = nullptr;
    }
    if (self->child != nullptr) {
        self->child->Detach(self->child != reinterpret_cast<F4Child*>(self));
        self->child = nullptr;
    }
}
}   // namespace f4m_1426ee470

// @f4 0x1426ee4f0
namespace f4m_1426ee4f0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1426ee4f0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1426ee4f0

// @f4 0x1426ee540
namespace f4m_1426ee540 {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void FUN_1426ee540();
};

void ObjectStub::FUN_1426ee540()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace f4m_1426ee540

// @f4 0x1426ee5d0
namespace f4m_1426ee5d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143079ac8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1426ee5d0(void** self, uint32_t flags) {
    *self = DAT_143079ac8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426ee5d0

// @f4 0x1426ee620
namespace f4m_1426ee620 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_143079ac8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1426ee620 {
    const void* const* vftable;

    EventSink1426ee620* FUN_1426ee620(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1426ee620* EventSink1426ee620::FUN_1426ee620(uint32_t flags)
{
    vftable = DAT_143079ac8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1426ee620

// @f4 0x1426ee670
namespace f4m_1426ee670 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c9bd48[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1426ee670(void** self, uint32_t flags) {
    *self = DAT_142c9bd48;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1426ee670

// @f4 0x1426ee6c0
namespace f4m_1426ee6c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_142703a20(void*, int);

void* FUN_1426ee6c0(void* apArg1, int apArg2)
{
    FUN_142703a20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1426ee6c0

// @f4 0x1426ee750
namespace f4m_1426ee750 {
extern const unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
extern unsigned DAT_1458d4178;

extern "C" void FUN_141b41d40(void*, const void*);
extern "C" void FUN_142936bcc(void (*)());
extern "C" void FUN_142b57d10();

// Private layout: BSScript::ObjectTypeInfo is not in the shared headers.
// src: PDB 1.10.155 - bitfields packed into three 32-bit words.
struct ScriptObjectTypeInfo {
	char pad0[0x40];
	unsigned int linkedFlags;      // eLinkedValid(2), bConst(1), uiUserFlagCount(5), uiVariableCount(10), uiVariableUserFlagCount(6)
	unsigned int functionCounts;   // uiInitialValueCount(10), uiPropertyCount(10), uiStaticFunctionCount(9)
	unsigned int stateCounts;      // uiEmptyStateMemberFunctionCount(11), uiNamedStateCount(7), uiInitialState(7)
	char pad1[4];
	void* pData;
};

// BSScript::ObjectTypeInfo::QInitialState  // src: PDB 1.10.155
const BSFixedString* FUN_1426ee750(ScriptObjectTypeInfo* this_)
{
	if ((this_->linkedFlags & 3u) == 3u)
	{
		unsigned int states = this_->stateCounts;
		if (((states >> 7) & 0x3f800u) < (states & 0x3f800u))
		{
			unsigned int counts = this_->functionCounts;
			unsigned int userFlagCount = (this_->linkedFlags >> 3) & 0x1fu;
			unsigned int variableCount = (this_->linkedFlags >> 8) & 0x3ffu;
			unsigned int propertyCount = (counts >> 10) & 0x3ffu;
			unsigned int initialValueCount = counts & 0x3ffu;
			unsigned int staticFunctionCount = (counts >> 20) & 0x1ffu;
			unsigned int emptyStateMemberFunctionCount = states & 0x7ffu;
			unsigned int initialState = (states >> 18) & 0x7fu;
			unsigned __int64 index = 3ull * (3ull * propertyCount + variableCount + initialValueCount)
				+ 2ull * initialState
				+ userFlagCount + staticFunctionCount + emptyStateMemberFunctionCount;
			return (const BSFixedString*)this_->pData + index;
		}
	}
	if ((DAT_1458d4178 & 1u) == 0)
	{
		DAT_1458d4178 |= 1u;
		FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
		FUN_142936bcc(FUN_142b57d10);
	}
	return (const BSFixedString*)DAT_1458d4170;
}
}   // namespace f4m_1426ee750

// @f4 0x1426ee8b0
namespace f4m_1426ee8b0 {
class MemoryManager;

struct ReferencedResourceStorag1426ee8b0 {
    volatile long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_142703a20(ReferencedResourceStorag1426ee8b0* resource);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage_1426ee8b0(ReferencedResourceStorag1426ee8b0* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        FUN_142703a20(resource);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, resource, false);
    }
}
}   // namespace f4m_1426ee8b0

// @f4 0x1426ee900
namespace f4m_1426ee900 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b08;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_aa508c0490b5d03f84e8df305b079f1d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_aa508c04_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_143079b08;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1426ee900

// @f4 0x1426ee980
namespace f4m_1426ee980 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b48;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_c4dfd8b8_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_143079b48;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_1426ee980

// @f4 0x1426eea10
namespace f4m_1426eea10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_aa508c04...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaaa508c04FuncImpl
{
    virtual Lambdaaa508c04FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaaa508c04FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaaa508c04FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaaa508c04FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1426eea10

// @f4 0x1426eea70
namespace f4m_1426eea70 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c4dfd8b8...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac4dfd8b8FuncImpl
{
    virtual Lambdac4dfd8b8FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac4dfd8b8FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac4dfd8b8FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac4dfd8b8FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1426eea70

// @f4 0x1426eead0
namespace f4m_1426eead0 {
extern "C" {
    uint64_t FUN_1426ec110(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

bool FUN_1426eead0(TargetObject* self, void* param) {
    uint64_t result = FUN_1426ec110(param);
    return result == self->unk_field_2;
}
}   // namespace f4m_1426eead0

// @f4 0x1426eeaf0
namespace f4m_1426eeaf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1426edb30(void*);

void FUN_1426eeaf0(Object* apArg1)
{
    FUN_1426edb30(&apArg1->m8);
}
}   // namespace f4m_1426eeaf0

// @f4 0x1426eeb00
namespace f4m_1426eeb00 {
struct Holder;

Holder* FUN_1426eeb00(Holder* self)
{
    return self;
}
}   // namespace f4m_1426eeb00

// @f4 0x1426eeb10
namespace f4m_1426eeb10 {
struct Holder;

Holder* FUN_1426eeb10(Holder* self)
{
    return self;
}
}   // namespace f4m_1426eeb10

// @f4 0x1426eeb20
namespace f4m_1426eeb20 {
// Returns the object it is given.
void* FUN_1426eeb20(void* object)
{
    return object;
}
}   // namespace f4m_1426eeb20

// @f4 0x1426eeb30
namespace f4m_1426eeb30 {
struct Holder;

Holder* FUN_1426eeb30(Holder* self)
{
    return self;
}
}   // namespace f4m_1426eeb30

// @f4 0x1426eeb40
namespace f4m_1426eeb40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1426eeb40(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eeb40

// @f4 0x1426eeb50
namespace f4m_1426eeb50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1426eeb50(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1426eeb50

// @f4 0x1426eeb60
namespace f4m_1426eeb60 {
class NiPointer {
public:
    bool FUN_1426eeb60();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::FUN_1426eeb60()
{
    return pointer == this;
}
}   // namespace f4m_1426eeb60

// @f4 0x1426eeb70
namespace f4m_1426eeb70 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b08;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_aa508c0490b5d03f84e8df305b079f1d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_aa508c04_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &DAT_143079b08;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace f4m_1426eeb70

// @f4 0x1426eebf0
namespace f4m_1426eebf0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143079b48;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c4dfd8b813eb5a6fb55e5f83560882ce>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_c4dfd8b8_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &DAT_143079b48;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace f4m_1426eebf0

// @f4 0x1426eec90
namespace f4m_1426eec90 {
// src: reasoned name

extern unsigned char DAT_1438bcf50[];

void* FUN_1426eec90()
{
    return DAT_1438bcf50;
}
}   // namespace f4m_1426eec90

// @f4 0x1426eeca0
namespace f4m_1426eeca0 {
// src: reasoned name

extern unsigned char DAT_1438bcf90[];

void* FUN_1426eeca0()
{
    return DAT_1438bcf90;
}
}   // namespace f4m_1426eeca0

// @f4 0x1426eecb0
namespace f4m_1426eecb0 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void FUN_1426eecb0(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace f4m_1426eecb0

// @f4 0x1426eece0
namespace f4m_1426eece0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1426eece0(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1426eece0

// @f4 0x1426eed30
namespace f4m_1426eed30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* FUN_1426eed30(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    return FUN_141b13f70(heap, bytes, 8);
}
}   // namespace f4m_1426eed30

// @f4 0x1426eed80
namespace f4m_1426eed80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1426eed80(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1426eed80

// @f4 0x1426eedd0
namespace f4m_1426eedd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* FUN_141b0e470(MemoryManager* manager);
extern void FUN_141b14580(ScrapHeap* heap, void* block);

void FUN_1426eedd0(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = FUN_141b0e470(&DAT_1438cc980);
    FUN_141b14580(heap, block);
}
}   // namespace f4m_1426eedd0

// @f4 0x1426eee40
namespace f4m_1426eee40 {
// src: PC_PDB_2019 0x1426eee40 (BSScript::Variable::SetToNone, BSScript/BSScriptVariable.cpp)

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

// src: modding community (BSFixedString)
class BSFixedString
{
public:
    static const BSFixedString& QEmptyString();

    void* pData;
};

namespace BSScript
{
    class Object;
    class Struct;
    class Array;

    // src: PC_PDB_2019
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5,
            kVar = 6,
            kStruct = 7,
            kNoneArray = 11,
            kVarArray = 17,
            kArraysEnd = 18
        };

        TypeInfo() : uiRawType(0) { eRawType = kNone; }

        RawType GetRawType() const;

        bool IsArray() const
        {
            unsigned int type = (unsigned int)uiRawType;
            if (type >= kNoneArray && type <= kVarArray)
                return true;
            return type >= kArraysEnd && (type & 1);
        }

        union
        {
            RawType eRawType;            // 00
            unsigned __int64 uiRawType;  // 00
        };
    };

    // src: PC_PDB_2019
    class Variable
    {
    public:
        Variable() : uiValue(0) {}
        ~Variable() { Cleanup(); }

        void FromObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arObject);
        void FromStruct(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& arStruct);
        void FromString(const BSFixedString& arString);
        void FromVar(const Variable& arVar);
        void SetToNone() throw();

        void SetInt(int aiValue)
        {
            if (VarType.GetRawType() == TypeInfo::kInt)
                uiValue = aiValue;
        }

        void SetFloat(float afValue)
        {
            if (VarType.GetRawType() == TypeInfo::kFloat)
                uiValue = *(unsigned int*)&afValue;
        }

        void SetBool(bool abValue)
        {
            if (VarType.GetRawType() == TypeInfo::kBool)
                uiValue = abValue;
        }

        void ClearArray()
        {
            if (VarType.IsArray())
            {
                MemoryContextScope scope(0x12);
                Cleanup();
                new (&uiValue) BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>();
            }
        }

        TypeInfo VarType;            // 00
        unsigned __int64 uiValue;    // 08

    private:
        void Cleanup() throw();
    };

    void Variable::SetToNone() throw()
    {
        if (VarType.IsArray())
        {
            ClearArray();
            return;
        }

        switch (VarType.GetRawType())
        {
        case TypeInfo::kObject:
            {
                BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> spObject;
                FromObject(spObject);
            }
            break;
        case TypeInfo::kStruct:
            {
                BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> spStruct;
                FromStruct(spStruct);
            }
            break;
        case TypeInfo::kString:
            FromString(BSFixedString::QEmptyString());
            break;
        case TypeInfo::kInt:
            SetInt(0);
            break;
        case TypeInfo::kFloat:
            SetFloat(0.0f);
            break;
        case TypeInfo::kBool:
            SetBool(false);
            break;
        case TypeInfo::kVar:
            FromVar(Variable());
            break;
        }
    }
}
}   // namespace f4m_1426eee40
