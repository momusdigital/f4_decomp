// Functions of Havok/physics/physics/collide/filter/constraint/hknpConstraintCollisionFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/SharedObject.h"
#include "shared/hkObj.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSlot.h"
#include "shared/hkSignal.h"

// @f4 0x14176a8b0  Havok/physics/physics/collide/filter/constraint/hknpConstraintCollisionFilter.cpp:15
namespace ns_hknpConstraintCollisionFilter_ctor_hknpCollisionFilter {
struct hknpConstraintCollisionFilter
{
	void** pVtable;
	char pad08[0x8];
	unsigned char m_type;
	char pad11[0x1f];
	unsigned __int64 m_subscribedWorld;
};
extern void* hknpConstraintCollisionFilter_vftable[];
void hknpPairCollisionFilter_ctor_hknpCollisionFilter(hknpConstraintCollisionFilter* apThis);

hknpConstraintCollisionFilter* hknpConstraintCollisionFilter_ctor_hknpCollisionFilter(hknpConstraintCollisionFilter* apThis)
{
	hknpPairCollisionFilter_ctor_hknpCollisionFilter(apThis);
	apThis->pVtable = hknpConstraintCollisionFilter_vftable;
	apThis->m_type = 1;
	apThis->m_subscribedWorld = 0;
	return apThis;
}
}   // namespace ns_hknpConstraintCollisionFilter_ctor_hknpCollisionFilter

// @f4 0x14176a8f0  Havok/physics/physics/collide/filter/constraint/hknpConstraintCollisionFilter.cpp:22
namespace ns_hknpConstraintCollisionFilter_ctor_hkFinishLoadedObjectFlag {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const hknpConstraintCollisionFilter_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* hknpConstraintCollisionFilter_ctor_hkFinishLoadedObjectFlag();
};
// Base class constructor.
void hknpPairCollisionFilter_ctor_hkFinishLoadedObjectFlag(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::hknpConstraintCollisionFilter_ctor_hkFinishLoadedObjectFlag()
{
    hknpPairCollisionFilter_ctor_hkFinishLoadedObjectFlag(this);
    vftable = hknpConstraintCollisionFilter_vftable;
    return this;
}
}   // namespace ns_hknpConstraintCollisionFilter_ctor_hkFinishLoadedObjectFlag

// @f4 0x14176a920  Havok/physics/physics/collide/filter/constraint/hknpConstraintCollisionFilter.cpp:26
namespace ns_hknpConstraintCollisionFilter_dtor {
extern void* hknpConstraintCollisionFilter_vftable[];
void hknpConstraintCollisionFilter_unsubscribeFromWorld(void* apThis);
void hknpPairCollisionFilter_dtor(void* apThis);

void hknpConstraintCollisionFilter_dtor(void** apThis)
{
	*apThis = hknpConstraintCollisionFilter_vftable;
	hknpConstraintCollisionFilter_unsubscribeFromWorld(apThis);
	hknpPairCollisionFilter_dtor(apThis);
}
}   // namespace ns_hknpConstraintCollisionFilter_dtor

// @f4 0x14176a950  Havok/physics/physics/collide/filter/constraint/hknpConstraintCollisionFilter.cpp:31
namespace ns_hknpConstraintCollisionFilter_updateFromWorld {
struct Block64 {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
};

struct Block256 {
    Block64 b00, b40, b80, bc0;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;
};

struct hknpConstraint {
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    uint64_t m_data_m_pntr;
    uint32_t m_id_m_value;
    uint16_t m_immediateId_m_value;
    uint16_t m_flags;
    uint64_t m_atoms;
    uint64_t unk20;
    uint64_t m_runtime;
    uint64_t m_userData;
};

class hknpConstraintManager {
public:
    struct Iterator {
        Iterator(const hknpConstraintManager& manager);

        bool isValid() const { return m_index != 0x7fffffff; }
        const hknpConstraint& getConstraint() const { return m_entries[m_index]; }

        void next() {
            while (++m_index < m_count) {
                if (m_entries[m_index].m_bodyIdA.m_serialAndIndex != 0x7fffffff) {
                    return;
                }
            }
            m_index = 0x7fffffff;
        }

        const hknpConstraint* m_entries;
        uint32_t m_count;
        uint32_t m_index;
    };

    uint64_t m_world;
    uint64_t m_constraintBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class hknpWorld {
public:
    Block256 b000;
    uint64_t f100, f108, f110, f118;
    hknpConstraintManager m_constraintManager;
    Block256 b150, b250, b350, b450, b550;
    Block64 b650;
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpConstraintManager::Iterator getConstraintIterator() {
        m_threadSafetyCheck.acquireReadAccess();
        hknpConstraintManager::Iterator it(m_constraintManager);
        m_threadSafetyCheck.releaseReadAccess();
        return it;
    }
};

class hknpPairCollisionFilter {
public:
    void clearAll();
    int disableCollisionsBetween(hknpWorld* world, hknpBodyId bodyA, hknpBodyId bodyB);
};

class hknpConstraintCollisionFilter : public hknpPairCollisionFilter {
public:
    uint64_t m_world, unk08, unk10, unk18, unk20, unk28;
    hknpWorld* m_subscribedWorld;

    void updateFromWorld(hknpWorld* world);
};

// src: PC_PDB_2019 0x14176a950
void hknpConstraintCollisionFilter::updateFromWorld(hknpWorld* world)
{
    clearAll();

    hknpConstraintManager::Iterator it = world->getConstraintIterator();
    while (it.isValid()) {
        if (!(it.getConstraint().m_flags & 4)) {
            disableCollisionsBetween(world, it.getConstraint().m_bodyIdA, it.getConstraint().m_bodyIdB);
        }
        it.next();
    }
}
}   // namespace ns_hknpConstraintCollisionFilter_updateFromWorld

// @f4 0x14176aa40  Havok/physics/physics/collide/filter/constraint/hknpConstraintCollisionFilter.cpp:44
namespace ns_hknpConstraintCollisionFilter_subscribeToWorld {
struct hknpWorld;
struct hknpConstraintCollisionFilter;

struct ConstraintEnabledSignal
{
	char data[0x8];
};

struct ConstraintDisabledSignal
{
	char data[0x8];
};

struct hknpWorld
{
	char pad00[0x560];
	ConstraintEnabledSignal m_signals_m_constraintEnabled;
	ConstraintDisabledSignal m_signals_m_constraintDisabled;
};

struct hknpConstraintCollisionFilter
{
	char pad00[0x30];
	hknpWorld* m_subscribedWorld;
    void subscribeToWorld(hknpWorld* apArg1);
};

extern char str_hknpConstraintCollisionFilter[];
void hknpConstraintCollisionFilter_unsubscribeFromWorld();
void hknpConstraintCollisionFilter_onConstraintEnabledSignal();
unsigned __int64 hkSignal2_subscribe_hknpConstraintCollisionFilter(void*, hknpConstraintCollisionFilter*, void*, void*);
void hknpConstraintCollisionFilter_onConstraintDisabledSignal();

void hknpConstraintCollisionFilter::subscribeToWorld(hknpWorld* world)
{
	hknpConstraintCollisionFilter_unsubscribeFromWorld();
	unsigned __int64 hknpConstraintCollisionFilter = hkSignal2_subscribe_hknpConstraintCollisionFilter(&world->m_signals_m_constraintEnabled, this, hknpConstraintCollisionFilter_onConstraintEnabledSignal, str_hknpConstraintCollisionFilter);
	unsigned __int64 v0 = hknpConstraintCollisionFilter;
	unsigned __int64 hknpConstraintCollisionFilter2 = hkSignal2_subscribe_hknpConstraintCollisionFilter(&world->m_signals_m_constraintDisabled, this, hknpConstraintCollisionFilter_onConstraintDisabledSignal, str_hknpConstraintCollisionFilter);
	unsigned __int64 v1 = hknpConstraintCollisionFilter2;
	m_subscribedWorld = world;
}
}   // namespace ns_hknpConstraintCollisionFilter_subscribeToWorld

// @f4 0x14176aab0  Havok/physics/physics/collide/filter/constraint/hknpConstraintCollisionFilter.cpp:52
extern "C" void hkSignal_unsubscribeAll(void* self, void* owner);

extern "C" void hknpConstraintCollisionFilter_unsubscribeFromWorld(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x30);
    if (ptr != nullptr) {
        hkSignal_unsubscribeAll(reinterpret_cast<uint8_t*>(ptr) + 0x560, self);
        hkSignal_unsubscribeAll(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(p + 0x30)) + 0x568, self);
        *reinterpret_cast<void**>(p + 0x30) = nullptr;
    }
}

// @f4 0x14176ac60  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpConstraintCollisionFilter {
// hkSignal2_subscribe_hknpConstraintCollisionFilter: subscribes a member function of a hknpConstraintCollisionFilter to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);



// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_hknpConstraintCollisionFilter(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;

typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: RTTI (class name)
class __single_inheritance hknpConstraintCollisionFilter;

typedef hkSignal2<hknpWorld*, hknpConstraintId> SignalType;
typedef void (hknpConstraintCollisionFilter::*SlotMethod)(hknpWorld*, hknpConstraintId);

template SignalType::Slot* SignalType::hkSignal2_subscribe_hknpConstraintCollisionFilter<hknpConstraintCollisionFilter, SlotMethod>(hknpConstraintCollisionFilter* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpConstraintCollisionFilter

// @f4 0x14176ad40  Havok/common/base/container/pointermap/hkMap.h:232
namespace ns_hkMap_dtor_hknpPairCollisionFilter {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hknpPairCollisionFilter(void*);
void hkMapBase_clearAndDeallocate_hknpPairCollisionFilter(void*, void*);

void hkMap_dtor_hknpPairCollisionFilter(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hknpPairCollisionFilter(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hknpPairCollisionFilter(apArg1);
}
}   // namespace ns_hkMap_dtor_hknpPairCollisionFilter

// @f4 0x14176ad70  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hknpCollisionFilter_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x14176ade0
namespace ns_hknpPairCollisionFilter_dtor {
// A Havok memory allocator.  src: modding community (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



struct HavokMemberArray {
    uint64_t unk00;
    uint64_t unk08;
};

void hkMapBase_clearAndDeallocate_hknpPairCollisionFilter(HavokMemberArray* array, hkMemoryAllocator* allocator);
void hkMapBase_dtor_hknpPairCollisionFilter(HavokMemberArray* array);

// A Havok object holding a referenced child and an array.
class hknpPairCollisionFilter : public hkBaseObject {
public:
    void hknpPairCollisionFilter_dtor();

    uint64_t unk08;
    uint64_t unk10;
    HavokMemberArray m_disabledPairs;
    hkReferencedObject* child;
};

// Releases the child and the array, then runs the base destructor.
void hknpPairCollisionFilter::hknpPairCollisionFilter_dtor() {
    if (child) {
        child->removeReference();
    }
    child = 0;
    hkMapBase_clearAndDeallocate_hknpPairCollisionFilter(&m_disabledPairs, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hknpPairCollisionFilter(&m_disabledPairs);
    this->hkBaseObject::~hkBaseObject();
}
}   // namespace ns_hknpPairCollisionFilter_dtor

// @f4 0x14176ae60  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpConstraintCollisionFilter {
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




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpConstraintCollisionFilter()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpConstraintCollisionFilter

// @f4 0x14176ae90  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpConstraintCollisionFilter {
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




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpConstraintCollisionFilter(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpConstraintCollisionFilter

// @f4 0x14176aed0  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal2_Slot_operator_delete_hkHandle {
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




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_operator_delete_hkHandle(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_hkHandle

// @f4 0x14176af10  Havok/physics/physics/collide/filter/constraint/hknpConstraintCollisionFilter.h:30
namespace ns_hknpConstraintCollisionFilter_operator_delete {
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
void hknpConstraintCollisionFilter_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpConstraintCollisionFilter_operator_delete

// @f4 0x14176af70
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpConstraintCollisionFilter {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpConstraintCollisionFilter; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpConstraintCollisionFilter(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpConstraintCollisionFilter

// @f4 0x14176afb0
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hkHandle {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHkHandleUnsignedInt2_HknpConstraintIdDiscriminantSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHkHandleUnsignedInt2_HknpConstraintIdDiscriminantSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hkHandle

// @f4 0x14176aff0
namespace ns_hknpConstraintCollisionFilter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpConstraintCollisionFilter_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpConstraintCollisionFilter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpConstraintCollisionFilter_scalar_deleting_dtor

// @f4 0x14176b050  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpConstraintCollisionFilter {
// call: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.




// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI


typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

class __single_inheritance hknpConstraintCollisionFilter;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpConstraintId>::MemberSlot<hknpConstraintCollisionFilter, void (hknpConstraintCollisionFilter::*)(hknpWorld*, hknpConstraintId)>::call(hknpWorld* p0, hknpConstraintId p1);
}   // namespace ns_hkSignal2_MemberSlot_call_hknpConstraintCollisionFilter

// @f4 0x14176b070  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hknpConstraintCollisionFilter(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
