// Functions of Havok/behavior/behavior/utils/hkbHandleUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "types/hkLocalFrameCollector.h"

// @f4 0x14198bc80  Havok/behavior/behavior/utils/hkbHandleUtils.cpp:15
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbHandleUtils_getHandleOnSkeleton {
#define g_vectorfConstants g_vectorfConstants_2

class hkLocalFrame;
class hkLocalFrameGroup;
class hkbCharacter;
class hkbHandle;

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;

  __forceinline hkbHandle() : m_rigidBody(0) {}
  __forceinline void clear() throw() {
    m_frame = 0;
    if ((&m_rigidBody)[0]) (&m_rigidBody)[0]->removeReference();
    m_rigidBody = 0;
    (&m_character)[0] = 0;
    (&m_animationBoneIndex)[0] = -1;
  }
  __forceinline bool isValid() const throw() { return (m_rigidBody != 0) || (m_character != 0); }
  __forceinline void operator=(const hkbHandle &handle) throw() {
    m_frame = handle.m_frame;
    if (handle.m_rigidBody) handle.m_rigidBody->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector {
public:
  hkbClosestLocalFrameCollector(const char *localFrameName) throw();
  virtual ~hkbClosestLocalFrameCollector() throw();
  virtual void addFrame(const hkLocalFrame *frame, float distance);
  void setCharacterAndBone(hkbCharacter *character, short animationBoneIndex) throw();

  hkbHandle m_handle;
  float m_closestDist;
  hkbHandle m_defaultHandle;
  float m_minDistance;
  const char *m_localFrameName;
  const hkLocalFrameGroup *m_group;
};

class hkLocalFrame {
public:
  virtual ~hkLocalFrame();
  virtual void v1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void getLocalTransform();
  virtual void setLocalTransform();
  virtual void getLocalPosition();
  virtual void getNearbyFrames(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const;
  __forceinline void getNearby(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const throw() {
    getNearbyFrames(target, maxDistance, collector);
  }
};

struct hkaSkeleton {
  struct LocalFrameOnBone {
    const hkLocalFrame *m_localFrame;
    short m_boneIndex;
  };
  char pad[0x68];
  hkArray<LocalFrameOnBone> m_localFrames;
};
struct hkbCharacterSetup {
  char pad[0x20];
  hkaSkeleton *m_animationSkeleton;
};
class hkbCharacter {
public:
  char pad[0x78];
  hkbCharacterSetup *m_setup;
};
class hkbContext {
public:
  hkbCharacter *m_character;
};

class hkbHandleUtils {
public:
  static bool getHandleOnSkeleton(const hkbContext &context, const char *localFrameName, hkbHandle &handleOut) throw();
};

// src: PC_PDB_2019 0x14198bc80
bool hkbHandleUtils::getHandleOnSkeleton(const hkbContext &context, const char *localFrameName, hkbHandle &handleOut) throw() {
  handleOut.clear();
  const hkaSkeleton *skeleton = context.m_character->m_setup->m_animationSkeleton;
  if (!localFrameName || !localFrameName[0]) {
    return false;
  }
  for (int i = 0; i < skeleton->m_localFrames.getSize(); i++) {
    const hkLocalFrame *localFrame = skeleton->m_localFrames[i].m_localFrame;
    hkVector4f center = hkVector4f::getZero();
    hkbClosestLocalFrameCollector nameCollector(localFrameName);
    const hkaSkeleton::LocalFrameOnBone &lf = skeleton->m_localFrames[i];
    nameCollector.setCharacterAndBone(context.m_character, lf.m_boneIndex);
    localFrame->getNearby(center, 3.40282e+38f, nameCollector);
    if (nameCollector.m_handle.isValid()) {
      handleOut = nameCollector.m_handle;
      return true;
    }
  }
  return false;
}
}   // namespace ns_hkbHandleUtils_getHandleOnSkeleton
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14198beb0
namespace ns_hkbClosestLocalFrameCollector_dtor {
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void GetClassType() const;
    virtual void CalcContentStatistics() const;
    virtual void DeleteThisReferencedObject() const;

    union {
        volatile long iReferences;
        struct {
            uint16_t usCount;
            uint16_t usAllocatedSize;
        };
    };

    void RemoveReference() const {
        if (!usAllocatedSize) {
            return;
        }
        long iBefore;
        long iAfter;
        do {
            iBefore = iReferences;
            union PackedCount {
                long iWord;
                struct {
                    unsigned uiCount : 16;
                    unsigned uiAlloc : 16;
                };
            } kNext;
            kNext.iWord = iBefore;
            --kNext.uiCount;
            iAfter = kNext.iWord;
        } while (_InterlockedCompareExchange(
                     &const_cast<hkReferencedObject*>(this)->iReferences,
                     iAfter,
                     iBefore) != iBefore);
        if (!static_cast<uint16_t>(iAfter)) {
            DeleteThisReferencedObject();
        }
    }
};

struct RefPtr {
    hkReferencedObject* pPtr;

    void Release() {
        if (pPtr) {
            pPtr->RemoveReference();
        }
        pPtr = 0;
    }
};

class hkLocalFrame;
class hkbCharacter;
class hkbHandle : public hkReferencedObject {
public:
    hkLocalFrame* pFrame;
    RefPtr spRigidBody;
    hkbCharacter* pCharacter;
    uint8_t ucPad28[0x10];

    void DestroyHandle() {
        spRigidBody.Release();
        this->hkBaseObject::~hkBaseObject();
    }
};

class hkbClosestLocalFrameCollector : public hkReferencedObject {
public:
    hkbHandle kHandle1;
    hkbHandle kHandle2;

    void hkbClosestLocalFrameCollector_dtor();
};

void hkbClosestLocalFrameCollector::hkbClosestLocalFrameCollector_dtor() {
    kHandle2.DestroyHandle();
    kHandle1.DestroyHandle();
    this->hkBaseObject::~hkBaseObject();
}
}   // namespace ns_hkbClosestLocalFrameCollector_dtor
