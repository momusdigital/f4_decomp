#include "f4_common.h"
#include "Setting.h"

extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

extern "C" __declspec(dllimport) int __stdcall _stricmp(const char*, const char*);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);

struct MemoryContextScope
{
    uint32_t saved;
    MemoryContextScope(uint32_t ctx)
    {
        saved = etMemContextS;
        etMemContextS = ctx;
    }
    ~MemoryContextScope()
    {
        etMemContextS = saved;
    }
};

void SettingCollectionList<Setting>::Add(Setting* apSetting)
{
    MemoryContextScope scope(0x63);

    BSSimpleList<Setting*>* list = &SettingsA;
    BSSimpleList<Setting*>* node = (list->m_pkNext != 0 || list->m_item != 0) ? &SettingsA : 0;
    while (node != 0)
    {
        const char* k1 = (&node->m_item)[0]->pKey;
        const char* k2 = (&apSetting->pKey)[0];
        if (_stricmp(k1, k2) == 0)
            return;
        node = node->m_pkNext;
    }

    if (apSetting != 0)
    {
        if (list->m_item != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x10, 0, 0);
            BSSimpleList<Setting*>* newNode;
            if (memory != 0)
            {
                newNode = (BSSimpleList<Setting*>*)memory;
                newNode->m_item = list->m_item;
                newNode->m_pkNext = 0;
            }
            else
            {
                newNode = 0;
            }
            newNode->m_pkNext = list->m_pkNext;
            list->m_pkNext = newNode;
        }
        list->m_item = apSetting;
    }
}
