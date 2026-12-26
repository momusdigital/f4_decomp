// src/f4staging/f4blk_1402b0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1402b0280
namespace f4m_1402b0280 {
// src: PC_PDB_2019 0x1402b0280

class NiExtraData;
class NiNode;
class BGSBodyPart;
class HandleManager;

class NiRefObjectT {
public:
    virtual ~NiRefObjectT();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;
};

class NiAVObject : public NiRefObjectT {
public:
    virtual void V002();
    virtual void V003();
    virtual NiNode* IsNode();
};

class NiObjectNET {
public:
    bool RemoveExtraData(const BSFixedString& arName);
    bool AddExtraData(NiExtraData* apExtraData);
};

class NiNode : public NiObjectNET {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BGSBodyPartDefs {
enum LIMB_ENUM { };
enum CAUSE_OF_DEATH { };
}

class BGSObjectInstance {
public:
    void* pObject;
    void* pInstanceData;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESFormT {
public:
    virtual ~TESFormT();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V00a();
    virtual void V00b();
    virtual void V00c();
    virtual void V00d();
    virtual void V00e();
    virtual void V00f();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V01a();
    virtual void V01b();
    virtual void V01c();
    virtual void V01d();
    virtual void V01e();
    virtual void V01f();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V02a();
    virtual void V02b();
    virtual void V02c();
    virtual void V02d();
    virtual void V02e();
    virtual void V02f();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V03a();
    virtual void V03b();
    virtual void V03c();
    virtual void V03d();
    virtual void V03e();
    virtual void V03f();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V04a();
    virtual void V04b();
    virtual void V04c();
    virtual void V04d();
    virtual void V04e();
    virtual void V04f();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V05a();
    virtual void V05b();
    virtual void V05c();
    virtual void V05d();
    virtual void V05e();
    virtual void V05f();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V06a();
    virtual void V06b();
    virtual void V06c();
    virtual void V06d();
    virtual void V06e();
    virtual void V06f();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V07a();
    virtual void V07b();
    virtual void V07c();
    virtual void V07d();
    virtual void V07e();
    virtual void V07f();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V08a();
    virtual NiAVObject* Get3D(bool abBackground) const;

    unsigned char pad08[0x12];
    unsigned char cFormType;   // 0x1a
    unsigned char pad1b[5];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;
};

class TESObjectREFR : public TESFormT, public BSHandleRefObject {
public:
    void SetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb, const BGSObjectInstance& arObject, BGSBodyPartDefs::CAUSE_OF_DEATH aeCause, BGSBodyPartDefs::LIMB_ENUM aeLimb2, bool abExplode, const BSFixedString& arBoneName, float afCutOffset);
    void SetDismembermentAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM aeLimb);
    void UpdateReference3DStencilRef();
    static bool AddAddonNodes(NiNode* apNode);
    static bool AddMasterParticleAddonNodes(NiNode* apNode, bool abFlag);
};

class Actor : public TESObjectREFR {
public:
    BGSBodyPartData* GetBodyPartData() const;
    void ProcessNonLethalDismemberment(BGSBodyPart* apBodyPart);
};

template <int A, int B> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class H> class BSPointerHandle : public H {
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abA, bool abB);
};

class NiTransform {
public:
    float m[16];
};

class NiAVObjectNamed {
public:
    unsigned char pad00[0x10];
    BSFixedString m_kName;   // 0x10
};

struct DISMEMBERMENT_CREATION_DATA {
    NiTransform ReferencePose;                                           // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;       // 0x40
    NiPointer<NiNode> spModelRoot;                                       // 0x48
    NiPointer<NiAVObjectNamed> spDismemberBone;                          // 0x50
    void* spDismemberTexSet;                                             // 0x58
    void* spMeatCollarTexSet;                                            // 0x60
    BGSObjectInstance DismemberObject;                                   // 0x68
    const void* pDismemberLocation;                                      // 0x78
    float fCutOffset;                                                    // 0x80
    float fCutRadius;                                                    // 0x84
    float fTessellationFactor;                                           // 0x88
    BGSBodyPartDefs::LIMB_ENUM eLimb;                                    // 0x8c
    BGSBodyPartDefs::CAUSE_OF_DEATH eDismemberCause;                     // 0x90
    unsigned int uiSeg;                                                  // 0x94
    bool bAlreadyDismembered;                                            // 0x98
    bool bBodyBloodSpray;                                                // 0x99
    bool bSpawnEffects;                                                  // 0x9a
    bool bExplode;                                                       // 0x9b
    bool bBloodyMess;                                                    // 0x9c
    bool bModelSwapDismemberment;                                        // 0x9d
    bool bNoBodyStump;                                                   // 0x9e
    bool bFindFirstValidChildBone;                                       // 0x9f
};

class BSDismembermentLimbExtraData {
public:
    enum GEOMETRY_TYPE { };

    BSDismembermentLimbExtraData(int aiLimb, GEOMETRY_TYPE aeType);
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    unsigned char pad00[0x20];
};

extern BSFixedString DAT_1458d5010;
extern BSFixedString DAT_1458e2a00;

class BGSDismembermentManager {
public:
    void ProcessDismemberedLimb(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& arLimbreplacement, NiPointer<NiNode>& aspPrevLimbReplacement);

private:
    void HandleLimbReplacement(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& arLimbreplacement, NiPointer<NiNode>& aspPrevLimbReplacement);
};

void BGSDismembermentManager::HandleLimbReplacement(const DISMEMBERMENT_CREATION_DATA& arInput, NiPointer<NiNode>& arLimbreplacement, NiPointer<NiNode>& aspPrevLimbReplacement)
{
    NiPointer<Actor> spactorhandle;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arInput.hActor, spactorhandle);
    Actor* pActor = spactorhandle->cFormType == 0x41 ? spactorhandle.m_pObject : 0;
    NiAVObject* p3D = pActor->Get3D(false);
    if (arLimbreplacement) {
        NiAVObject* pObject = BSUtilities::GetObjectByName(p3D, DAT_1458d5010, true, true);
        if ((arInput.bExplode && arInput.eLimb == 0) || arLimbreplacement) {
            BGSBodyPartData* pBodyPartData = pActor->GetBodyPartData();
            pActor->ProcessNonLethalDismemberment(pBodyPartData ? pBodyPartData->GetBodyPart(arInput.eLimb) : 0);
            ProcessDismemberedLimb(arInput, arLimbreplacement, aspPrevLimbReplacement);
            if (arLimbreplacement) {
                BSDismembermentLimbExtraData* pExtraData = new BSDismembermentLimbExtraData(arInput.eLimb, (BSDismembermentLimbExtraData::GEOMETRY_TYPE)0);
                arLimbreplacement->RemoveExtraData(DAT_1458e2a00);
                arLimbreplacement->AddExtraData(reinterpret_cast<NiExtraData*>(pExtraData));
            }
            pActor->SetDismembered(arInput.eLimb, arInput.DismemberObject, arInput.eDismemberCause, arInput.eLimb, arInput.bExplode, arInput.spDismemberBone->m_kName, arInput.fCutOffset);
            pActor->SetDismembermentAppliedTo3D(arInput.eLimb);
            if (pObject) {
                NiNode* pNode = pObject->IsNode();
                if (pNode) {
                    TESObjectREFR::AddAddonNodes(pNode);
                    TESObjectREFR::AddMasterParticleAddonNodes(pNode, false);
                }
            }
            pActor->UpdateReference3DStencilRef();
        }
    }
}
}   // namespace f4m_1402b0280
