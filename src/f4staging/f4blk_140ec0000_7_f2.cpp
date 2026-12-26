// src/f4staging/f4blk_140ec0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x140ec70e0
namespace f4m_140ec70e0 {
// src: PC_PDB_2019 0x140ec70e0 (`anonymous namespace'::HandleShowTutorialMenu, Game/AI/PlayerCharacter.cpp)

enum DEFAULT_OBJECT
{
};

class ActorValueInfo;

class ActorValue
{
public:
    char pad000[0xd8];
    ActorValueInfo* pTutorialValue;  // d8, the value whose tutorial waits for a positive percentage
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class UI
{
public:
    char pad000[0x1e0];
    unsigned int uiMenuMode;  // 1e0
};

class TaskQueueInterface
{
public:
    void QueueTutorialMenu(DEFAULT_OBJECT aeMessage);
};

class TutorialMenu
{
public:
    static void OpenTutorialMenu(DEFAULT_OBJECT aeMessage);
};

extern UI* DAT_1458d0898;                    // UI::pinstanceS
extern TaskQueueInterface* DAT_145ac64f0;    // TaskQueueInterface singleton

bool HandleShowTutorialMenu(const ActorValueInfo& arInfo, float afPercentage, float afThreshold, DEFAULT_OBJECT aeMessage)
{
    if ((&arInfo != BSTSingletonImplicit<ActorValue>::QInstance().pTutorialValue || afPercentage > 0.0f) && afPercentage < afThreshold) {
        if (DAT_1458d0898->uiMenuMode > 0) {
            TutorialMenu::OpenTutorialMenu(aeMessage);
            return true;
        }
        else {
            DAT_145ac64f0->QueueTutorialMenu(aeMessage);
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140ec70e0

// @f4 0x140ec71e0
namespace f4m_140ec71e0 {
struct NiColor {
    float r, g, b;
};

extern "C" void FUN_140ec71e0(NiColor* self, float sat) {
    float g = self->g;
    float r = self->r;
    float b = self->b;
    float lum = sqrtf(g * g * 0.89f + r * r * 0.75f + b * b * 0.8f);
    self->r = (r - lum) * sat + lum;
    self->g = (g - lum) * sat + lum;
    self->b = (b - lum) * sat + lum;
}
}   // namespace f4m_140ec71e0

// @f4 0x140ec72e0
namespace f4m_140ec72e0 {
extern SettingT<INISettingCollection> strPipboyScreenGlowEffect;
extern SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh;
extern SettingT<INISettingCollection> bPipboyEffectColorOnLight;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorR;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorG;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorB;

struct NiNode;
struct NiAVObject;
struct BSGeometry;
struct BSShaderMaterial;
extern const char *FUN_141b41fe0(const BSFixedString *);

struct NiObjectMethods {
  void *objectMethods[4];
  NiNode *(*IsNode)(NiAVObject *);
  void *sceneObjectMethods[3];
  BSGeometry *(*IsGeometry)(NiAVObject *);
  void *updateMethods[36];
  void (*SetAppCulled)(NiAVObject *, bool);
};
struct NiAVObject {
  NiObjectMethods *methods;
  unsigned __int64 referenceState;
  BSFixedString m_kName;
  char transformAndProperties[0x108 - 0x18];
  unsigned __int64 m_uFlags;
};
struct BSShaderMaterial {
  enum Type { Base, Effect, Lighting, Water };
  struct Methods {
    void *materialMethods[6];
    Type (*GetType)(BSShaderMaterial *);
  } *methods;
  char materialState[0x30];
};
struct NiColorA {
  float r, g, b, a;
};
struct BSEffectShaderMaterial : BSShaderMaterial {
  NiColorA kFalloffData;
  NiColorA kBaseColor;
};
struct BSShaderProperty {
  char propertyState[0x58];
  BSShaderMaterial *pMaterial;
};
struct BSGeometry {
  char geometryState[0x130];
  BSShaderProperty *spProperties[2];
};

struct lambda_815156861e4a7d0cbf51d9cce21b3f54 {
  const bool &recurse;
  const bool &show;
  int operator()(NiAVObject *apChild) const;
};
extern void FUN_140ecefb0(NiNode *,
                          const lambda_815156861e4a7d0cbf51d9cce21b3f54 &);

static inline float clampChannel(float channel) {
  if (channel > 1.0f)
    return 1.0f;
  if (channel < 0.0f)
    return 0.0f;
  return channel;
}

// src: PC_PDB_2019 0x140ec72e0
int lambda_815156861e4a7d0cbf51d9cce21b3f54::operator()(
    NiAVObject *apChild) const {
  if (apChild) {
    if (apChild->methods->IsNode(apChild)) {
      if (recurse) {
        bool nestedRecurse = recurse;
        bool nestedShow = show;
        NiNode *node = apChild->methods->IsNode(apChild);
        if (node) {
          lambda_815156861e4a7d0cbf51d9cce21b3f54 visit = {nestedRecurse,
                                                           nestedShow};
          FUN_140ecefb0(node, visit);
        }
      }
    } else {
      const char *prefix = strPipboyScreenGlowEffect.uValue.str;
      size_t length = strlen(prefix);
      if (_strnicmp(FUN_141b41fe0(&apChild->m_kName), prefix, length) == 0 &&
          ((static_cast<unsigned char>(apChild->m_uFlags) & 1) != 0) == show) {
        if (show && bPipboyEffectColorOnLight.uValue.b) {
          BSGeometry *shape = apChild->methods->IsGeometry(apChild);
          if (shape && shape->spProperties[1]) {
            BSShaderMaterial *material = shape->spProperties[1]->pMaterial;
            if (material && material->methods->GetType(material) ==
                                BSShaderMaterial::Effect) {
              float r = fPipboyEffectColorR.uValue.f;
              float g = fPipboyEffectColorG.uValue.f;
              float b = fPipboyEffectColorB.uValue.f;
              float brightness =
                  sqrtf(r * r * 0.75f + g * g * 0.89f + b * b * 0.8f);
              r = (r - brightness) * fPipboyEffectColorSaturationMesh.uValue.f +
                  brightness;
              g = (g - brightness) * fPipboyEffectColorSaturationMesh.uValue.f +
                  brightness;
              b = (b - brightness) * fPipboyEffectColorSaturationMesh.uValue.f +
                  brightness;
              r = clampChannel(r);
              g = clampChannel(g);
              b = clampChannel(b);
              BSEffectShaderMaterial *effect =
                  static_cast<BSEffectShaderMaterial *>(material);
              effect->kBaseColor.r = r;
              effect->kBaseColor.g = g;
              effect->kBaseColor.b = b;
            }
          }
        }
        apChild->methods->SetAppCulled(apChild, !show);
      }
    }
  }
  return 1;
}
}   // namespace f4m_140ec72e0

// @f4 0x140ec7590
namespace f4m_140ec7590 {
struct Object
{
    void** vtable;
};

extern float DAT_14372c678;
extern float DAT_14372c690;
extern unsigned char DAT_143796270[];
extern void* volatile DAT_145aa4388;

void* FUN_140411410(__int64, void*);
unsigned char FUN_140eed760(__int64, __int64);
float FUN_1410b6b10(__int64, __int64);
float FUN_1410b6e20(__int64, __int64);

bool FUN_140ec7590(Object* arRef, float afRadarDistance)
{
    uint64_t handle;
    bool result = false;
    __int64 ref = (__int64)arRef;
    __int64 vtable = (__int64)arRef->vtable;

    float threshold;
    float boundDistance;

    float radius = afRadarDistance;
    if (((__int64 (*)())*(__int64*)(vtable + 0x460))() != 0)
    {
        float base = DAT_14372c678;
        float dist2 = FUN_1410b6b10(ref, (__int64)DAT_145aa4388 + 0xd0);
        threshold = base + radius;
        threshold = threshold * threshold;
        if (dist2 < threshold)
        {
            void* handleOut = FUN_140411410(ref, &handle);
            if (FUN_140eed760((__int64)DAT_143796270, (__int64)handleOut) != 0)
            {
                threshold = DAT_14372c690;
                threshold = threshold + radius;
            }
            else
            {
                threshold = radius;
            }
            boundDistance = FUN_1410b6e20((__int64)DAT_145aa4388, ref);
            threshold = threshold * threshold;
            if (threshold > boundDistance)
                result = true;
        }
    }
    return result;
}
}   // namespace f4m_140ec7590
