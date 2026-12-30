// hkSimpleLocalFrame: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkLocalFrame.h"
#include "types/hkStringPtr.h"
#include "types/hkTransformf.h"

class hkLocalFrame;
class hkLocalFrameCollector;
class hkLocalFrameGroup;
class hkTransformf;
class hkVector4f;

class hkClass;
class hkSimpleLocalFrame : public hkLocalFrame
{
public:
    virtual ~hkSimpleLocalFrame();
    virtual void getLocalTransform(hkTransformf &) const;
    virtual void setLocalTransform(const hkTransformf &);
    virtual void getLocalPosition(hkVector4f &) const;
    virtual void getNearbyFrames(const hkVector4f &, float, hkLocalFrameCollector &) const;
    virtual void setParentFrame(const hkLocalFrame *);
    virtual hkLocalFrame *getChildFrame(int) const;

    hkTransformf m_transform;   // 0x10
    __declspec(align(8)) uint8_t m_children[0x10];   // hkArray<hkLocalFrame *,hkContainerHeapAllocator>, 0x50
    const hkLocalFrame *m_parentFrame;   // 0x60
    const hkLocalFrameGroup *m_group;   // 0x68
    hkStringPtr m_name;   // 0x70

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x80
