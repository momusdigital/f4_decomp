// Functions of game/interface/hud/HUDCompassMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/BSGFxDisplayObject.h"

// @f4 0x140a21260  game/interface/hud/HUDCompassMarker.cpp:42
extern "C" float __cdecl fmodf(float, float);

namespace Scaleform {
namespace GFx {
class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
};
} // namespace GFx
} // namespace Scaleform

class BSGFxObject : public Scaleform::GFx::Value {
  char handler[24];
};
class BSGFxDisplayObjectScopedUpdate {
  __declspec(align(16)) char displayInfo[464];

public:
  BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject &) throw();
  ~BSGFxDisplayObjectScopedUpdate() throw();
  void SetVisible(bool) throw();
};
extern void BSGFxDisplayObjectScopedUpdate_SetX(BSGFxDisplayObjectScopedUpdate *self,
                          float y) throw();

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
  virtual void AppendShaderFXInfos() throw();
  char shaderState[96];
};

extern float DEG_180_HUDCompassMarker;
extern const float fCompassViewAngleMultiplier_uValue_str;

__forceinline float WrapValue(float afValue, float afMin, float afMax) throw() {
  if (afMin <= afMax) {
    if (afValue > afMax)
      afValue = fmodf(afValue - afMin, afMax - afMin) + afMin;
    else if (afValue < afMin)
      afValue = fmodf(afValue - afMin, afMax - afMin) + afMax;
  }
  return afValue;
}

__forceinline float Remap(float afValue, float afInMin, float afInMax, float afOutMin,
                   float afOutMax) throw() {
  return (afValue - afInMin) / (afInMax - afInMin) * (afOutMax - afOutMin) +
         afOutMin;
}

class HUDCompassMarkerBase : public BSGFxShaderFXTarget {
public:
  virtual bool ShouldShowMarker() const throw();
  virtual float GetMarkerHeading() const throw();
  virtual bool ClampToCompassEdge() const throw();
  virtual bool HideBeyondCompassEdge() const throw();
  bool bShowHUDWarningColor;

  void UpdateCompassMarkerDisplay(float afCompassRadius,
                                  float afCompassDirection,
                                  float afCompassViewAngle);
};

// src: PC_PDB_2019 0x140a21260
void HUDCompassMarkerBase::UpdateCompassMarkerDisplay(
    float afCompassRadius, float afCompassDirection,
    float afCompassViewAngle) {
  bool bVisible = false;
  float fY = 0.0f;
  if (ShouldShowMarker()) {
    float fAngle = afCompassDirection - GetMarkerHeading();
    fAngle = WrapValue(fAngle, -DEG_180_HUDCompassMarker, DEG_180_HUDCompassMarker);
    float fAbsAngle = fAngle < 0.0f ? -fAngle : fAngle;
    if (fAbsAngle < afCompassViewAngle) {
      fY = Remap(fAngle, -afCompassViewAngle, afCompassViewAngle,
                 afCompassRadius, -afCompassRadius);
      bVisible = true;
    } else if (ClampToCompassEdge()) {
      fY = fAngle > 0.0f ? -afCompassRadius : afCompassRadius;
      bVisible = true;
    } else if (!HideBeyondCompassEdge() &&
               fAbsAngle < afCompassViewAngle * fCompassViewAngleMultiplier_uValue_str) {
      fY = Remap(fAngle, -afCompassViewAngle, afCompassViewAngle,
                 afCompassRadius, -afCompassRadius);
      bVisible = true;
    }
  }
  BSGFxDisplayObjectScopedUpdate displayInfo(*this);
  displayInfo.SetVisible(bVisible);
  if (bVisible)
    BSGFxDisplayObjectScopedUpdate_SetX(&displayInfo, fY);
}
