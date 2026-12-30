#include "f4_common.h"
#include "MemoryManager.h"

class ScrapHeap;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_FormStoryEventArgConverter_EmptyStoryEventArgConverter[];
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
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kLambda;
	void* pAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_FormStoryEventArgConverter_EmptyStoryEventArgConverter), kLambda(a) {}
};

void* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_GameScript_StoryEventArguments_FormStoryEventArgConverter(char* apThis, void* apA, void* _Ax, const Lambda* _Func)
{
	*reinterpret_cast<FuncImpl**>(apThis + 0x18) = new (Heap()) FuncImpl(*_Func, Allocator());
	return apThis;
}
