// Functions of Havok/behavior/custom/modifier/bsdecomposevector/BSDecomposeVectorModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <stdint.h>
#include <atomic>
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141f64fa0  Havok/behavior/custom/modifier/bsdecomposevector/BSDecomposeVectorModifier.cpp:22
namespace ns_BSDecomposeVectorModifier_ctor {
struct BSDecomposeVectorModifier;

struct BSDecomposeVectorModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m_userData; // +0x30
    uint8_t pad38[0x18];
    unsigned char m_enable; // +0x50
    uint8_t pad51[0xf];
    __m128 m60; // +0x60
    void* m70; // +0x70
    void* m78; // +0x78
};


extern unsigned char BSDecomposeVectorModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* BSDecomposeVectorModifier_ctor(BSDecomposeVectorModifier* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x69);
    apArg1->m_enable = 1;
    apArg1->m0 = BSDecomposeVectorModifier_vftable;
    (&apArg1->m60)[0] = _mm_setzero_ps();
    apArg1->m70 = 0;
    apArg1->m_userData |= 2;
    (&apArg1->m78)[0] = 0;
    return apArg1;
}
}   // namespace ns_BSDecomposeVectorModifier_ctor

// @f4 0x141f64ff0  Havok/behavior/custom/modifier/bsdecomposevector/BSDecomposeVectorModifier.cpp:30
namespace ns_BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (??_7BSDecomposeVectorModifier@@6B@ at BSDecomposeVectorModifier_vftable, the vtable installed here).
extern const void* const BSDecomposeVectorModifier_vftable;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct hkbNode
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_variableBindingSet;             // 10
	uint64_t m_cachedBindables_m_data;             // 18
	uint32_t m_cachedBindables_m_size;             // 20
	uint32_t m_cachedBindables_m_capacityAndFlags;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_userData;             // 30
	uint64_t m_name;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_cloneState;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct hkFinishLoadedObjectFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* a_modifier, hkFinishLoadedObjectFlag a_flag);

// BSDecomposeVectorModifier: the modifier with nothing of its own touched here.
struct BSDecomposeVectorModifier : hkbNode
{
	BSDecomposeVectorModifier* BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
BSDecomposeVectorModifier* BSDecomposeVectorModifier::BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag);
	m_userData |= 2;
	m_vtable = &BSDecomposeVectorModifier_vftable;
	if (flag.m_finishing)
		m_type = 0x69;
	return this;
}
}   // namespace ns_BSDecomposeVectorModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f65030  Havok/behavior/custom/modifier/bsdecomposevector/BSDecomposeVectorModifier.cpp:56
namespace ns_BSDecomposeVectorModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSDecomposeVectorModifier_ctor_2(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x80);
    return mem ? BSDecomposeVectorModifier_ctor_2(mem, arg) : 0;
}
}   // namespace ns_BSDecomposeVectorModifier_cloneNode

// @f4 0x141f65080  Havok/behavior/custom/modifier/bsdecomposevector/BSDecomposeVectorModifier.cpp:64
// Four floats (a colour or a vector of four).
struct Float4
{
	float m_x;
	float m_y;
	float m_z;
	float m_w;
};

// An object keeping a present and a previous value of four floats.
struct Float4History
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	Float4 m_current;
	Float4 m_previous;

	void BSDecomposeVectorModifier_update();
};

// Keeps the present value as the previous one.
void Float4History::BSDecomposeVectorModifier_update()
{
	m_previous = m_current;
}

// @f4 0x141f650a0  Havok/behavior/custom/modifier/bsdecomposevector/BSDecomposeVectorModifier.cpp:48
uint64_t hkbNode_ctor();

extern unsigned char hkbModifier_vftable[];
extern unsigned char BSDecomposeVectorModifier_vftable[];

uint64_t BSDecomposeVectorModifier_ctor_2(uint64_t self, uint64_t mod)
{
    hkbNode_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hkbModifier_vftable);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(mod + 0x50);
    *reinterpret_cast<uint8_t*>(self + 0x50) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSDecomposeVectorModifier_vftable);
    const __m128 value6 = _mm_load_ps(reinterpret_cast<const float*>(mod + 0x60));
    _mm_store_ps(reinterpret_cast<float*>(self + 0x60), value6);
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(mod + 0x70);
    *reinterpret_cast<uint32_t*>(self + 0x70) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(mod + 0x74);
    *reinterpret_cast<uint32_t*>(self + 0x74) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(mod + 0x78);
    *reinterpret_cast<uint32_t*>(self + 0x78) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(mod + 0x7c);
    *reinterpret_cast<uint64_t*>(self + 0x30) = (*reinterpret_cast<const uint64_t*>(self + 0x30) | 2);
    *reinterpret_cast<uint32_t*>(self + 0x7c) = value14;
    return self;
}

// @f4 0x141f65120  Havok/behavior/custom/modifier/bsdecomposevector/BSDecomposeVectorModifier.h:25
namespace ns_BSDecomposeVectorModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSDecomposeVectorModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSDecomposeVectorModifier_operator_new

// @f4 0x141f65150  Havok/behavior/custom/modifier/bsdecomposevector/BSDecomposeVectorModifier.h:25
namespace ns_BSDecomposeVectorModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSDecomposeVectorModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSDecomposeVectorModifier_operator_delete

// @f4 0x141f651a0
namespace ns_BSDecomposeVectorModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSDecomposeVectorModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSDecomposeVectorModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSDecomposeVectorModifier_scalar_deleting_dtor
