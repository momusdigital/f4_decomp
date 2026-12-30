#include "f4_common.h"
#include "MemoryManager.h"

class ScrapHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_10[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_Callable_obj_GameScript_StoryEventArguments_10), kCallable(a) {}
};

void* std_Func_impl_Move_Callable_obj_GameScript_StoryEventArguments_BGSGameScriptUtils_13(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
