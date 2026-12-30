// hkVisualDebugger: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkStopwatch.h"

class hkClass;
class hkMemoryTrack;
class hkProcess;
class hkProcessContext;
class hkSocket;
class hkStreamReader;
class hkStreamWriter;
class hkStringBuf;
struct hkVisualDebuggerClient;
class hkVtableClassRegistry;

class hkVisualDebugger : public hkReferencedObject
{
public:
    virtual ~hkVisualDebugger();
    virtual void step(float);
    virtual void pollForNewClients();
    void serve(int);
    void capture(hkMemoryTrack *, hkMemoryTrack *);
    void capture(const char *);
    void shutdown();
    void clearDefaultAndRequiredProcesses();
    void addDefaultProcess(const char *);
    void removeDefaultProcess(const char *);
    void addTrackedObject(void *, const hkClass &, const char *, unsigned __int64);
    void removeTrackedObject(void *);
    void createRequiredAndDefaultProcessList(hkVisualDebuggerClient &, hkStringBuf &);
    hkProcess *getCurrentProcessByName(const char *) const;
    void addContext(hkProcessContext *);
    void addTrackedObjectCallback(void *, void *);
    void removeTrackedObjectCallback(void *);
    void SupressPollForNewClient(bool);
    void deleteClient(int);
    void createClient(hkSocket *, hkStreamReader *, hkStreamWriter *);
    void writeStep(int, float);

    hkSocket *m_server;   // 0x10
    bool s_SuppressPollForNewClients;   // 0x18
    __declspec(align(8)) uint8_t m_clients[0x10];   // hkArray<hkVisualDebuggerClient,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_contexts[0x10];   // hkArray<hkProcessContext *,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_trackedObjects[0x10];   // hkArray<hkVisualDebuggerTrackedObject,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_trackCallbacks[0x10];   // hkArray<void (__cdecl*)(void *,hkClass const *,hkBool,unsigned __int64,void *),hkContainer, 0x50
    __declspec(align(8)) uint8_t m_trackCallbackHandles[0x10];   // hkArray<void *,hkContainerHeapAllocator>, 0x60
    const hkVtableClassRegistry *m_classReg;   // 0x70
    __declspec(align(8)) uint8_t m_defaultProcesses[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x78
    __declspec(align(8)) uint8_t m_requiredProcesses[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x88
    hkBool m_amTimingFrame;   // 0x98
    hkStopwatch m_frameTimer;   // 0xa0
    hkBool m_overrideFrameTimeIfZero;   // 0xd0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void endCapture();
    void addRequiredProcess(const char *);
};   // 0xd8
