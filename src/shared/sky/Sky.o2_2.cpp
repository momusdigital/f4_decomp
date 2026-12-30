// Functions of shared/sky/Sky in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "shared/ReferenceEffectController.h"
#include "NiObjectNET.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiAlphaProperty.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiCullingProcess.h"
#include "types/NiGeometry.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticles.h"
#include "types/NiRTTI.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/NiUpdateData.h"
#include "types/bhkNPCollisionObject.h"
#include "types/ReferenceEffect.h"
#include "types/SkyEffectController.h"
#include "types/Atmosphere.h"
#include "types/Stars.h"
#include "types/Sun.h"
#include "types/Clouds.h"

// @f4 0x14064c710  shared/sky/Sky.cpp:299
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Sky_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

template<class T> class NiPointer;
class BSMultiBoundNode;
class NiAVObject;
class NiLight;
class NiNode;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData & arData);
    virtual void PerformOp(PerformOpFunc & arOperation);
    virtual void AttachProperty(NiAlphaProperty *);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject * GetObjectByName(BSFixedString const & kName);
    virtual void SetSelectiveUpdateFlags(bool & bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool & bRigid);
    virtual void UpdateDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData * apData);
    virtual void UpdateTransformAndBounds(NiUpdateData & arData);
    virtual void UpdateTransforms(NiUpdateData & arData);
    virtual void PreAttachUpdate(NiNode * pEventualParent, NiUpdateData & arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &);
    NiNode* pParent;
};
class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject * pkChild, bool bFirstAvail);
    virtual void InsertChildAt(unsigned int i, NiAVObject * pkChild);
    virtual void DetachChild(NiAVObject * pkChild);
    virtual void DetachChild(NiAVObject * pkChild, NiPointer<NiAVObject> & aspAVObject);
};
class BSMultiBoundNode : public NiNode {};
class NiTexture;
template<class T> class NiPointer {
public:
    T* ptr;
    void Clear() {
        T* previous = ptr;
        if (previous) {
            ptr = 0;
            previous->DecRefCount();
        }
    }
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
};
namespace BSResource { struct EntryBase; }
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_NiNode(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x88700];
    struct {
        ReleaseQueue Buckets[512];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 511;
            BSResource_EntryQueue_Push_NiNode(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* BSTSingletonSDMBase_pinstanceS_BSModelDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

struct ModelHandle {
    BSResource::EntryBase* entry;
    ~ModelHandle() {
        if (entry) {
            BSResource::EntryBase* released = entry;
            ReleaseState* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                db->ReleaseQueueData.Push(released, 511);
        }
    }
};
template<class T, class A = BSTArrayHeapAllocator>
struct BSTArray : A, BSTArrayBase {
    ~BSTArray();
};

class Moon { public: virtual ~Moon(); };
class Precipitation { public: virtual ~Precipitation(); };

class Sky {
    virtual ~Sky() throw();
public:
    struct SkyStaticRefData;
private:
    NiPointer<BSMultiBoundNode> spRoot;
    NiPointer<NiNode> spMoonsRoot, spAuroraRoot;
    ModelHandle hAurora3d;
    char weatherState[0x70 - 0x28];
    Atmosphere* pAtmosphere;
    Stars* pStars;
    Sun* pSun;
    Clouds* pClouds;
    Moon* pMasser;
    Moon* pSecunda;
    Precipitation* pPrecip;
    char lightingState[0x420 - 0xa8];
    NiPointer<ReferenceEffect> spCurrentReferenceEffect, spLastReferenceEffect;
    SkyEffectController EffectController;
    BSTArray<NiPointer<NiTexture> > StoredCloudTexturesA, StoredWorldMapCloudTexturesA;
    BSTArray<SkyStaticRefData> SkyStaticRefDataA;

public:
    void ClearReferenceEffects();
    void ClearSavedWeatherState();
    void ClearWorldMapSkyTextures();
    void ClearSounds(bool abDestruct);
};

template<>
inline BSTArray<Sky::SkyStaticRefData>::~BSTArray() {
    if (data) {
        Deallocate();
        size = 0;
    }
}

// src: PC_PDB_2019 0x14064c710
Sky::~Sky() throw() {
    delete pAtmosphere;
    delete pStars;
    delete pClouds;
    delete pSun;
    delete pMasser;
    delete pSecunda;
    delete pPrecip;
    spMoonsRoot.Clear();
    spAuroraRoot.Clear();
    if (spRoot.ptr && spRoot.ptr->pParent)
        spRoot.ptr->pParent->DetachChild(spRoot.ptr);
    spRoot.Clear();
    ClearReferenceEffects();
    ClearSavedWeatherState();
    ClearWorldMapSkyTextures();
    ClearSounds(true);
}
}   // namespace ns_Sky_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
