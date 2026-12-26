// src/f4staging/f4blk_1402f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "Setting.h"

// @f4 0x1402f2030
namespace f4m_1402f2030 {
// Layouts and names follow the build's type information for BGSMod_Object.obj (src: PDB 1.10.155).

struct BaseFormComponent
{
    virtual ~BaseFormComponent();                                          // 00
    virtual unsigned int GetFormComponentType() const;                     // 01
    virtual void InitializeDataComponent();                                // 02
    virtual void ClearDataComponent();                                     // 03
    virtual void InitComponent(void* a_form);                              // 04
    virtual void CopyComponent(BaseFormComponent* a_copy, void* a_owner);  // 05
    virtual void CopyComponent(BaseFormComponent* a_copy);                 // 06
};

struct TESForm : BaseFormComponent
{
    char pad08[0x18];
};

struct TESFullName : BaseFormComponent
{
    char pad08[0x08];
};

struct TESDescription : BaseFormComponent
{
    char pad08[0x10];
};

struct TESModel : BaseFormComponent
{
    BSFixedString cModel;             // 08
    void* pTexturesA;                 // 10
    void* pMaterialsA;                // 18
    void* pAddonsA;                   // 20
    unsigned char uiNumTextures;      // 28
    unsigned char uiNumTexturesSRGB;  // 29
    unsigned char uiNumAddons;        // 2A
    unsigned char NumMaterials;       // 2B
    unsigned char cFlags;             // 2C

    virtual const char* GetModel() const;        // 07
    virtual void SetModel(const char* a_model);  // 08
    virtual void* GetAsModelMaterialSwap();      // 09
};

struct BGSModelMaterialSwap : TESModel
{
    void* swapForm;             // 30
    float colorRemappingIndex;  // 38
};

template <unsigned int N>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[N];  // 000
};

template <unsigned int N>
struct __declspec(align(16)) BSStringT : FixedLengthMemoryManagementPol<N>
{
    char* pString;           // 108
    unsigned short sLen;     // 110
    unsigned short sMaxLen;  // 112

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

template <unsigned int N>
struct BSStaticStringT : BSStringT<N>
{
};

unsigned int FUN_141b42170(const BSFixedString* a_string);  // BSFixedString::QLength
const char* FUN_141b41fe0(const BSFixedString* a_string);   // BSFixedString::QString
void FUN_14003b0a0(BSStaticStringT<260>* a_string, const char* a_source, unsigned int a_length);
void FUN_141b458a0(const char* a_path, BSStaticStringT<260>* a_pathWithoutExtension, BSStaticStringT<260>* a_extension);
int FUN_1400431d0(char* a_buffer, unsigned int a_size, const char* a_format, ...);  // BSsprintf

extern BSFixedString DAT_1458e3070;  // BGSMod::Attachment::FirstPersonSuffix
extern const char DAT_142c4bb83[];   // ""
extern const char DAT_142c4e2f8[];   // "%s%s%s"

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    char FUN_1402f2030(char* asBuffer, unsigned int auiBufferSize);  // src: PDB 1.10.155
};
}
}

// Builds the first-person model name from the model path without its extension, the first-person
// suffix and the extension.
char BGSMod::Attachment::Mod::FUN_1402f2030(char* asBuffer, unsigned int auiBufferSize)
{
    if (FUN_141b42170(&this->cModel) != 0)
    {
        BSStaticStringT<260> filenameWithExtension;
        BSStaticStringT<260> pathWithoutExtension;
        BSStaticStringT<260> extension;

        FUN_14003b0a0(&filenameWithExtension, this->GetModel(), 0);
        FUN_141b458a0(this->GetModel(), &pathWithoutExtension, &extension);

        const char* pathPart = DAT_142c4bb83;
        const char* extensionPart = pathPart;
        if (extension.pString != nullptr)
            extensionPart = extension.pString;

        const char* suffix = FUN_141b41fe0(&DAT_1458e3070);
        if (pathWithoutExtension.pString != nullptr)
            pathPart = pathWithoutExtension.pString;

        FUN_1400431d0(asBuffer, auiBufferSize, DAT_142c4e2f8, pathPart, suffix, extensionPart);
        return 1;
    }
    return 0;
}
}   // namespace f4m_1402f2030

// @f4 0x1402f2150
namespace f4m_1402f2150 {
// Layouts and names follow the build's type information for BGSMod_Object.obj (src: PDB 1.10.155).

struct BaseFormComponent
{
    virtual ~BaseFormComponent();                                          // 00
    virtual unsigned int GetFormComponentType() const;                     // 01
    virtual void InitializeDataComponent();                                // 02
    virtual void ClearDataComponent();                                     // 03
    virtual void InitComponent(void* a_form);                              // 04
    virtual void CopyComponent(BaseFormComponent* a_copy, void* a_owner);  // 05
    virtual void CopyComponent(BaseFormComponent* a_copy);                 // 06
};

struct TESForm : BaseFormComponent
{
    char pad08[0x18];
};

struct TESFullName : BaseFormComponent
{
    char pad08[0x08];
};

struct TESDescription : BaseFormComponent
{
    char pad08[0x10];
};

struct TESModel : BaseFormComponent
{
    BSFixedString cModel;             // 08
    void* pTexturesA;                 // 10
    void* pMaterialsA;                // 18
    void* pAddonsA;                   // 20
    unsigned char uiNumTextures;      // 28
    unsigned char uiNumTexturesSRGB;  // 29
    unsigned char uiNumAddons;        // 2A
    unsigned char NumMaterials;       // 2B
    unsigned char cFlags;             // 2C

    virtual const char* GetModel() const;        // 07
    virtual void SetModel(const char* a_model);  // 08
    virtual void* GetAsModelMaterialSwap();      // 09
};

struct BGSModelMaterialSwap : TESModel
{
    void* swapForm;             // 30
    float colorRemappingIndex;  // 38
};

template <unsigned int N>
struct FixedLengthMemoryManagementPol
{
    char pMemberString[N];  // 000
};

template <unsigned int N>
struct __declspec(align(16)) BSStringT : FixedLengthMemoryManagementPol<N>
{
    char* pString;           // 108
    unsigned short sLen;     // 110
    unsigned short sMaxLen;  // 112

    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
};

template <unsigned int N>
struct BSStaticStringT : BSStringT<N>
{
};

unsigned int FUN_141b42170(const BSFixedString* a_string);  // BSFixedString::QLength
const char* FUN_141b41fe0(const BSFixedString* a_string);   // BSFixedString::QString
void FUN_14003b0a0(BSStaticStringT<260>* a_string, const char* a_source, unsigned int a_length);
void FUN_141b458a0(const char* a_path, BSStaticStringT<260>* a_pathWithoutExtension, BSStaticStringT<260>* a_extension);
int FUN_1400431d0(char* a_buffer, unsigned int a_size, const char* a_format, ...);  // BSsprintf

extern BSFixedString DAT_1458e3068;  // BGSMod::Attachment::FirstPersonSuffix
extern const char DAT_142c4bb83[];   // ""
extern const char DAT_142c4e2f8[];   // "%s%s%s"

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    char GetFirstPersonModel(char* asBuffer, unsigned int auiBufferSize);  // src: PDB 1.10.155
};
}
}

// Builds the first-person model name from the model path without its extension, the first-person
// suffix and the extension.
char BGSMod::Attachment::Mod::GetFirstPersonModel(char* asBuffer, unsigned int auiBufferSize)
{
    if (FUN_141b42170(&this->cModel) != 0)
    {
        BSStaticStringT<260> filenameWithExtension;
        BSStaticStringT<260> pathWithoutExtension;
        BSStaticStringT<260> extension;

        FUN_14003b0a0(&filenameWithExtension, this->GetModel(), 0);
        FUN_141b458a0(this->GetModel(), &pathWithoutExtension, &extension);

        const char* pathPart = DAT_142c4bb83;
        const char* extensionPart = pathPart;
        if (extension.pString != nullptr)
            extensionPart = extension.pString;

        const char* suffix = FUN_141b41fe0(&DAT_1458e3068);
        if (pathWithoutExtension.pString != nullptr)
            pathPart = pathWithoutExtension.pString;

        FUN_1400431d0(asBuffer, auiBufferSize, DAT_142c4e2f8, pathPart, suffix, extensionPart);
        return 1;
    }
    return 0;
}
}   // namespace f4m_1402f2150

// @f4 0x1402f2270
namespace f4m_1402f2270 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0xc2];
	unsigned int uc2;
	unsigned char uc6;
};
#pragma pack(pop)



void FUN_1402f2270(Object* apThis)
{
	apThis->uc6 = apThis->uc6 & 0xfc;
	apThis->uc2 = 0;
}
}   // namespace f4m_1402f2270

// @f4 0x1402f2290
namespace f4m_1402f2290 {
// src: PC_PDB_2019 0x1402f2290
class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};
extern MemoryManager DAT_1438cc980; // MemoryManager::GetSingleton()::cbuffer
extern unsigned int DAT_1438cce00;  // MemoryManager::GetSingleton()::uiinitFence
inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

namespace BSCRC32 { void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed); }

class TESForm
{
public:
    virtual ~TESForm();
    virtual void ClearData();
    char pad08[0x18];
};

template <int N> struct BGSTypedKeywordValue { unsigned short usIndex; };
template <int N> struct BGSTypedKeywordValueArray
{
    static void Free_1402f2290(void* apData) { MemoryManager::GetSingleton().Deallocate(apData, false); }
    void Clear()
    {
        Free_1402f2290(pData);
        pData = 0;
        uiSize = 0;
    }
    BGSTypedKeywordValue<N>* pData; // +0x00
    unsigned int uiSize;            // +0x08
};

namespace BGSMod { namespace Attachment {

class Mod;

// the global mod association map (a BSTHashMap<const Mod*, ...>), bound field by field
struct ModMapEntry_1402f2290
{
    const Mod* pKey;
    void* pValue;
    ModMapEntry_1402f2290* pNext;
};
extern unsigned int DAT_1436e214c;              // capacity
extern unsigned int DAT_1436e2150;              // free count
extern ModMapEntry_1402f2290* DAT_1436e2158;    // end-of-chain sentinel
extern ModMapEntry_1402f2290* DAT_1436e2168;    // entries

static __forceinline void RemoveModAssociation_1402f2290(const Mod* apKey)
{
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)apKey, 0);
    if (!DAT_1436e2168)
        return;
    ModMapEntry_1402f2290* pEntry = &DAT_1436e2168[uiCRC & (DAT_1436e214c - 1)];
    if (!pEntry->pNext)
        return;
    ModMapEntry_1402f2290* pPrev = 0;
    do
    {
        if (pEntry->pKey == apKey)
        {
            ModMapEntry_1402f2290* pNext = pEntry->pNext;
            if (pNext == DAT_1436e2158)
            {
                if (pPrev)
                    pPrev->pNext = DAT_1436e2158;
                pEntry->pNext = 0;
            }
            else
            {
                pEntry->pNext = 0;
                memcpy_s(pEntry, sizeof(ModMapEntry_1402f2290), pNext, sizeof(ModMapEntry_1402f2290));
                pNext->pNext = 0;
            }
            ++DAT_1436e2150;
            return;
        }
        pPrev = pEntry;
        pEntry = pEntry->pNext;
    } while (pEntry != DAT_1436e2158);
}

class Mod : public TESForm
{
public:
    virtual void ClearData();
private:
    void FreeModAssociationArray() const;
public:
    char pad20[0x90];
    BGSTypedKeywordValueArray<4> FilterKeywords; // +0xb0
    BGSTypedKeywordValue<2> pAttachPoint;        // +0xc0
    unsigned char cTargetFormType;               // +0xc2
    unsigned char cMaxRank;                      // +0xc3
    unsigned char cLvlsPerTierScaledOffset;      // +0xc4
    char cPriority;                              // +0xc5
    bool bOptional : 1;                          // +0xc6
    bool bChildrenExclusive : 1;
};

void Mod::ClearData()
{
    bOptional = false;
    bChildrenExclusive = false;
    pAttachPoint.usIndex = 0xffff;
    cTargetFormType = 0;
    cMaxRank = 0;
    cLvlsPerTierScaledOffset = 0;
    cPriority = 0;
    FreeModAssociationArray();
    RemoveModAssociation_1402f2290(this);
    FilterKeywords.Clear();
    TESForm::ClearData();
}

} }
}   // namespace f4m_1402f2290

// @f4 0x1402f23b0
namespace f4m_1402f23b0 {
struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned char threadFileMap[0x30];
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};

struct FormDataBuffer
{
    unsigned char* data;
    uint32_t size;
    unsigned char* cursor;
    uint16_t version;
};

struct FormConfig
{
    void* keywords;
    uint64_t keywordStorage;
    struct Attachments {
        uint32_t storage, count;
        Attachments() : storage(0), count(0) {}
    } attachments;
    uint8_t flags;
    uint8_t category;
    uint8_t subtype;
    uint8_t hasKeywords;
    uint8_t hasAttachments;
};

struct ScratchChunk
{
    void* data;
};

struct FullNameComponent
{
    void** dispatch;
    const char* name;
};

struct DescriptionComponent
{
    void** dispatch;
    uint64_t descriptionOffset;
    uint64_t descriptionLength;
};

struct ModelComponent
{
    void** dispatch;
    const char* modelPath;
    void* textures;
    void* materials;
    void* alternateTextures;
    uint64_t materialSwap;
    uint64_t colorRemapIndex;
    float colorRemapScale;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};

struct KeywordData
{
    void* keywords;
    uint32_t count;
};

struct AttachParentData
{
    void* parents;
    uint32_t count;
    uint32_t capacity;
    void* parentNames;
};

struct TemplateData
{
    void* templates;
    uint32_t count;
    uint32_t capacity;
};

struct ObjectData
{
    uint16_t types;
    uint8_t category;
    uint8_t soundType;
    uint8_t attachmentType;
    uint8_t templateFlags;
    uint8_t stateFlags;
};

struct LoadableObject : ObjectForm, FullNameComponent, DescriptionComponent, ModelComponent
{
    KeywordData keywords;
    AttachParentData attachParents;
    TemplateData templates;
    ObjectData objectData;

    bool FUN_1402f23b0(PluginFile* file);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_140154520(LoadableObject*, PluginFile*);
void FUN_140153d70(LoadableObject*, bool);
int32_t FUN_1401316e0(PluginFile*);
bool FUN_140131730(PluginFile*);
bool FUN_1401317f0(PluginFile*, void*, uint32_t);
void FUN_140154230(LoadableObject*, PluginFile*);
void FUN_14014fc20(DescriptionComponent*, PluginFile*);
void FUN_141b47f50(FormDataBuffer*);
void FUN_141b47fb0(FormDataBuffer*);
void FUN_14004e630(KeywordData*);
void FUN_1402f1740(FormConfig*, FormDataBuffer*);
void FUN_1402f1af0(LoadableObject*, FormConfig*);
void FUN_1402f69b0(ObjectData*, FormDataBuffer*, LoadableObject*);
void FUN_140047740(AttachParentData*, FormDataBuffer*, LoadableObject*);
void FUN_14004b120(KeywordData*, FormDataBuffer*);
void FUN_1401600f0(ModelComponent*, PluginFile*);
void FUN_141b0ecc0(ScratchChunk*, uint64_t, uint64_t);
void FUN_141b0ed40(ScratchChunk*);
void FUN_140159870(FullNameComponent*, PluginFile*);
void* FUN_1402f3610(LoadableObject*);
void FUN_1402f6d60(void*, PluginFile*, LoadableObject*);
void FUN_1402f1e50(LoadableObject*, uint64_t);
void FUN_1402f6bc0(TemplateData*, PluginFile*, LoadableObject*);
void FUN_140048f80(ObjectData*, uint32_t, LoadableObject*);
void FUN_140047620(AttachParentData*, PluginFile*, LoadableObject*);
void FUN_140051400(void*, PluginFile*);
void FUN_1401544d0(LoadableObject*, PluginFile*);

enum SubrecordType
{
    kVMAD = 0x44414d56,
    kDESC = 0x43534544,
    kMODC = 0x43444f4d,
    kDATA = 0x41544144,
    kNAM1 = 0x314d414e,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kFULL = 0x4c4c5546,
    kMNAM = 0x4d414e4d,
    kLNAM = 0x4d414e4c,
    kFNAM = 0x4d414e46,
    kANAM = 0x4d414e41,
    kPNAM = 0x4d414e50,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kMODS = 0x53444f4d,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450
};

struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

bool LoadableObject::FUN_1402f23b0(PluginFile* file)
{
    FUN_140154520(this, file);
    FUN_140153d70(this, false);

    int32_t chunk = FUN_1401316e0(file);


    typedef void (*ReadComponent)(LoadableObject*, PluginFile*);
    typedef void (*SetEditorID)(LoadableObject*, const char*);
    typedef void* (*GetObjectTemplate)(LoadableObject*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            FUN_140154230(this, file);
            break;
        case kDESC:
            FUN_14014fc20(static_cast<DescriptionComponent*>(this), file);
            break;
        case kMODC: {
            float colorRemap = 0.0f;
            FUN_1401317f0(file, &colorRemap, sizeof(colorRemap));
            static_cast<ModelComponent*>(this)->colorRemapScale = colorRemap;
            break;
        }
        case kDATA: {
            const uint32_t size = file->chunkSize;
            if (size > 4) {
                FormDataBuffer buffer;
                buffer.size = size;
                FUN_141b47f50(&buffer);
                buffer.cursor = buffer.data;
                buffer.version = file->formVersion;
                FUN_1401317f0(file, buffer.data, buffer.size);
                if (file->formVersion < 53)
                    buffer.cursor += 4;
                FUN_14004e630(&keywords);
                FormConfig config = {0, 0, FormConfig::Attachments(), 43, 0, 0, 0, 0};
                FUN_1402f1740(&config, &buffer);
                FUN_1402f1af0(this, &config);
                FUN_1402f69b0(&objectData, &buffer, this);
                FUN_140047740(&attachParents, &buffer, this);
                FUN_14004b120(&keywords, &buffer);
                FUN_141b47fb0(&buffer);
            }
            break;
        }
        case kNAM1:
            FUN_1401317f0(file, &objectData.templateFlags, sizeof(objectData.templateFlags));
            break;
        case kMODD:
        case kMODL:
        case kMODT:
        case kMOSD:
            FUN_1401600f0(static_cast<ModelComponent*>(this), file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            FUN_141b0ecc0(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            FUN_1401317f0(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            FUN_141b0ed40(&text);
            context.Leave();
            break;
        }
        case kFULL:
            FUN_140159870(static_cast<FullNameComponent*>(this), file);
            break;
        case kMNAM:
            FUN_1402f6d60(FUN_1402f3610(this), file, this);
            break;
        case kLNAM: {
            uint64_t linkedID = 0;
            uint32_t formID = 0;
            if (FUN_1401317f0(file, &formID, sizeof(formID)))
                linkedID = formID;
            FUN_1402f1e50(this, linkedID);
            break;
        }
        case kFNAM:
            FUN_1402f6bc0(&templates, file, this);
            break;
        case kANAM: {
            uint32_t attachmentID = 0;
            FUN_1401317f0(file, &attachmentID, sizeof(attachmentID));
            FUN_140048f80(&objectData, attachmentID, this);
            break;
        }
        case kPNAM:
            FUN_140047620(&attachParents, file, this);
            break;
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                FUN_140051400(objectTemplate, file);
            break;
        }
        case kMODS: {
            uint32_t materialSwapID = 0;
            FUN_1401317f0(file, &materialSwapID, sizeof(materialSwapID));
            static_cast<ModelComponent*>(this)->colorRemapIndex = materialSwapID;
            break;
        }
        case kSTCP:
            FUN_1401544d0(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }

    return true;
}
}   // namespace f4m_1402f23b0

// @f4 0x1402f2890
namespace f4m_1402f2890 {
class TESFile;  // src: RTTI
class TESObjectMISC;

void SetDwordBitAt10Mask8(uint32_t* a_object, bool a_set);

class TESForm  // src: RTTI
{
public:
	virtual ~TESForm();

	TESFile* GetFile(int32_t a_index);
	static void AddCompileIndex(uint32_t& a_formID, TESFile* a_file);
	static TESForm* GetFormByNumericID(uint32_t a_formID);

	uint64_t unk08;      // 08
	uint32_t formFlags;  // 10
	uint32_t formID;     // 14
};

namespace BGSMod
{
	namespace Attachment
	{
		class Mod;
	}

	class Container  // src: RTTI
	{
		friend class Attachment::Mod;

	protected:
		void Init(TESForm* a_owner);
	};
}

class TESObjectMISC : public TESForm  // src: RTTI
{
public:
	void SetDefaultMod(BGSMod::Attachment::Mod* a_mod);
};

class TESFullName  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08(uint32_t a_arg);  // 40

	BSFixedString fullName;  // 08
};

namespace BGSMod
{
	namespace Attachment
	{
		class Mod : public TESForm  // src: RTTI
		{
		public:
			TESObjectMISC* GetLooseMod() const;
			void SetLooseMod(TESObjectMISC* a_misc);
			void FUN_1402f2890();

			bool IsInitialized() const { return ((formFlags >> 3) & 1) != 0; }
			bool HasNameFlag() const { return ((formFlags >> 7) & 1) != 0; }

			uint8_t     unk18[0x30];
			TESFullName name;       // 48
			uint8_t     unk58[0x30];
			Container   container;  // 88
		};
	}
}

void BGSMod::Attachment::Mod::FUN_1402f2890()
{
	if (IsInitialized())
		return;
	container.Init(this);
	TESObjectMISC* looseMod = GetLooseMod();
	if (looseMod) {
		uint32_t formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(looseMod));
		if (formID) {
			AddCompileIndex(formID, GetFile(-1));
			looseMod = dynamic_cast<TESObjectMISC*>(GetFormByNumericID(formID));
		}
		if (looseMod) {
			looseMod->formFlags |= 0x80;
			looseMod->SetDefaultMod(this);
		}
		SetLooseMod(looseMod);
	}
	if (HasNameFlag() && name.fullName.QLength())
		name.Unk08(0);
	SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(this), true);
}
}   // namespace f4m_1402f2890

// @f4 0x1402f2980
namespace f4m_1402f2980 {
class BGSKeyword;
class TBO_InstanceData;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return (size == 0) ? NULL : static_cast<T*>(data); }
    T* end() const { return (size == 0) ? NULL : static_cast<T*>(data) + size; }
};

class TESObject : public TESForm {
};

namespace BGSMod {
    namespace Template {
        class Items : public BaseFormComponent {
        public:
            void* aData[3];
        };
    }

    class Container {
    public:
        void* pEntries;
        unsigned int uiCount;
    };

    namespace Attachment {
        class Mod;
    }
}

class BGSPreviewTransform {
public:
    void* pTransform;
    void* pPad;
};

class BGSSoundTagComponent : public BaseFormComponent {
};

class TESBoundObject : public TESObject {
public:
    struct BOUND_DATA {
        short sBoundMin[3];
        short sBoundMax[3];
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() {}
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

class BGSKeyword : public TESForm {
};

struct BSString {
    const char* pData;
    unsigned short usLen;
    unsigned short usMaxLen;
};

class TESGlobal : public TESForm {
public:
    BSString FormEditorID;
    float fValue;
};

class BGSListForm : public TESForm {
public:
    TESForm* GetItemAtIndex(unsigned int auiIndex);
    unsigned int QSizeOfArray() const;

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<unsigned int, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    unsigned int iScriptAddedFormCount;
};

template <int Type>
class BGSTypedKeywordValue {
public:
    unsigned short usKeywordIndex;
};

template <int Type>
class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;

    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};

class TESFullName : public BaseFormComponent {
public:
    const char* cFullName;
};

class TESDescription : public BaseFormComponent {
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    void* pText;
};

class BGSModelMaterialSwap : public BaseFormComponent {
public:
    void* aData[7];
};

class BGSAttachParentArray : public BaseFormComponent {
public:
    BGSTypedKeywordValueArray<2> Keywords;
};

class BGSMod::Attachment::Mod :
    public TESForm,
    public TESFullName,
    public TESDescription,
    public BGSModelMaterialSwap,
    public BGSMod::Container {
public:
    static unsigned char CalculateRankForPlayerMadeMod(const TESBoundObject& arObject, const BGSMod::Attachment::Mod& arMod);

    BGSAttachParentArray AttachParents;
    BGSTypedKeywordValueArray<4> FilterKeywords;
    BGSTypedKeywordValue<2> pAttachPoint;
    unsigned char cTargetFormType;
    unsigned char cMaxRank;
    unsigned char cLvlsPerTierScaledOffset;
    char cPriority;
    bool bOptional : 1;
    bool bChildrenExclusive : 1;
};

extern BGSListForm* DAT_1458e3018;
extern BGSListForm* DAT_1458e3050;
extern const unsigned int DAT_1436e1fe0;

// src: PC_PDB_2019 0x1402f2980
unsigned char BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(const TESBoundObject& arObject, const BGSMod::Attachment::Mod& arMod) {
    unsigned int uiRank = 0;
    BGSListForm* pKeywordList = DAT_1458e3018;
    BGSListForm* pGlobalList = DAT_1458e3050;

    if (pKeywordList && pGlobalList && pKeywordList->QSizeOfArray() == pGlobalList->QSizeOfArray()) {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(const_cast<TESBoundObject*>(&arObject));
        unsigned int uiIndex = 0;
        TESForm** pIt = pKeywordList->ArrayOfForms.begin();
        TESForm** pEnd = pKeywordList->ArrayOfForms.end();
        for (; pIt != pEnd; ++pIt, ++uiIndex) {
            TESForm* pForm = *pIt;
            if (pForm && pForm->cFormType == 4) {
                BGSKeyword* pKeyword = static_cast<BGSKeyword*>(pForm);
                TESForm* pGlobalForm = pGlobalList->GetItemAtIndex(uiIndex);
                if (pGlobalForm && pGlobalForm->cFormType == 0xB) {
                    if (pKeywordForm && pKeywordForm->HasKeyword(pKeyword, NULL)) {
                        uiRank += static_cast<int>(static_cast<TESGlobal*>(pGlobalForm)->fValue);
                    } else if (arMod.FilterKeywords.HasKeyword(pKeyword)) {
                        uiRank += static_cast<int>(static_cast<TESGlobal*>(pGlobalForm)->fValue);
                    }
                }
            }
        }
    }

    unsigned int uiMax = (uiRank < DAT_1436e1fe0) ? uiRank : DAT_1436e1fe0;
    return static_cast<unsigned char>((uiMax > 1) ? uiMax : 1);
}
}   // namespace f4m_1402f2980

// @f4 0x1402f2ac0
namespace f4m_1402f2ac0 {
uint64_t FUN_1402f46d0(uint64_t, uint32_t, uint64_t);

extern uint64_t DAT_1458cf080;

void FUN_1402f2ac0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    if (arg1 == 0) {
        return;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
    if (value1 != 0x23) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value2 >> 7)) & 1) == 0) {
        return;
    }
    localState1.value1 = arg1;
    const uint64_t value4 = DAT_1458cf080;
    localState1.value2 = arg2;
    FUN_1402f46d0(value4, 0x90, reinterpret_cast<uintptr_t>(&localState1));
    return;
}
}   // namespace f4m_1402f2ac0

// @f4 0x1402f2b10
namespace f4m_1402f2b10 {
class BGSKeyword;
template <class First, class Second> struct BSTTuple;
class BGSMaterialSwap;

// src: reasoned, object template component lookup by chunk ID.
extern "C" BaseFormComponent* FUN_140154b60(TESForm* apForm, unsigned int auiSignature);

namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12de0
    int Int(int aiMin, int aiMax);
}

// src: reasoned, default tier spacing, spacing increment, roll widths, and rank limit.
extern "C" unsigned int DAT_1436e1f80;
extern "C" unsigned char DAT_1436e1f98;
extern "C" SETTING_VALUE DAT_1436e1fb0;
extern "C" SETTING_VALUE DAT_1436e1fc8;
extern "C" unsigned char DAT_1436e1fe0;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{};

// src: PC_PDB_2019, instance filter layout.
struct INSTANCE_FILTER
{
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int>> KeywordChanceA;
};

// src: reasoned, form components and sizes from the Mod layout.
class TESFullName : public BaseFormComponent
{
    BSFixedString cFullName;
};

class TESDescription : public BaseFormComponent
{
    TESFile* pDescriptionFile;
    unsigned int uiDescriptionOffset;
    unsigned int uiDescriptionText;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
    BSFixedString cModel;
    const void* pTextureFiles;
    const void* pModelMaterials;
    const void* pModelAddons;
    unsigned int uiModelFlags;
    BGSMaterialSwap* pMaterialSwap;
    float fColorRemappingIndex;
};

class BGSAttachParentArray : public BaseFormComponent
{
    BGSKeyword** pKeywords;
    unsigned int uiKeywordCount;
};

template <int Kind>
class BGSTypedKeywordValue
{
    unsigned short sKeywordIndex;
};

template <int Kind>
class BGSTypedKeywordValueArray
{
    BGSTypedKeywordValue<Kind>* pKeywords;
    unsigned int uiKeywordCount;
};

namespace BGSMod
{
    // src: reasoned, attachment and property data for a mod container.
    class Container
    {
        struct Data;
        Data* pData;
        TESForm* pForm;
    };

    namespace Attachment
    {
        // src: PC_PDB_2019, Mod layout.
        class Mod : public TESForm,
                    public TESFullName,
                    public TESDescription,
                    public BGSModelMaterialSwap,
                    public Container
        {
            BGSAttachParentArray AttachParents;
            BGSTypedKeywordValueArray<4> FilterKeywords;
            BGSTypedKeywordValue<2> pAttachPoint;
            unsigned char cTargetFormType;
            unsigned char cMaxRank;
            unsigned char cLvlsPerTierScaledOffset;
            char cPriority;
            bool bOptional : 1;
            bool bChildrenExclusive : 1;

        public:
            static unsigned char CalculateModRank(
                TESForm* apForm, Mod& arMod, const INSTANCE_FILTER& arFilter, bool abEpic);
        };
    }
}

// src: reasoned, level threshold obtained by summing the tier lengths.
static inline unsigned int GetLevelThreshold(
    unsigned char acRank, int aiLevelsPerTier, unsigned char acScaledOffset)
{
    unsigned int uiThreshold = 0;
    unsigned char cRank = acRank;
    if (acRank > 1)
        uiThreshold = aiLevelsPerTier * (acRank - 1);
    if (acRank > 2)
    {
        do
        {
            uiThreshold += acScaledOffset * (cRank-- - 2);
        } while (cRank > 2);
    }
    return uiThreshold;
}

// src: reasoned, random rank within the tiers below the limit, at least 1.
static inline unsigned char RollRank(unsigned char cRankLimit, unsigned char cTiers)
{
    if (cTiers != 0 && cRankLimit != 0)
    {
        const unsigned char cRoll = static_cast<unsigned char>(BSRandom::Int(cRankLimit - cTiers, cRankLimit) + 1);
        if (cRoll > 1)
            return cRoll;
    }
    return 1;
}

// src: PC_PDB_2019 0x1402f2b10
unsigned char BGSMod::Attachment::Mod::CalculateModRank(
    TESForm* apForm, Mod& arMod, const INSTANCE_FILTER& arFilter, bool abEpic)
{
    unsigned char cResult = 1;
    // src: modding community, form flag for a non-playable object mod.
    if (!(static_cast<unsigned char>(arMod.iFormFlags >> 7) & 1))
    {
        const BaseFormComponent* pComponent = apForm ? FUN_140154b60(apForm, 'TJBO') : 0;
        unsigned int uiLevel = arFilter.uiLevelOverride;
        if (!pComponent || arFilter.cTierStartLevel == 0 || uiLevel >= arFilter.cTierStartLevel)
        {
            if (pComponent)
                uiLevel -= arFilter.cTierStartLevel;

            unsigned char cAltLevels = arFilter.cAltLevelsPerTier;
            int iPerTier = DAT_1436e1f80;
            if (cAltLevels != 0)
                iPerTier = cAltLevels;

            unsigned char cScaledOffset = DAT_1436e1f98;
            unsigned char cMaxRank = DAT_1436e1fe0;
            if (arMod.cLvlsPerTierScaledOffset != 0)
                cScaledOffset = arMod.cLvlsPerTierScaledOffset;
            if (arMod.cMaxRank != 0)
                cMaxRank = arMod.cMaxRank;

            if (cMaxRank != 0)
            {
                unsigned int uiThreshold = GetLevelThreshold(cMaxRank, iPerTier, cScaledOffset);
                if (uiThreshold > uiLevel)
                {
                    unsigned int uiRankThreshold;
                    do
                    {
                        if (cMaxRank == 0)
                            break;
                        --cMaxRank;
                        uiRankThreshold = GetLevelThreshold(cMaxRank, iPerTier, cScaledOffset);
                    } while (uiRankThreshold > uiLevel);
                }
            }

            unsigned int uiTiersBelow = DAT_1436e1fb0.i;
            unsigned char cRankLimit = cMaxRank <= 1 ? 1 : cMaxRank;
            if (abEpic)
                uiTiersBelow = DAT_1436e1fc8.i;

            unsigned char cTiers = cRankLimit;
            if (static_cast<unsigned char>(uiTiersBelow) < cRankLimit)
                cTiers = static_cast<unsigned char>(uiTiersBelow);
            cResult = RollRank(cRankLimit, cTiers);
        }
    }
    return cResult;
}
}   // namespace f4m_1402f2b10

// @f4 0x1402f2ca0
namespace f4m_1402f2ca0 {
struct Entry_1402f2ca0 {
    void* pad;
    void* value;
};

extern Entry_1402f2ca0* DAT_1436e1f20[11];
extern void* DAT_1436e2100;

void* FUN_1402f2ca0(uint32_t index)
{
    void* result = DAT_1436e2100;
    if (index <= 10)
        result = DAT_1436e1f20[index]->value;
    return result;
}
}   // namespace f4m_1402f2ca0

// @f4 0x1402f2cd0
namespace f4m_1402f2cd0 {
// BaseFormComponent  // src: PDB 1.10.155
struct BaseFormComponent
{
    void* __vftable;
};

// TESModel  // src: PDB 1.10.155
struct TESModel : BaseFormComponent
{
    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

// BGSModelMaterialSwap  // src: PDB 1.10.155
struct BGSModelMaterialSwap : TESModel
{
    void* pSwapForm;
    float fColorRemappingIndex;
};

// BGSMod::Attachment::Mod  // src: PDB 1.10.155
struct BGSModAttachmentMod
{
    char pad0[0x48];
    BGSModelMaterialSwap materialSwap;
};

// BSModelDB::DBTraits::ArgsType  // src: PDB 1.10.155
struct ModelArgs
{
    int eLODFadeMult;
    unsigned int uiLoadLevel;
};

// BSFixedString::QLength  // src: PDB 1.10.155
int FUN_141b42170(BSFixedString* apString);

// TESModelDB::TESQueuedHandles::AddRequest  // src: PDB 1.10.155
void FUN_1401376b0(void* apQueue, void* apModel, ModelArgs* apArgs);

// TESModel::QueueAddons  // src: PDB 1.10.155
void FUN_140160810(void* apModel, void* apQueue, unsigned int auiLoadLevel);

// BGSMod::Attachment::Mod::GetFirstPersonModel  // src: PDB 1.10.155
bool FUN_1402f2150(BGSModAttachmentMod* apMod, char* apName, unsigned int auiSize);

// BGSMod::Attachment::Mod::GetHighResLODModel  // src: PDB 1.10.155
bool FUN_1402f2030(BGSModAttachmentMod* apMod, char* apName, unsigned int auiSize);

// TESModelDB::ExistsIn  // src: PDB 1.10.155
bool FUN_140137540(const char* apName);

// TESModel::TESModel  // src: PDB 1.10.155
void FUN_14015fd20(TESModel* apModel);

// TESModel::SetModel  // src: PDB 1.10.155
void FUN_140160010(TESModel* apModel, const char* apName);

// TESModel::~TESModel  // src: PDB 1.10.155
void FUN_14015fd60(TESModel* apModel);

// BGSMod::Attachment::Mod::Queue  // src: PDB 1.10.155
int FUN_1402f2cd0(BGSModAttachmentMod* this_, void* arQueue, ModelArgs* arArgs, bool aForPlayer)
{
    TESModel model;
    char name[0x110];
    int result = 0;
    void* materialSwap = nullptr;

    if (FUN_141b42170(&this_->materialSwap.cModel) != 0)
    {
        if (this_ != nullptr)
            materialSwap = &this_->materialSwap;

        FUN_1401376b0(arQueue, materialSwap, arArgs);
        FUN_140160810(&this_->materialSwap, arQueue, arArgs->uiLoadLevel);

        if (aForPlayer)
        {
            if ((FUN_1402f2150(this_, name, 0x104) && FUN_140137540(name)) ||
                (FUN_1402f2030(this_, name, 0x104) && FUN_140137540(name)))
            {
                FUN_14015fd20(&model);
                FUN_140160010(&model, name);
                FUN_1401376b0(arQueue, &model, arArgs);
                FUN_14015fd60(&model);
            }
        }
        result = 1;
    }
    return result;
}
}   // namespace f4m_1402f2cd0

// @f4 0x1402f2df0
namespace f4m_1402f2df0 {
class QueuedFile
{
public:
    virtual ~QueuedFile();
    char queueState[0x28];
    long refCount;
    void* pQueueNext;
    void* pQueuePrev;
    QueuedFile* pParent;
};

class TESModel
{
public:
    TESModel() throw();
    virtual ~TESModel() throw();
    virtual const char* GetModel() const;
    virtual void SetModel(const char* apModel) throw();
    void QueueAddons(QueuedFile* apParent, unsigned int auiLoadLevel) const throw();

    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

struct BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            int lod;
            unsigned int loadLevel;
            unsigned char prepareAfterLoad : 1, faceGenModel : 1, useErrorMarker : 1, performProcess : 1, createFadeNode : 1, loadTextures : 1;
            ArgsType(int aLod = 0, unsigned int aLoadLevel = 0, bool aPrepare = true, bool aFaceGen = false, bool aErrorMarker = true,
                bool aProcess = true, bool aFade = false, bool aTextures = true)
                : lod(aLod), loadLevel(aLoadLevel), prepareAfterLoad(aPrepare), faceGenModel(aFaceGen), useErrorMarker(aErrorMarker),
                  performProcess(aProcess), createFadeNode(aFade), loadTextures(aTextures)
            {
            }
        };
    };
};

namespace TESModelDB
{
class TESQueuedHandles : public QueuedFile
{
public:
    void AddRequest(TESModel* apTESModel, const BSModelDB::DBTraits::ArgsType& arArgs) throw();
};
bool ExistsIn(const char* apNameText) throw();
}

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }
    T* ptr;
};

template <class T>
class BSAutoQueuedResourceCollection
{
public:
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->() throw();
    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
    QueuedFile* pParentFile;
    unsigned int ePriority;
};

class TESFullName
{
public:
    virtual ~TESFullName();
    BSFixedString cFullName;
};

class TESDescription
{
public:
    virtual ~TESDescription();
    void* pDescriptionData;
    unsigned int uiDescriptionLength;
    unsigned int uiDescriptionFlags;
};

class BGSModelMaterialSwap : public TESModel
{
public:
    void* pMaterialSwap;
    void* pMaterialSwapExtra;
    void* pMaterialSwapFlags;
    void* pMaterialSwapRoot;
};

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    unsigned int Queue(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>& arQueue, BSModelDB::DBTraits::ArgsType& arArgs, bool abForPlayer);
    char GetFirstPersonModel(char* asBuffer, unsigned int auiBufferSize) throw();
    bool GetHighResLODModel(char* asBuffer, unsigned int auiBufferSize) const throw();
};

// src: PC_PDB_2019 0x1402f2df0
unsigned int Mod::Queue(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles>& arQueue, BSModelDB::DBTraits::ArgsType& arArgs, bool abForPlayer)
{
    unsigned int uiResult = 0;
    if (cModel.QLength()) {
        arQueue->AddRequest(this, BSModelDB::DBTraits::ArgsType());
        QueueAddons(arQueue->pParent, arArgs.loadLevel);
        if (abForPlayer) {
            char highResLODBuffer[260];
            if ((GetFirstPersonModel(highResLODBuffer, 260) && TESModelDB::ExistsIn(highResLODBuffer))
                || (GetHighResLODModel(highResLODBuffer, 260) && TESModelDB::ExistsIn(highResLODBuffer))) {
                TESModel firstModel;
                firstModel.SetModel(highResLODBuffer);
                arQueue->AddRequest(&firstModel, BSModelDB::DBTraits::ArgsType());
                firstModel.QueueAddons(arQueue->pParent, arArgs.loadLevel);
            }
        }
        uiResult = 1;
    }
    return uiResult;
}
}
}
}   // namespace f4m_1402f2df0
