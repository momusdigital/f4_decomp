#pragma once
// The members of hkServerDebugDisplayHandler by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkServerDebugDisplayHandler
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0xc];
    char m_selectable_m_bool;   // 0x18
    char pad19[0x7];
    void *m_inStream;   // 0x20
    void *m_outStream;   // 0x28
    void *m_displayHandler;   // 0x30
    void *m_processHandler;   // 0x38
    char pad40[0x8];
    void *m_outstreamLock;   // 0x48
    void *m_geometriesAwaitingRequests_m_data;   // 0x50
    int m_geometriesAwaitingRequests_m_size;   // 0x58
    int m_geometriesAwaitingRequests_m_capacityAndFlags;   // 0x5c
    void *m_geometriesAwaitingDeparture_m_data;   // 0x60
    int m_geometriesAwaitingDeparture_m_size;   // 0x68
    int m_geometriesAwaitingDeparture_m_capacityAndFlags;   // 0x6c
    void *m_continueData;   // 0x70
    void *m_hashCountMap_m_map_m_elem;   // 0x78
    int m_hashCountMap_m_map_m_numElems;   // 0x80
    int m_hashCountMap_m_map_m_hashMod;   // 0x84
    int m_simpleShapesPerPart;   // 0x88
    int m_simpleShapesPerFrame;   // 0x8c
    char m_sendHashes_m_bool;   // 0x90
    char pad91[0x7];
};
}
