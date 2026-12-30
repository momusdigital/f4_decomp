// hkVisualDebugger::getCurrentProcesses
// src: PC_PDB_2019 0x1419c65c0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkSocket.h"
#include "types/hkVisualDebuggerClient.h"

class hkProcess;

extern template void hkArrayBase<hkProcess*>::_insertAt(hkMemoryAllocator& alloc, int i, hkProcess* const* a, int numElems);

class hkServerProcessHandler {
public:
    char pad00[0x70];                    // 00
    hkArray<hkProcess*> m_processList;   // 70
};


class hkVisualDebugger : public hkReferencedObject {
public:
    void getCurrentProcesses(hkArray<hkProcess*>& process) const;

    char pad10[0x10];                          // 10
    hkArray<hkVisualDebuggerClient> m_clients; // 20
};

void hkVisualDebugger::getCurrentProcesses(hkArray<hkProcess*>& process) const
{
    int numClients = m_clients.getSize();
    for (int i = 0; i < numClients; ++i) {
        const hkVisualDebuggerClient& client = m_clients[i];
        if (client.m_processHandler != 0) {
            process.insertAt(process.getSize(), client.m_processHandler->m_processList.begin(), client.m_processHandler->m_processList.getSize());
        }
    }
}
