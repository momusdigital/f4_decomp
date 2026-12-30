// NiAVObject.h: NiAVObject, an object with a place in the scene: its parent, its transforms and its bound
// (standards Q5: use it, do not redefine it).
// src: PC_PDB_2019 (class NiAVObject, 0x120 bytes, the names and types of the last five fields, and the seven
// functions of NiObject it overrides) and CommonLibF4 (RE::NiAVObject, MIT) for the layout and for the 18 virtual
// functions it adds and their order, which is the 1.10.163 one. The field names are the ones the tree's own copies
// agree on, with the count: m_kWorld (330), m_pkParent (326), m_kLocal (305), m_uFlags (234), m_kWorldBound (201),
// m_spCollisionObject (184), m_kPreviousWorld (152), uiUserData (123). The five fields at the end, fFadeAmount,
// eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel and ucPreviousMeshLODLevel, had no majority in the tree,
// so they carry the PDB's own names and types.
// PostLinkObject (slot 33) is NOT declared here, unlike in NiObjectNET, and that is the PDB's own answer rather than
// a gap in ours: the class record for NiAVObject does not declare it, while NiObjectNET's record does, and the eight
// it does declare are the eight above. So the slot is NiObjectNET's, not left unclaimed because the symbol list
// happened to be quiet about it.
// Nothing here is defined, meaning none of these functions has a body.
#pragma once
#include "f4_common.h"
#include "NiBound.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "NiTransform.h"

class NiAlphaProperty;
class NiCollisionObject;
class NiCullingProcess;
class NiNode;
class NiUpdateData;
class PerformOpFunc;

// gamebryo/corelibs/nimain/niavobject.h  (size 0x120)
class BSFadeNode;
class NiBound;
class NiCloningProcess;
class NiMatrix3;
class NiPoint3;
class NiQuaternion;
class NiTransform;
class NiAVObject : public NiObjectNET
{
public:
    // the slots of NiObject this class overrides: the same slots, so the table does not change. They are declared so
    // that a qualified call, NiAVObject::LoadBinary(...), reaches this class and not NiObject.
    virtual ~NiAVObject();                                   // slot 0  (+0x0)
    virtual const NiRTTI* GetRTTI() const;                   // slot 2  (+0x10)
    virtual void LoadBinary(NiStream& arStream);             // slot 27 (+0xd8)
    virtual void LinkObject(NiStream& arStream);             // slot 28 (+0xe0)
    virtual bool RegisterStreamables(NiStream& arStream);    // slot 29 (+0xe8)
    virtual void SaveBinary(NiStream& arStream);             // slot 30 (+0xf0)
    virtual bool IsEqual(NiObject* apObject);                // slot 31 (+0xf8)
    virtual void ProcessClone(NiCloningProcess& arCloning);  // slot 32 (+0x100)

    // virtual functions in vftable order (the slots this class adds to NiObject's)
    virtual void UpdateControllers(NiUpdateData& arData);                                                        // slot 40 (+0x140)
    virtual void PerformOp(PerformOpFunc& arOperation);                                                          // slot 41 (+0x148)
    virtual void AttachProperty(NiAlphaProperty* apProperty);                                                    // slot 42 (+0x150)
    virtual void SetMaterialNeedsUpdate(bool abNeedsUpdate);                                                     // slot 43 (+0x158)
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool abFlag);                                                 // slot 44 (+0x160)
    virtual void SetAppCulled(bool abAppCulled);                                                                 // slot 45 (+0x168)
    virtual NiAVObject* GetObjectByName(const BSFixedString& arName);                                            // slot 46 (+0x170)
    virtual void SetSelectiveUpdateFlags(bool& arSelectiveUpdate, bool abSelectiveUpdateTransforms, bool& arRigid);  // slot 47 (+0x178)
    virtual void UpdateDownwardPass(NiUpdateData& arData, uint32_t auiFlags);                                    // slot 48 (+0x180)
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, uint32_t auiFlags);                            // slot 49 (+0x188)
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, uint32_t auiFlags);                               // slot 50 (+0x190)
    virtual void UpdateWorldBound();                                                                             // slot 51 (+0x198)
    virtual void UpdateWorldData(NiUpdateData* apData);                                                          // slot 52 (+0x1a0)
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);                                                 // slot 53 (+0x1a8)
    virtual void UpdateTransforms(NiUpdateData& arData);                                                         // slot 54 (+0x1b0)
    virtual void PreAttachUpdate(NiNode* apEventualParent, NiUpdateData& arData);                                // slot 55 (+0x1b8)
    virtual void PostAttachUpdate();                                                                             // slot 56 (+0x1c0)
    virtual void OnVisible(NiCullingProcess& arCuller);                                                          // slot 57 (+0x1c8)

    NiNode* m_pkParent;                                   // 0x28
    NiTransform m_kLocal;                                 // 0x30
    NiTransform m_kWorld;                                 // 0x70
    NiBound m_kWorldBound;                                // 0xb0
    NiTransform m_kPreviousWorld;                         // 0xc0
    NiPointer<NiCollisionObject> m_spCollisionObject;     // 0x100
    // m_uFlags is NiTFlags<unsigned __int64, NiAVObject> in PC_PDB_2019. It is the plain uint64_t it has always been
    // here, because NiTFlags is not written yet; the width and the offset are the same either way.
    uint64_t m_uFlags;                                    // 0x108
    uintptr_t uiUserData;                                 // 0x110
    float fFadeAmount;                                    // 0x118
    unsigned char eMultType;                              // 0x11c
    unsigned char cMeshLODFadingLevel;                    // 0x11d
    unsigned char ucCurrentMeshLODLevel;                  // 0x11e
    unsigned char ucPreviousMeshLODLevel;                 // 0x11f

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiAVObject *, NiCloningProcess &);
    const NiNode *GetParent() const;
    NiNode *GetParent();
    void SetRotate(const NiQuaternion &);
    void SetRotate(float, float, float, float);
    void SetRotate(const NiMatrix3 &);
    const NiPoint3 &GetTranslate() const;
    void SetLocalTransform(const NiTransform &);
    void Update(NiUpdateData &);
    void UpdateSelected(NiUpdateData &);
    void SetTranslate(float, float, float);
    void SetTranslate(const NiPoint3 &);
    void GetRotate(NiQuaternion &) const;
    void GetRotate(float &, float &, float &, float &) const;
    const NiMatrix3 &GetRotate() const;
    void SetScale(float);
    float GetScale() const;
    const NiPoint3 &GetWorldTranslate() const;
    const NiMatrix3 &GetWorldRotate() const;
    float GetWorldScale() const;
    const NiBound &GetWorldBound() const;
    bool GetAppCulled() const;
    bool GetSelectiveUpdate() const;
    void SetSelectiveUpdate(bool);
    bool GetSelectiveUpdateTransforms() const;
    void SetSelectiveUpdateTransforms(bool);
    void SetSelectiveUpdateRigid(bool);
    void SetFixedBound(bool);
    void SetAlwaysDraw(bool);
    void SetNotVisible(bool);
    void SetPreProcessedNode(bool);
    float QFadeAmount() const;
    bool GetWorldBoundChange();
    void SetWorldBoundChange(bool);
    bool QNoDismember() const;
    bool QNoDismemberValidity() const;
    bool QTopFadeNode() const;
    void SetTopFadeNode(bool);
    BSFadeNode *IsTopFadeNode();
    void SetDisplayObject(bool);
    bool GetDisplayObject() const;
    void SetCollisionObject(NiCollisionObject *);
    NiCollisionObject *GetCollisionObject() const;
    void SetWorldRotate(const NiMatrix3 &);
    void CopyTransforms(const NiAVObject *);
    void AttachParent(NiNode *);
    void DetachFromScenegraph();
    void Cull(NiCullingProcess &);
    bool QScenegraphChange() const;
    void SetScenegraphChange();
    const NiTransform &GetWorldTransform() const;
    unsigned __int64 QFlags() const;
    void SetFlags(unsigned __int64);
    void SetMaterialsApplied(bool);
    void DetachParent();
    void SetBit(bool, unsigned __int64);
    bool GetBit(unsigned __int64) const;
    bool HasTransformController() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UpdateObjectControllers(NiUpdateData &);
    float GetWorldBoundRadius();
    bool GetSelectiveUpdateTransformsOverride() const;
    bool QAlwaysDraw() const;
    bool GetTransIsIdentity() const;
    bool GetNoDecals() const;
    bool QIsMeshLOD() const;
    bool QPreProcessedNode() const;
    bool QInInstanceGroup() const;
    void SetAccumulated(bool);
    void SetHasPropController(bool);
    bool QNoAnimSyncX() const;
    bool QNoAnimSyncY() const;
    bool QNoAnimSyncZ() const;
    bool QNoAnimSyncS() const;
    void SetNoOcclusion(bool);
    void SetWorldScale(float);
    int IsVisualObjectI() const;
    const NiTransform &GetLocalTransform() const;
};

// Layout verification (14 PC_PDB_2019 sizeof/offsetof static_asserts; offsetof comes from f4_common.h)
static_assert(sizeof(NiAVObject) == 0x120, "sizeof(NiAVObject)");
static_assert(offsetof(NiAVObject, m_pkParent) == 0x28, "offsetof(NiAVObject, m_pkParent)");
static_assert(offsetof(NiAVObject, m_kLocal) == 0x30, "offsetof(NiAVObject, m_kLocal)");
static_assert(offsetof(NiAVObject, m_kWorld) == 0x70, "offsetof(NiAVObject, m_kWorld)");
static_assert(offsetof(NiAVObject, m_kWorldBound) == 0xb0, "offsetof(NiAVObject, m_kWorldBound)");
static_assert(offsetof(NiAVObject, m_kPreviousWorld) == 0xc0, "offsetof(NiAVObject, m_kPreviousWorld)");
static_assert(offsetof(NiAVObject, m_spCollisionObject) == 0x100, "offsetof(NiAVObject, m_spCollisionObject)");
static_assert(offsetof(NiAVObject, m_uFlags) == 0x108, "offsetof(NiAVObject, m_uFlags)");
static_assert(offsetof(NiAVObject, uiUserData) == 0x110, "offsetof(NiAVObject, uiUserData)");
static_assert(offsetof(NiAVObject, fFadeAmount) == 0x118, "offsetof(NiAVObject, fFadeAmount)");
static_assert(offsetof(NiAVObject, eMultType) == 0x11c, "offsetof(NiAVObject, eMultType)");
static_assert(offsetof(NiAVObject, cMeshLODFadingLevel) == 0x11d, "offsetof(NiAVObject, cMeshLODFadingLevel)");
static_assert(offsetof(NiAVObject, ucCurrentMeshLODLevel) == 0x11e, "offsetof(NiAVObject, ucCurrentMeshLODLevel)");
static_assert(offsetof(NiAVObject, ucPreviousMeshLODLevel) == 0x11f, "offsetof(NiAVObject, ucPreviousMeshLODLevel)");
