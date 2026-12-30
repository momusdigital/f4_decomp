// Functions of game/misc/TextureManager in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include "NiTransform.h"
#include "shared/NiTObjectArray.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/BSGeometry.h"
#include "types/BSFadeNode.h"
#include "types/NiParticles.h"
#include "types/NiRTTI.h"
#include "types/TextureUpdateStage.h"
#include "types/NiTimeController.h"
#include "types/NiSwitchNode.h"

// @f4 0x140d6a120  game/misc/TextureManager.cpp:98
namespace ns_ResetToggle {
class NiAVObject;
class NiNode;



// Slot names follow which classes override them in the vtables
// (NiNode: IsNode, NiSwitchNode: IsSwitchNode, BSFadeNode: IsFadeNode at 0x30).
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual NiNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
    bool Get(unsigned int bit) const { return static_cast<bool>((flags >> bit) & 1); }
    void Set(T mask) { flags |= mask; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};


namespace BSContainer { enum ForEachResult { Stop, Continue }; }

class NiNode : public NiAVObject
{
public:
    template<class F> BSContainer::ForEachResult ForEachChild(const F& visit) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (unsigned int i = 0; result == BSContainer::Continue && i < m_kChildren.m_usSize; ++i)
        {
            NiAVObject* child = m_kChildren.m_pBase[i].m_pObject;
            if (child)
                result = visit(child);
        }
        return result;
    }
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

extern const NiRTTI BSPortalSharedNode_ms_RTTI;
extern const NiRTTI BSMultiBoundRoom_ms_RTTI;

namespace {

BSContainer::ForEachResult ResetToggle(NiAVObject* apObject);

// src: PC_PDB_2019 0x140d6a120
BSContainer::ForEachResult ResetToggle(NiAVObject* apObject)
{
    if (apObject) {
        NiNode* node = apObject->IsNode();
        if (node && (node->m_kWorldBound.m_fRadius != 0.0f || node->GetRTTI() == &BSPortalSharedNode_ms_RTTI || node->GetRTTI() == &BSMultiBoundRoom_ms_RTTI)) {
            struct Visitor {
                BSContainer::ForEachResult operator()(NiAVObject* c) const { ResetToggle(c); return BSContainer::Continue; }
            };
            node->ForEachChild(Visitor());
        }
        apObject->m_uFlags.flags &= ~(1ULL << 43);
    }
    return BSContainer::Continue;
}

}
}   // namespace ns_ResetToggle

// @f4 0x140d6a5b0  game/misc/TextureManager.cpp:402
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_GetDesiredDegradeLevel {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct PlayerCharacter
{
    uint8_t pad00[0xe00];
    uint8_t flags; // 0xe00
};

struct PlayerSmartPtr
{
    PlayerCharacter* pPlayer;

    PlayerCharacter* operator->() const
    {
        return pPlayer;
    }

    operator bool() const
    {
        return pPlayer != 0;
    }
};

extern PlayerSmartPtr pPlayer_2;
extern NiPoint3 TextureUpdateStage_WorldCenter;
extern float fLevelDistancesDegrade[2]; // fLevelDistancesDegrade

// src: PC_PDB_2019 0x140d6a5b0
unsigned int GetDesiredDegradeLevel(const NiPoint3& arLocation, float afAdditionalRadius)
{
    unsigned int uiLevel = 0;
    if (pPlayer_2 && (pPlayer_2->flags & 0x10) != 0)
        return uiLevel + 2;

    float fDistance = (arLocation - TextureUpdateStage_WorldCenter).Length() - afAdditionalRadius;

    const float* pfThreshold = fLevelDistancesDegrade;
    do
    {
        if (!(fDistance > *pfThreshold))
            break;
        ++uiLevel;
        pfThreshold = pPlayer_2 ? pfThreshold + 1 : pfThreshold + 1; // Q14:
    } while (uiLevel < 2);
    return uiLevel;
}
}   // namespace ns_GetDesiredDegradeLevel
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140d6c5b0  game/misc/TextureManager.cpp:947
namespace ns_ProcessObjects4_Run {
namespace BSVisit {
enum BSVisitControl { Continue, Stop };
}
using BSVisit::BSVisitControl;
class NiAVObject;
class NiNode;
class BSGeometry;
class BSFadeNode;
struct NiBound {
  NiPoint3 center;
  float radius;
};
struct SceneMethods {
  void *referenceMethods[2];
  NiRTTI *(*GetRTTI)(NiAVObject *);
  void *asConstNode;
  NiNode *(*IsNode)(NiAVObject *);
  void *asSwitchNode;
  BSFadeNode *(*IsFadeNode)(NiAVObject *);
  void *asMultiBoundNode;
  BSGeometry *(*IsGeometry)(NiAVObject *);
  void *geometryMethods[8];
  NiParticles *(*IsParticlesGeom)(NiAVObject *);
};
class NiAVObject {
public:
  SceneMethods *methods;
  char transformState[0xb0 - 8];
  NiBound m_kWorldBound;
  char previousTransform[0x108 - 0xc0];
  unsigned __int64 m_uFlags;
  bool Test(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  void Set(unsigned bit, bool value) {
    if (value)
      m_uFlags |= 1ULL << bit;
    else
      m_uFlags &= ~(1ULL << bit);
  }
};
class BSShaderProperty {
public:
  class ForEachVisitor {
  public:
    virtual ~ForEachVisitor();
  };
  struct Methods {
    void *propertyMethods[53];
    int (*ForEachTexture)(BSShaderProperty *, ForEachVisitor &);
  } *methods;
};
class BSGeometry : public NiAVObject {
public:
  char geometryState[0x138 - 0x110];
  BSShaderProperty *shaderProperty;
};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
public:
  char fadeState[0x180 - 0x110];
  struct Bounds {
    NiBound *data;
    unsigned capacity;
    unsigned allocatorState;
    unsigned size;
  } MergedGeomBounds;
};
class BSPortalGraph {
public:
  unsigned GetAlwaysRenderArrayCount() const;
  NiAVObject *GetAlwaysRenderAt(unsigned) const;
};
class ShadowSceneNode {
public:
  char sceneState[0x238];
  BSPortalGraph *pBSPortalGraph;
};
class PlayerCharacter {
public:
  struct Methods {
    void *actorMethods[139];
    NiAVObject *(*Get3D)(PlayerCharacter *, bool);
  } *methods;
};
extern ShadowSceneNode *BSShaderManager_St;
extern PlayerCharacter *pPlayer_2;
extern NiRTTI BSPortalSharedNode_ms_RTTI, BSMultiBoundRoom_ms_RTTI;
extern bool TextureUpdateStage_bRoundToggleS, TextureUpdateStage_bNoUpgradeS, TextureUpdateStage_Timer_bStopped;
extern unsigned TextureUpdateStage_Timer_uiUpdateCount;
extern __int64 TextureUpdateStage_Timer, TextureUpdateStage_Timer_iTargetTime;
extern unsigned GetDesiredDegradeLevel(const NiPoint3 &, float);
class BSPrecisionTimer {
public:
  static __int64 GetTimer();
};
class TextureUpdateStage {
public:
  virtual ~TextureUpdateStage();
  virtual BSVisitControl Run() = 0;
};
class ProcessObjects : public TextureUpdateStage,
                       public BSShaderProperty::ForEachVisitor {
protected:
  NiAVObject *pPlayer3d, *pPlayer3d1stPerson;
  unsigned uiWantState;
  bool bDegradeAll, bForceUpgrade, bNoUpgrade, bCalculateWantState;
  unsigned AdditionalDegrade;
  BSVisitControl UpdateRec(NiAVObject *object);
};
struct ObjectVisitor {
  BSVisitControl &control;
  ProcessObjects *stage;
};
extern void NiNode_ForEachChild_lambda_5c1e66f3(BSFadeNode *, const ObjectVisitor &);
extern void NiNode_ForEachChild_lambda_2968b4ad(NiNode *, const ObjectVisitor &);
class ProcessObjects4 : public ProcessObjects {
  virtual BSVisitControl Run();
};
inline BSVisitControl ProcessObjects::UpdateRec(NiAVObject *object) {
  BSVisitControl control = BSVisit::Continue;
  if (object && object->Test(43) != TextureUpdateStage_bRoundToggleS) {
    if (object == pPlayer3d || object == pPlayer3d1stPerson)
      bForceUpgrade = true;
    bNoUpgrade = !bForceUpgrade && TextureUpdateStage_bNoUpgradeS;
    if (BSGeometry *geom = object->methods->IsGeometry(object)) {
      if (BSShaderProperty *prop = geom->shaderProperty) {
        unsigned saved = uiWantState;
        if (bForceUpgrade || geom->methods->IsParticlesGeom(geom))
          uiWantState = 0;
        else if (bDegradeAll)
          uiWantState = 2;
        if (bCalculateWantState) {
          const NiBound &b = geom->m_kWorldBound;
          uiWantState = GetDesiredDegradeLevel(b.center, b.radius);
        }
        prop->methods->ForEachTexture(prop, *this);
        uiWantState = saved;
      }
    } else {
      if (BSFadeNode *fade = object->methods->IsFadeNode(object)) {
        if (fade->m_kWorldBound.radius != 0) {
          bool calculate = bCalculateWantState;
          unsigned saved = uiWantState;
          if (calculate && fade->MergedGeomBounds.size > 0u) {
            bCalculateWantState = false;
            const NiBound &first = fade->MergedGeomBounds.data[0];
            unsigned lowest =
                GetDesiredDegradeLevel(first.center, first.radius);
            uiWantState = lowest;
            for (unsigned j = 1; j < fade->MergedGeomBounds.size; ++j) {
              const NiBound &bound = fade->MergedGeomBounds.data[j];
              unsigned want =
                  GetDesiredDegradeLevel(bound.center, bound.radius);
              if (want < lowest)
                uiWantState = lowest = want;
            }
          }
          if (fade == pPlayer_2->methods->Get3D(pPlayer_2, true))
            AdditionalDegrade = 100;
          else if (fade->Test(50))
            AdditionalDegrade = 1;
          ObjectVisitor visit = {control, this};
          NiNode_ForEachChild_lambda_5c1e66f3(fade, visit);
          bCalculateWantState = calculate;
          uiWantState = saved;
          AdditionalDegrade = 0;
        }
      } else if (NiNode *node = object->methods->IsNode(object)) {
        if (node->m_kWorldBound.radius != 0 ||
            node->methods->GetRTTI(node) == &BSPortalSharedNode_ms_RTTI ||
            node->methods->GetRTTI(node) == &BSMultiBoundRoom_ms_RTTI) {
          ObjectVisitor visit = {control, this};
          NiNode_ForEachChild_lambda_2968b4ad(node, visit);
        }
      }
      if (control == BSVisit::Stop)
        return BSVisit::Stop;
    }
    object->Set(43, TextureUpdateStage_bRoundToggleS);
    if (!TextureUpdateStage_Timer_bStopped && ++TextureUpdateStage_Timer_uiUpdateCount >= 25) {
      TextureUpdateStage_Timer_uiUpdateCount = 0;
      TextureUpdateStage_Timer_bStopped =
          BSPrecisionTimer::GetTimer() - TextureUpdateStage_Timer > TextureUpdateStage_Timer_iTargetTime;
    }
    if (TextureUpdateStage_Timer_bStopped)
      control = BSVisit::Stop;
    if (object == pPlayer3d || object == pPlayer3d1stPerson)
      bForceUpgrade = false;
  }
  return control;
}
// src: PC_PDB_2019 0x140d6c5b0
BSVisitControl ProcessObjects4::Run() {
  BSVisitControl result = BSVisit::Continue;
  BSPortalGraph *graph = BSShaderManager_St->pBSPortalGraph;
  if (graph) {
    for (unsigned i = 0;
         i < graph->GetAlwaysRenderArrayCount() && result != BSVisit::Stop;
         ++i) {
      NiAVObject *object = graph->GetAlwaysRenderAt(i);
      result = UpdateRec(object);
    }
  }
  return result;
}
}   // namespace ns_ProcessObjects4_Run

// @f4 0x140d6d450  game/misc/TextureManager.cpp:644
namespace ns_ProcessObjects_UpdateRec {
namespace BSVisit {
enum BSVisitControl { Continue, Stop };
}
using BSVisit::BSVisitControl;
class NiAVObject;
class NiNode;
class BSGeometry;
class BSFadeNode;
struct NiBound {
  NiPoint3 center;
  float radius;
};
struct SceneMethods {
  void *referenceMethods[2];
  NiRTTI *(*GetRTTI)(NiAVObject *);
  void *asConstNode;
  NiNode *(*IsNode)(NiAVObject *);
  void *asSwitchNode;
  BSFadeNode *(*IsFadeNode)(NiAVObject *);
  void *asMultiBoundNode;
  BSGeometry *(*IsGeometry)(NiAVObject *);
  void *geometryMethods[8];
  NiParticles *(*IsParticlesGeom)(NiAVObject *);
};
class NiAVObject {
public:
  SceneMethods *methods;
  char transformState[0xb0 - 8];
  NiBound m_kWorldBound;
  char previousTransform[0x108 - 0xc0];
  unsigned __int64 m_uFlags;
  bool Test(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  void Set(unsigned bit, bool value) {
    if (value)
      m_uFlags |= 1ULL << bit;
    else
      m_uFlags &= ~(1ULL << bit);
  }
};
class BSShaderProperty {
public:
  class ForEachVisitor {
  public:
    virtual ~ForEachVisitor();
  };
  struct Methods {
    void *propertyMethods[53];
    int (*ForEachTexture)(BSShaderProperty *, ForEachVisitor &);
  } *methods;
};
class BSGeometry : public NiAVObject {
public:
  char geometryState[0x138 - 0x110];
  BSShaderProperty *shaderProperty;
};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
public:
  char fadeState[0x180 - 0x110];
  struct Bounds {
    NiBound *data;
    unsigned capacity;
    unsigned allocatorState;
    unsigned size;
  } MergedGeomBounds;
};
class BSPortalGraph {
public:
  unsigned GetAlwaysRenderArrayCount() const;
  NiAVObject *GetAlwaysRenderAt(unsigned) const;
};
class ShadowSceneNode {
public:
  char sceneState[0x238];
  BSPortalGraph *pBSPortalGraph;
};
class PlayerCharacter {
public:
  struct Methods {
    void *actorMethods[139];
    NiAVObject *(*Get3D)(PlayerCharacter *, bool);
  } *methods;
};
extern PlayerCharacter *pPlayer_2;
extern NiRTTI BSPortalSharedNode_ms_RTTI, BSMultiBoundRoom_ms_RTTI;
extern bool TextureUpdateStage_bRoundToggleS, TextureUpdateStage_bNoUpgradeS;
extern unsigned GetDesiredDegradeLevel(const NiPoint3 &, float);
class ProcessObjects : public TextureUpdateStage,
                       public BSShaderProperty::ForEachVisitor {
protected:
  NiAVObject *pPlayer3d, *pPlayer3d1stPerson;
  unsigned uiWantState;
  bool bDegradeAll, bForceUpgrade, bNoUpgrade, bCalculateWantState;
  unsigned AdditionalDegrade;
public:
  BSVisitControl UpdateRec(NiAVObject *object);
};
struct ObjectVisitor {
  BSVisitControl &control;
  ProcessObjects *stage;
};
extern void NiNode_ForEachChild_lambda_5c1e66f3(BSFadeNode *, const ObjectVisitor &);
extern void NiNode_ForEachChild_lambda_2968b4ad(NiNode *, const ObjectVisitor &);
// src: PC_PDB_2019 0x140d6d450
BSVisitControl ProcessObjects::UpdateRec(NiAVObject *object) {
  BSVisitControl control = BSVisit::Continue;
  if (object && object->Test(43) != TextureUpdateStage_bRoundToggleS) {
    if (object == pPlayer3d || object == pPlayer3d1stPerson)
      bForceUpgrade = true;
    bNoUpgrade = !bForceUpgrade && TextureUpdateStage_bNoUpgradeS;
    if (BSGeometry *geom = object->methods->IsGeometry(object)) {
      if (BSShaderProperty *prop = geom->shaderProperty) {
        unsigned saved = uiWantState;
        if (bForceUpgrade || geom->methods->IsParticlesGeom(geom))
          uiWantState = 0;
        else if (bDegradeAll)
          uiWantState = 2;
        if (bCalculateWantState) {
          const NiBound &b = geom->m_kWorldBound;
          uiWantState = GetDesiredDegradeLevel(b.center, b.radius);
        }
        prop->methods->ForEachTexture(prop, *this);
        uiWantState = saved;
      }
    } else {
      if (BSFadeNode *fade = object->methods->IsFadeNode(object)) {
        if (fade->m_kWorldBound.radius != 0) {
          bool calculate = bCalculateWantState;
          unsigned saved = uiWantState;
          if (calculate && fade->MergedGeomBounds.size > 0u) {
            bCalculateWantState = false;
            const NiBound &first = fade->MergedGeomBounds.data[0];
            unsigned lowest =
                GetDesiredDegradeLevel(first.center, first.radius);
            uiWantState = lowest;
            for (unsigned j = 1; j < fade->MergedGeomBounds.size; ++j) {
              const NiBound &bound = fade->MergedGeomBounds.data[j];
              unsigned want =
                  GetDesiredDegradeLevel(bound.center, bound.radius);
              if (want < lowest)
                uiWantState = lowest = want;
            }
          }
          if (fade == pPlayer_2->methods->Get3D(pPlayer_2, true))
            AdditionalDegrade = 100;
          else if (fade->Test(50))
            AdditionalDegrade = 1;
          ObjectVisitor visit = {control, this};
          NiNode_ForEachChild_lambda_5c1e66f3(fade, visit);
          bCalculateWantState = calculate;
          uiWantState = saved;
          AdditionalDegrade = 0;
        }
      } else if (NiNode *node = object->methods->IsNode(object)) {
        if (node->m_kWorldBound.radius != 0 ||
            node->methods->GetRTTI(node) == &BSPortalSharedNode_ms_RTTI ||
            node->methods->GetRTTI(node) == &BSMultiBoundRoom_ms_RTTI) {
          ObjectVisitor visit = {control, this};
          NiNode_ForEachChild_lambda_2968b4ad(node, visit);
        }
      }
      if (control == BSVisit::Stop)
        return BSVisit::Stop;
    }
    object->Set(43, TextureUpdateStage_bRoundToggleS);
    if (CheckStop(25))
      control = BSVisit::Stop;
    if (object == pPlayer3d || object == pPlayer3d1stPerson)
      bForceUpgrade = false;
  }
  return control;
}
}   // namespace ns_ProcessObjects_UpdateRec

// @f4 0x140d6d730  game/misc/TextureManager.cpp:1496
namespace ns_ProcessObjectsLocal_UpdateRec {
class NiAVObject;
class NiNode;
class NiTimeController;

struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

class NiRTTI;
class BSGeometry;
class NiSwitchNode;

// Slot names follow which classes override them in the vtables
// (NiNode: IsNode, NiSwitchNode: IsSwitchNode, BSFadeNode: IsFadeNode at 0x30).
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual NiNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
    bool Get(unsigned int bit) const { return static_cast<bool>((flags >> bit) & 1); }
    void Set(T mask) { flags |= mask; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

template <class T>
struct NiTObjectArray
{
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

class NiNode : public NiAVObject
{
public:
    template<class F> BSContainer::ForEachResult ForEachChild(const F& visit) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (unsigned int i = 0; result == BSContainer::Continue && i < m_kChildren.m_usSize; ++i)
        {
            NiAVObject* child = m_kChildren.m_pBase[i].m_pObject;
            if (child)
                result = visit(child);
        }
        return result;
    }
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

class NiTexture;

class NiProperty : public NiObjectNET
{
};

class BSShaderProperty : public NiProperty
{
public:
    class ForEachVisitor
    {
    public:
        virtual ~ForEachVisitor();
        virtual int operator()(NiTexture* apTexture) = 0;
    };

    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual int ForEachTexture(ForEachVisitor* apVisitor); // name is a guess: calls the visitor on each texture
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<NiProperty> properties[2]; // second entry is the shader property
};

namespace BSVisit
{
    enum BSVisitControl { Continue, Stop };
}

extern const NiRTTI BSPortalSharedNode_ms_RTTI;

class TextureUpdateStage
{
public:
    virtual ~TextureUpdateStage();
};

class ProcessObjects : public TextureUpdateStage, public BSShaderProperty::ForEachVisitor
{
public:
    virtual ~ProcessObjects();
};

class ProcessObjectsLocal : public ProcessObjects
{
public:
    BSVisit::BSVisitControl UpdateRec(NiAVObject* apObject);
    virtual int operator()(NiTexture* apTexture);
};

// src: PC_PDB_2019 0x140d6d730
BSVisit::BSVisitControl ProcessObjectsLocal::UpdateRec(NiAVObject* apObject)
{
    if (apObject) {
        BSGeometry* geom = apObject->IsGeometry();
        if (geom) {
            BSShaderProperty* shader = static_cast<BSShaderProperty*>(geom->properties[1].m_pObject);
            if (shader)
                shader->ForEachTexture(this);
        } else {
            NiNode* node = apObject->IsNode();
            if (node && (node->m_kWorldBound.m_fRadius != 0.0f || node->GetRTTI() == &BSPortalSharedNode_ms_RTTI)) {
                struct Visitor {
                    ProcessObjectsLocal* self;
                    BSContainer::ForEachResult operator()(NiAVObject* c) const { self->UpdateRec(c); return BSContainer::Continue; }
                };
                Visitor v = { this };
                node->ForEachChild(v);
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_ProcessObjectsLocal_UpdateRec
