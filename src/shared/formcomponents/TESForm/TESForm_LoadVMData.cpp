#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
    void Deallocate(void* apMemory);
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

extern const char str_ShowNext[9];

namespace BSCoreMessage
{
    void Command(const char* apText, uint64_t, uint64_t, uint64_t);
}

class TESFile;
class TESForm;

struct FORM
{
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint16_t sTimeStamp;
    uint16_t sVCID;
    uint16_t sVersion;
    uint16_t sUnknown;
};

class TESFile
{
public:
    bool GetChunkData(void* apData, uint32_t auiMaxSize);

    char pad0[0x29c];
    FORM m_currentform;         // 29c
    uint32_t m_currentchunkID;  // 2b4
    uint32_t m_actualChunkSize; // 2b8
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

class BSMemStorage : public BSStorage
{
public:
    BSMemStorage(void* apBuffer, uint64_t auiSize)
    {
        upStreamBuffer = 0;
        UseStreamBuffer = false;
        uiSize = auiSize;
        uiPos = 0;
        pBuffer = apBuffer;
    }
    ~BSMemStorage();

    uint64_t uiSize;
    uint64_t uiPos;
    void* pBuffer;
};

namespace BSScript
{
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void v4();
        virtual void v5();
        virtual void v6();
        virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject);
    };

    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter();
        void* pPolicy;
        void* pUnk;
    };

    class ObjectBindPolicy
    {
    public:
        void LoadFromBoundInfoBuffer(uint64_t auiHandle, const IHandleReaderWriter& arReaderWriter, const BSStorage& arStorage);
    };
}

namespace GameScript
{
    struct DataFileHandleReaderWriter : public BSScript::IHandleReaderWriter
    {
        DataFileHandleReaderWriter(TESFile& arFile, const BSScript::IObjectHandlePolicy& arPolicy);
    };
}

namespace BSScript
{
class IVirtualMachine
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    virtual void DeleteThis(uint32_t auiFlags);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual BSScript::IObjectHandlePolicy& GetObjectHandlePolicy();
    virtual void v52();
    virtual BSScript::ObjectBindPolicy& GetObjectBindPolicy();

    volatile long uiRefCount;
};
}

namespace BSScript
{
    class IVirtualMachine;
}

class BSTSmartPointerVM
{
public:
    BSTSmartPointerVM(const BSTSmartPointerVM& ar) : pObject(0)
    {
        if (ar.pObject)
        {
            pObject = ar.pObject;
            pObject->IncRef();
        }
    }
    ~BSTSmartPointerVM() {  if (pObject) pObject->DecRef();  }
    BSScript::IVirtualMachine* operator->() const { return pObject; }

    BSScript::IVirtualMachine* pObject;
};

class GameVM
{
public:
    char pad0[0xb0];
     class BSTSmartPointerVM spVM;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

class TESDataHandler
{
public:
    char pad0[0x1010];
    bool bBackgroundLoadVMData;
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern bool bBackgroundLoadVMData_uValue_str;

class IOTask
{
};
class IOManager
{
public:
    bool AddTask(IOTask* apTask);
};
extern IOManager* pIOManager_2;

void* AllocateDefaultAlignedBytes(uint64_t auiSize);

class BSVMLoadTask : public IOTask
{
public:
    BSVMLoadTask(void* apBuffer, uint32_t auiSize, uint64_t auiHandle, TESFile* apFile, bool abUnk);

    void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    void operator delete(void*) {}

    char pad0[0x60];
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void* Unk50() const;

    void LoadVMData(TESFile* apFile) const;

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

void TESForm::LoadVMData(TESFile* apFile) const
{
    MemoryContextScope context(0x16);
    if (apFile->m_currentform.sVersion >= 0x12)
    {
        BSTSmartPointerVM pvm(BSTSingletonSDMBase_pinstanceS_GameVM->spVM);
        BSScript::ObjectBindPolicy& rbindPolicy = pvm->GetObjectBindPolicy();
        uint32_t uiSize = apFile->m_actualChunkSize;
        if (uiSize)
        {
            if (uiSize > 0x100000)
            {
                BSCoreMessage::Command(str_ShowNext, 0, 0, 0);
            }
            else
            {
                void* pbuffer = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiSize, 8);
                uint64_t uiHandle = pvm->GetObjectHandlePolicy().GetHandleForObject(cFormType, this);
                apFile->GetChunkData(pbuffer, uiSize);
                if (bBackgroundLoadVMData_uValue_str && BSTSingletonSDMBase_pinstanceS_TESDataHandler->bBackgroundLoadVMData)
                {
                    BSVMLoadTask* ptask = new BSVMLoadTask(pbuffer, uiSize, uiHandle, apFile, Unk50() != 0);
                    pIOManager_2->AddTask(ptask);
                }
                else
                {
                    {
                        BSMemStorage kstorage(pbuffer, uiSize);
                        GameScript::DataFileHandleReaderWriter khandleReaderWriter(*apFile, pvm->GetObjectHandlePolicy());
                        rbindPolicy.LoadFromBoundInfoBuffer(uiHandle, khandleReaderWriter, kstorage);
                    }
                    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pbuffer);
                }
            }
        }
    }
}
