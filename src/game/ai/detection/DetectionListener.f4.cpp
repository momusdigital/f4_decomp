// Functions of game/ai/detection/DetectionListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiPointer.h"
#include "types/ActorKnowledge.h"

// @f4 0x140f5f660  game/ai/detection/DetectionListener.cpp:17
namespace ns_DetectionCollector_ctor {
// src: PC_PDB_2019 0x140f5f660
// Game/AI/Detection/DetectionListener.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

extern unsigned int NiRefObject_ms_uiObjects;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};



class DetectionListener : public NiRefObject
{
public:
    virtual ~DetectionListener();
};

class DetectionCollector : public DetectionListener
{
public:
    DetectionCollector(unsigned int auiFlags);
    virtual ~DetectionCollector();

    BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> KnowledgeArray;
    unsigned int uiCount;
    unsigned int uiFlags;
};

DetectionCollector::DetectionCollector(unsigned int auiFlags) : uiCount(0), uiFlags(auiFlags)
{
}
}   // namespace ns_DetectionCollector_ctor

// @f4 0x140f5f6d0  game/ai/detection/DetectionListener.cpp:22
namespace ns_DetectionCollector_dtor {
extern volatile long NiRefObject_ms_uiObjects; // NiRefObject's count of live objects

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    // Counts the object out.
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    uint32_t m_uiRefCount;
};

// The member destroyed by DetectionCollector's destructor.  src: reasoned
struct DetectionCollectorMember {
    void* data;
};

// destructor of the member
void BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor(DetectionCollectorMember* member);

// src: RTTI (DetectionCollector)
class DetectionCollector : public NiRefObject {
public:
    virtual ~DetectionCollector();

    DetectionCollectorMember member;
};

// src: RTTI (DetectionCollector vtable, then NiRefObject's)
DetectionCollector::~DetectionCollector()
{
    BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor(&member);
}
}   // namespace ns_DetectionCollector_dtor
