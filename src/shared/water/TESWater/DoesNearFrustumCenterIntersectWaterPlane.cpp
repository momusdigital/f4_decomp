#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/NiFrustum.h"
#include "NiPointer.h"

class TESWaterForm;
class TESWorldSpace;

// src: reasoned (base objects that carry water report it through this slot)
class TESBoundObject : public TESForm
{
public:
    virtual bool IsBoundAnimObject();          // slot 74 (+0x250)
    virtual TESWaterForm* GetWaterType() const;  // slot 75 (+0x258)
};


struct NiMatrix3
{
    NiPoint3A entry[3];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: reasoned (only the fields this function reads)
class NiCamera
{
public:
    unsigned char pad_0000[0x70];
    NiTransform m_kWorld;              // 0x70
    unsigned char pad_00b0[0xb0];
    NiFrustum m_kViewFrustum;          // 0x160
};

class TESObjectCELL
{
public:
    bool GetWaterHeight(const NiPoint3& arPos, float& arWaterHeight, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >* apWaterRef);

    unsigned char pad_0000[0x40];
    unsigned char cCellFlags;          // 0x40, bit 0: interior cell
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& arPos) const;
};

// src: reasoned
class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;

    unsigned char pad_0000[0x58];
    TESObjectCELL* interiorCell;       // 0x58
};


struct HandleEntry
{
    unsigned int uiBits;   // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of the handle manager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<unsigned int>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern TES* tes_2;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > BSUntypedPointerHandle_21_5_hNull;

namespace {

// src: PC_PDB_2019 0x1407e29a0
bool DoesNearFrustumCenterIntersectWaterPlane(NiCamera const& arCamera, TESWaterForm*& arWaterForm, float& rWaterHeight)
{
    NiFrustum frustum = arCamera.m_kViewFrustum;
    float topHeight = 0.0f;
    float bottomHeight = 0.0f;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hwater = BSUntypedPointerHandle_21_5_hNull;

    NiPoint3 kDir = arCamera.m_kWorld.m_Rotate.entry[0];
    NiPoint3 kUp = arCamera.m_kWorld.m_Rotate.entry[1];
    NiPoint3 kNearCenter = kDir * frustum.m_fNear + arCamera.m_kWorld.m_Translate;
    NiPoint3 kUpOffset = kUp * frustum.m_fTop * frustum.m_fNear;
    NiPoint3 bottomCenterFrustum = kNearCenter - kUpOffset;

    TESObjectCELL* pCell = tes_2->interiorCell;
    if (!pCell && tes_2->GetWorldSpace())
        pCell = tes_2->GetWorldSpace()->GetCellFromWorldCoord(bottomCenterFrustum);
    if (pCell)
        pCell->GetWaterHeight(bottomCenterFrustum, bottomHeight, &hwater);

    bool collidingWater = bottomHeight >= bottomCenterFrustum.z;
    if (collidingWater)
    {
        rWaterHeight = bottomHeight;
    }
    else
    {
        NiPoint3 topCenterFrustum = kUpOffset + kNearCenter;
        if (!pCell || !(pCell->cCellFlags & 1))
            pCell = tes_2->GetWorldSpace()->GetCellFromWorldCoord(bottomCenterFrustum);
        if (pCell)
            pCell->GetWaterHeight(topCenterFrustum, topHeight, &hwater);
        collidingWater = topHeight >= topCenterFrustum.z;
        if (collidingWater)
            rWaterHeight = topHeight;
    }

    if (hwater.iBits != BSUntypedPointerHandle_21_5_hNull.iBits)
    {
        NiPointer<TESObjectREFR> spWater;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hwater, spWater);
        arWaterForm = spWater->data.pObjectReference->GetWaterType();
    }
    else
    {
        arWaterForm = 0;
    }
    return collidingWater;
}

}
