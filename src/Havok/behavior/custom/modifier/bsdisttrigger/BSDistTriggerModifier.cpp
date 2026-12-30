// Functions of Havok/behavior/custom/modifier/bsdisttrigger/BSDistTriggerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <atomic>
#include <type_traits>
#include "types/hkbEventPayload.h"

// @f4 0x141f664a0  Havok/behavior/custom/modifier/bsdisttrigger/BSDistTriggerModifier.cpp:28
namespace ns_BSDistTriggerModifier_ctor {
// src: RTTI (BSDistTriggerModifier : hkbModifier : hkbNode) and Havok's class shape. Constructor: the node part for
// node type 0x6b, modifier enabled, zero target position and distances, an empty event (id -1), and bit 0 of the
// node flags at +0x30 set.

class hkbNode;
void hkbNode_ctor_hkbNodeType(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor_hkbNodeType(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x50 - 0x38];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};

// src: Havok (hkVector4)
struct hkVector4f
{
    hkVector4f() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

// src: Havok (hkbEventProperty)
struct hkbEventProperty
{
    hkbEventProperty() : m_id(-1), m_payload(0) {}

    int32_t m_id;        // 00
    hkbEventPayload* m_payload;     // 08
};

// src: RTTI (BSDistTriggerModifier)
class BSDistTriggerModifier : public hkbModifier
{
public:
    BSDistTriggerModifier();
    virtual ~BSDistTriggerModifier();

    hkVector4f targetPosition;            // 60
    uint64_t distances;                           // 70
    hkbEventProperty triggerEvent;       // 78
};

BSDistTriggerModifier::BSDistTriggerModifier() : hkbModifier(0x6b), distances(0)
{
    flags |= 1;
}
}   // namespace ns_BSDistTriggerModifier_ctor

// @f4 0x141f664f0  Havok/behavior/custom/modifier/bsdisttrigger/BSDistTriggerModifier.cpp:37
// src: RTTI (??_7BSDistTriggerModifier@@6B@ at BSDistTriggerModifier_vftable, the vtable installed here).
extern const void* const BSDistTriggerModifier_vftable;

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
struct HavokFinishLoadingFlag
{
	int m_finishing;  // 00
};

// The base constructor taking the finish-loading flag.
void hkbNode_ctor_hkFinishLoadedObjectFlag(HavokModifierBase* a_modifier, HavokFinishLoadingFlag a_flag);

// BSDistTriggerModifier: the modifier with nothing of its own touched here.
struct DistTriggerModifier : HavokModifierBase
{
	DistTriggerModifier* BSDistTriggerModifier_ctor_hkFinishLoadedObjectFlag(HavokFinishLoadingFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
DistTriggerModifier* DistTriggerModifier::BSDistTriggerModifier_ctor_hkFinishLoadedObjectFlag(HavokFinishLoadingFlag a_flag)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(this, a_flag);
	m_flags |= 1;
	m_vtable = &BSDistTriggerModifier_vftable;
	if (a_flag.m_finishing)
		m_type = 0x6b;
	return this;
}

// @f4 0x141f66530  Havok/behavior/custom/modifier/bsdisttrigger/BSDistTriggerModifier.cpp:95
class BSDistTriggerModifier;

bool BSDistTriggerModifier_isValid(const BSDistTriggerModifier*)
{
    return true;
}

// @f4 0x141f66540  Havok/behavior/custom/modifier/bsdisttrigger/BSDistTriggerModifier.cpp:62
namespace ns_BSDistTriggerModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSDistTriggerModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x90);
    return mem ? BSDistTriggerModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSDistTriggerModifier_cloneNode

// @f4 0x141f667e0
namespace ns_BSDistTriggerModifier_dtor {
class hkbEventPayload
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((uint16_t)desired == 0)
                Destroy();
        }
    }
};

struct BSDistTriggerModifier
{
    char pad00[0x80];
    hkbEventPayload* m_triggerEvent_m_payload;       // 0x80
};

void hkbNode_dtor(BSDistTriggerModifier* self);

void BSDistTriggerModifier_dtor(BSDistTriggerModifier* self)
{
    hkbEventPayload* p = self->m_triggerEvent_m_payload;
    if (p)
        p->Release();
    self->m_triggerEvent_m_payload = 0;
    hkbNode_dtor(self);
}
}   // namespace ns_BSDistTriggerModifier_dtor

// @f4 0x141f66840  Havok/behavior/custom/modifier/bsdisttrigger/BSDistTriggerModifier.h:25
namespace ns_BSDistTriggerModifier_operator_new {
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
void* BSDistTriggerModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSDistTriggerModifier_operator_new

// @f4 0x141f66870  Havok/behavior/custom/modifier/bsdisttrigger/BSDistTriggerModifier.h:25
namespace ns_BSDistTriggerModifier_operator_delete {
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
void BSDistTriggerModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSDistTriggerModifier_operator_delete

// @f4 0x141f668c0
namespace ns_BSDistTriggerModifier_scalar_deleting_dtor {
struct BSDistTriggerModifier : public hkReferencedObject
{
    uint8_t pad00[0x70];
    hkReferencedObject* m_triggerEvent_m_payload;
};

extern "C" void hkbNode_dtor(BSDistTriggerModifier* object);

BSDistTriggerModifier* BSDistTriggerModifier_scalar_deleting_dtor(BSDistTriggerModifier* object, uint32_t flags)
{
    hkReferencedObject* ref = object->m_triggerEvent_m_payload;

    if (ref != 0) {
        ref->removeReference();
    }

    object->m_triggerEvent_m_payload = 0;
    hkbNode_dtor(object);

    if (flags & 1) {
        int size = (object->getMemorySizeAndFlags() == 0xffff) ? 0x90 : object->getMemorySizeAndFlags();
        hkMemoryRouter::getInstance().heap().blockFree(object, size);
    }

    return object;
}
}   // namespace ns_BSDistTriggerModifier_scalar_deleting_dtor
