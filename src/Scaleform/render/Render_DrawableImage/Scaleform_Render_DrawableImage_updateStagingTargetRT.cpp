// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::updateStagingTargetRT
// src: PC_PDB_2019 0x1422dd320
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Atomic.h:733), DrawableImageState (Render/Render_DrawableImage.h:349).
#include "f4_common.h"

extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
}

namespace Scaleform {

namespace Render {

class Fence;
class RenderSync {
public:
    Fence* InsertFence();
};
class Fence {
public:
    void* Data;
    unsigned short RefCount;
    unsigned char HasData;
    void AddRef() { RefCount++; }
    void Release();
};
class HAL {
public:
    virtual void hv0();
    virtual void hv1();
    virtual void hv2();
    virtual void hv3();
    virtual void hv4();
    virtual void hv5();
    virtual void hv6();
    virtual void hv7();
    virtual void hv8();
    virtual void hv9();
    virtual void hv10();
    virtual void hv11();
    virtual void hv12();
    virtual void hv13();
    virtual void hv14();
    virtual void hv15();
    virtual void hv16();
    virtual void hv17();
    virtual void hv18();
    virtual void hv19();
    virtual void hv20();
    virtual void hv21();
    virtual void hv22();
    virtual void hv23();
    virtual void hv24();
    virtual void hv25();
    virtual void hv26();
    virtual void hv27();
    virtual void hv28();
    virtual void hv29();
    virtual void hv30();
    virtual void hv31();
    virtual void hv32();
    virtual void hv33();
    virtual void hv34();
    virtual void hv35();
    virtual void hv36();
    virtual void hv37();
    virtual void hv38();
    virtual void hv39();
    virtual void hv40();
    virtual void hv41();
    virtual void hv42();
    virtual void hv43();
    virtual void hv44();
    virtual void hv45();
    virtual void hv46();
    virtual void hv47();
    virtual void hv48();
    virtual void hv49();
    virtual void hv50();
    virtual void hv51();
    virtual void hv52();
    virtual void hv53();
    virtual void hv54();
    virtual void hv55();
    virtual void hv56();
    virtual void hv57();
    virtual void hv58();
    virtual void hv59();
    virtual void hv60();
    virtual void hv61();
    virtual void hv62();
    virtual void hv63();
    virtual void hv64();
    virtual RenderSync* GetRenderSync();
};
class Renderer2D;
class TextureManager;
typedef size_t ThreadId;
struct Interfaces {
    TextureManager* pTextureManager;
    HAL*            pHAL;
    Renderer2D*     pRenderer2D;
    ThreadId        RenderThreadID;
    Interfaces(TextureManager* pmanager = 0, HAL* hal = 0, Renderer2D* r2d = 0, ThreadId rtid = 0)
        : pTextureManager(pmanager), pHAL(hal), pRenderer2D(r2d), RenderThreadID(rtid)
    { }
};
class ThreadCommandQueue {
public:
    virtual ~ThreadCommandQueue() {}
    virtual void v1();
    virtual void GetRenderInterfaces(Interfaces* p);
};
class RenderTargetData;
class RenderTarget {
public:
    char pad[0x20];
    RenderTargetData* pRenderTargetData;
    RenderTargetData* GetRenderTargetData() const { return pRenderTargetData; }
};
class Texture {
public:
    virtual ~Texture() {}
    virtual void tv1();
    virtual void tv2();
    virtual void tv3();
    virtual void tv4();
    virtual void tv5();
    virtual void tv6();
    virtual void tv7();
    virtual void tv8();
    virtual void tv9();
    virtual void tv10();
    virtual void tv11();
    virtual void tv12();
    virtual void tv13();
    virtual void Unmap();
    virtual void tv15();
    virtual void UpdateStagingData(RenderTargetData* prtdata);
};
class DICommandQueue {
public:
    char pad[0x70];
    struct { char cs[40]; } QueueLock;
};
class DrawableImageContext {
public:
    char pad[0x150];
    ThreadCommandQueue* pRTCommandQueue;
    char pad2[0x1a0 - 0x158];
    Interfaces IDefaults;
    void GetRenderInterfacesRT(Interfaces* p)
    {
        pRTCommandQueue->GetRenderInterfaces(p);
        if (IDefaults.pTextureManager)
            p->pTextureManager = IDefaults.pTextureManager;
        if (IDefaults.pHAL)
            p->pHAL = IDefaults.pHAL;
        if (IDefaults.pRenderer2D)
            p->pRenderer2D = IDefaults.pRenderer2D;
        if (IDefaults.RenderThreadID)
            p->RenderThreadID = IDefaults.RenderThreadID;
    }
};
template<class T> class AtomicPtr {
public:
    T* volatile Value;
    inline T* operator->() const { return Value; }
    inline operator T*() const { return Value; }
};
template<class C> class Ptr {
public:
    C* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
    Ptr& operator=(C* p) { if (p) p->AddRef(); if (pObject) pObject->Release(); pObject = p; return *this; }
    operator C*() const { return pObject; }
};
}

class Lock {
public:
    char cs[40];
    class Locker {
    public:
        Lock* pLock;
        Locker(Lock* plock) : pLock(plock) { EnterCriticalSection(pLock); }
        ~Locker() { LeaveCriticalSection(pLock); }
    };
};

namespace Render {

class DrawableImage {
public:
    char pad0[0x10];
    AtomicPtr<Texture> pTexture;
    char pad1[0x44 - 0x18];
    volatile unsigned DrawableImageState;
    char pad2[0x50 - 0x48];
    DICommandQueue* pQueueRaw;
    char pad3[0xb0 - 0x58];
    DrawableImageContext* pContext;
    RenderTarget* pRT;
    Ptr<Fence> pFence;

    enum { DIState_Mapped = 1, DIState_MappedRead = 2 };
    bool isMapped() const { return (DrawableImageState & (DIState_Mapped|DIState_MappedRead)) != 0; }
    void unmapTextureRT();
    void updateStagingTargetRT();
};

inline void DrawableImage::unmapTextureRT()
{
    Lock::Locker lock((Lock*)&pQueueRaw->QueueLock);
    if (isMapped() && pTexture)
    {
        pTexture->Unmap();
        DrawableImageState &= ~(DIState_Mapped|DIState_MappedRead);
    }
}

void DrawableImage::updateStagingTargetRT()
{
    if ( pTexture )
    {
        Interfaces rifs;
        pContext->GetRenderInterfacesRT(&rifs);

        unmapTextureRT();
        pTexture->UpdateStagingData(pRT->GetRenderTargetData());

        if (rifs.pHAL->GetRenderSync())
            pFence = rifs.pHAL->GetRenderSync()->InsertFence();
    }
}

}}
