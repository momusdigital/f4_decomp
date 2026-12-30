#include "f4_common.h"

// src: PC_PDB_2019 0x1422dc630

namespace Scaleform
{

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }
    Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator = (const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    Ptr& operator = (T* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
        return *this;
    }
    Ptr& operator = (T& object)
    {
        if (pObject)
            pObject->Release();
        pObject = &object;
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator ->() const { return pObject; }
};

template <class T>
class AtomicValueBase
{
public:
    volatile T Value;

    operator T() const { return Value; }
};

namespace Render
{

class Texture;
class TextureManager;
class Renderer2D;
class RenderTarget;
class Image;
class ImageData;
class Palette;
class Fence;
class DrawableImageContext;
class ThreadCommandQueue;
class HAL;
class MatrixState;

enum ImageFormat
{
};

enum BlendMode
{
};

template <class T>
class Size
{
public:
    T Width;
    T Height;

    Size() {}
    Size(T width, T height) : Width(width), Height(height) {}
    Size(const Size& other) : Width(other.Width), Height(other.Height) {}

    template <class TConvertedType>
    operator Size<TConvertedType>() const { return Size<TConvertedType>((TConvertedType)Width, (TConvertedType)Height); }

    const Size& operator = (const Size& other)
    {
        Width = other.Width;
        Height = other.Height;
        return *this;
    }
    Size operator / (const Size& other) const
    {
        return Size(Width / other.Width, Height / other.Height);
    }
};

template <class T>
class Rect
{
public:
    T unknown000[4];

    Rect() {}
    Rect(const Size<T>& size)
    {
        unknown000[0] = 0;
        unknown000[1] = 0;
        unknown000[2] = size.Width;
        unknown000[3] = size.Height;
    }
};

template <class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T unknown000[8];

    Matrix2x4()
    {
        unknown000[0] = 1;
        unknown000[1] = 0;
        unknown000[2] = 0;
        unknown000[3] = 0;
        unknown000[4] = 0;
        unknown000[5] = 1;
        unknown000[6] = 0;
        unknown000[7] = 0;
    }
    Matrix2x4(const Matrix2x4& other)
    {
        unknown000[0] = other.unknown000[0];
        unknown000[1] = other.unknown000[1];
        unknown000[2] = other.unknown000[2];
        unknown000[3] = other.unknown000[3];
        unknown000[4] = other.unknown000[4];
        unknown000[5] = other.unknown000[5];
        unknown000[6] = other.unknown000[6];
        unknown000[7] = other.unknown000[7];
    }
    Matrix2x4& AppendScaling(T scaleX, T scaleY)
    {
        unknown000[0] *= scaleX;
        unknown000[1] *= scaleX;
        unknown000[2] *= scaleX;
        unknown000[3] *= scaleX;
        unknown000[4] *= scaleY;
        unknown000[5] *= scaleY;
        unknown000[6] *= scaleY;
        unknown000[7] *= scaleY;
        return *this;
    }
    Matrix2x4& AppendScaling(Size<T> scale)
    {
        return AppendScaling(scale.Width, scale.Height);
    }
};

class Color
{
public:
    unsigned int unknown000;

    Color() : unknown000(0) {}
    Color(const Color& other) : unknown000(other.unknown000) {}
};

struct Interfaces
{
    TextureManager* unknown000;
    HAL* unknown008;
    Renderer2D* unknown010;
    unsigned __int64 unknown018;

    Interfaces(TextureManager* pmanager, HAL* hal, Renderer2D* r2d, void* rtid)
        : unknown000(pmanager), unknown008(hal), unknown010(r2d),
          unknown018(reinterpret_cast<unsigned __int64>(rtid))
    {
    }
};

class ThreadCommandQueue
{
public:
    virtual ~ThreadCommandQueue();
    virtual void unknown008();
    virtual void GetRenderInterfaces(Interfaces* interfaces);
};

class DrawableImageContext
{
public:
    uint8_t unknown000[0x150];
    ThreadCommandQueue* unknown150;
    uint8_t unknown158[0x48];
    Interfaces unknown1a0;

    void GetRenderInterfacesRT(Interfaces* p)
    {
        unknown150->GetRenderInterfaces(p);
        if (unknown1a0.unknown000)
            p->unknown000 = unknown1a0.unknown000;
        if (unknown1a0.unknown008)
            p->unknown008 = unknown1a0.unknown008;
        if (unknown1a0.unknown010)
            p->unknown010 = unknown1a0.unknown010;
        if (unknown1a0.unknown018)
            p->unknown018 = unknown1a0.unknown018;
    }
};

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
    virtual ImageFormat GetDrawableImageFormat() const;
};

class RenderTarget
{
public:
    virtual ~RenderTarget();
    virtual void AddRef();
    virtual void Release();

    uint8_t unknown008[0x20];
    Size<unsigned long> unknown028;
    int unknown030[4];

    Size<unsigned long> GetSize() const
    {
        return Size<unsigned long>(unknown030[2] - unknown030[0], unknown030[3] - unknown030[1]);
    }
    const Size<unsigned long>& GetBufferSize() const { return unknown028; }
};

class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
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
    virtual Texture* GetTexture(TextureManager* manager);
};

class ImageBase
{
public:
    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown018();
    virtual void unknown020();
    virtual Size<unsigned long> GetSize() const;
    virtual void unknown030();
    virtual void unknown038();
    virtual bool Decode(ImageData* data, void (*copyScanline)(unsigned char*, const unsigned char*, unsigned __int64, Palette*, void*), void* reserved) const;
    virtual Image* GetAsImage();

    static void CopyScanlineDefault(unsigned char* dest, const unsigned char* source, unsigned __int64 count, Palette* palette, void* reserved);
};

class MatrixState
{
public:
    virtual ~MatrixState();
    virtual Matrix2x4<float>& unknown008(const Size<int>& size);
};

class HAL
{
public:
    virtual ~HAL();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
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
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil);
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void PushRenderTarget(const Rect<float>& rect, RenderTarget* target, unsigned int flags, Color clearColor = Color());
    virtual void PopRenderTarget(unsigned int flags);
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
    virtual void DrawableCopyback(Texture* texture, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned int flagMask = 0xffffffff);

    void applyBlendMode(BlendMode mode, bool first, bool second);

    uint8_t unknown008[8];
    unsigned int unknown010;
    uint8_t unknown014[0x14];
    MatrixState* unknown028;

    unsigned int GetHALState() const { return unknown010; }
};

class DrawableImage
{
public:
    uint8_t unknown000[0x10];
    AtomicValueBase<Texture*> pTexture;
    uint8_t unknown018[0x20];
    ImageFormat Format;
    Size<unsigned long> ISize;
    uint8_t unknown044[0x64];
    Ptr<ImageBase> pDelegateImage;
    Ptr<DrawableImageContext> pContext;
    Ptr<RenderTarget> pRT;
    Ptr<Fence> pFence;

protected:
    bool ensureRenderableRT();
    void initialize(ImageFormat format, const Size<unsigned long>& size, DrawableImageContext* context);
    bool mapTextureRT(bool readOnly);
    void unmapTextureRT();
    void updateStagingTargetRT();
    ImageData& getMappedData();
};

}
}

bool Scaleform::Render::DrawableImage::ensureRenderableRT()
{
    if (pRT)
        return true;

    Interfaces rifs(0, 0, 0, 0);
    pContext->GetRenderInterfacesRT(&rifs);

    Size<unsigned long> imageSize = ISize;
    Ptr<ImageBase> oldDelegate = pDelegateImage; // the delegate copy, held across the conversion (the field is cleared below, and the copy releases the old image at the end)
    Texture* delegateTexture = 0; // the delegate texture, read again after the calls that clear the delegate field

    if (pTexture)
    {
        pRT = *rifs.unknown008->CreateRenderTarget(pTexture, false);
        if (!pRT)
            return false;
    }
    else if (pDelegateImage)
    {
        imageSize = pDelegateImage->GetSize();
        delegateTexture = pDelegateImage->GetAsImage()->GetTexture(rifs.unknown000);
        pDelegateImage = 0;
        initialize(rifs.unknown000->GetDrawableImageFormat(), imageSize, pContext);
    }

    if (!pRT)
        return false;

    if (delegateTexture)
    {
        bool needFrame = (rifs.unknown008->GetHALState() & 2) == 0; // whether a frame must be begun: read again at the end of the copy block, after several calls
        bool needScene = (rifs.unknown008->GetHALState() & 4) == 0; // whether a scene must be begun: read again at the end of the copy block, after several calls
        if (needFrame)
            rifs.unknown008->BeginFrame();
        if (!needScene)
            rifs.unknown008->EndScene();
        rifs.unknown008->BeginScene();

        rifs.unknown008->PushRenderTarget(Rect<float>(pRT->GetSize()), pRT, 2);
        Matrix2x4<float> mvp = rifs.unknown008->unknown028->unknown008(pRT->GetSize());
        Matrix2x4<float> texgen;
        texgen.AppendScaling((Size<float>)(pRT->GetSize()) / pRT->GetBufferSize());
        rifs.unknown008->applyBlendMode(static_cast<BlendMode>(16), true, true);
        rifs.unknown008->DrawableCopyback(delegateTexture, mvp, texgen);
        rifs.unknown008->PopRenderTarget(2);

        updateStagingTargetRT();

        rifs.unknown008->EndScene();
        if (!needScene)
            rifs.unknown008->BeginScene();
        if (needFrame)
            rifs.unknown008->EndFrame();
    }
    else if (oldDelegate)
    {
        if (mapTextureRT(false))
        {
            oldDelegate->Decode(&getMappedData(), ImageBase::CopyScanlineDefault, 0);
            unmapTextureRT();
        }
    }
    return true;
}
