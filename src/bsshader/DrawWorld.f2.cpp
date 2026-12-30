// Functions of bsshader/DrawWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <math.h>

// @f4 0x1428518b0  bsshader/DrawWorld.cpp:2079
namespace ns_DrawWorld_GetWorldLightDirForDecal {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator-=(const NiPoint3 &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &other) const {
    NiPoint3 result = {x - other.x, y - other.y, z - other.z};
    return result;
  }
  float squaredLength() const { return x * x + y * y + z * z; }
  void normalize() {
    float length = sqrtf(squaredLength());
    if (length > 0.000001f) {
      float scale = 1.0f / length;
      x *= scale;
      y *= scale;
      z *= scale;
    } else {
      x = 0;
      y = 0;
      z = 0;
    }
  }
};
struct NiAVObject;
struct BSGeometry;
struct ObjectQueries {
  void (*queries[6])();
  NiAVObject *(*asNode)(NiAVObject *);
  void (*nextQuery)();
  BSGeometry *(*asGeometry)(NiAVObject *);
};
struct NiAVObject {
  const ObjectQueries *methods;
  char objectData[0x58];
  NiAVObject *parent;
  char transforms[0x38];
  NiPoint3 position;
  float scale;
};
struct LightList;
struct LightNode : NiAVObject {
  char nodeData[0x90];
  void *lights[1];
};
struct LightProperty {
  char propertyData[0x48];
  LightNode *node;
};
struct BSGeometry : NiAVObject {
  char geometryData[0x88];
  LightProperty *property;
};
struct NiLight : NiAVObject {
  char effects[0x58];
  unsigned char flags;
  char lightData[0x2f];
  float radius;
  char directionData[0x34];
  NiPoint3 direction;
};
struct BSLight;
struct LightQueries {
  void (*queries[3])();
  bool (*isPointLight)(BSLight *);
};
struct BSLight {
  const LightQueries *methods;
  char lightData[0xb0];
  NiLight *light;
};
struct LightManager {
  char listData[0x180];
  unsigned short count;
  char sceneData[0x86];
  BSLight *sun;
};
extern LightManager *DrawWorld_pShadowSceneNode;
extern const NiPoint3 NiPoint3_ZERO;
extern bool BSShaderManager_St_bInterior;
extern LightNode *BSFadeNode_spNullFadeNode;
extern BSLight *ShadowSceneNode_GetShadowLight(LightManager *, unsigned);
extern unsigned BSShaderPropertyLightData_CreateActiveLightList(void *, BSLight **, unsigned, LightManager *,
                              bool);

NiPoint3 DrawWorld_GetWorldLightDirForDecal(NiAVObject *apDecal) {
  NiPoint3 result;

  result = NiPoint3_ZERO;
  if (!BSShaderManager_St_bInterior) {
    result = DrawWorld_pShadowSceneNode->sun->light->direction;
  } else {
    BSLight *pplights[8];
    unsigned count = 0;
    NiPoint3 position = apDecal->position;
    if (apDecal->parent) {
      LightNode *node;
      BSGeometry *geometry =
          apDecal->parent->methods->asGeometry(apDecal->parent);
      if (geometry) {
        node = geometry->property->node;
        if (node == BSFadeNode_spNullFadeNode)
          node = 0;
      } else {
        node = static_cast<LightNode *>(
            apDecal->parent->methods->asNode(apDecal->parent));
      }
      if (node)
        count = BSShaderPropertyLightData_CreateActiveLightList(node->lights, pplights, 8, DrawWorld_pShadowSceneNode, false);
      position = apDecal->parent->position;
    } else {
      for (unsigned i = 0; i < DrawWorld_pShadowSceneNode->count && count < 8; ++i) {
        BSLight *light = ShadowSceneNode_GetShadowLight(DrawWorld_pShadowSceneNode, i);
        if (!(light->light->flags & 1))
          pplights[count++] = light;
      }
    }
    float closest = FLT_MAX;
    for (unsigned i = 0; i < count; ++i) {
      BSLight *light = pplights[i];
      if (light->methods->isPointLight(light)) {
        NiLight *source = light->light;
        NiPoint3 delta;
        delta = position;
        delta -= source->position;
        const float distance = delta.squaredLength();
        float radius = source->radius * source->scale;
        if (distance < closest && distance < radius * radius) {
          closest = distance;
          result = delta;
          result.normalize();
        }
      }
    }
  }
  return result;
}
}   // namespace ns_DrawWorld_GetWorldLightDirForDecal

// @f4 0x142858360  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_51361544 {
// src: PC_PDB_2019 0x142858360 (BSVisit::TraverseScenegraphGeometries<lambda>)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

class NiNode;
class BSGeometry;

// src: PC_PDB_2019 (NiAVObject), the virtual slots this traversal uses
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual NiNode* IsNode();          // 0x20
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();  // 0x40

    unsigned char pad08[0x118];
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject>>)
template <class T>
class NiTObjectArray
{
public:
    unsigned short GetSize() const { return m_usSize; }
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                    // 0x00
    unsigned short m_usMaxSize;    // 0x08
    unsigned short m_usSize;       // 0x0a
};

class NiNode : public NiAVObject
{
public:
    unsigned char pad120[0x8];
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x128
};

// The skinning data of a geometry: its bone count.
struct BSSkinInstanceData
{
    unsigned char pad00[0x60];
    unsigned int uiBoneCount;      // 0x60
};

class BSGeometry : public NiAVObject
{
public:
    unsigned char pad120[0x18];
    BSSkinInstanceData* pSkinInstance;   // 0x138
};

extern float BSShaderManager_St_fTimerValues_4;

namespace BSVisit
{
enum BSVisitControl
{
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};
}

// Finds a geometry skinned with the expected number of bones.
struct FindSkinnedGeometryVisitor
{
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry)
    {
        rbFound = apGeometry->pSkinInstance && BSShaderManager_St_fTimerValues_4 == (float)apGeometry->pSkinInstance->uiBoneCount;
        return rbFound ? BSVisit::BSVISIT_STOP : BSVisit::BSVISIT_CONTINUE;
    }

    bool& rbFound;
};

// BSVisit::TraverseScenegraphGeometries for the visitor above (its lambda's name cannot be spelled here):
// calls the visitor on every geometry below an object, depth first, until it says stop.
BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_51361544(NiAVObject* apAVObject, FindSkinnedGeometryVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::BSVISIT_CONTINUE;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    if (eResult == BSVisit::BSVISIT_STOP)
                        break;
                    eResult = BSVisit_TraverseScenegraphGeometries_lambda_51361544(pNode->m_kChildren.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_51361544
