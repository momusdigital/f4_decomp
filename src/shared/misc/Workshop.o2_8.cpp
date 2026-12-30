// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiTransform.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "types/bhkNPCollisionObject.h"
#include "enums/BSContainer.h"

// @f4 0x1401fe310  shared/misc/Workshop.cpp:836
// addr: 0x1401fe310
// src: reasoned from the shipped code layout

// The low half of refAndLock is the reference count, the high half a lock count.
struct RefCountFields {
    uint16_t refCount;
    uint16_t lockCount;
};

// A reference-counted engine object.  Slot 3 of its vtable destroys it.
class RefObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void getClassType();
    virtual void DeleteThis();

    union {
        long refAndLock;
        RefCountFields counts;
    };
};

// One workshop entry: 128 bytes with a reference-counted object at 0x50.
struct WorkshopEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    RefObject* object;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct WorkshopEntryArray {
    WorkshopEntry* data;
    int32_t count;
};

// Remove the entry at the given index, releasing its object and moving the last
// entry into the hole.  src: PC_PDB_2019 0x1401fe310
int Workshop_lambda_2bee5597_operator_call(WorkshopEntryArray** capture, int removeIndex)
{
    WorkshopEntryArray* array = *capture;
    int index = removeIndex;
    WorkshopEntry* entry = &array->data[index];
    RefObject* object = entry->object;
    if (object != 0 && object->counts.lockCount != 0) {
        for (;;) {
            uint32_t old = (uint32_t)object->refAndLock;
            uint32_t next = (old & 0xffff0000u) | ((old - 1) & 0xffffu);
            if (_InterlockedCompareExchange(&object->refAndLock, (long)next, (long)old) == (long)old) {
                if ((next & 0xffffu) == 0)
                    object->DeleteThis();
                break;
            }
        }
    }
    entry->object = 0;
    if (--array->count != index) {
        const uint64_t* src = reinterpret_cast<const uint64_t*>(&array->data[array->count]);
        uint64_t* dst = reinterpret_cast<uint64_t*>(&array->data[index]);
        for (int n = 0; n < 16; ++n)
            dst[n] = src[n];
    }
    return BSContainer::Continue;
}

// @f4 0x1401fe920  shared/misc/Workshop.cpp:950
extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct PackedRotation
{
    __m128 row[3];

    __m128 rotate(__m128 v) const
    {
        // Q14: Broadcast the lanes and weight the basis in XYZ order.
        PackedRotation lanes;
        lanes.row[0] = _mm_shuffle_ps(v, v, 0x0);
        lanes.row[1] = _mm_shuffle_ps(v, v, 0x55);
        lanes.row[2] = _mm_shuffle_ps(v, v, 0xaa);
        PackedRotation weighted;
        weighted.row[0] = _mm_mul_ps(lanes.row[0], row[0]);
        weighted.row[1] = _mm_mul_ps(lanes.row[1], row[1]);
        weighted.row[2] = _mm_mul_ps(lanes.row[2], row[2]);
        return _mm_add_ps(_mm_add_ps(weighted.row[1], weighted.row[0]), weighted.row[2]);
    }
};

struct AffineMatrix
{
    PackedRotation rotation;
    __m128 origin;
};

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v)
{
    __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
    __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
    __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

static inline __m128 InverseRotate(const NiMatrix3 &rotation, __m128 v)
{
    __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
    // Q14: Keep the Y product by reference so the inverse translation accumulates X first.
    const __m128 &y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
    __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs
{
    __m128 abLow;
    __m128 abHigh;
    __m128 cdLow;
    __m128 cdHigh;
    __m128 translation;
    static TransposePairs Load(const NiTransform &world)
    {
        TransposePairs pairs;
        const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
        __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
        __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
        __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
        pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
        pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
        pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
        pairs.translation = _mm_load_ps(&world.m_Translate.x);
        pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
        return pairs;
    }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs)
{
    NiMatrix3 &rotation = dest.m_Rotate;
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
    _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
    _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
    _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
    __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
    __m128 offset = InverseRotate(rotation, negative);
    offset = _mm_mul_ps(offset, reciprocal);
    // Exchange x and w to insert the inverse scale in the low lane.
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

static inline PackedRotation loadRotation(const NiTransform &src)
{
    PackedRotation value;
    value.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
    value.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
    value.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
    return value;
}

static inline void storeTransform(NiTransform &dest, const AffineMatrix &src)
{
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
    _mm_store_ps(&dest.m_Translate.x, src.origin);
}

static inline void Compose(NiTransform &result, const NiTransform &left, const NiTransform &right)
{
    AffineMatrix product;
    PackedRotation basis = loadRotation(left);
    PackedRotation input;
    input.row[0] = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
    input.row[1] = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
    product.rotation.row[0] = basis.rotate(input.row[0]);
    input.row[2] = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
    product.rotation.row[1] = basis.rotate(input.row[1]);
    product.rotation.row[2] = basis.rotate(input.row[2]);
    __m128 origin = _mm_load_ps(&left.m_Translate.x);
    __m128 position = _mm_load_ps(&right.m_Translate.x);
    __m128 rotated = Rotate(left.m_Rotate, position);
    __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
    __m128 translation = _mm_and_ps(origin, DirectX_g_XMMask3);
    __m128 w = _mm_and_ps(position, DirectX_g_XMMaskW);
    __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
    __m128 composed = _mm_or_ps(w, xyz);
    product.origin = _mm_add_ps(_mm_mul_ps(composed, factor), translation);
    result.m_fScale = 1.0f;
    storeTransform(result, product);
}

extern const __m128 vHk2BSScaleSC_Workshop, vBS2HkScaleSC_Workshop;

static inline void FromPhysics(NiTransform &dest, const hkTransformf &body)
{
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, _mm_and_ps(body.getColumn(0).m_quad, DirectX_g_XMMask3));
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, _mm_and_ps(body.getColumn(1).m_quad, DirectX_g_XMMask3));
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, _mm_and_ps(body.getColumn(2).m_quad, DirectX_g_XMMask3));
    __m128 scale = _mm_and_ps(_mm_load_ps(&dest.m_Translate.x), DirectX_g_XMMaskW);
    __m128 pos = _mm_mul_ps(body.getTranslation().m_quad, vHk2BSScaleSC_Workshop);
    _mm_store_ps(&dest.m_Translate.x,
                 _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(scale), _mm_castps_si128(pos))));
    dest.m_fScale = 1.f;
}

static inline void ToPhysics(hkTransformf &out, const NiTransform &src)
{
    out.getColumn(0).m_quad = _mm_and_ps(_mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt), DirectX_g_XMMask3);
    out.getColumn(1).m_quad = _mm_and_ps(_mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt), DirectX_g_XMMask3);
    out.getColumn(2).m_quad = _mm_and_ps(_mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt), DirectX_g_XMMask3);
    __m128 scaled = _mm_mul_ps(_mm_load_ps(&src.m_Translate.x), vBS2HkScaleSC_Workshop);
    out.getTranslation().m_quad = _mm_castsi128_ps(
        _mm_or_si128(_mm_castps_si128(scaled), _mm_castps_si128(_mm_load_ps(DirectX_g_XMIdentityR3))));
}

// src: PC_PDB_2019 0x1401fe920
void ComputeBodyTransf(NiAVObject *ap3D, const NiTransform &arCurTransf, const bhkNPCollisionObject &arBody,
                       hkTransformf &arBodyTransfOUT)
{
    if (!ap3D)
        return;
    hkTransformf bodyTransf;
    arBody.GetTransform(bodyTransf);
    NiTransform worldTransformCol;
    worldTransformCol.m_fScale = 1.f;
    {
        NiTransform worldTransfInv;
        worldTransfInv.m_fScale = 1.f;
        FromPhysics(worldTransformCol, bodyTransf);
        InvertTransform(worldTransfInv, TransposePairs::Load(ap3D->m_kWorld));
        Compose(worldTransformCol, worldTransfInv, worldTransformCol);
    }
    {
        const NiTransform &collisionOffsetTransf = worldTransformCol;
        NiTransform curColTransf = arCurTransf * collisionOffsetTransf;
        ToPhysics(arBodyTransfOUT, curColTransf);
    }
}

// @f4 0x1401fec30  shared/misc/Workshop.cpp:974


struct TESObjectREFR  // src: PDB 1.10.155
{
    virtual void v0() {}
    virtual void GetFormComponentType() {}
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual void Load() {}
    virtual void LoadPartial() {}
    virtual void LoadEdit() {}
    virtual void CreateDuplicateForm() {}
    virtual void AddChange() {}
    virtual void RemoveChange() {}
    virtual void FindInFileFast() {}
    virtual void CheckSaveGame() {}
    virtual void SaveGame() {}
    virtual void LoadGame() {}
    virtual void InitLoadGame() {}
    virtual void FinishLoadGame() {}
    virtual void Revert() {}
    virtual void InitItemImpl() {}
    virtual void GetRevertFile() {}
    virtual void GetDescriptionOwnerFile() {}
    virtual void GetSavedFormType() {}
    virtual void GetFormDetailedString() {}
    virtual void GetKnown() {}
    virtual void GetRandomAnim() {}
    virtual void GetPlayable() {}
    virtual void IsHeadingMarker() {}
    virtual void IsHeadtrackMarker() {}
    virtual void GetDangerous() {}
    virtual void QHasCurrents() {}
    virtual void GetObstacle() {}
    virtual void QIsLODLandObject() {}
    virtual void GetOnLocalMap() {}
    virtual void GetMustUpdate() {}
    virtual void SetOnLocalMap() {}
    virtual void GetIgnoredBySandbox() {}
    virtual void SetDelete() {}
    virtual void SetAltered() {}
    virtual void SaveObjectBound() {}
    virtual void LoadObjectBound() {}
    virtual void SavePreviewTransform() {}
    virtual void LoadPreviewTransform() {}
    virtual void IsBoundObject() {}
    virtual void IsObject() {}
    virtual void IsMagicItem() {}
    virtual void IsWater() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void GetRefCount() {}
    virtual void GetTextForParsedSubTag() {}
    virtual void Copy() {}
    virtual void BelongsInGroup() {}
    virtual void CreateGroupData() {}
    virtual void GetFormEditorIDLength() {}
    virtual void GetFormEditorID() {}
    virtual void SetFormEditorID() {}
    virtual void IsParentForm() {}
    virtual void IsParentFormTree() {}
    virtual void IsFormTypeChild() {}
    virtual void LoopingActivate() {}
    virtual void Activate() {}
    virtual void SetFormID() {}
    virtual void GetObjectTypeName() {}
    virtual void QAvailableInGame() {}
    virtual void GetObjectTemplate() {}
    virtual void GetPreviewTransform() {}
    virtual void GetSoundTagComponent() {}
    virtual void GetFilledSlots() {}
    virtual void GetFilledSlotsImpl() {}
    virtual void GetDesirability() {}
    virtual void Predestroy() {}
    virtual void PreModelLoaderQueueing() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void IsTalking() {}
    virtual void ForceEditorLocation() {}
    virtual void Update3DPosition() {}
    virtual void UpdateSoundCallBack() {}
    virtual void SetDialoguewithPlayer() {}
    virtual void AddDynamicIdleCRC() {}
    virtual void GetPreviousDynamicIdleCRCS() {}
    virtual void GetFullLODRef() {}
    virtual void SetFullLODRef() {}
    virtual void GetSequencer() {}
    virtual void QCanUpdateSync() {}
    virtual void GetAllowPromoteToPersistent() {}
    virtual void DoesFloat() {}
    virtual void CheckForCurrentAliasPackage() {}
    virtual void GetCurrentScene() {}
    virtual void SetCurrentScene() {}
    virtual void UpdateInDialogue() {}
    virtual void GetExclusiveBranch() {}
    virtual void SetExclusiveBranch() {}
    virtual void StopCurrentDialogue() {}
    virtual void FadeCurrentDialogue() {}
    virtual void PauseCurrentDialogue() {}
    virtual void ResumeCurrentDialogue() {}
    virtual void SetActorCause() {}
    virtual void GetActorCause() {}
    virtual void GetActorWidthOrRefDiameter() {}
    virtual void GetActorHeightOrRefBound() {}
    virtual void GetStartingAngle() {}
    virtual void GetStartingLocation() {}
    virtual void SetStartingPosition() {}
    virtual void UpdateRefLight() {}
    virtual void RemoveItem() {}
    virtual void AddWornOutfitImpl() {}
    virtual void AddWornItem() {}
    virtual void v112() {}
    virtual void v113() {}
    virtual void SetEquipStateLocked() {}
    virtual void SendContainerChangedEvent() {}
    virtual void UnequipArmorFromSlot() {}
    virtual void RemoveAllObjectsWorn() {}
    virtual void PostRemoveWornObject() {}
    virtual void Set3DUpdateFlag() {}
    virtual void ClearAll3DUpdateFlags() {}
    virtual void AdjustItemWeight() {}
    virtual void AddObjecttoContainer() {}
    virtual void GetLookingAtLocation() {}
    virtual void GetMagicCaster() {}
    virtual void GetMagicTarget() {}
    virtual void IsChild() {}
    virtual void GetTemplateActorBase() {}
    virtual void SetTemplateActorBase() {}
    virtual void GetFaceNodeSkinned() {}
    virtual void GetFaceNode() {}
    virtual void ClampToGround() {}
    virtual void DetachHavok() {}
    virtual void InitHavok() {}
    virtual void Load3D() {}
    virtual void Release3DRelatedData() {}
    virtual void Set3D() {}
    virtual void ShouldBackgroundClone() {}
    virtual void IsReadyForAttach() {}
    virtual void v139() {}
    virtual NiAVObject* Get3D() {}  // src: PDB 1.10.155
};

TESObjectREFR* TESObjectREFR_FindReferenceFor3D(void* aSceneObject);  // src: PDB 1.10.155 TESObjectREFR::FindReferenceFor3D
void ComputeBodyTransf_NiAVObject(NiAVObject* aObj, const NiTransform* aCurTransf,
                   const bhkNPCollisionObject* aBody,
                   hkTransformf* aOut);  // src: PDB 1.10.155

void __fastcall ComputeBodyTransf_Workshop(const NiTransform* arCurTransf,
                              const bhkNPCollisionObject* arBody,
                              hkTransformf* arBodyTransfOUT)  // src: PDB 1.10.155 `anonymous namespace'::ComputeBodyTransf
{
    TESObjectREFR* reference = TESObjectREFR_FindReferenceFor3D(arBody->m_pkSceneObject);
    if (reference != nullptr)
    {
        NiAVObject* body3D = reference->Get3D();
        ComputeBodyTransf_NiAVObject(body3D, arCurTransf, arBody, arBodyTransfOUT);
    }
}

// @f4 0x1401fec90  shared/misc/Workshop.cpp:987
// FUN_ placeholder not needed: real name is in an anonymous namespace.
class BSStringPoolEntry;
extern const char str_Dif2[];
extern const char str_Dif[];
const char* BSstristr(const char* a, const char* b);

namespace {

// src: PC_PDB_2019 0x1401fec90
bool ConnectPointNamesMatch(const BSFixedString* apParentName, const BSFixedString* apChildName)
{
    if (!apParentName || !apChildName)
        return false;
    const char* parent = apParentName->QString();
    const char* child = apChildName->QString();
    const char* parentDif = BSstristr(parent, str_Dif2);
    const char* childDif = BSstristr(child, str_Dif2);
    if (!parentDif)
        parentDif = BSstristr(parent, str_Dif);
    if (!childDif)
        childDif = BSstristr(child, str_Dif);
    if (!parentDif && !childDif)
        return strcmp(parent, child) == 0 ? true : false;
    unsigned int parentLen = parentDif ? (unsigned int)(parentDif - parent) : (unsigned int)strlen(parent);
    unsigned int childLen = childDif ? (unsigned int)(childDif - child) : (unsigned int)strlen(child);
    if (strcmp(parent, child) != 0) {
        int diff = parentDif ? strncmp(parent, child, parentLen) : strncmp(child, parent, childLen);
        if (diff == 0 && parentLen == childLen)
            return true;
    }
    return false;
}

}
