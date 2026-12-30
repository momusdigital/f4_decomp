// Functions of bshavok/BSPistonController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "shared/NiTNewInterface.h"
#include "NiTransform.h"
#include "types/NiCollisionObject.h"
#include "types/NiExtraDataContainer.h"

// @f4 0x141dcebb0  bshavok/BSPistonController.cpp:111
namespace ns_BSPistonController_AttachPiston {
class NiNode;
struct NiRTTI;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiTimeController;
class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
};


class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    bool operator!=(const NiPointer& aPointer) const { return m_pObject != aPointer.m_pObject; }

    T* m_pObject;
};

template <class T, class TAlloc>
class NiTArray
{
public:
    virtual ~NiTArray();

    void Compact();
    // Drops trailing empty slots (name is a guess).
    void UpdateSize()
    {
        while (m_usSize > 0)
        {
            if (m_pBase[m_usSize - 1] != T(0))
                break;
            m_usSize--;
        }
    }

    T* m_pBase;                 // 0x08
    unsigned short m_usMaxSize; // 0x10
    unsigned short m_usSize;    // 0x12
    unsigned short m_usESize;   // 0x14
    unsigned short m_usGrowBy;  // 0x16
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // 0x120
};

namespace BSConnectPoint
{
    class Parent
    {
    public:
        NiNode* FindParent(NiNode* apRoot, const char* apSuffix, NiNode* apDefault) const;  // parameter names are guesses
    };

    struct ConnectData
    {
        NiNode* pParent;             // 0x00
        NiNode* pChild;              // 0x08
        const char* pSuffix;         // 0x10
        unsigned int uiSourceFormID; // 0x18
        bool bRec;                   // 0x1c
    };
}


class BSPistonController : public NiCollisionObject
{
public:
    BSPistonController(NiAVObject* apUpperMountTarget, NiAVObject* apParent, const BSConnectPoint::Parent& arTargetCP);

    static bool AttachPiston(const BSConnectPoint::Parent& arTargetCP, const BSConnectPoint::ConnectData& arData);

    NiAVObject* pUpperMountTarget;                   // 0x18
    const BSConnectPoint::Parent* pUpperMountPoint;  // 0x20
    float fShaftLength;                              // 0x28
    float fPistonLength;                             // 0x2c
    bool bEnabled;                                   // 0x30
};

// src: PC_PDB_2019 0x141dcebb0
bool BSPistonController::AttachPiston(const BSConnectPoint::Parent& arTargetCP, const BSConnectPoint::ConnectData& arData)
{
    NiNode* pParent = arTargetCP.FindParent(arData.pParent, arData.pSuffix, 0);
    if (pParent)
    {
        NiNode* pChild = arData.pChild->IsNode();
        if (pChild)
        {
            pChild->m_kChildren.Compact();
            pChild->m_kChildren.UpdateSize();
            if (pChild->m_kChildren.m_usESize)
            {
                NiAVObject* pTarget = pChild->m_kChildren.m_pBase[0].m_pObject;
                if (pTarget)
                {
                    new BSPistonController(pTarget, pParent, arTargetCP);
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_BSPistonController_AttachPiston
