// hkbNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkbBindable.h"

class hkClass;
class hkReferencedObject;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEvent;
struct hkbNodeInfo;

class hkbNode : public hkbBindable
{
public:
    virtual ~hkbNode();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void deactivate(const hkbContext &);
    virtual int getMaxNumChildren(int);
    virtual void getChildren();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void precompute(const hkbContext &);
    virtual hkbNode *cloneNode(hkbBehaviorGraph &) const;
    virtual hkReferencedObject *createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph &, hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    static const hkClass &staticClass();
    int getType() const;
    bool isGenerator() const;
    bool isTransitionEffect() const;
    hkbNodeInfo &createAndAccessNodeInfo();
    const hkbNodeInfo &getNodeInfo() const;

    unsigned __int64 m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    unsigned short m_id;   // 0x40
    uint8_t m_cloneState[0x1];   // hkEnum<enum hkbNode::CloneState,signed char>, 0x42
    uint8_t m_type[0x1];   // hkEnum<enum hkbNodeType,unsigned char>, 0x43
    hkbNodeInfo *m_nodeInfo;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool hasNodeInfo() const;
    void discardNodeInfo();
};   // 0x50
