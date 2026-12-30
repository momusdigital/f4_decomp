// Functions of Scaleform/render/Render_DrawableImage_HW in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "enums/Scaleform_Render.h"

// @f4 0x1423f67d0  Scaleform/render/Render_DrawableImage_HW.cpp:146
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_ApplyFilter {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_ApplyFilter;

// src: PC_PDB_2019 0x1423f67d0
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_ApplyFilter>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_ApplyFilter

// @f4 0x1423f6e50  Scaleform/render/Render_DrawableImage_HW.cpp:146
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_ColorTransform {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_ColorTransform;

// src: PC_PDB_2019 0x1423f6e50
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_ColorTransform>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_ColorTransform

// @f4 0x1423f74d0  Scaleform/render/Render_DrawableImage_HW.cpp:146
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_Compare {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_Compare;

// src: PC_PDB_2019 0x1423f74d0
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_Compare>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_Compare

// @f4 0x1423f7b50  Scaleform/render/Render_DrawableImage_HW.cpp:146
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_CopyChannel {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_CopyChannel;

// src: PC_PDB_2019 0x1423f7b50
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_CopyChannel>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_CopyChannel

// @f4 0x1423f81d0  Scaleform/render/Render_DrawableImage_HW.cpp:146
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_CopyPixels {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_CopyPixels;

// src: PC_PDB_2019 0x1423f81d0
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_CopyPixels>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_CopyPixels

// @f4 0x1423f8850  Scaleform/render/Render_DrawableImage_HW.cpp:146
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_Merge {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_Merge;

// src: PC_PDB_2019 0x1423f8850
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_Merge>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_Merge

// @f4 0x1423f8ed0  Scaleform/render/Render_DrawableImage_HW.cpp:146
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_PaletteMap {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_PaletteMap;

// src: PC_PDB_2019 0x1423f8ed0
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_PaletteMap>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_PaletteMap

// @f4 0x1423f9550  Scaleform/render/Render_DrawableImage_HW.cpp:146
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_Scroll {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_Scroll;

// src: PC_PDB_2019 0x1423f9550
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_Scroll>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_Scroll

// @f4 0x1423f9bd0  Scaleform/render/Render_DrawableImage_HW.cpp:146
namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_Threshold {
namespace Scaleform {

template <class T>
struct Pickable {
    T* pVal;
    Pickable() throw() : pVal(0) {}
    explicit Pickable(T* p) throw() : pVal(p) {}
};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() : pObject(0) {}
    Ptr(T* p) throw() : pObject(p) { if (pObject) pObject->AddRef(); }
    Ptr(Pickable<T> v) throw() : pObject(v.pVal) {}
    ~Ptr() throw() { if (pObject) pObject->Release(); }

    Ptr<T>& operator=(Pickable<T> v) throw()
    {
        if (pObject) pObject->Release();
        pObject = v.pVal;
        return *this;
    }

    operator T*() const throw() { return pObject; }
    T* operator->() const throw() { return pObject; }
};

namespace Alg {
    inline unsigned long UpperPowerOfTwo(unsigned long val)
    {
        val--;
        val |= (val >> 1);
        val |= (val >> 2);
        val |= (val >> 4);
        val |= (val >> 8);
        val |= (val >> 16);
        val++;
        return val;
    }
}

namespace Render {

template <class T>
class Size {
public:
    T Width;
    T Height;
    Size() throw() {}
    Size(T w, T h) throw() : Width(w), Height(h) {}
    template <class T2>
    explicit Size(const Size<T2>& s) throw()
        : Width(static_cast<T>(s.Width)), Height(static_cast<T>(s.Height)) {}

    void SetSize(T w, T h) throw() { Width = w; Height = h; }

    Size<T> operator-(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width - b.Width;
        r.Height = Height - b.Height;
        return r;
    }
    Size<T> operator*(T s) const throw()
    {
        Size<T> r;
        r.Width = Width * s;
        r.Height = Height * s;
        return r;
    }
    Size<T> operator/(const Size<T>& b) const throw()
    {
        Size<T> r;
        r.Width = Width / b.Width;
        r.Height = Height / b.Height;
        return r;
    }
};

template <class T>
class Point {
public:
    T x;
    T y;
    Point() throw() {}
    Point(T ax, T ay) throw() : x(ax), y(ay) {}
};

template <class T>
class RectData {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <class T>
class Rect : public RectData<T> {
public:
    Rect() throw() {}
    Rect(T ax1, T ay1, T ax2, T ay2) throw()
    {
        this->x1 = ax1;
        this->y1 = ay1;
        this->x2 = ax2;
        this->y2 = ay2;
    }
    Rect(const Size<T>& s) throw()
    {
        this->x1 = 0;
        this->y1 = 0;
        this->x2 = s.Width;
        this->y2 = s.Height;
    }
    T Width() const throw() { return this->x2 - this->x1; }
    T Height() const throw() { return this->y2 - this->y1; }
    Size<T> GetSize() const throw() { return Size<T>(Width(), Height()); }
};

class Color {
public:
    unsigned long Raw;
    Color(unsigned long raw = 0) throw() : Raw(raw) {}
    Color(const Color& c) throw() : Raw(c.Raw) {}
};

enum ImageFormat {
    Image_None = 0
};

template <class T>
class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() throw()
    {
        this->M[0][0] = 1.0f; this->M[0][1] = 0.0f; this->M[0][2] = 0.0f; this->M[0][3] = 0.0f;
        this->M[1][0] = 0.0f; this->M[1][1] = 1.0f; this->M[1][2] = 0.0f; this->M[1][3] = 0.0f;
    }

    Matrix2x4& AppendScaling(T sx, T sy) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? sx : sy;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendScaling(const Size<T>& scale) throw()
    {
        for (int r = 0; r < 2; ++r) {
            T s = (r == 0) ? scale.Width : scale.Height;
            this->M[r][0] *= s;
            this->M[r][1] *= s;
            this->M[r][2] *= s;
            this->M[r][3] *= s;
        }
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) throw()
    {
        this->M[0][3] += dx;
        this->M[1][3] += dy;
        return *this;
    }

    Matrix2x4& AppendTranslation(const Size<T>& d) throw()
    {
        return AppendTranslation(d.Width, d.Height);
    }
};

class TextureManager {
public:
    virtual ~TextureManager();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual bool IsNonPow2Supported(ImageFormat format, uint16_t use) throw();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual ImageFormat GetDrawableImageFormat() const throw();
};

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    virtual void AddRef() throw();
    virtual void Release() throw();

    int RefCount;
};

template <int Stat>
class NewOverrideBase {
};

class ImageBase;
class TextureManagerLocks;

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

class Texture : public RefCountVImpl, public NewOverrideBase<72>, public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;

    const Size<unsigned long>& GetImageSize() const throw() { return ImgSize; }
};

class RenderBuffer : public RefCountVImpl, public NewOverrideBase<72> {
public:
    virtual Texture* GetTexture() throw();
    virtual void vslot04();

    uint32_t Type;
    void* pManager;
    void* pRenderTargetData;
    Size<unsigned long> BufferSize;

    const Size<unsigned long>& GetBufferSize() const throw() { return BufferSize; }
};

class RenderTarget : public RenderBuffer {
public:
    virtual void SetInUse(int inUse) throw();

    Rect<int> ViewRect;

    const Rect<int>& GetViewRect() const throw() { return ViewRect; }
    Size<unsigned long> GetSize() const throw()
    {
        return Size<unsigned long>(
            static_cast<unsigned long>(ViewRect.Width()),
            static_cast<unsigned long>(ViewRect.Height()));
    }
};

class DrawableImage {
public:
    virtual ~DrawableImage();
    virtual void AddRef() throw();
    virtual void Release() throw();
    virtual void vslot03();
    virtual void vslot04();
    virtual Size<unsigned long> GetSize() const throw();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual Texture* GetTexture(TextureManager* pmanager) throw();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual RenderTarget* GetRenderTarget() const throw();
};

class Renderer2D;

class HAL {
public:
    virtual ~HAL();
    virtual void hs01(); virtual void hs02(); virtual void hs03(); virtual void hs04();
    virtual void hs05(); virtual void hs06(); virtual void hs07(); virtual void hs08();
    virtual void hs09(); virtual void hs10(); virtual void hs11(); virtual void hs12();
    virtual void hs13(); virtual void hs14(); virtual void hs15(); virtual void hs16();
    virtual void hs17(); virtual void hs18(); virtual void hs19(); virtual void hs20();
    virtual void hs21();
    virtual RenderTarget* CreateTempRenderTarget(const Size<unsigned long>& size, bool needsStencil) throw();
    virtual void hs23();
    virtual void PushRenderTarget(const Rect<float>& frameRect, RenderTarget* prt, unsigned flags, Color clearColor) throw();
    virtual void PopRenderTarget(unsigned flags) throw();
    virtual void hs26(); virtual void hs27(); virtual void hs28(); virtual void hs29();
    virtual void hs30(); virtual void hs31(); virtual void hs32(); virtual void hs33();
    virtual void hs34(); virtual void hs35(); virtual void hs36(); virtual void hs37();
    virtual void hs38(); virtual void hs39(); virtual void hs40(); virtual void hs41();
    virtual void hs42(); virtual void hs43(); virtual void hs44(); virtual void hs45();
    virtual void hs46(); virtual void hs47(); virtual void hs48(); virtual void hs49();
    virtual void hs50(); virtual void hs51(); virtual void hs52(); virtual void hs53();
    virtual void hs54(); virtual void hs55(); virtual void hs56(); virtual void hs57();
    virtual void DrawableCopyback(Texture* ptex, const Matrix2x4<float>& mvp, const Matrix2x4<float>& texgen, unsigned flagMask = 0xffffffffu) throw();
    virtual void hs59(); virtual void hs60();
    virtual TextureManager* GetTextureManager() const throw();
    virtual void hs62(); virtual void hs63(); virtual void hs64(); virtual void hs65();
    virtual void hs66(); virtual void hs67(); virtual void hs68(); virtual void hs69();
    virtual void hs70();
    virtual float GetViewportScaling() const throw();
};

struct DICommandContext {
    Renderer2D* pR2D;
    HAL* pHAL;
};

struct DISourceImages;
class ImageData;

struct DICommand {
    virtual ~DICommand();
    virtual unsigned GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const;
    virtual unsigned GetSourceImages(DISourceImages*) const;
    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

    Ptr<DrawableImage> pImage;
};

struct DICommand_SourceRect : public DICommand {
    bool CalculateDestClippedRect(
        const Size<unsigned long>& srcSize,
        const Size<unsigned long>& dstSize,
        const Rect<long>& srcRect,
        Rect<long>& destClippedRect,
        Point<long>& delta) const throw();

    Ptr<DrawableImage> pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
};

template <class CMD>
struct DICommand_SourceRectImpl : public DICommand_SourceRect {
    static const unsigned MaximumDrawableSources = 3;

    virtual void ExecuteHW(DICommandContext& context) const throw();
    virtual void ExecuteHWCopyActionBase(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const;
    virtual void ExecuteHWGetImages(DrawableImage** images, Size<float>* readOffsets) const throw();
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** ptextures, const Matrix2x4<float>* texgen) const throw();
    virtual bool GetRequireSourceRead() const throw();
};

struct DICommand_Threshold;

// src: PC_PDB_2019 0x1423f9bd0
template <class CMD>
void DICommand_SourceRectImpl<CMD>::ExecuteHW(DICommandContext& context) const throw()
{
    TextureManager* pmanager = context.pHAL->GetTextureManager();
    DrawableImage* images[MaximumDrawableSources] = {};
    Size<float> readOffsets[MaximumDrawableSources];
    ExecuteHWGetImages(images, readOffsets);

    RenderTarget* prts[MaximumDrawableSources];
    Texture* ptextures[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        prts[i] = images[i] ? images[i]->GetRenderTarget() : 0;
        ptextures[i] = images[i] ? images[i]->GetTexture(pmanager) : 0;
    }

    Rect<long> destClippedRect(0, 0, 0, 0);
    Point<long> delta;
    CalculateDestClippedRect(pSource->GetSize(), pImage->GetSize(), SourceRect, destClippedRect, delta);

    bool pow2 = !pmanager->IsNonPow2Supported(pmanager->GetDrawableImageFormat(), 0x0480);
    bool requireSourceRead = GetRequireSourceRead();
    Ptr<RenderTarget> prt;

    if (requireSourceRead) {
        Size<unsigned long> imageSize(destClippedRect.Width(), destClippedRect.Height());
        if (pow2) {
            imageSize.Width = Alg::UpperPowerOfTwo(imageSize.Width);
            imageSize.Height = Alg::UpperPowerOfTwo(imageSize.Height);
        }
        prt = Pickable<RenderTarget>(context.pHAL->CreateTempRenderTarget(imageSize, false));
        context.pHAL->PushRenderTarget(
            Rect<float>(Size<float>(imageSize)),
            prt, 2, Color(0));
    }

    Matrix2x4<float> texgen[MaximumDrawableSources];
    for (unsigned i = 0; i < MaximumDrawableSources; ++i) {
        if (ptextures[i]) {
            texgen[i].AppendScaling(Size<float>(destClippedRect.GetSize()) / Size<float>(ptextures[i]->GetImageSize()));
                        Size<float> imgSize(ptextures[i]->GetImageSize());
            texgen[i].M[0][3] += readOffsets[i].Width / imgSize.Width;
            texgen[i].M[1][3] += readOffsets[i].Height / imgSize.Height;
        }
    }

    ExecuteHWCopyAction(context, ptextures, texgen);

    if (requireSourceRead) {
        context.pHAL->PopRenderTarget(2);
        Matrix2x4<float> mvp;
        Matrix2x4<float> texgenCopy;
        Size<long> clipInt = destClippedRect.GetSize();
        float w = static_cast<float>(clipInt.Width);
        float h = static_cast<float>(clipInt.Height);
        if (pow2) {
            w = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(w))));
            h = static_cast<float>(Alg::UpperPowerOfTwo(static_cast<unsigned long>(static_cast<int64_t>(h))));
        }
        mvp.AppendScaling(Size<float>(w, h) / Size<float>(prts[0]->GetSize()));
        mvp.AppendTranslation((readOffsets[0] - Size<float>(prts[0]->GetSize()) * 0.5f) / Size<float>(prts[0]->GetSize()));
        mvp.AppendScaling(2.0f, 2.0f * context.pHAL->GetViewportScaling());
        texgenCopy.AppendScaling(Size<float>(prt->GetSize()) / Size<float>(prt->GetBufferSize()));
        context.pHAL->DrawableCopyback(prt->GetTexture(), mvp, texgenCopy, 0xffffffffu);
        prt->SetInUse(0);
    }
}

template void DICommand_SourceRectImpl<DICommand_Threshold>::ExecuteHW(DICommandContext&) const throw();

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_SourceRectImpl_ExecuteHW_DICommand_Threshold

// @f4 0x1423fa250  Scaleform/render/Render_DrawableImage_HW.cpp:35
namespace ns_Scaleform_Render_DICommand_Clear_ExecuteHW {
struct Viewport { int32_t w; int32_t h; };
struct Color { uint32_t value; };
struct Args { Color color; Viewport vp; int32_t pad; };

extern "C" void Scaleform_Render_HAL_applyBlendMode_BlendMode(void* hal, int mode, bool a, bool b);

// src: PC_PDB_2019 0x1423fa250
void Scaleform_Render_DICommand_Clear_ExecuteHW(char* thisPtr, void* context)
{
    Scaleform_Render_HAL_applyBlendMode_BlendMode(((void**)context)[1], Scaleform::Render::Blend_OverwriteAll, true, true);

    void* obj = *(void**)(thisPtr + 8);
    void** vt = *(void***)obj;
    Args args;
    Viewport* pvp = ((Viewport* (*)(void*, Viewport*))vt[5])(obj, &args.vp);

    float wf = (float)(uint64_t)(uint32_t)pvp->w;
    float hf = (float)(uint64_t)(uint32_t)pvp->h;
    int32_t rect[4] = { 0, 0, (int32_t)wf, (int32_t)hf };
    args.color.value = *(uint32_t*)(thisPtr + 0x10);

    void** hvt = *(void***)((void**)context)[1];
    ((void (*)(void*, int32_t*, Color*, int))hvt[18])(((void**)context)[1], rect, &args.color, 0);
    Scaleform_Render_HAL_applyBlendMode_BlendMode(((void**)context)[1], Scaleform::Render::Blend_None, false, false);
}
}   // namespace ns_Scaleform_Render_DICommand_Clear_ExecuteHW

// @f4 0x1423fa480  Scaleform/render/Render_DrawableImage_HW.cpp:293
namespace ns_Scaleform_Render_DICommand_FillRect_ExecuteHW {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_HW.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423fa480

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(const Color &c)                                              { SetColor(c); }
    inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
};
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    template<class S>
    inline operator Rect<S>() const                              { return Rect<S>((S)x1, (S)y1, (S)x2, (S)y2); }
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class HAL;
class Renderer2D;
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class ContextCaptureNotify;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
}}}
namespace Scaleform { namespace Render {
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    bool                    IsTransparent() const  { return Transparent; }
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
};
}}
namespace Scaleform { namespace Render {
struct DICommandContext
{
    Renderer2D*     pR2D;
    Render::HAL*    pHAL;
};
struct DICommand
{
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
};
struct DICommand_FillRect : public DICommandImpl<DICommand_FillRect>
{
    Rect<SInt32> ApplyRect;
    Color        FillColor;
    virtual void ExecuteHW(DICommandContext& context) const;
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    void                  applyBlendMode(BlendMode mode, bool sourceAc = false, bool forceAc = false);
};
}}
namespace Scaleform { namespace Render {
void DICommand_FillRect::ExecuteHW(DICommandContext& context) const
{
    context.pHAL->applyBlendMode(Blend_OverwriteAll, true, true);
    Color fill = FillColor;
    if ( !pImage->IsTransparent() )
        fill.SetAlpha(0xFF);
    context.pHAL->clearSolidRectangle(ApplyRect, fill, false);
}
}}
}   // namespace ns_Scaleform_Render_DICommand_FillRect_ExecuteHW

// @f4 0x1423fa940  Scaleform/render/Render_DrawableImage_HW.cpp:86
namespace ns_Scaleform_Render_DICommand_ColorTransform_ExecuteHWCopyAction {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_HW.cpp, DICommand_ColorTransform::ExecuteHWCopyAction
// src: PC_PDB_2019 0x1423fa940

namespace Scaleform { namespace Render {

enum BlendMode { Blend_Overwrite = 15, Blend_OverwriteAll = 16 };

class Texture;
template<class C> struct Matrix2x4 { float M[2][4]; };
typedef Matrix2x4<float> Matrix2F;

__declspec(align(16)) struct Cxform
{
    float M[2][4];
};

class HAL
{
public:
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual void h6();
    virtual void h7();
    virtual void h8();
    virtual void h9();
    virtual void h10();
    virtual void h11();
    virtual void h12();
    virtual void h13();
    virtual void h14();
    virtual void h15();
    virtual void h16();
    virtual void h17();
    virtual void h18();
    virtual void h19();
    virtual void h20();
    virtual void h21();
    virtual void h22();
    virtual void h23();
    virtual void h24();
    virtual void h25();
    virtual void h26();
    virtual void h27();
    virtual void h28();
    virtual void h29();
    virtual void h30();
    virtual void h31();
    virtual void h32();
    virtual void h33();
    virtual void h34();
    virtual void h35();
    virtual void h36();
    virtual void h37();
    virtual void h38();
    virtual void h39();
    virtual void h40();
    virtual void h41();
    virtual void h42();
    virtual void h43();
    virtual void h44();
    virtual void h45();
    virtual void h46();
    virtual void h47();
    virtual void h48();
    virtual void h49();
    virtual void h50();
    virtual void h51();
    virtual void DrawableCxform(Texture** tex, const Matrix2F* texgen, const Cxform* cx);
    void Scaleform_Render_HAL_applyBlendMode_BlendMode(BlendMode mode, bool a, bool b);
};

struct DICommandContext
{
    void* pR2D;
    HAL*  pHAL;
};

class DrawableImage
{
public:
    char pad[0x48];
    bool Transparent;
    bool IsTransparent() const { return Transparent; }
};

struct DICommand_ColorTransform
{
    virtual ~DICommand_ColorTransform();
    DrawableImage*  pImage;
    char            pad[0x20];
    Cxform          Cx;

    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const;
};

void DICommand_ColorTransform::ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const
{
    context.pHAL->Scaleform_Render_HAL_applyBlendMode_BlendMode(pImage->IsTransparent() ? Blend_OverwriteAll : Blend_Overwrite, true, true);
    Cxform cx = Cx;

    if (!pImage->IsTransparent())
    {
        float falpha = cx.M[0][3] + cx.M[1][3];
        for (int i = 0; i < 3; ++i)
        {
            cx.M[0][i] *= falpha;
            cx.M[1][i] *= falpha;
        }
        cx.M[0][3] = 1.0f;
        cx.M[1][3] = 0.0f;
    }

    context.pHAL->DrawableCxform(tex + 1, texgen + 1, &cx);
}

}}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_ExecuteHWCopyAction

// @f4 0x1423faae0  Scaleform/render/Render_DrawableImage_HW.cpp:238
namespace ns_Scaleform_Render_DICommand_CopyChannel_ExecuteHWCopyAction {
namespace Scaleform {
namespace Render {

class Renderer2D;
class Texture;
template <class T> class Matrix2x4;

// src: reasoned from the identity and channel-selection matrices.
template <class T> class Matrix4x4
{
public:
    T M[4][4];

    Matrix4x4()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }
};

// src: reasoned from the overwrite modes used for opaque and transparent images.
enum BlendMode
{
    Blend_Overwrite = 15,
    Blend_OverwriteAll = 16
};

class HAL
{
    // src: reasoned from the position of DrawableCopyChannel in the virtual table.
    virtual void UnresolvedVirtual00();
    virtual void UnresolvedVirtual01();
    virtual void UnresolvedVirtual02();
    virtual void UnresolvedVirtual03();
    virtual void UnresolvedVirtual04();
    virtual void UnresolvedVirtual05();
    virtual void UnresolvedVirtual06();
    virtual void UnresolvedVirtual07();
    virtual void UnresolvedVirtual08();
    virtual void UnresolvedVirtual09();
    virtual void UnresolvedVirtual10();
    virtual void UnresolvedVirtual11();
    virtual void UnresolvedVirtual12();
    virtual void UnresolvedVirtual13();
    virtual void UnresolvedVirtual14();
    virtual void UnresolvedVirtual15();
    virtual void UnresolvedVirtual16();
    virtual void UnresolvedVirtual17();
    virtual void UnresolvedVirtual18();
    virtual void UnresolvedVirtual19();
    virtual void UnresolvedVirtual20();
    virtual void UnresolvedVirtual21();
    virtual void UnresolvedVirtual22();
    virtual void UnresolvedVirtual23();
    virtual void UnresolvedVirtual24();
    virtual void UnresolvedVirtual25();
    virtual void UnresolvedVirtual26();
    virtual void UnresolvedVirtual27();
    virtual void UnresolvedVirtual28();
    virtual void UnresolvedVirtual29();
    virtual void UnresolvedVirtual30();
    virtual void UnresolvedVirtual31();
    virtual void UnresolvedVirtual32();
    virtual void UnresolvedVirtual33();
    virtual void UnresolvedVirtual34();
    virtual void UnresolvedVirtual35();
    virtual void UnresolvedVirtual36();
    virtual void UnresolvedVirtual37();
    virtual void UnresolvedVirtual38();
    virtual void UnresolvedVirtual39();
    virtual void UnresolvedVirtual40();
    virtual void UnresolvedVirtual41();
    virtual void UnresolvedVirtual42();
    virtual void UnresolvedVirtual43();
    virtual void UnresolvedVirtual44();
    virtual void UnresolvedVirtual45();
    virtual void UnresolvedVirtual46();
    virtual void UnresolvedVirtual47();
    virtual void UnresolvedVirtual48();
    virtual void UnresolvedVirtual49();
    virtual void UnresolvedVirtual50();
    virtual void UnresolvedVirtual51();
    virtual void UnresolvedVirtual52();
    virtual void UnresolvedVirtual53();

public:
    // src: PC_PDB_2019 0x14214b810
    virtual void DrawableCopyChannel(Texture** tex, const Matrix2x4<float>* texgen,
                                     const Matrix4x4<float>* cxmul);

    // src: PC_PDB_2019 0x142335d10
    void applyBlendMode(BlendMode mode, bool, bool);
};

// src: PC_PDB_2019 0x1423faae0
struct DICommandContext
{
    Renderer2D* pR2D;
    HAL* pHAL;
};

class DrawableImage
{
    // Unresolved fields preceding Transparent.
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;

public:
    // src: reasoned from the channel mask values and the image's transparency flag.
    enum ChannelBits
    {
        Channel_Red = 1,
        Channel_Green = 2,
        Channel_Blue = 4,
        Channel_Alpha = 8
    };

    bool Transparent;
};

// src: PC_PDB_2019 0x1422d3820
template <class T> class Rect;
template <class T> class Point;

template <> class Rect<long>
{
    long x1, y1, x2, y2;
};

template <> class Point<long>
{
    long x, y;
};

// src: PC_PDB_2019 0x1423faae0
struct DICommand_CopyChannel
{
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** tex,
                                     const Matrix2x4<float>* texgen) const;

    DrawableImage* pImage;
    DrawableImage* pSource;
    Rect<long> SourceRect;
    Point<long> DestPoint;
    DrawableImage::ChannelBits SourceChannel;
    DrawableImage::ChannelBits DestChannel;
};

// src: PC_PDB_2019 0x1423faae0
void DICommand_CopyChannel::ExecuteHWCopyAction(DICommandContext& context, Texture** tex,
                                               const Matrix2x4<float>* texgen) const
{
    Matrix4x4<float> cxmul[2];
    int destIndex = 0;
    int sourceIndex = 0;

    switch (DestChannel)
    {
    case DrawableImage::Channel_Red: destIndex = 0; break;
    case DrawableImage::Channel_Green: destIndex = 1; break;
    case DrawableImage::Channel_Blue: destIndex = 2; break;
    case DrawableImage::Channel_Alpha: destIndex = 3; break;
    }

    switch (SourceChannel)
    {
    case DrawableImage::Channel_Red: sourceIndex = 0; break;
    case DrawableImage::Channel_Green: sourceIndex = 1; break;
    case DrawableImage::Channel_Blue: sourceIndex = 2; break;
    case DrawableImage::Channel_Alpha: sourceIndex = 3; break;
    }

    cxmul[0].M[destIndex][destIndex] = 0;
    memset(cxmul[1].M, 0, sizeof(cxmul[1].M));
    cxmul[1].M[destIndex][sourceIndex] = 1;

    context.pHAL->applyBlendMode(pImage->Transparent ? Blend_OverwriteAll : Blend_Overwrite,
                                  true, true);
    context.pHAL->DrawableCopyChannel(tex, texgen, cxmul);
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_ExecuteHWCopyAction

// @f4 0x1423fac30  Scaleform/render/Render_DrawableImage_HW.cpp:285
namespace ns_Scaleform_Render_DICommand_CopyPixels_ExecuteHWCopyAction {
// src: PC_PDB_2019 0x1423fac30 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class Pointee>
    class Ptr
    {
    public:
        Pointee* operator->() const { return pObject; }

        Pointee* pObject;
    };

    namespace Render
    {
        class Texture;

        // src: PDB 1.10.155 (enumerators used here)
        enum BlendMode
        {
            Blend_Overwrite = 15,
            Blend_OverwriteAll = 16
        };

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        // the library aligns the float matrix data to 16 bytes for its SIMD code
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, constructor, SetMatrix, Scaling, Translation, Prepend, operator*)
        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
            {
                SetMatrix(v0, v1, v2, v3, v4, v5, v6, v7);
            }

            // copies go element by element
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            const Matrix2x4& operator=(const Matrix2x4& m)
            {
                SetMatrix(m);
                return *this;
            }

            void SetMatrix(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
            }

            void SetMatrix(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
            {
                M[0][0] = v0;
                M[0][1] = v1;
                M[0][2] = v2;
                M[0][3] = v3;
                M[1][0] = v4;
                M[1][1] = v5;
                M[1][2] = v6;
                M[1][3] = v7;
            }

            static Matrix2x4 Scaling(T sx, T sy)
            {
                return Matrix2x4(sx, 0.0, 0.0, 0.0, 0.0, sy, 0.0, 0.0);
            }

            static Matrix2x4 Translation(T dx, T dy)
            {
                return Matrix2x4(1.0, 0.0, 0.0, dx, 0.0, 1.0, 0.0, dy);
            }

            Matrix2x4& Prepend(const Matrix2x4& m);

            friend const Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
            {
                return Matrix2x4(m1).Prepend(m2);
            }
        };

        // m's transform is applied first, then this one
        template <class T>
        Matrix2x4<T>& Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
        {
            Matrix2x4<T> t = *this;
            M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
            M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
            M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
            M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
            M[0][2] = M[1][2] = 0;
            M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
            M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
            return *this;
        }

        typedef Matrix2x4<float> Matrix2F;

        // src: PDB 1.10.155 (member Transparent, IsTransparent)
        class DrawableImage
        {
        public:
            bool IsTransparent() const { return Transparent; }

            uint8_t unknown000[0x48];
            bool Transparent;
        };

        // src: PDB 1.10.155 (applyBlendMode, slot 56)
        class HAL
        {
        public:
            void applyBlendMode(BlendMode, bool, bool);

            virtual ~HAL();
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
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void DrawableCopyPixels(Texture**, const Matrix2F*, const Matrix2F&, bool, bool);
        };

        // src: PDB 1.10.155 (members)
        struct DICommandContext
        {
            void* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (slot 0, member pImage)
        struct DICommand
        {
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        // src: PDB 1.10.155 (base, layout)
        struct DICommand_SourceRect : public DICommand
        {
            uint8_t unknown010[0x20];
        };

        // src: PDB 1.10.155 (base, slot 10)
        template <class Derived>
        struct DICommand_SourceRectImpl : public DICommand_SourceRect
        {
            virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const;
        };

        // src: PDB 1.10.155 (base, members, ExecuteHWCopyAction)
        struct DICommand_CopyPixels : public DICommand_SourceRectImpl<DICommand_CopyPixels>
        {
            virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const;

            Ptr<DrawableImage> pAlphaSource;
            uint8_t unknown038[0x8];
            bool MergeAlpha;
        };

        void DICommand_CopyPixels::ExecuteHWCopyAction(DICommandContext& context, Texture** tex,
                                                       const Matrix2F* texgen) const
        {
            // map the unit square to clip space, y flipped
            Matrix2F mvp = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
            context.pHAL->applyBlendMode(pImage->IsTransparent() ? Blend_OverwriteAll : Blend_Overwrite, true, true);
            context.pHAL->DrawableCopyPixels(tex, texgen, mvp, MergeAlpha, pImage->IsTransparent());
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_ExecuteHWCopyAction

// @f4 0x1423fad70  Scaleform/render/Render_DrawableImage_HW.cpp:316
namespace ns_Scaleform_Render_DICommand_Merge_ExecuteHWCopyAction {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_HW.cpp, DICommand_Merge::ExecuteHWCopyAction
// src: PC_PDB_2019 0x1423fad70

extern "C" void* memset(void*, int, size_t);

namespace Scaleform { namespace Render {

template<typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};

template<>
class Matrix4x4Data<float>
{
public:
    static const unsigned Rows = 4;
    __declspec(align(16)) float M[Rows][4];
};

template<typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;
    Matrix4x4() { SetIdentity(); }
    void SetIdentity();
    void Clear() { memset(M, 0, sizeof(M)); }
};

template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();

    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}
typedef Matrix4x4<float> Matrix4F;

template<typename T>
class Matrix2x4Data
{
public:
    __declspec(align(16)) T M[2][4];
};
typedef Matrix2x4Data<float> Matrix2F;

namespace Alg
{
    template<typename T> inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    template<typename T> inline const T Max(const T a, const T b) { return (b < a) ? a : b; }
    template<typename T> inline const T Clamp(const T v, const T minVal, const T maxVal)
    { return Max<T>(minVal, Min<T>(v, maxVal)); }
}

enum BlendMode
{
    Blend_OverwriteAll = 16,
    Blend_Overwrite    = 15
};

class Texture;

class HAL
{
public:
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();
    virtual void h10(); virtual void h11(); virtual void h12(); virtual void h13(); virtual void h14();
    virtual void h15(); virtual void h16(); virtual void h17(); virtual void h18(); virtual void h19();
    virtual void h20(); virtual void h21(); virtual void h22(); virtual void h23(); virtual void h24();
    virtual void h25(); virtual void h26(); virtual void h27(); virtual void h28(); virtual void h29();
    virtual void h30(); virtual void h31(); virtual void h32(); virtual void h33(); virtual void h34();
    virtual void h35(); virtual void h36(); virtual void h37(); virtual void h38(); virtual void h39();
    virtual void h40(); virtual void h41(); virtual void h42(); virtual void h43(); virtual void h44();
    virtual void h45(); virtual void h46(); virtual void h47(); virtual void h48(); virtual void h49();
    virtual void h50(); virtual void h51(); virtual void h52(); virtual void h53(); virtual void h54();
    virtual void DrawableMerge(Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul);
    void applyBlendMode(BlendMode mode, bool sourceAc = false, bool forceAc = false);
};

struct DICommandContext
{
    void* pR2D;
    HAL*  pHAL;
};

class DrawableImage
{
public:
    char pad[0x48];
    bool Transparent;
    bool IsTransparent() const { return Transparent; }
};

template<class C>
class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
};

class DICommand_Merge
{
public:
    virtual ~DICommand_Merge();
    Ptr<DrawableImage> pImage;
    char     pad[0x30 - 0x10];
    unsigned RedMultiplier;
    unsigned GreenMultiplier;
    unsigned BlueMultiplier;
    unsigned AlphaMultiplier;

    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const;
};

void DICommand_Merge::ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const
{
    Matrix4F cxmul[2];
    float mult[4];
    mult[0] = Alg::Clamp<unsigned>(RedMultiplier, 0, 256)   / 256.0f;
    mult[1] = Alg::Clamp<unsigned>(GreenMultiplier, 0, 256) / 256.0f;
    mult[2] = Alg::Clamp<unsigned>(BlueMultiplier, 0, 256)  / 256.0f;
    mult[3] = Alg::Clamp<unsigned>(AlphaMultiplier, 0, 256) / 256.0f;
    for ( int i = 0; i < 4; ++i )
    {
        cxmul[0].M[i][i] = 1.0f - mult[i];
        cxmul[1].M[i][i] = mult[i];
    }

    context.pHAL->applyBlendMode(pImage->IsTransparent() ? Blend_OverwriteAll : Blend_Overwrite, true, true);
    context.pHAL->DrawableMerge(tex, texgen, cxmul);
}

}}
}   // namespace ns_Scaleform_Render_DICommand_Merge_ExecuteHWCopyAction

// @f4 0x1423faf00  Scaleform/render/Render_DrawableImage_HW.cpp:336
namespace ns_Scaleform_Render_DICommand_PaletteMap_ExecuteHWCopyAction {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_HW.cpp, DICommand_PaletteMap::ExecuteHWCopyAction
// src: PC_PDB_2019 0x1423faf00

namespace Scaleform { namespace Render {

typedef int SInt32;
typedef unsigned int UInt32;

template<class T> struct Size
{
    T Width, Height;
    Size() {}
    explicit Size(T val) { Width = val; Height = val; }
    Size(T w, T h) { Width = w; Height = h; }
    Size(const Size<T>& sz) { Width = sz.Width; Height = sz.Height; }
    template<class S> operator Size<S>() const { return Size<S>((S)Width, (S)Height); }
    const Size<T>& operator = (const Size<T>& sz) { Width = sz.Width; Height = sz.Height; return *this; }
    const Size<T> operator - (const Size<T>& sz) const { return Size<T>(Width - sz.Width, Height - sz.Height); }
    const Size<T> operator / (const Size<T>& sz) const { return Size<T>(Width / sz.Width, Height / sz.Height); }
    const Size<T> operator / (T value) const { return Size<T>(Width / value, Height / value); }
};

template<class T> struct Rect
{
    T x1, y1, x2, y2;
    Size<T> GetSize() const { return Size<T>(x2 - x1, y2 - y1); }
};

template<class T> struct Point { T x, y; };

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7) { SetMatrix(v0, v1, v2, v3, v4, v5, v6, v7); }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    void SetMatrix(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        M[0][0] = v0; M[0][1] = v1; M[0][2] = v2; M[0][3] = v3;
        M[1][0] = v4; M[1][1] = v5; M[1][2] = v6; M[1][3] = v7;
    }
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
    const Matrix2x4& operator = (const Matrix2x4& m) { SetMatrix(m); return *this; }

    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }
    Matrix2x4& AppendScaling(T sx, T sy)
    {
        M[0][0] *= sx; M[0][1] *= sx; M[0][2] *= sx; M[0][3] *= sx;
        M[1][0] *= sy; M[1][1] *= sy; M[1][2] *= sy; M[1][3] *= sy;
        return *this;
    }
    Matrix2x4& AppendScaling(Size<T> scale) { return AppendScaling(scale.Width, scale.Height); }
    Matrix2x4& AppendTranslation(T dx, T dy) { M[0][3] += dx; M[1][3] += dy; return *this; }

    static Matrix2x4 Translation(T dx, T dy)
    { return Matrix2x4<T>(1.0, 0.0, 0.0, dx, 0.0, 1.0, 0.0, dy); }
    static Matrix2x4 Scaling(T sx, T sy)
    { return Matrix2x4<T>(sx, 0.0, 0.0, 0.0, 0.0, sy, 0.0, 0.0); }

    friend const Matrix2x4 operator * (const Matrix2x4& m1, const Matrix2x4& m2)
    { return Matrix2x4<T>(m1).Prepend(m2); }
};
typedef Matrix2x4<float> Matrix2F;

class Texture;

class HAL
{
public:
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();
    virtual void h10(); virtual void h11(); virtual void h12(); virtual void h13(); virtual void h14();
    virtual void h15(); virtual void h16(); virtual void h17(); virtual void h18(); virtual void h19();
    virtual void h20(); virtual void h21(); virtual void h22(); virtual void h23(); virtual void h24();
    virtual void h25(); virtual void h26(); virtual void h27(); virtual void h28(); virtual void h29();
    virtual void h30(); virtual void h31(); virtual void h32(); virtual void h33(); virtual void h34();
    virtual void h35(); virtual void h36(); virtual void h37(); virtual void h38(); virtual void h39();
    virtual void h40(); virtual void h41(); virtual void h42(); virtual void h43(); virtual void h44();
    virtual void h45(); virtual void h46(); virtual void h47(); virtual void h48(); virtual void h49();
    virtual void h50(); virtual void h51(); virtual void h52(); virtual void h53(); virtual void h54();
    virtual void h55(); virtual void h56();
    virtual void DrawablePaletteMap(Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                    unsigned channelMask, const UInt32* channels);
};

struct DICommandContext
{
    void* pR2D;
    HAL*  pHAL;
};

class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual Size<UInt32> GetSize() const;
};

struct DICommand_PaletteMap
{
    virtual ~DICommand_PaletteMap();
    DrawableImage*  pImage;
    DrawableImage*  pSource;
    Rect<SInt32>    SourceRect;
    Point<SInt32>   DestPoint;
    UInt32*         Channels;
    UInt32          ChannelMask;

    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual bool GetRequireSourceRead() const;
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const;
};

void DICommand_PaletteMap::ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const
{
    Matrix2F mvp;

    if (GetRequireSourceRead())
    {
        mvp = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
    }
    else
    {
        mvp.AppendScaling((Size<float>)SourceRect.GetSize() / pImage->GetSize());
        Size<float> copyOffset = (Size<float>((float)DestPoint.x, (float)DestPoint.y) - ((Size<float>)pImage->GetSize()) / 2.0f) / pImage->GetSize();
        mvp.AppendTranslation(copyOffset.Width, copyOffset.Height);
        mvp.AppendScaling(2.0f, -2.0f);
    }

    context.pHAL->DrawablePaletteMap(tex, texgen, mvp, ChannelMask, Channels);
}

}}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_ExecuteHWCopyAction

// @f4 0x1423fb1a0  Scaleform/render/Render_DrawableImage_HW.cpp:358
namespace ns_Scaleform_Render_DICommand_Scroll_ExecuteHWCopyAction {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_HW.cpp, DICommand_Scroll::ExecuteHWCopyAction
// src: PC_PDB_2019 0x1423fb1a0

namespace Scaleform { namespace Render {

typedef int SInt32;
typedef unsigned int UInt32;

template<class T> struct Size
{
    T Width, Height;
    Size() {}
    explicit Size(T val) { Width = val; Height = val; }
    Size(T w, T h) { Width = w; Height = h; }
    Size(const Size<T>& sz) { Width = sz.Width; Height = sz.Height; }
    template<class S> operator Size<S>() const { return Size<S>((S)Width, (S)Height); }
    const Size<T>& operator = (const Size<T>& sz) { Width = sz.Width; Height = sz.Height; return *this; }
    const Size<T> operator - (const Size<T>& sz) const { return Size<T>(Width - sz.Width, Height - sz.Height); }
    const Size<T> operator / (const Size<T>& sz) const { return Size<T>(Width / sz.Width, Height / sz.Height); }
    const Size<T> operator / (T value) const { return Size<T>(Width / value, Height / value); }
};

template<class T> struct Rect
{
    T x1, y1, x2, y2;
    Size<T> GetSize() const { return Size<T>(x2 - x1, y2 - y1); }
};

template<class T> struct Point { T x, y; };

template<class T> class Matrix2x4Data { public: static const unsigned Rows = 2; T M[Rows][4]; };
template<> class Matrix2x4Data<float> { public: static const unsigned Rows = 2; __declspec(align(16)) float M[Rows][4]; };

template<class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    using Matrix2x4Data<T>::M;

    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7) { SetMatrix(v0, v1, v2, v3, v4, v5, v6, v7); }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    void SetMatrix(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        M[0][0] = v0; M[0][1] = v1; M[0][2] = v2; M[0][3] = v3;
        M[1][0] = v4; M[1][1] = v5; M[1][2] = v6; M[1][3] = v7;
    }
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
    const Matrix2x4& operator = (const Matrix2x4& m) { SetMatrix(m); return *this; }

    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }
    Matrix2x4& AppendScaling(T sx, T sy)
    {
        M[0][0] *= sx; M[0][1] *= sx; M[0][2] *= sx; M[0][3] *= sx;
        M[1][0] *= sy; M[1][1] *= sy; M[1][2] *= sy; M[1][3] *= sy;
        return *this;
    }
    Matrix2x4& AppendScaling(Size<T> scale) { return AppendScaling(scale.Width, scale.Height); }
    Matrix2x4& AppendTranslation(T dx, T dy) { M[0][3] += dx; M[1][3] += dy; return *this; }

    static Matrix2x4 Translation(T dx, T dy)
    { return Matrix2x4<T>(1.0, 0.0, 0.0, dx, 0.0, 1.0, 0.0, dy); }
    static Matrix2x4 Scaling(T sx, T sy)
    { return Matrix2x4<T>(sx, 0.0, 0.0, 0.0, 0.0, sy, 0.0, 0.0); }

    friend const Matrix2x4 operator * (const Matrix2x4& m1, const Matrix2x4& m2)
    { return Matrix2x4<T>(m1).Prepend(m2); }
};
typedef Matrix2x4<float> Matrix2F;

class Texture;

enum BlendMode { Blend_Overwrite = 15, Blend_OverwriteAll = 16 };

class HAL
{
public:
    virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4();
    virtual void h5(); virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();
    virtual void h10(); virtual void h11(); virtual void h12(); virtual void h13(); virtual void h14();
    virtual void h15(); virtual void h16(); virtual void h17(); virtual void h18(); virtual void h19();
    virtual void h20(); virtual void h21(); virtual void h22(); virtual void h23(); virtual void h24();
    virtual void h25(); virtual void h26(); virtual void h27(); virtual void h28(); virtual void h29();
    virtual void h30(); virtual void h31(); virtual void h32(); virtual void h33(); virtual void h34();
    virtual void h35(); virtual void h36(); virtual void h37(); virtual void h38(); virtual void h39();
    virtual void h40(); virtual void h41(); virtual void h42(); virtual void h43(); virtual void h44();
    virtual void h45(); virtual void h46(); virtual void h47(); virtual void h48(); virtual void h49();
    virtual void h50(); virtual void h51(); virtual void h52(); virtual void h53(); virtual void h54();
    virtual void h55(); virtual void h56(); virtual void h57();
    virtual void DrawableCopyback(Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned channelMask = 0xFFFFFFFF);
    virtual void h59(); virtual void h60(); virtual void h61(); virtual void h62(); virtual void h63();
    virtual void h64(); virtual void h65(); virtual void h66(); virtual void h67(); virtual void h68();
    virtual void h69(); virtual void h70();
    virtual float GetViewportScaling() const;
    void applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc);
};

struct DICommandContext
{
    void* pR2D;
    HAL*  pHAL;
};

class DrawableImage
{
public:
    char pad[0x48];
    bool IsTransparent() const { return Transparent; }
private:
    bool Transparent;
};

struct DICommand_Scroll
{
    virtual ~DICommand_Scroll();
    DrawableImage*  pImage;
    virtual void ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const;
};

void DICommand_Scroll::ExecuteHWCopyAction(DICommandContext& context, Texture** tex, const Matrix2F* texgen) const
{
    Matrix2F mvp = Matrix2F::Scaling(2, context.pHAL->GetViewportScaling() * 2) * Matrix2F::Translation(-0.5f, -0.5f);
    context.pHAL->applyBlendMode(pImage->IsTransparent() ? Blend_OverwriteAll : Blend_Overwrite, true, true);
    context.pHAL->DrawableCopyback(tex[0], mvp, texgen[1]);
}

}}
}   // namespace ns_Scaleform_Render_DICommand_Scroll_ExecuteHWCopyAction
