// Functions of gamebryo/corelibs/nimain/NiColorExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141bd0fa0  gamebryo/corelibs/nimain/NiColorExtraData.cpp:64
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned int etMemContextS;

class MemoryManager
{
public:
    // The engine heap lives in a static buffer that is constructed on first use.
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// Sets the thread's memory context for the lifetime of the object.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    unsigned int uiPrevious;
};

class NiMemObject
{
public:
    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

class NiColorA
{
public:
    NiColorA(float afR = 0.0f, float afG = 0.0f, float afB = 0.0f, float afA = 0.0f) : r(afR), g(afG), b(afB), a(afA) {}

    float r;
    float g;
    float b;
    float a;
};

extern NiColorA NiColorA_BLACK;

class NiRefObject : public NiMemObject
{
public:
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;
};

class NiObject : public NiRefObject
{
};

class NiExtraData : public NiObject
{
public:
    NiExtraData();

    void* m_kName;
};

class NiColorExtraData : public NiExtraData
{
public:
    NiColorExtraData() { m_kColorA = NiColorA_BLACK; }

    static NiObject* CreateObject();

    NiColorA m_kColorA;
};

// src: PC_PDB_2019 0x141bd0fa0
NiObject* NiColorExtraData::CreateObject()
{
    ScopedMemoryContext kContext(0x3c);
    return new NiColorExtraData;
}
