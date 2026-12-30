// Functions of bsmain/BSSceneGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiBound.h"
#include "NiTransform.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "NiObjectNET.h"
#include "shared/NiTFlags.h"
#include "shared/NiTObjectArray.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSLines.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiAlphaProperty.h"
#include "types/NiCollisionObject.h"
#include "types/BSCullingProcess.h"
#include "types/NiVisibleArray.h"
#include "types/NiGeometry.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCullingProcess.h"
#include "types/BSSceneGraph.h"
#include "types/MemoryManager.h"

// @f4 0x141cde650  bsmain/BSSceneGraph.cpp:100
namespace ns_BSSceneGraph_dtor {
struct BSSceneGraph;
struct NiCamera;
struct BSCullingProcess;

struct BSSceneGraph
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    NiCamera* spCamera; // +0x140
    NiVisibleArray* pVisArray; // +0x148
    BSCullingProcess* pCuller; // +0x150
};

struct NiCamera
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct BSCullingProcess
{
    virtual void GetRTTI();
    virtual void vf1();
    virtual void vf2();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void* vf24(int);
};



extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSSceneGraph_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiFree_NiMemoryDefines(void*);
void NiNode_dtor(void*);

void BSSceneGraph_dtor(BSSceneGraph* apArg1)
{
    apArg1->m0 = BSSceneGraph_vftable;
    if (apArg1->spCamera != 0)
    {
        NiCamera* value = apArg1->spCamera;
        apArg1->spCamera = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apArg1->pCuller != 0)
    {
        apArg1->pCuller->vf24(1);
    }
    void* value8 = apArg1->pVisArray;
    if (apArg1->pVisArray != 0)
    {
        void* value4 = apArg1->pVisArray;
        NiFree_NiMemoryDefines(apArg1->pVisArray->m_ppkArray);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value4, 0);
        value8 = value4;
    }
    if (apArg1->spCamera != 0)
    {
        NiCamera* value9 = apArg1->spCamera;
        if (_InterlockedDecrement((long*)&apArg1->spCamera->m_uiRefCount) == 0)
        {
            value9->DeleteThis();
        }
    }
    NiNode_dtor(apArg1);
}
}   // namespace ns_BSSceneGraph_dtor

// @f4 0x141cde720  bsmain/BSSceneGraph.cpp:116
namespace ns_BSSceneGraph_SetCameraScene {
class NiRTTI; class NiNode; class NiSwitchNode; class NiTriStrips; class NiTriBasedGeom; class NiTriShape; class NiParticles;
class NiParticleSystem; class NiLight; class bhkNiCollisionObject; class bhkBlendCollisionObject;
class bhkRigidBody; class bhkLimitedHingeConstraint; class bhkNPCollisionObject; class NiStream; class NiObjectGroup; class NiTimeController; class PerformOpFunc; class NiCamera;
class NiUpdateData;
template<class T> struct NiPointer { T* m_pObject; };
class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);
    void Update(NiUpdateData& data);
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned long long,NiAVObject> m_uFlags;
    unsigned long long uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};
class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject*, bool);
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};
class NiCamera : public NiAVObject {};
class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};
class NiVisibleArray; class BSSceneGraph : public NiNode {
public:
    void SetCameraScene();
    NiPointer<NiCamera> spCamera;
    NiVisibleArray* pVisArray;
    BSCullingProcess* pCuller;
    bool bMenuSceneGraph;
    float fCurrentFOV;
};
// src: PC_PDB_2019 0x141cde720
void BSSceneGraph::SetCameraScene()
{
    NiCamera* camera = spCamera.m_pObject;
    if (camera->m_pkParent != (m_kChildren.m_usSize == 0 ? 0 : m_kChildren.m_pBase[0].m_pObject)) {
        static_cast<NiNode*>(m_kChildren.m_usSize == 0 ? 0 : m_kChildren.m_pBase[0].m_pObject)->AttachChild(camera, true);
        NiUpdateData UpdateData;
        spCamera.m_pObject->Update(UpdateData);
    }
}
}   // namespace ns_BSSceneGraph_SetCameraScene

// @f4 0x141cde7b0  bsmain/BSSceneGraph.cpp:137
extern float real_46a00000;
extern float BSSceneGraph_fNoLODFarDistanceMax_uValue_str;
extern float BSSceneGraph_fNoLODFarDistanceMin_uValue_str;
extern float BSSceneGraph_fNoLODFarDistancePct_uValue_str;


float BSSceneGraph_GetFarDistance(BSSceneGraph* object)
{
    if (object->bMenuSceneGraph != 0)
        return real_46a00000;

    return (BSSceneGraph_fNoLODFarDistanceMax_uValue_str - BSSceneGraph_fNoLODFarDistanceMin_uValue_str) * BSSceneGraph_fNoLODFarDistancePct_uValue_str + BSSceneGraph_fNoLODFarDistanceMin_uValue_str;
}

// @f4 0x141cde7f0  bsmain/BSSceneGraph.cpp:156
extern float BSSceneGraph_fNearDistance_uValue_str;

float BSSceneGraph_GetNearDistance()
{
    return BSSceneGraph_fNearDistance_uValue_str;
}

// @f4 0x141cde9b0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSSceneGraph_dtor(void*, int);

void* BSSceneGraph_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSceneGraph_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x141cdea10
namespace ns_NiVisibleArray_scalar_deleting_dtor {


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiFree_NiMemoryDefines(void* storage);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

NiVisibleArray* NiVisibleArray_scalar_deleting_dtor(NiVisibleArray* owner, uint32_t deleteFlags)
{
    NiFree_NiMemoryDefines(owner->m_ppkArray);
    if (deleteFlags & 1)
        ReleaseMemory(owner);
    return owner;
}
}   // namespace ns_NiVisibleArray_scalar_deleting_dtor

// @f4 0x141cdea70  bsmain/BSSceneGraph.h:52
namespace ns_BSSceneGraph_GetRTTI {
class NiRTTI;
class BSSceneGraph;
extern const NiRTTI BSSceneGraph_ms_RTTI;

// src: RTTI identifies the receiver of BSSceneGraph_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSSceneGraph_GetRTTI(const BSSceneGraph*)
{
    return &BSSceneGraph_ms_RTTI;
}
}   // namespace ns_BSSceneGraph_GetRTTI

// @f4 0x142af5260  bsmain/BSSceneGraph.cpp:38
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSSceneGraph_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSSceneGraph type by name.  src: STRING "BSSceneGraph"
void init_BSSceneGraph_ms_RTTI()
{
    NiRTTI_ctor(&BSSceneGraph_ms_RTTI, "BSSceneGraph", &NiNode_ms_RTTI);
}

// @f4 0x142bfe7e0
namespace ns_atexit_BSSceneGraph_fDefault1stPersonFOV {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSSceneGraph_fDefault1stPersonFOV;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDefault1stPersonFOV:Display" (the key of the setting at BSSceneGraph_fDefault1stPersonFOV)
void DestroyINISetting_fDefault1stPersonFOV_Display()
{
	BSSceneGraph_fDefault1stPersonFOV = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSSceneGraph_fDefault1stPersonFOV));
	Setting_dtor(&BSSceneGraph_fDefault1stPersonFOV);
}
}   // namespace ns_atexit_BSSceneGraph_fDefault1stPersonFOV

// @f4 0x142bfe820


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSSceneGraph_fDefaultWorldFOV;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDefaultWorldFOV:Display" (the key of the setting at BSSceneGraph_fDefaultWorldFOV)
void DestroyINISetting_fDefaultWorldFOV_Display()
{
	BSSceneGraph_fDefaultWorldFOV = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSSceneGraph_fDefaultWorldFOV));
	Setting_dtor(&BSSceneGraph_fDefaultWorldFOV);
}

// @f4 0x142bfe860
namespace ns_atexit_BSSceneGraph_fNear1stPersonDistance {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSSceneGraph_fNear1stPersonDistance;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fNear1stPersonDistance:Display" (the key of the setting at BSSceneGraph_fNear1stPersonDistance)
void DestroyINISetting_fNear1stPersonDistance_Display()
{
	BSSceneGraph_fNear1stPersonDistance = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSSceneGraph_fNear1stPersonDistance));
	Setting_dtor(&BSSceneGraph_fNear1stPersonDistance);
}
}   // namespace ns_atexit_BSSceneGraph_fNear1stPersonDistance

// @f4 0x142bfe8a0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSSceneGraph_fNearDistance;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fNearDistance:Display" (the key of the setting at BSSceneGraph_fNearDistance)
void DestroyINISetting_fNearDistance_Display()
{
	BSSceneGraph_fNearDistance = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSSceneGraph_fNearDistance));
	Setting_dtor(&BSSceneGraph_fNearDistance);
}

// @f4 0x142bfe8e0
namespace ns_atexit_BSSceneGraph_fNoLODFarDistanceMax {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSSceneGraph_fNoLODFarDistanceMax;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fNoLODFarDistanceMax:Display" (the key of the setting at BSSceneGraph_fNoLODFarDistanceMax)
void DestroyINISetting_fNoLODFarDistanceMax_Display()
{
	BSSceneGraph_fNoLODFarDistanceMax = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSSceneGraph_fNoLODFarDistanceMax));
	Setting_dtor(&BSSceneGraph_fNoLODFarDistanceMax);
}
}   // namespace ns_atexit_BSSceneGraph_fNoLODFarDistanceMax

// @f4 0x142bfe920


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSSceneGraph_fNoLODFarDistanceMin;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fNoLODFarDistanceMin:Display" (the key of the setting at BSSceneGraph_fNoLODFarDistanceMin)
void DestroyINISetting_fNoLODFarDistanceMin_Display()
{
	BSSceneGraph_fNoLODFarDistanceMin = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSSceneGraph_fNoLODFarDistanceMin));
	Setting_dtor(&BSSceneGraph_fNoLODFarDistanceMin);
}

// @f4 0x142bfe960
namespace ns_atexit_BSSceneGraph_fNoLODFarDistancePct {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSSceneGraph_fNoLODFarDistancePct;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fNoLODFarDistancePct:Display" (the key of the setting at BSSceneGraph_fNoLODFarDistancePct)
void DestroyINISetting_fNoLODFarDistancePct_Display()
{
	BSSceneGraph_fNoLODFarDistancePct = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSSceneGraph_fNoLODFarDistancePct));
	Setting_dtor(&BSSceneGraph_fNoLODFarDistancePct);
}
}   // namespace ns_atexit_BSSceneGraph_fNoLODFarDistancePct
