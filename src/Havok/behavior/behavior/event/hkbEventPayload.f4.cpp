// Functions of Havok/behavior/behavior/event/hkbEventPayload in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418720f0  Havok/behavior/behavior/event/hkbEventPayload.cpp:13
namespace ns_hkbEventPayloadList_dtor {
// Havok: destroys a list of event payloads, releasing the reference held on each one.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





// src: RTTI
class hkbEventPayload : public hkReferencedObject {
public:
};

// src: RTTI
class hkbEventPayloadList : public hkbEventPayload {
public:
    virtual ~hkbEventPayloadList();

    hkArray<hkbEventPayload*> m_payloads;  // src: Havok
};

// src: RTTI
hkbEventPayloadList::~hkbEventPayloadList()
{
    int numPayloads = m_payloads.getSize();
    for (int i = 0; i < numPayloads; i++) {
        if (m_payloads[i]) {
            m_payloads[i]->removeReference();
        }
    }
}
}   // namespace ns_hkbEventPayloadList_dtor
