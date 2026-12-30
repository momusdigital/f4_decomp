// TESIdleManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

class BGSAction;
class BGSActionData;
class BSFixedString;
class IDLE_ANIM_ROOT;
class NiAVObject;
class NiFormArray;
class TESForm;
class TESIdleForm;
class TESObjectREFR;

class TESIdleManager : public BSTSingletonSDM<TESIdleManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddLoadedIdle(TESIdleForm *);
    void AddIdleForAction(TESIdleForm *, const BGSAction *, IDLE_ANIM_ROOT *);
    void InitLoadedIdles();
    const BGSAction *FindActionForRootIdle(TESIdleForm *, IDLE_ANIM_ROOT *) const;
    void DestroyRootIdleArrays();
    void DestroyRootIdleArrayForms();
    IDLE_ANIM_ROOT *AddIdleAnimRoot(TESIdleForm *);
    IDLE_ANIM_ROOT *AddIdleAnimRoot(const char *);
    IDLE_ANIM_ROOT *GetIdleAnimRoot(const char *) const;
    IDLE_ANIM_ROOT *GetIdleAnimRoot(const TESObjectREFR &) const;
    IDLE_ANIM_ROOT *GetIdleAnimRoot(TESForm *) const;
    NiFormArray *GetLooseIdleArray(TESForm *) const;
    NiFormArray *GetLooseIdleArray(const char *) const;
    TESIdleForm *GetIdleToPlay(TESObjectREFR *, TESObjectREFR *, const BGSAction *);
    TESIdleForm *GetIdleToPlay(BGSActionData *);
    bool HasAction(const TESObjectREFR *, const BGSAction *);
    static void GetBehaviorGraphNameFromModelAnd3D(const char *, const NiAVObject *, BSFixedString &);
    TESIdleForm *GetIdleForSequence(BGSActionData *, TESObjectREFR *, TESObjectREFR *);

    __declspec(align(8)) uint8_t IdleArrayMap[0x28];   // BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT *>, 0x8
    BSTArray<TESIdleForm *,BSTArrayHeapAllocator> LoadedIdleArray;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RemoveLoadedIdle(TESIdleForm *);
    bool IsRootIdle(TESIdleForm *, IDLE_ANIM_ROOT *) const;
    void RemoveAsActionRoot(TESIdleForm *);
    static const BGSActionData *QCurrentActionData();
    static void GetBehaviorGraphNameForForm(TESForm *, BSFixedString &, const NiAVObject *);
};   // 0x48
