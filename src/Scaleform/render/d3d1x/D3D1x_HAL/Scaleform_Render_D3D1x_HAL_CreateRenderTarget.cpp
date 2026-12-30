// Scaleform::Render::D3D1x::HAL::CreateRenderTarget
// src: PC_PDB_2019 0x14214a190

#include "f4_common.h"
#include "types/D3D11_TEXTURE2D_DESC.h"


struct IUnknown {
    virtual int32_t QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual uint32_t AddRef() = 0;
    virtual uint32_t Release() = 0;
};

struct ID3D11DeviceChild : public IUnknown {
    virtual void GetDevice(void** ppDevice) = 0;
    virtual int32_t GetPrivateData(const void* guid, uint32_t* pDataSize, void* pData) = 0;
    virtual int32_t SetPrivateData(const void* guid, uint32_t DataSize, const void* pData) = 0;
    virtual int32_t SetPrivateDataInterface(const void* guid, const IUnknown* pData) = 0;
};

struct ID3D11Resource : public ID3D11DeviceChild {
    virtual void GetType(uint32_t* pResourceDimension) = 0;
    virtual void SetEvictionPriority(uint32_t EvictionPriority) = 0;
    virtual uint32_t GetEvictionPriority() = 0;
};

struct ID3D11Texture2D : public ID3D11Resource {
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* pDesc) = 0;
};

struct ID3D11View : public ID3D11DeviceChild {
    virtual void GetResource(ID3D11Resource** ppResource) = 0;
};

namespace Scaleform {

struct AllocInfo {
    uint32_t StatId;
    AllocInfo(uint32_t statId) : StatId(statId) {}
};

class MemoryHeap {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
};

} // namespace Scaleform

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class C>
class Ptr {
protected:
    C* pObject;

public:
    Ptr() : pObject(0) {}
    Ptr(C* pobject) {
        if (pobject) {
            pobject->AddRef();
        }
        pObject = pobject;
    }
    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
    C*& GetRawRef() { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }
    Ptr<C>& SetPtr(C* pobject) {
        if (pObject) {
            pObject->Release();
        }
        pObject = pobject;
        return *this;
    }
};

class RefCountImplCore {
protected:
    // SF_RefCount.h:70
    volatile int32_t RefCount;

public:
    RefCountImplCore() { RefCount = 1; }
    virtual ~RefCountImplCore();
    virtual void AddRef();
    virtual void Release();

    void* operator new(size_t nbytes, const void* thisPtr) {
        AllocInfo info(0x48);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, nbytes, &info);
    }
    void operator delete(void*, const void*) {}
};

namespace Render {

struct ImageSize {
    uint32_t Width;
    uint32_t Height;

    ImageSize() : Width(0), Height(0) {}
    ImageSize(uint32_t w, uint32_t h) : Width(w), Height(h) {}
    ImageSize(const ImageSize& o) : Width(o.Width), Height(o.Height) {}
};

enum RenderBufferType {
    RBuffer_User = 2,
    RBuffer_DepthStencil = 5
};

enum ImageFormat {
    Image_R8G8B8A8 = 1
};

class RenderBufferManager;
class RenderTargetData;
class RenderTarget;
class Texture;

class RenderBuffer : public RefCountImplCore {
protected:
    RenderBufferType Type;
    RenderBufferManager* pManager;
    RenderTargetData* pRenderTargetData;
    ImageSize BufferSize;

public:
    RenderBuffer(RenderBufferManager* pmanager, RenderBufferType type, const ImageSize& size)
        : Type(type), pManager(pmanager), pRenderTargetData(0), BufferSize(size) {}
};

class DepthStencilBuffer : public RenderBuffer {
public:
    DepthStencilBuffer(RenderBufferManager* pmanager, const ImageSize& size)
        : RenderBuffer(pmanager, RBuffer_DepthStencil, size) {}
};

class RenderTarget : public RenderBuffer {
};

class RenderBufferManager {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual RenderTarget* CreateRenderTarget(const ImageSize& size, RenderBufferType type,
                                             ImageFormat format, Texture* texture = 0) = 0;
};

namespace D3D1x {

class RenderTargetData {
public:
    // src: PC_PDB_2019 0x14204f300
    static void UpdateData(RenderBuffer* buffer, ID3D11View* prt,
                           DepthStencilBuffer* pdsb, ID3D11View* pds);
};

class HAL {
public:
    uint8_t pad08[0x98];
    RenderBufferManager* pRenderBufferManager;

    // src: PC_PDB_2019 0x14214a190
    virtual RenderTarget* CreateRenderTarget(ID3D11View* pRenderTarget, ID3D11View* pDepthStencil);
};

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform

Scaleform::Render::RenderTarget* Scaleform::Render::D3D1x::HAL::CreateRenderTarget(
    ID3D11View* pcolor, ID3D11View* pdepth)
{
    Ptr<ID3D11Resource> prenderTarget;
    Ptr<ID3D11Resource> pdepthStencilTarget;
    ImageSize rtSize;

    pcolor->GetResource(&prenderTarget.GetRawRef());
    D3D11_TEXTURE2D_DESC rtDesc;
    static_cast<ID3D11Texture2D*>(prenderTarget.GetPtr())->GetDesc(&rtDesc);
    rtSize.Width = rtDesc.Width;
    rtSize.Height = rtDesc.Height;

    Ptr<RenderTarget> prt = pRenderBufferManager->CreateRenderTarget(
        rtSize, RBuffer_User, Image_R8G8B8A8, 0);

    Ptr<DepthStencilBuffer> pds;
    if (pdepth) {
        pdepth->GetResource(&pdepthStencilTarget.GetRawRef());
        D3D11_TEXTURE2D_DESC dsDesc;
        static_cast<ID3D11Texture2D*>(pdepthStencilTarget.GetPtr())->GetDesc(&dsDesc);

        ImageSize dsSize(dsDesc.Width, dsDesc.Height);
        pds.SetPtr(new (this) DepthStencilBuffer(0, dsSize));
    }

    RenderTargetData::UpdateData(prt, pcolor, pds, pdepth);

    return prt;
}
