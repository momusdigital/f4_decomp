// Functions of shared/misc/RagDollData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/CFilter.h"
#include "shared/ManagedObject.h"
#include "NiMatrix3.h"
#include "NiPoint4.h"
#include "NiPointer.h"
#include "stddef.h"
#include "types/RagDollBone.h"
#include "types/BSFadeNode.h"
#include "types/NiCamera.h"
#include "types/NiCloningProcess.h"
#include "types/NiCollisionObject.h"
#include "types/NiCullingProcess.h"
#include "types/NiExtraDataContainer.h"
#include "NiTransform.h"
#include "enums/BSVisit.h"

// @f4 0x1401e3110  shared/misc/RagDollData.cpp:50
namespace ns_RagDollData_ctor {
struct RagDollData;

struct RagDollData
{
	unsigned char iBoneCount;
	char pad01[0x7];
	unsigned __int64 pBoneArray;
	float Bip01Rot_x;
	float Bip01Rot_y;
	float Bip01Rot_z;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

RagDollData* RagDollData_ctor(RagDollData* apThis)
{
	apThis->iBoneCount = 0;
	apThis->pBoneArray = 0;
	apThis->Bip01Rot_x = NiPoint3_ZERO;
	apThis->Bip01Rot_y = NiPoint3_ZERO_y;
	float v0 = NiPoint3_ZERO_z;
	apThis->Bip01Rot_z = v0;
	return apThis;
}
}   // namespace ns_RagDollData_ctor

// @f4 0x1401e3150  shared/misc/RagDollData.cpp:58
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeBuffer(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct ByteSizedBuffer
{
    uint8_t length;
    void* data;
};

void RagDollData_dtor(ByteSizedBuffer* buffer)
{
    FreeBuffer(buffer->data);
    buffer->length = 0;
    buffer->data = 0;
}

// @f4 0x1401e3420  shared/misc/RagDollData.cpp:190
namespace ns_RagDollData_UpdateDataFromReference {
class NiNode;
class NiAVObject {
public:
    struct Methods {
        void *inherited[4];
        NiNode *(*AsNode)(NiAVObject *);
    } *methods;
    char objectState[0x28];
    NiMatrix3 m_kLocalRotate;
};
class NiNode : public NiAVObject {
public:
    char nodeState[0x128 - sizeof(NiAVObject)];
    NiAVObject **children;
    unsigned short capacity, size;
    NiAVObject *GetAt(unsigned index) const {
        return size > index ? children[index] : 0;
    }
};
class Actor;
class TESObjectREFR {
public:
    struct Methods {
        void *inherited[140];
        NiAVObject *(*Get3D)(TESObjectREFR *);
    } *methods;
    char formState[0x12];
    unsigned char cFormType;
    NiAVObject *Get3D() { return methods->Get3D(this); }
    Actor *AsActor();
};
class Actor : public TESObjectREFR {};
inline Actor *TESObjectREFR::AsActor() {
    return cFormType == 0x41 ? static_cast<Actor *>(this) : 0;
}
class RagDollData {
    unsigned char iBoneCount;
    RagDollBone *pBoneArray;
    NiPoint3 Bip01Rot;
public:
    bool UpdateDataFromReference(TESObjectREFR *apRef);
};

extern bool NiMatrix3_ToEulerAnglesXYZ(const NiMatrix3 *self, float &rfXAngle, float &rfYAngle, float &rfZAngle);
extern void RagDollData_CreateRagDollBoneArray(RagDollData *self, TESObjectREFR *apRef);
extern bool RagDollData_UpdateRagDollDataFromNode(RagDollData *self, NiNode *apNode, unsigned &aiBoneIndex, bool abInit);

// src: PC_PDB_2019 0x1401e3420
bool RagDollData::UpdateDataFromReference(TESObjectREFR *apRef) {
    unsigned ibone = 0;
    bool success = true;
    if (apRef && apRef->Get3D()) {
        NiAVObject *object = apRef->Get3D();
        NiNode *node = object ? object->methods->AsNode(object) : 0;
        if (apRef->AsActor()) {
            NiAVObject *root = apRef->Get3D();
            NiNode *actorNode = root ? root->methods->AsNode(root) : 0;
            NiAVObject *bone = actorNode ? actorNode->GetAt(0) : 0;
            if (bone) {
                NiMatrix3_ToEulerAnglesXYZ(&bone->m_kLocalRotate, Bip01Rot.x, Bip01Rot.y, Bip01Rot.z);
            }
        }
        if (!iBoneCount)
            RagDollData_CreateRagDollBoneArray(this, apRef);
        if (iBoneCount)
            success = RagDollData_UpdateRagDollDataFromNode(this, node, ibone, false);
        if (!success)
            RagDollData_CreateRagDollBoneArray(this, apRef);
    }
    return ibone == iBoneCount && success;
}
}   // namespace ns_RagDollData_UpdateDataFromReference

// @f4 0x1401e3970  shared/misc/RagDollData.cpp:493
namespace ns_RagDollData_CountRagDollBones {
struct NiNode;

struct NiObject
{
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unk18() = 0;
    virtual NiNode* unk20() = 0;
};

struct ObjectBase
{
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void* IsFadeNode() = 0;
};

struct NiNode : ObjectBase
{
    uint8_t DeleteThis[0x100];
    int32_t flags;
    uint8_t unk10c[0x1c];
    NiObject** m_kChildren_m_pBase;
    uint8_t unk130[2];
    uint16_t m_kChildren_m_usSize;
};

void* bhkNPCollisionObject_GetbhkNPCollisionObject(NiNode* object);
uint8_t RagDollData_CountRagDollBones(NiNode* apNode)
{
    uint8_t result = 0;
    if (apNode == 0)
        goto done;

    if (bhkNPCollisionObject_GetbhkNPCollisionObject(apNode) != 0)
    {
        uint64_t flags = apNode->flags;
        if (((uint8_t)(flags >> 14) & 1) != 0)
        {
            if (apNode->IsFadeNode() != 0)
                goto done;
        }
        result = 1;
    }

    uint32_t count = apNode->m_kChildren_m_usSize;
    for (uint32_t i = 0; i < count; ++i)
    {
        NiObject* entry = apNode->m_kChildren_m_pBase[i];
        if (entry != 0)
        {
            NiNode* sub = entry->unk20();
            if (sub != 0)
                result += RagDollData_CountRagDollBones(sub);
        }
    }

done:
    return result;
}
}   // namespace ns_RagDollData_CountRagDollBones

// @f4 0x1401e3b10  shared/misc/RagDollData.cpp:320
namespace ns_RagDollData_UpdateRagDollDataFromNode {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};

class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual void *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  char pad8[0x28];
  NiTransform local;
  char pad70[0x108 - 0x70];
  unsigned long long flags;
  char pad110[0x10];
  bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
template <class T> class NiTObjectArray {
public:
  void *vtable;
  T *data;
  unsigned short capacity;
  unsigned short size;
  unsigned short esize;
  unsigned short growBy;
  unsigned short GetSize() const { return size; }
  T &GetAt(unsigned i) const { return data[i]; }
};
class NiNode : public NiAVObject {
public:
  NiTObjectArray<NiAVObject *> children;
};
static_assert(offsetof(NiAVObject, local) == 0x30, "local");
static_assert(offsetof(NiAVObject, flags) == 0x108, "flags");
static_assert(offsetof(NiNode, children) == 0x120, "children");

class CFilter {
  unsigned int iFilter;

public:
  unsigned int GetLayer() const { return (iFilter >> 8) & 0x1f; }
};
class bhkNPCollisionObject {
public:
  static bhkNPCollisionObject *GetbhkNPCollisionObject(NiAVObject *apObj);
  CFilter GetCollisionFilterInfo() const;
};

struct RagDollBone {
  unsigned char cLayer;
  NiPoint3 Position;
  NiPoint3 Rotation;
};

class RagDollData {
public:
  unsigned char iBoneCount;
  RagDollBone *pBoneArray;
  NiPoint3 Bip01Rot;

protected:
  bool UpdateRagDollDataFromNode(NiNode *apNode, unsigned int &aiBoneIndex,
                                 bool abInit);
};

// src: PC_PDB_2019 0x1401e3b10
bool RagDollData::UpdateRagDollDataFromNode(NiNode *apNode,
                                            unsigned int &aiBoneIndex,
                                            bool abInit) {
  bool bResult = true;
  if (apNode && aiBoneIndex < iBoneCount) {
    bhkNPCollisionObject *pCollision =
        bhkNPCollisionObject::GetbhkNPCollisionObject(apNode);
    if (!pCollision || !apNode->GetFlag(14) || !apNode->IsFadeNode()) {
      if (pCollision) {
        if (abInit)
          pBoneArray[aiBoneIndex].cLayer =
              pCollision->GetCollisionFilterInfo().GetLayer();
        else if (pBoneArray[aiBoneIndex].cLayer !=
                 pCollision->GetCollisionFilterInfo().GetLayer())
          return false;
        pBoneArray[aiBoneIndex].Position = apNode->local.translate;
        apNode->local.rotate.ToEulerAnglesXYZ(
            pBoneArray[aiBoneIndex].Rotation.x,
            pBoneArray[aiBoneIndex].Rotation.y,
            pBoneArray[aiBoneIndex].Rotation.z);
        ++aiBoneIndex;
      }
      unsigned int count = apNode->children.GetSize();
      for (unsigned int i = 0; i < count; ++i) {
        NiAVObject *pChild = apNode->children.GetAt(i);
        if (pChild) {
          NiNode *pNode = pChild->IsNode();
          if (pNode) {
            if (!UpdateRagDollDataFromNode(pNode, aiBoneIndex, abInit))
              bResult = false;
          }
        }
        if (aiBoneIndex >= iBoneCount)
          break;
      }
    }
  }
  return bResult;
}
}   // namespace ns_RagDollData_UpdateRagDollDataFromNode

// @f4 0x1401e3cd0  shared/misc/RagDollData.cpp:387
namespace ns_RagDollData_UpdateNodeFromRagDollData {
class NiNode;
class NiSwitchNode;

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;  // src: reasoned (NiPoint3's x, y, z plus w)
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);

    NiPoint4 m_pEntry[3];  // src: reasoned (Gamebryo NiMatrix3 rows)
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject : public NiRefObject
{
public:
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();   // src: reasoned (slot 0x30, overridden only by BSFadeNode)
};

class NiAVObject : public NiObject
{
public:
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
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
    virtual void UpdateWorldData(NiUpdateData* apData);   // src: PC_PDB_2019 0x141ba40f0

    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    unsigned long long uiUnknown20;   // meaning unknown
    NiNode* m_pkParent;               // 0x28
    NiMatrix3 m_kLocalRotate;         // 0x30  src: reasoned
    NiPoint3 m_kLocalTranslate;       // 0x60  src: reasoned
    unsigned char pad_006c[0x9c];
    unsigned long long m_uFlags;     // 0x108  src: reasoned
    unsigned char pad_0110[0x10];
};


template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

namespace hknpMotionPropertiesId {
    enum Preset {
        STATIC = 0,
        DYNAMIC = 1,   // src: reasoned
        KEYFRAMED = 2
    };
}

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    CFilter GetCollisionFilterInfo() const;
    void SetMotionType(hknpMotionPropertiesId::Preset aePreset) const;

    unsigned char pad_0000[0x18];
    unsigned short usFlags;   // 0x18  src: reasoned
};

struct RagDollBone
{
    unsigned char ucLayer;   // 0x0   src: reasoned
    NiPoint3 kPosition;      // 0x4   src: reasoned
    NiPoint3 kRotation;      // 0x10  src: reasoned
};

class RagDollData
{
public:
    unsigned char iBoneCount;
    RagDollBone* pBoneArray;
    NiPoint3 Bip01Rot;

protected:
    bool UpdateNodeFromRagDollData(NiNode* apNode, unsigned int& aiBoneIndex);
};

// src: PC_PDB_2019 0x1401e3cd0
bool RagDollData::UpdateNodeFromRagDollData(NiNode* apNode, unsigned int& aiBoneIndex)
{
    bool bResult = true;
    if (apNode && aiBoneIndex < iBoneCount)
    {
        bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apNode);
        bool bWasFlagged = pCollision ? (pCollision->usFlags & 0x80) != 0 : true;
        bool bSelectiveUpdate = (apNode->m_uFlags >> 14) & 1;
        if (!pCollision || !bSelectiveUpdate || !apNode->IsFadeNode())
        {
            if (pCollision)
            {
                if (pBoneArray[aiBoneIndex].ucLayer != ((pCollision->GetCollisionFilterInfo().uiFilter >> 8) & 0x1F))
                    return false;
                apNode->m_kLocalTranslate = pBoneArray[aiBoneIndex].kPosition;
                NiMatrix3 rot;
                rot.FromEulerAnglesXYZ(pBoneArray[aiBoneIndex].kRotation.x, pBoneArray[aiBoneIndex].kRotation.y, pBoneArray[aiBoneIndex].kRotation.z);
                apNode->m_kLocalRotate = rot;
                pCollision->usFlags |= 0x40;
                pCollision->SetMotionType(hknpMotionPropertiesId::DYNAMIC);
                pCollision->usFlags |= 0x80;
                ++aiBoneIndex;
            }
            {
                NiUpdateData UpdateData;
                apNode->UpdateWorldData(&UpdateData);
            }
            if (pCollision)
            {
                if (bWasFlagged)
                    pCollision->usFlags |= 0x80;
                else
                    pCollision->usFlags &= ~0x80;
            }
            unsigned int uiCount = apNode->m_kChildren.GetSize();
            for (unsigned int i = 0; i < uiCount; ++i)
            {
                NiAVObject* pChild = apNode->m_kChildren.GetAt(i);
                if (pChild)
                {
                    NiNode* pChildNode = pChild->IsNode();
                    if (pChildNode && !UpdateNodeFromRagDollData(pChildNode, aiBoneIndex))
                        bResult = false;
                }
                if (aiBoneIndex >= iBoneCount)
                    break;
            }
        }
    }
    return bResult;
}
}   // namespace ns_RagDollData_UpdateNodeFromRagDollData

// @f4 0x1401e3ff0  shared/misc/RagDollData.cpp:545
namespace ns_RagDollData_UpdateRagDollDataFromBip01Node {

extern "C" bool NiMatrix3_ToEulerAnglesXYZ(const NiMatrix3* matrix, float* outX, float* outY, float* outZ);

struct NiNode;

struct NiAVObject {
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void VFunc03();
    virtual NiNode* IsNode();

    uint8_t unk08[0x28];
    NiMatrix3 localRotate;
};

struct NiNode : NiAVObject {
    uint8_t unk60[0xC8];
    NiAVObject** childrenData;
    uint16_t childrenSize;
    uint16_t childrenFirstFree;
};

struct TESForm;

struct TESFormVTable {
    void* slots[0x460 / sizeof(void*)];
    NiAVObject* (*Get3D)(TESForm* self);
};

struct TESForm {
    const TESFormVTable* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
};

struct Actor : TESForm {};

struct ActorRootChildEulerAngles {
    uint64_t unk00;
    uint64_t unk08;
    float x;
    float y;
    float z;
};

// src: reasoned
void ReadActorRootChildEulerAngles(ActorRootChildEulerAngles* outAngles, TESForm* apRef) {
    if (!apRef) {
        return;
    }

    Actor* actor = (apRef->formType == 0x41) ? static_cast<Actor*>(apRef) : nullptr;
    if (!actor) {
        return;
    }

    NiAVObject* rootObj = apRef->vtable->Get3D(apRef);
    if (!rootObj) {
        return;
    }

    NiNode* rootNode = rootObj->IsNode();
    if (!rootNode) {
        return;
    }

    if (rootNode->childrenFirstFree > 0) {
        NiAVObject* firstChild = rootNode->childrenData[0];
        if (firstChild) {
            NiMatrix3_ToEulerAnglesXYZ(&firstChild->localRotate, &outAngles->x, &outAngles->y, &outAngles->z);
        }
    }
}
}   // namespace ns_RagDollData_UpdateRagDollDataFromBip01Node

// @f4 0x1401e4070  shared/misc/RagDollData.cpp:223
namespace ns_ApplyRotationToFirstChild {
class NiNode;
class NiRTTI;
class NiStream;
class NiTimeController;

// src: PC_PDB_2019 0x1401e4070 for the matrix layout.
class NiPoint4
{
public:
    float x, y, z, w;

    void Set(float xValue, float yValue, float zValue, float wValue)
    {
        x = xValue;
        y = yValue;
        z = zValue;
        w = wValue;
    }

    NiPoint4& operator=(const NiPoint4& point)
    {
        Set(point.x, point.y, point.z, point.w);
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];

    NiMatrix3& operator=(const NiMatrix3& matrix)
    {
        for (unsigned int row = 0; row < 3; ++row) {
            m_pEntry[row] = matrix.m_pEntry[row];
        }
        return *this;
    }
};

// src: modding community for the scene graph transform and bound layouts.
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


// src: reasoned names for the update time and optional update context.
struct NiUpdateData
{
    float fTime;
    NiCamera* controllerContext;
    void* sceneContext;
    uint32_t updateFlags;

    NiUpdateData() : fTime(0.0f), controllerContext(nullptr), sceneContext(nullptr), updateFlags(0)
    {}
};

// src: modding community and PC_PDB_2019 symbols for the scene graph hierarchy.
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual NiNode* IsNiNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsParticleSystem();
    virtual void* IsLines();
    virtual void* IsLight();
    virtual void* IsCamera();
    virtual void* IsCollisionObject();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void* GetGroup() const;
    virtual void SetGroup(void*);
    virtual void* IsObjectNET();
    virtual void* IsAVObject();
    virtual void* IsTexture();
    virtual void* IsProperty();
    virtual void* IsController();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

// src: PC_PDB_2019 0x1401e4070 for the member layout.
class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(void (*)(NiAVObject*, void*), void*);
    virtual void AttachProperty(void*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: modding community for the sparse child array layout.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    T GetAt(unsigned int index) const
    {
        return m_usSize > index ? m_pBase[index] : nullptr;
    }

    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

    NiTArray<NiAVObject*> m_kChildren;
};

namespace
{
// src: PC_PDB_2019 0x1401e4070
void ApplyRotationToFirstChild(NiAVObject& arObject, const NiMatrix3& arRot)
{
    NiNode* node = arObject.IsNiNode();
    if (node) {
        NiAVObject* child = node->GetAt(0);
        if (child) {
            child->m_kLocal.m_Rotate = arRot;
            NiUpdateData UpdateData;
            child->UpdateTransformAndBounds(UpdateData);
        }
    }
}
}
}   // namespace ns_ApplyRotationToFirstChild

// @f4 0x1401e4150  shared/misc/RagDollData.cpp:298
namespace ns_RagDollData_lambda_10e70517_operator_call {
void bhkNPCollisionObject_ForceNoSync(void*, void*);

int RagDollData_lambda_10e70517_operator_call(void* apArg1, void* apColObj)
{
    bhkNPCollisionObject_ForceNoSync(apColObj, apColObj);
    return BSVisit::Continue;
}
}   // namespace ns_RagDollData_lambda_10e70517_operator_call

// @f4 0x1401e4170  shared/misc/RagDollData.cpp:301
namespace ns_RagDollData_lambda_10e70517_helper_func_cdecl {
void bhkNPCollisionObject_ForceNoSync();

int RagDollData_lambda_10e70517_helper_func_cdecl()
{
    bhkNPCollisionObject_ForceNoSync();
    return BSVisit::Continue;
}
}   // namespace ns_RagDollData_lambda_10e70517_helper_func_cdecl

// @f4 0x1401e41b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RagDollData_lambda_b724e61f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool RagDollData_lambda_b724e61f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_RagDollData_lambda_b724e61f_operator_call

// @f4 0x1401e4230  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RagDollData_lambda_494d5d28_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool RagDollData_lambda_494d5d28_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_RagDollData_lambda_494d5d28_operator_call

// @f4 0x1401e4300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RagDollData_lambda_5ecd2605_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RagDollData_lambda_5ecd2605_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_RagDollData_lambda_5ecd2605_operator_call

// @f4 0x1401e4350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RagDollData_lambda_5ecd2605_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RagDollData_lambda_5ecd2605_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_RagDollData_lambda_5ecd2605_helper_func_cdecl

// @f4 0x1401e43d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RagDollData_lambda_f74a081b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool RagDollData_lambda_f74a081b_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_RagDollData_lambda_f74a081b_operator_call

// @f4 0x1401e43f0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool RagDollData_lambda_f74a081b_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1401e4500  shared/animation/IAnimationGraphManagerHolder.h:98
struct RefCountedObject {
    virtual void Destroy(uint32_t mode);
    int32_t refCount;
};

struct ObjectSource {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual bool TakeObject(RefCountedObject** object);
};

void BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(RefCountedObject* object, void* context);

// Takes a reference to an object from the source, passes it on with the context, and releases the reference.
void IAnimationGraphManagerHolder_ForEachAnimationGraph_HasRagdollFunctor(ObjectSource* source, void* context)
{
    RefCountedObject* object = nullptr;
    if (source->TakeObject(&object)) {
        BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(object, context);
    }
    if (object != nullptr) {
        RefCountedObject* held = object;
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->Destroy(1);
        }
    }
}

// @f4 0x1401e4630  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_InitRagdollFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_InitRagdollFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_InitRagdollFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_InitRagdollFunctor(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_InitRagdollFunctor(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_InitRagdollFunctor(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_InitRagdollFunctor(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_InitRagdollFunctor

// @f4 0x1401e4760  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_SyncFromTargetFunctor {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_SyncFromTargetFunctor: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_SyncFromTargetFunctor, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_SyncFromTargetFunctor(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_SyncFromTargetFunctor(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_SyncFromTargetFunctor(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_SyncFromTargetFunctor(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_SyncFromTargetFunctor

// @f4 0x1401e47b0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_10e70517 {
struct SceneRTTI;
struct NiNode;
struct SceneController;
struct SceneExtraData;
struct NiCollisionObject;
struct CollisionVisitContext;



struct NiAVObject
{
    virtual ~NiAVObject();
    virtual void DeleteThis() throw();
    virtual const SceneRTTI* GetRTTI() const;
    virtual const NiNode* AsNodeConst() const;
    virtual NiNode* AsNode();

    long m_uiRefCount;
    const char* m_kName;
    SceneController* m_spControllers;
    SceneExtraData* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
};

struct CollisionDispatch
{
    void (*objectCallbacks[25])();
    void* (*GetPhysicsObject)(NiCollisionObject* collision);
};

struct NiCollisionObject
{
    const CollisionDispatch* dispatch;
};

struct SceneChild
{
    NiAVObject* object;
    NiAVObject* Get() const { return object; }
};

struct SceneChildArray
{
    const void* vtable;
    SceneChild* entries;
    uint16_t capacity;
    uint16_t firstFreeEntry;
};

struct NiNode : NiAVObject
{
    void* uiUserData;
    uint32_t fFadeAmount;
    SceneChildArray m_kChildren;
};

enum VisitResult
{
    ContinueVisit,
    StopVisit
};

void bhkNPCollisionObject_ForceNoSync(NiCollisionObject* collision);

VisitResult BSVisit_TraverseScenegraphNPCollision_lambda_10e70517(NiAVObject* apAVObject, const CollisionVisitContext& visitor)
{
    uint32_t index = 0;
    VisitResult result = ContinueVisit;

    if (apAVObject)
    {
        NiCollisionObject* collision = apAVObject->m_spCollisionObject;
        if (collision && collision->dispatch->GetPhysicsObject(collision))
            bhkNPCollisionObject_ForceNoSync(collision);

        NiNode* node = apAVObject->AsNode();
        if (node)
        {
            const uint32_t count = node->m_kChildren.firstFreeEntry;
            for (; index < count && result != StopVisit; ++index)
                result = BSVisit_TraverseScenegraphNPCollision_lambda_10e70517(node->m_kChildren.entries[index].Get(), visitor);
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_10e70517

// @f4 0x1401e48b0  gamebryo/corelibs/nimain/NiMatrix3.inl:599
namespace ns_NiMatrix3_operator_eq {
// Summary of a four-lane comparison: bit 7 when every lane matched, bit 5 when none did.
struct LaneCompareResult
{
    uint32_t flags;

    bool AllLanes() const { return (flags >> 7) & 1; }
};

inline LaneCompareResult CompareLanesEqual(const float* a, const float* b)
{
    int mask = _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(a), _mm_load_ps(b)));
    LaneCompareResult result;
    if (mask == 15)
        result.flags = 0x80;
    else
        result.flags = mask == 0 ? 0x20 : 0;
    return result;
}

// Three 16-byte rows.
__declspec(align(16)) struct SimdMatrix3
{
    float entry[3][4];

    bool NiMatrix3_operator_eq(const SimdMatrix3& other) const;
};

// True when all three rows are exactly equal.
bool SimdMatrix3::NiMatrix3_operator_eq(const SimdMatrix3& mat) const
{
    return CompareLanesEqual(mat.entry[0], entry[0]).AllLanes() &&
           CompareLanesEqual(mat.entry[1], entry[1]).AllLanes() &&
           CompareLanesEqual(mat.entry[2], entry[2]).AllLanes();
}
}   // namespace ns_NiMatrix3_operator_eq

// @f4 0x1401e4940  gamebryo/corelibs/nimain/NiPoint4.inl:71
namespace ns_NiPoint4_operator_eq {
class NiPoint4
{
public:
    float m_pt[4];

    bool operator==(NiPoint4 const& pt) const;
};

// src: PC_PDB_2019 0x1401e4940
bool NiPoint4::operator==(NiPoint4 const& pt) const
{
    __m128 endValue = _mm_load_ps(pt.m_pt);
    __m128 startValue = _mm_load_ps(m_pt);
    __m128 equal = _mm_cmpeq_ps(endValue, startValue);
    unsigned int mask = (unsigned int)_mm_movemask_ps(equal);
    unsigned int result = 0;
    if (mask == 0xF)
        result = 0x80;
    else if (mask == 0)
        result = 0x20;
    return ((result >> 7) & 1) != 0;
}
}   // namespace ns_NiPoint4_operator_eq

// @f4 0x1401e4970  gamebryo/corelibs/nimain/NiMatrix3.h:99
namespace ns_NiMatrix3_operator_ne {
unsigned char NiMatrix3_operator_eq();

bool NiMatrix3_operator_ne()
{
    unsigned char result = NiMatrix3_operator_eq();
    return result == 0;
}
}   // namespace ns_NiMatrix3_operator_ne

// @f4 0x1429b37f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_RagDollData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_RagDollData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_RagDollData, 0);
}

// @f4 0x1429b3800  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_RagDollData {
extern float fHk2BSScaleSC_RagDollData;
extern float fBS2HkScaleSC_RagDollData;

float init_bhkConvert_fBS2HkScaleSC_RagDollData()
{
    fBS2HkScaleSC_RagDollData = 1.0f / fHk2BSScaleSC_RagDollData;
    return 1.0f / fHk2BSScaleSC_RagDollData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_RagDollData

// @f4 0x1429b3820  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_RagDollData {
extern "C" float fBS2HkScaleSC_RagDollData;
extern "C" float vBS2HkScaleSC_RagDollData;
extern "C" float vBS2HkScaleSC_m128_f32_1_RagDollData;
extern "C" float vBS2HkScaleSC_m128_f32_2_RagDollData;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_RagDollData()
{
    float v = fBS2HkScaleSC_RagDollData;
    vBS2HkScaleSC_RagDollData = v;
    vBS2HkScaleSC_m128_f32_1_RagDollData = v;
    vBS2HkScaleSC_m128_f32_2_RagDollData = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_RagDollData

// @f4 0x1429b3850  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_RagDollData {
extern "C" float fHk2BSScaleSC_RagDollData;
extern "C" float vHk2BSScaleSC_RagDollData;
extern "C" float vHk2BSScaleSC_m128_f32_1_RagDollData;
extern "C" float vHk2BSScaleSC_m128_f32_2_RagDollData;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_RagDollData()
{
    float v = fHk2BSScaleSC_RagDollData;
    vHk2BSScaleSC_RagDollData = v;
    vHk2BSScaleSC_m128_f32_1_RagDollData = v;
    vHk2BSScaleSC_m128_f32_2_RagDollData = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_RagDollData
