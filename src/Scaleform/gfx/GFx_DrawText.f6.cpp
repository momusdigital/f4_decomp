// Functions of Scaleform/gfx/GFx_DrawText in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422ec6f0  Scaleform/gfx/GFx_DrawText.cpp:378
namespace ns_Scaleform_GFx_DrawTextImpl_ProcessImageTags {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp, DrawTextImpl::ProcessImageTags
// src: PC_PDB_2019 0x1422ec6f0

namespace Scaleform {

typedef size_t UPInt;

class MemoryHeap;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    int RefCount;
};

template<class C>
class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() { if (pObject) pObject->Release(); }
    const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    const Ptr<C>& operator=(C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator=(C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

class Log : public RefCountVImpl
{
public:
    void LogWarning(const char* fmt, ...);
};

class LogMessageId
{
    int Id;
public:
    LogMessageId(int id = 0) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}
};
void LogDebugMessage(LogMessageId id, const char* fmt, ...);
enum { Log_Warning = 0x21000 };

class String
{
    UPInt HeapTypeBits;
public:
    const char* ToCStr() const { return (const char*)(HeapTypeBits & ~(UPInt)3) + 12; }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};

namespace Render {

struct ImageRect
{
    int x1, y1, x2, y2;
    unsigned Width() const { return x2 - x1; }
    unsigned Height() const { return y2 - y1; }
};

template<class T>
struct Matrix2x4
{
    T M[2][4];
    void AppendTranslation(T x, T y)
    {
        M[0][3] += x;
        M[1][3] += y;
    }
    void AppendScaling(T x, T y)
    {
        M[0][0] *= x; M[0][1] *= x; M[0][2] *= x; M[0][3] *= x;
        M[1][0] *= y; M[1][1] *= y; M[1][2] *= y; M[1][3] *= y;
    }
};

class Image
{
public:
    enum ImageType { Type_ImageBase };
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
    virtual int GetImageType() const;
    virtual void Reserved4();
    virtual void Reserved5();
    virtual ImageRect GetRect() const;
};

class ImageSource : public Image {};

namespace Text {

struct ImageDesc
{
    virtual ~ImageDesc();
    int RefCount;
    Ptr<Image> pImage;
    float BaseLineX, BaseLineY;
    float ScreenWidth, ScreenHeight;
    char pad[8];
    Matrix2x4<float> Matrix;
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) delete this; }
};

struct StyledText
{
    struct HTMLImageTagInfo
    {
        Ptr<ImageDesc> pTextImageDesc;
        StringDH Url;
        StringDH Id;
        unsigned Width, Height;
        int VSpace, HSpace;
        unsigned ParaId;
        unsigned char Alignment;
    };
    struct HTMLImageTagInfoArray
    {
        HTMLImageTagInfo* Data;
        UPInt Size;
        UPInt Policy;
        MemoryHeap* pHeap;
        UPInt GetSize() const { return Size; }
        HTMLImageTagInfo& operator[](UPInt i) { return Data[i]; }
    };
};

class DocView
{
public:
    char pad[0x14b];
    unsigned char RTFlags;
    void SetCompleteReformatReq() { RTFlags |= 2; }
};

}
}

namespace GFx {

class Resource
{
public:
    enum { RT_Image = 0x100 };
    virtual ~Resource();
    virtual void Reserved1();
    virtual unsigned GetResourceType() const;
    void AddRef();
    void Release();
};

class ImageResource : public Resource
{
public:
    char pad[0x10];
    Render::Image* pImage;
    Render::Image* GetImage() const { return pImage; }
};

struct ResourceBindData
{
    Ptr<Resource> pResource;
    void* pBinding;
    ResourceBindData() : pBinding(0) {}
};

class MovieDefImpl
{
public:
    bool GetExportedResource(ResourceBindData* pdata, const String& exportName, MovieDefImpl* pdefImpl = 0);
};

class LoaderImpl
{
public:
    static bool IsProtocolImage(const String& url, bool* pisImgProtocol = 0, bool* pisImgPsProtocol = 0);
};

class FileOpener : public RefCountVImpl {};
class ImageFileHandlerRegistry : public RefCountVImpl {};

class ImageCreateInfo
{
public:
    enum CreateType { Create_Protocol, Create_FileImage, Create_ExportImage, Create_SourceImage };
    CreateType Type;
    MemoryHeap* pHeap;
    unsigned Use;
    unsigned RUse;
    Log* pLog;
    FileOpener* pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    void* pMovie;
    ImageCreateInfo(CreateType type, MemoryHeap* heap = 0, unsigned imageUse = 1, unsigned resourceUse = 1)
        : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse), pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0) {}
    void SetStates(Log* log, FileOpener* opener, ImageFileHandlerRegistry* registry)
    {
        pFileOpener = opener;
        pLog = log;
        pIFHRegistry = registry;
    }
};

class ImageCreator : public RefCountVImpl
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadExportedImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
};

class StateBagImpl;

class StateBag
{
public:
    virtual StateBagImpl* GetStateBagImpl() const;
    virtual void Reserved1();
    virtual void Reserved2();
    virtual RefCountVImpl* GetStateAddRef(int type) const;
    Ptr<Log> GetLog() const;
};

class StateBagImpl : public StateBag
{
public:
    Ptr<FileOpener> GetFileOpener() const { return *(FileOpener*)GetStateAddRef(12); }
    Ptr<ImageFileHandlerRegistry> GetImageFileHandlerRegistry() const { return *(ImageFileHandlerRegistry*)GetStateAddRef(15); }
};

struct WeakLib
{
    char pad[0x48];
    MemoryHeap* pImageHeap;
    MemoryHeap* GetImageHeap() const { return pImageHeap; }
};

struct DrawTextManagerImpl
{
    char pad0[0x10];
    Ptr<MovieDefImpl> pMovieDef;
    char pad1[0x18];
    WeakLib* pWeakLib;
};

class DrawTextManagerBase
{
public:
    virtual ~DrawTextManagerBase();
    int RefCount;
};

class DrawTextManager : public DrawTextManagerBase, public StateBag
{
public:
    DrawTextManagerImpl* pImpl;
    MemoryHeap* pHeap;
    inline Ptr<ImageCreator> GetImageCreator() const { return *(ImageCreator*)GetStateAddRef(14); }
};

}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::Render;
using namespace Scaleform::Render::Text;

void Scaleform_GFx_DrawTextImpl_ProcessImageTags(DocView* ptextDocView, const DrawTextManager* pmgr, StyledText::HTMLImageTagInfoArray& imageInfoArray)
{
    UPInt numTags = imageInfoArray.GetSize();

    MovieDefImpl* pmdImpl = NULL;
    Ptr<ImageCreator> pimageCreator;

    if (pmgr->pImpl->pMovieDef)
        pmdImpl = pmgr->pImpl->pMovieDef.GetPtr();

    if (pmgr->GetImageCreator())
        pimageCreator = pmgr->GetImageCreator();

    for (UPInt i = 0; i < numTags; ++i)
    {
        StyledText::HTMLImageTagInfo& imgTagInfo = imageInfoArray[i];

        bool userImageProtocol = LoaderImpl::IsProtocolImage(imgTagInfo.Url);

        ResourceBindData resBindData;
        Ptr<Image> img;
        if (!userImageProtocol)
        {
            if (!pmdImpl)
            {
                if (pmgr->GetLog())
                    pmgr->GetLog()->LogWarning("DrawText::ProcessImageTags: can't find a resource since there is no moviedef\n");
                continue;
            }
            if (!pmdImpl->GetExportedResource(&resBindData, imgTagInfo.Url))
            {
                if (pmgr->GetLog())
                    pmgr->GetLog()->LogWarning("DrawText::ProcessImageTags: can't find a resource for export name '%s'\n", imgTagInfo.Url.ToCStr());
                continue;
            }
        }

        if (userImageProtocol || (resBindData.pResource->GetResourceType() & 0xff00) == Resource::RT_Image)
        {
            if (!userImageProtocol)
            {
                Ptr<ImageResource> pimgRes = static_cast<ImageResource*>(resBindData.pResource.GetPtr());
                if (!pimgRes)
                {
                    if (pmgr->GetLog())
                        pmgr->GetLog()->LogWarning("DrawText::ProcessImageTags: can't load the image '%s'\n", imgTagInfo.Url.ToCStr());
                    continue;
                }
                if (pimgRes->GetImage()->GetImageType() != Image::Type_ImageBase)
                    img = pimgRes->GetImage();
                else
                {
                    if (!pimageCreator)
                    {
                        LogDebugMessage(Log_Warning, "ImageCreator is null in DrawText::ProcessImageTags");
                        return;
                    }
                    else
                    {
                        ImageCreateInfo cinfo(ImageCreateInfo::Create_SourceImage, pmgr->pHeap);
                        img = *pimageCreator->CreateImage(cinfo, static_cast<ImageSource*>(pimgRes->GetImage()));
                    }
                }
            }
            else
            {
                MemoryHeap* pimageHeap = pmgr->pImpl->pWeakLib->GetImageHeap();
                ImageCreateInfo cinfo(ImageCreateInfo::Create_FileImage, pimageHeap, 0);
                cinfo.SetStates(pmgr->GetLog(),
                    pmgr->GetStateBagImpl()->GetFileOpener().GetPtr(),
                    pmgr->GetStateBagImpl()->GetImageFileHandlerRegistry().GetPtr());

                if (pimageCreator)
                    img = *pimageCreator->LoadProtocolImage(cinfo, imgTagInfo.Url);
                else
                {
                    LogDebugMessage(Log_Warning, "Image resource creation failed - ImageCreator not installed");
                    return;
                }
            }
            if (!img)
            {
                LogDebugMessage(Log_Warning, "Image '%s' wasn't created in ProcessImageTags", imgTagInfo.Url.ToCStr());
                continue;
            }
            ImageRect dimr = img->GetRect();
            imgTagInfo.pTextImageDesc->pImage = img;
            float origWidth = (float)dimr.Width(), origHeight = (float)dimr.Height();
            float screenWidth = 0, screenHeight = 0;
            if (imgTagInfo.Width)
                screenWidth = float(imgTagInfo.Width);
            else
                screenWidth = (float)(dimr.Width() * 20);

            if (imgTagInfo.Height)
                screenHeight = float(imgTagInfo.Height);
            else
                screenHeight = (float)(dimr.Height() * 20);

            float baseLineY = origHeight * 20.0f;
            baseLineY += imgTagInfo.VSpace;
            imgTagInfo.pTextImageDesc->ScreenWidth = screenWidth;
            imgTagInfo.pTextImageDesc->ScreenHeight = screenHeight;
            imgTagInfo.pTextImageDesc->BaseLineY = baseLineY * 0.05f;
            imgTagInfo.pTextImageDesc->Matrix.AppendTranslation(0, -imgTagInfo.pTextImageDesc->BaseLineY);
            imgTagInfo.pTextImageDesc->Matrix.AppendScaling(screenWidth / origWidth, screenHeight / origHeight);

            ptextDocView->SetCompleteReformatReq();
        }
    }
}
}   // namespace ns_Scaleform_GFx_DrawTextImpl_ProcessImageTags
