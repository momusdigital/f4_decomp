// Actor::UpdateActor3DPosition: moves the reference's 3D to the actor's position and rotation, re-attaches it to the
// cell's multibounds and drops a stale flag on its fade node. Only the target is defined.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "ActorState.h"
#include "MagicTarget.h"
#include "BSExtraData.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "stddef.h"
#include "NiPointer.h"

class NiNode;
class BSFadeNode;
class BGSInventoryList;
class ExtraDataList;
class PlayerCharacter;
class TESObjectCELL;
class TESObjectREFR;
struct LOADED_REF_DATA;
template <class T, template <class> class T1> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// NiPoint4: a row of NiMatrix3. The shared header has the layout; this copy adds the engine's inline Set and assignment,
// which copy the four entries one by one (the game never moves a row as one 16-byte block): with them the implicit
// NiMatrix3 and NiTransform assignments compile to the kept copies 0x140042ab0 and 0x1400acef0, and NiAVObject's
// SetWorldRotate (0x1404a67f0) and SetLocalTransform (0x1401c8e20) to theirs, byte for byte.
// src: PC_PDB_2019 class layout
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;   // 0x0
        float y;   // 0x4
        float z;   // 0x8
        float w;   // 0xc
    };
    union
    {
        NiPoint4Struct v;   // 0x0
        float m_pt[4];      // 0x0
    };

    void Set(float fX, float fY, float fZ, float fW)
    {
        v.x = fX;
        v.y = fY;
        v.z = fZ;
        v.w = fW;
    }

    NiPoint4& operator=(const NiPoint4& kPt)
    {
        Set(kPt.v.x, kPt.v.y, kPt.v.z, kPt.v.w);
        return *this;
    }
};

// NiMatrix3: the shared header's layout (NiPoint4 m_pEntry[3]); its rows are the NiPoint4 above. Only the member this
// function calls is declared.
// src: PC_PDB_2019 class layout
class NiMatrix3
{
public:
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);   // 0x141b92840

    NiPoint4 m_pEntry[3];   // 0x0
};

// NiAVObject: the scene graph object behind a reference's 3D. Only what this function touches is declared, at its
// offsets: the reference count (NiRefObject), the local transform, the flag unit at 0x108 and the slots it calls.
// src: PC_PDB_2019 class layout
class NiAVObject : public NiRefObject
{
public:
    virtual void unresolved_vfunc_002();   // slot 2 (+0x10): GetRTTI
    virtual void unresolved_vfunc_003();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_004();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_005();   // slot 5 (+0x28)
    virtual BSFadeNode* GetAsBSFadeNode(); // slot 6 (+0x30): BSFadeNode answers with itself (0x140304fa0), NiAVObject with null

    enum
    {
        kUnkFlag14 = 0x4000,         // bit 14: BSFadeNode::ComputeGeomArray raises it (and CopyMembers carries it over)
        kUnkFlag30 = 0x40000000      // bit 30: ShadowSceneNode::UpdateQueuedObjectLightingList raises it; every path that
                                     //   (re)attaches a reference's 3D clears it on the fade node
    };

    unsigned char unk010[0x20];   // 0x10: NiObjectNET's members
    NiMatrix3 m_kLocalRotate;     // 0x30
    NiPoint3 m_kLocalTranslate;   // 0x60
    float m_fLocalScale;          // 0x6c
    NiMatrix3 m_kWorldRotate;     // 0x70
    NiPoint3 m_kWorldTranslate;   // 0xa0
    float m_fWorldScale;          // 0xac
    unsigned char unk0B0[0x58];   // 0xb0: parent, previous world transform, bound, collision object
    unsigned __int64 m_uiFlags;   // 0x108: one 64-bit unit, read and written through a mask

    bool GetFlag(unsigned __int64 auiFlag) const { return (m_uiFlags & auiFlag) != 0; }
    void SetFlag(unsigned __int64 auiFlag, bool abSet)
    {
        if (abSet)
            m_uiFlags |= auiFlag;
        else
            m_uiFlags &= ~auiFlag;
    }
};

class BSFadeNode : public NiAVObject
{
public:
    virtual BSFadeNode* GetAsBSFadeNode();   // slot 6: returns this
};


class PlayerCharacter
{
public:
    bool IsSleepingorResting();   // 0x140e99520
};

extern NiPointer<PlayerCharacter> pPlayer;

class TESObjectCELL
{
public:
    void AttachObjectToMultibounds(TESObjectREFR* apObject, bool abUnk1, bool abUnk2);   // 0x1403c2470
};

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* apExtraList);   // 0x1400971c0

// TESObjectREFR: the shared header gives the layout but no virtual table, and this function calls Get3D (slot 140 of the
// game's table 0x142c87ae8). The members are the shared header's, at their offsets.
// src: PC_PDB_2019 class layout
class TESObjectREFR
{
public:
    virtual void unresolved_vfunc_000(); virtual void unresolved_vfunc_001(); virtual void unresolved_vfunc_002(); virtual void unresolved_vfunc_003();
    virtual void unresolved_vfunc_004(); virtual void unresolved_vfunc_005(); virtual void unresolved_vfunc_006(); virtual void unresolved_vfunc_007();
    virtual void unresolved_vfunc_008(); virtual void unresolved_vfunc_009(); virtual void unresolved_vfunc_00a(); virtual void unresolved_vfunc_00b();
    virtual void unresolved_vfunc_00c(); virtual void unresolved_vfunc_00d(); virtual void unresolved_vfunc_00e(); virtual void unresolved_vfunc_00f();
    virtual void unresolved_vfunc_010(); virtual void unresolved_vfunc_011(); virtual void unresolved_vfunc_012(); virtual void unresolved_vfunc_013();
    virtual void unresolved_vfunc_014(); virtual void unresolved_vfunc_015(); virtual void unresolved_vfunc_016(); virtual void unresolved_vfunc_017();
    virtual void unresolved_vfunc_018(); virtual void unresolved_vfunc_019(); virtual void unresolved_vfunc_01a(); virtual void unresolved_vfunc_01b();
    virtual void unresolved_vfunc_01c(); virtual void unresolved_vfunc_01d(); virtual void unresolved_vfunc_01e(); virtual void unresolved_vfunc_01f();
    virtual void unresolved_vfunc_020(); virtual void unresolved_vfunc_021(); virtual void unresolved_vfunc_022(); virtual void unresolved_vfunc_023();
    virtual void unresolved_vfunc_024(); virtual void unresolved_vfunc_025(); virtual void unresolved_vfunc_026(); virtual void unresolved_vfunc_027();
    virtual void unresolved_vfunc_028(); virtual void unresolved_vfunc_029(); virtual void unresolved_vfunc_02a(); virtual void unresolved_vfunc_02b();
    virtual void unresolved_vfunc_02c(); virtual void unresolved_vfunc_02d(); virtual void unresolved_vfunc_02e(); virtual void unresolved_vfunc_02f();
    virtual void unresolved_vfunc_030(); virtual void unresolved_vfunc_031(); virtual void unresolved_vfunc_032(); virtual void unresolved_vfunc_033();
    virtual void unresolved_vfunc_034(); virtual void unresolved_vfunc_035(); virtual void unresolved_vfunc_036(); virtual void unresolved_vfunc_037();
    virtual void unresolved_vfunc_038(); virtual void unresolved_vfunc_039(); virtual void unresolved_vfunc_03a(); virtual void unresolved_vfunc_03b();
    virtual void unresolved_vfunc_03c(); virtual void unresolved_vfunc_03d(); virtual void unresolved_vfunc_03e(); virtual void unresolved_vfunc_03f();
    virtual void unresolved_vfunc_040(); virtual void unresolved_vfunc_041(); virtual void unresolved_vfunc_042(); virtual void unresolved_vfunc_043();
    virtual void unresolved_vfunc_044(); virtual void unresolved_vfunc_045(); virtual void unresolved_vfunc_046(); virtual void unresolved_vfunc_047();
    virtual void unresolved_vfunc_048(); virtual void unresolved_vfunc_049(); virtual void unresolved_vfunc_04a(); virtual void unresolved_vfunc_04b();
    virtual void unresolved_vfunc_04c(); virtual void unresolved_vfunc_04d(); virtual void unresolved_vfunc_04e(); virtual void unresolved_vfunc_04f();
    virtual void unresolved_vfunc_050(); virtual void unresolved_vfunc_051(); virtual void unresolved_vfunc_052(); virtual void unresolved_vfunc_053();
    virtual void unresolved_vfunc_054(); virtual void unresolved_vfunc_055(); virtual void unresolved_vfunc_056(); virtual void unresolved_vfunc_057();
    virtual void unresolved_vfunc_058(); virtual void unresolved_vfunc_059(); virtual void unresolved_vfunc_05a(); virtual void unresolved_vfunc_05b();
    virtual void unresolved_vfunc_05c(); virtual void unresolved_vfunc_05d(); virtual void unresolved_vfunc_05e(); virtual void unresolved_vfunc_05f();
    virtual void unresolved_vfunc_060(); virtual void unresolved_vfunc_061(); virtual void unresolved_vfunc_062(); virtual void unresolved_vfunc_063();
    virtual void unresolved_vfunc_064(); virtual void unresolved_vfunc_065(); virtual void unresolved_vfunc_066(); virtual void unresolved_vfunc_067();
    virtual void unresolved_vfunc_068(); virtual void unresolved_vfunc_069(); virtual void unresolved_vfunc_06a(); virtual void unresolved_vfunc_06b();
    virtual void unresolved_vfunc_06c(); virtual void unresolved_vfunc_06d(); virtual void unresolved_vfunc_06e(); virtual void unresolved_vfunc_06f();
    virtual void unresolved_vfunc_070(); virtual void unresolved_vfunc_071(); virtual void unresolved_vfunc_072(); virtual void unresolved_vfunc_073();
    virtual void unresolved_vfunc_074(); virtual void unresolved_vfunc_075(); virtual void unresolved_vfunc_076(); virtual void unresolved_vfunc_077();
    virtual void unresolved_vfunc_078(); virtual void unresolved_vfunc_079(); virtual void unresolved_vfunc_07a(); virtual void unresolved_vfunc_07b();
    virtual void unresolved_vfunc_07c(); virtual void unresolved_vfunc_07d(); virtual void unresolved_vfunc_07e(); virtual void unresolved_vfunc_07f();
    virtual void unresolved_vfunc_080(); virtual void unresolved_vfunc_081(); virtual void unresolved_vfunc_082(); virtual void unresolved_vfunc_083();
    virtual void unresolved_vfunc_084(); virtual void unresolved_vfunc_085(); virtual void unresolved_vfunc_086(); virtual void unresolved_vfunc_087();
    virtual void unresolved_vfunc_088(); virtual void unresolved_vfunc_089(); virtual void unresolved_vfunc_08a(); virtual void unresolved_vfunc_08b();
    virtual NiAVObject* Get3D();          // slot 140 (+0x460): 0x140405e50

    unsigned char unk008[0xb0];   // 0x8: TESForm, the handle reference count and the interface bases
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;    // 0x108
    unsigned char eModelState;    // 0x10a
    bool bPredestroyed;           // 0x10b
    unsigned char pad010c[0x4];
};

static_assert(offsetof(TESObjectREFR, pParentCell) == 0xb8, "parent cell");
static_assert(offsetof(TESObjectREFR, data.Location) == 0xd0, "position");
static_assert(offsetof(TESObjectREFR, spExtraList) == 0x100, "extra data");
static_assert(sizeof(TESObjectREFR) == 0x110, "actor base");

// Actor: the shared header gives the layout but neither the virtual table nor the two members this function needs.
// The bases are the shared ones, so ActorState's bitfields keep their offsets (ActorState at 0x128).
// src: PC_PDB_2019 class layout
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    NiPoint3& GetActorRotation(NiPoint3& arRotation) const;   // 0x140d70650

private:
    virtual void UpdateActor3DPosition();   // slot 298 of the game's table 0x142d3f3b8
};

// src: PC_PDB_2019 0x140dbd2f0
void Actor::UpdateActor3DPosition()
{
    NiMatrix3 kRotate;   // Q14: declared with the other locals, before Get3D: declared at its first use the scheduler interleaves the row copies
    NiAVObject* p3D = Get3D();
    if (p3D)
    {
        p3D->IncRefCount();
        // Q14: built from the three coordinates: a plain assignment of data.Location copies them as plain words
        p3D->m_kLocalTranslate = NiPoint3(data.Location.x, data.Location.y, data.Location.z);

        NiPoint3 rot;
        const NiPoint3& actorRot = GetActorRotation(rot);
        kRotate.FromEulerAnglesZXY(actorRot.z, actorRot.x, actorRot.y);
        p3D->m_kLocalRotate = kRotate;

        if (!pPlayer->IsSleepingorResting())
        {
            TESObjectCELL* pCell = pParentCell;
            if (pCell && (nFlyState == 0 || nFlyState == 5))
            {
                pCell->AttachObjectToMultibounds(this, true, GetDismemberedLimbsExtraData(spExtraList.pPtr) != nullptr);
            }

            if (p3D->GetFlag(NiAVObject::kUnkFlag14))
            {
                BSFadeNode* pFadeNode = p3D->GetAsBSFadeNode();
                if (pFadeNode)
                    pFadeNode->SetFlag(NiAVObject::kUnkFlag30, false);
            }
        }

        p3D->DecRefCount();
    }
}
