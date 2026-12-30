// Functions of Havok/animation/animation/classes/reflections/hkaAnimationContainerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaAnimation.h"

// @f4 0x1418b9610
class hkaSkeleton : public hkReferencedObject {};
class hkaAnimationBinding : public hkReferencedObject {};
class hkaBoneAttachment : public hkReferencedObject {};
class hkaMeshBinding : public hkReferencedObject {};

// src: PC_PDB_2019 0x1418b9610
class hkaAnimationContainer : public hkReferencedObject {
public:
    hkArray<hkRefPtr<hkaSkeleton> > m_skeletons;
    hkArray<hkRefPtr<hkaAnimation> > m_animations;
    hkArray<hkRefPtr<hkaAnimationBinding> > m_bindings;
    hkArray<hkRefPtr<hkaBoneAttachment> > m_attachments;
    hkArray<hkRefPtr<hkaMeshBinding> > m_skins;
};

template<class T> void cleanupLoadedObject(void *p) { static_cast<T *>(p)->T::~T(); }
template void cleanupLoadedObject<hkaAnimationContainer>(void *);
