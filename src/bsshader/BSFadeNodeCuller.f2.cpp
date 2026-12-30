// Functions of bsshader/BSFadeNodeCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSMultiBoundNode.h"
#include "types/NiNode.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"
#include "types/NiVisibleArray.h"

// @f4 0x1428844f0  bsshader/BSFadeNodeCuller.cpp:43
namespace ns_BSFadeNodeCuller_Process {
// src: PC_PDB_2019 0x1428844f0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and flag names, slots, layouts)

class BSFadeNode;


// src: PDB 1.10.155 (members, Distance and its parameter)
class NiPlane
{
public:
    NiPlane();

    float Distance(const NiPoint3& kPoint) const { return m_kNormal * kPoint - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PDB 1.10.155 (members, GetPlane and its parameter)
class NiFrustumPlanes
{
public:
    const NiPlane& GetPlane(unsigned int ePlane) const { return m_akCullingPlanes[ePlane]; }

private:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    uint8_t unknown068[0x8];
};

// src: PDB 1.10.155 (members, GetCenter, GetRadius); the radius shares its union with an integer view the function
// does not use
class NiBound
{
public:
    const NiPoint3& GetCenter() const { return m_kCenter; }
    float GetRadius() const { return m_fRadius; }

private:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        uint8_t unknown00c[0x4];
    };
};

// src: PDB 1.10.155 (member, GetBit and SetBit with their parameters)
template <class T, class Holder>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }
    void SetBit(bool abTF, T aMask)
    {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    T Flags;
};

// src: PDB 1.10.155 (slots 0-6, members, the flag masks and their accessors with abTF; the masks' values as the
// game's own accessor copies use them)
class NiAVObject
{
public:
    static const unsigned __int64 TOP_FADENODE = 0x4000;
    static const unsigned __int64 PREPROCESSED_NODE = 0x4000000;
    static const unsigned __int64 NOT_VISIBLE = 0x8000000000;

    virtual ~NiAVObject();
    virtual void DeleteThis();  // slot 1
    virtual const NiRTTI* GetRTTI() const;  // slot 2
    virtual NiNode* IsNode();  // slot 4
    virtual const NiNode* IsNode() const;  // slot 3
    virtual NiSwitchNode* IsSwitchNode();  // slot 5
    virtual BSFadeNode* IsFadeNode();  // slot 6

    const NiBound& GetWorldBound() const { return m_kWorldBound; }
    bool QTopFadeNode() const { return m_uFlags.GetBit(TOP_FADENODE); }
    void SetPreProcessedNode(bool abTF) { m_uFlags.SetBit(abTF, PREPROCESSED_NODE); }
    void SetNotVisible(bool abTF) { m_uFlags.SetBit(abTF, NOT_VISIBLE); }

private:
    uint8_t unknown008[0xA8];
    NiBound m_kWorldBound;
    uint8_t unknown0c0[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (bases: BSFadeNode is a NiNode, a NiAVObject)
class BSFadeNode : public NiAVObject
{
};

// src: PDB 1.10.155 (members, constructor, virtual destructor)
class NiCullingProcess
{
public:
    NiCullingProcess(NiVisibleArray*);
    virtual ~NiCullingProcess();

protected:
    uint8_t unknown008[0x34];
    NiFrustumPlanes m_kPlanes;
    uint8_t unknown0ac[0x74];
};

// src: PDB 1.10.155 (base, Process)
class BSFadeNodeCuller : public NiCullingProcess
{
public:
    virtual void Process(NiAVObject* apObject);
};

// For a top fade node: marks it preprocessed, and not visible when its world bound lies wholly behind one of the six
// culling planes.
void BSFadeNodeCuller::Process(NiAVObject* apObject)
{
    if (!apObject->QTopFadeNode())
        return;

    BSFadeNode* fadeNode = apObject->IsFadeNode();
    if (!fadeNode)
        return;

    fadeNode->SetPreProcessedNode(true);

    const NiBound& bound = fadeNode->GetWorldBound();
    unsigned int plane = 0;
    for (; plane < 6; ++plane)
    {
        if (m_kPlanes.GetPlane(plane).Distance(bound.GetCenter()) <= -bound.GetRadius())
            break;
    }
    fadeNode->SetNotVisible(plane != 6);
}
}   // namespace ns_BSFadeNodeCuller_Process
