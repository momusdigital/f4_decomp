#include "f4_common.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/_RTL_CRITICAL_SECTION.h"

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

namespace Scaleform {

class Mutex
{
public:
    _RTL_CRITICAL_SECTION cs;

    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* mutex) { pMutex = mutex; pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

template <class C>
class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

namespace Render {

class Texture
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Unmap();
};

class DICommandQueue
{
public:
    char Header[0x70];
    Mutex QueueLock;
};

enum DrawableImageStateFlags
{
    DIState_Mapped = 0x3
};

class DrawableImage
{
public:
    void* vfptr;
    unsigned RefCount;
    Texture* volatile pTexture;  // shared with the render thread, read twice
    char Pad[0x2C];
    volatile unsigned DrawableImageState;
    bool Transparent;
    Ptr<DICommandQueue> pQueue;

protected:
    void unmapTextureRT();
};

// src: PC_PDB_2019 0x1422dd1c0
void DrawableImage::unmapTextureRT()
{
    Mutex::Locker lock(&pQueue->QueueLock);
    if ((DrawableImageState & DIState_Mapped) && pTexture)
    {
        pTexture->Unmap();
        DrawableImageState &= ~DIState_Mapped;
    }
}

}
}
