// hkbCharacterSetup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkCriticalSection;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbCharacterData;
class hkbSymbolIdMap;

class hkbCharacterSetup : public hkReferencedObject
{
public:
    virtual ~hkbCharacterSetup();
    const hkbCharacterData *getData() const;
    void setData(hkbCharacterData *);
    void setUnscaledSkeleton(const hkaSkeleton *);
    const hkaMirroredSkeleton *getMirroredSkeleton() const;
    void setMirroredSkeleton(hkaMirroredSkeleton *);
    const hkaSkeletonMapper *getRetargetingSkeletonMapper(const char *) const;
    const hkbSymbolIdMap *getCharacterPropertyIdMap() const;
    void setCharacterPropertyIdMap(hkbSymbolIdMap *);

    __declspec(align(8)) uint8_t m_retargetingSkeletonMappers[0x10];   // hkArray<hkRefPtr<hkaSkeletonMapper const >,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_animationSkeleton[0x8];   // hkRefPtr<hkaSkeleton const >, 0x20
    __declspec(align(8)) uint8_t m_ragdollToAnimationSkeletonMapper[0x8];   // hkRefPtr<hkaSkeletonMapper const >, 0x28
    __declspec(align(8)) uint8_t m_animationToRagdollSkeletonMapper[0x8];   // hkRefPtr<hkaSkeletonMapper const >, 0x30
    __declspec(align(8)) uint8_t m_animationBindingSet[0x8];   // hkRefPtr<hkbAnimationBindingSet>, 0x38
    __declspec(align(8)) uint8_t m_data[0x8];   // hkRefPtr<hkbCharacterData>, 0x40
    __declspec(align(8)) uint8_t m_unscaledAnimationSkeleton[0x8];   // hkRefPtr<hkaSkeleton const >, 0x48
    __declspec(align(8)) uint8_t m_mirroredSkeleton[0x8];   // hkRefPtr<hkaMirroredSkeleton>, 0x50
    __declspec(align(8)) uint8_t m_characterPropertyIdMap[0x8];   // hkRefPtr<hkbSymbolIdMap>, 0x58
    hkCriticalSection *m_criticalSection;   // 0x60
};   // 0x68
