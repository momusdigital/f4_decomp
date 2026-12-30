// src: PC_PDB_2019 0x140195f40
#include "f4_common.h"

extern "C" {
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void (*lambda_b53adc36_operator_call_data)(void*);
}

class BSFixedString {
public:
    ~BSFixedString();
    void* m_pData;
};

void f4_free(void* p);

class MemoryManager {
public:
    void Deallocate(void* p, bool b);
protected:
    static void UpdateInitState(char* base, unsigned int* fence);
    friend void f4_free(void* p);
};

void f4_free(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
}

inline void operator delete(void* p)
{
    f4_free(p);
}

namespace BSResource {

class Location {
public:
    virtual ~Location()
    {
        if (m_bOwned)
            lambda_b53adc36_operator_call_data(this);
    }
protected:
    bool m_bOwned;
};

class LooseFileLocation : public Location {
public:
    virtual ~LooseFileLocation();

    BSFixedString Prefix;
    unsigned int uiMinimumAsyncPacketSize;
    bool bAsyncSupported;
};

LooseFileLocation::~LooseFileLocation()
{
}

}
