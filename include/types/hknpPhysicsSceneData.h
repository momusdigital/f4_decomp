// hknpPhysicsSceneData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkStringPtr;
struct hknpBodyCinfo;
struct hknpBodyId;
class hknpRefWorldCinfo;
class hknpShape;
class hknpWorld;

class hknpPhysicsSystemData;
class hknpPhysicsSceneData : public hkReferencedObject
{
public:
    virtual ~hknpPhysicsSceneData();
    void addWorld(const hknpWorld *);
    hknpBodyId getBodyByName(hkStringPtr) const;
    const hknpBodyCinfo *getBodyCinfo(hknpBodyId) const;
    hknpBodyCinfo *accessBodyCinfo(hknpBodyId);
    void tryRemoveShape(const hknpShape *);

    __declspec(align(8)) uint8_t m_systemDatas[0x10];   // hkArray<hkRefPtr<hknpPhysicsSystemData>,hkContainerHeapAllocator>, 0x10
    hknpRefWorldCinfo *m_worldCinfo;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hknpPhysicsSystemData *getSystemByName(const char *);
    const hknpPhysicsSystemData *getBodySystem(hknpBodyId &) const;
};   // 0x28
