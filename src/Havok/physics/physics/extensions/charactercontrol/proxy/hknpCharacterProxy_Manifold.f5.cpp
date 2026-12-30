// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

// @f4 0x141a8a750  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold.cpp:107
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS



struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType, m_hitResult;
  __forceinline const hkVector4f &getPosition() const { return m_position; }
  __forceinline const hkVector4f &getNormal() const { return m_normal; }
  __forceinline float getFraction() const { return m_fraction; }
  __forceinline unsigned getHitShapeKey() const {
    return m_hitBodyInfo.m_shapeKey;
  }
  __forceinline unsigned getQueryShapeKey() const {
    return m_queryBodyInfo.m_shapeKey;
  }
  __forceinline unsigned getHitShapeCollisionFilterInfo() const {
    return m_hitBodyInfo.m_shapeCollisionFilterInfo;
  }
  __forceinline hknpBodyId getHitBodyId() const {
    return m_hitBodyInfo.m_bodyId;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
};

template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline explicit hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};

class hknpCharacterProxy : public hkReferencedObject {
public:
  struct Contact {
    hkVector4f m_position, m_normal;
    hkPadSpu<float> m_distance, m_fraction;
    hkPadSpu<hknpBodyId> m_bodyB;
    hkPadSpu<unsigned> m_shapeKeyB, m_shapeKeyA, m_collisionFilterInfoB;
    hkPadSpu<hkUint8> m_flags;
    __forceinline void setFromCast(const hknpAllHitsCollector &castCollector,
                                   int i, const hkVector4f &displacement) {
      const hknpCollisionResult *castHits = castCollector.getHits();
      m_position = castHits[i].getPosition();
      m_normal = castHits[i].getNormal();
      m_bodyB = castHits[i].getHitBodyId();
      m_shapeKeyB = castHits[i].getHitShapeKey();
      m_shapeKeyA = castHits[i].getQueryShapeKey();
      m_collisionFilterInfoB = castHits[i].getHitShapeCollisionFilterInfo();
      m_fraction = castHits[i].getFraction();
      m_distance = -m_normal.dot<3>(displacement).getReal() * m_fraction;
    }
  };
  hkArray<Contact> m_manifold;
};

class hknpCharacterProxyInternals : public hknpCharacterProxy {
public:
  int findContact(const Contact &, const hkArrayBase<Contact> &, float) const;
  float compareContacts(const Contact &, const Contact &) const;
  void fireContactRemoved(const Contact &) const;
  void fireContactAdded(const Contact &) const;
  __forceinline void replaceContact(Contact &oldContact,
                                    const Contact &contact) {
    if (contact.m_bodyB.val() != oldContact.m_bodyB.val() ||
        contact.m_shapeKeyB != oldContact.m_shapeKeyB) {
      fireContactRemoved(oldContact);
      fireContactAdded(contact);
    }
    oldContact = contact;
  }
  void updateManifold(const hknpAllHitsCollector &,
                      const hknpAllHitsCollector &, const hkVector4f &);
};

// src: PC_PDB_2019 0x141a8a750
void hknpCharacterProxyInternals::updateManifold(
    const hknpAllHitsCollector &startCollector,
    const hknpAllHitsCollector &castCollector, const hkVector4f &castPath) {
  if (startCollector.hasHit()) {
    const int numHits = startCollector.getNumHits();
    hkLocalArray<Contact> contacts(numHits);
    contacts.setSize(numHits);
    const hknpCollisionResult *hits = startCollector.getHits();
    float minDistance = 3.40282e38f;
    for (int i = 0; i < numHits; ++i) {
      const hknpCollisionResult &hit = hits[i];
      minDistance = hkMath::min2(minDistance, hit.getFraction());
      Contact &contact = contacts[i];
      contact.m_position = hit.getPosition();
      contact.m_normal = hit.getNormal();
      contact.m_bodyB = hit.getHitBodyId();
      contact.m_shapeKeyA = hit.getQueryShapeKey();
      contact.m_shapeKeyB = hit.getHitShapeKey();
      contact.m_fraction = 0.0f;
      contact.m_distance = hit.getFraction();
      contact.m_collisionFilterInfoB = hit.getHitShapeCollisionFilterInfo();
    }
    for (int i = m_manifold.getSize() - 1; i >= 0; --i) {
      Contact &oldContact = m_manifold[i];
      int index = findContact(oldContact, contacts, 1.1f);
      if (index >= 0) {
        const Contact &contact = contacts[index];
        replaceContact(oldContact, contact);
        contacts.removeAt(index);
      } else {
        fireContactRemoved(oldContact);
        m_manifold.removeAt(i);
      }
    }
    for (int i = 0; i < contacts.getSize(); ++i) {
      const Contact &contact = contacts[i];
      int index = findContact(contact, m_manifold, 0.1f);
      if (index >= 0) {
        Contact &oldContact = m_manifold[index];
        replaceContact(oldContact, contact);
      } else {
        fireContactAdded(contact);
        m_manifold.pushBack(contact);
      }
    }
  } else {
    for (int i = m_manifold.getSize() - 1; i >= 0; --i)
      fireContactRemoved(m_manifold[i]);
    m_manifold.clear();
  }
  if (castCollector.hasHit()) {
    for (int i = 0; i < castCollector.getNumHits(); ++i) {
      Contact contact;
      contact.setFromCast(castCollector, i, castPath);
      if (findContact(contact, m_manifold, 0.1f) == -1) {
        fireContactAdded(contact);
        m_manifold.pushBack(contact);
      }
    }
  }
  for (int i = m_manifold.getSize() - 1; i > 0; --i) {
    int j;
    for (j = i - 1; j >= 0; --j)
      if (compareContacts(m_manifold[i], m_manifold[j]) < 0.1f)
        break;
    if (j >= 0) {
      fireContactRemoved(m_manifold[i]);
      m_manifold.removeAt(i);
    }
  }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
