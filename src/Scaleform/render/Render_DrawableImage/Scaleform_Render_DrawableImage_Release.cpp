#include "f4_common.h"
#include <intrin.h>

#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DrawableImage release command vftable (no symbol-map name)
extern const void* const Scaleform_Render_DestroyDrawableImageThreadCommand_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, const void* info = 0);
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile long RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class T>
    class AtomicValueBase
    {
    public:
        volatile T Value;
    };

    template <class C>
    class AtomicPtr : public AtomicValueBase<C*>
    {
    public:
        C* operator->() const { return this->Value; }
        operator C*() const { return this->Value; }
    };

    typedef void* ThreadId;
    ThreadId GetCurrentThreadId();

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        void Clear()
        {
            if (pObject)
                pObject->Release();
            pObject = 0;
        }
        C* operator->() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class ImageUpdateSync;
        template <class T>
        class Matrix2x4;
        class TextureManager;
        class HAL;
        class Renderer2D;

        enum FenceType
        {
            FenceType_Vertex,
            FenceType_Fragment
        };

        class FenceImpl
        {
        public:
            bool IsPending(FenceType waitType) const;
            void WaitFence(FenceType waitType) const;
        };

        class Fence
        {
        public:
            void Release();

            bool IsPending(FenceType waitType) const
            {
                if (!HasData)
                    return false;
                return pImpl ? pImpl->IsPending(waitType) : false;
            }
            void WaitFence(FenceType waitType) const
            {
                if (!HasData)
                    return;
                if (pImpl)
                    pImpl->WaitFence(waitType);
            }

            FenceImpl* pImpl;
            unsigned short RefCount;
            bool HasData;
        };

        class Palette
        {
        public:
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            volatile long RefCount;
        };

        class RenderTarget
        {
        public:
            virtual ~RenderTarget();
            virtual void AddRef();
            virtual void Release();
        };

        class Texture
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual void vf20();
            virtual void vf28();
            virtual void vf30();
            virtual void vf38();
            virtual void vf40();
            virtual void vf48();
            virtual void vf50();
            virtual void vf58();
            virtual void vf60();
            virtual void vf68();
            virtual void ImageUpdated();
        };

        enum ImageFormat
        {
            Image_None
        };

        template <class T>
        class Size
        {
        public:
            T Width, Height;
        };

        class ImageBase : public RefCountImplCore
        {
        public:
            virtual void AddRef();
            virtual void Release();
        };

        class Image : public ImageBase
        {
        public:
            virtual ~Image();

            AtomicPtr<Texture> pTexture;
            ImageUpdateSync* pUpdateSync;
            Matrix2x4<float>* pInverseMatrix;
        };

        struct ImagePlane
        {
            unsigned long Width;
            unsigned long Height;
            UPInt Pitch;
            UPInt DataSize;
            unsigned char* pData;
        };

        class ImageData
        {
        public:
            ~ImageData() { freePlanes(); }

        private:
            void freePlanes();

        public:
            ImageFormat Format;
            unsigned int Use;
            unsigned char Flags;
            unsigned char LevelCount;
            unsigned short RawPlaneCount;
            ImagePlane* pPlanes;
            Ptr<Palette> pPalette;
            ImagePlane Plane0;
        };

        struct Interfaces
        {
            Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) {}

            void SetUnset(const Interfaces& src)
            {
                if (src.pTextureManager)
                    pTextureManager = src.pTextureManager;
                if (src.pHAL)
                    pHAL = src.pHAL;
                if (src.pRenderer2D)
                    pRenderer2D = src.pRenderer2D;
                if (src.RenderThreadID)
                    RenderThreadID = src.RenderThreadID;
            }

            TextureManager* pTextureManager;
            HAL* pHAL;
            Renderer2D* pRenderer2D;
            ThreadId RenderThreadID;
        };

        class SF_NOVTABLE ThreadCommand : public RefCountVImpl
        {
        public:
            ThreadCommand() {}
            virtual void Execute() = 0;

            static void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
            static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        };

        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(ThreadCommand* command);
            virtual void GetRenderInterfaces(Interfaces* p);
        };

        class DICommandQueue : public RefCountVImpl
        {
        public:
            char Pad10[0x60];
        };

        class DrawableImageContext : public RefCountVImpl
        {
        public:
            void GetRenderInterfaces(Interfaces* rifs)
            {
                pRTCommandQueue->GetRenderInterfaces(rifs);
                rifs->SetUnset(RenderInterfaces);
            }

            char Pad10[0x140];
            ThreadCommandQueue* pRTCommandQueue;
            char Pad158[0x48];
            Interfaces RenderInterfaces;
        };

        class DrawableImage : public Image, public ListNode<DrawableImage>
        {
        public:
            class SF_NOVTABLE ReleaseCommand : public ThreadCommand
            {
            public:
                ReleaseCommand(DrawableImage* pimage) : pImage(pimage) { *reinterpret_cast<const void* const**>(this) = Scaleform_Render_DestroyDrawableImageThreadCommand_vftable; }
                virtual void Execute();

                DrawableImage* pImage;
            };

            virtual ~DrawableImage();
            virtual void Release();

            ImageFormat Format;
            Size<unsigned long> ISize;
            volatile unsigned int DrawableImageState;
            bool Transparent;
            Ptr<DICommandQueue> pQueue;
            ImageData MappedData;
            Ptr<DrawableImage> pCPUModifiedNext;
            Ptr<DrawableImage> pGPUModifiedNext;
            Ptr<ImageBase> pDelegateImage;
            Ptr<DrawableImageContext> pContext;
            Ptr<RenderTarget> pRT;
            Ptr<Fence> pFence;
        };

        // src: PC_PDB_2019 0x1422db720
        void DrawableImage::Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
            {
                pDelegateImage.Clear();

                Interfaces rifs;
                pContext->GetRenderInterfaces(&rifs);
                if (rifs.RenderThreadID != GetCurrentThreadId() && rifs.RenderThreadID)
                {
                    Ptr<ThreadCommand> cmd = *new ReleaseCommand(this);
                    pContext->pRTCommandQueue->PushThreadCommand(cmd.pObject);
                }
                else
                {
                    delete this;
                }
            }
        }
    }
}
