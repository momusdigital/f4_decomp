// Functions of bsmenu/components/BSGFxShaderFXTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "shared/NiColor.h"
#include "shared/NiColorA.h"

// @f4 0x1420f2990  bsmenu/components/BSGFxShaderFXTarget.cpp:93
class BSGFxObject;
extern bool BSGFxObject_GetMember_Scaleform(BSGFxObject *self, char const *name, void *val);
extern unsigned int Scaleform_GFx_Value_ObjectInterface_GetArraySize(void *self, void *pdata);
extern void *BSGFxObject_GetParentMovie(BSGFxObject *self);
extern void Scaleform_GFx_Movie_CreateArray(void *self, void *pvalue);
extern bool BSGFxObject_SetMember_Scaleform(BSGFxObject *self, char const *name, void *val);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void *self, void *val, void *pobj);
extern bool Scaleform_GFx_Value_ObjectInterface_GetCxform(void *self, void *pdata, void *pcx);
extern bool Scaleform_Render_Cxform_operator_ne(void *self, void *x);
extern bool Scaleform_GFx_Value_ObjectInterface_SetCxform(void *self, void *pdata, void *cx);


namespace Scaleform {
namespace Render {
class __declspec(align(16)) Cxform {
public:
  Cxform();
  union {
    float M[2][4];
    __m128 rows[2];
  };
};
} // namespace Render
} // namespace Scaleform
typedef Scaleform::Render::Cxform Cxform;
struct GFxValue {
  void *pObjectInterface;
  unsigned Type;
  void *pData;
  void *auxiliary;
  GFxValue() : pObjectInterface(0), Type(0) {}
  bool managed() const { return (Type >> 6) & 1; }
  ~GFxValue() {
    if (managed())
      Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, pData);
  }
};
class BSGFxObject : public GFxValue {};
struct UIShaderColors {
  float BackgroundQuad[4];
  NiColorA BackgroundColor, ColorMultipliers;
  float ColorBrightness;
  unsigned EnabledStates;
  bool Enabled() const { return (EnabledStates >> 1) & 1; }
};
class BSGFxShaderFXTarget {
  void *displayVtable;
  BSGFxObject display;
  char displayState[48];
  UIShaderColors ShaderFX;
  void EnableColorMultipliers(NiColor const &, float);
};
// src: PC_PDB_2019 0x1420f2990
void BSGFxShaderFXTarget::EnableColorMultipliers(
    NiColor const &arColorMultipliers, float aBrightness) {
  NiColorA &multipliers = ShaderFX.ColorMultipliers;
  NiColorA incoming = {arColorMultipliers.r, arColorMultipliers.g,
                       arColorMultipliers.b, 1.0f};
  if (incoming.r == multipliers.r && incoming.g == multipliers.g &&
      incoming.b == multipliers.b && incoming.a == multipliers.a &&
      ShaderFX.Enabled() && aBrightness == ShaderFX.ColorBrightness)
    return;
  ShaderFX.EnabledStates |= 2;
  multipliers.r = arColorMultipliers.r;
  multipliers.g = arColorMultipliers.g;
  multipliers.b = arColorMultipliers.b;
  multipliers.a = 0;
  ShaderFX.ColorBrightness = aBrightness;
  GFxValue filters;
  if (BSGFxObject_GetMember_Scaleform(&display, "filters", &filters) &&
      (filters.Type & 0x8f) == 9 &&
      Scaleform_GFx_Value_ObjectInterface_GetArraySize(filters.pObjectInterface, filters.pData)) {
    GFxValue EmptyFilters;
    Scaleform_GFx_Movie_CreateArray(BSGFxObject_GetParentMovie(&display), &EmptyFilters);
    BSGFxObject_SetMember_Scaleform(&display, "filters", &EmptyFilters);
  }
  if (ShaderFX.Enabled()) {
    Cxform currentColorTransform;
    if (Scaleform_GFx_Value_ObjectInterface_GetCxform(display.pObjectInterface, display.pData,
                      &currentColorTransform)) {
      NiColorA colorMultiplier = multipliers;
      colorMultiplier.r *= ShaderFX.ColorBrightness;
      colorMultiplier.g *= ShaderFX.ColorBrightness;
      colorMultiplier.b *= ShaderFX.ColorBrightness;
      Cxform NewColorTransform;
      NewColorTransform.M[0][0] = colorMultiplier.r;
      NewColorTransform.M[0][1] = colorMultiplier.g;
      NewColorTransform.M[0][2] = colorMultiplier.b;
      NewColorTransform.M[0][3] = currentColorTransform.M[0][3];
      NewColorTransform.rows[1] = _mm_setzero_ps();
      if (Scaleform_Render_Cxform_operator_ne(&currentColorTransform, &NewColorTransform))
        Scaleform_GFx_Value_ObjectInterface_SetCxform(display.pObjectInterface, display.pData,
                      &NewColorTransform);
    }
  }
}
