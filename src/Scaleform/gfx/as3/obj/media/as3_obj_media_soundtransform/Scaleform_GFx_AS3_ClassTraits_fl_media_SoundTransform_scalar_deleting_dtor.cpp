#include "f4_common.h"
#include "shared/MemoryHeap.h"

// Deleting destructor of a Scaleform AS3 object holding one garbage-collected reference: releases the reference (a
// tagged pointer with bit 0 set is only untagged), runs the base destructor and returns the object to the global
// heap when asked to.  The classes are stand-ins (the real ones are unknown).


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // the global heap

struct RefCountBaseGC
{
	void Release()
	{
		uint32_t count = refCount;
		if (count & 0x3FFFFF) {
			refCount = count - 1;
			ReleaseInternal();
		}
	}

	void ReleaseInternal() throw();  // release internal

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint64_t unk18;     // 18
	uint32_t refCount;  // 20
};

struct GCReference
{
	~GCReference()
	{
		if (object) {
			if ((uintptr_t)object & 1)
				object = reinterpret_cast<RefCountBaseGC*>((uintptr_t)object - 1);
			else
				object->Release();
		}
	}

	RefCountBaseGC* object;  // 00
};

class __declspec(novtable) AS3ObjectBase
{
public:
	virtual ~AS3ObjectBase() { Scaleform_GFx_AS3_Traits_dtor(); }

	void Scaleform_GFx_AS3_Traits_dtor() throw();  // base destructor

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
	uint64_t unkA0;  // A0
	uint64_t unkA8;  // A8
	uint64_t unkB0;  // B0
	uint64_t unkB8;  // B8
	uint64_t unkC0;  // C0
};

template <int SIZE>
class AS3ObjectWithReference : public AS3ObjectBase
{
public:
	AS3ObjectWithReference() {}

	static void operator delete(void* a_memory) { Scaleform_Memory_pGlobalHeap->Free(a_memory); }

	GCReference reference;  // C8
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template AS3ObjectWithReference<0xD0>::AS3ObjectWithReference();
