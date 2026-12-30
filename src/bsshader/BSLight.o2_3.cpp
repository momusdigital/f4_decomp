// Functions of bsshader/BSLight in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include "types/BSMultiBoundNode.h"

// @f4 0x14285b010  bsshader/BSLight.cpp:247
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void Add(const T &value) {
    unsigned index =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                         capacity, sizeof(T));
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
  unsigned Find(const T &value) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (static_cast<T *>(data)[i] == value)
        index = i;
    return index;
  }
};

template <class T> class NiTPointerList {
public:
  struct Item {
    Item *m_pkNext, *m_pkPrev;
    T m_element;
  };
  Item *m_pkHead, *m_pkTail;
  unsigned m_uiCount;
  T &GetNext(Item *&position) const {
    T &value = position->m_element;
    position = position->m_pkNext;
    return value;
  }
};
class BSLight;
class BSCompoundFrustum {
public:
  static BSCompoundFrustum *Allocate();
};
class BSMultiBoundRoom;
class BSPortalGraphEntry {
  friend class BSLight;

protected:
  void AddVisibilityToMap(void *, BSCompoundFrustum *);
  BSCompoundFrustum *GetVisibilityFromMap(const void *) const;

public:
  void AddRoomToAccumList(BSMultiBoundRoom *);
};
class BSPortalSharedNode {
public:
  char sceneNode[0x140];
  BSTArray<BSLight *> kLights;
};
class BSPortal {
public:
  char occlusionPlane[0x130];
  BSMultiBoundRoom *pMultiBoundRoom[2];
  BSPortalSharedNode *spSharedGeometry;
};
class BSMultiBoundRoom : public BSMultiBoundNode {
public:
  NiTPointerList<BSPortal *> kPortalList;
  char otherLists[0x30];
  BSTArray<BSLight *> kLights;
};
class BSLight : public NiRefObject {
  char lightData[0xf0 - sizeof(NiRefObject)];
  BSTArray<BSMultiBoundNode *> kMultiboundRooms;
  BSTArray<BSPortal *> kPortals;

public:
  void AddLightToRoomAndPortals(BSPortalGraphEntry *apPortalGraphEntry,
                                BSMultiBoundRoom *apRoom,
                                bool abAddVisibility) throw();
};

// src: PC_PDB_2019 0x14285b010
void BSLight::AddLightToRoomAndPortals(BSPortalGraphEntry *apPortalGraphEntry,
                                       BSMultiBoundRoom *apRoom,
                                       bool abAddVisibility) throw() {
  if (abAddVisibility) {
    apPortalGraphEntry->AddVisibilityToMap(apRoom,
                                           BSCompoundFrustum::Allocate());
    apPortalGraphEntry->AddRoomToAccumList(apRoom);
  } else {
    kMultiboundRooms.Add(apRoom);
    apRoom->kLights.Add(this);
  }
  auto pos = apRoom->kPortalList.m_pkHead;
  while (pos) {
    BSPortal *portal = apRoom->kPortalList.GetNext(pos);
    if (portal) {
      if (abAddVisibility &&
          apPortalGraphEntry->GetVisibilityFromMap(portal->spSharedGeometry)) {
        BSPortalSharedNode *geometry = portal->spSharedGeometry;
        apPortalGraphEntry->AddVisibilityToMap(geometry,
                                               BSCompoundFrustum::Allocate());
      } else if (portal->spSharedGeometry->kLights.Find(this) == ~0u) {
        portal->spSharedGeometry->kLights.Add(this);
        kPortals.Add(portal);
      }
    }
  }
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
