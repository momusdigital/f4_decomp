// Functions of Havok/behavior/custom/modifier/bsgettimestep/BSGetTimeStepModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f67ad0  Havok/behavior/custom/modifier/bsgettimestep/BSGetTimeStepModifier.cpp:18
namespace ns_BSGetTimeStepModifier_ctor {
struct BSGetTimeStepModifier;

struct BSGetTimeStepModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m30; // +0x30
    uint8_t pad38[0x18];
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    int m58; // +0x58
};

extern unsigned char BSGetTimeStepModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

void* BSGetTimeStepModifier_ctor(BSGetTimeStepModifier* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x6f);
    apArg1->m50 = 1;
    (&apArg1->m30)[0] |= 2;
    (&apArg1->m58)[0] = 0;
    (&apArg1->m0)[0] = BSGetTimeStepModifier_vftable;
    return apArg1;
}
}   // namespace ns_BSGetTimeStepModifier_ctor

// @f4 0x141f67b10  Havok/behavior/custom/modifier/bsgettimestep/BSGetTimeStepModifier.cpp:26
namespace ns_BSGetTimeStepModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (??_7BSGetTimeStepModifier@@6B@ at BSGetTimeStepModifier_vftable, the vtable installed here).
extern const void* const BSGetTimeStepModifier_vftable;

// hkbModifier as far as this constructor touches it: vtable, the node flags at 0x30 and the node type byte at 0x43.
struct HavokModifierBase
{
	const void* const* m_vtable;  // 00
	uint64_t m_unk08;             // 08
	uint64_t m_unk10;             // 10
	uint64_t m_unk18;             // 18
	uint32_t m_unk20;             // 20
	uint32_t m_unk24;             // 24
	uint64_t m_unk28;             // 28
	uint64_t m_flags;             // 30
	uint64_t m_unk38;             // 38
	uint8_t m_unk40;              // 40
	uint8_t m_unk41;              // 41
	uint8_t m_unk42;              // 42
	uint8_t m_type;               // 43
};

// hkFinishLoadingFlag: Havok's finish-loading constructor tag (m_finishing is non-zero when an object loaded in place
// is being finished).
struct hkFinishLoadedObjectFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void hkbNode_ctor_hkFinishLoadedObjectFlag(HavokModifierBase* a_modifier, hkFinishLoadedObjectFlag a_flag);

// BSGetTimeStepModifier: the modifier with nothing of its own touched here.
struct BSGetTimeStepModifier : HavokModifierBase
{
	BSGetTimeStepModifier* BSGetTimeStepModifier_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
BSGetTimeStepModifier* BSGetTimeStepModifier::BSGetTimeStepModifier_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag);
	m_flags |= 2;
	m_vtable = &BSGetTimeStepModifier_vftable;
	if (flag.m_finishing)
		m_type = 0x6f;
	return this;
}
}   // namespace ns_BSGetTimeStepModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f67b50  Havok/behavior/custom/modifier/bsgettimestep/BSGetTimeStepModifier.cpp:48
namespace ns_BSGetTimeStepModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSGetTimeStepModifier_ctor_2(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x60);
    return mem ? BSGetTimeStepModifier_ctor_2(mem, arg) : 0;
}
}   // namespace ns_BSGetTimeStepModifier_cloneNode

// @f4 0x141f67ba0  Havok/behavior/custom/modifier/bsgettimestep/BSGetTimeStepModifier.cpp:56
// BSGetTimeStepModifier: 6 bytes, virtual function slot 8.
// src: RTTI (type descriptor and vtable for this class)

class BSGetTimeStepModifier
{
public:
    int unk00;
    int unk04;
    int m_memSizeAndRefCount;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int m_cachedBindables_m_size;
    int m_cachedBindables_m_capacityAndFlags;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    float m_timeStep;

    void update(float a, float b);
};

void BSGetTimeStepModifier::update(float a, float b)
{
    m_timeStep = b;
}

// @f4 0x141f67bb0  Havok/behavior/custom/modifier/bsgettimestep/BSGetTimeStepModifier.cpp:40
namespace ns_BSGetTimeStepModifier_ctor_2 {
struct BSGetTimeStepModifier;
struct Arg1;

struct BSGetTimeStepModifier
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 m_userData;
	char pad38[0x18];
	unsigned char m_enable;
	char pad51[0x7];
	unsigned int m_timeStep;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned int u58;
};

extern void* hkbModifier_vftable[];
extern void* BSGetTimeStepModifier_vftable[];
void hkbNode_ctor();

BSGetTimeStepModifier* BSGetTimeStepModifier_ctor_2(BSGetTimeStepModifier* apThis, Arg1* mod)
{
	hkbNode_ctor();
	apThis->pVtable = hkbModifier_vftable;
	apThis->m_enable = (unsigned char)mod->u50;
	apThis->pVtable = BSGetTimeStepModifier_vftable;
	unsigned int u582 = mod->u58;
	apThis->m_userData = apThis->m_userData | 2;
	apThis->m_timeStep = u582;
	return apThis;
}
}   // namespace ns_BSGetTimeStepModifier_ctor_2

// @f4 0x141f67c10  Havok/behavior/custom/modifier/bsgettimestep/BSGetTimeStepModifier.h:25
namespace ns_BSGetTimeStepModifier_operator_new {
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
void* BSGetTimeStepModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSGetTimeStepModifier_operator_new

// @f4 0x141f67c40  Havok/behavior/custom/modifier/bsgettimestep/BSGetTimeStepModifier.h:25
namespace ns_BSGetTimeStepModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSGetTimeStepModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSGetTimeStepModifier_operator_delete

// @f4 0x141f67c90
namespace ns_BSGetTimeStepModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSGetTimeStepModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSGetTimeStepModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 96 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSGetTimeStepModifier_scalar_deleting_dtor
