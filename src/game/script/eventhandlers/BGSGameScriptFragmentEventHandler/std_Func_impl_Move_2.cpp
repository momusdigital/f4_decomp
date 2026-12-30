#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>

class ScrapHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

namespace BSScript { class Variable; }

template <class T>
class BSScrapArray;

// STL allocator drawing from the calling thread's scrap heap.
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef size_t size_type;

    template <class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() throw() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    pointer allocate(size_type count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return (pointer)ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), count * sizeof(T), __alignof(T));
    }
    void deallocate(pointer p, size_type count);
    void destroy(pointer p) { p->~T(); }
    ~BSTThreadScrapSTLAllocator() throw() {}
};

// Stand-in for the argument's copyable state (a refcounted reference plus one more field).
class RefrHandleArgumentData_GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers
{
public:
    RefrHandleArgumentData_GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers(const RefrHandleArgumentData_GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers& other);

    void* refr;
    uint64_t extra;
};

namespace GameScript
{
    class SingleObjectRefrHandleArgument : public RefrHandleArgumentData_GameScript_SingleObjectRefrHandleArgument_ctor_BGSGameScriptArgumentHelpers
    {
    public:
        bool operator()(BSScrapArray<BSScript::Variable>& args);
    };
}

typedef std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument, false>,
                       BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
    SingleObjectRefrHandleArgumentFuncImpl;

// _Copy (slot 0) is its own function (0x1413109e0) with the same body; std_Func_impl_Move_SingleObjectRefrHandleArgument is _Move (slot 1).
template <>
std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>* SingleObjectRefrHandleArgumentFuncImpl::_Copy(void* where);

typedef std::function<bool (BSScrapArray<BSScript::Variable>&)> ScriptArgumentFunction;

// The scrap-allocated std::function built from this argument.
template ScriptArgumentFunction::function(GameScript::SingleObjectRefrHandleArgument,
                                          const BSTThreadScrapSTLAllocator<void>&);
