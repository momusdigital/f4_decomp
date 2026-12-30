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
enum PrimitiveFillType {
  Prim_None = 1,
  Prim_Solid,
  Prim_Vertex,
  Prim_Vertex_EAlpha,
  Prim_Texture,
  Prim_Texture_EAlpha,
  Prim_Texture_VColor,
  Prim_Texture_VColor_EAlpha,
  Prim_2Texture,
  Prim_2Texture_EAlpha
};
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
};
class PrimitiveFillManager {
  Image *createGradientImage(GradientData *, float);

public:
  PrimitiveFill *CreateFill(const PrimitiveFillData &);
  PrimitiveFill *
  CreateMergedFill(unsigned mergeFlags, const VertexFormat *vformat,
                   const FillData *fd0, const FillData *fd1,
                   Ptr<Image> *gradientImg0, Ptr<Image> *gradientImg1,
                   TextureManager *textureManager, float morphRatio);
};
struct MergeRule {
  unsigned char first, second, flags, type;
};
extern const MergeRule FillTypeMergeTable[];

// src: PC_PDB_2019 0x14232c8f0
PrimitiveFill *PrimitiveFillManager::CreateMergedFill(
    unsigned mergeFlags, const VertexFormat *vformat, const FillData *fd0,
    const FillData *fd1, Ptr<Image> *gradientImg0, Ptr<Image> *gradientImg1,
    TextureManager *textureManager, float morphRatio) {
  FillType first = fd0->Type, second = fd1->Type;
  Image *image0 = fd0->pImage;
  Image *image1 = fd1->pImage;
  if (first == FillGradient) {
    gradientImg0->Pick(createGradientImage(fd0->pGradient, morphRatio));
    image0 = gradientImg0->pObject;
    first = FillImage;
  }
  if (second == FillGradient) {
    gradientImg1->Pick(createGradientImage(fd1->pGradient, morphRatio));
    image1 = gradientImg1->pObject;
    second = FillImage;
  }
  if (first == FillPrimitiveColor)
    first = FillPrimitive;
  if (second == FillPrimitiveColor)
    second = FillPrimitive;
  const MergeRule *rule = FillTypeMergeTable;
  do {
    if (rule->first == first && mergeFlags == rule->flags &&
        (rule->second == second || !(mergeFlags & 2)))
      break;
    ++rule;
  } while (rule->first);
  PrimitiveFillData data(static_cast<PrimitiveFillType>(rule->type), vformat);
  switch (data.Type) {
  case Prim_None:
    break;
  case Prim_Solid:
    data.SolidColor = fd0->Color;
    break;
  case Prim_Vertex:
  case Prim_Vertex_EAlpha:
    if (fd0->Type == FillPrimitiveColor)
      data.SolidColor = fd0->Color;
    break;
  case Prim_2Texture:
  case Prim_2Texture_EAlpha:
    data.Textures[1].set(image1->GetTexture(textureManager));
    data.FillModes[1] = fd1->FillMode;
  case Prim_Texture:
  case Prim_Texture_EAlpha:
  case Prim_Texture_VColor:
  case Prim_Texture_VColor_EAlpha:
    data.Textures[0].set(image0->GetTexture(textureManager));
    data.FillModes[0] = fd0->FillMode;
    break;
  default:
    return 0;
  }
  return CreateFill(data);
}
} // namespace Render
} // namespace Scaleform
