// Functions of bspathfinding/MovementAgentActorAvoider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/IMovementPlannerAgent.h"
#include "shared/IMovementPathManagerAgent.h"
#include "IMovementState.h"
#include "types/MovementAgent.h"

// @f4 0x142543c00  bspathfinding/MovementAgentActorAvoider.cpp:175
// MovementAgentActorAvoider_dtor: 240 bytes.
// Real name (PC_PDB_2019): MovementAgentActorAvoider::~MovementAgentActorAvoider
// Declaration: virtual MovementAgentActorAvoider::~MovementAgentActorAvoider()
// Decorated: ??1MovementAgentActorAvoider@@UEAA@XZ
// Original source file: BSPathfinding/MovementAgentActorAvoider.cpp
// Tag it: // src: PC_PDB_2019 0x142543c00   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x142543c00` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// IPipelineStageInterface destructors (two folded copies, not bound yet).
void IMovementInterface_dtor(void* object);
void IPipelineStageInterface_dtor(void* object);

extern char IMovementQueryActorAvoidance_TypeString[];   // agent registration key

// src: PC_PDB_2019 (BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>)
class AvoidActorInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~AvoidActorInfoArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: PC_PDB_2019 (BSPathingRequest, BSIntrusiveRefCounted at +08)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>)
class BSPathingRequestPtr
{
public:
    ~BSPathingRequestPtr()
    {
        BSPathingRequest* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }

    BSPathingRequest* pObject;
};

// src: PC_PDB_2019 (IMovementControllerRegisterInterface)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterAgent0();
    virtual void RegisterAgent1();
    virtual void RegisterAgent2();
    virtual void UnregisterAgent(const void* apKey);   // slot 4
};

// src: PC_PDB_2019 (MovementAgent)



// src: RTTI (IMovementQueryActorAvoidance)
class IMovementQueryActorAvoidance
{
public:
    virtual ~IMovementQueryActorAvoidance() { IMovementInterface_dtor(this); }
};

// src: PC_PDB_2019 (MovementAgentActorAvoider)
class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent,
                                  public IMovementQueryActorAvoidance
{
public:
    virtual ~MovementAgentActorAvoider();

    unsigned int MyID;                                          // 30
    IMovementControllerRegisterInterface* pRegisterInterface;   // 38
    BSPathingRequestPtr spRequest;                              // 40
    AvoidActorInfoArray AvoidActorsA;                           // 48
    int Priority;                                               // 60
    int eState;                                                 // 68
};

// src: PC_PDB_2019 0x142543c00
MovementAgentActorAvoider::~MovementAgentActorAvoider()
{
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterAgent(IMovementQueryActorAvoidance_TypeString);
        pRegisterInterface = 0;
    }
}
