#pragma once
#include "f4_common.h"

class TESObjectREFR;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
class TESForm;
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* ConditionCheckParams_ctor_TESObjectREFR(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void InitFromForm(const TESForm *);
    void ClearExtraForms();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddExtraForm(const TESForm *);
};
