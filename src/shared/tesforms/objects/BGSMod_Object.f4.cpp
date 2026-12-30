// Functions of shared/tesforms/objects/BGSMod_Object in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSMaterialSwap.h"

// @f4 0x1402f3360  shared/tesforms/objects/BGSMod_Object.cpp:600
class NiObject;
class NiAVObject;
class NiNode;
class NiCloningProcess;
class TBO_InstanceData;

namespace BSResource
{
enum ErrorCode
{
    kNone = 0
};
}

namespace BSTextureDB
{
class QueuedHandles;
}

class NiObject : public NiRefObject
{
public:
    void DeleteThis() override;

    NiObject* Clone(NiCloningProcess& arProcess);
};

class NiAVObject : public NiObject
{
};

class NiNode : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        // Q14: local copy keeps the destructor null-check separate from the caller's check
        T* pObject = m_pObject;
        if (pObject != nullptr)
            pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            if (apObject != nullptr)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOldObject != nullptr)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != nullptr; }

private:
    T* m_pObject;
};

extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned int NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;

template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class TKey, class TValue, class TStorage, class THash, class TAlloc, unsigned int uiMinSize>
struct BSTScatterTableTraits;

template <class TTraits>
class BSTScatterTableBase
{
    friend class NiCloningProcess;
protected:
    BSTScatterTableBase(const void* apSentinel)
        : uiCapacity(0)
        , uiFree(0)
        , uiGood(0)
        , pSentinel(apSentinel)
        , pEntries(nullptr)
    {}
    ~BSTScatterTableBase();

public:
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    void* pAllocatorPad;
    void* pEntries;
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        NiObject*,
        NiObject*,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<NiObject*>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >,
        256> > CloneMapTable;

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        NiObject*,
        bool,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<NiObject*>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >,
        256> > ProcessMapTable;

class NiCloningProcess
{
public:
    NiCloningProcess()
        : pkCloneMap(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256)
        , pkProcessMap(BSTScatterTableKernel_deadbeef_NiObject_bool_256)
        , eCopyType(NiObjectNET_ms_eCopyType)
        , cAppendChar(NiObjectNET_ms_cAppendCharacter)
    {}

    void* pCloneMapPrefix;
    CloneMapTable pkCloneMap;
    void* pProcessMapPrefix;
    ProcessMapTable pkProcessMap;
    uint32_t eCopyType;
    uint8_t cAppendChar;
    NiPoint3 Scale;
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString cFullName;
};

class TESDescription : public BaseFormComponent
{
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    uint32_t DescriptionText_uiID;
    uint32_t unk14;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    virtual const char* GetModel() const;

    static void SwapMaterials(
        NiAVObject* apObject,
        const BGSModelMaterialSwap* apModelMaterialSwap,
        const BGSMaterialSwap* apMaterialSwap,
        const TBO_InstanceData* apInstanceData,
        BSTextureDB::QueuedHandles* apQueuedHandles);

    BSFixedString cModel;
};

TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apObject);
float TESObjectREFR_GetScale(const TESObjectREFR* apReference);

namespace BSModelDB
{
namespace DBTraits
{
struct ArgsType
{
    ArgsType()
        : uiLODFadeMult(0)
        , bBit0(true)
        , bBit1(false)
        , bBit2(true)
        , bBit3(true)
        , bBit4(false)
        , bBit5(true)
    {}

    uint64_t uiLODFadeMult;
    uint8_t bBit0 : 1;
    uint8_t bBit1 : 1;
    uint8_t bBit2 : 1;
    uint8_t bBit3 : 1;
    uint8_t bBit4 : 1;
    uint8_t bBit5 : 1;
};
}

BSResource::ErrorCode Demand(const char* apName, NiPointer<NiNode>& arOut, const DBTraits::ArgsType& arArgs);
}

namespace BSConnectPoint
{
struct ConnectData
{
    NiNode* pParent;
    NiNode* pChild;
    const char* pSuffix;
    unsigned int uiSourceFormID;
    bool bRec;
};

bool Connect(const ConnectData& arData);
}

namespace BGSMod
{
namespace Attachment
{
class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    bool TryAttach3DRecurse(NiNode* apRoot, const char* apSuffix, const TBO_InstanceData* apBaseInstanceData) const;
};
}
}

// src: PC_PDB_2019 0x1402f3360
bool BGSMod::Attachment::Mod::TryAttach3DRecurse(NiNode* apRoot, const char* apSuffix, const TBO_InstanceData* apBaseInstanceData) const
{
    bool bResult = false;
    if (apRoot)
    {
        BSModelDB::DBTraits::ArgsType args;
        NiPointer<NiNode> spobject;

        if (cModel.QLength() != 0)
        {
            if (BSModelDB::Demand(GetModel(), spobject, args) == BSResource::kNone)
            {
                TESObjectREFR* pRef = TESObjectREFR_FindReferenceFor3D(apRoot);
                float fScale = pRef != nullptr ? TESObjectREFR_GetScale(pRef) : 1.0f;

                NiCloningProcess cloneData;
                cloneData.Scale.x = cloneData.Scale.y = cloneData.Scale.z = fScale;

                spobject = static_cast<NiNode*>(spobject->Clone(cloneData));
            }
        }

        if (spobject)
        {
            BGSModelMaterialSwap::SwapMaterials(spobject.get(), this, nullptr, apBaseInstanceData, nullptr);

            BSConnectPoint::ConnectData cdata;
            cdata.pParent = apRoot;
            cdata.pChild = spobject.get();
            cdata.pSuffix = apSuffix;
            cdata.uiSourceFormID = iFormID;
            cdata.bRec = true;

            if (BSConnectPoint::Connect(cdata))
                bResult = true;
        }
    }
    return bResult;
}

// @f4 0x1402f6bc0  shared/tesforms/character/BGSKeyword.h:422
namespace ns_BGSTypedKeywordValueArray_4_LoadData {
class TESFile {
public:
    uint8_t unk00[0x2b8];
    uint32_t uiChunkSize;
    bool GetChunkData(void* apBuffer, uint32_t auiMaxSize);
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType { kType0 = 0, kTypeN = 4 };
    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class MemoryManager {
public:
    struct AutoScrapBuffer {
        void* pBuffer;
        AutoScrapBuffer(size_t auiSize, size_t auiAlign);
        ~AutoScrapBuffer();
    };
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
    friend struct TypedKeywordValue;
public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAlign);
};

extern "C" char MemoryManager_Instance_cbuffer[1];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct TypedKeywordValue {
    uint16_t usKeywordIndex;
    __forceinline TypedKeywordValue() : usKeywordIndex(0xFFFF) {}
    void* operator new[](size_t auiSize) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
};

static __forceinline BGSKeyword* ResolveKeyword(uint32_t auiFormID, TESForm* apForm) {
    if (auiFormID && apForm) {
        TESForm::AddCompileIndex(auiFormID, apForm->GetFile(-1));
        return dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(auiFormID));
    }
    return reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(auiFormID));
}

template <int N>
class BGSTypedKeywordValueArray {
public:
    TypedKeywordValue* pArray;
    uint32_t uiSize;

    void LoadData(TESFile* apFile, TESForm* apForm);
};

// src: PC_PDB_2019 0x1402f6bc0
template <>
void BGSTypedKeywordValueArray<4>::LoadData(TESFile* apFile, TESForm* apOwner) {
    uiSize = apFile->uiChunkSize >> 2;
    if (uiSize) {
        pArray = new TypedKeywordValue[uiSize];
        MemoryManager::AutoScrapBuffer buff(static_cast<size_t>(uiSize) * 4, 8);
        uint32_t* pIDs = static_cast<uint32_t*>(buff.pBuffer);
        apFile->GetChunkData(pIDs, uiSize * 4);
        for (uint32_t i = 0; i < uiSize; ++i) {
            TypedKeywordValue* pDst = &pArray[i];
            BGSKeyword* pKw = ResolveKeyword(pIDs[i], apOwner);
            if (pKw) {
                pDst->usKeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKw, static_cast<BGSKeyword::KeywordType>(4));
            }
        }
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_4_LoadData

// @f4 0x1402f6d60  shared/tesforms/character/BGSKeyword.h:422
namespace ns_BGSTypedKeywordValueArray_5_LoadData {
class TESFile {
public:
    uint8_t unk00[0x2b8];
    uint32_t uiChunkSize;
    bool GetChunkData(void* apBuffer, uint32_t auiMaxSize);
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t aiIndex);
    static void AddCompileIndex(uint32_t& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class BGSKeyword : public TESForm {
public:
    enum KeywordType { kType0 = 0, kTypeN = 5 };
    static uint16_t GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

class MemoryManager {
public:
    struct AutoScrapBuffer {
        void* pBuffer;
        AutoScrapBuffer(size_t auiSize, size_t auiAlign);
        ~AutoScrapBuffer();
    };
protected:
    static void UpdateInitState(char* apMem, uint32_t* apState);
    friend struct TypedKeywordValue;
public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAlign);
};

extern "C" char MemoryManager_Instance_cbuffer[1];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct TypedKeywordValue {
    uint16_t usKeywordIndex;
    __forceinline TypedKeywordValue() : usKeywordIndex(0xFFFF) {}
    void* operator new[](size_t auiSize) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
};

static __forceinline BGSKeyword* ResolveKeyword(uint32_t auiFormID, TESForm* apForm) {
    if (auiFormID && apForm) {
        TESForm::AddCompileIndex(auiFormID, apForm->GetFile(-1));
        return dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(auiFormID));
    }
    return reinterpret_cast<BGSKeyword*>(static_cast<uintptr_t>(auiFormID));
}

template <int N>
class BGSTypedKeywordValueArray {
public:
    TypedKeywordValue* pArray;
    uint32_t uiSize;

    void LoadData(TESFile* apFile, TESForm* apForm);
};

// src: PC_PDB_2019 0x1402f6d60
template <>
void BGSTypedKeywordValueArray<5>::LoadData(TESFile* apFile, TESForm* apOwner) {
    uiSize = apFile->uiChunkSize >> 2;
    if (uiSize) {
        pArray = new TypedKeywordValue[uiSize];
        MemoryManager::AutoScrapBuffer buff(static_cast<size_t>(uiSize) * 4, 8);
        uint32_t* pIDs = static_cast<uint32_t*>(buff.pBuffer);
        apFile->GetChunkData(pIDs, uiSize * 4);
        for (uint32_t i = 0; i < uiSize; ++i) {
            TypedKeywordValue* pDst = &pArray[i];
            BGSKeyword* pKw = ResolveKeyword(pIDs[i], apOwner);
            if (pKw) {
                pDst->usKeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKw, static_cast<BGSKeyword::KeywordType>(5));
            }
        }
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_5_LoadData
