// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::FloodFill (and addCommand)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
#include "f4_common.h"
#include <new>

namespace Scaleform {

class Lock { public: char pad[0x28]; };

template<class T> class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T* p) { if (p) p->AddRef(); pObject = p; }
    Ptr(const Ptr<T>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Render {

template<class T> class Point
{
public:
    T x, y;
    inline Point(const Point<T>& pt) { SetPoint(pt); }
    inline void SetPoint(T x_, T y_) { x = x_; y = y_; }
    inline void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
};

class Color
{
public:
    unsigned long Raw;
    Color(const Color& c) : Raw(c.Raw) {}
};

class DrawableImage;
struct DICommandContext;
struct DISourceImages;
struct ImageData;

enum DICommandType { };

struct DICommand
{
    enum RenderCaps { RC_CPU_Return = 0x10 };

    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const = 0;
    virtual unsigned GetSourceImages(DISourceImages*) const { return 0; }
    bool ExecuteSWOnAddCommand(DrawableImage* i) const;
    virtual void ExecuteHW(DICommandContext&) const { }
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc = 0) const { }
    virtual void ExecuteDiscard() { }

protected:
    Ptr<DrawableImage> pImage;
};

template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl() {}
    DICommandImpl(DrawableImage* image) : B(image) { }
    virtual unsigned GetSize() const { return sizeof(D); }
};

struct DICommand_FloodFill : public DICommandImpl<DICommand_FloodFill>
{
    Point<long> Pt;
    Color       FillColor;

    DICommand_FloodFill(DrawableImage* image, const Point<long>& pt, Color color)
        : DICommandImpl<DICommand_FloodFill>(image), Pt(pt), FillColor(color)
    { }

    virtual DICommandType GetType() const;
    virtual unsigned GetCPUCaps() const;
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src = 0) const;
};

class DICommandQueue
{
public:
    char   pad0[0x70];
    Lock   QueueLock;

    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            ::new(buffer) C(src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src) { return AddCommand_NTS(src); }

    void ExecuteCommandsAndWait();
protected:
    void* allocCommandFromPage(unsigned size, Lock* locked);
};

class ControlContext
{
public:
    char pad[0x93];
    volatile bool DIChangesRequired;
    void SetDIChangesRequired() { DIChangesRequired = true; }
};

class DrawableImageContext
{
public:
    char pad[0x148];
    ControlContext* pControlContext;
    ControlContext* GetControlContext() const { return pControlContext; }
};

class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
    char pad[0x48];
};

class DrawableImage : public Image
{
public:
    Ptr<DICommandQueue>        pQueue;
    char                       pad2[0xb0 - 0x58];
    Ptr<DrawableImageContext>  pContext;

    void FloodFill(const Point<long>& pt, Color color);
    template<class C> void addCommand(const C& cmd);
};

template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();

    if (cmd.ExecuteSWOnAddCommand(this))
        return;

    pQueue->AddCommand(cmd);

    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}

// src: PC_PDB_2019 0x1422d9910
void DrawableImage::FloodFill(const Point<long>& pt, Color color)
{
    addCommand(DICommand_FloodFill(this, pt, color));
}

}}
