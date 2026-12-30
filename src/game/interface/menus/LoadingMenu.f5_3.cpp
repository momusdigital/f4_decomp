// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint2.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <math.h>
#include "types/NiNode.h"

// @f4 0x141298ed0  game/interface/menus/LoadingMenu.cpp:1059
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#define NIPOINT2_SPECIAL_MEMBERS


struct LoadingModelEntry {
  char NameID[12];
  volatile unsigned Ctrl;
  char streamData[16];
  NiPointer<NiNode> model;

  bool ready() const {
    unsigned stage = Ctrl & 0x70000000;
    return stage == 0x30000000 || stage == 0x40000000;
  }
};

class LoadingMenu {
protected:
  void AdjustPan(const NiPoint2 &arDelta);

private:
  LoadingModelEntry *getEntry() const { return hForegroundModel; }

  char menuData[0x118];
  LoadingModelEntry *hForegroundModel;
  NiAVObject *pZoomTarget;
  char modelSettings[0xD8];
  NiPoint2 CalcedPanMaxima, CalcedPanMinima;
  unsigned __int64 LastAdvanceMovieTime, LastUserInteractTime, LastPanTime;
};

namespace Interface3D { class Renderer; }
class BackgroundScreenModel {
public:
  Interface3D::Renderer *GetRenderer();
};
extern BackgroundScreenModel *BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;

static inline NiPoint2 operator+(const NiPoint2 &left, const NiPoint2 &right) {
  return NiPoint2(left.x + right.x, left.y + right.y);
}
static inline NiPoint2 operator-(const NiPoint2 &left, const NiPoint2 &right) {
  return NiPoint2(left.x - right.x, left.y - right.y);
}
static inline NiPoint2 operator*(const NiPoint2 &point, float scale) {
  return NiPoint2(point.x * scale, point.y * scale);
}

// src: PC_PDB_2019 0x141298ed0
void LoadingMenu::AdjustPan(const NiPoint2 &arDelta) {
  Interface3D::Renderer *renderer = BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel->GetRenderer();
  NiPointer<NiNode> model = getEntry() && getEntry()->ready()
                                ? NiPointer<NiNode>(getEntry()->model)
                                : NiPointer<NiNode>();
  if (renderer && model) {
    const NiPoint3 &position = model->m_kLocal.m_Translate;
    NiPoint2 origin(position.x, position.z);
    NiPoint2 next =
        NiPoint2(position.x, position.z) + (arDelta * model->m_kWorldBound.m_fRadius);
    if (CalcedPanMinima.x > next.x)
      next.x = CalcedPanMinima.x;
    if (CalcedPanMaxima.x < next.x)
      next.x = CalcedPanMaxima.x;
    if (CalcedPanMinima.y > next.y)
      next.y = CalcedPanMinima.y;
    if (CalcedPanMaxima.y < next.y)
      next.y = CalcedPanMaxima.y;
    NiPoint2 move = next - origin;
    if (fabsf(move.x) > 0.0f || fabsf(move.y) > 0.0f) {
      NiPoint3 result = {position.x + move.x, position.y, position.z + move.y};
      model->m_kLocal.m_Translate = result;
      LastPanTime = LastAdvanceMovieTime;
    }
  }
}
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
