// Functions of game/magic/MagicLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x140c6a630  game/magic/MagicLight.cpp:66
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
class ShadowSceneNode;

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class NiMemObject {
public:
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 16, true);
  }
};

class NiRefObject : public NiMemObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *rhs) {
    if (ptr != rhs) {
      T *old = ptr;
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

struct NiColor {
  float r, g, b;
  NiColor operator*(float f) const { return NiColor(r * f, g * f, b * f); }
  NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
};
class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {
public:
  void AttachChild(NiAVObject *object, bool first) {
    struct Methods {
      void *previous[58];
      void (*attach)(NiNode *, NiAVObject *, bool);
    };
    (*reinterpret_cast<Methods **>(this))->attach(this, object, first);
  }
};
class NiLight : public NiAVObject {
public:
  char sceneData[0x120 - 0x10];
  NiColor m_kAmb, m_kDiff, m_kSpec;
  float m_fDimmer;
};
class NiPointLight : public NiLight {
public:
  NiPointLight();
  char pointData[0x190 - 0x148];
};
class BSLight : public NiRefObject {};
class TESForm {
public:
  virtual ~TESForm();
};
class TESObjectLIGH : public TESForm {
public:
  char formData[0x150 - 8];
  unsigned color;
  char lightData[0x180 - 0x154];
  float fFade;
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern BSLight *ShadowSceneNode_AddLight_NiLight(ShadowSceneNode *, NiLight *, bool);
extern ShadowSceneNode *BSShaderManager_St;
struct REFR_LIGHT {
  NiPointer<NiLight> spLight;
  NiPointer<BSLight> spBSLight;
  float fWantDimmer;
};
class MagicLight {
  NiPointer<NiNode> pParent;
  TESObjectLIGH *pLightObject;
  REFR_LIGHT LightData;
  void Init(unsigned aiLightID, NiAVObject *apObj);
};
// src: PC_PDB_2019 0x140c6a630
void MagicLight::Init(unsigned aiLightID, NiAVObject *apObj) {
  MemoryContext context(0x5c);
  pLightObject = dynamic_cast<TESObjectLIGH *>(TESForm_GetFormByNumericID(aiLightID));
  if (pLightObject) {
    LightData.spLight = new NiPointLight;
    LightData.fWantDimmer = 1.0f;
    unsigned color = pLightObject->color;
    NiColor diffuse((unsigned char)color,
                    (unsigned char)((unsigned short)color >> 8),
                    (unsigned char)(color >> 16));
    LightData.spLight->m_kDiff = diffuse * (1.0f / 255.0f);
    LightData.spLight->m_kSpec = NiColor(500, 0, 0);
    LightData.spLight->m_fDimmer = pLightObject->fFade;
    if (BSShaderManager_St)
      LightData.spBSLight =
          ShadowSceneNode_AddLight_NiLight(BSShaderManager_St, LightData.spLight.ptr, true);
    pParent = static_cast<NiNode *>(apObj);
    pParent->AttachChild(LightData.spLight.ptr, true);
  }
}
