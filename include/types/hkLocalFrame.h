// hkLocalFrame: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkLocalFrameCollector;
class hkLocalFrameGroup;
class hkTransformf;
class hkVector4f;

class hkClass;
class hkLocalFrame : public hkReferencedObject
{
public:
    virtual ~hkLocalFrame();
    virtual void getLocalTransform(hkTransformf &) const;
    virtual void setLocalTransform(const hkTransformf &);
    virtual void getLocalPosition(hkVector4f &) const;
    virtual void getNearbyFrames(const hkVector4f &, float, hkLocalFrameCollector &) const;
    virtual const char *getName() const;
    virtual const hkLocalFrame *getParentFrame() const;
    virtual void setParentFrame(const hkLocalFrame *);
    virtual int getNumChildFrames() const;
    virtual hkLocalFrame *getChildFrame(int) const;
    virtual const hkLocalFrameGroup *getGroup() const;
    virtual void setGroup(const hkLocalFrameGroup *);
    virtual void getDescendants();
    void getTransformToRoot(hkTransformf &) const;
    void getPositionInRoot(hkVector4f &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x10
