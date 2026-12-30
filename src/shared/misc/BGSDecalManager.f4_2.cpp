// Functions of shared/misc/BGSDecalManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/NiRTTI.h"
#include "NiAVObject.h"
#include "shared/NiTObjectArray.h"
#include "types/NiNode.h"

// @f4 0x140182000  shared/misc/BGSDecalManager.cpp:1725
namespace ns_BGSDecalManager_SaveAllDecals {
class BGSSaveGameBuffer;
extern unsigned int BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer *self);
extern void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer *self, unsigned int aiVariableValue, unsigned int aiPosition);
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BSSaveGameAVObject(BGSSaveGameBuffer *apSaveGameBuffer, class NiAVObject const *apObject, bool aIgnoreDecal, bool aIgnoreSkinnedDecal, unsigned int aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize, unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
  unsigned int StartVariableSizedValue() { return BGSSaveGameBuffer_StartVariableSizedValue(this); }
  void SaveVariableSizedValue(unsigned int aiVariableValue, unsigned int aiPosition) { BGSSaveGameBuffer_SaveVariableSizedValue_2(this, aiVariableValue, aiPosition); }
};

template <class T>
class NiPointer {
public:
  T *object;
  NiPointer(const NiPointer &other) : object(other.object) {
    if (object)
      object->IncRefCount();
  }
  ~NiPointer() {
    if (object)
      object->DecRefCount();
  }
};


template <class T>
class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(!size ? 0 : static_cast<T *>(data)); }
  BSTArrayIterator<T> end() { return BSTArrayIterator<T>(!size ? 0 : static_cast<T *>(data) + size); }
};

extern const NiRTTI NiNode_ms_RTTI;

class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
};




class BGSDecalNode : public NiNode {
public:
  char pad140[0x170 - 0x140];
  bool bSkinned;
};

struct DecalInfo;

class BSTempEffect : public NiObject {
public:
  virtual void Slot3();
  virtual void Slot4();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual void IsTriShape();
  virtual void IsDynamicTriShape();
  virtual void IsSegmentedTriShape();
  virtual void IsSubIndexTriShape();
  virtual void IsNiGeometry();
  virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape();
  virtual void IsParticlesGeom();
  virtual void IsParticleSystem();
  virtual void IsLinesGeom();
  virtual void IsLight();
  virtual void IsBhkNiCollisionObject();
  virtual void IsBhkBlendCollisionObject();
  virtual void IsBhkRigidBody();
  virtual void IsBhkLimitedHingeConstraint();
  virtual void IsbhkNPCollisionObject();
  virtual void CreateClone();
  virtual void LoadBinary();
  virtual void LinkObject();
  virtual void RegisterStreamables();
  virtual void SaveBinary();
  virtual void IsEqual();
  virtual void ProcessClone();
  virtual void PostLinkObject();
  virtual void StreamCanSkip();
  virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize();
  virtual void GetGroup();
  virtual void SetGroup();
  virtual void IsNiControllerManager();
  virtual void Initialize();
  virtual void Attach();
  virtual void Detach();
  virtual void Update();
  virtual void Get3D();
  virtual void GetManagerHandlesSaveLoad();
  virtual void GetClearWhenCellIsUnloaded();
  virtual void GetType();
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
};

class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
  char pad10[0x20];
  bool flag;
  DecalInfo *info;
};

class BGSDecalManager {
public:
  void SaveAllDecals(BGSSaveGameBuffer *apSaveGameBuffer);

  char pad[0x2198];
  NodeArray<NiPointer<BGSDecalNode> > DecalNodeA;
  char pad21b0[8];
  NodeArray<NiPointer<BSTempEffect> > kDecalA;
};

// src: PC_PDB_2019 0x140182000
void BGSDecalManager::SaveAllDecals(BGSSaveGameBuffer *apSaveGameBuffer) {
  unsigned int position = apSaveGameBuffer->StartVariableSizedValue();
  unsigned int decalCount = 0;
  for (NiPointer<BSTempEffect> spEffect : kDecalA) {
    BSTempEffectScreenSpaceDecal *pDecal = static_cast<BSTempEffectScreenSpaceDecal *>(spEffect.object);
    if (pDecal->info) {
      pDecal->SaveGame(apSaveGameBuffer);
      ++decalCount;
    }
  }
  apSaveGameBuffer->SaveVariableSizedValue(decalCount, position);
  unsigned int nodePosition = apSaveGameBuffer->StartVariableSizedValue();
  unsigned int nodes = 0;
  for (NiPointer<BGSDecalNode> &spNode : DecalNodeA) {
    NiAVObject *pParent = spNode.object->m_pkParent;
    bool skinned = spNode.object->bSkinned;
    apSaveGameBuffer->SaveData(&skinned, 1);
    BSSaveGameAVObject(apSaveGameBuffer, pParent, true, true, 0);
    unsigned int nodeCount = 0;
    unsigned int childCount = spNode.object->m_kChildren.m_usSize;
    for (unsigned int i = 0; i < childCount; ++i) {
      NiAVObject *pChild = spNode.object->m_kChildren.m_pBase[i];
      if (pChild && pChild->GetRTTI() == &NiNode_ms_RTTI)
        ++nodeCount;
    }
    apSaveGameBuffer->SaveData(&nodeCount, 4);
    ++nodes;
  }
  apSaveGameBuffer->SaveVariableSizedValue(nodes, nodePosition);
}
}   // namespace ns_BGSDecalManager_SaveAllDecals
