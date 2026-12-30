// Functions of Havok/physics/physics/dynamics/world/events/hknpEventDispatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"
#include "types/hkSecondaryCommandDispatcher.h"

// @f4 0x1417733c0  Havok/physics/physics/dynamics/world/events/hknpEventDispatcher.cpp:15
class WorldReadAccess {hknpThreadSafetyCheck* check;public:WorldReadAccess(hknpThreadSafetyCheck& value) : check(&value) {check->acquireReadAccess();}~WorldReadAccess() {check->releaseReadAccess();}};
struct hknpBodyManager {unsigned char prefix[16];hkArray<hknpBody> m_bodies;};
class hknpWorld
{
    unsigned char prefix[16];
    hknpBodyManager m_bodyManager;
    unsigned char other[1632];
    hknpThreadSafetyCheck m_threadSafetyCheck;
public:
    int getBodyCapacity() {WorldReadAccess guard(m_threadSafetyCheck);return m_bodyManager.m_bodies.getCapacity();}
};
class hknpSolverData;
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
    struct Entry {unsigned short m_nextEntry,m_eventType;void* m_signal;};
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    void* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    unsigned short m_firstFreeElement;
    hkArray<Entry> m_entryPool;
    hkArray<unsigned short> m_bodyToEntryMap;
public:
    hknpEventDispatcher(hknpWorld* world);
    virtual ~hknpEventDispatcher();
};
// src: PC_PDB_2019 0x1417733c0
hknpEventDispatcher::hknpEventDispatcher(hknpWorld* world)
{
    m_solverData=0;
    m_simulationThreadContext=0;
    m_commandWriter=0;
    m_world=world;
    m_firstFreeElement=0xffff;
    m_entryPool.reserve(256);
    m_bodyToEntryMap.setSize(m_world->getBodyCapacity(),static_cast<unsigned short>(0xffff));
}

