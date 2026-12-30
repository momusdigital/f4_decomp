#pragma once
// The members of hkbBehaviorClient by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbBehaviorClient
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0xc];
    void *m_sendFunc;   // 0x18
    void *m_characters_m_data;   // 0x20
    int m_characters_m_size;   // 0x28
    int m_characters_m_capacityAndFlags;   // 0x2c
    void *m_listeners_m_data;   // 0x30
    int m_listeners_m_size;   // 0x38
    int m_listeners_m_capacityAndFlags;   // 0x3c
    void *m_linkedSymbolInfo_m_pntr;   // 0x40
    void *m_eventNameToIdMap_m_map_m_elem;   // 0x48
    int m_eventNameToIdMap_m_map_m_numElems;   // 0x50
    int m_eventNameToIdMap_m_map_m_hashMod;   // 0x54
    char pad58[0x8];
    void *m_variableNameToIdMap_m_map_m_elem;   // 0x60
    int m_variableNameToIdMap_m_map_m_numElems;   // 0x68
    int m_variableNameToIdMap_m_map_m_hashMod;   // 0x6c
    char pad70[0x8];
    unsigned char m_simulationState_m_storage;   // 0x78
    char pad79[0x7];
    unsigned __int64 m_selectedCharacterId;   // 0x80
};
}
