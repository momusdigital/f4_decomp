// Functions of shared/tesforms/gameplay/BGSMaterialObject in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "NiPointer.h"
#include "shared/NiTLargeObjectArray.h"
#include "shared/BSTArrayIterator.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "types/BSMaterialObject.h"
#include "types/NiAlphaProperty.h"
#include "types/NiProperty.h"
#include "types/TESModel.h"
#include "types/NiShadeProperty.h"

// @f4 0x1404b18c0  shared/tesforms/gameplay/BGSMaterialObject.cpp:68
namespace ns_BGSMaterialObject_Load {
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_OBND = 0x444e424f,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414d56,
    CHUNK_OBTE = 0x4554424f,
    CHUNK_OBTL = 0x544c424f,
    CHUNK_OBML = 0x4c4d424f,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4e525450,
    CHUNK_DATA = 0x41544144,
    CHUNK_MODL = 0x4c444f4d,
    CHUNK_MODT = 0x54444f4d,
    CHUNK_DNAM = 0x4d414e44,

};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile), PC_PDB_2019 (m_actualChunkSize)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

    uint64_t unk000;
    uint64_t pThreadSafeParent;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t ThreadSafeFileMap_pTerminator;
    uint64_t unk030;
    uint64_t ThreadSafeFileMap_pTable;
    uint64_t spPageCache_pPtr;
    uint64_t m_pLockedFile;
    uint64_t m_pFile;
    uint64_t pFormUserDataBitArray;
    uint64_t pFormVersionBitArray;
    uint64_t pFormIDBitArray;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t m_pBuffer;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t m_pCurrCell;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint32_t unk2b0;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    // A scrap-heap block freed when it goes out of scope.  src: f4decomp_symbols.json (MemoryManager::AutoScrapBuffer)
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();

        void* pPtr;
    };

    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
    static void GlobalFree(void* apMemory);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
}

inline void MemoryManager::GlobalFree(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
}

namespace BGSMod {
namespace Template {
// src: f4decomp_symbols.json (BGSMod::Template::Items::Load)
class Items {
public:
    void Load(TESFile* apFile);
};
}
}

// src: PC_PDB_2019 TESForm
class TESForm {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* apFile);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* apFile);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID(const char* apEditorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSMod::Template::Items* GetObjectTemplate();

    void LoadForm(TESFile* apFile);
    void SetInitialized(bool abInit);
    void LoadVMData(TESFile* apFile) const;
    void LoadSoundTagComponent(TESFile* apFile);

    uint64_t SourceFiles_pArray;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};


// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A model form component.  src: PC_PDB_2019 TESModel
class TESModel {
public:
    virtual ~TESModel();

    static void LoadModelChunk(TESModel* apModel, TESFile* apFile);

    const char* cModel;
    void* pTexturesA;
    void* pMaterialsA;
    uint32_t* pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
};


// A material object form.  src: PC_PDB_2019 BGSMaterialObject
class BGSMaterialObject : public TESForm, public TESModel, public BSMaterialObject {
public:
    // A material file read from the plugin.  src: PC_PDB_2019 BGSMaterialObject::FILE_DATA
    struct FILE_DATA {
        explicit FILE_DATA(uint32_t auiBufferSize) : pBuffer(nullptr), uiBufferSize(auiBufferSize) {}
        ~FILE_DATA() { MemoryManager::GlobalFree(pBuffer); }

        char* pBuffer;
        uint32_t uiBufferSize;
    };

    // A BSTArray<FILE_DATA>.  src: PC_PDB_2019 (BSTArray layout)
    class FileDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    public:
        void Add(const FILE_DATA& arItem)
        {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(FILE_DATA));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                new (static_cast<FILE_DATA*>(data) + index) FILE_DATA(arItem);
            }
        }
    };

    bool Load(TESFile* apFile);

    FileDataArray FileDataA;
};

// Reads the material object: the common form chunks, its model, its directional data and its material files.
// src: PC_PDB_2019 0x1404b18c0
bool BGSMaterialObject::Load(TESFile* apFile)
{
    Unknown_ContextScope scope(0x62);
    LoadForm(apFile);
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        switch (eChunk) {
        case CHUNK_EDID: {
            Unknown_ContextScope editorScope(0x62);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            char* pEditorID = static_cast<char*>(buffer.pPtr);
            apFile->GetChunkData(pEditorID, apFile->m_actualChunkSize);
            SetFormEditorID(pEditorID);
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_DATA:
            apFile->GetChunkData(&DirectionalData, sizeof(DirectionalData));
            break;
        case CHUNK_OBND:
            LoadObjectBound(apFile);
            break;
        case CHUNK_MODL:
        case CHUNK_MODT:
            TESModel::LoadModelChunk(this, apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBTL:
        case CHUNK_OBML: {
            BGSMod::Template::Items* pItems = GetObjectTemplate();
            if (pItems) {
                pItems->Load(apFile);
            }
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        case CHUNK_DNAM: {
            FILE_DATA data(apFile->m_actualChunkSize);
            if (data.uiBufferSize) {
                data.pBuffer = static_cast<char*>(MemoryManager::GlobalAllocate(data.uiBufferSize));
                apFile->GetChunkData(data.pBuffer, data.uiBufferSize);
                FileDataA.Add(data);
                data.pBuffer = nullptr;
            }
            break;
        }
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
    SetInitialized(true);
    return true;
}
}   // namespace ns_BGSMaterialObject_Load

// @f4 0x1404b1bf0  shared/tesforms/gameplay/BGSMaterialObject.cpp:184
namespace ns_BGSMaterialObject_UpdatePropertiesFromModel {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


class BSTriShape;

// src: reasoned names (NiObject: its type queries in vftable order after GetRTTI; slot 8 returns the shape)
class NiObject : public NiRefObject
{
public:
    virtual const void* GetRTTI() const;   // slot 2
    virtual void* IsNode();                // slot 3
    virtual void* IsSwitchNode();          // slot 4
    virtual void* IsFadeNode();            // slot 5
    virtual void* IsMultiBoundNode();      // slot 6
    virtual void* IsGeometry();            // slot 7
    virtual BSTriShape* IsTriShape();      // slot 8 (+0x40)
};

// src: reasoned layout (only the members used here)
class NiAVObject : public NiObject
{
};

// src: reasoned layout (the shape's alpha and shader properties at 0x130 / 0x138)
class BSTriShape : public NiAVObject
{
public:
    char pad010[0x130 - 0x10];
    NiAlphaProperty* pAlphaProperty;    // 0x130
    NiShadeProperty* pShaderProperty;   // 0x138
};

// src: reasoned layout (the children array: buffer at 0x128, count at 0x132)
class NiNode : public NiAVObject
{
public:
    unsigned short GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    char pad010[0x128 - 0x10];
    NiPointer<NiAVObject>* m_pBase;   // 0x128
    unsigned short m_usMaxSize;       // 0x130
    unsigned short m_usSize;          // 0x132
};

namespace BSResource
{
enum ErrorCode {};
}

namespace BSModelDB
{
struct DBTraits
{
    // src: reasoned layout (the load arguments of a model request)
    struct ArgsType
    {
        ArgsType() : uiLODFadeMult(0), uiTexLoadLevel(0), bPostProcess(true), bBlockIfNotReady(false), bCreateFadeNode(true),
                     bLoadTextures(true), bFaceGenModel(false), bAllowFadeOut(true) {}

        unsigned int uiLODFadeMult;
        unsigned int uiTexLoadLevel;
        bool bPostProcess : 1;
        bool bBlockIfNotReady : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
        bool bFaceGenModel : 1;
        bool bAllowFadeOut : 1;
    };
};

BSResource::ErrorCode Demand(const char* apName, NiPointer<NiNode>& arspModel, const DBTraits::ArgsType& arArgs);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U> unsigned int Add(U aItem);
};



// src: reasoned layout (only the property list is used here)
class BSMaterialObject
{
public:
    virtual ~BSMaterialObject();
    char pad08[0x38 - 0x08];
    BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator> PropertyA;   // 0x38
};

class BGSMaterialObject : public TESForm, public TESModel, public BSMaterialObject
{
public:
    void UpdatePropertiesFromModel();
};

// src: PC_PDB_2019 0x1404b1bf0
// Loads the material object's model and takes the shader and alpha properties of its first shape.
void BGSMaterialObject::UpdatePropertiesFromModel()
{
    MemoryContextScope kContext(0x5c);
    NiPointer<NiNode> spmodel;
    char pmessage[0x104];
    strcpy_s(pmessage, 0x104, "Meshes\\");
    strcat_s(pmessage, 0x104, GetModel());
    BSModelDB::DBTraits::ArgsType kArgs;
    BSModelDB::Demand(pmessage, spmodel, kArgs);
    if (spmodel && spmodel->GetArrayCount() > 0)
    {
        NiAVObject* pChild = spmodel->GetAt(0);
        if (pChild)
        {
            BSTriShape* pShape = pChild->IsTriShape();
            if (pShape)
            {
                if (pShape->pShaderProperty)
                    PropertyA.Add(pShape->pShaderProperty);
                if (pShape->pAlphaProperty)
                    PropertyA.Add(pShape->pAlphaProperty);
            }
        }
    }
}
}   // namespace ns_BGSMaterialObject_UpdatePropertiesFromModel

// @f4 0x1404b1d50  shared/tesforms/gameplay/BGSMaterialObject.cpp:131
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSMaterialObject_LoadPropertiesFromFileData {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// The thread's memory context (the shared Setting.h declares it too).
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations made in its scope under one memory context.  src: reasoned name (TLS +0x9c0 save, set, restore)
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

// src: PC_PDB_2019 (NiRTTI: the class name and the base class's RTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;          // 0x00
    const NiRTTI* m_pkBaseRTTI;    // 0x08
};

// src: PC_PDB_2019 (NiObject; slot 2 is GetRTTI)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        const NiRTTI* pkRTTI = GetRTTI();
        while (pkRTTI)
        {
            if (pkRTTI == apRTTI)
                return true;
            pkRTTI = pkRTTI->GetBaseRTTI();
        }
        return false;
    }
};

class NiProperty : public NiObject
{
};

extern NiRTTI NiProperty_ms_RTTI;   // NiProperty::ms_RTTI (no map binding)



// src: PC_PDB_2019 (NiStream, 1784 bytes; only the members used here)
class NiStream
{
public:
    NiStream();                                                      // 0x141bb8f90
    virtual ~NiStream();                                             // 0x141bb91c0
    virtual bool Load(char* apcBuffer, unsigned __int64 auiBufferSize);   // 0x141bb9730

    NiObject* GetObjectAt(unsigned int uiIndex) const { return m_kTopObjects.GetAt(uiIndex); }   // src: reasoned (gamebryo)

    unsigned char unk008[0x350];
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;   // 0x358
    unsigned char unk378[0x6f8 - 0x378];
};

// src: PC_PDB_2019 (bscore/bstarray.h; Clear(bool) and the private DestructItems(unsigned int, unsigned int) are map
// members; the buffer is read through the heap allocator's QBuffer()/QAllocSize(), inline as in the game's code)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory = true)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    unsigned int Add(const T& aItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(QBuffer())[uiIndex]) T(aItem);
        return uiIndex;
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = static_cast<T*>(QBuffer()) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

// src: PC_PDB_2019 (BGSMaterialObject, 184 bytes: FileDataA at +0xa0). The array at +0x88 is the
// BSTArray<NiPointer<NiProperty>> the map's Add<NiShadeProperty*> / Add<NiAlphaProperty*> (0x1404b2190 / 0x1404b2120)
// belong to; its name is reasoned.
class BGSMaterialObject
{
public:
    // src: map name (BGSMaterialObject::FILE_DATA, 16 bytes; it has a destructor, 0x1404b2990); field names reasoned
    struct FILE_DATA
    {
        char* pFileData;         // 0x00
        unsigned int uiSize;     // 0x08
    };

    void LoadPropertiesFromFileData();

    unsigned char unk000[0x88];
    BSTArray<NiPointer<NiProperty>, BSTArrayHeapAllocator> PropertyA;   // 0x88
    BSTArray<FILE_DATA, BSTArrayHeapAllocator> FileDataA;               // 0xa0
};

// src: PC_PDB_2019 0x1404b1d50
void BGSMaterialObject::LoadPropertiesFromFileData()
{
    MemoryContextScope kContext(0x5c);
    PropertyA.Clear();
    const unsigned int uiCount = FileDataA.size;
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        if (FileDataA[i].pFileData)
        {
            NiStream tempstream;
            if (tempstream.Load(FileDataA[i].pFileData, FileDataA[i].uiSize))
            {
                NiObject* pObject = tempstream.GetObjectAt(0);
                if (pObject && pObject->IsKindOf(&NiProperty_ms_RTTI))
                    PropertyA.Add(NiPointer<NiProperty>(static_cast<NiProperty*>(pObject)));
            }
        }
    }
}
}   // namespace ns_BGSMaterialObject_LoadPropertiesFromFileData
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1404b1f30  shared/tesforms/gameplay/BGSMaterialObject.cpp:171
namespace ns_BGSMaterialObject_ReleaseAllProperties {




template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

    void Clear(bool freeStorage)
    {
        T* current = static_cast<T*>(data);
        if (current)
        {
            if (size)
            {
                size_t remaining = size;
                do
                {
                    current->~T();
                    ++current;
                } while (--remaining);
            }
            if (freeStorage)
                Deallocate();
            size = 0;
        }
    }
};

enum { kMaterialObject = 0x82 };


class BSMaterialObject
{
public:
    virtual ~BSMaterialObject();
    // The loader reads the serialized DATA record as one 48-byte unit.
    // Member names are inferred from the shader and geometry consumers.
    float falloffScale;
    float falloffBias;
    float noiseUVScale;
    float materialUVScale;
    float projectionX, projectionY, projectionZ;
    float normalDampener;
    uint32_t uiUnknown28; // meaning unknown
    uint32_t uiUnknown2C; // meaning unknown
    uint32_t uiUnknown30; // meaning unknown
    uint32_t uiUnknown34; // meaning unknown
    BSTArray<NiPointer<NiProperty> > properties; // name guessed; +0x38 in BSMaterialObject
};

class BGSMaterialObject : public TESForm, public TESModel, public BSMaterialObject
{
public:
    static void ReleaseAllProperties();
};

struct BGSHotloadCompletedEvent;


template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
class TESObjectList;
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESObjectList* objectList; // name guessed
    // One array per form type; its constructor initializes all 159.
    BSTArray<TESForm*> formArrays[159]; // +0x68 in TESDataHandler
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler; // pinstanceS

// Name guessed. Restore the caller's memory context on exit.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

// src: PC_PDB_2019 0x1404b1f30
void BGSMaterialObject::ReleaseAllProperties()
{
    MemoryContextScope context(92);
    BSTArray<TESForm*>& forms = BSTSingletonSDMBase_pinstanceS_TESDataHandler->formArrays[kMaterialObject];
    auto&& current = forms.begin();
    const auto end = forms.end();
    for (; current != end; ++current)
    {
        TESForm* form = *current;
        if (form && form->cFormType == kMaterialObject)
            static_cast<BGSMaterialObject*>(form)->properties.Clear(true);
    }
}
}   // namespace ns_BGSMaterialObject_ReleaseAllProperties

// @f4 0x1404b23c0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_ctor {
// The constructor of ConcreteObjectFormFactory<BGSMaterialObject, 130, 85, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 130 (0x82); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMaterialObject;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSMaterialObject, 130, 85, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_ctor

// @f4 0x1404b2640
namespace ns_ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_dtor {
// The destructor of ConcreteFormFactory<BGSMaterialObject, 130>: clears the factory slot of form type 130 (0x82), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSMaterialObject;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMaterialObject, 130>::ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialObject_130_85_4_dtor

// @f4 0x142b6bb40
namespace ns_atexit_sMaterialObjectFactory {
// Destroys the global ConcreteFormFactory<BGSMaterialObject, 130>: clears the factory slot of form type 130 (0x82), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSMaterialObject;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSMaterialObject (form type 130).
extern ConcreteFormFactory<BGSMaterialObject, 130> sMaterialObjectFactory;

// Destroys the global factory at shutdown.
void atexit_sMaterialObjectFactory()
{
    sMaterialObjectFactory.ConcreteFormFactory<BGSMaterialObject, 130>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sMaterialObjectFactory
