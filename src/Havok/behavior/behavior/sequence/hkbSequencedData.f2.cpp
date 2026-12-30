// Functions of Havok/behavior/behavior/sequence/hkbSequencedData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbEventQueue.h"

// @f4 0x141a79390  Havok/behavior/behavior/sequence/hkbSequencedData.cpp:214
class hkbSequence;

struct hkbSymbolIdMap {
  virtual void v0();
  virtual void v1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual int getExternal(int internalId) const;
  virtual int getInternal(int externalId) const;
};
struct hkbVariableValueSet {
  char pad[0x10];
  int *m_words;
};
struct hkbBehaviorGraph {
  char pad0[0x100];
  hkbSymbolIdMap *m_variableIdMap;
  char pad1[0x110 - 0x108];
  hkbVariableValueSet *m_variableValueSet;
};
struct hkbCharacter {
  char pad[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *m_behavior;
  __forceinline hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};

class hkbSequencedData : public hkReferencedObject {
public:
  virtual void update(hkbSequence *sequence, const hkbContext &context, float time, hkbEventQueue &eventQueue,
                      hkbSymbolIdMap *variableIdMap, hkbSymbolIdMap *eventIdMap, int &nextSampleInOut);
};
class hkbIntVariableSequencedData : public hkbSequencedData {
public:
  struct Sample {
    float m_time;
    int m_value;
  };
  hkArray<Sample> m_samples;
  int m_variableIndex;
  virtual void update(hkbSequence *sequence, const hkbContext &context, float time, hkbEventQueue &eventQueue,
                      hkbSymbolIdMap *variableIdMap, hkbSymbolIdMap *eventIdMap, int &nextSampleInOut);
};

static __forceinline int convertInternalIdToInternalId(const hkbSymbolIdMap *aToExternalIdMap, const hkbSymbolIdMap *bToExternalIdMap, const int aInternalIndex)
{
  if (aToExternalIdMap == bToExternalIdMap)
    return aInternalIndex;
  int externalIndex = (aToExternalIdMap == 0) ? aInternalIndex : aToExternalIdMap->getExternal(aInternalIndex);
  return (bToExternalIdMap == 0) ? externalIndex : bToExternalIdMap->getInternal(externalIndex);
}

// src: PC_PDB_2019 0x141a79390
void hkbIntVariableSequencedData::update(hkbSequence *sequence, const hkbContext &context, float time, hkbEventQueue &eventQueue,
                                         hkbSymbolIdMap *variableIdMap, hkbSymbolIdMap *eventIdMap, int &nextSampleInOut)
{
  const int numSamples = m_samples.getSize();
  if (numSamples == 0)
    return;
  while (nextSampleInOut < numSamples && time >= m_samples[nextSampleInOut].m_time)
    ++nextSampleInOut;
  int value;
  if (nextSampleInOut == 0) {
    value = m_samples[0].m_value;
  } else if (nextSampleInOut == numSamples) {
    value = m_samples[numSamples - 1].m_value;
  } else {
    const Sample &prev = m_samples[nextSampleInOut - 1];
    const Sample &next = m_samples[nextSampleInOut];
    const float t = (time - prev.m_time) / (next.m_time - prev.m_time);
    value = (t < 0.5f) ? prev.m_value : next.m_value;
  }
  hkbSymbolIdMap *rootMap = context.getRootBehavior()->m_variableIdMap;
  const int index = convertInternalIdToInternalId(variableIdMap, rootMap, m_variableIndex);
  if (index != -1)
    context.getRootBehavior()->m_variableValueSet->m_words[index] = value;
}
