// Functions of gamebryo/corelibs/niparticle/NiParticleSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <cmath>
#include <math.h>
#include "NiTransform.h"
#include "NiBound.h"
#include "shared/NiTObjectArray.h"
#include "shared/NiColorA.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"

// @f4 0x141c57850  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:104
#pragma push_macro("NI_INFINITY")
namespace ns_NiParticleSystem_Do_UpdateSystem {
#define NI_INFINITY 3.402823466e+38F

// src: modding community (member-wise copy, as Gamebryo's NiPoint3)
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// src: modding community
struct NiBound {
    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual NiAVObject* IsNode();  // slot 6

    char pad08[0x28 - 0x08];
    NiAVObject* m_pkParent;      // 0x28
    char pad30[0x108 - 0x30];
    unsigned __int64 m_uFlags;   // 0x108
    char pad110[0x120 - 0x110];
    NiBound m_kWorldBound;       // 0x120
};

class NiPSysData {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetActiveVertexCount();
    virtual void GetActiveVertexCount();
    virtual void RemoveParticle();
    virtual void CalculateNormals();
    virtual void AddParticle();
    virtual void ResolveAddedParticles();  // slot 45

    char pad08[0x14 - 0x08];
    unsigned short m_usActiveVertices;  // 0x14
    char pad16[0x38 - 0x16];
    NiPoint3* m_pkVertex;   // 0x38
    NiColorA* m_pkColor;    // 0x40
};

class NiPSysModifier {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual bool Update(float fTime, NiPSysData* pkData, void* pkVertex, void* pkUnused, void* pkColor);  // slot 40

    char pad08[0x28 - 0x08];
    bool m_bActive;  // 0x28
};

template <class T>
struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
struct NiTPointerList {
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    char m_kAllocator;  // empty allocator
    unsigned int m_uiCount;
};

class NiParticles : public NiAVObject {
public:
    static void RecordParticleUpdate(unsigned int uiNumParticles);
};

// src: PC_PDB_2019 0x141c57850
class NiParticleSystem : public NiParticles {
public:
    virtual void Do_UpdateSystem(float fTime);

    char pad130[0x160 - 0x130];
    NiPSysData* m_spModelData;                       // 0x160
    char pad168[0x170 - 0x168];
    NiTPointerList<NiPSysModifier*> m_kModifierList;  // 0x170
    float fLODEmitScale;                              // 0x188
    float fLODLastEmitScale;
    float fLODSizeScale;
    float fEmitScale;
    float m_fLastTime;                                // 0x198
    bool m_bResetSystem;                              // 0x19c
    bool m_bDynamicBounds;
    bool m_bWorldSpace;

protected:
    void PerformSystemReset();
};

// src: PC_PDB_2019 0x141c57850
void NiParticleSystem::Do_UpdateSystem(float fTime)
{
    NiPSysData* pkData = m_spModelData;
    bool bWasEmpty = false;
    if (m_kWorldBound.m_iRadiusAsInt == 0) {
        bWasEmpty = true;
    }
    pkData->ResolveAddedParticles();

    if (m_bResetSystem || fTime < m_fLastTime) {
        PerformSystemReset();
        m_bResetSystem = false;
    }

    if (m_fLastTime == -NI_INFINITY) {
        m_fLastTime = fTime;
    }

    NiTListItem<NiPSysModifier*>* pkPos = m_kModifierList.m_pkHead;
    bool bContinue = true;
    m_kWorldBound.m_kCenter = NiPoint3_ZERO;
    m_kWorldBound.m_iRadiusAsInt = 0;

    void* pkVertex = pkData->m_pkVertex;
    void* pkColor = pkData->m_pkColor;
    while (pkPos && bContinue) {
        NiPSysModifier* const& pkModifier = pkPos->m_element;
        pkPos = pkPos->m_pkNext;
        bContinue = pkModifier->m_bActive ? pkModifier->Update(fTime, pkData, pkVertex, 0, pkColor) : true;
    }

    int iRadius = m_kWorldBound.m_iRadiusAsInt;
    m_fLastTime = fTime;

    if ((bWasEmpty && iRadius != 0) || (!bWasEmpty && iRadius == 0)) {
        for (NiAVObject* pkParent = m_pkParent; pkParent; pkParent = pkParent->m_pkParent) {
            if (pkParent->IsNode()) {
                pkParent->m_uFlags |= 0x42000000;
                break;
            }
        }
    }

    NiParticles::RecordParticleUpdate(pkData->m_usActiveVertices);
}
}   // namespace ns_NiParticleSystem_Do_UpdateSystem
#pragma pop_macro("NI_INFINITY")

// @f4 0x141c57fa0  gamebryo/corelibs/niparticle/NiParticleSystem.cpp:368
namespace ns_NiParticleSystem_FindMinBeginKeyTimeRecursive {
class NiNode;
struct NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};
extern const NiRTTI NiParticleSystem_ms_RTTI; // NiParticleSystem
extern const NiRTTI NiPSysModifierCtlr_ms_RTTI; // NiPSysModifierCtlr
class NiTimeController;


template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    bool IsKindOf(const NiRTTI* pkType) const
    {
        for (const NiRTTI* pkRTTI = GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI)
            if (pkRTTI == pkType)
                return true;
        return false;
    }
};

class NiObjectNET;

class NiTimeController : public NiObject
{
public:
    uint16_t m_usFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtraData;
};


class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};



class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};


class NiParticleSystem
{
protected:
    static void FindMinBeginKeyTimeRecursive(NiAVObject* pkObject, float& fMinTime);
};

// src: PC_PDB_2019 0x141c57fa0
void NiParticleSystem::FindMinBeginKeyTimeRecursive(NiAVObject* pkObject, float& fMinTime)
{
    if (!pkObject)
        return;

    if (pkObject->IsKindOf(&NiParticleSystem_ms_RTTI))
    {
        for (NiTimeController* pkCtlr = pkObject->m_spControllers.m_pObject; pkCtlr;
             pkCtlr = pkCtlr->m_spNext.m_pObject)
        {
            if (pkCtlr->IsKindOf(&NiPSysModifierCtlr_ms_RTTI) && pkCtlr->m_fLoKeyTime < fMinTime)
                fMinTime = pkCtlr->m_fLoKeyTime;
        }
    }
    else if (pkObject->IsNode())
    {
        NiNode* pkNode = static_cast<NiNode*>(pkObject);
        for (unsigned int i = 0; i < pkNode->m_kChildren.m_usSize; ++i)
        {
            NiAVObject* pkChild = pkNode->m_kChildren.m_pBase[i].m_pObject;
            if (pkChild)
                FindMinBeginKeyTimeRecursive(pkChild, fMinTime);
        }
    }
}
}   // namespace ns_NiParticleSystem_FindMinBeginKeyTimeRecursive

// @f4 0x142af23b0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiParticleSystem;

void init_ISQRT_ADDITIVE_CONSTANT_NiParticleSystem()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiParticleSystem = result;
}

// @f4 0x142af23d0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiParticleSystem;

void init_ISQRT_FACTOR_NiParticleSystem()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiParticleSystem = result;
}
