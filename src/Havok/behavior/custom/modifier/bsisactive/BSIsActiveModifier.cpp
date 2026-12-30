// Functions of Havok/behavior/custom/modifier/bsisactive/BSIsActiveModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"
#include "fields/BSIsActiveModifier.h"

// @f4 0x141f68ab0  Havok/behavior/custom/modifier/bsisactive/BSIsActiveModifier.cpp:32
namespace ns_BSIsActiveModifier_ctor {
struct BSIsActiveModifier;

struct BSIsActiveModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m_userData; // +0x30
    uint8_t pad38[0x18];
    unsigned char m_enable_m_bool; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
    uint8_t m_bIsActive4_m_bool;
    uint8_t m60_hi; // +0x60
    BSIsActiveModifier();
};

extern unsigned char BSIsActiveModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int);

BSIsActiveModifier::BSIsActiveModifier()
{
    hkbNode_ctor_hkbNodeType(this, 0x71);
    this->m_enable_m_bool = 1;
    (&this->m0)[0] = BSIsActiveModifier_vftable;
    (&this->m58)[0] = 0;
    this->m_bIsActive4_m_bool = 0x0; this->m60_hi = 0x0;
    (&this->m_userData)[0] |= 2;
}
}   // namespace ns_BSIsActiveModifier_ctor

// @f4 0x141f68b00  Havok/behavior/custom/modifier/bsisactive/BSIsActiveModifier.cpp:40
namespace ns_BSIsActiveModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (??_7BSIsActiveModifier@@6B@ at BSIsActiveModifier_vftable, the vtable installed here).
extern const void* const BSIsActiveModifier_vftable;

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

// BSIsActiveModifier: the modifier with nothing of its own touched here.
struct BSIsActiveModifier : HavokModifierBase
{
	BSIsActiveModifier* BSIsActiveModifier_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
BSIsActiveModifier* BSIsActiveModifier::BSIsActiveModifier_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag);
	m_flags |= 2;
	m_vtable = &BSIsActiveModifier_vftable;
	if (flag.m_finishing)
		m_type = 0x71;
	return this;
}
}   // namespace ns_BSIsActiveModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f68b40  Havok/behavior/custom/modifier/bsisactive/BSIsActiveModifier.cpp:69
namespace ns_BSIsActiveModifier_activate {
class Actor {
public:
    bool CheckCondition(uint8_t offset) const {
        return *(uint8_t*)(this + offset) == 0;
    }
};

void BSIsActiveModifier_activate(Actor* actor)
{
    if (*(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_enable_m_bool != 0) {
        *(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_bIsActive0_m_bool = actor->CheckCondition(0x59);
        *(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_bIsActive1_m_bool = actor->CheckCondition(0x5B);
        *(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_bIsActive2_m_bool = actor->CheckCondition(0x5D);
        *(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_bIsActive3_m_bool = actor->CheckCondition(0x5F);
        *(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_bIsActive4_m_bool = actor->CheckCondition(0x61);
    }
}
}   // namespace ns_BSIsActiveModifier_activate

// @f4 0x141f68b80  Havok/behavior/custom/modifier/bsisactive/BSIsActiveModifier.cpp:84
namespace ns_BSIsActiveModifier_update {
class Actor {
public:
    bool CheckCondition(uint8_t offset) const {
        return *(uint8_t*)(this + offset) == 0;
    }
};

void BSIsActiveModifier_update(Actor* actor)
{
    if (*(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_enable_m_bool != 0) {
        *(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_bIsActive0_m_bool = actor->CheckCondition(0x59);
        *(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_bIsActive1_m_bool = actor->CheckCondition(0x5B);
        *(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_bIsActive2_m_bool = actor->CheckCondition(0x5D);
        *(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_bIsActive3_m_bool = actor->CheckCondition(0x5F);
        *(uint8_t *)&((fields::BSIsActiveModifier *)actor)->m_bIsActive4_m_bool = actor->CheckCondition(0x61);
    }
}
}   // namespace ns_BSIsActiveModifier_update

// @f4 0x141f68bc0  Havok/behavior/custom/modifier/bsisactive/BSIsActiveModifier.cpp:97
class BSIsActiveModifier;

// src: RTTI (slot 10 of BSIsActiveModifier's vtable); the function's name is not known. While the modifier is enabled
// (+0x50), copies each of its five "is active" inputs (+0x59, +0x5B, ...) into the output before it.
void BSIsActiveModifier_deactivate(BSIsActiveModifier* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (bytes[0x50]) {
        bytes[0x58] = bytes[0x59];
        bytes[0x5A] = bytes[0x5B];
        bytes[0x5C] = bytes[0x5D];
        bytes[0x5E] = bytes[0x5F];
        bytes[0x60] = bytes[0x61];
    }
}

// @f4 0x141f68c00  Havok/behavior/custom/modifier/bsisactive/BSIsActiveModifier.cpp:110
namespace ns_BSIsActiveModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSIsActiveModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x68);
    return mem ? BSIsActiveModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSIsActiveModifier_cloneNode

// @f4 0x141f68c50  Havok/behavior/custom/modifier/bsisactive/BSIsActiveModifier.cpp:118
class BSIsActiveModifier;

bool BSIsActiveModifier_isValid(const BSIsActiveModifier*)
{
    return true;
}

// @f4 0x141f68c60  Havok/behavior/custom/modifier/bsisactive/BSIsActiveModifier.cpp:63
namespace ns_BSIsActiveModifier_ctor_2 {
struct BSIsActiveModifier;
struct Arg1;

struct BSIsActiveModifier
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 m_userData;
	char pad38[0x18];
	unsigned char m_enable;
	char pad51[0x7];
	unsigned char m_bIsActive0;
	unsigned char m_bInvertActive0;
	unsigned char m_bIsActive1;
	unsigned char m_bInvertActive1;
	unsigned char m_bIsActive2;
	unsigned char m_bInvertActive2;
	unsigned char m_bIsActive3;
	unsigned char m_bInvertActive3;
	unsigned char m_bIsActive4;
	unsigned char m_bInvertActive4;
};

struct Arg1
{
	char pad00[0x50];
	unsigned char u50;
	char pad51[0x7];
	unsigned char u58;
	unsigned char u59;
	unsigned char u5a;
	unsigned char u5b;
	unsigned char u5c;
	unsigned char u5d;
	unsigned char u5e;
	unsigned char u5f;
	unsigned char u60;
	unsigned char u61;
};

extern void* hkbModifier_vftable[];
extern void* BSIsActiveModifier_vftable[];
void hkbNode_ctor();

BSIsActiveModifier* BSIsActiveModifier_ctor(BSIsActiveModifier* apThis, Arg1* arToCopy)
{
	hkbNode_ctor();
	apThis->pVtable = hkbModifier_vftable;
	apThis->m_enable = (unsigned char)arToCopy->u50;
	apThis->pVtable = BSIsActiveModifier_vftable;
	apThis->m_bIsActive0 = (unsigned char)arToCopy->u58;
	apThis->m_bInvertActive0 = (unsigned char)arToCopy->u59;
	apThis->m_bIsActive1 = (unsigned char)arToCopy->u5a;
	apThis->m_bInvertActive1 = (unsigned char)arToCopy->u5b;
	apThis->m_bIsActive2 = (unsigned char)arToCopy->u5c;
	apThis->m_bInvertActive2 = (unsigned char)arToCopy->u5d;
	apThis->m_bIsActive3 = (unsigned char)arToCopy->u5e;
	apThis->m_bInvertActive3 = (unsigned char)arToCopy->u5f;
	apThis->m_bIsActive4 = (unsigned char)arToCopy->u60;
	unsigned char u612 = arToCopy->u61;
	apThis->m_userData = apThis->m_userData | 2;
	apThis->m_bInvertActive4 = (unsigned char)u612;
	return apThis;
}
}   // namespace ns_BSIsActiveModifier_ctor_2

// @f4 0x141f68d00  Havok/behavior/custom/modifier/bsisactive/BSIsActiveModifier.h:29
namespace ns_BSIsActiveModifier_operator_new {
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
void* BSIsActiveModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSIsActiveModifier_operator_new

// @f4 0x141f68d30  Havok/behavior/custom/modifier/bsisactive/BSIsActiveModifier.h:29
namespace ns_BSIsActiveModifier_operator_delete {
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
void BSIsActiveModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSIsActiveModifier_operator_delete

// @f4 0x141f68d80
namespace ns_BSIsActiveModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSIsActiveModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSIsActiveModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 104 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSIsActiveModifier_scalar_deleting_dtor
