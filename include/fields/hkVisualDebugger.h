#pragma once
// The members of hkVisualDebugger by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkVisualDebugger
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_server;   // 0x10
    bool s_SuppressPollForNewClients;   // 0x18
    char pad19[0x7];
    void *m_clients_m_data;   // 0x20
    int m_clients_m_size;   // 0x28
    int m_clients_m_capacityAndFlags;   // 0x2c
    void *m_contexts_m_data;   // 0x30
    int m_contexts_m_size;   // 0x38
    int m_contexts_m_capacityAndFlags;   // 0x3c
    void *m_trackedObjects_m_data;   // 0x40
    int m_trackedObjects_m_size;   // 0x48
    int m_trackedObjects_m_capacityAndFlags;   // 0x4c
    void *m_trackCallbacks_m_data;   // 0x50
    int m_trackCallbacks_m_size;   // 0x58
    int m_trackCallbacks_m_capacityAndFlags;   // 0x5c
    void *m_trackCallbackHandles_m_data;   // 0x60
    int m_trackCallbackHandles_m_size;   // 0x68
    int m_trackCallbackHandles_m_capacityAndFlags;   // 0x6c
    void *m_classReg;   // 0x70
    void *m_defaultProcesses_m_data;   // 0x78
    int m_defaultProcesses_m_size;   // 0x80
    int m_defaultProcesses_m_capacityAndFlags;   // 0x84
    void *m_requiredProcesses_m_data;   // 0x88
    int m_requiredProcesses_m_size;   // 0x90
    int m_requiredProcesses_m_capacityAndFlags;   // 0x94
    char m_amTimingFrame_m_bool;   // 0x98
    char pad99[0x7];
    unsigned __int64 m_frameTimer_m_ticks_at_start;   // 0xa0
    unsigned __int64 m_frameTimer_m_ticks_total;   // 0xa8
    unsigned __int64 m_frameTimer_m_ticks_at_split;   // 0xb0
    unsigned __int64 m_frameTimer_m_split_total;   // 0xb8
    char m_frameTimer_m_running_flag_m_bool;   // 0xc0
    char padc1[0x3];
    int m_frameTimer_m_num_timings;   // 0xc4
    void *m_frameTimer_m_name;   // 0xc8
    char m_overrideFrameTimeIfZero_m_bool;   // 0xd0
    char padd1[0x7];
};
}
