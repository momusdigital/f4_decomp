// Functions of Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <windows.h>
#include <stdint.h>
#include <string.h>

// @f4 0x142250a80  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:323
extern uint64_t security_cookie;
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
extern void Scaleform_SFsprintf(uint64_t, uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateIOErrorEventObject(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_display_Loader_ExecuteErrorEvent(int64_t self,uint64_t url)
{
  uint64_t value1;
  uint8_t buffer448 [32];
  uint64_t buffer428 [2];
  uint8_t buffer418 [1024];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer448;
  if (*(int64_t *)(self + 0x78) != 0) {
    Scaleform_SFsprintf((uint64_t)(buffer418), (uint64_t)(0x400), (uint64_t)("Error reading %s"), (uint64_t)(url));
    value1 = *(uint64_t *)(self + 0x78);
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateIOErrorEventObject((uint64_t)(value1), (uint64_t)(buffer428), (uint64_t)(buffer418));
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr((uint64_t)(buffer428[0] + 0x50), (uint64_t)(value1));
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent((uint64_t)(value1), (uint64_t)(buffer428[0]), (uint64_t)(0));
    uint64_t last = buffer428[0];
    if (((last != 0) && ((last & 1) == 0)) &&
       ((*(uint32_t *)(last + 0x20) & 0x3fffff) != 0)) {
      *(uint32_t *)(last + 0x20) = *(uint32_t *)(last + 0x20) - 1;
      Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)last);
    }
  }
  return;
}

// @f4 0x142256ee0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:266
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_applyFilter {
extern const char str_The_method_BitmapData_applyFilter_unsupp[];
namespace Scaleform {
namespace Render {
template <class T> class Point {
public:
  T x, y;
  Point(T x, T y) : x(x), y(y) {}
};
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
};
class Filter {
public:
  char refState[16];
  int Type;
};
class DrawableImage {
public:
  void ApplyFilter(DrawableImage *, const Rect<long> &, const Point<long> &,
                   Filter *);
};
} // namespace Render
namespace GFx {
class ASStringManager;
class ASStringNode {
public:
  const char *pData;
  ASStringManager *pManager;
  ASStringNode *pLower;
  unsigned long RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASConstString {
public:
  ASStringNode *pNode;
  ASConstString(ASStringNode *node) : pNode(node) {}
};
class ASString : public ASConstString {
public:
  ASString(ASStringNode *const &p) : ASConstString(p) { ++pNode->RefCount; }
  ASString(const ASString &rhs) : ASConstString(rhs.pNode) {
    ++pNode->RefCount;
  }
  ~ASString() {
    ASStringNode *p = pNode;
    if (!--p->RefCount)
      p->ReleaseNode();
  }
};
namespace AS3 {
class Value;
class VM {
public:
  char vmState[32];
  struct UI {
    virtual ~UI();
    virtual void Output(int, const char *);
  } *pUI;
  enum ErrorID {
    UnsupportedTransparency = 2077,
    NullArgument = 2007,
    InvalidBitmap = 2015,
    InvalidArgument = 1508
  };
  class Error {
    int id;
    ASString Message;

  public:
    Error(ErrorID, VM &);
  };
  void ThrowArgumentError(const Error &) throw();
};

struct Traits {
  char state[128];
  VM *pVM;
};
namespace Instances {
namespace fl {
class Object {
public:
  virtual ~Object();
  void *gcLinks[4];
  Traits *pTraits;
  void *DynAttrs;
  void *pUserDataHolder;
};
} // namespace fl
namespace fl_geom {
class Point : public fl::Object {
public:
  double x, y;
};
class Rectangle : public fl::Object {
public:
  double height, width, x, y;
};
} // namespace fl_geom
namespace fl_filters {
class BitmapFilter : public fl::Object {
public:
  Render::Filter *pFilter;
};
} // namespace fl_filters
namespace fl_display {
class BitmapData : public fl::Object {

  VM &GetVM() const { return *pTraits->pVM; }

public:
  Render::DrawableImage *getDrawableImageFromBitmapData(BitmapData *);

  void transparentGet(bool &);
  void applyFilter(const Value &, BitmapData *, fl_geom::Rectangle *,
                   fl_geom::Point *, fl_filters::BitmapFilter *);
};
// src: PC_PDB_2019 0x142256ee0
void BitmapData::applyFilter(const Value &, BitmapData *sourceBitmapData,
                             fl_geom::Rectangle *sourceRect,
                             fl_geom::Point *destPoint,
                             fl_filters::BitmapFilter *filter) {
  if (!sourceBitmapData) {
    VM &vm = GetVM();
    vm.ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!sourceRect) {
    VM &vm = GetVM();
    vm.ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!destPoint) {
    VM &vm = GetVM();
    vm.ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!filter) {
    VM &vm = GetVM();
    vm.ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  Render::DrawableImage *dst = getDrawableImageFromBitmapData(this);
  if (!dst) {
    VM &vm = GetVM();
    vm.ThrowArgumentError(VM::Error(VM::InvalidBitmap, vm));
    return;
  }
  Render::DrawableImage *src = getDrawableImageFromBitmapData(sourceBitmapData);
  Render::Rect<long> rect = {(long)sourceRect->x, (long)sourceRect->y,
                             (long)(sourceRect->x + sourceRect->width),
                             (long)(sourceRect->y + sourceRect->height)};
  Render::Point<long> pt((long)destPoint->x, (long)destPoint->y);
  Render::Filter *f = filter->pFilter;
  if (!f) {
    GetVM().pUI->Output(2, str_The_method_BitmapData_applyFilter_unsupp);
    return;
  }
  {
    bool transparent;
    transparentGet(transparent);
    switch (f->Type) {
    case 0:
    case 8:
      break;
    case 1:
    case 2:
    case 3:
      if (!transparent) {
        VM &vm = GetVM();
        vm.ThrowArgumentError(VM::Error(VM::UnsupportedTransparency, vm));
        return;
      }
      break;
    case 10: {
      bool sourceTransparent;
      sourceBitmapData->transparentGet(sourceTransparent);
      if (sourceTransparent != transparent) {
        VM &vm = GetVM();
        vm.ThrowArgumentError(VM::Error(VM::UnsupportedTransparency, vm));
        return;
      }
      break;
    }
    default:
      GetVM().pUI->Output(2, str_The_method_BitmapData_applyFilter_unsupp);
      return;
    }
    dst->ApplyFilter(src, rect, pt, f);
  }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_applyFilter

// @f4 0x142257230  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:115
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_beginBitmapFill {
// src: PC_PDB_2019 0x142257230
namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4
{
public:
    Matrix2x4() { M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0; M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0; }
    Matrix2x4& operator=(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
        return *this;
    }
    __declspec(align(16)) T M[2][4];
};
}

namespace GFx {
class ImageResource;
enum FillType { Fill_TiledSmoothImage = 0x40, Fill_ClippedSmoothImage = 0x41, Fill_TiledImage = 0x42, Fill_ClippedImage = 0x43 };
class DrawingContext
{
public:
    bool AcquirePath(bool newShapeFlag);
    void BeginBitmapFill(FillType fillType, ImageResource* pimageRes, const Render::Matrix2x4<float>& mtx);
};

namespace AS3 {
class Value { public: char data[0x20]; };
namespace Instances {
namespace fl_geom { class Matrix { public: Render::Matrix2x4<float> GetMatrixF() const; }; }
namespace fl_display {
class BitmapData { public: ImageResource* GetImageResource(); };

class Graphics
{
public:
    void beginBitmapFill(const Value& result, BitmapData* bitmap, fl_geom::Matrix* matrix, bool repeat, bool smooth);
    char pad00[0x40];
    DrawingContext* pDrawing;   // +0x40
};

void Graphics::beginBitmapFill(const Value& result, BitmapData* bitmap, fl_geom::Matrix* matrix, bool repeat, bool smooth)
{
    if (bitmap)
    {
        ImageResource* pimgRes = bitmap->GetImageResource();
        if (pimgRes)
        {
            Render::Matrix2x4<float> mtxF;
            if (matrix)
                mtxF = matrix->GetMatrixF();
            FillType fillType;
            if (smooth)
                fillType = repeat ? Fill_TiledSmoothImage : Fill_ClippedSmoothImage;
            else
                fillType = repeat ? Fill_TiledImage : Fill_ClippedImage;
            pDrawing->AcquirePath(true);
            pDrawing->BeginBitmapFill(fillType, pimgRes, mtxF);
        }
    }
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_beginBitmapFill

// @f4 0x142257a80  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:352
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_colorTransform {
namespace Scaleform {
namespace Render {
template <class T>
class Rect {
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

private:
    T x1, y1, x2, y2;
};

class Cxform {
    float M[2][4];
};

class DrawableImage {
public:
    void ColorTransform(const Rect<long>& rect, const Cxform& transform);
};
}

namespace GFx {
class ASStringNode {
public:
    void ReleaseNode();

    unsigned char StringState[0x18];
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

private:
    ASStringNode* pNode;
};

namespace AS3 {
class Value;

class VM {
public:
    enum ErrorID { InvalidBitmapData = 2015, MissingColorTransformArgument = 2077 };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID Id;
        ASString Message;
    };
};

class Traits {
public:
    unsigned char TraitsState[0x80];
    VM* pVM;
};

namespace Instances {
namespace fl_geom {
class ColorTransform;

class Rectangle {
public:
    unsigned char ObjectState[0x40];
    double height;
    double width;
    double x;
    double y;
};
}

namespace fl_display {
class BitmapData {
public:
    void colorTransform(const Value& result, fl_geom::Rectangle* rect, fl_geom::ColorTransform* transform);
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmap);

private:
    unsigned char ObjectState[0x28];
    Traits* pTraits;
};
}
}

namespace ClassTraits {
namespace fl_geom {
class ColorTransform {
public:
    static Render::Cxform GetCxformFromColorTransform(Instances::fl_geom::ColorTransform* transform);
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& error);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {
// src: PC_PDB_2019 0x142257a80
void BitmapData::colorTransform(const Value&, fl_geom::Rectangle* rect, fl_geom::ColorTransform* cTransform) {
    if (!rect) {
        VM& vm = *pTraits->pVM;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::MissingColorTransformArgument, vm));
        return;
    }
    if (!cTransform) {
        VM& vm = *pTraits->pVM;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::MissingColorTransformArgument, vm));
        return;
    }

    Render::DrawableImage* image = getDrawableImageFromBitmapData(this);
    if (!image) {
        VM& vm = *pTraits->pVM;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::InvalidBitmapData, vm));
    } else {
        const Render::Cxform cxform = ClassTraits::fl_geom::ColorTransform::GetCxformFromColorTransform(cTransform);
        const Render::Rect<long> area(static_cast<long>(rect->x), static_cast<long>(rect->y),
                                      static_cast<long>(rect->x + rect->width),
                                      static_cast<long>(rect->y + rect->height));
        image->ColorTransform(area, cxform);
    }
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_colorTransform

// @f4 0x142258230  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:412
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_copyChannel {
namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x1422d8660
template <class T>
class Rect {
public:
    T x1, y1, x2, y2;
};

template <class T>
class Point {
public:
    Point(T x, T y) : x(x), y(y) {}

    T x, y;
};

class DrawableImage {
public:
    enum ChannelBits { Red = 1, Green = 2, Blue = 4, Alpha = 8 };

    void CopyChannel(DrawableImage* source, const Rect<long>& sourceRect,
                     const Point<long>& destPoint, ChannelBits sourceChannel,
                     ChannelBits destChannel);
};

} // namespace Render

namespace GFx {

class ASStringManager;

// src: PC_PDB_2019 0x1421aca00
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode();

    // src: PC_PDB_2019 0x1420c65c0
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

// src: Reasoned string handle layout from the error message's reference release.
class ASString {
public:
    ~ASString() { pNode->Release(); }

private:
    ASStringNode* pNode;
};

namespace AS3 {

class Value;
class VM;

// src: Reasoned object layout from the object and traits references.
template <int Stat>
class RefCountCollector;

template <int Stat>
class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC();

    unsigned RefCount;
    unsigned RootIndex;
    RefCountCollector<Stat>* pCollector;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
};

class Traits : public RefCountBaseGC<328> {
public:
    const Traits* pParent;
    void* pTypeInfo;
    void* pConstructor;
    void* pNamespace;
    void* pName;
    void* pSlots;
    void* pVTable;
    void* pInterfaces;
    unsigned SlotCount;
    unsigned Flags;
    void* pClass;
    void* pInstanceTraits;
    VM* pVM;
};

// src: PC_PDB_2019 0x14205fb80
class VM {
public:
    enum ErrorID {
        eNullArgumentError = 2007,
        eInvalidBitmapData = 2015
    };

    class Error {
    public:
        Error(ErrorID errorId, VM& vm);

    private:
        ErrorID Id;
        ASString Message;
    };

    // Q14: ActionScript exceptions are recorded by the VM.
    void ThrowArgumentError(const Error& error) throw();

    // src: Reasoned name for reporting a VM error by ID.
    void ThrowError(ErrorID errorId)
    {
        ThrowArgumentError(Error(errorId, *this));
    }
};

// src: PC_PDB_2019 0x142061e40
class Object : public RefCountBaseGC<328> {
public:
    VM& GetVM() const { return *pTraits->pVM; }

private:
    class UserDataHolder;

    Traits* pTraits;
    void* pDynamicSlots;
    UserDataHolder* pUserData;
};

namespace Instances {
namespace fl {

// src: PC_PDB_2019 0x142166f40
class Object : public AS3::Object {};

} // namespace fl

namespace fl_geom {

// src: PC_PDB_2019 0x142258230
class Rectangle : public fl::Object {
public:
    double height;
    double width;
    double x;
    double y;
};

class Point : public fl::Object {
public:
    double x;
    double y;
};

} // namespace fl_geom

namespace fl_display {

// src: PC_PDB_2019 0x142258230
class BitmapData : public fl::Object {
public:
    void copyChannel(const Value& result, BitmapData* sourceBitmapData,
                     fl_geom::Rectangle* sourceRect, fl_geom::Point* destPoint,
                     unsigned long sourceChannel, unsigned long destChannel);
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
};

// src: PC_PDB_2019 0x142258230
void BitmapData::copyChannel(const Value&, BitmapData* sourceBitmapData,
                             fl_geom::Rectangle* sourceRect, fl_geom::Point* destPoint,
                             unsigned long sourceChannel, unsigned long destChannel)
{
    if (!sourceBitmapData) {
        VM& vm = GetVM();
        vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    if (!sourceRect) {
        VM& vm = GetVM();
        vm.ThrowArgumentError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    if (!destPoint) {
        return GetVM().ThrowError(VM::eNullArgumentError);
    }

    const fl_geom::Point& destination = *destPoint;
    Render::DrawableImage* dest = getDrawableImageFromBitmapData(this);
    Render::DrawableImage* source = getDrawableImageFromBitmapData(sourceBitmapData);
    if (dest && source) {
        const Render::Point<long> point(static_cast<long>(destination.x),
                                        static_cast<long>(destination.y));
        Render::Rect<long> rect = {
            static_cast<long>(sourceRect->x), static_cast<long>(sourceRect->y),
            static_cast<long>(sourceRect->x + sourceRect->width),
            static_cast<long>(sourceRect->y + sourceRect->height)
        };
        dest->CopyChannel(
            source, rect,
            point,
            static_cast<Render::DrawableImage::ChannelBits>(sourceChannel),
            static_cast<Render::DrawableImage::ChannelBits>(destChannel));
    } else {
        GetVM().ThrowError(VM::eInvalidBitmapData);
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_copyChannel

// @f4 0x14225dee0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:225
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_heightGet {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{
struct Object
{
    char pad00[64];
};
}
namespace fl_display
{
struct ImageRect
{
    int left;
    int top;
    int right;
    int bottom;
};

struct ImageBaseVTable
{
    char pad00[48];
    ImageRect* (*GetBounds)(void* image, ImageRect* bounds);
};

struct ImageBase
{
    ImageBaseVTable* vtable;
};

class BitmapData : public fl::Object
{
public:
    void* pImageResource;
    ImageBase* pImage;
    void* pDefImpl;
    unsigned int Width;
    unsigned int Height;
    bool Transparent;
    unsigned int ClearColor;
    void heightGet(long& result);
};
}
}
}
}
}


// src: PC_PDB_2019 0x14225dee0
void Scaleform::GFx::AS3::Instances::fl_display::BitmapData::heightGet(long& result)
{
    ImageBase* image = pImage;
    if (image != nullptr)
    {
        ImageRect bounds;
        ImageRect* boundsPtr = image->vtable->GetBounds(image, &bounds);
        result = boundsPtr->bottom - boundsPtr->top;
    }
    else
    {
        result = static_cast<long>(Height);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_heightGet

// @f4 0x14225dfe0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:331
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_heightGet {
extern const double real_3fa999999999999a;

namespace Scaleform
{
    namespace Render
    {
        struct Matrix2F
        {
            float M[2][4];
        };

        struct RectF
        {
            float Height() const { return y2 - y1; }

            float x1;   // 0x00
            float y1;   // 0x04
            float x2;   // 0x08
            float y2;   // 0x0C
        };
    }

    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            virtual ~DisplayObjectBase();
            virtual void Slot01();
            virtual const Render::Matrix2F& GetMatrix() const;
            virtual void Slot03();
            virtual void Slot04();
            virtual void Slot05();
            virtual void Slot06();
            virtual void Slot07();
            virtual void Slot08();
            virtual void Slot09();
            virtual void Slot10();
            virtual void Slot11();
            virtual void Slot12();
            virtual void Slot13();
            virtual void Slot14();
            virtual void Slot15();
            virtual void Slot16();
            virtual void Slot17();
            virtual void Slot18();
            virtual void Slot19();
            virtual void Slot20();
            virtual void Slot21();
            virtual void Slot22();
            virtual void Slot23();
            virtual void Slot24();
            virtual void Slot25();
            virtual void Slot26();
            virtual void Slot27();
            virtual void Slot28();
            virtual void Slot29();
            virtual void Slot30();
            virtual void Slot31();
            virtual void Slot32();
            virtual void Slot33();
            virtual void Slot34();
            virtual void Slot35();
            virtual void Slot36();
            virtual void Slot37();
            virtual void Slot38();
            virtual void Slot39();
            virtual void Slot40();
            virtual void Slot41();
            virtual void Slot42();
            virtual void Slot43();
            virtual void Slot44();
            virtual void Slot45();
            virtual void Slot46();
            virtual void Slot47();
            virtual void Slot48();
            virtual void Slot49();
            virtual void Slot50();
            virtual void Slot51();
            virtual void Slot52();
            virtual void Slot53();
            virtual void Slot54();
            virtual void Slot55();
            virtual void Slot56();
            virtual void Slot57();
            virtual void Slot58();
            virtual void Slot59();
            virtual void Slot60();
            virtual Render::RectF GetBounds(const Render::Matrix2F& t) const;
        };

        namespace AS3
        {
            inline double TwipsToPixels(double v) { return v * real_3fa999999999999a; }

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObjectContainer
                    {
                    public:
                        virtual ~DisplayObjectContainer();

                        void* unk08;    // 0x08
                        void* unk10;    // 0x10
                        void* unk18;    // 0x18
                        void* unk20;    // 0x20
                        void* unk28;    // 0x28
                        void* unk30;    // 0x30
                        void* unk38;    // 0x38
                        void* unk40;    // 0x40
                        void* unk48;    // 0x48
                        void* unk50;    // 0x50
                        void* unk58;    // 0x58
                        DisplayObjectBase* pDispObj;   // 0x60
                    };

                    class Stage : public DisplayObjectContainer
                    {
                    public:
                        void heightGet(double& result);
                    };

                    // Stage height in pixels: the display object's bounds in its own matrix.
                    // src: PC_PDB_2019 0x14225dfe0
                    void Stage::heightGet(double& result)
                    {
                        DisplayObjectBase* pobj = pDispObj;
                        Render::RectF rect = pobj->GetBounds(pobj->GetMatrix());
                        result = TwipsToPixels(rect.Height());
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_heightGet

// @f4 0x14225ea10  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:977
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_hitTestObject {
// src: PC_PDB_2019 0x14225ea10
// void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::hitTestObject(bool& result, DisplayObject* obj)
// (Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp): whether the world-space bounds of two display
// objects overlap.

// Matrix2x4<float> identity rows ({1,0,0,0} and {0,1,0,0}).
extern const __m128 xmm_0000000000000000000000003f800000;
extern const __m128 xmm_00000000000000003f80000000000000;

namespace Scaleform
{
// src: Scaleform SDK (Ptr<C>, only the pointer is needed)
template <class C>
class Ptr
{
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace Render
{
    // src: Scaleform SDK (Render::Rect<T>)
    template <typename T>
    class Rect
    {
    public:
        bool IsEmpty() const { return x2 == x1 && y2 == y1; }
        bool Intersects(const Rect<T>& r) const
        {
            if (y2 >= r.y1 && r.y2 >= y1 && r.x2 >= x1 && x2 >= r.x1)
                return true;
            return false;
        }

        T x1;   // 00
        T y1;   // 04
        T x2;   // 08
        T y2;   // 0c
    };
    typedef Rect<float> RectF;

    template <typename T>
    class Matrix2x4Data
    {
    public:
        __declspec(align(16)) T M[2][4];
    };

    // src: Scaleform SDK (Render::Matrix2x4<T>)
    template <typename T>
    class Matrix2x4 : public Matrix2x4Data<T>
    {
    public:
        Matrix2x4() { SetIdentity(); }

        void SetIdentity()
        {
            _mm_store_ps(this->M[0], xmm_0000000000000000000000003f800000);
            _mm_store_ps(this->M[1], xmm_00000000000000003f80000000000000);
        }

        void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    };
    typedef Matrix2x4<float> Matrix2F;
}

namespace GFx
{
    // src: Scaleform SDK (GFx::DisplayObjectBase, virtual slots up to GetBounds)
    class DisplayObjectBase
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual void VirtualSlot12();
        virtual void VirtualSlot13();
        virtual void VirtualSlot14();
        virtual void VirtualSlot15();
        virtual void VirtualSlot16();
        virtual void VirtualSlot17();
        virtual void VirtualSlot18();
        virtual void VirtualSlot19();
        virtual void VirtualSlot20();
        virtual void VirtualSlot21();
        virtual void VirtualSlot22();
        virtual void VirtualSlot23();
        virtual void VirtualSlot24();
        virtual void VirtualSlot25();
        virtual void VirtualSlot26();
        virtual void VirtualSlot27();
        virtual void VirtualSlot28();
        virtual void VirtualSlot29();
        virtual void VirtualSlot30();
        virtual void VirtualSlot31();
        virtual void VirtualSlot32();
        virtual void VirtualSlot33();
        virtual void VirtualSlot34();
        virtual void VirtualSlot35();
        virtual void VirtualSlot36();
        virtual void VirtualSlot37();
        virtual void VirtualSlot38();
        virtual void VirtualSlot39();
        virtual void VirtualSlot40();
        virtual void VirtualSlot41();
        virtual void VirtualSlot42();
        virtual void VirtualSlot43();
        virtual void VirtualSlot44();
        virtual void VirtualSlot45();
        virtual void VirtualSlot46();
        virtual void VirtualSlot47();
        virtual void VirtualSlot48();
        virtual void VirtualSlot49();
        virtual void VirtualSlot50();
        virtual void VirtualSlot51();
        virtual void VirtualSlot52();
        virtual void VirtualSlot53();
        virtual void VirtualSlot54();
        virtual void VirtualSlot55();
        virtual void VirtualSlot56();
        virtual void VirtualSlot57();
        virtual void VirtualSlot58();
        virtual void VirtualSlot59();
        virtual void VirtualSlot60();
        virtual Render::RectF GetBounds(const Render::Matrix2F& t) const;   // 1e8

        void GetWorldMatrix(Render::Matrix2F* pmat) const;
    };

    class DisplayObject : public DisplayObjectBase
    {
    };

namespace AS3
{
namespace Instances
{
namespace fl_display
{
    // src: PC_PDB_2019 (AS3::Instances::fl_display::DisplayObject, the members used here)
    class DisplayObject
    {
    public:
        void hitTestObject(bool& result, DisplayObject* obj);

        char unk00[0x60];                 // EventDispatcher base, LoaderInfo
        Ptr<GFx::DisplayObject> pDispObj;   // 60
    };

    void DisplayObject::hitTestObject(bool& result, DisplayObject* obj)
    {
        Render::Matrix2F m;
        result = false;
        Render::RectF spriteLocalBounds = pDispObj->GetBounds(m);
        if (spriteLocalBounds.IsEmpty())
            return;
        if (!obj)
            return;
        GFx::DisplayObject* pOtherDispObj = obj->pDispObj.GetPtr();
        m.SetIdentity();
        Render::RectF targetLocalRect = pOtherDispObj->GetBounds(m);
        if (targetLocalRect.IsEmpty())
            return;

        Render::RectF spriteWorldRect;
        m.SetIdentity();
        pDispObj->GetWorldMatrix(&m);
        m.EncloseTransform(&spriteWorldRect, spriteLocalBounds);
        Render::RectF targetWorldRect;
        m.SetIdentity();
        obj->pDispObj->GetWorldMatrix(&m);
        m.EncloseTransform(&targetWorldRect, targetLocalRect);
        result = spriteWorldRect.Intersects(targetWorldRect);
    }
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_hitTestObject

// @f4 0x14225eba0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1000
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_hitTestPoint {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14225eba0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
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
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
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
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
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
    inline bool IsNull() const     { return (x2 == x1) && (y2 == y1); }
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
    inline bool Contains(const Point<T> &pt) const    { return ((pt.x<=x2)&&(pt.x>=x1)&&(pt.y<=y2)&&(pt.y>=y1)); }
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4&      Invert();
     void		Transform(Point<T>* result, const Point<T>& p) const;
     void     TransformByInverse(Point<T>* result, const Point<T>& p) const;
    inline Point<T>    TransformByInverse(const Point<T>& p) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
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
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
}
template<typename T>
inline Point<T> Matrix2x4<T>::TransformByInverse(const Point<T>& p) const
{
    Point<T> pt;
    TransformByInverse(&pt, p);
    return pt;
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
template<typename T>
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
}
template<typename T>
void    Matrix2x4<T>::TransformByInverse(Point<T>* result, const Point<T>& p) const
{
    Matrix2x4<T>(*this).Invert().Transform(result, p);
}
template<typename T>
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        Matrix3x4()                              { SetIdentity(); }
         void SetIdentity();
        void Clear()                        {  memset(M, 0, sizeof(M)); }
    };
    template<typename T>
    inline void Matrix3x4<T>::SetIdentity()
    {
        Clear();
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    Matrix4x4()                              { SetIdentity(); }
    void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix4x4 &mat)      { Set(&mat.M[0][0], 16); }
     void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
    inline const Matrix4x4&            operator =  (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }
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
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class Value
{
public:
    typedef Double Number;
private:
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform {
class AmpStats;
}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
}}}}
namespace Scaleform {
template<class T> class AutoPtr
{
private:
    T*   pObject;
    bool Owner;
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace Render {
class FilterSet;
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
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class RTHandle
{
};
template<class C>
class DisplayHandle : public RTHandle
{
};
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class Viewport : public Render::Viewport
{
public:
    float Scale;
    float AspectRatio;
};
class Value
{
    friend class MovieImpl;
protected:
    class ObjectInterface : public NewOverrideBase<StatMV_Other_Mem>
    {
    };
};
typedef Render::DisplayHandle<Render::TreeRoot> MovieDisplayHandle;
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
    enum ScaleModeType
    {
        SM_NoScale,
        SM_ShowAll,
        SM_ExactFit,
        SM_NoBorder
    };
    enum AlignType
    {
        Align_Center,
        Align_TopCenter,
        Align_BottomCenter,
        Align_CenterLeft,
        Align_CenterRight,
        Align_TopLeft,
        Align_TopRight,
        Align_BottomLeft,
        Align_BottomRight
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadQueueEntry;
class MovieDefRootNode;
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
public:
    inline MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
};
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
    bool                    Is3D(bool bInherit) const;
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    bool                    DoesScale9GridExist() const         { return (Flags & Mask_Scale9GridExists) != 0; }
    virtual void            SetScale9Grid(const RectF& rect);
    virtual void            PropagateScale9GridExists() ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    void                    GetWorldMatrix3D(Matrix3F *pmat) const;
    void                    GetLevelMatrix(Matrix *pmat) const;
    Matrix3F                GetWorldMatrix3D() const            { Matrix3F m; GetWorldMatrix3D(&m); return m; }
    Matrix                  GetLevelMatrix() const              { Matrix m; GetLevelMatrix(&m); return m; }
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual RectF           GetRectBounds(const Matrix &t) const ;
    enum HitTestMask
    {
        HitTest_TestShape       = 1,
        HitTest_IgnoreInvisible = 2
    };
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
public:
    MovieImpl*        GetMovieImpl() const    { return pASRoot->GetMovieImpl(); }
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_events
{
    class EventDispatcher : public Instances::fl::Object
    {
    public:
        struct EventDispatcherImpl : public NewOverrideBase<StatMV_ActionScript_Mem>
        {
        };
    public:
        AS3::VM&                        VMRef;
        AutoPtr<EventDispatcherImpl>    pImpl;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances
{
    namespace fl_display
    {
        class LoaderInfo;
    }
}
namespace Instances { namespace fl_display
{
    class DisplayObject : public Instances::fl_events::EventDispatcher
    {
    public:
        void hitTestPoint(bool& result, Value::Number x, Value::Number y, bool shapeFlag = false);
    public:
        SPtr<LoaderInfo>        pLoaderInfo;
        Ptr<GFx::DisplayObject> pDispObj;
    };
}}
}}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace Render {
class ScreenToWorld
{
public:
    void SetNormalizedScreenCoords(float nsx, float nsy) { Sx=nsx; Sy=-nsy; }
    void SetView(const Matrix3F &mView)         { MatView = mView; }
    void SetProjection(const Matrix4F &mProj)   { MatProj = mProj; }
    void SetWorld(const Matrix3F &mWorld)       { MatWorld = mWorld; }
    void GetWorldPoint(PointF *ptOut);
private:
    float Sx, Sy;
    float LastX, LastY;
    Matrix4F MatProj;
    Matrix3F MatView;
    Matrix3F MatWorld;
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    typedef Matrix2F Matrix;
    struct LevelInfo
    {
    };
    LoadQueueEntry*     pLoadQueueHead;
    UInt32              LastLoadQueueEntryCnt;
    Ptr<AmpStats> AdvanceStats;
public:
    void                        SetNormalizedScreenCoords(const Render::PointF &pt);
public:
    Value::ObjectInterface*     pObjectInterface;
    MemoryHeap*                 pHeap;
    Ptr<MovieDefImpl>           pMainMovieDef;
    InteractiveObject*          pMainMovie;
    ArrayLH<LevelInfo, StatMV_Other_Mem>  MovieLevels;
    List<MovieDefRootNode>      RootMovieDefNodes;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<Render::TreeRoot>       pRenderRoot;
    MovieDisplayHandle          hDisplayRoot;
    Ptr<Render::TreeContainer>  pTopMostRoot;
    GFx::Viewport               mViewport;
    float                       PixelScale;
    float                       ViewScaleX, ViewScaleY;
    float                       ViewOffsetX, ViewOffsetY;
    ScaleModeType               ViewScaleMode;
    AlignType                   ViewAlignment;
    RectF                       VisibleFrameRect;
    RectF                       SafeRect;
    Matrix                      ViewportMatrix;
    Render::ScreenToWorld       ScreenToWorld;
};
inline     void MovieImpl::SetNormalizedScreenCoords(const Render::PointF &mousePos)
{
    float nsx = 2.f * ((mousePos.x - PixelsToTwips(ViewOffsetX)) / VisibleFrameRect.Width()) - 1.0f;
    float nsy = 2.f * ((mousePos.y - PixelsToTwips(ViewOffsetY)) / VisibleFrameRect.Height()) - 1.0f;
    ScreenToWorld.SetNormalizedScreenCoords(nsx, nsy);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_display
{
    void DisplayObject::hitTestPoint(bool& result, Value::Number x, Value::Number y, bool shapeFlag)
    {
        result = false;
        RectF spriteLocalBounds = pDispObj->GetBounds(Matrix2F());
        if (spriteLocalBounds.IsNull())
            return;
        UInt8 hitTestMask = 0;
        Render::PointF pt(
            (float)PixelsToTwips(float(x)),
            (float)PixelsToTwips(float(y)));
        if (shapeFlag)
            hitTestMask |= GFx::DisplayObject::HitTest_TestShape;
        MovieImpl * proot = pDispObj->GetMovieImpl();
        if ( proot && pDispObj->Is3D(true) )
        {
            proot->SetNormalizedScreenCoords(pt);
            Matrix3F view;
            Matrix4F proj;
            Render::ScreenToWorld & stw = proot->ScreenToWorld;
            if (pDispObj->GetProjectionMatrix3D(&proj))
                stw.SetProjection(proj);
            if (pDispObj->GetViewMatrix3D(&view))
                stw.SetView(view);
            stw.SetWorld(pDispObj->GetWorldMatrix3D());
            Render::PointF pp;
            stw.GetWorldPoint(&pp);
            result = pDispObj->PointTestLocal (pp, hitTestMask);
        }
        else
        {
            Render::PointF ptSpr = pDispObj->GetLevelMatrix().TransformByInverse(pt);
            if (pDispObj->DoesScale9GridExist())
            {
                result = pDispObj->PointTestLocal (ptSpr, hitTestMask);
            }
            else
            {
                if (spriteLocalBounds.Contains(ptSpr))
                {
                    if (!(hitTestMask & GFx::DisplayObject::HitTest_TestShape))
                        result = true;
                    else
                        result = pDispObj->PointTestLocal (ptSpr, hitTestMask);
                }
            }
        }
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_hitTestPoint

// @f4 0x142261010  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:811
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_paletteMap {
namespace Scaleform {
namespace Render {
template <class T> class Point {
public:
  T x, y;
  Point(T x, T y) : x(x), y(y) {}
};
template <class T> class Rect {
public:
  T x1, y1, x2, y2;
};
class DrawableImage {
public:
  void PaletteMap(DrawableImage *, const Rect<long> &, const Point<long> &,
                  unsigned long **);
};
} // namespace Render
namespace GFx {
class ASStringManager;
class ASStringNode {
public:
  const char *pData;
  ASStringManager *pManager;
  ASStringNode *pLower;
  unsigned long RefCount, HashFlags, Size;
  void ReleaseNode();
};
class ASConstString {
public:
  ASStringNode *pNode;
  ASConstString(ASStringNode *node) : pNode(node) {}
};
class ASString : public ASConstString {
public:
  ASString(ASStringNode *const &p) : ASConstString(p) { ++pNode->RefCount; }
  ASString(const ASString &rhs) : ASConstString(rhs.pNode) {
    ++pNode->RefCount;
  }
  ~ASString() {
    ASStringNode *p = pNode;
    if (!--p->RefCount)
      p->ReleaseNode();
  }
};
namespace AS3 {
class CheckResult {
public:
  bool Result;
  CheckResult(const CheckResult &r) : Result(r.Result) {}
  operator bool() const { return Result; }
};
class Value {
public:
  char state[16];
  void *object;
  void *closure;
  CheckResult Convert2UInt32(unsigned long &) const;
};

class VM {
public:
  enum ErrorID {
    NullArgument = 2007,
    InvalidBitmap = 2015,
    InvalidArgument = 1508
  };
  class Error {
    int id;
    ASString Message;

  public:
    Error(ErrorID, VM &);
  };
  void ThrowArgumentError(const Error &) throw();
};

struct Traits {
  char state[128];
  VM *pVM;
};
namespace Impl {
class SparseArray {
public:
  const Value &At(unsigned __int64) const;
};
} // namespace Impl
namespace Instances {
namespace fl {
class Object {
public:
  virtual ~Object();
  void *gcLinks[4];
  Traits *pTraits;
  void *DynAttrs;
  void *pUserDataHolder;
};
} // namespace fl
namespace fl {
class Array : public Object {
public:
  Impl::SparseArray data;
};
} // namespace fl
namespace fl_geom {
class Point : public fl::Object {
public:
  double x, y;
};
class Rectangle : public fl::Object {
public:
  double height, width, x, y;
};
} // namespace fl_geom
namespace fl_display {
class BitmapData : public fl::Object {

  VM &GetVM() const { return *pTraits->pVM; }

public:
  Render::DrawableImage *getDrawableImageFromBitmapData(BitmapData *);
  void paletteMap(Value &, unsigned, const Value *const);
};

// src: PC_PDB_2019 0x142261010
void BitmapData::paletteMap(Value &result, unsigned argc,
                            const Value *const argv) {
  if (argc < 3)
    return;
  BitmapData *bitmap = static_cast<BitmapData *>(argv[0].object);
  fl_geom::Rectangle *rect = static_cast<fl_geom::Rectangle *>(argv[1].object);
  fl_geom::Point *point = static_cast<fl_geom::Point *>(argv[2].object);
  if (!bitmap) {
    VM &vm = GetVM();
    vm.ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!rect) {
    VM &vm = GetVM();
    vm.ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  if (!point) {
    VM &vm = GetVM();
    vm.ThrowArgumentError(VM::Error(VM::NullArgument, vm));
    return;
  }
  unsigned long channelStorage[4][256];
  unsigned long *channels[4];
  fl::Array *colorArray[4];
  for (unsigned i = 0; i < 4; ++i) {
    if (i >= argc - 3) {
      channels[i] = 0;
      continue;
    }
    colorArray[i] = static_cast<fl::Array *>(argv[i + 3].object);
    fl::Array *array = colorArray[i];
    if (!array) {
      channels[i] = 0;
      continue;
    }
    channels[i] = channelStorage[i];
    for (unsigned j = 0; j < 256; ++j) {
      const Value &v = array->data.At(j);
      v.Convert2UInt32(channels[i][j]);
    }
  }
  Render::DrawableImage *dst = getDrawableImageFromBitmapData(this);
  Render::DrawableImage *src = getDrawableImageFromBitmapData(bitmap);
  if (dst && src) {
    Render::Point<long> dest(long(point->x), long(point->y));
    Render::Rect<long> bounds = {long(rect->x), long(rect->y),
                                 long(rect->x + rect->width),
                                 long(rect->y + rect->height)};
    dst->PaletteMap(src, bounds, dest, channels);
  } else {
    VM &vm = GetVM();
    vm.ThrowArgumentError(VM::Error(VM::InvalidBitmap, vm));
  }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_paletteMap

// @f4 0x1422626a0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:650
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scale9GridSet {
// src: PC_PDB_2019 0x1422626a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::scale9GridSet (the AS3 DisplayObject.scale9Grid
// setter): converts the rectangle from pixels to twips and hands it to the display object; null clears the grid.

namespace Scaleform
{
    // src: Scaleform SDK (Ptr<C>, reduced)
    template <class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }

        C* pObject;
    };

namespace Render
{
    // src: Scaleform SDK (RectData<T> / Rect<T>, reduced; 16-byte aligned so a cleared rect is one SSE store)
    template <class T>
    struct __declspec(align(16)) RectData
    {
        T x1, y1, x2, y2;
    };

    template <class T>
    class Rect : public RectData<T>
    {
    public:
        Rect() {}

        void Clear() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
        void SetWidth(T w) { this->x2 = this->x1 + w; }
        void SetHeight(T h) { this->y2 = this->y1 + h; }
    };

    typedef Rect<float> RectF;
}

namespace GFx
{
    // src: Scaleform SDK (PixelsToTwips)
    template <class T>
    inline T PixelsToTwips(T pixels) { return T(pixels * 20); }

    // src: shared symbol map + vtable order (GFx::DisplayObjectBase, virtuals up to SetScale9Grid)
    class DisplayObjectBase
    {
    public:
        virtual ~DisplayObjectBase();
        virtual void CreateRenderNode();
        virtual void GetMatrix();
        virtual void SetMatrix();
        virtual void GetMatrix3D();
        virtual void SetMatrix3D();
        virtual void GetProjectionMatrix3D();
        virtual void SetProjectionMatrix3D();
        virtual void ClearProjectionMatrix3D();
        virtual void GetViewMatrix3D();
        virtual void SetViewMatrix3D();
        virtual void ClearViewMatrix3D();
        virtual void UpdateViewAndPerspective();
        virtual void UpdateTransform3D();
        virtual void Has3D();
        virtual void GetBlendMode();
        virtual void SetBlendMode();
        virtual void GetRatio();
        virtual void SetRatio();
        virtual void SetScale9Grid(const Render::RectF& gr);
    };

    class DisplayObject : public DisplayObjectBase
    {
    };

namespace AS3
{
    class Value;

namespace Instances
{
namespace fl_geom
{
    // src: PC_PDB_2019 (Instances::fl_geom::Rectangle, fields only)
    class Rectangle
    {
    public:
        char unk00[0x40];
        double height;   // 40
        double width;    // 48
        double x;        // 50
        double y;        // 58
    };
}

namespace fl_display
{
    // src: PC_PDB_2019 (Instances::fl_display::DisplayObject, fields this function uses)
    class DisplayObject
    {
    public:
        void scale9GridSet(const Value& result, fl_geom::Rectangle* value);

        char unk00[0x60];
        Ptr<GFx::DisplayObject> pDispObj;   // 60
    };

    void DisplayObject::scale9GridSet(const Value& result, fl_geom::Rectangle* value)
    {
        Render::RectF sg;
        if (value)
        {
            sg.x1 = PixelsToTwips(float(value->x));
            sg.y1 = PixelsToTwips(float(value->y));
            sg.SetWidth(PixelsToTwips(float(value->width)));
            sg.SetHeight(PixelsToTwips(float(value->height)));
            pDispObj->SetScale9Grid(sg);
        }
        else
        {
            sg.Clear();
            pDispObj->SetScale9Grid(sg);
        }
    }
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scale9GridSet

// @f4 0x142262f20  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:740
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scrollRectSet {
namespace Scaleform {
template<class T> class Ptr {
    T* pObject;
public:
    T* operator->() const { return pObject; }
};
namespace Render {
template<class T> struct Size {
    T Width, Height;
    Size(T width, T height) : Width(width), Height(height) {}
};
template<class T> class RectData {
public:
    T x1, y1, x2, y2;
};
template<class T> class Rect : public RectData<T> {
public:
    Rect(T x, T y, const Size<T>& size) {
        this->x1 = x;
        this->y1 = y;
        this->x2 = x + size.Width;
        this->y2 = y + size.Height;
    }
};
}
namespace GFx {
class DisplayObject {
public:
    void SetScrollRect(const Render::Rect<double>* rect);
};
namespace AS3 {
class Value;
template<class T> class SPtr { T* pObject; };
template<int Stat> class PtrReleaseProxy;
namespace Instances {
namespace fl { class Object { char storage[64]; }; }
namespace fl_events { class EventDispatcher : public fl::Object { char dispatcherData[24]; }; }
namespace fl_geom {
class Rectangle : public fl::Object {
public:
    double height, width, x, y;
};
}
namespace fl_display {
class LoaderInfo;
class DisplayObject : public fl_events::EventDispatcher {
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;
public:
    void scrollRectSet(const Value& result, fl_geom::Rectangle* value);
};

// src: PC_PDB_2019 0x142262f20
void DisplayObject::scrollRectSet(const Value&, fl_geom::Rectangle* value) {
    if (value) {
        const double twipsPerPixel = 20.0;
        Render::Rect<double> r(value->x * twipsPerPixel, value->y * twipsPerPixel,
            Render::Size<double>(value->width * twipsPerPixel, value->height * twipsPerPixel));
        pDispObj->SetScrollRect(&r);
    } else {
        pDispObj->SetScrollRect(0);
    }
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scrollRectSet

// @f4 0x142263840  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:462
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageHeightGet {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t security_cookie;

void Scaleform_GFx_AS3_Instances_fl_display_Stage_stageHeightGet(int64_t self,int *result)
{
  int64_t *value1;
  int64_t value2;
  uint8_t buffer48 [32];
  uint8_t buffer28 [16];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer48;
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x28) + 0x80) + 0x2d0) + 0x10);
  value2 = ((Callback2R)(*(uint64_t *)(*value1 + 0x90)))((uint64_t)(value1), (uint64_t)(buffer28));
  *result = (int)(*(float *)(value2 + 0xc) - *(float *)(value2 + 4));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageHeightGet

// @f4 0x1422638d0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:476
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageWidthGet {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t security_cookie;

void Scaleform_GFx_AS3_Instances_fl_display_Stage_stageWidthGet(int64_t self,int *result)
{
  int64_t *value1;
  float *value2;
  uint8_t buffer48 [32];
  uint8_t buffer28 [16];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer48;
  value1 = *(int64_t **)
            (*(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x28) + 0x80) + 0x2d0) + 0x10);
  value2 = (float *)((Callback2R)(*(uint64_t *)(*value1 + 0x90)))((uint64_t)(value1), (uint64_t)(buffer28));
  *result = (int)(value2[2] - *value2);
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_stageWidthGet

// @f4 0x1422647a0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:785
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_transformSet {
namespace Scaleform {
namespace Render {
class Cxform;
template <class T> class Matrix2x4;
template <class T> class __declspec(align(16)) Matrix3x4 {
public:
    T M[3][4];
    Matrix3x4()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = T(1);
        M[1][1] = T(1);
        M[2][2] = T(1);
    }
};
template <class T> class __declspec(align(16)) Matrix4x4 {
public:
    T M[4][4];
    Matrix4x4()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = T(1);
        M[1][1] = T(1);
        M[2][2] = T(1);
        M[3][3] = T(1);
    }
};

struct TreeNodeData {
    unsigned char refAndState[10];
    unsigned short Flags;
    enum { Matrix3DBit = 9 };
    bool Is3D() const { return ((Flags >> Matrix3DBit) & 1) != 0; }
};
struct ContextEntry;
struct ContextEntryTable {
    unsigned char header[0x28];
    TreeNodeData* data[73];
};
struct ContextEntry {
    unsigned char storage[0x38];

    const TreeNodeData* GetNativeData() const;
};
struct ContextEntryPage {
    unsigned char header[0x20];
    ContextEntryTable* nativeTable;
    void* displayTable;
    void* context;
    ContextEntry entries[72];
};
inline const TreeNodeData* ContextEntry::GetNativeData() const
{
    const ContextEntryPage* page = reinterpret_cast<const ContextEntryPage*>(
        reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    unsigned index = static_cast<unsigned>(this - page->entries);
    return page->nativeTable->data[index];
}
}

namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual void Restart();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Render::Matrix3x4<float>&);
    virtual bool GetProjectionMatrix3D(Render::Matrix4x4<float>*, bool) const;
    virtual void SetProjectionMatrix3D(const Render::Matrix4x4<float>&);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Render::Matrix3x4<float>*, bool) const;
    virtual void SetViewMatrix3D(const Render::Matrix3x4<float>&);

    const Render::Cxform& GetCxform() const;
    void SetCxform(const Render::Cxform&);

    bool Is3D() const { return pRenNode && pRenNode->GetNativeData()->Is3D(); }

private:
    unsigned char displayState[0x40];
    Render::ContextEntry* pRenNode;
};

namespace AS3 {
class Value;
namespace Instances {
namespace fl_geom {
class Transform {
public:
    unsigned char objectBase[0x40];
    DisplayObjectBase* pDispObj;
};
}
namespace fl_display {
class DisplayObject {
public:
    void transformSet(const Value&, fl_geom::Transform* transform);
private:
    unsigned char objectBase[0x60];
    DisplayObjectBase* pDispObj;
};

// src: PC_PDB_2019 0x1422647a0
void DisplayObject::transformSet(const Value&, fl_geom::Transform* value)
{
    DisplayObjectBase* destination = pDispObj;
    destination->SetCxform(value->pDispObj->GetCxform());
    destination = pDispObj;
    if (destination->Is3D())
        destination->SetMatrix3D(value->pDispObj->GetMatrix3D());
    else
        destination->SetMatrix(value->pDispObj->GetMatrix());

    Render::Matrix3x4<float> view;
    if (value->pDispObj->GetViewMatrix3D(&view, false))
        pDispObj->SetViewMatrix3D(view);

    Render::Matrix4x4<float> proj;
    if (value->pDispObj->GetProjectionMatrix3D(&proj, false))
        pDispObj->SetProjectionMatrix3D(proj);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_transformSet

// @f4 0x142264d40  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:256
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_widthGet {
struct Scaleform_GFx_ImageSize
{
    uint32_t left;
    uint32_t top;
    uint32_t right;
    uint32_t bottom;
};

struct ImageBase
{
    virtual void vf00();
    virtual void AddRef();
    virtual void Release();
    virtual void GetImageType();
    virtual void GetFormat();
    virtual void GetSize();
    virtual Scaleform_GFx_ImageSize* GetImageSize(void* out);
};

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{

class BitmapData
{
public:
    uint8_t pad00[0x48];
    ImageBase* pImageResource;
    uint8_t pad50[8];
    uint32_t Width;
    uint32_t Height;
    bool Transparent;
    uint8_t pad61[3];
    uint32_t ClearColor;

    // src: PC_PDB_2019 0x142264d40
    void widthGet(long& result);
};

}
}
}
}
}

// src: PC_PDB_2019 0x142264d40
void Scaleform::GFx::AS3::Instances::fl_display::BitmapData::widthGet(long& result)
{
    uint8_t local[16];
    if (pImageResource != nullptr)
    {
        Scaleform_GFx_ImageSize* size = pImageResource->GetImageSize(local);
        result = static_cast<long>(size->right - size->left);
    }
    else
    {
        result = static_cast<long>(Width);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_widthGet

// @f4 0x142264e40  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:511
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_widthGet {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

struct RectF { float x1, y1, x2, y2; };

class DispObjStandIn
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void* GetParentLike();     // slot 2
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3a();
    virtual void Unk3b();
    virtual void Unk3c();
    virtual void GetBounds(RectF* out, void* relativeTo);   // slot 61
};

class DisplayObjectContainer
{
public:
    virtual void Unk00();
    char pad[0x58];
    DispObjStandIn* pDispObj;   // 0x60
};

class Stage : public DisplayObjectContainer
{
public:
    void widthGet(double& result);
};

// src: PC_PDB_2019 0x142264e40
void Stage::widthGet(double& result)
{
    RectF rect;
    DispObjStandIn* obj = pDispObj;
    obj->GetBounds(&rect, obj->GetParentLike());
    result = (double)(rect.x2 - rect.x1) * 0.05;
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_widthGet
