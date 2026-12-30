// Functions of shared/tesforms/character/BGSQuestInstanceText in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1405769a0  shared/tesforms/character/BGSQuestInstanceText.cpp:476
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class TESForm {
public:
    void* vtable;
    uint8_t pad08[0x12];
    uint8_t formType;
};

extern "C" TESForm* TESForm_GetFormByEditorID_char(const char* apEditorID);

class TESGlobal;
class TESQuest;

class DynamicMemoryManagementPol {
public:
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class CharT, int N, class Policy>
class BSStringT : public Policy {
public:
    int SPrintF(const char* apFormat, ...);
    const char* c_str() const { return this->pString ? this->pString : ""; }
};

class Calendar {
public:
    static void GetTimeDateStringForValue(const BSFixedString& arTag, float afValue, BSStringT<char, -1, DynamicMemoryManagementPol>& arString);
};

inline bool FloatNearlyEqual(float afA, float afB) {
    if (afA > afB)
        return afA - afB < 0.001f;
    return afB - afA < 0.001f;
}

struct GlobalValue {
    const TESForm* pGlobal;
    float fValue;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T* begin() const { return size == 0 ? nullptr : (const T*)data; }
    const T* end() const { return size == 0 ? nullptr : (const T*)data + size; }
};

class BGSQuestInstanceText {
public:
    uint8_t pad00[0x20];
    BSTArray<GlobalValue> Globals;
};

class InstanceDataParserFunc {
public:
    const char* GetGlobalText(const char* apSubTag, const char* apLabel);

    const TESQuest* pQuest;
    const BGSQuestInstanceText* pTextData;
    BSStringT<char, -1, DynamicMemoryManagementPol> ValueString;
};

// src: PC_PDB_2019 0x1405769a0
const char* InstanceDataParserFunc::GetGlobalText(const char* apSubTag, const char* apLabel) {
    const char* pResult = nullptr;
    TESForm* pForm = TESForm_GetFormByEditorID_char(apLabel);
    if (pForm && pForm->formType == 0xB && pTextData) {
        for (const GlobalValue& rEntry : pTextData->Globals) {
            if (rEntry.pGlobal == pForm) {
                float fValue = rEntry.fValue;
                if (apSubTag) {
                    BSFixedString subtag(apSubTag);
                    Calendar::GetTimeDateStringForValue(subtag, fValue, ValueString);
                } else {
                    float fFloor = floorf(fValue);
                    if (FloatNearlyEqual(fValue, fFloor))
                        ValueString.SPrintF("%i", (int)fFloor);
                    else
                        ValueString.SPrintF("%.2f", fValue);
                }
                pResult = ValueString.c_str();
                break;
            }
        }
    }
    return pResult;
}
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
