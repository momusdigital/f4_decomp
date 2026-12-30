// BipedAnim: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "SEX.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"
#include "types/BIPOBJECT.h"

class BGSEquipIndex;
class BGSTextureSet;
struct BIPOBJECT;
class BSFixedString;
class BSTriShape;
class NiAVObject;
class NiExtraData;
class NiNode;
class QueuedReference;
class TESAmmo;
class TESForm;
class TESModel;
class TESObjectARMA;
class TESObjectARMO;
class TESObjectLIGH;
class TESObjectREFR;
class TESRace;

class BSLightingShaderProperty;
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    void InitRoot(const TESObjectREFR &, NiAVObject &);
    void RemoveAllParts();
    void RemovePart(TESModel *, bool);
    void RemovePart(int, bool);
    void RemovePart(BIPOBJECT *, bool);
    void Revert();
    BIPOBJECT *GetBipObject(int);
    void InitNaked(TESRace *, TESObjectARMO *, SEX);
    void SetBipedPart(const BGSObjectInstanceT<TESObjectARMO> &, TESObjectARMA *, TESModel *, BGSTextureSet *);
    void LoadBipedParts();
    void QueueBipedParts(int, QueuedReference *);
    void LoadBipedAnimationGraphs();
    static bool FadeNodeOrParentCulled(NiAVObject *);
    void SetBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex);
    void AttachBipedWeapon(const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex);
    void RemoveBipedWeapon(int, bool);
    void ClearDroppedWeapons();
    unsigned char GetGearedUpWeaponCount() const;
    void SetBipedAmmo(TESAmmo *);
    void AttachBipedAmmo(TESAmmo *);
    void RemoveBipedAmmo();
    void SetBipedTorch(TESObjectLIGH *, BGSEquipIndex);
    void AttachBipedTorch(TESObjectLIGH *, BGSEquipIndex);
    void RemoveBipedTorch(BGSEquipIndex);
    void GetTorchObject(BGSEquipIndex, NiPointer<NiAVObject> &) const;
    BIPOBJECT *GetShieldObject();
    void LoadFaceBonesModel(int, NiPointer<NiNode> &);
    bool SetBipObjectGraphVar(int, const BSFixedString &, float);
    bool SetBipObjectGraphVar(int, const BSFixedString &, int);
    static void AttachToSkeleton(NiNode *, NiAVObject *, NiNode *, bool);
    static void AddMissingBones(NiNode *, NiAVObject *, NiNode *);
    static bool FindSkinnedNode(NiAVObject *);
    static NiExtraData *FindParentExtra(NiAVObject *);
    static int GetBipedObject(TESObjectREFR *, TESForm *, BGSEquipIndex);
    NiAVObject *ApplySkinnedObjects(NiNode *, int, bool);
    void BuildObjectArray(BSTArray<BGSObjectInstance,BSTArrayHeapAllocator> &);
    void HideShowBufferedSkin(NiAVObject *, int, bool);
    void HideShowSkinParts(BSTriShape *, int, bool);
    void HideHeadExtraGeometry(int);
    void HideHeadTri(NiAVObject *, int);
    NiAVObject *AttachSkinnedObject(NiNode *, NiNode *, int, bool);
    void AdjustSkinComplexion(NiAVObject *, int);
    bool CreateAnimationGraphManagerHolder(const int, TESObjectREFR &);
    bool RetrieveProjectForBipedSlot(int, BSFixedString &);

    NiNode *pRoot;   // 0x8
    BIPOBJECT object[44];   // 0x10
    BIPOBJECT bufferedObjects[44];   // 0xf30
    __declspec(align(4)) uint8_t hActorRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x1e50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RemoveClothingAndArmor();
    BIPOBJECT *GetBodyObject();
    static BSLightingShaderProperty *GetLightingProperty(NiAVObject *);
    static BSLightingShaderProperty *GetSkinBipedObject(NiAVObject *);
    static unsigned int GetSkinModelFlags(NiAVObject *);
};   // 0x1e58
