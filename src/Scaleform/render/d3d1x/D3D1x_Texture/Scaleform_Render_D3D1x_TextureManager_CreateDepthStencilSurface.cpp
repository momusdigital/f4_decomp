#include "f4_common.h"
#include "types/IUnknown.h"
#include "types/DXGI_SAMPLE_DESC.h"
#include "types/D3D11_TEXTURE2D_DESC.h"
#include "types/ID3D11DeviceChild.h"
#include "types/ID3D11Resource.h"
#include "types/ID3D11Texture2D.h"
#include "types/ID3D11DepthStencilView.h"

// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// Render::DepthStencilSurface, Render::D3D1x::DepthStencilSurface vftables
extern const void* const Scaleform_Render_DepthStencilSurface_vftable[];
extern const void* const Scaleform_Render_D3D1x_DepthStencilSurface_vftable[];








namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    struct AllocInfo
    {
        AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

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
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void* AllocAutoHeap(const void* paddr, UPInt size, const AllocInfo& info);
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

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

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
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width, Height;
        };

        class TextureManagerLocks : public RefCountBase<TextureManagerLocks, 72>
        {
        };

        class Texture
        {
        public:
            enum CreateState
            {
                State_InitPending,
                State_InitFailed,
                State_Valid
            };
        };

        class SF_NOVTABLE DepthStencilSurface : public RefCountBase<DepthStencilSurface, 72>, public ListNode<DepthStencilSurface>
        {
        public:
            DepthStencilSurface(TextureManagerLocks* pmanagerLocks, const Size<unsigned long>& size)
                : pManagerLocks((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_DepthStencilSurface_vftable, pmanagerLocks)), State(Texture::State_InitPending), ISize(size)
            {
            }

            Ptr<TextureManagerLocks> pManagerLocks;
            Texture::CreateState State;
            Size<unsigned long> ISize;
        };

        class TextureCache;
        class ThreadCommandQueue;

        class ImageUpdateSync
        {
        public:
            virtual ~ImageUpdateSync();
        };

        class TextureManager : public RefCountBase<TextureManager, 72>, public ImageUpdateSync
        {
        public:
            virtual DepthStencilSurface* CreateDepthStencilSurface(ID3D11Texture2D* psurface);

            void* unk18;
            void* unk20;
            void* unk28;
            void* RenderThreadId;
            ThreadCommandQueue* pRTCommandQueue;
            TextureCache* pTextureCache;
            TextureManagerLocks* pLocks;
        };

        namespace D3D1x
        {
            class SF_NOVTABLE DepthStencilSurface : public Render::DepthStencilSurface
            {
            public:
                DepthStencilSurface(TextureManagerLocks* pmanagerLocks, const Size<unsigned long>& size)
                    : Render::DepthStencilSurface(pmanagerLocks, size), pDepthStencilSurface((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_D3D1x_DepthStencilSurface_vftable, (ID3D11Texture2D*)0)), pDSView(0)
                {
                }

                static void* operator new(UPInt size, const void* paddr) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(72)); }
                static void operator delete(void* p, const void* paddr);

                ID3D11Texture2D* pDepthStencilSurface;
                ID3D11DepthStencilView* pDSView;
            };

            class TextureManager : public Render::TextureManager
            {
            public:
                virtual Render::DepthStencilSurface* CreateDepthStencilSurface(ID3D11Texture2D* psurface);
            };

            // src: PC_PDB_2019 0x1421436e0
            Render::DepthStencilSurface* TextureManager::CreateDepthStencilSurface(ID3D11Texture2D* psurface)
            {
                if (!psurface)
                    return 0;
                psurface->AddRef();
                D3D11_TEXTURE2D_DESC desc;
                psurface->GetDesc(&desc);
                D3D1x::DepthStencilSurface* pdss = new (this) D3D1x::DepthStencilSurface(pLocks, Size<unsigned long>(desc.Width, desc.Height));
                pdss->pDepthStencilSurface = psurface;
                pdss->State = Texture::State_Valid;
                return pdss;
            }
        }
    }
}
