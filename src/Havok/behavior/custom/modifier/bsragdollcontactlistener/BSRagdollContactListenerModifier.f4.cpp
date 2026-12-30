// Functions of Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"

// @f4 0x141f71f80  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.cpp:128
class hkbCharacter;
class hkbVariableBindingSet;
struct hkbBoneIndexArray {
  char referencedObject[16];
  hkbVariableBindingSet* m_variableBindingSet;
  char bindingState[24];
  hkArray<short> m_boneIndices;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
template <class K, class V>
class hkLocalPointerMap : public hkPointerMap<K, V> {
  char *m_data;
  int m_numData;

public:
  __forceinline hkLocalPointerMap(int count)
      : hkPointerMap<K, V>(hkPointerMap<K, V>::UNINITIALIZED) {
    m_numData = this->m_map.getSizeInBytesFor(count);
    m_data = hkAllocateStack<char>(m_numData);
    this->m_map.init(m_data, m_numData);
  }
  __forceinline ~hkLocalPointerMap() {
    this->m_map.clearAndDeallocate(hkContainerHeapAllocator().get(this));
    hkDeallocateStack(m_data, m_numData);
  }
};
class BSRagdollContactListenerModifier {
  char modifierState[80];
  struct {
    int m_id;
    void *m_payload;
  } m_contactEvent;
  hkbBoneIndexArray *m_bones;
  hkBool m_throwEvent;

public:
  virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
};
// src: PC_PDB_2019 0x141f71f80
bool BSRagdollContactListenerModifier::isValid(
    const hkbCharacter *, hkStringPtr &arErrorString) const {
  bool valid = true;
  if (m_contactEvent.m_id == -1) {
    arErrorString = "No Event specified for contact.";
    valid = false;
  } else if (m_bones && !m_bones->m_variableBindingSet) {
    int count = m_bones->m_boneIndices.getSize();
    if (count > 0) {
      hkLocalArray<short> boneIndices(count);
      if (m_bones && !m_bones->m_variableBindingSet)
        for (int i = 0; i < m_bones->m_boneIndices.getSize(); ++i)
          boneIndices.pushBack(m_bones->m_boneIndices[i]);
      hkLocalPointerMap<hkUlong, int> boneIndexMap(count);
      for (int i = 0; i < boneIndices.getSize() && valid; ++i) {
        if (boneIndices[i] == -1) {
          arErrorString = "Unspecified bone index.";
          valid = false;
        }
        if (boneIndexMap.getWithDefault(boneIndices[i], -1) != -1) {
          arErrorString = "Duplicate bone index.";
          valid = false;
        } else if (valid)
          boneIndexMap.insert(boneIndices[i], 1);
      }
    }
  }
  return valid;
}

// @f4 0x141f723a0  Havok/behavior/custom/modifier/bsragdollcontactlistener/BSRagdollContactListenerModifier.cpp:51
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_BSRagdollContactListenerModifier_ctor_2 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// An event with its payload.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventBase(int id) { m_id = id; }
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
class hkbEventProperty : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventProperty(const hkbEventProperty& other) : hkbEventBase(other.m_id) { m_payload = other.m_payload.val(); }
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};

// Sends an event when the ragdoll's bones touch something.  src: PC_PDB_2019 (class name, field names and types)
class BSRagdollContactListenerModifier : public hkbModifier {
protected:
    // src: PC_PDB_2019 0x141f723a0
    BSRagdollContactListenerModifier(const BSRagdollContactListenerModifier& arMod);
public:
    hkbEventProperty m_contactEvent;     // +58
    hkRefPtr<hkbBoneIndexArray> m_bones;  // +68
    bool m_throwEvent;                    // +70
};

// Copies the modifier; bones with bindings get their own copy.  src: PC_PDB_2019 0x141f723a0
BSRagdollContactListenerModifier::BSRagdollContactListenerModifier(const BSRagdollContactListenerModifier& arMod) :
    hkbModifier(arMod), m_contactEvent(arMod.m_contactEvent), m_throwEvent(arMod.m_throwEvent)
{
    m_userData |= 2;
    if (arMod.m_bones) {
        if (arMod.m_bones->m_variableBindingSet)
            m_bones.setAndDontIncrementRefCount(new hkbBoneIndexArray(*arMod.m_bones));
        else
            m_bones = arMod.m_bones;
    }
}
}   // namespace ns_BSRagdollContactListenerModifier_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")
