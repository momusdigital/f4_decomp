#define NIPOINT4_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "Actor.h"
#include "NiTransform.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSObjectInstanceExtra.h"
#include "enums/ENUM_LOD_MULT.h"

class NiAVObject;
class PlayerCharacter;
enum BIPED_OBJECT : int
{
    BIPED_OBJECT_QUIVER = 40
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct ReferenceSlots
{
    void* formAndSceneMethods[140];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};

extern void BSTScatterTableBase_dtor_NiObject_bool_256(void* self);
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void* self);
extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
struct CloneMap
{
    unsigned pad0;
    unsigned size;
    unsigned free;
    unsigned good;
    void* sentinel;
    void* allocator;
    void* entries;
    CloneMap() : size(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), entries(0) {}
    ~CloneMap() { BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this); }
};
struct ProcessedMap
{
    unsigned pad0;
    unsigned size;
    unsigned free;
    unsigned good;
    void* sentinel;
    void* allocator;
    void* entries;
    ProcessedMap() : size(0), free(0), good(0), sentinel(&BSTScatterTableKernel_deadbeef_NiObject_bool_256), entries(0) {}
    ~ProcessedMap() { BSTScatterTableBase_dtor_NiObject_bool_256(this); }
};
class NiCloningProcess
{
  public:
    void* pad;
    CloneMap cloneMap;
    void* pad2;
    ProcessedMap processMap;
    unsigned copyType;
    unsigned char appendChar;
    NiPoint3 scale;
    NiCloningProcess() : copyType(NiObjectNET_ms_eCopyType), appendChar(NiObjectNET_ms_cAppendCharacter)
    {
        scale.x = scale.y = scale.z = 1.0f;
    }
};

class BGSModelMaterialSwap;
class TESModel : public BaseFormComponent
{
  public:
    virtual const char* GetModel() const;
    virtual void SetModel(const char*);
    virtual BGSModelMaterialSwap* GetMaterialSwap();
};
class TBO_InstanceData : public BSIntrusiveRefCounted
{
  public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance
{
  public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data)
        {
            if (!data->DecRef())
                delete data;
        }
    }
};
static inline void SetTransform(NiTransform& dest, const NiTransform& src)
{
    for (unsigned i = 0; i < 3; ++i)
    {
        const NiPoint4& row = src.m_Rotate.m_pEntry[i];
        dest.m_Rotate.m_pEntry[i] = row;
    }
    dest.m_Translate.x = src.m_Translate.x;
    dest.m_Translate.y = src.m_Translate.y;
    dest.m_Translate.z = src.m_Translate.z;
    dest.m_fScale = src.m_fScale;
}
class NiNode;
class BSFadeNode;
class NiAVObject : public NiRefObject
{
  public:
    virtual void GetRTTI() const;
    virtual void* IsKindOf();
    virtual NiNode* AsNode();
    virtual void* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    char netFields[0x18];
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    char worldBounds[0x108 - 0x70];
    unsigned __int64 m_uFlags;
};
class NiNode : public NiAVObject
{
};
class BSFadeNode : public NiNode
{
};
struct NodeMethods
{
    void* nodeOps[58];
    void (*AttachChild)(NiNode*, NiAVObject*, bool);
};
struct HandleEntry
{
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T>
static __forceinline bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& handle,
                                          NiPointer<T>& out)
{
    if (handle.iBits)
    {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<T*>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (static_cast<unsigned>(out->m_uiRefCount) >> 11) != index)
        {
            handle.iBits = 0;
            out = 0;
        }
    }
    else
        out = 0;
    return out != 0;
}

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle& handle, NiPointer<TESObjectREFR>& out)
{
    return GetSmartPointer(handle, out);
}
extern PlayerCharacter* pPlayer_2;
extern const NiTransform NiTransform_IDENTITY;
class BipedAnim;
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPointer;
struct BIPOBJECT
{
    BGSObjectInstance Parent;
    void *pModExtra, *pArmorAddon, *pPart, *pSkinTexture, *spPartClone;
    void *HandleList, *spObjectGraphManager, *spHitEffect;
    bool bSkinned;
};
class BipedAnim : public BSIntrusiveRefCounted
{
  public:
    NiNode* pRoot;
    BIPOBJECT object[44], bufferedObjects[44];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hActorRef;
    static NiAVObject* LoadAndAttachAddOn(TESModel*, BIPED_OBJECT, TESObjectREFR*, BipedPointer&,
                                          NiAVObject*);
};
struct Entry
{
    char resourceState[32];
    NiPointer<NiNode> node;
};
struct EntryQueue
{
    void* links[3];
};
// The queue accepts the same entry pointer that the release test receives.
extern void BSResource_EntryQueue_Push_NiNode(EntryQueue*, Entry*);
struct ModelDB
{
    char resources[0x88700];
    struct Queue
    {
        EntryQueue Buckets[512];
        volatile unsigned uiStep;
        void PushAbsolute(Entry* entry, unsigned step) { BSResource_EntryQueue_Push_NiNode(&Buckets[step % 512], entry); }
        void Push(Entry* entry, unsigned delay) { PushAbsolute(entry, uiStep + delay); }
    } ReleaseQueue;
};
extern ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// The release test takes the entry without a base adjustment.
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry*);
struct ModelHandle
{
    Entry* entry;
    ModelHandle() : entry(0) {}
    ~ModelHandle()
    {
        if (entry)
        {
            Entry* released = entry;
            ModelDB* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                db->ReleaseQueue.Push(released, 511);
        }
    }
};
struct ModelArgs
{
    int lod;
    unsigned loadLevel;
    unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1,
        createFadeNode : 1, loadTextures : 1;
    ModelArgs(int aLod = 0, unsigned aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false,
              bool aErrorMarker = true, bool aProcess = true, bool aFade = false, bool aTextures = true)
        : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen),
          useErrorMarker(aErrorMarker), performProcess(aProcess), createFadeNode(aFade),
          loadTextures(aTextures)
    {
    }
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext
{
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 0x73; }
    ~MemoryContext() { etMemContextS = previous; }
};
// The load checks the 32-bit error code for zero and passes the handle and arguments by address.
extern int BSModelDB_Demand_BSResource(const char*, ModelHandle&, const ModelArgs&);
// The list takes the address of the existing handle without making a copy.
extern void BSModelDB_HandleListHead_Add(void*, const ModelHandle&);
// The controller check and clone operate on the same node without a base adjustment.
extern bool BSUtilities_HasMorpherController(NiNode*);
extern NiNode* NiObject_Clone_NiCloningProcess(NiNode*, NiCloningProcess&);
extern bool PlayerCharacter_Is1stPersonBiped(PlayerCharacter*, const BipedPointer&);
// The attachment call passes the address of the part's handle list or null.
extern const BGSObjectInstanceExtra* AttachModsForBipedObject(BIPED_OBJECT, Actor&, NiNode*, const ModelArgs&, bool,
                                                   const BGSObjectInstance&, void*);
extern void BIPOBJECT_SetModExtra(BIPOBJECT*, const BGSObjectInstanceExtra*);
// The last argument is a null task pointer.
extern void BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(NiAVObject*, const BGSModelMaterialSwap*, const BGSMaterialSwap*,
                          const TBO_InstanceData*, void*);
extern void BipedAnim_AddAddonNodes(NiNode*, NiNode*, BIPED_OBJECT, TESObjectREFR*, BipedPointer&);
extern bool TESObjectREFR_AddMasterParticleAddonNodes(NiNode*, bool);
// The fade update passes the LOD enum as a 32-bit integer.
extern void BSFadeNode_SetLODMultType(BSFadeNode*, int);
extern void BipedAnim_AttachToParent(NiNode*, NiNode*, NiNode*, BipedPointer&, BIPED_OBJECT);

// src: PC_PDB_2019 0x1401c1e60
NiAVObject* BipedAnim::LoadAndAttachAddOn(TESModel* apModel, BIPED_OBJECT aeAttachmentType,
                                          TESObjectREFR* apRequester, BipedPointer& apBiped,
                                          NiAVObject* apObj3D)
{
    MemoryContext context;
    if (!apModel || !apRequester)
        return 0;
    const char* path = apModel->GetModel();
    if (!path || !*path)
        return 0;
    if (!apObj3D)
        apObj3D = (*reinterpret_cast<const ReferenceSlots* const*>(apRequester))->Get3D(apRequester);
    if (!apObj3D)
        return 0;
    NiNode* root = static_cast<NiNode*>(apObj3D);
    NiNode* result = 0;
    NiPointer<NiNode> source;
    BIPOBJECT* part =
        apBiped.pPtr ? (aeAttachmentType != -1 ? &apBiped.pPtr->object[aeAttachmentType] : 0) : 0;
    BGSObjectInstance instance(part ? BGSObjectInstance(part->Parent) : BGSObjectInstance(0, 0));
    ModelArgs argstype(3, 0, true, false, true, true, instance.pObject && instance.pObject->cFormType == 0x2b,
                       true);
    ModelHandle handle;
    if (!BSModelDB_Demand_BSResource(path, handle, argstype))
    {
        NiCloningProcess cloneData;
        source = handle.entry->node;
        if (part)
            BSModelDB_HandleListHead_Add(&part->HandleList, handle);
        NiPointer<NiNode> clone;
        if (!BSUtilities_HasMorpherController(source))
            clone = NiObject_Clone_NiCloningProcess(source, cloneData);
        result = clone;
        NiPointer<TESObjectREFR> spactorRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(apBiped.pPtr->hActorRef, spactorRef);
        TESObjectREFR* ref = spactorRef;
        if (ref->cFormType == 0x41 ? ref : 0)
        {
            Actor* actor = ref && ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
            const BGSObjectInstanceExtra* extra =
                AttachModsForBipedObject(aeAttachmentType, *actor, clone, argstype,
                              PlayerCharacter_Is1stPersonBiped(pPlayer_2, apBiped), instance, part ? &part->HandleList : 0);
            if (part)
                BIPOBJECT_SetModExtra(part, extra);
        }
        const BGSModelMaterialSwap* swap = apModel->GetMaterialSwap();
        BGSModelMaterialSwap_SwapMaterials_BGSMaterialSwap(clone, swap, 0, part ? part->Parent.spInstanceData : 0, 0);
        BipedAnim_AddAddonNodes(source, clone, aeAttachmentType, apRequester, apBiped);
        TESObjectREFR_AddMasterParticleAddonNodes(clone, false);
        if (clone)
        {
            BSFadeNode* fade = clone->AsFadeNode();
            if (fade)
                BSFadeNode_SetLODMultType(fade, LOD_MULT_ACTOR_BODY_PART);
            SetTransform(clone->m_kLocal, NiTransform_IDENTITY);
            BipedAnim_AttachToParent(root, clone, source, apBiped, aeAttachmentType);
            if (clone->AsNode() && !clone->m_pkParent)
                (*reinterpret_cast<NodeMethods**>(root))->AttachChild(root, clone, true);
            if (static_cast<unsigned char>(root->m_uFlags >> 14) & 1)
            {
                BSFadeNode* parentFade = root->AsFadeNode();
                if (parentFade)
                    parentFade->m_uFlags |= 0x20000000;
            }
        }
    }
    return result;
}
