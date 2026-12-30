#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// src: PC_PDB_2019 0x1423f5030 (function name, parameter names, local names)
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
        virtual void* unknown058(void*, size_t) = 0;
        virtual void unknown060(void*) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class, the base of the library's heap-allocated classes)
    class NewOverrideBase
    {
    public:
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->unknown060(p); }
    };

    // src: PDB 1.10.155 (class String: the constructor from a C string stays in the library; the string is passed by value)
    class String
    {
    public:
        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        struct DataDesc
        {
            size_t Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedExchangeAdd(&RefCount, -1) - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->unknown060(this);
            }
        };
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }

        size_t HeapTypeBits;
    };

    // src: PDB 1.10.155 (class template ListNode: the links of an intrusive list, also seen as plain pointers)
    template <class T>
    struct ListNode
    {
        union
        {
            T* pPrev;
            void* pVoidPrev;
        };
        union
        {
            T* pNext;
            void* pVoidNext;
        };

        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = reinterpret_cast<T*>(~size_t(0));
            pNext = reinterpret_cast<T*>(~size_t(0));
        }
    };

    // src: PDB 1.10.155 (class template List: an intrusive circular list around its root node)
    template <class T, class Link = T>
    class List
    {
    public:
        typedef T ValueType;

        List() { Root.pNext = Root.pPrev = (ValueType*)&Root; }

        void Clear() { Root.pNext = Root.pPrev = (ValueType*)&Root; }

        ValueType* GetFirst() { return Root.pNext; }
        bool IsEmpty() const { return Root.pVoidNext == (const T*)(const Link*)&Root; }

        void PushBack(ValueType* p)
        {
            p->pPrev = Root.pPrev;
            p->pNext = (ValueType*)&Root;
            Root.pPrev->pNext = p;
            Root.pPrev = p;
        }

        ListNode<Link> Root;
    };

    // src: PDB 1.10.155 (class template Ptr: the smart pointer; built from a pointer it takes a reference, assignment takes the new one first)
    template <class Obj>
    class Ptr
    {
    protected:
        Obj* pObject;

    public:
        Ptr() : pObject(0) {}
        Ptr(Obj& object) : pObject(&object) {}
        Ptr(Obj* pobj)
        {
            if (pobj) pobj->AddRef();
            pObject = pobj;
        }
        Ptr(const Ptr<Obj>& src)
        {
            if (src.pObject) src.pObject->AddRef();
            pObject = src.pObject;
        }
        ~Ptr()
        {
            if (pObject) pObject->Release();
        }

        bool operator==(const Ptr& other) const { return pObject == other.pObject; }
        bool operator!=(const Ptr& other) const { return pObject != other.pObject; }
        bool operator==(Obj* pother) const { return pObject == pother; }
        bool operator!=(Obj* pother) const { return pObject != pother; }

        const Ptr<Obj>& operator=(const Ptr<Obj>& src)
        {
            if (src) src->AddRef();
            if (pObject) pObject->Release();
            pObject = src;
            return *this;
        }
        const Ptr<Obj>& operator=(Obj* psrc)
        {
            if (psrc) psrc->AddRef();
            if (pObject) pObject->Release();
            pObject = psrc;
            return *this;
        }

        Obj* GetPtr() const { return pObject; }
        Obj& operator*() const { return *pObject; }
        Obj* operator->() const { return pObject; }
        operator Obj*() const { return pObject; }
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum EventType, the one event used here)
        enum EventType
        {
            Event_DrawableImage = 0xf
        };

        // src: PDB 1.10.155 (class template Size: the converting operator builds the other element type from the two members)
        template <class T>
        class Size
        {
        public:
            T Width;
            T Height;

            Size() {}
            Size(T newWidth, T newHeight) { SetSize(newWidth, newHeight); }
            Size(const Size<T>& sz) { SetSize(sz.Width, sz.Height); }

            void SetSize(T newWidth, T newHeight) { Width = newWidth; Height = newHeight; }

            template <class Other>
            operator Size<Other>() const { return Size<Other>((Other)Width, (Other)Height); }
        };

        // src: PDB 1.10.155 (class template RectData: the corners)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        // src: PDB 1.10.155 (class template Rect: built from a size it starts at the origin; the converting operator builds the other element type)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(const Rect<T>& rc) { SetRect(rc); }
            Rect(const Size<T>& sz) { SetRect(sz); }
            Rect(T leftEdge, T topEdge, T rightEdge, T bottomEdge) { SetRect(leftEdge, topEdge, rightEdge, bottomEdge); }

            void SetRect(T leftEdge, T topEdge, T rightEdge, T bottomEdge) { x1 = leftEdge; y1 = topEdge; x2 = rightEdge; y2 = bottomEdge; }
            void SetRect(const Size<T>& sz) { SetRect(0, 0, sz.Width, sz.Height); }
            void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            template <class Other>
            operator Rect<Other>() const { return Rect<Other>((Other)x1, (Other)y1, (Other)x2, (Other)y2); }
        };
        typedef Rect<float> RectF;

        // src: PDB 1.10.155 (class Color: the channels as one word)
        class Color
        {
        public:
            Color(unsigned long raw32) : Raw(raw32) {}
            Color(const Color& c) : Raw(c.Raw) {}

            unsigned long Raw;
        };

        // src: PDB 1.10.155 (class Viewport: the buffer size, the view rectangle, the scissor rectangle and the flags)
        class Viewport
        {
        public:
            enum
            {
                View_IsRenderTexture = 1
            };

            Viewport(Size<int> bufferSize, Rect<int> view, unsigned flags = 0)
            {
                BufferWidth = bufferSize.Width;
                BufferHeight = bufferSize.Height;
                Left = view.x1;
                Top = view.y1;
                Width = view.x2 - view.x1;
                Height = view.y2 - view.y1;
                Flags = flags;
                ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
            }

            int BufferWidth;
            int BufferHeight;
            int Left;
            int Top;
            int Width;
            int Height;
            int ScissorLeft;
            int ScissorTop;
            int ScissorWidth;
            int ScissorHeight;
            unsigned Flags;
        };

        // src: PDB 1.10.155 (class RenderEvent, Begin at +0x10 takes the name as a String, End at +0x18)
        class RenderEvent
        {
        public:
            virtual ~RenderEvent();
            virtual int unknown008() const;
            virtual void Begin(String);
            virtual void End();
        };

        class RenderTarget;
        class RenderSync;

        // src: PDB 1.10.155 (class Fence: reference count at +8; Release stays in the library)
        class Fence
        {
        public:
            void* Data;
            unsigned short RefCount;
            unsigned char HasData;

            void AddRef() { RefCount++; }
            void Release();
        };

        // src: PDB 1.10.155 (class RenderSync: InsertFence stays in the library)
        class RenderSync
        {
        public:
            Fence* InsertFence();
        };

        // src: PDB 1.10.155 (class HAL: the virtual slots are named by the library's names where used here, the others by their offset)
        class HAL
        {
        public:
            enum
            {
                HS_InFrame = 0x2,
                HS_InScene = 0x4,
                HS_InDisplay = 0x8
            };
            enum PushRenderTargetFlags
            {
                PRT_NoClear = 1,
                PRT_Resolve = 2
            };

            virtual ~HAL();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual bool BeginFrame();
            virtual void EndFrame();
            virtual void unknown038();
            virtual void unknown040();
            virtual bool BeginScene();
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
            virtual void PushRenderTarget(const RectF&, RenderTarget*, unsigned = 0, Color = 0);
            virtual void PopRenderTarget(unsigned = 0);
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
            virtual RenderEvent& GetEvent(EventType);
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual RenderSync* GetRenderSync();

            unsigned GetHALState() const { return HALState; }
            void BeginDisplay(Color, const Viewport&);
            void EndDisplay();

            int RefCount;
            unsigned char gap00c[4];
            unsigned HALState;
            unsigned char gap014[0x400];
        };

        class DrawableImage;
        class DICommandQueue;
        class DICommandSet;

        // src: PDB 1.10.155 (class DICommandContext: the renderer pointer, then the HAL)
        struct DICommandContext
        {
            void* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (class DrawableImage: the slots are named by their offset where not used here; the render target at +0xb8, the fence at +0xc0)
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
            virtual void Release();
            virtual void unknown018();
            virtual void unknown020();
            virtual Size<unsigned long> GetSize() const;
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
            virtual RenderTarget* GetRenderTarget() const;

            friend class DICommandSet;

        protected:
            bool isRenderableRT() const { return pRT != 0; }
            bool ensureRenderableRT();

        public:
            unsigned char gap008[0xb0];
            RenderTarget* pRT;
            Ptr<Fence> pFence;
        };

        // src: PDB 1.10.155 (class DICommand: the image pointer at +8; ExecuteRT stays in the library)
        class DICommand
        {
        public:
            enum RenderCaps
            {
                RC_CPU = 1,
                RC_GPU = 2,
                RC_GPUPreference = 4,
                RC_GPU_NoRT = 8
            };

            virtual ~DICommand();
            virtual int GetType() const = 0;
            virtual unsigned GetCPUCaps() const = 0;
            virtual unsigned GetRenderCaps() const;
            virtual unsigned GetSize() const = 0;

            void ExecuteRT(DICommandContext&) const;

            Ptr<DrawableImage> pImage;
        };

        // src: PDB 1.10.155 (struct DIQueuePage: a list node, the command buffer, the fill offset)
        struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase
        {
            unsigned char Buffer[496];
            unsigned Offset;
            unsigned CaptureFrameId;

            DICommand* getFirst() { return Offset ? ((DICommand*)Buffer) : 0; }
            DICommand* getNext(DICommand* prevCommand)
            {
                unsigned long long stride = prevCommand->GetSize();
                unsigned char* following = ((unsigned char*)prevCommand) + stride;
                if ((unsigned char*)following >= (Buffer + Offset))
                    return 0;
                return (DICommand*)following;
            }
            DICommand* destroyAndGetNext(DICommand* prevCommand)
            {
                DICommand* following = getNext(prevCommand);
                prevCommand->~DICommand();
                return following;
            }
        };

        // src: PDB 1.10.155 (class DICommandQueue: the free page list is the fourth of the queues; the free count at +0xe4)
        class DICommandQueue
        {
            friend class DICommandSet;

        protected:
            void updateCPUModifiedImagesRT();
            void updateGPUModifiedImagesRT();

            void freePage(DIQueuePage* page);

        public:
            unsigned char gap000[0xa0];
            List<DIQueuePage> Queues[4];
            unsigned CaptureFrameId;
            unsigned FreePageCount;
        };

        // src: PDB 1.10.155 (class DICommandSet: the queue and the list of pages)
        class DICommandSet
        {
        public:
            void ExecuteCommandsRT(DICommandContext& context);

            DICommandQueue* pQueue;
            List<DIQueuePage> QueueList;
        };

        // src: PDB 1.10.155 (class ExecuteCommandsRTSceneManagement: the HAL, and whether the scene was opened, the frame was open, the scene was open)
        class ExecuteCommandsRTSceneManagement
        {
        public:
            ExecuteCommandsRTSceneManagement(HAL& h) : hal(h), SceneHandled(false), WasInFrame(true), WasInScene(false) {}

            void OpenScene()
            {
                if (!SceneHandled)
                {
                    if ((hal.GetHALState() & HAL::HS_InScene))
                    {
                        WasInScene = true;
                        hal.EndScene();
                    }
                    if ((hal.GetHALState() & HAL::HS_InFrame) == 0)
                    {
                        hal.BeginFrame();
                        WasInFrame = false;
                    }
                    SceneHandled = true;
                }
            }

            void CloseScene()
            {
                if (SceneHandled)
                {
                    if (!WasInFrame)
                        hal.EndFrame();
                    if (WasInScene)
                        hal.BeginScene();
                }
            }

        private:
            HAL& hal;
            bool SceneHandled;
            bool WasInFrame;
            bool WasInScene;

            ExecuteCommandsRTSceneManagement& operator=(const ExecuteCommandsRTSceneManagement& other) { return *this; }
        };

        // src: PDB 1.10.155 (function name, parameter names)
        // @f4-second-body 0x1423f62a0
        void DICommandQueue::freePage(DIQueuePage* page)
        {
            if (FreePageCount < 3)
            {
                page->Offset = 0;
                Queues[3].PushBack(page);
                FreePageCount++;
            }
            else
            {
                delete page;
            }
        }

        void DICommandSet::ExecuteCommandsRT(DICommandContext& context)
        {
            HAL& renderer = *context.pHAL;
            bool eventOpen = false;
            ExecuteCommandsRTSceneManagement scene(renderer);

            while (!QueueList.IsEmpty())
            {
                DIQueuePage* queuePage = QueueList.GetFirst();
                queuePage->RemoveNode();

                if (!eventOpen)
                {
                    renderer.GetEvent(Event_DrawableImage).Begin("Scaleform::Render::DrawableImage");
                    eventOpen = true;
                }

                DICommand* command = queuePage->getFirst();
                Ptr<DrawableImage> target = 0;
                bool targetPushed = false;

                while (command)
                {
                    Ptr<DrawableImage> commandImage = command->pImage.GetPtr();
                    unsigned renderCaps = command->GetRenderCaps();

                    bool wantsTarget;
                    if (target != commandImage || !target || !targetPushed)
                        wantsTarget = ((renderCaps & DICommand::RC_GPUPreference) || ((renderCaps & DICommand::RC_CPU) == 0)) && ((renderCaps & DICommand::RC_GPU_NoRT) == 0);
                    else
                        wantsTarget = targetPushed ? (renderCaps & DICommand::RC_GPU) != 0 : (renderCaps & DICommand::RC_CPU) == 0;

                    if (wantsTarget && !commandImage->isRenderableRT())
                    {
                        scene.OpenScene();
                        if (!commandImage->ensureRenderableRT())
                        {
                            command = queuePage->destroyAndGetNext(command);
                            continue;
                        }
                    }

                    if ((!target || !targetPushed) && wantsTarget)
                    {
                        scene.OpenScene();
                        target = commandImage;

                        RectF imageRect(target->GetSize());
                        renderer.PushRenderTarget(imageRect, target->GetRenderTarget(), HAL::PRT_NoClear | HAL::PRT_Resolve);
                        targetPushed = true;
                        renderer.BeginScene();

                        Viewport vp(target->GetSize(), imageRect, Viewport::View_IsRenderTexture);
                        renderer.BeginDisplay(Color(0), vp);
                    }
                    else if (target != commandImage)
                    {
                        if (targetPushed)
                        {
                            target = commandImage;

                            renderer.EndDisplay();
                            renderer.EndScene();

                            pQueue->updateCPUModifiedImagesRT();
                            renderer.PopRenderTarget(HAL::PRT_Resolve);

                            if (context.pHAL->GetRenderSync())
                                target->pFence = context.pHAL->GetRenderSync()->InsertFence();

                            targetPushed = false;
                        }

                        renderer.GetEvent(Event_DrawableImage).End();
                        renderer.GetEvent(Event_DrawableImage).Begin("Scaleform::Render::DrawableImage");

                        if (wantsTarget)
                        {
                            scene.OpenScene();
                            RectF imageRect(target->GetSize());
                            renderer.PushRenderTarget(imageRect, target->GetRenderTarget(), HAL::PRT_NoClear | HAL::PRT_Resolve);
                            targetPushed = true;
                            renderer.BeginScene();

                            Viewport vp(target->GetSize(), imageRect);
                            renderer.BeginDisplay(Color(0), vp);
                        }
                    }

                    command->ExecuteRT(context);
                    command = queuePage->destroyAndGetNext(command);
                }

                if (target && targetPushed)
                {
                    renderer.EndDisplay();
                    renderer.EndScene();

                    pQueue->updateCPUModifiedImagesRT();
                    renderer.PopRenderTarget(HAL::PRT_Resolve);
                    if (context.pHAL->GetRenderSync())
                        target->pFence = context.pHAL->GetRenderSync()->InsertFence();

                    targetPushed = false;
                }

                if (eventOpen)
                    renderer.GetEvent(Event_DrawableImage).End();

                pQueue->freePage(queuePage);
            }

            QueueList.Clear();

            pQueue->updateCPUModifiedImagesRT();
            pQueue->updateGPUModifiedImagesRT();

            scene.CloseScene();
        }
    }
}
