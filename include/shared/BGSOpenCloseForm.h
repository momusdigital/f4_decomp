#pragma once
#include "f4_common.h"

// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BSFixedString;
class NiControllerSequence;
class TESForm;
class TESObjectREFR;
class BGSOpenCloseForm {
public:
    // src: PC_PDB_2019
    enum OPEN_STATE
    {
        OBJECT_NONE,
        OBJECT_OPEN,
        OBJECT_OPENING,
        OBJECT_CLOSED,
        OBJECT_CLOSING,
    };

    virtual ~BGSOpenCloseForm();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static BGSOpenCloseForm *GetAsOpenCloseForm(TESForm *);
    static bool IsOpenCloseForm(TESForm *);
    static void HandleActivate(TESObjectREFR *, TESObjectREFR *);
    static void HandleAnimEnd(TESObjectREFR *, bool);
    static void HandleAnimEnd(TESObjectREFR *, NiControllerSequence *);
    static bool HandleAnimEndHavok(TESObjectREFR *, NiControllerSequence *);
    static bool IsOpenCloseEvent(const BSFixedString &, bool &);
    static bool HasOnlyOpenCloseAnims(TESObjectREFR *);
    static void AutoCloseRef(TESObjectREFR *);
    static bool SetOpenState(TESObjectREFR *, bool, bool);
    static int GetOpenState(const TESObjectREFR *);
    static void SnapHavokTo3D(TESObjectREFR *);
    static bool IsAnimating(const TESObjectREFR &);
    static void DoSetOpenState(TESObjectREFR *, bool, bool);
};
