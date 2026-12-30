#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BGSBodyPartData.h"
#include "enums/BGSBodyPartDefs.h"
class TBO_InstanceData;
class TESRace;
class ExtraDataList;
class BGSTextureSet;
namespace BGSBodyPartDefs {
}
class NiAVObject;
class NiNode;
class NiObject : public NiRefObject {
public:
    virtual void *GetRTTI();
    virtual void Reserved();
    virtual NiNode *AsNode();
};
class NiAVObject : public NiObject {
public:
    BSFixedString m_kName;
};
class NiNode : public NiAVObject {};
class BSShaderTextureSet : public NiObject {};
struct SceneMethods {
    void *methods[45];
    void (*setAppCulled)(NiAVObject *, bool);
};
struct DismemberedLimb {
    struct Entries : BSTArrayHeapAllocator, BSTArrayBase {
    } ObjectArray;
    BSFixedString DismemberRoot;
    float fOffset;
    unsigned char cLimb;
    bool bLimbExploded;
};
class ExtraDismemberedLimbs {
public:
    char header[0x18];
    unsigned short sLimbs, AppliedTo3D;
    bool bEaten;
    struct : BSTArrayHeapAllocator, BSTArrayBase {
    } DismemberedLimbs;
    bool GetExplodedTorso();
};
class BGSArtObject;
struct PART_DATA {
    char debris[0x4c];
    NiPoint3 kGoreTranslate, kGoreRotate;
    void *impactDataSets[3];
    ActorValueInfo *pActorValue;
    BGSArtObject* pArtObject;
    float fExplosionSpecialDebrisScale;
    unsigned char cFlags, cType;
    unsigned char chancesAndCounts[10];
    unsigned char cGeometrySegmentIndex;
};
class BGSBodyPart {
public:
    BSFixedString NodeName;
    char namesAndReactionData[0x78];
    PART_DATA Data;
    float GetCutRadius() const {
        if (Data.kGoreTranslate.z == 0)
            return 3.0f;
        return Data.kGoreTranslate.z;
    }
    float GetTessellation() const {
        if (Data.kGoreRotate.z > 0.0f)
            return Data.kGoreRotate.z;
        return 16.0f;
    }
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
// The handle factory writes its result through a hidden first argument.
class ActorHandle : public BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> {
public:
    ActorHandle() {}
    explicit ActorHandle(unsigned bits) { iBits = bits; }
    ActorHandle(const ActorHandle &o) { iBits = o.iBits; }
};
struct ActorMethods {
    void *entries[140];
    NiAVObject *(*get3D)(const Actor *);
};
extern ActorHandle BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Actor *);
extern BGSBodyPartData *Actor_GetBodyPartData(const Actor *);
// GetActorHandle receives the actor first and constructs its return value in the second argument.
extern ActorHandle &Actor_GetActorHandle(Actor *, ActorHandle &);
static inline ActorHandle CreateHandle(Actor *actor) {
    if ((actor->m_uiRefCount & 0x3ff) == 0)
        return ActorHandle(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(actor);
}
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance {
public:
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    BGSObjectInstance &operator=(const BGSObjectInstance &);
    ~BGSObjectInstance() {
        TBO_InstanceData *pData = spInstanceData;
        if (pData && !_InterlockedDecrement(reinterpret_cast<long *>(&pData->uiRefCount)))
            delete pData;
    }
};

// The queue destructor identifies this specialization of the 32-entry limb arena.
class ChunkQueue : private BSTObjectArenaScrapAllocBase {
public:
    struct Page {
        int entries[32];
        Page *next;
    };
    Page *head;
    Page **next;
    Page *tail;
    Page *freePages;
    int *endPos;
    int *beginPos;
    unsigned size;
    ChunkQueue() : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0), size(0) {}
    ~ChunkQueue();
    struct Iterator {
        int *value;
        Page *page;
        Iterator(int *apValue, Page *apPage) : value(apValue), page(apPage) {}
        void advance() {
            if (++value >= page->entries + 32) {
                page = page->next;
                if (page)
                    value = page->entries;
            }
        }
    };
    Iterator end() const {
        int *current = endPos;
        if (tail && current >= tail->entries + 32 && tail->next)
            current = tail->next->entries;
        return Iterator(current, 0);
    }
    Iterator begin() const { return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head); }
    __forceinline bool Contains(int aeLimb) const {
        Iterator it = begin();
        Iterator last = end();
        for (; it.value != last.value; it.advance())
            if (*it.value == aeLimb)
                return true;
        return false;
    }
};

struct DISMEMBERMENT_CREATION_DATA {
    NiTransform ReferencePose;
    ActorHandle hActor;
    NiPointer<NiNode> spModelRoot, spDismemberBone;
    NiPointer<BSShaderTextureSet> spDismemberTexSet, spMeatCollarTexSet;
    BGSObjectInstance DismemberObject;
    const ActorValueInfo *pDismemberLocation;
    float fCutOffset, fCutRadius, fTessellationFactor;
    int eLimb, eDismemberCause;
    unsigned uiSeg;
    bool bAlreadyDismembered, bBodyBloodSpray, bSpawnEffects, bExplode, bBloodyMess, bModelSwapDismemberment,
        bNoBodyStump, bFindFirstValidChildBone;
    DISMEMBERMENT_CREATION_DATA();
    ~DISMEMBERMENT_CREATION_DATA();
};
extern Actor *pPlayer_2;
class BGSDismembermentManager {
public:
    // The handle returned by the getter is passed directly by address.
    void GatherQueuedBodyPartsForDismemberment(const ActorHandle &, ChunkQueue &);
    void QueueDismemberment(const DISMEMBERMENT_CREATION_DATA &);
};
extern BGSDismembermentManager *BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
extern ExtraDismemberedLimbs *ExtraDataList_GetDismembermentExtra(ExtraDataList *);
extern BGSBodyPart *BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(const BGSBodyPartData *, BGSBodyPartDefs::LIMB_ENUM);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool, bool);
extern bool BSDismember_GetReferencePoseForBone_Actor(Actor *, const BSFixedString &, NiTransform &);
extern void BSDismember_CalculateBoneOriginOffset_BSDismemberUtils(Actor *);
extern NiAVObject *TESObjectREFR_Get3D(const TESObjectREFR *);
extern const BGSTextureSet *TESRace_GetMeatCapTextureSet(const TESRace *, BGSBodyPartDefs::LIMB_ENUM);
extern const BGSTextureSet *TESRace_GetMeatCollarTextureSet(const TESRace *, BGSBodyPartDefs::LIMB_ENUM);
// Each texture getter returns a const set passed unchanged to the factory.
extern BSShaderTextureSet *BGSTextureSet_CreateShaderTextureSet(const BGSTextureSet *);

// Actor has no declaration for this method in the shared layout. Its only input is the actor in the first register.
// src: PC_PDB_2019 0x140d9d510
void RestoreDismembermentData(Actor *actor) {
    ActorMethods *const *methods = reinterpret_cast<ActorMethods *const *>(actor);
    if (actor == pPlayer_2 || !(*methods)->get3D(actor))
        return;
    ExtraDismemberedLimbs *extra = ExtraDataList_GetDismembermentExtra(actor->spExtraList.pPtr);
    BGSBodyPartData *parts = Actor_GetBodyPartData(actor);
    if (!extra || !parts)
        return;
    bool explodedTorso = extra->GetExplodedTorso();
    for (unsigned i = 0; i < extra->DismemberedLimbs.size; ++i) {
        DismemberedLimb *limb = static_cast<DismemberedLimb **>(extra->DismemberedLimbs.data)[i];
        BGSBodyPartDefs::LIMB_ENUM type = static_cast<BGSBodyPartDefs::LIMB_ENUM>(limb->cLimb);
        BGSBodyPart *part = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(parts, type);
        NiAVObject *root = (*methods)->get3D(actor);
        NiAVObject *bone = BSUtilities_GetObjectByName(root, limb->DismemberRoot, true, true);
        if (!bone || !bone->AsNode() || (extra->AppliedTo3D & (1u << type)))
            continue;
        (*reinterpret_cast<SceneMethods **>(bone))->setAppCulled(bone, false);
        NiTransform referencePoseTransform;
        referencePoseTransform.m_fScale = 1.0f;
        BSDismember_GetReferencePoseForBone_Actor(actor, bone->m_kName, referencePoseTransform);
        BSDismember_CalculateBoneOriginOffset_BSDismemberUtils(actor);
        ChunkQueue queuedBodyParts;
        BGSDismembermentManager *manager = BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
        ActorHandle handle;
        manager->GatherQueuedBodyPartsForDismemberment(Actor_GetActorHandle(actor, handle), queuedBodyParts);
        if (part && !queuedBodyParts.Contains(part->Data.cType)) {
            DISMEMBERMENT_CREATION_DATA data;
            data.spModelRoot = static_cast<NiNode *>(TESObjectREFR_Get3D(actor));
            data.spDismemberBone = static_cast<NiNode *>(bone);

            data.fCutOffset = limb->fOffset;
            data.pDismemberLocation = part->Data.pActorValue;
            data.bNoBodyStump = explodedTorso;
            data.eLimb = type;
            for (int n = 0; n < 3; ++n) {
                const NiPoint4 &from = referencePoseTransform.m_Rotate.m_pEntry[n];
                NiPoint4 &to = data.ReferencePose.m_Rotate.m_pEntry[n];
                to.v.x = from.v.x;
                to.v.y = from.v.y;
                to.v.z = from.v.z;
                to.v.w = from.v.w;
            }
            data.ReferencePose.m_Translate = referencePoseTransform.m_Translate;
            data.ReferencePose.m_fScale = referencePoseTransform.m_fScale;
            data.bBodyBloodSpray = false;
            data.bSpawnEffects = false;
            data.bBloodyMess = false;
            data.bExplode = limb->bLimbExploded;
            data.bAlreadyDismembered = true;
            data.bModelSwapDismemberment = ((part->Data.cFlags & 0x10) != 0) || part->Data.cType == 0;
            {
                BGSObjectInstance object(0, 0);
                data.DismemberObject = object;
            }
            data.eDismemberCause = BGSBodyPartDefs::CAUSE_OF_DEATH_NONE;
            data.hActor = CreateHandle(actor);
            data.fCutRadius = part->GetCutRadius();
            data.uiSeg = part->Data.cGeometrySegmentIndex;
            const BGSTextureSet *cap =
                TESRace_GetMeatCapTextureSet(actor->pRace, static_cast<BGSBodyPartDefs::LIMB_ENUM>(part->Data.cType));
            data.spDismemberTexSet = cap ? BGSTextureSet_CreateShaderTextureSet(cap) : 0;
            const BGSTextureSet *collar =
                TESRace_GetMeatCollarTextureSet(actor->pRace, static_cast<BGSBodyPartDefs::LIMB_ENUM>(part->Data.cType));
            data.spMeatCollarTexSet = collar ? BGSTextureSet_CreateShaderTextureSet(collar) : 0;
            data.fTessellationFactor = part->GetTessellation();
            if (data.fTessellationFactor > 32.0f)
                data.fTessellationFactor = 32.0f;
            else if (data.fTessellationFactor < 1.0f)
                data.fTessellationFactor = 1.0f;
            BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager->QueueDismemberment(data);
        }
    }
}
