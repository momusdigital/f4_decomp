// Functions of Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterStateManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "havok_base.h"

// @f4 0x141720fd0  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterStateManager.cpp:14
extern unsigned char hknpCharacterStateManager_vftable[];

uint64_t hknpCharacterStateManager_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hknpCharacterStateManager_vftable);
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0xffff0001u;
    __stosq(reinterpret_cast<unsigned __int64*>(self + 0x10), static_cast<unsigned __int64>(static_cast<uint64_t>(0)), static_cast<uint64_t>(11));
    return self;
}

// @f4 0x1417210c0  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterStateManager.cpp:34

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Takes the new reference, drops the old one.
    __forceinline LocalHkRefPtr& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// An object with a table of reference-counted Havok objects at +0x10.  src: reasoned
struct HavokReferenceSlots {
    uint8_t unk00[0x10];
    LocalHkRefPtr slots[1];
};

// src: reasoned name (stores a reference to object in slot index)
void SetHavokReferenceSlot(HavokReferenceSlots* owner, hkReferencedObject& object, int index)
{
    object.addReference();
    LocalHkRefPtr& slot = owner->slots[index];
    if (slot.object)
        slot.object->removeReference();
    slot.object = &object;
}

// @f4 0x141721160  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterStateManager.cpp:48
unsigned __int64 hknpCharacterStateManager_getState(const unsigned __int64* values, int index)
{
    return values[static_cast<__int64>(index) + 2];
}

// @f4 0x141721170  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterStateManager.h:25
namespace ns_hknpCharacterStateManager_operator_delete {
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
void hknpCharacterStateManager_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpCharacterStateManager_operator_delete

// @f4 0x1417211c0
namespace ns_hknpCharacterStateManager_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hknpCharacterState;

class hknpCharacterStateManager {
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
    uint32_t unk0C;
    hknpCharacterState* m_states[11];

    virtual ~hknpCharacterStateManager();
    void* hknpCharacterStateManager_scalar_deleting_dtor(unsigned int flags);
};

// Scalar deleting destructor: runs the destructor, then returns the block to the thread's heap.
void* hknpCharacterStateManager::hknpCharacterStateManager_scalar_deleting_dtor(unsigned int flags)
{
    this->hknpCharacterStateManager::~hknpCharacterStateManager();
    if (flags & 1) {
        int size = sizeof(hknpCharacterStateManager);
        if (m_memSizeAndFlags != static_cast<uint16_t>(0xffff))
            size = m_memSizeAndFlags;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap().blockFree(this, size);
    }
    return this;
}
}   // namespace ns_hknpCharacterStateManager_scalar_deleting_dtor
