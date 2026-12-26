// src/f4staging/f4blk_141b70000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x141b7f030
namespace f4m_141b7f030 {
// The arguments passed on to each handler.
struct FUN_141b7f030_Args
{
    void* a;     // 0x00
    void* b;     // 0x08
    void* c;     // 0x10
    bool  flag;  // 0x18
};

// A handler (Handle is virtual 0x20; 0 means handled).
class FUN_141b7f030_Handler
{
public:
    virtual void    Unk00();
    virtual void    Unk01();
    virtual void    Unk02();
    virtual void    Unk03();
    virtual int32_t Handle(void* target, void* a, void* b, bool flag, void* c); // 0x20
};

// Reasoned: tries the primary handler, then the fallback; 2 means there was no target.
struct FUN_141b7f030_Dispatcher
{
    int32_t FUN_141b7f030(void* target, const FUN_141b7f030_Args& args);

    uint8_t                unk00[0x10];
    FUN_141b7f030_Handler* primary;  // 0x10
    FUN_141b7f030_Handler* fallback; // 0x18
};

int32_t FUN_141b7f030_Dispatcher::FUN_141b7f030(void* target, const FUN_141b7f030_Args& args)
{
    int32_t result = 0;
    if (primary)
    {
        void* c = args.c;
        bool  flag = args.flag;
        void* b = args.b;
        void* a = args.a;
        if (target)
        {
            result = primary->Handle(target, a, b, flag, c);
            if (result == 0)
                return 0;
        }
        else
            result = 2;
    }
    if (fallback)
    {
        void* c = args.c;
        bool  flag = args.flag;
        void* b = args.b;
        void* a = args.a;
        if (target)
            return fallback->Handle(target, a, b, flag, c);
        return 2;
    }
    return result;
}
}   // namespace f4m_141b7f030

// @f4 0x141b7f1b0
namespace f4m_141b7f1b0 {
const char* FUN_141b41fe0(void*);

struct BSFixedString
{
    void* data;

    const char* QString() const
    {
        return FUN_141b41fe0((void*)this);
    }
};

template <class T>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    T& operator[](uint32_t i)
    {
        return ((T*)data)[i];
    }
};

struct Location
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual uint32_t vf3(const char*, void*, void*, uint8_t, uint64_t);

    uint32_t CreateStream(const char* apPath, void* a2, void* a3, uint8_t a4, uint64_t a5)
    {
        if (apPath)
        {
            return vf3(apPath, a2, a3, a4, a5);
        }
        return 2;
    }
};

struct Functor
{
    void* m0;
    void* m8;
    uint64_t m10;
    uint8_t m18;
};

struct GlobalPaths : public Location
{
    uint64_t m8;
    uint64_t m10;
    BSTArray<BSFixedString> m18;
    Location* m30;

    uint32_t FUN_141b7f1b0(const char* apPath, Functor& arFunctor);
};

uint32_t GlobalPaths::FUN_141b7f1b0(const char* apPath, Functor& arFunctor)
{
    char cbuffer[260];
    uint32_t result = 1;
    for (uint32_t i = 0; i < m18.size && result != 0; ++i)
    {
        BSFixedString* arr = (BSFixedString*)m18.data;
        strcpy_s(cbuffer, 0x104, FUN_141b41fe0(&arr[i]));
        strcat_s(cbuffer, 0x104, apPath);
        result = m30->CreateStream(cbuffer, arFunctor.m0, arFunctor.m8, arFunctor.m18, arFunctor.m10);
    }
    if (result != 0)
    {
        Location* loc = (&m30)[0];
        result = loc->CreateStream(apPath, arFunctor.m0, arFunctor.m8, arFunctor.m18, arFunctor.m10);
    }
    return result;
}
}   // namespace f4m_141b7f1b0

// @f4 0x141b7f2a0
namespace f4m_141b7f2a0 {
struct Target_141b7f2a0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual int Handle(void* item, uint64_t a, uint64_t b, uint8_t flag, uint64_t c);
};

struct Request_141b7f2a0
{
    uint64_t first;     // 0x00
    uint64_t second;    // 0x08
    uint64_t third;     // 0x10
    uint8_t flag;       // 0x18
};

class Router_141b7f2a0
{
public:
    int FUN_141b7f2a0(void* item, Request_141b7f2a0* request);

    char pad00[0x10];
    Target_141b7f2a0* primary;      // 0x10
    Target_141b7f2a0* secondary;    // 0x18
};

int Router_141b7f2a0::FUN_141b7f2a0(void* item, Request_141b7f2a0* request)
{
    int result = 0;
    if (primary)
    {
        uint64_t c = request->third;
        uint8_t flag = request->flag;
        uint64_t b = request->second;
        uint64_t a = request->first;
        if (item)
        {
            result = primary->Handle(item, a, b, flag, c);
            if (!result)
                return result;
        }
        else
            result = 2;
    }
    if (secondary)
    {
        uint64_t c = request->third;
        uint8_t flag = request->flag;
        uint64_t b = request->second;
        uint64_t a = request->first;
        if (item)
            return secondary->Handle(item, a, b, flag, c);
        result = 2;
    }
    return result;
}
}   // namespace f4m_141b7f2a0

// @f4 0x141b7f360
namespace f4m_141b7f360 {
// Acquires the spin lock.  src: reasoned name
extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t unused);

// Releases the lock, taking the owning-thread field with the last count.
// src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    if (lock != NULL) {
        uint32_t oldCount = lock->lockCount;
        uint32_t newCount = oldCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}

// The lock scope, released at the end of the function.  src: reasoned name
struct Guard
{
    BSSpinLock* lock;   // 0x00
};

// The handler the list nodes point at; Invoke is slot 0x40.  src: reasoned name
struct ListHandler
{
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void unused20();
    virtual void unused28();
    virtual void unused30();
    virtual void unused38();
    virtual int32_t Invoke(void* arg);  // 0x40
};

// One node of the handler list.  src: reasoned name
struct ListNode
{
    ListNode* next;       // 0x00
    ListHandler* handler; // 0x08
};

// The object that owns the lock and the list head.  src: reasoned name
struct ListOwner
{
    uint8_t pad000[0x14];  // 0x000
    BSSpinLock lock;       // 0x014
    uint8_t pad01c[0x04];  // 0x01c
    ListNode* head;        // 0x020
};

// Runs every handler in the list under the lock until one reports failure.
// src: reasoned name
int32_t FUN_141b7f360(ListOwner* self, void* arg)
{
    Guard guard;
    guard.lock = &self->lock;
    FUN_1400244d0(guard.lock, 0);

    int32_t result = 1;
    for (ListNode* node = self->head; node != NULL && result != 0; node = node->next)
        result = node->handler->Invoke(arg);

    if (guard.lock != NULL)
        Unlock(guard.lock);
    return result;
}
}   // namespace f4m_141b7f360

// @f4 0x141b7f400
namespace f4m_141b7f400 {
namespace BSResource
{
    enum ErrorCode
    {
        kNone = 0,
        kNotExist = 1
    };

    class Location
    {
    public:
        virtual ~Location();
        virtual ErrorCode vf1();
        virtual ErrorCode vf2();
        virtual ErrorCode vf3();
        virtual ErrorCode vf4();
        virtual ErrorCode vf5();
        virtual ErrorCode vf6();
        virtual ErrorCode vf7();
        virtual ErrorCode DoDelete(const char* apPath);
    };

    struct DeleteFunctor
    {
        ErrorCode operator()(Location* apLocation, const char* apPath)
        {
            return apLocation->DoDelete(apPath);
        }
    };

    class GlobalPaths
    {
    public:
        void* vtable;
        int64_t unk08;
        int64_t unk10;
        void* namesData;
        uint32_t namesCapacity;
        uint32_t namesPad24;
        uint32_t namesSize;
        uint32_t namesPad2C;
        Location* pRootLocation;

        BSFixedString* getNamesData() const { return static_cast<BSFixedString*>(namesData); }

        ErrorCode FUN_141b7f400(const char* apPath, DeleteFunctor& arFunctor);
    };

    ErrorCode GlobalPaths::FUN_141b7f400(const char* apPath, DeleteFunctor& arFunctor)
    {
        ErrorCode result = kNotExist;
        char cbuffer[260];
        for (uint32_t i = 0; i < namesSize && result != kNone; ++i)
        {
            strcpy_s(cbuffer, (getNamesData() + i)->QString());
            strcat_s(cbuffer, apPath);
            result = arFunctor(pRootLocation, cbuffer);
        }

        if (result != kNone)
        {
            result = arFunctor(pRootLocation, apPath);
        }

        return result;
    }
}
}   // namespace f4m_141b7f400

// @f4 0x141b7f4a0
namespace f4m_141b7f4a0 {
class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual int unknown040(void* target);
};

struct Object
{
    uint8_t unknown000[0x10];
    Interface* first;
    Interface* second;
};

int FUN_141b7f4a0(Object* object, void* target)
{
    Interface* first = object->first;
    int result = 0;
    if (!first || (result = first->unknown040(target)) != 0)
    {
        Interface* second = object->second;
        if (second)
            result = second->unknown040(target);
    }
    return result;
}
}   // namespace f4m_141b7f4a0

// @f4 0x141b7f590
namespace f4m_141b7f590 {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char*, size_t, const char*);

struct CallbackObject_141b7f590 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual int unk38(const char* path, void* arg3, void* arg4);
};

struct Source_141b7f590 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSFixedString* elements;
    uint64_t unk20;
    uint32_t count;
    uint32_t unk2c;
    CallbackObject_141b7f590* callback;
};

struct ExtraArgs_141b7f590 {
    void* arg3;
    void* arg4;
};

extern "C" const char* FUN_141b41fe0(BSFixedString* element);

void FUN_141b7f590(Source_141b7f590* source, const char* suffix, ExtraArgs_141b7f590* extra)
{
    int result = 1;
    for (uint32_t index = 0; index < source->count; ++index) {
        if (!result)
            return;
        char path[0x104];
        BSFixedString* arr = source->elements;
        strcpy_s(path, 0x104, FUN_141b41fe0(&arr[index]));
        strcat_s(path, 0x104, suffix);
        result = source->callback->unk38(path, extra->arg3, extra->arg4);
    }
    if (result)
        source->callback->unk38(suffix, extra->arg3, extra->arg4);
}
}   // namespace f4m_141b7f590

// @f4 0x141b7f650
namespace f4m_141b7f650 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual __int64 Unk_07(__int64, __int64, __int64);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual __int64 Unk_07(__int64, __int64, __int64);
};

__int64 FUN_141b7f650(__int64 obj, __int64 value, __int64 obj2)
{
    __int64 ptr;
    __int64 result;
    __int64 ptr2;
    __int64 value2;
    ptr = *(__int64*)((char*)obj + 0x10);
    result = 0;
    if (ptr != 0) {
        result = ((VObject*)ptr)->Unk_07(value, *(__int64*)obj2, *(__int64*)((char*)obj2 + 8));
        if ((unsigned int)result == 0) goto done;
    }
    ptr2 = *(__int64*)((char*)obj + 0x18);
    if (ptr2 != 0) {
        value2 = *(__int64*)((char*)obj2 + 8);
        result = ((VObject2*)ptr2)->Unk_07(value, *(__int64*)obj2, value2);
    }
    done:
    return result;
}
}   // namespace f4m_141b7f650

// @f4 0x141b7f6b0
namespace f4m_141b7f6b0 {
struct VisitRequest;

struct SpinLockState
{
    uint32_t owningThread;
    uint32_t lockCount;
};

struct VisitArguments
{
    void* value;
    void* context;
};

struct RegisteredVisitor
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual uint32_t Visit(const VisitRequest* request, void* value, void* context);
};

struct VisitorNode
{
    VisitorNode* next;
    RegisteredVisitor* visitor;
};

struct VisitorRegistry
{
    void* dispatch;
    void* allocator;
    uint32_t flags;
    SpinLockState lock;
    VisitorNode* head;

    uint32_t FUN_141b7f6b0(const VisitRequest* request, const VisitArguments& arguments);
};

void FUN_1400244d0(SpinLockState* lock, int32_t spinCount);

inline void ReleaseLock(SpinLockState* lock)
{
    if (lock)
    {
        uint32_t count = lock->lockCount;
        uint32_t remaining = count - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(reinterpret_cast<long*>(&lock->lockCount), remaining, count);
        }
        else
        {
            _InterlockedDecrement(reinterpret_cast<long*>(&lock->lockCount));
        }
    }
}

struct VisitorLockScope
{
    SpinLockState* lock;

    void Enter(SpinLockState* source)
    {
        lock = source;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        ReleaseLock(lock);
    }
};

uint32_t VisitorRegistry::FUN_141b7f6b0(const VisitRequest* request, const VisitArguments& arguments)
{
    VisitorLockScope scope;
    scope.Enter(&lock);
    VisitorNode* node = head;
    uint32_t result = 1;
    for (; node; node = node->next)
    {
        if (!result)
            break;
        result = node->visitor->Visit(request, arguments.value, arguments.context);
    }
    scope.Leave();
    return result;
}
}   // namespace f4m_141b7f6b0

// @f4 0x141b7f750
namespace f4m_141b7f750 {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int strcat_s(char* dst, size_t size, const char* src);

struct Str_141b7f750
{
	const char* value;
};

struct Handler_141b7f750
{
	virtual void v00();
	virtual void v08();
	virtual void v10();
	virtual void v18();
	virtual void v20();
	virtual void v28();
	virtual int Handle(const char* path, int64_t a, int64_t b);
};

struct Args_141b7f750
{
	int64_t a;
	int64_t b;
};

struct Roots_141b7f750
{
	char pad00[0x18];
	Str_141b7f750* roots;		// 0x18
	char pad20[8];
	uint32_t count;				// 0x28
	char pad2c[4];
	Handler_141b7f750* handler;	// 0x30
};

const char* FUN_141b41fe0(Str_141b7f750* s);

int FUN_141b7f750(Roots_141b7f750* self, const char* name, Args_141b7f750* args)
{
	int result = 1;
	uint32_t i = 0;
	while (i < self->count && result) {
		char path[0x104];
		Str_141b7f750* root = self->roots;
		strcpy_s(path, sizeof(path), FUN_141b41fe0(&root[i]));
		strcat_s(path, sizeof(path), name);
		result = self->handler->Handle(path, args->a, args->b);
		++i;
	}
	if (result)
		result = self->handler->Handle(name, args->a, args->b);
	return result;
}
}   // namespace f4m_141b7f750

// @f4 0x141b7f810
namespace f4m_141b7f810 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual __int64 Unk_06(__int64, __int64, __int64);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual __int64 Unk_06(__int64, __int64, __int64);
};

__int64 FUN_141b7f810(__int64 obj, __int64 value, __int64 obj2)
{
    __int64 ptr;
    __int64 result;
    __int64 ptr2;
    __int64 value2;
    ptr = *(__int64*)((char*)obj + 0x10);
    result = 0;
    if (ptr != 0) {
        result = ((VObject*)ptr)->Unk_06(value, *(__int64*)obj2, *(__int64*)((char*)obj2 + 8));
        if ((unsigned int)result == 0) goto done;
    }
    ptr2 = *(__int64*)((char*)obj + 0x18);
    if (ptr2 != 0) {
        value2 = *(__int64*)((char*)obj2 + 8);
        result = ((VObject2*)ptr2)->Unk_06(value, *(__int64*)obj2, value2);
    }
    done:
    return result;
}
}   // namespace f4m_141b7f810

// @f4 0x141b7f910
namespace f4m_141b7f910 {
const char* FUN_141b41fe0(void* p);

class Sink_141b7f910
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int Handle(const char* path, void* arg);
};

struct Searcher_141b7f910
{
    char pad0[0x18];
    void* prefixes;            // 0x18
    uint32_t capacity;          // 0x20
    uint32_t pad24;
    uint32_t count;             // 0x28
    uint32_t pad2c;
    Sink_141b7f910* sink;       // 0x30

    void FUN_141b7f910(const char* path, void** arg);
};

void Searcher_141b7f910::FUN_141b7f910(const char* path, void** arg)
{
    char buffer[0x104];
    int result = 1;
    for (uint32_t i = 0; i < count && result; ++i) {
        uint64_t* base = (uint64_t*)prefixes;
        strcpy_s(buffer, 0x104, FUN_141b41fe0(&base[i]));
        strcat_s(buffer, 0x104, path);
        result = sink->Handle(buffer, *arg);
    }
    if (result)
        sink->Handle(path, *arg);
}
}   // namespace f4m_141b7f910

// @f4 0x141b7f9c0
namespace f4m_141b7f9c0 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141b7f9c0(int64_t argument1,uint64_t argument2,uint64_t *argument3)



{

  int64_t *value1;

  uint64_t value2;

  

  value1 = *(int64_t **)(argument1 + 0x10);

  value2 = 0;

  if ((value1 != (int64_t *)0x0) &&

     (value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*argument3)), (int)value2 == 0)) {

    return value2;

  }

  value1 = *(int64_t **)(argument1 + 0x18);

  if (value1 != (int64_t *)0x0) {

    value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x28)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(*argument3));

  }

  return value2;

}
}   // namespace f4m_141b7f9c0

// @f4 0x141b7fe20
namespace f4m_141b7fe20 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b7fe20: construct the array allocator and base, then return it.
void* FUN_141b7fe20(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b7fe20

// @f4 0x141b7fe60
namespace f4m_141b7fe60 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B7FE60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B7FE60();
};

// Starts unlocked with empty lists.
LockedLists141B7FE60::LockedLists141B7FE60() : flag(false)
{
}
}   // namespace f4m_141b7fe60
