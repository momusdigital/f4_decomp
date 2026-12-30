// hknpAction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkVector4f;
class hknpActionManager;
struct hknpBodyId;
class hknpWorld;

class hkClass;
class hknpAction : public hkReferencedObject
{
public:
    virtual ~hknpAction();
    virtual void getBodies(const hknpBodyId *&, int &) const;
    virtual void removeBody(hknpBodyId);
    virtual int applyAction(hknpWorld *, float);
    virtual void onActionAdded(hknpActionManager *);
    virtual void onActionRemoved(hknpActionManager *);
    virtual void onWorldShifted(const hkVector4f &);

    unsigned __int64 m_userData;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x18
