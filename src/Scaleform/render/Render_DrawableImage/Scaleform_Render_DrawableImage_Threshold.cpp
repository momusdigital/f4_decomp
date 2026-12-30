#include "f4_common.h"
#include <new>
#include <string.h>
#include "shared/Rect.h"

extern "C" {
extern void* Scaleform_Render_DICommand_vftable[];
extern void* Scaleform_Render_DICommand_SourceRect_vftable[];
extern void* Scaleform_Render_DICommand_Threshold_vftable[];
bool __fastcall Scaleform_Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Scaleform_Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);

}

struct LocalSize {
    uint32_t Width;
    uint32_t Height;
};

struct RefCounted {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetImageType() = 0;
    virtual void GetFormat() = 0;
    virtual LocalSize GetSize() const = 0;
};


struct Point {
    int32_t x;
    int32_t y;
    __forceinline Point(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point(const Point& o) { SetPoint(o.x, o.y); }
};

struct Context {
    uint8_t pad00[0x93];
    uint8_t DIChangesRequired;
};

struct DrawableImageContext {
    uint8_t pad00[0x148];
    Context* pControlContext;
};

struct DrawableImage : public RefCounted {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    DrawableImageContext* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->pControlContext) {
            pContext->pControlContext->DIChangesRequired = 1;
        }
        if (!Scaleform_Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Scaleform_Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes a Threshold drawable image command with source rect, destination point, and threshold parameters.
    // src: PC_PDB_2019 0x1422dc130
    void Threshold(DrawableImage* src, const Rect& srcRect, const Point& dstPt, uint32_t op, unsigned long threshold, unsigned long color, unsigned long mask, bool copySource);
};

struct Ptr {
    DrawableImage* p;
    __forceinline Ptr(DrawableImage* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr(const Ptr& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr() {
        if (p) p->Release();
    }
};

struct DICommand {
    void** vtable;
    Ptr pImage;
    __forceinline DICommand(DrawableImage* img) : vtable(Scaleform_Render_DICommand_vftable), pImage(img) {}
    __forceinline DICommand(const DICommand& o) : vtable(Scaleform_Render_DICommand_vftable), pImage(o.pImage) {}
    __forceinline ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
};

struct DICommand_SourceRectBase : public DICommand {
    __forceinline DICommand_SourceRectBase(DrawableImage* img) : DICommand(img) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
    __forceinline DICommand_SourceRectBase(const DICommand_SourceRectBase& o) : DICommand(o) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
};

struct DICommand_SourceRect : public DICommand_SourceRectBase {
    Ptr pSource;
    Rect SourceRect;
    Point DestPoint;
    __forceinline DICommand_SourceRect(DrawableImage* img, DrawableImage* src,
                                           const Rect& r, const Point& pt)
        : DICommand_SourceRectBase(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect(const DICommand_SourceRect& o)
        : DICommand_SourceRectBase(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase : public DICommand_SourceRect {
    __forceinline DICommand_DerivedBase(DrawableImage* img, DrawableImage* src,
                                            const Rect& r, const Point& pt)
        : DICommand_SourceRect(img, src, r, pt) {
        vtable = Scaleform_Render_DICommand_Threshold_vftable;
    }
    __forceinline DICommand_DerivedBase(const DICommand_DerivedBase& o)
        : DICommand_SourceRect(o) {
        vtable = Scaleform_Render_DICommand_Threshold_vftable;
    }
};

struct DICommand_Threshold : public DICommand_DerivedBase {
    uint32_t Op;
    uint32_t ThresholdVal;
    uint32_t Color;
    uint32_t Mask;
    bool CopySource;
    uint8_t pad41[7];

    __forceinline DICommand_Threshold(DrawableImage* img, DrawableImage* src,
                                          const Rect& r, const Point& pt,
                                          uint32_t op, uint32_t th, uint32_t col, uint32_t mask, bool copySrc)
        : DICommand_DerivedBase(img, src, r, pt),
          Op(op), ThresholdVal(th), Color(col), Mask(mask), CopySource(copySrc) {}
    __forceinline DICommand_Threshold(const DICommand_Threshold& o)
        : DICommand_DerivedBase(o),
          Op(o.Op), ThresholdVal(o.ThresholdVal), Color(o.Color), Mask(o.Mask), CopySource(o.CopySource) {}
};

void DrawableImage::Threshold(DrawableImage* source, const Rect& sourceRect, const Point& destPoint,
                                  uint32_t op, unsigned long threshold, unsigned long color, unsigned long mask, bool copySource) {
    addCommand(DICommand_Threshold(this, source, sourceRect, destPoint, op, threshold, color, mask, copySource));
}
