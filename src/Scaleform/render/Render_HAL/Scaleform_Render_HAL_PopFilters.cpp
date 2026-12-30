#include "f4_common.h"
#include <intrin.h>

// src: PC_PDB_2019 0x1423337f0 (function name)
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

    // src: PDB 1.10.155 (class RefCountVImpl: vptr and RefCount; AddRef and Release stay in the library)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        int RefCount;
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
            Event_PopMask,
            Event_unknown8,
            Event_unknown9,
            Event_unknown10,
            Event_unknown11,
            Event_Filter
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

        // src: PDB 1.10.155 (class FilterPrimitive: derived from the library's virtual reference-counted base)
        class FilterPrimitive : public RefCountVImpl
        {
        public:
            virtual ~FilterPrimitive();
        };

        // src: PDB 1.10.155 (class RenderTarget: the reference count is handled through two virtual slots)
        class RenderTarget
        {
        public:
            virtual ~RenderTarget();
            virtual void AddRef();
            virtual void Release();
        };

        // src: PDB 1.10.155 (class RenderQueueProcessor: the filter emit mode sits at +0x30)
        class RenderQueueProcessor
        {
        public:
            enum QueueProcessingFlags
            {
                QPF_All = 0
            };

            void SetQueueEmitFilter(unsigned mode) { EmitFilter = mode; }

            unsigned char unknown000[0x30];
            unsigned EmitFilter;
        };
    }

    // src: PDB 1.10.155 (class template Ptr: the smart pointer, the copy assignment takes the new reference before it drops the old one)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& src) : pObject(src.pObject) { if (pObject) pObject->AddRef(); }
        ~Ptr() { if (pObject) pObject->Release(); }

        Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (struct templates ArrayData, ArrayConstPolicy and class template ArrayBase: only what the filter stack needs)
    template <int MinCap, int Gran, bool NoShrink>
    struct ArrayConstPolicy
    {
        size_t Capacity;
    };

    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    template <class T, class AllocT, class PolicyT>
    struct ArrayData
    {
        typedef T ValueType;

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    template <class DataT>
    class ArrayBase
    {
    public:
        typedef typename DataT::ValueType ValueType;

        ValueType Pop();
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        size_t GetSize() const { return Data.Size; }

        DataT Data;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class HAL: HALState at +0x10; the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL : public RefCountImplCore
        {
        public:
            enum HALStateFlags
            {
                HS_DrawingFilter = 0x00080,
                HS_InCachedFilter = 0x00100,
                HS_InCachedBlend = 0x00200,
                HS_InCachedTarget = 0x00300
            };

            struct FilterStackEntry
            {
                Ptr<FilterPrimitive> pPrimitive;
                Ptr<RenderTarget> pRenderTarget;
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
            virtual void PopFilters();
            virtual void drawUncachedFilter(const FilterStackEntry& entry);
            virtual void drawCachedFilter(FilterPrimitive* prim);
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
            virtual RenderQueueProcessor& GetRQProcessor();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual bool shouldRenderFilters(const FilterPrimitive* prim) const;

            unsigned HALState;
            unsigned char unknown014[0x27c];
            ArrayBase<ArrayData<FilterStackEntry, AllocatorLH<FilterStackEntry, 2>, ArrayConstPolicy<0, 8, true> > > FilterStack;   // +0x290
            int CacheableIndex;                         // +0x2a8
        };
    }

    void Render::HAL::PopFilters()
    {
        if (!shouldRenderFilters(FilterStack.Back().pPrimitive))
        {
            FilterStack.Pop();
            return;
        }

        FilterStackEntry e;
        e = FilterStack.Pop();

        if ((HALState & HS_InCachedBlend) ||
            ((HALState & HS_InCachedFilter) && CacheableIndex < (int)FilterStack.GetSize()))
            return;

        {
            ScopedRenderEvent GPUEvent(GetEvent(Event_Filter), __FUNCTION__, false);
            CacheableIndex = -1;
            if (HALState & HS_InCachedTarget)
            {
                drawCachedFilter(e.pPrimitive);
                GetRQProcessor().SetQueueEmitFilter(RenderQueueProcessor::QPF_All);
                HALState &= ~HS_InCachedTarget;
            }
            else
            {
                drawUncachedFilter(e);
            }

            if (FilterStack.GetSize() == 0)
                HALState &= ~HS_DrawingFilter;
        }
    }
}
