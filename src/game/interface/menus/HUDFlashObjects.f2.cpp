// Functions of game/interface/menus/HUDFlashObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140b349b0  game/interface/menus/HUDFlashObjects.cpp:99
typedef uint64_t (*Callback0R)(void);
extern uint8_t str_empty_11[];
extern float appTimer_fRealTimeDelta;
extern void HUDComponentBase_UpdateDisplayObject(uint64_t);
extern void HUDComponentBase_DisableWidgetDisplay(uint64_t);
extern void BSGFxDisplayObject_SetText(uint64_t, uint64_t);

void FlashLocationText_UpdateDisplayObject(int64_t *self)
{
  char value1;
  float value2;

  value1 = (char)(((Callback0R)(*(uint64_t *)(*self + 0x38)))());
  if (((value1 != '\0') && ((char)self[0x20] != '\0')) && (0.0 < *(float *)(self + 0x1f))) {
    value2 = *(float *)(self + 0x1f) - appTimer_fRealTimeDelta;
    *(float *)(self + 0x1f) = value2;
    if (value2 < 0.0) {
      *(uint32_t *)(self + 0x1f) = 0;
    }
    if (((char)self[0x20] != '\0') && (*(float *)(self + 0x1f) == 0.0)) {
      *(uint8_t *)(self + 0x20) = 0;
      BSGFxDisplayObject_SetText((uint64_t)(self), (uint64_t)(str_empty_11));
      HUDComponentBase_DisableWidgetDisplay((uint64_t)(self));
    }
  }
  HUDComponentBase_UpdateDisplayObject((uint64_t)(self));
  return;
}
