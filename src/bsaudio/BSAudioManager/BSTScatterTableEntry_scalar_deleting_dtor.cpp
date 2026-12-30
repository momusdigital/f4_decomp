#include "f4_common.h"

// Deleting destructor: clears the held pointer and frees the object to the game heap when asked to.  The class name is
// a stand-in (the real one is unknown); it is a template only so that instantiating its constructor emits the vtable
// and the deleting destructor here.

struct MemoryManager
{
	void UpdateInitState(int32_t* a_state);
	void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

class __declspec(novtable) HeldPointerBase
{
public:
	virtual ~HeldPointerBase() { held = 0; }

	uint64_t unk08;  // 08
	void* held;      // 10
};

template <int SIZE>
class HeldPointerObject : public HeldPointerBase
{
public:
	HeldPointerObject() {}

	static void operator delete(void* a_memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(a_memory, false);
	}
};

template HeldPointerObject<0x18>::HeldPointerObject();
