#pragma once
// The members of hknpHybridBroadPhaseTaskContext by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpHybridBroadPhaseTaskContext
{
    void *m_simulationContext;   // 0x00
    void *m_broadPhase;   // 0x08
    void *m_bodies;   // 0x10
    void *m_previousAabbs;   // 0x18
    void *m_bodyManager;   // 0x20
    void *m_updateDirtyBodiesTask;   // 0x28
    char pad30[0xc0];
    void *m_finishUpdateTask;   // 0xf0
    void *m_newPairsStream;   // 0xf8
};
}
