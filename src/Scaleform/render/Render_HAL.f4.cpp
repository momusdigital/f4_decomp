// Functions of Scaleform/render/Render_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <d3d11_1.h>

// @f4 0x142332c80  Scaleform/render/Render_HAL.cpp:416
namespace ns_Scaleform_Render_HAL_EndFrame {
namespace Scaleform {

class MemoryHeap {
    struct VTable {
        void* heapMethods[12];
        void (*Free)(MemoryHeap* heap, void* memory);
    };
    const VTable* pMethods;

public:
    void Free(void* memory) { pMethods->Free(this, memory); }
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
    struct DataDesc {
        size_t Size;
        volatile long RefCount;
    };
    uintptr_t HeapTypeBits;

public:
    String(const char* text);
    String(const String& other);
    ~String()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(HeapTypeBits & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }
};

namespace Render {

enum EventType { Event_Frame = 1 };

class RenderEvent {
public:
    virtual ~RenderEvent();
    virtual bool IsEnabled() const;
    virtual void Begin(String name);
    virtual void End();
};


class RenderSync {
public:
    virtual ~RenderSync();
    virtual void BeginFrame();
    virtual bool EndFrame();
};

class TextureManager {
    struct VTable {
        void* textureMethods[10];
        void (*EndFrame)(TextureManager* manager);
    };
    const VTable* pMethods;

public:
    void EndFrame() { pMethods->EndFrame(this); }
};

class MeshCache {
public:
    virtual ~MeshCache();
    virtual void Slot01();
    virtual void Slot02();
    virtual void BeginFrame();
    virtual void EndFrame();
};

class RenderBufferManager {
public:
    virtual ~RenderBufferManager();
    virtual void Slot01();
    virtual void Slot02();
    virtual void BeginFrame();
    virtual void EndFrame();
};

class HAL {
    struct VTable {
        void* preBufferMethods[19];
        RenderBufferManager* (*GetRenderBufferManager)(HAL* hal);
        void* preEventMethods[40];
        RenderEvent& (*GetEvent)(HAL* hal, EventType event);
        TextureManager* (*GetTextureManager)(const HAL* hal);
        MeshCache& (*GetMeshCache)(HAL* hal);
        void* preSyncMethods[2];
        RenderSync* (*GetRenderSync)(HAL* hal);
    };
    const VTable* GetMethods() const { return *reinterpret_cast<const VTable* const*>(this); }
    unsigned RefCount;
    unsigned RefCountPadding;
    unsigned HALState;
    enum StateFlags { Initialized = 1, InFrame = 2 };

    RenderSync* GetRenderSync() { return GetMethods()->GetRenderSync(this); }
    RenderBufferManager* GetRenderBufferManager() { return GetMethods()->GetRenderBufferManager(this); }
    MeshCache& GetMeshCache() { return GetMethods()->GetMeshCache(this); }
    TextureManager* GetTextureManager() const { return GetMethods()->GetTextureManager(this); }

public:
    RenderEvent& GetEvent(EventType event) { return GetMethods()->GetEvent(this, event); }
    virtual void EndFrame();
};

class ScopedFrameEnd {
    RenderEvent& Event;

public:
    ScopedFrameEnd(HAL& hal, String name, bool begin) : Event(hal.GetEvent(Event_Frame))
    {
        if (begin)
            Event.Begin(name);
    }
    ~ScopedFrameEnd() { Event.End(); }
};

// src: PC_PDB_2019 0x142332c80
void HAL::EndFrame()
{
    if ((HALState & (Initialized | InFrame)) != (Initialized | InFrame))
        return;

    ScopedFrameEnd event(*this, nullptr, false);
    if (GetRenderSync())
        GetRenderSync()->EndFrame();
    if (RenderBufferManager* buffers = GetRenderBufferManager())
        buffers->EndFrame();
    GetMeshCache().EndFrame();
    GetTextureManager()->EndFrame();
    HALState &= ~InFrame;
}

}
}
}   // namespace ns_Scaleform_Render_HAL_EndFrame

// @f4 0x142332d70  Scaleform/render/Render_HAL.cpp:876
namespace ns_Scaleform_Render_HAL_EndMaskSubmit {
// src: PC_PDB_2019 0x142332d70 (function name)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class String: the constructor from a C string and the copy constructor stay in the library; DataDesc with RefCount, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the positions of the events)
        enum EventType
        {
            Event_InitHAL,
            Event_Frame,
            Event_Scene,
            Event_BeginScene,
            Event_Display,
            Event_Clear,
            Event_Mask,
            Event_PopMask
        };

        // src: PDB 1.10.155 (class RenderEvent, virtual End at +0x18)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String eventName);
            virtual void End();
        };

        // src: PDB 1.10.155 (class ScopedRenderEvent, the event name travels as a String: it ends its event when the scope ends)
        class ScopedRenderEvent
        {
        public:
            ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
            {
                if (trigger)
                    EventObj.Begin(eventName);
            }
            ~ScopedRenderEvent() { EventObj.End(); }

        private:
            RenderEvent& EventObj;
        };

        // src: PDB 1.10.155 (class TextureManager, EndScene at slot 12; the other slots are named by their offset)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
        };

        // src: PDB 1.10.155 (class RefCountImplCore, vptr and RefCount)
        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        // src: PDB 1.10.155 (class HAL: HALState at +0x10; the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL : public RefCountImplCore
        {
        public:
            enum HALStateFlags
            {
                HS_InFrame = 0x00002,
                HS_InScene = 0x00004,
                HS_InDisplay = 0x00008,
                HS_DrawingMask = 0x00040,
                HS_SceneInDisplay = 0x00400
            };

            enum DepthStencilMode
            {
                DepthStencil_Disabled = 1,
                DepthStencil_StencilTestLessEqual = 5,
                DepthStencil_DepthWrite = 6,
                DepthStencil_DepthTestEqual = 7
            };

            enum RasterModeType
            {
                RasterMode_Solid,
                RasterMode_Wireframe,
                RasterMode_Point
            };

            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void EndMaskSubmit();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual RenderEvent& GetEvent(EventType type);
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void applyDepthStencilMode(DepthStencilMode mode, unsigned stencilRef) = 0;
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();
            virtual void applyRasterModeImpl(RasterModeType mode) = 0;


            void applyRasterMode(RasterModeType mode)
            {
                if (mode != AppliedSceneRasterMode)
                {
                    applyRasterModeImpl(mode);
                    AppliedSceneRasterMode = mode;
                }
            }

            unsigned HALState;
            unsigned char gap014[0x21d];
            bool StencilAvailable;                      // +0x231
            unsigned char gap232;
            bool DepthBufferAvailable;                  // +0x233
            unsigned char gap234[4];
            RasterModeType CurrentSceneRasterMode;      // +0x238
            RasterModeType AppliedSceneRasterMode;      // +0x23c
            unsigned char gap240[0x30];
            unsigned MaskStackTop;                      // +0x270
        };
    }

    void Render::HAL::EndMaskSubmit()
    {
        if ((HALState & (HS_InDisplay | HS_DrawingMask)) != (HS_InDisplay | HS_DrawingMask))
            return;

        ScopedRenderEvent GPUEvent(GetEvent(Event_Mask), 0, false);
        HALState &= ~HS_DrawingMask;
        if (StencilAvailable)
            applyDepthStencilMode(DepthStencil_StencilTestLessEqual, MaskStackTop);
        else if (DepthBufferAvailable)
            applyDepthStencilMode(DepthStencil_DepthTestEqual, 0);
        applyRasterMode(CurrentSceneRasterMode);
    }
}
}   // namespace ns_Scaleform_Render_HAL_EndMaskSubmit

// @f4 0x142332e50  Scaleform/render/Render_HAL.cpp:635
namespace ns_Scaleform_Render_HAL_EndScene {
// src: PC_PDB_2019 0x142332e50 (function name)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class String: the constructor from a C string and the copy constructor stay in the library; DataDesc with RefCount, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the positions of the events)
        enum EventType
        {
            Event_InitHAL,
            Event_Frame,
            Event_Scene,
            Event_BeginScene,
            Event_Display,
            Event_Clear,
            Event_Mask,
            Event_PopMask
        };

        // src: PDB 1.10.155 (class RenderEvent, virtual End at +0x18)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String eventName);
            virtual void End();
        };

        // src: PDB 1.10.155 (class ScopedRenderEvent, the event name travels as a String: it ends its event when the scope ends)
        class ScopedRenderEvent
        {
        public:
            ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
            {
                if (trigger)
                    EventObj.Begin(eventName);
            }
            ~ScopedRenderEvent() { EventObj.End(); }

        private:
            RenderEvent& EventObj;
        };

        // src: PDB 1.10.155 (class TextureManager, EndScene at slot 12; the other slots are named by their offset)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void EndScene();
        };

        // src: PDB 1.10.155 (class RefCountImplCore, vptr and RefCount)
        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        // src: PDB 1.10.155 (class HAL: HALState at +0x10; the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL : public RefCountImplCore
        {
        public:
            enum HALStateFlags
            {
                HS_InFrame = 0x00002,
                HS_InScene = 0x00004,
                HS_InDisplay = 0x00008,
                HS_DrawingMask = 0x00040,
                HS_SceneInDisplay = 0x00400
            };


            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void Flush();
            virtual void unknown048();
            virtual bool EndScene();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual RenderEvent& GetEvent(EventType type);
            virtual TextureManager* GetTextureManager() const = 0;
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void unknown298();


            unsigned HALState;
        };
    }

    bool Render::HAL::EndScene()
    {
        if ((HALState & (HS_InFrame | HS_InScene)) != (HS_InFrame | HS_InScene))
            return false;

        ScopedRenderEvent GPUEvent(GetEvent(Event_Scene), 0, false);
        Flush();
        if (GetTextureManager())
            GetTextureManager()->EndScene();
        HALState &= ~HS_InScene;
        return true;
    }
}
}   // namespace ns_Scaleform_Render_HAL_EndScene

// @f4 0x1423341b0  Scaleform/render/Render_HAL.cpp:983
namespace ns_Scaleform_Render_HAL_PushBlendMode {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p)
        {
            if (p)
                p->AddRef();
        }
        Ptr(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    template <int MinCapacity = 0, int Granularity = 4, bool NeverShrink = false>
    struct ArrayConstPolicy
    {
    };

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }
    };

    template <class T, int SID = 2, class SizePolicy = ArrayConstPolicy<0, 4, false> >
    class ArrayLH
    {
    public:
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace Render
    {
        enum BlendMode
        {
            Blend_None
        };

        class BlendPrimitive : public RefCountVImpl
        {
        public:
            BlendMode GetBlendMode() const { return Mode; }

            char Pad10[0x40];
            BlendMode Mode;
        };

        class RenderTarget
        {
        public:
            virtual void vf00();
            virtual void AddRef();
            virtual void Release();
        };

        class HAL
        {
        public:
            enum HALStateFlags
            {
                HS_InDisplay = 0x08,
                HS_InRenderTarget = 0x10
            };

            struct BlendStackEntry
            {
                Ptr<BlendPrimitive> pPrimitive;
                Ptr<RenderTarget> pRenderTarget;
                Ptr<RenderTarget> pLayerAlpha;
                bool NoLayerParent;
                bool OriginalSource;
            };

            virtual ~HAL();
            virtual void PushBlendMode(BlendPrimitive* prim);

            bool checkState(unsigned state, const char*)
            {
                if ((HALState & state) != state)
                    return false;
                return true;
            }
            void applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc);

            char Pad8[8];
            unsigned HALState;
            char Pad14[0x22c];
            ArrayLH<BlendStackEntry, 2, ArrayConstPolicy<0, 8, true> > BlendModeStack;
        };

        // src: PC_PDB_2019 0x1423341b0
        void HAL::PushBlendMode(BlendPrimitive* prim)
        {
            if (!checkState(HS_InDisplay, __FUNCTION__))
                return;

            BlendMode mode = prim->GetBlendMode();
            BlendStackEntry e = {prim};
            BlendModeStack.PushBack(e);
            applyBlendMode(mode, false, (HALState & HS_InRenderTarget) != 0);
        }
    }
}
}   // namespace ns_Scaleform_Render_HAL_PushBlendMode

// @f4 0x1423361c0  Scaleform/render/Render_HAL.cpp:542
namespace ns_Scaleform_Render_HAL_endDisplay {
// src: PC_PDB_2019 0x1423361c0 (function name)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual slot at +0x60 is the heap's free; every slot is named by its vtable offset)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void unknown048() = 0;
        virtual void unknown050() = 0;
        virtual void* unknown058(void* p, size_t newSize) = 0;
        virtual void unknown060(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class String: the constructor from a C string and the copy constructor stay in the library; DataDesc with RefCount, destructor)
    class String
    {
    public:
        struct DataDesc
        {
            size_t Size;
            long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }
        };

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the positions of the events)
        enum EventType
        {
            Event_InitHAL,
            Event_Frame,
            Event_Scene,
            Event_BeginScene,
            Event_Display,
            Event_Clear,
            Event_Mask,
            Event_PopMask
        };

        // src: PDB 1.10.155 (class RenderEvent, virtual End at +0x18)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String eventName);
            virtual void End();
        };

        // src: PDB 1.10.155 (class ScopedRenderEvent, the event name travels as a String: it ends its event when the scope ends)
        class ScopedRenderEvent
        {
        public:
            ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger = true) : EventObj(evt)
            {
                if (trigger)
                    EventObj.Begin(eventName);
            }
            ~ScopedRenderEvent() { EventObj.End(); }

        private:
            RenderEvent& EventObj;
        };

        // src: PDB 1.10.155 (class TextureManager, EndScene at slot 12; the other slots are named by their offset)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
        };

        // src: PDB 1.10.155 (class RefCountImplCore, vptr and RefCount)
        class RefCountImplCore
        {
        public:
            virtual ~RefCountImplCore();

            int RefCount;
        };

        // src: PDB 1.10.155 (class HAL: HALState at +0x10; the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL : public RefCountImplCore
        {
        public:
            enum HALStateFlags
            {
                HS_InFrame = 0x00002,
                HS_InScene = 0x00004,
                HS_InDisplay = 0x00008,
                HS_DrawingMask = 0x00040,
                HS_SceneInDisplay = 0x00400
            };


            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual bool EndScene();
            virtual void beginDisplay();
            virtual void endDisplay();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual RenderEvent& GetEvent(EventType type);
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual void endMaskDisplay();


            unsigned HALState;
        };
    }

    void Render::HAL::endDisplay()
    {
        if (!(HALState & HS_InDisplay))
            return;

        ScopedRenderEvent GPUEvent(GetEvent(Event_Display), 0, false);
        endMaskDisplay();
        if (HALState & HS_SceneInDisplay)
        {
            EndScene();
            HALState &= ~HS_SceneInDisplay;
        }
        HALState &= ~HS_InDisplay;
    }
}
}   // namespace ns_Scaleform_Render_HAL_endDisplay
