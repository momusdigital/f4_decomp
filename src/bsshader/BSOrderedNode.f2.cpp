// Functions of bsshader/BSOrderedNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiBinaryStream.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "NiExtraData.h"
#include "types/NiNode.h"
#include "types/BSNiNode.h"

// @f4 0x1428be740  bsshader/BSOrderedNode.cpp:146
namespace ns_BSOrderedNode_LoadBinary {
// src: PC_PDB_2019 0x1428be740 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, the stream helpers' layering)


// src: PDB 1.10.155 (both templates and their parameters, as the game keeps them out of line)
template <class T>
void NiBinaryStreamLoad(NiBinaryStream& is, T* apValue, unsigned int auiNumEls)
{
    is.Read(apValue, auiNumEls * sizeof(T));
}

template <class T>
void NiStreamLoadBinary(NiBinaryStream& binstream, T& value)
{
    NiBinaryStreamLoad(binstream, &value, 1);
}

// src: PDB 1.10.155 (member, Istr)
class NiStream
{
public:
    NiBinaryStream& Istr() { return *m_pkIstr; }

private:
    uint8_t unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

// src: PDB 1.10.155 (members, GetRadius, LoadBinary); the radius shares its union with an integer view the function
// does not use
class NiBound
{
public:
    float GetRadius() const { return m_fRadius; }
    void LoadBinary(NiStream& kStream);

private:
    uint8_t unknown000[0xC];
    union
    {
        float m_fRadius;
        uint8_t unknown00c[0x4];
    };
};

// src: PDB 1.10.155 (member, SetBit and its parameters abTF, aMask)
template <class T, class Holder>
class NiTFlags
{
public:
    void SetBit(bool abTF, T aMask)
    {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    T Flags;
};

class NiRTTI;



// src: PDB 1.10.155 (member, SetFixedBound and its parameter abTF, FIXED_BOUND; the mask's value as the game's code has it)
class NiAVObject : public NiObjectNET
{
public:
    static const unsigned __int64 FIXED_BOUND = 0x2000;

    void SetFixedBound(bool abTF) { m_uFlags.SetBit(abTF, FIXED_BOUND); }

private:
    uint8_t unknown028[0xE0];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (LoadBinary)
class NiNode : public NiAVObject
{
public:
    virtual void LoadBinary(NiStream& kStream);

private:
    uint8_t unknown120[0x20];
};

class BSNiNode : public NiNode
{
};

// src: PDB 1.10.155 (base, members, LoadBinary)
class BSOrderedNode : public BSNiNode
{
public:
    virtual void LoadBinary(NiStream& kStream);

private:
    NiBound StaticBound;
    bool bHasStaticBound;
};

// Loads the node, then its static bound and whether it has one; the bound is fixed only when it has one with a
// radius.
void BSOrderedNode::LoadBinary(NiStream& kStream)
{
    BSNiNode::LoadBinary(kStream);

    StaticBound.LoadBinary(kStream);
    NiStreamLoadBinary(kStream.Istr(), bHasStaticBound);

    SetFixedBound(bHasStaticBound && StaticBound.GetRadius() != 0.0f);
}
}   // namespace ns_BSOrderedNode_LoadBinary

// @f4 0x1428be880  bsshader/BSOrderedNode.cpp:190
namespace ns_BSOrderedNode_IsEqual {



class NiPoint3
{
public:
    bool operator==(const NiPoint3& kPt) const { return x == kPt.x && y == kPt.y && z == kPt.z; }
    float x, y, z;
};

class NiBound
{
public:
    bool operator==(const NiBound& kBound) const { return m_kCenter == kBound.m_kCenter && m_fRadius == kBound.m_fRadius; }
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class BSOrderedNode : public BSNiNode
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    NiBound StaticBound;
    bool bHasStaticBound;
};

// src: PC_PDB_2019 0x1428be880
bool BSOrderedNode::IsEqual(NiObject* pkObject)
{
    bool bEqual = NiNode::IsEqual(pkObject);
    if (bEqual)
    {
        BSOrderedNode* pkNode = (BSOrderedNode*)pkObject;
        if (bHasStaticBound != pkNode->bHasStaticBound)
            bEqual = false;
        else if (bHasStaticBound)
            bEqual = StaticBound == pkNode->StaticBound;
        else
            bEqual = true;
    }
    return bEqual;
}
}   // namespace ns_BSOrderedNode_IsEqual

// @f4 0x1428bea40  bsshader/BSOrderedNode.cpp:37
namespace ns_BSOrderedNode_ctor_NiNode {
class NiRTTI;
class NiTimeController;
class NiCollisionObject;

// src: modding community
struct NiPoint3 {
    void Set(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;

// src: modding community
struct NiBound {
    NiBound() { SetDefault(); }

    void SetDefault()
    {
        center.Set(NiPoint3_ZERO);
        radius = 0.0f;
    }

    void Set(const NiPoint3& newCenter, float newRadius)
    {
        center = newCenter;
        radius = newRadius;
    }

    NiPoint3 center;
    float radius;
};

// src: modding community
struct NiTransform {
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

namespace BSNiNode_ctor_NiNode {

// src: modding community
class NiNode {
protected:
    NiNode(uint16_t childCapacity, bool initializeChildren);
    virtual const NiRTTI* GetRTTI() const;

    static void SetFixedBound(uint64_t& flags, bool enabled)
    {
        const uint64_t fixedBoundFlag = 0x2000;
        if (enabled) {
            flags |= fixedBoundFlag;
        } else {
            flags &= ~fixedBoundFlag;
        }
    }

    uint32_t referenceCount;
    const char* name;
    NiTimeController* controller;
    NiExtraData** extraData;
    uint16_t extraDataCount;
    uint16_t extraDataCapacity;
    NiNode* parent;
    NiTransform localTransform;
    NiTransform worldTransform;
    NiTransform previousWorldTransform;
    NiBound worldBound;
    uint64_t flags;
    NiCollisionObject* collisionObject;
    uint32_t updateState;

    struct ChildArray {
        const void* vtable;
        NiNode** entries;
        uint16_t capacity;
        uint16_t firstFreeEntry;
        uint16_t count;
        uint16_t growBy;
    } children;
    uint32_t childUpdateState;
};

}

// src: RTTI
class BSOrderedNode : public BSNiNode_ctor_NiNode::NiNode {
public:
    BSOrderedNode(uint16_t childCapacity, const NiBound* bound);
    virtual const NiRTTI* GetRTTI() const;

private:
    NiBound alphaSortBound;
    bool staticBound;
};

// src: RTTI and initialization of the ordered node's sorting bound
BSOrderedNode::BSOrderedNode(uint16_t apNode, const NiBound* apStaticBound)
    : NiNode(apNode, true)
{
    if (apStaticBound) {
        alphaSortBound.Set(apStaticBound->center, apStaticBound->radius);
    } else {
        alphaSortBound.SetDefault();
    }

    staticBound = apStaticBound != 0;
    SetFixedBound(flags, staticBound && 0.0f != alphaSortBound.radius);
}
}   // namespace ns_BSOrderedNode_ctor_NiNode
