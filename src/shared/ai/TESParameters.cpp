// Functions of shared/ai/TESParameters in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "NiObject.h"
#include <string.h>
#include "shared/EntryManager.h"
#include "shared/FUNCTION_DATA.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "SCRIPT_PARAMETER.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "types/SCRIPT_FUNCTION.h"
#include "types/FOScriptFunctions.h"
#include "types/TESParameters.h"

// @f4 0x14072d4a0  shared/ai/TESParameters.cpp:91
namespace ns_TESParameters_InitItem {


// The condition function table (indexed by function id).
extern SCRIPT_FUNCTION scriptFunctions_2[];

// One 8-byte entry of the script parameter type table (indexed by parameter type).  src: reasoned name
struct SCRIPT_PARAM_TYPE_INFO {
    int32_t eType;
    bool bFlag4;
    bool bIsForm;
};
extern SCRIPT_PARAM_TYPE_INFO scriptParameterDefs[];

// How a condition's form parameters are stored.  src: reasoned name
enum CONDITION_PARAM_TYPE {
    CONDITION_PARAM_TYPE_0,
    CONDITION_PARAM_TYPE_1,
    CONDITION_PARAM_TYPE_2
};

class TESFile;


class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString(char* apBuffer, uint32_t auiSize);

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class MagicItem : public TESForm {
};


class TESParameters {
public:
    static uint32_t GetParamCount(const FUNCTION_DATA& arFuncData) { return scriptFunctions_2[arFuncData.iFunction].sParamCount; }
    static bool GetParamIsTESForm(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        if (arFuncData.iFunction + 0x1000 == 0x1197) return FOScriptFunctions::GetParamIsTESForm(arFuncData, aiParam);
        if (aiParam < GetParamCount(arFuncData)) {
            const int32_t eType = scriptFunctions_2[arFuncData.iFunction].pParameters[aiParam].eParamType;
            if (eType != 0x43) return scriptParameterDefs[eType].bIsForm;
        }
        return false;
    }
    static bool GetParamIsReference(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        bool bReference = false;
        if (aiParam < GetParamCount(arFuncData)) {
            switch (scriptFunctions_2[arFuncData.iFunction].pParameters[aiParam].eParamType) {
            case 4:
            case 6:
            case 0x18:
            case 0x1a:
                bReference = true;
                break;
            }
        }
        return bReference;
    }
    static void* GetParameter(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        void* pParam = 0;
        if (GetParamCount(arFuncData) <= 2) {
            pParam = arFuncData.pParam[aiParam];
        } else {
            switch (aiParam) {
            case 0:
                pParam = (void*)(uintptr_t)(uint16_t)(uintptr_t)arFuncData.pParam[0];
                break;
            case 1:
                pParam = (void*)((uintptr_t)arFuncData.pParam[0] >> 16);
                break;
            case 2:
                pParam = arFuncData.pParam[1];
                break;
            }
        }
        return pParam;
    }
    static void SetParameter(FUNCTION_DATA& arFuncData, uint32_t aiParam, void* apValue);
    static void InitItem(TESForm* apOwner, FUNCTION_DATA* apFuncData, CONDITION_PARAM_TYPE aeParamType);
    static bool GetParamDataIsRemapped(const FUNCTION_DATA& arFuncData, uint32_t aiParam, CONDITION_PARAM_TYPE aeParamType);
};

// src: PC_PDB_2019 0x14072d4a0
void TESParameters::InitItem(TESForm* apOwner, FUNCTION_DATA* apFuncData, CONDITION_PARAM_TYPE aeParamType)
{
    if (!apOwner || !apFuncData) return;
    const uint32_t uiCount = GetParamCount(*apFuncData);
    TESFile* pFile = apOwner->GetFile(-1);
    for (uint32_t i = 0; i < uiCount; ++i) {
        uint32_t formID;
        if (GetParamIsTESForm(*apFuncData, i)) {
            if (!GetParamDataIsRemapped(*apFuncData, i, aeParamType)) {
                formID = (uint32_t)(uintptr_t)GetParameter(*apFuncData, i);
                if (formID) {
                    TESForm::AddCompileIndex(formID, pFile);
                    SetParameter(*apFuncData, i, TESForm::GetFormByNumericID(formID));
                    if (GetParameter(*apFuncData, i)) {
                        if (scriptParameterDefs[scriptFunctions_2[apFuncData->iFunction].pParameters[i].eParamType].eType == 0xb) {
                            SetParameter(*apFuncData, i, dynamic_cast<MagicItem*>((TESForm*)GetParameter(*apFuncData, i)));
                            if (!GetParameter(*apFuncData, i)) {
                                char ownerstring[0x200];
                                apOwner->GetFormDetailedString(ownerstring, sizeof(ownerstring));
                            }
                        }
                    } else {
                        char ownerstring[0x200];
                        apOwner->GetFormDetailedString(ownerstring, sizeof(ownerstring));
                    }
                }
            }
        } else if (scriptFunctions_2[apFuncData->iFunction].pParameters[i].eParamType == 0x43) {
            formID = (uint32_t)(uintptr_t)GetParameter(*apFuncData, i);
            TESForm::AddCompileIndex(formID, pFile);
            SetParameter(*apFuncData, i, (void*)(uintptr_t)formID);
        }
    }
}
}   // namespace ns_TESParameters_InitItem

// @f4 0x14072d830  shared/ai/TESParameters.cpp:307
namespace ns_TESParameters_Copy {


// The condition function table (indexed by function id).
extern SCRIPT_FUNCTION scriptFunctions_2[];

// One 8-byte entry of the script parameter type table (indexed by parameter type).  src: reasoned name
struct SCRIPT_PARAM_TYPE_INFO {
    int32_t eType;
    bool bFlag4;
    bool bIsForm;
};
extern SCRIPT_PARAM_TYPE_INFO scriptParameterDefs[];

// How a condition's form parameters are stored.  src: reasoned name
enum CONDITION_PARAM_TYPE {
    CONDITION_PARAM_TYPE_0,
    CONDITION_PARAM_TYPE_1,
    CONDITION_PARAM_TYPE_2
};

class TESFile;


class MagicItem : public TESForm {
};

void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: modding community
class BSFixedString {
public:
    BSFixedString* BSFixedString_ctor_2(const BSFixedString& arString);     // copy constructor
    void BSFixedString_dtor();                                            // destructor

    const char* pData;
};


class TESParameters {
public:
    static uint32_t GetParamCount(const FUNCTION_DATA& arFuncData) { return scriptFunctions_2[arFuncData.iFunction].sParamCount; }
    static bool GetParamIsTESForm(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        if (arFuncData.iFunction + 0x1000 == 0x1197) return FOScriptFunctions::GetParamIsTESForm(arFuncData, aiParam);
        if (aiParam < GetParamCount(arFuncData)) {
            const int32_t eType = scriptFunctions_2[arFuncData.iFunction].pParameters[aiParam].eParamType;
            if (eType != 0x43) return scriptParameterDefs[eType].bIsForm;
        }
        return false;
    }
    static bool GetParamIsReference(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        bool bReference = false;
        if (aiParam < GetParamCount(arFuncData)) {
            switch (scriptFunctions_2[arFuncData.iFunction].pParameters[aiParam].eParamType) {
            case 4:
            case 6:
            case 0x18:
            case 0x1a:
                bReference = true;
                break;
            }
        }
        return bReference;
    }
    static void* GetParameter(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        void* pParam = 0;
        if (GetParamCount(arFuncData) <= 2) {
            pParam = arFuncData.pParam[aiParam];
        } else {
            switch (aiParam) {
            case 0:
                pParam = (void*)(uintptr_t)(uint16_t)(uintptr_t)arFuncData.pParam[0];
                break;
            case 1:
                pParam = (void*)((uintptr_t)arFuncData.pParam[0] >> 16);
                break;
            case 2:
                pParam = arFuncData.pParam[1];
                break;
            }
        }
        return pParam;
    }
    static bool GetParamIsString(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        if (aiParam < GetParamCount(arFuncData)) {
            const int32_t eType = scriptFunctions_2[arFuncData.iFunction].pParameters[aiParam].eParamType;
            if (eType == 0 || eType == 0x4a || eType == 0x53) return true;
        }
        return false;
    }
    static void Copy(const FUNCTION_DATA& arFuncData, FUNCTION_DATA& arCopyToFuncData);
    static void SetParameter(FUNCTION_DATA& arFuncData, uint32_t aiParam, void* apValue);
    static void InitItem(TESForm* apOwner, FUNCTION_DATA* apFuncData, CONDITION_PARAM_TYPE aeParamType);
    static bool GetParamDataIsRemapped(const FUNCTION_DATA& arFuncData, uint32_t aiParam, CONDITION_PARAM_TYPE aeParamType);
};

// src: PC_PDB_2019 0x14072d830
void TESParameters::Copy(const FUNCTION_DATA& arFuncData, FUNCTION_DATA& arCopyToFuncData)
{
    uint32_t uiCount = GetParamCount(arCopyToFuncData);
    if (uiCount > 2) uiCount = 2;
    for (uint32_t i = 0; i < uiCount; ++i) {
        if (GetParamIsString(arCopyToFuncData, i)) {
            BSFixedString* pString = (BSFixedString*)arCopyToFuncData.pParam[i];
            if (pString) {
                pString->BSFixedString_dtor();
                GetMemoryManager().Deallocate(pString, false);
            }
            arCopyToFuncData.pParam[i] = 0;
        }
    }

    arCopyToFuncData.iFunction = arFuncData.iFunction;
    uiCount = GetParamCount(arCopyToFuncData);
    if (uiCount > 2) uiCount = 2;
    for (uint32_t i = 0; i < uiCount; ++i) {
        if (GetParamIsString(arFuncData, i)) {
            const BSFixedString* pString = (const BSFixedString*)arFuncData.pParam[i];
            if (pString) {
                void* pMemory = GetMemoryManager().Allocate(sizeof(BSFixedString), 0, false);
                arCopyToFuncData.pParam[i] = pMemory ? ((BSFixedString*)pMemory)->BSFixedString_ctor_2(*pString) : 0;
            } else {
                arCopyToFuncData.pParam[i] = 0;
            }
        } else {
            arCopyToFuncData.pParam[i] = arFuncData.pParam[i];
        }
    }
}
}   // namespace ns_TESParameters_Copy

// @f4 0x14072da30  shared/ai/TESParameters.cpp:352
// Layouts and names follow the 1.10.155 class data.  // src: PDB 1.10.155

enum SCRIPT_PARAM_TYPE
{
	SCRIPT_PARAM_CHAR = 0x0,
	SCRIPT_PARAM_VM_SCRIPT_VAR = 0x4A,
	SCRIPT_PARAM_VM_REF_OR_ALIAS_SCRIPT = 0x53,
};


extern "C" SCRIPT_FUNCTION scriptFunctions_2[];


// src: PC_PDB_2019 0x14072da30
bool TESParameters::Compare(const FUNCTION_DATA& arFuncData, const FUNCTION_DATA& arCompareToFuncData)
{
	if (arCompareToFuncData.iFunction == arFuncData.iFunction)
	{
		bool bDifferent = false;
		for (unsigned int i = 0; i < scriptFunctions_2[arFuncData.iFunction].sParamCount; ++i)
		{
			if (bDifferent || i >= 2)
				return bDifferent;

			if (i < scriptFunctions_2[arFuncData.iFunction].sParamCount
				&& (scriptFunctions_2[arFuncData.iFunction].pParameters[i].eParamType == SCRIPT_PARAM_VM_SCRIPT_VAR
					|| scriptFunctions_2[arFuncData.iFunction].pParameters[i].eParamType == SCRIPT_PARAM_CHAR
					|| scriptFunctions_2[arFuncData.iFunction].pParameters[i].eParamType == SCRIPT_PARAM_VM_REF_OR_ALIAS_SCRIPT))
			{
				const void** pOther = (const void**)arFuncData.pParam[i];
				const void** pParam = (const void**)arCompareToFuncData.pParam[i];
				if (pOther && pParam)
				{
					if (*pOther != *pParam)
						bDifferent = true;
				}
				else if (pOther || pParam)
				{
					bDifferent = true;
				}
			}
			else if (arCompareToFuncData.pParam[i] != arFuncData.pParam[i])
			{
				bDifferent = true;
			}
		}
		return bDifferent;
	}
	return true;
}

// @f4 0x14072db20  shared/ai/TESParameters.cpp:385
namespace ns_TESParameters_GetParamCount {
extern unsigned char scriptFunctions_0_sParamCount[];

uint32_t TESParameters_GetParamCount(const FUNCTION_DATA* arFuncData)
{
    const uint16_t value1 = arFuncData->iFunction;
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(reinterpret_cast<uintptr_t>(scriptFunctions_0_sParamCount) + ((static_cast<uint64_t>(static_cast<uint32_t>(value1)) + (static_cast<uint64_t>(static_cast<uint32_t>(value1)) * 4) + static_cast<uint64_t>(static_cast<uint32_t>(value1)) + (static_cast<uint64_t>(static_cast<uint32_t>(value1)) * 4)) * 8));
    return static_cast<uint32_t>(value2);
}
}   // namespace ns_TESParameters_GetParamCount

// @f4 0x14072db40  shared/ai/TESParameters.cpp:395
namespace ns_TESParameters_GetParamDataIsRemapped {


// The condition function table (indexed by function id).
extern SCRIPT_FUNCTION scriptFunctions_2[];

// One 8-byte entry of the script parameter type table (indexed by parameter type).  src: reasoned name
struct SCRIPT_PARAM_TYPE_INFO {
    int32_t eType;
    bool bFlag4;
    bool bIsForm;
};
extern SCRIPT_PARAM_TYPE_INFO scriptParameterDefs[];

// How a condition's form parameters are stored.  src: reasoned name
enum CONDITION_PARAM_TYPE {
    CONDITION_PARAM_TYPE_0,
    CONDITION_PARAM_TYPE_1,
    CONDITION_PARAM_TYPE_2
};


class TESParameters {
public:
    static uint32_t GetParamCount(const FUNCTION_DATA& arFuncData) { return scriptFunctions_2[arFuncData.iFunction].sParamCount; }
    static bool GetParamIsTESForm(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        if (arFuncData.iFunction + 0x1000 == 0x1197) return FOScriptFunctions::GetParamIsTESForm(arFuncData, aiParam);
        if (aiParam < GetParamCount(arFuncData)) {
            const int32_t eType = scriptFunctions_2[arFuncData.iFunction].pParameters[aiParam].eParamType;
            if (eType != 0x43) return scriptParameterDefs[eType].bIsForm;
        }
        return false;
    }
    static bool GetParamIsReference(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
    {
        bool bReference = false;
        if (aiParam < GetParamCount(arFuncData)) {
            switch (scriptFunctions_2[arFuncData.iFunction].pParameters[aiParam].eParamType) {
            case 4:
            case 6:
            case 0x18:
            case 0x1a:
                bReference = true;
                break;
            }
        }
        return bReference;
    }
    static bool GetParamDataIsRemapped(const FUNCTION_DATA& arFuncData, uint32_t aiParam, CONDITION_PARAM_TYPE aeParamType);
};

// src: PC_PDB_2019 0x14072db40
bool TESParameters::GetParamDataIsRemapped(const FUNCTION_DATA& arFuncData, uint32_t aiParam, CONDITION_PARAM_TYPE aeParamType)
{
    switch (aeParamType) {
    case CONDITION_PARAM_TYPE_0:
        return false;
    case CONDITION_PARAM_TYPE_1:
        return GetParamIsReference(arFuncData, aiParam);
    case CONDITION_PARAM_TYPE_2:
        if (GetParamIsTESForm(arFuncData, aiParam) && !GetParamIsReference(arFuncData, aiParam)) return false;
        return true;
    }
    return false;
}
}   // namespace ns_TESParameters_GetParamDataIsRemapped

// @f4 0x14072dca0  shared/ai/TESParameters.cpp:420
#pragma push_macro("scriptFunctions")
namespace ns_TESParameters_GetParamIsTESForm {
// TESParameters::GetParamIsTESForm // src: PDB 1.10.155
// Script function tables are addressed relative to the module base: one SCRIPT_FUNCTION entry
// per function id (stride 0x50), one SCRIPT_PARAMETER_DEF entry per SCRIPT_PARAM_TYPE (stride 8).


// src: PDB 1.10.155
typedef int SCRIPT_PARAM_TYPE;


// src: PDB 1.10.155
struct SCRIPT_PARAMETER_DEF
{
    SCRIPT_PARAM_TYPE eParamType;
    bool bCanBeVariable;
    bool bReferencedObject;
};


extern "C" char __ImageBase;
bool __fastcall FOScriptFunctions_GetParamIsTESForm(const FUNCTION_DATA* arFuncData, unsigned int aiParam); // FOScriptFunctions::GetParamIsTESForm // src: PDB 1.10.155

// scriptFunctions // src: PDB 1.10.155
#define scriptFunctions ((SCRIPT_FUNCTION*)((char*)&__ImageBase + 0x36F6DD0))

bool __fastcall TESParameters_GetParamIsTESForm(const FUNCTION_DATA* arFuncData, unsigned int aiParam)
{
    unsigned int iFunction = arFuncData->iFunction;
    if (iFunction + 0x1000 == 0x1197)
        return FOScriptFunctions_GetParamIsTESForm(arFuncData, aiParam);

    if (aiParam < scriptFunctions[iFunction].sParamCount)
    {
        const SCRIPT_PARAMETER* pParameters = scriptFunctions[iFunction].pParameters;
        SCRIPT_PARAM_TYPE eParamType = pParameters[aiParam].eParamType;
        if (eParamType != 0x43)
            return *(const bool*)((const char*)&__ImageBase + eParamType * sizeof(SCRIPT_PARAMETER_DEF) + 0x37110E5); // scriptParameterDefs[eParamType].bReferencedObject
    }
    return false;
}
}   // namespace ns_TESParameters_GetParamIsTESForm
#pragma pop_macro("scriptFunctions")

// @f4 0x14072dd00  shared/ai/TESParameters.cpp:446
namespace ns_TESParameters_GetParamIsReference {
// The lookup table; entries are 0x50 bytes (ten 8-byte words).  src: reasoned name
extern "C" char scriptFunctions_2[];

// One element of the per-entry array.  src: reasoned name
struct Elem
{
    char pad000[0x08];
    int m_i8;  // 0x08
    char pad00c[0x04];
};


// Tests whether the index maps to an allowed value.
// src: reasoned name
bool TESParameters_GetParamIsReference(const FUNCTION_DATA& arFuncData, unsigned int aiParam)
{
    unsigned long long i = (unsigned long long)arFuncData.iFunction * 10;
    char* base = scriptFunctions_2;
    if (aiParam < *(unsigned short*)(base + i * 8 + 0x22))
    {
        unsigned int v = (unsigned int)((Elem*)*(int**)(base + i * 8 + 0x28))[aiParam].m_i8;
        if (v <= 0x1a)
        {
            if (v == 4 || v == 6 || v == 24 || v == 26)
                return true;
        }
    }
    return false;
}
}   // namespace ns_TESParameters_GetParamIsReference

// @f4 0x14072dd50  shared/ai/TESParameters.cpp:471
namespace ns_TESParameters_GetParamIsScriptVariable {
struct SubEntry
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint8_t unknown00C[0x4];
};

struct Record
{
    uint8_t unknown000[0x22];
    uint16_t count;
    uint8_t unknown024[0x4];
    SubEntry* entries;
    uint8_t unknown030[0x20];
};

extern Record scriptFunctions_2[];

bool TESParameters_GetParamIsScriptVariable(uint16_t* arFuncData, unsigned int aiParam)
{
    if (aiParam < scriptFunctions_2[*arFuncData].count &&
        scriptFunctions_2[*arFuncData].entries[aiParam].unknown008 == 0x16)
        return true;
    return false;
}
}   // namespace ns_TESParameters_GetParamIsScriptVariable

// @f4 0x14072dd90  shared/ai/TESParameters.cpp:481
namespace ns_TESParameters_GetParamIsVMScriptVariable {
struct Item
{
    uint8_t  m_auGap00[8];
    uint32_t m_uType;      // 0x08
    uint8_t  m_auGap0c[4];
};

struct TableEntry
{
    uint8_t  m_auGap00[0x22];
    uint16_t m_uCount;     // 0x22
    uint8_t  m_auGap24[4];
    Item*    m_pItems;     // 0x28
    uint8_t  m_auGap30[0x20];
};


extern "C" TableEntry scriptFunctions_2[];

bool TESParameters_GetParamIsVMScriptVariable(const FUNCTION_DATA& arFuncData, uint32_t aiParam)
{
    uint32_t n = arFuncData.iFunction;
    if (aiParam < scriptFunctions_2[n].m_uCount)
    {
        Item* p = scriptFunctions_2[n].m_pItems;
        if (p[aiParam].m_uType == 0x4a)
            return true;
    }
    return false;
}
}   // namespace ns_TESParameters_GetParamIsVMScriptVariable

// @f4 0x14072ddd0  shared/ai/TESParameters.cpp:491
namespace ns_TESParameters_GetParamIsVMRefOrAliasScript {
// One 0x10-byte lookup entry; the compared kind is at +8.  src: reasoned name
struct LookupEntry {
    uint64_t pad00;    // 0x00
    uint32_t kind;     // 0x08
    uint32_t pad0c;    // 0x0c
};

// One 0x50-byte table record: a 16-bit count at +0x22 and the entry array at +0x28.
// src: reasoned name
struct TableRecord {
    uint8_t pad00[0x22];   // 0x00
    uint16_t count;        // 0x22
    uint8_t pad24[4];      // 0x24
    LookupEntry* entries;  // 0x28
    uint8_t pad30[0x20];   // 0x30
};

// The global record table.  src: reasoned name
extern "C" TableRecord scriptFunctions_2[];

// Checks whether the indexed entry in the keyed record has kind 0x53.
// src: reasoned name
bool TESParameters_GetParamIsVMRefOrAliasScript(uint16_t* arFuncData, uint32_t aiParam)
{
    return aiParam < scriptFunctions_2[*arFuncData].count &&
           scriptFunctions_2[*arFuncData].entries[aiParam].kind == 0x53;
}
}   // namespace ns_TESParameters_GetParamIsVMRefOrAliasScript

// @f4 0x14072de10  shared/ai/TESParameters.cpp:501
namespace ns_TESParameters_GetParamIsString {
struct Entry
{
    uint8_t unknown000[8];
    uint32_t unknown008;
    uint8_t unknown00c[4];
};

struct Group
{
    uint8_t unknown000[0x22];
    uint16_t count;
    uint8_t unknown024[4];
    Entry* entries;
    uint8_t unknown030[0x20];
};

extern Group scriptFunctions_2[];

bool TESParameters_GetParamIsString(const uint16_t* arFuncData, uint32_t aiParam)
{
    uint16_t kind = *arFuncData;
    if (aiParam < scriptFunctions_2[kind].count)
    {
        uint32_t value = scriptFunctions_2[kind].entries[aiParam].unknown008;
        if (value == 0 || value == 0x4a || value == 0x53)
            return true;
    }
    return false;
}
}   // namespace ns_TESParameters_GetParamIsString

// @f4 0x14072de60  shared/ai/TESParameters.cpp:513
namespace ns_TESParameters_GetParameter {
// The data a script function call carries: its function index and two parameter slots.
struct Object {
    uint16_t iFunction;
    void* pParam[2];
};

class FUNCTION_DATA {
public:
    static void* GetParameter(const Object& arFuncData, unsigned int auiParam);
};

// One entry of the script function table, keyed by function index.
struct FunctionInfo {
    uint16_t paramCount;
    char unk02[0x4e];
};

extern FunctionInfo scriptFunctions_0_sParamCount[];

// src: PC_PDB_2019 0x14072de60
void* FUNCTION_DATA::GetParameter(const Object& arFuncData, unsigned int auiParam)
{
    void* result = 0;
    if (scriptFunctions_0_sParamCount[arFuncData.iFunction].paramCount <= 2) {
        result = arFuncData.pParam[auiParam];
    } else {
        // More than two parameters: they are packed into the slots.
        switch (auiParam) {
        case 0:
            result = (void*)(uint64_t)*(const uint16_t*)&arFuncData.pParam[0];
            break;
        case 1:
            result = (void*)((uint64_t)arFuncData.pParam[0] >> 16);
            break;
        case 2:
            result = arFuncData.pParam[1];
            break;
        }
    }
    return result;
}
}   // namespace ns_TESParameters_GetParameter

// @f4 0x14072deb0  shared/ai/TESParameters.cpp:540
namespace ns_TESParameters_SetParameter {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// A condition function parameter's description (16 bytes): its type at +0x08.
struct ConditionParamInfo {
    const char* name;   // 00
    uint32_t type;      // 08 (0, 0x4A and 0x53 are strings)
    uint32_t unk0C;     // 0C
};

// A condition function's description (0x50 bytes): the parameter count at +0x22 and the parameters at +0x28.
struct ConditionFunctionInfo {
    char unk00[0x22];              // 00
    uint16_t paramCount;           // 22
    char unk24[0x04];              // 24
    ConditionParamInfo* params;    // 28
    char unk30[0x20];              // 30
};

// A pooled string handle (BSFixedString).
struct ConditionString {
    void* handle;   // 00
};

// A condition's function and its parameters.
struct FUNCTION_DATA {
    uint16_t iFunction;   // 00
    char unk02[0x06];    // 02
    void* params[2];     // 08
};

extern ConditionFunctionInfo scriptFunctions_2[];  // the condition functions

void* operator_new(size_t size);                                      // allocates from the engine heap
ConditionString* BSFixedString_ctor_char(ConditionString* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_operator_assign_2(ConditionString* string, const ConditionString* other);  // BSFixedString's assignment
void BSFixedString_dtor(ConditionString* string);                             // BSFixedString's destructor

// src: reasoned name (sets a condition parameter; the real name is not known yet).
// Sets one parameter of a condition. Functions with more than two parameters pack the first two as 16-bit halves
// and keep the third whole. Otherwise a string parameter keeps its own heap string (made, reassigned or freed when
// the text is empty), and any other parameter is stored as given.
void TESParameters_SetParameter(FUNCTION_DATA& condition, uint32_t auiParam, void* apData)
{
    const uint16_t function = condition.iFunction;
    if (scriptFunctions_2[function].paramCount <= 2) {
        if (auiParam < scriptFunctions_2[function].paramCount) {
            const uint32_t type = scriptFunctions_2[function].params[auiParam].type;
            if (type == 0x4A || type == 0 || type == 0x53) {
                ConditionString** slot = reinterpret_cast<ConditionString**>(&condition.params[auiParam]);
                ConditionString* string = *slot;
                const char* text = static_cast<const char*>(apData);
                if (text && *text) {
                    if (!string) {
                        void* memory = operator_new(sizeof(ConditionString));
                        *slot = memory ? BSFixedString_ctor_char(static_cast<ConditionString*>(memory), text) : NULL;
                    } else {
                        ConditionString temporary;
                        BSFixedString_operator_assign_2(string, BSFixedString_ctor_char(&temporary, text));
                        BSFixedString_dtor(&temporary);
                    }
                } else if (string) {
                    BSFixedString_dtor(string);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Instance_cbuffer.Deallocate(string, false);
                    *slot = NULL;
                }
                return;
            }
        }
        condition.params[auiParam] = apData;
        return;
    }
    switch (auiParam) {
    case 0:
        *reinterpret_cast<uint64_t*>(&condition.params[0]) =
            (*reinterpret_cast<uint64_t*>(&condition.params[0]) & 0xFFFF0000) | static_cast<uint16_t>(reinterpret_cast<uintptr_t>(apData));
        break;
    case 1:
        *reinterpret_cast<uint64_t*>(&condition.params[0]) =
            (*reinterpret_cast<uint64_t*>(&condition.params[0]) & 0xFFFF) | (reinterpret_cast<uint64_t>(apData) << 16);
        break;
    case 2:
        condition.params[1] = apData;
        break;
    }
}
}   // namespace ns_TESParameters_SetParameter

// @f4 0x14072e040  shared/ai/TESParameters.cpp:591
struct Arg1;
struct Arg2;

struct Arg1
{
	unsigned short u0;
};

struct Arg2
{
	unsigned short u0;
};

void TESParameters_SplitParameter(unsigned int auiArg0, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = (unsigned short)auiArg0;
	apArg2->u0 = (unsigned short)((unsigned int)auiArg0 >> 0x10);
}

// @f4 0x14072e060  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESParameters_lambda_9e2c02ee_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14072e070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESParameters_lambda_9e2c02ee_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESParameters_lambda_9e2c02ee_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESParameters_lambda_9e2c02ee_operator_call

// @f4 0x14072e0f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESParameters_lambda_4b05d4aa_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESParameters_lambda_4b05d4aa_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESParameters_lambda_4b05d4aa_operator_call

// @f4 0x14072e170  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESParameters_lambda_e6eae850_operator_call {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    ResourcePriorityQueue& GetPriorityQueue()
    {
        const size_t priorityQueueOffset = 0x200;
        return *reinterpret_cast<ResourcePriorityQueue*>(reinterpret_cast<char*>(this) + priorityQueueOffset);
    }
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool TESParameters_lambda_e6eae850_operator_call(Resource* const& entry) const;
};

bool SetResourcePriority::TESParameters_lambda_e6eae850_operator_call(Resource* const& aHandle) const
{
    Resource* resource = aHandle;
    if (resource)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace ns_TESParameters_lambda_e6eae850_operator_call

// @f4 0x14072e200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESParameters_lambda_f28db584_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESParameters_lambda_f28db584_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESParameters_lambda_f28db584_operator_call

// @f4 0x14072e220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESParameters_lambda_f28db584_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESParameters_lambda_f28db584_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESParameters_lambda_f28db584_helper_func_cdecl

// @f4 0x14072e250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESParameters_lambda_62537c59_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool TESParameters_lambda_62537c59_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_TESParameters_lambda_62537c59_operator_call

// @f4 0x14072e2a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESParameters_lambda_62537c59_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESParameters_lambda_62537c59_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESParameters_lambda_62537c59_helper_func_cdecl

// @f4 0x14072e320  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESParameters_lambda_ddb6788f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESParameters_lambda_ddb6788f_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESParameters_lambda_ddb6788f_operator_call

// @f4 0x14072e370  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESParameters_lambda_ddb6788f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESParameters_lambda_ddb6788f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESParameters_lambda_ddb6788f_helper_func_cdecl

// @f4 0x142a63a20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESParameters {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESParameters();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESParameters()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESParameters);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESParameters

// @f4 0x142a63a30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESParameters {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESParameters();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESParameters()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESParameters);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESParameters

// @f4 0x142a63a40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESParameters {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESParameters();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESParameters()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESParameters);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESParameters

// @f4 0x142a63a50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESParameters {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESParameters();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESParameters()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESParameters);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESParameters

// @f4 0x142a63a60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESParameters {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESParameters();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESParameters()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESParameters);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESParameters

// @f4 0x142a63a70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESParameters[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESParameters()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESParameters, 0);
}

// @f4 0x142a63a80  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESParameters {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_TESParameters;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_TESParameters();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_TESParameters()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_TESParameters, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_TESParameters);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_TESParameters

// @f4 0x142a63ab0  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESParameters {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_TESParameters[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_TESParameters();

void init_BSScript_Constants_sEmptyStateNameC_TESParameters()
{
    BSFixedString_ctor_char(sEmptyStateNameC_TESParameters, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_TESParameters);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_TESParameters

// @f4 0x142a63ae0  bsscript/bsscriptconstants.h:45
struct BSFixedString;
extern BSFixedString sSelfVarNameC_TESParameters;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_TESParameters();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_TESParameters()
{
    BSFixedString_ctor_char(&sSelfVarNameC_TESParameters, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_TESParameters);
}

// @f4 0x142a63b10  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_TESParameters {
struct BSFixedString;
extern BSFixedString sStateVarNameC_TESParameters;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_TESParameters();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_TESParameters()
{
    BSFixedString_ctor_char(&sStateVarNameC_TESParameters, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_TESParameters);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_TESParameters

// @f4 0x142a63b40  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESParameters {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_TESParameters[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESParameters();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESParameters()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_TESParameters, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESParameters);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_TESParameters

// @f4 0x142a63b70  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_TESParameters {
struct BSFixedString;
extern BSFixedString sUserFlagConditional_TESParameters;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_ScriptShared_sUserFlagConditional_TESParameters();
int atexit_atonexit(void (*function)());

// Builds the global "conditional" string and schedules its release.  src: STRING "conditional"
int init_ScriptShared_sUserFlagConditional_TESParameters()
{
    BSFixedString_ctor_char(&sUserFlagConditional_TESParameters, "conditional");
    return atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_TESParameters);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_TESParameters

// @f4 0x142bbd0b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESParameters {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESParameters()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESParameters

// @f4 0x142bbd0c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESParameters {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESParameters()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESParameters

// @f4 0x142bbd0d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESParameters {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESParameters()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESParameters

// @f4 0x142bbd0e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESParameters {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESParameters()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESParameters

// @f4 0x142bbd0f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESParameters {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESParameters()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESParameters

// @f4 0x142bbd100
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESParameters {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_TESParameters;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_TESParameters() { BSFixedString_dtor(&sBaseObjectNameC_TESParameters); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_TESParameters

// @f4 0x142bbd110
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESParameters {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_TESParameters;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_TESParameters() { BSFixedString_dtor(&sEmptyStateNameC_TESParameters); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_TESParameters

// @f4 0x142bbd120
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESParameters {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_TESParameters;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_TESParameters() { BSFixedString_dtor(&sSelfVarNameC_TESParameters); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_TESParameters

// @f4 0x142bbd130
namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESParameters {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_TESParameters;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_TESParameters() { BSFixedString_dtor(&sStateVarNameC_TESParameters); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_TESParameters

// @f4 0x142bbd140
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESParameters {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_TESParameters;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESParameters() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_TESParameters); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_TESParameters

// @f4 0x142bbd150
namespace ns_atexit_ScriptShared_sUserFlagConditional_TESParameters {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_TESParameters;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_TESParameters() { BSFixedString_dtor(&sUserFlagConditional_TESParameters); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_TESParameters
