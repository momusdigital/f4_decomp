// Functions of Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"

// @f4 0x141f5e700  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:67
namespace ns_BSBoneSwitchGenerator_dtor {
class hkbGenerator : public hkReferencedObject
{
public:
    virtual ~hkbGenerator();

    char m_generatorState[0x80];
};

class BSBoneSwitchGeneratorBoneData : public hkReferencedObject
{
public:
    char m_boneDataState[0x20];
    hkbGenerator* m_pGenerator;
};

class BSBoneSwitchGenerator : public hkbGenerator
{
public:
    virtual ~BSBoneSwitchGenerator();

    hkbGenerator* m_pDefaultGenerator;
    hkArray<BSBoneSwitchGeneratorBoneData*, hkContainerHeapAllocator> m_ChildrenA;
};

// src: PC_PDB_2019 0x141f5e700
BSBoneSwitchGenerator::~BSBoneSwitchGenerator()
{
    if (getAllocatedSize() != 0)
    {
        for (int i = 0; i < m_ChildrenA.getSize(); ++i)
        {
            if (m_ChildrenA[i])
            {
                if (m_ChildrenA[i]->m_pGenerator)
                    m_ChildrenA[i]->m_pGenerator->removeReference();
                m_ChildrenA[i]->removeReference();
            }
        }
    }
}
}   // namespace ns_BSBoneSwitchGenerator_dtor

// @f4 0x141f5ea80  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:147
namespace ns_BSBoneSwitchGenerator_isValid {
class hkbBindable : public hkReferencedObject {
  hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};
struct hkbNodeInfo;
class hkbNode : public hkbBindable {
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
};
struct hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
  hkbGeneratorPartitionInfo m_partitionInfo;
  hkbGeneratorSyncInfo *m_syncInfo;
  char m_pad[4];
};
struct hkbBoneWeightArray : hkbBindable {
  hkArray<float> m_boneWeights;
};
struct BSBoneSwitchGeneratorBoneData : hkbBindable {
  hkbGenerator *m_pGenerator;
  hkRefPtr<hkbBoneWeightArray> m_spBoneWeight;
};
struct hkaBone;
struct hkaSkeleton : hkReferencedObject {
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
struct hkaSkeletonMapper;
struct hkbCharacterSetup : hkReferencedObject {
  hkArray<hkRefPtr<const hkaSkeletonMapper>> m_retargetingSkeletonMappers;
  hkRefPtr<const hkaSkeleton> m_animationSkeleton;
};
class hkbGeneratorOutput;
class hkbCharacter : public hkReferencedObject {
public:
  hkArray<hkbCharacter *> m_nearbyCharacters;
  hkUint64 m_userData;
  short m_currentLod, m_numTracksInLod;
  hkbGeneratorOutput* m_generatorOutput;
  hkStringPtr m_name;
  void *m_ragdollDriver, *m_ragdollInterface, *m_characterControllerDriver,
      *m_footIkDriver, *m_handIkDriver;
  void *m_dockingDriver, *m_aiControlDriver;
  hkRefPtr<hkbCharacterSetup> m_setup;
};
class BSBoneSwitchGenerator : public hkbGenerator {
  unsigned char unknown88[8];
  hkbGenerator *m_pDefaultGenerator;
  hkArray<BSBoneSwitchGeneratorBoneData *> m_ChildrenA;

public:
  virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
};
// src: PC_PDB_2019 0x141f5ea80
bool BSBoneSwitchGenerator::isValid(const hkbCharacter *character,
                                    hkStringPtr &aspErrorString) const {
  if (!m_pDefaultGenerator)
    aspErrorString = "A BSBoneSwitchGenerator must have a default generator.";
  else if (m_ChildrenA.isEmpty())
    aspErrorString = "A BSBoneSwitchGenerator must have at least one child.";
  else {
    hkArray<bool> boneWeightA;
    for (int i = 0; i < m_ChildrenA.getSize() && !aspErrorString.getLength();
         ++i) {
      if (!m_ChildrenA[i] || !m_ChildrenA[i]->m_pGenerator ||
          !m_ChildrenA[i]->m_spBoneWeight)
        aspErrorString = "One of the children is unspecified";
      else {
        if (boneWeightA.isEmpty()) {
          boneWeightA.setSize(
              m_ChildrenA[i]->m_spBoneWeight->m_boneWeights.getSize());
          for (int j = 0; j < boneWeightA.getSize(); ++j)
            boneWeightA[j] = false;
        }
        if (boneWeightA.getSize() !=
            m_ChildrenA[i]->m_spBoneWeight->m_boneWeights.getSize())
          aspErrorString = "One of the children has a different size of bone "
                           "weights than the others";
        else
          for (int j = 0;
               j < boneWeightA.getSize() && !aspErrorString.getLength(); ++j) {
            if (!(0.0f >= m_ChildrenA[i]->m_spBoneWeight->m_boneWeights[j])) {
              if (boneWeightA[j])
                aspErrorString = "Two sets of bone weights overlap";
              else
                boneWeightA[j] = true;
            }
          }
      }
    }
    if (character && character->m_setup &&
        character->m_setup->m_animationSkeleton &&
        boneWeightA.getSize() !=
            character->m_setup->m_animationSkeleton->m_bones.getSize())
      aspErrorString = "Animation skeleton's bone weight size is different "
                       "from the children of the BoneSwitchGenerator!";
  }
  aspErrorString.getLength();
  return aspErrorString.getLength() == 0;
}
}   // namespace ns_BSBoneSwitchGenerator_isValid

// @f4 0x141f5ee70  Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGenerator.cpp:52
namespace ns_BSBoneSwitchGenerator_ctor_2 {
class hkbNode : public hkReferencedObject
{
    unsigned char bindableFields[0x20];

protected:
    hkUlong m_userData;

private:
    unsigned char nodeFields[0x18];

protected:
    hkbNode(const hkbNode&);

public:
    virtual ~hkbNode();
};


class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    unsigned char generatorFields[0x10];

protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}

public:
    virtual ~hkbGenerator();
};

class BSBoneSwitchGenerator;
class BSBoneSwitchGeneratorBoneData : public hkReferencedObject
{
    unsigned char boneFields[0x30];

    BSBoneSwitchGeneratorBoneData(const BSBoneSwitchGeneratorBoneData&);
    friend class BSBoneSwitchGenerator;
};

class BSBoneSwitchGenerator : public hkbGenerator
{
    hkbGenerator* m_defaultGenerator;
    hkArray<BSBoneSwitchGeneratorBoneData*> m_children;

    BSBoneSwitchGenerator(const BSBoneSwitchGenerator&);

public:
    virtual ~BSBoneSwitchGenerator();
};

// src: PDB 1.10.155
BSBoneSwitchGenerator::BSBoneSwitchGenerator(const BSBoneSwitchGenerator& arToCopy)
    : hkbGenerator(arToCopy), m_defaultGenerator(arToCopy.m_defaultGenerator)
{
    m_userData |= 1;
    const int childCount = arToCopy.m_children.getSize();
    m_children.reserveExactly(childCount);
    for (int i = 0; i < childCount; ++i) {
        BSBoneSwitchGeneratorBoneData* child = new BSBoneSwitchGeneratorBoneData(*arToCopy.m_children[i]);
        m_children.pushBack(child);
    }
}
}   // namespace ns_BSBoneSwitchGenerator_ctor_2
