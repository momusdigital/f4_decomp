namespace Scaleform {
class RefCountVImpl {
public:
  void AddRef();
  void Release();
};
template <class T> class Ptr {
public:
  T *pObject;
  Ptr() : pObject(0) {}
  ~Ptr() {
    if (pObject)
      pObject->Release();
  }
  __forceinline void set(T *p) {
    if (p)
      p->AddRef();
    if (pObject)
      pObject->Release();
    pObject = p;
  }
  __forceinline void Pick(T *p) {
    if (pObject)
      pObject->Release();
    pObject = p;
  }
};
namespace Render {
class Texture : public RefCountVImpl {};
class TextureManager;
class GradientData;
struct VertexFormat;
class PrimitiveFill;
class Image {
public:
  struct Methods {
    void *base[2];
    void (*Release)(Image *);
    void *imageMethods[18];
    Texture *(*GetTexture)(Image *, TextureManager *);
  } *methods;
  void Release() { methods->Release(this); }
  Texture *GetTexture(TextureManager *mng) {
    return methods->GetTexture(this, mng);
  }
};
enum FillType {
  FillNone = 1,
  FillSolid,
  FillPrimitive,
  FillImage,
  FillGradient,
  FillPrimitiveColor
};
enum PrimitiveFillType { Prim_None = 1, Prim_Solid };
struct ImageFillMode {
  unsigned char Fill;
  ImageFillMode(const ImageFillMode &m) : Fill(m.Fill) {}
  ImageFillMode(unsigned char mode = 0) : Fill(mode) {}
};
class FillData {
public:
  FillType Type;
  union {
    unsigned long Color;
    Image *pImage;
    GradientData *pGradient;
  };
  PrimitiveFillType PrimFill;
  ImageFillMode FillMode;
  const VertexFormat *pVFormat;
};
struct PrimitiveFillData {
  PrimitiveFillType Type;
  unsigned long SolidColor;
  ImageFillMode FillModes[2];
  Ptr<Texture> Textures[2];
  const VertexFormat *pFormat;
  __forceinline PrimitiveFillData(PrimitiveFillType type,
                                  const VertexFormat *fmt,
                                  unsigned long color = 0)
      : Type(type), SolidColor(color), pFormat(fmt) {}
  __forceinline PrimitiveFillData(PrimitiveFillType type,
                                  const VertexFormat *fmt, Texture *texture,
                                  ImageFillMode mode)
      : Type(type), SolidColor(0), pFormat(fmt) {
    FillModes[0] = mode;
    FillModes[1] = ImageFillMode();
    Textures[0].set(texture);
    Textures[1].set(0);
  }
};
class PrimitiveFillManager {
  Image *createGradientImage(GradientData *, float);

public:
  PrimitiveFill *CreateFill(const PrimitiveFillData &);
  PrimitiveFill *CreateFill(const FillData &, Ptr<Image> *, TextureManager *,
                            float);
};
// src: PC_PDB_2019 0x14232c560
PrimitiveFill *PrimitiveFillManager::CreateFill(const FillData &initdata,
                                                Ptr<Image> *gradientImg,
                                                TextureManager *mng,
                                                float morphRatio) {
  switch (initdata.Type) {
  case FillNone: {
    PrimitiveFillData data(Prim_None, initdata.pVFormat);
    return CreateFill(data);
  }
  case FillSolid: {
    PrimitiveFillData data(Prim_Solid, initdata.pVFormat, initdata.Color);
    return CreateFill(data);
  }
  case FillPrimitive:
  case FillPrimitiveColor: {
    PrimitiveFillData data(initdata.PrimFill, initdata.pVFormat);
    if (initdata.Type == FillPrimitiveColor)
      data.SolidColor = initdata.Color;
    return CreateFill(data);
  }
  case FillImage: {
    if (initdata.pImage) {
      Texture *texture = initdata.pImage->GetTexture(mng);
      if (texture) {
        PrimitiveFillData data(initdata.PrimFill, initdata.pVFormat, texture,
                               initdata.FillMode);
        return CreateFill(data);
      }
    }
    return CreateFill(
        PrimitiveFillData(Prim_Solid, initdata.pVFormat, 0xffff0000));
  }
  case FillGradient:
    gradientImg->Pick(createGradientImage(initdata.pGradient, morphRatio));
    if (gradientImg->pObject) {
      PrimitiveFillData data(initdata.PrimFill, initdata.pVFormat,
                             gradientImg->pObject->GetTexture(mng),
                             initdata.FillMode);
      return CreateFill(data);
    }
  }
  return 0;
}
} // namespace Render
} // namespace Scaleform
