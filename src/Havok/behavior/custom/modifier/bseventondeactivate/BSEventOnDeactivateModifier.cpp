// Functions of Havok/behavior/custom/modifier/bseventondeactivate/BSEventOnDeactivateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <atomic>
#include <type_traits>

// @f4 0x141f66fa0  Havok/behavior/custom/modifier/bseventondeactivate/BSEventOnDeactivateModifier.cpp:26
namespace ns_BSEventOnDeactivateModifier_ctor {
struct BSEventOnDeactivateModifier;

class hkbEventPayload;
struct BSEventOnDeactivateModifier
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    __int64 m_userData; // +0x30
    uint8_t pad38[0x18];
    unsigned char m_enable; // +0x50
    uint8_t pad51[0x7];
    unsigned int m_event_m_id; // +0x58
    uint8_t pad5c[0x4];
    hkbEventPayload* m_event_m_payload; // +0x60
};

extern unsigned char BSEventOnDeactivateModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int) throw();
void* BSEventOnDeactivateModifier_ctor(BSEventOnDeactivateModifier* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x6d);
    apArg1->m_enable = 1;
    (&apArg1->m0)[0] = BSEventOnDeactivateModifier_vftable;
    (&apArg1->m_event_m_id)[0] = 0xffffffff;
    (&apArg1->m_event_m_payload)[0] = 0;
    apArg1->m_userData |= 3;
    return apArg1;
}
}   // namespace ns_BSEventOnDeactivateModifier_ctor

// @f4 0x141f66ff0  Havok/behavior/custom/modifier/bseventondeactivate/BSEventOnDeactivateModifier.cpp:35
namespace ns_BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (??_7BSEventOnDeactivateModifier@@6B@ at BSEventOnDeactivateModifier_vftable, the vtable installed here).
extern const void* const BSEventOnDeactivateModifier_vftable;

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

// BSEventOnDeactivateModifier: the modifier with nothing of its own touched here.
struct BSEventOnDeactivateModifier : HavokModifierBase
{
	BSEventOnDeactivateModifier* BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag a_flag);
};

// The finish-loading constructor: builds the base, sets this class's flag bits, installs this class's vtable and, when
// finishing, writes the node type.
BSEventOnDeactivateModifier* BSEventOnDeactivateModifier::BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag)
{
	hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag);
	m_flags |= 3;
	m_vtable = &BSEventOnDeactivateModifier_vftable;
	if (flag.m_finishing)
		m_type = 0x6d;
	return this;
}
}   // namespace ns_BSEventOnDeactivateModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f670a0  Havok/behavior/custom/modifier/bseventondeactivate/BSEventOnDeactivateModifier.cpp:64
namespace ns_BSEventOnDeactivateModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSEventOnDeactivateModifier_ctor_2(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x68);
    return mem ? BSEventOnDeactivateModifier_ctor_2(mem, arg) : 0;
}
}   // namespace ns_BSEventOnDeactivateModifier_cloneNode

// @f4 0x141f670f0  Havok/behavior/custom/modifier/bseventondeactivate/BSEventOnDeactivateModifier.cpp:72
class BSEventOnDeactivateModifier;

void hkStringPtr_operator_assign_char(void* report, const char* message);

// src: RTTI (slot 13 of BSEventOnDeactivateModifier's vtable); the function's name is not known. Validates the
// modifier: reports a missing event (+0x58 is -1) and answers whether it has one.
bool BSEventOnDeactivateModifier_isValid(BSEventOnDeactivateModifier* object, void* unused, void* report)
{
    const int* event = reinterpret_cast<const int*>(reinterpret_cast<char*>(object) + 0x58);
    if (*event == -1) {
        hkStringPtr_operator_assign_char(report, "Event On Deactivate Modifier needs event set.");
    }
    return *event != -1;
}

// @f4 0x141f671f0

// src: reasoned - drops the held Havok object, clears the pointer, then continues teardown.
struct HavokHolder
{
	void hkbNode_dtor();
	void BSEventOnDeactivateModifier_dtor();

	uint64_t            unk00;   // 00
	uint64_t            unk08;   // 08
	uint64_t            unk10;   // 10
	uint64_t            unk18;   // 18
	uint64_t            unk20;   // 20
	uint64_t            unk28;   // 28
	uint64_t            unk30;   // 30
	uint64_t            unk38;   // 38
	uint64_t            unk40;   // 40
	uint64_t            unk48;   // 48
	uint64_t            unk50;   // 50
	uint64_t            unk58;   // 58
	hkReferencedObject* object;  // 60
};

void HavokHolder::BSEventOnDeactivateModifier_dtor()
{
	if (object)
		object->removeReference();
	object = 0;
	hkbNode_dtor();
}

// @f4 0x141f67250  Havok/behavior/custom/modifier/bseventondeactivate/BSEventOnDeactivateModifier.h:33
namespace ns_BSEventOnDeactivateModifier_operator_new {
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
void* BSEventOnDeactivateModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSEventOnDeactivateModifier_operator_new

// @f4 0x141f67280  Havok/behavior/custom/modifier/bseventondeactivate/BSEventOnDeactivateModifier.h:33
namespace ns_BSEventOnDeactivateModifier_operator_delete {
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
void BSEventOnDeactivateModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSEventOnDeactivateModifier_operator_delete

// @f4 0x141f672d0
namespace ns_BSEventOnDeactivateModifier_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f672d0

typedef unsigned int hkUint32;

class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}
    virtual ~hkReferencedObject() {}

    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;

    void removeReference() const;

protected:
    virtual void deleteThisReferencedObject() const;

private:
    mutable hkUint32 m_memSizeAndRefCount;
};

__forceinline void hkReferencedObject::removeReference() const
{
    if (((m_memSizeAndRefCount >> 16) & 0xFFFF) == 0)
        return;

    hkUint32 oldValue;
    hkUint32 newValue;
    do
    {
        oldValue = m_memSizeAndRefCount;
        newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
    } while ((hkUint32)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newValue, (long)oldValue) != oldValue);

    if ((newValue & 0xFFFF) == 0)
        deleteThisReferencedObject();
}

class hkbNode
{
public:
    virtual ~hkbNode();
};

class BSEventOnDeactivateModifier : public hkbNode
{
public:
    void* DeleteSelf(unsigned int flags);

    unsigned char m_unknown0008[0x58];      // 0x08
    hkReferencedObject* m_ref;              // 0x60
};


struct hkMemoryRouter
{
    unsigned char m_reserved[0x58];         // 0x00
    hkMemoryAllocator* m_heap;              // 0x58
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

void* BSEventOnDeactivateModifier::DeleteSelf(unsigned int flags)
{
    if (m_ref != 0)
        m_ref->removeReference();

    m_ref = 0;

    hkbNode::~hkbNode();

    if ((flags & 1) != 0)
    {
        unsigned int size = 0x68;
        unsigned __int16 const allocated = *reinterpret_cast<unsigned __int16*>(reinterpret_cast<char*>(this) + 0xa);
        if (allocated != 0xffff)
            size = allocated;

        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(this, (int)size);
    }

    return this;
}
}   // namespace ns_BSEventOnDeactivateModifier_scalar_deleting_dtor
