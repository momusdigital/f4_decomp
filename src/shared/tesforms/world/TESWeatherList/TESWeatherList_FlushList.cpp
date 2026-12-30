#include "f4_common.h"
#include "BSSimpleList.h"
#include "types/WeatherEntry.h"

// src: PC_PDB_2019 0x14048f570 (Shared/TESForms/World/TESWeatherList.cpp)
// TESWeatherList::FlushList: frees every weather entry, then removes all list nodes.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (global operator delete forwards to the memory manager)
inline void operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}


// BSSimpleList<WeatherEntry*>::RemoveAll(void (*)(BSSimpleList<WeatherEntry*>*, void*), void*)
void BSSimpleList_WeatherEntry_RemoveAll(BSSimpleList<WeatherEntry*>* apList, void (*apDeleteFunc)(BSSimpleList<WeatherEntry*>*, void*),
                   void* apUserData);

class TESWeatherList : public BSSimpleList<WeatherEntry*>
{
public:
    void FlushList();
};

void TESWeatherList::FlushList()
{
    for (BSSimpleList<WeatherEntry*>* pNode = this; pNode; pNode = pNode->m_pkNext)
        delete pNode->m_item;

    while (m_pkNext)
    {
        BSSimpleList<WeatherEntry*>* pNext = m_pkNext->m_pkNext;
        m_pkNext->m_pkNext = 0;
        if (m_pkNext)
        {
            BSSimpleList<WeatherEntry*>* pNode = m_pkNext;
            BSSimpleList_WeatherEntry_RemoveAll(pNode, 0, 0);
            operator delete(pNode);
        }
        m_pkNext = pNext;
    }
    m_item = 0;
}
