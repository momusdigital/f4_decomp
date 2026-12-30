// src: PC_PDB_2019 0x1401f4e50
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "Workshop_ContextData.h"
#include "Workshop_PlacementItemData.h"

class HandleManager;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

// TESObjectREFR.h does not model the virtual table: the bases as in that header, the slots after TESForm's up to Get3D
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnknownVirtual4A();
    virtual void UnknownVirtual4B();
    virtual void UnknownVirtual4C();
    virtual void UnknownVirtual4D();
    virtual void UnknownVirtual4E();
    virtual void UnknownVirtual4F();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void UnknownVirtual55();
    virtual void UnknownVirtual56();
    virtual void UnknownVirtual57();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual59();
    virtual void UnknownVirtual5A();
    virtual void UnknownVirtual5B();
    virtual void UnknownVirtual5C();
    virtual void UnknownVirtual5D();
    virtual void UnknownVirtual5E();
    virtual void UnknownVirtual5F();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual61();
    virtual void UnknownVirtual62();
    virtual void UnknownVirtual63();
    virtual void UnknownVirtual64();
    virtual void UnknownVirtual65();
    virtual void UnknownVirtual66();
    virtual void UnknownVirtual67();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual69();
    virtual void UnknownVirtual6A();
    virtual void UnknownVirtual6B();
    virtual void UnknownVirtual6C();
    virtual void UnknownVirtual6D();
    virtual void UnknownVirtual6E();
    virtual void UnknownVirtual6F();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual71();
    virtual void UnknownVirtual72();
    virtual void UnknownVirtual73();
    virtual void UnknownVirtual74();
    virtual void UnknownVirtual75();
    virtual void UnknownVirtual76();
    virtual void UnknownVirtual77();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual79();
    virtual void UnknownVirtual7A();
    virtual void UnknownVirtual7B();
    virtual void UnknownVirtual7C();
    virtual void UnknownVirtual7D();
    virtual void UnknownVirtual7E();
    virtual void UnknownVirtual7F();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual81();
    virtual void UnknownVirtual82();
    virtual void UnknownVirtual83();
    virtual void UnknownVirtual84();
    virtual void UnknownVirtual85();
    virtual void UnknownVirtual86();
    virtual void UnknownVirtual87();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual89();
    virtual void UnknownVirtual8A();
    virtual void UnknownVirtual8B();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460), src: PDB 1.10.155
};

// src: PC_PDB_2019 layouts (BSConnectPoint::Parent, NiQuaternion)
class NiQuaternion
{
public:
    float m_fW;   // 0x0
    float m_fX;   // 0x4
    float m_fY;   // 0x8
    float m_fZ;   // 0xc
};

namespace BSConnectPoint
{
    class Parent : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString ParentName;   // 0x8
        BSFixedString Name;         // 0x10
        NiQuaternion Rot;           // 0x18
        NiPoint3 Pos;               // 0x28
        float fScale;               // 0x34
    };
}

struct HandleEntry
{
    unsigned int uiBits;          // 0x0 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;   // 0x8
};

extern HandleEntry DAT_1438cd030[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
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

namespace Workshop
{
    void CenterPlacementItem(const ContextData& arContext, NiPoint3& arItemPosition, float& arZRotation, float afZRotDelta);
    void RecenterPlacementRef(const ContextData& arContext);
}

// Workshop globals the shared map does not name (names from PDB 1.10.155)
extern Workshop::PlacementItemData DAT_1458dfe60;                                     // CurrentPlacementItemData
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DAT_1458df96c;  // hPlacementItem
extern NiPoint3 DAT_1458dfe40;                                                        // PlacementItemTranslLS
extern NiPoint3 DAT_1458dfe50;                                                        // ItemBoundOffset
extern float DAT_1458df604;                                                           // fItemZRotation
extern float DAT_1458df608;                                                           // fItemZRotDelta
extern SettingT<GameSettingCollection> DAT_1436dbe50;                                 // fMaxPushAwayDistance

void Workshop::RecenterPlacementRef(const ContextData& arContext)
{
    if (!DAT_1458dfe60.IsSet)
        return;

    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458df96c, spref);
    if (!spref)
        return;

    NiAVObject* pObj3D = spref->Get3D();
    if (!pObj3D)
        return;

    DAT_1458dfe40 = NiPoint3::ZERO;
    DAT_1458dfe40.y = 300.0f;

    NiPoint3 rightVector = NiPoint3::UNIT_Z.UnitCross(arContext.LookDir);
    NiPoint3 upVector = NiPoint3::UNIT_Z;   // Q14: reading the constant directly loads its y and z in the other order
    NiPoint3 forwardVector = rightVector.Cross(upVector);
    forwardVector.Unitize();

    float fPushAway = pObj3D->m_kWorldBound.m_fRadius * 2.0f;
    float fDistance = 300.0f;
    if (fPushAway >= fDistance)
        fDistance = fPushAway;
    DAT_1458dfe40.y = (DAT_1436dbe50.Float() < fDistance) ? DAT_1436dbe50.Float() : fDistance;

    NiPoint3 baseLoc = arContext.LookPos + forwardVector * DAT_1458dfe40.y + rightVector * DAT_1458dfe40.x + upVector * DAT_1458dfe40.z;

    if (DAT_1458dfe60.Recenter)
    {
        DAT_1458dfe50 = DAT_1458dfe60.spRecenterPoint.pPtr->Pos;
    }
    else
    {
        NiMatrix3 worldRotInv;
        pObj3D->m_kWorld.m_Rotate.Inverse(worldRotInv);
        DAT_1458dfe50 = worldRotInv * (pObj3D->m_kWorldBound.m_kCenter - pObj3D->m_kWorld.m_Translate);
    }

    float fworkshopZRot = DAT_1458df604 + arContext.fZAngle;
    NiMatrix3 boundRotation;
    boundRotation.FromEulerAnglesZXY(fworkshopZRot, 0.0f, 0.0f);
    NiPoint3 boundOffset = boundRotation * DAT_1458dfe50;
    baseLoc.x -= boundOffset.x;
    baseLoc.z -= boundOffset.z;   // Q14: subtracting y last keeps ItemBoundOffset.y in xmm6 and the y product in xmm5
    baseLoc.y -= boundOffset.y;
    NiPoint3 workshopItemLoc = baseLoc;
    CenterPlacementItem(arContext, workshopItemLoc, fworkshopZRot, DAT_1458df608);
}
