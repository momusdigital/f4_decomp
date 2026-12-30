// Functions of Havok/behavior/utilities/classes/reflections/hkbPoseStoringGeneratorOutputListenerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141deee30
namespace ns_hkbPoseStoringGeneratorOutputListener_StoredPose_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;





// src: Havok (hkReferencedObject)
class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    static void operator delete(void* p, size_t numBytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
        int size = object->m_memSizeAndFlags == 0xffff ? (int)numBytes : object->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    int16_t  m_referenceCount;   // 08
    uint16_t m_memSizeAndFlags;  // 0a 0xffff: allocated with the class size
};

class hkbNode;

// src: PC_PDB_2019 (hkbPoseStoringGeneratorOutputListener)
class hkbPoseStoringGeneratorOutputListener
{
public:
    // src: PC_PDB_2019 (hkbPoseStoringGeneratorOutputListener::StoredPose)
    class StoredPose : public hkReferencedObject
    {
    public:
        StoredPose* ScalarDeletingDestructor(unsigned int flags);

        hkbNode* m_node;                                              // 10
        hkArray<hkQsTransformf, hkContainerHeapAllocator> m_pose;     // 18
        hkQsTransformf m_worldFromModel;                              // 30
        bool m_isPoseValid;                                           // 60
    };
};

// src: PC_PDB_2019 0x141deee30 (virtual slot 0, scalar deleting destructor)
hkbPoseStoringGeneratorOutputListener::StoredPose* hkbPoseStoringGeneratorOutputListener::StoredPose::ScalarDeletingDestructor(unsigned int flags)
{
    this->StoredPose::~StoredPose();
    if (flags & 1)
        operator delete(this, sizeof(StoredPose));
    return this;
}
}   // namespace ns_hkbPoseStoringGeneratorOutputListener_StoredPose_scalar_deleting_dtor
