// hknpPhysicsSystemData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

struct hknpBodyId;
struct hknpCollisionFlags;
struct hknpMaterialId;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionPropertiesId;
class hknpWorld;

class hkClass;
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    virtual ~hknpPhysicsSystemData();
    virtual void checkConsistency() const;
    void addBodies(const hknpWorld *, const hknpBodyId *, int);
    void addWorld(const hknpWorld *, hknpCollisionFlags);
    hknpBodyId findBodyByName(const char *) const;
    void removeBody(hknpBodyId);
    void removeMotion(hknpMotionId);
    void removeMotionProperty(hknpMotionPropertiesId);
    void removeMaterial(hknpMaterialId);
    void removeConstraint(int);
    void collapse();
    hknpMotionId addMotion(const hknpMotionCinfo &);

    __declspec(align(8)) uint8_t m_materials[0x10];   // hkArray<hknpMaterial,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_motionProperties[0x10];   // hkArray<hknpMotionProperties,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_motionCinfos[0x10];   // hkArray<hknpMotionCinfo,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_bodyCinfos[0x10];   // hkArray<hknpBodyCinfo,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_constraintCinfos[0x10];   // hkArray<hknpConstraintCinfo,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_referencedObjects[0x10];   // hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator>, 0x60
    hkStringPtr m_name;   // 0x70

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    void disableCollisionsBetweenConstraintBodies(int);
};   // 0x78
