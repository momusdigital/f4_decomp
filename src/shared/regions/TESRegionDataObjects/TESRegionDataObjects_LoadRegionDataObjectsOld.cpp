#include "f4_common.h"
#include "MemoryManager.h"

enum ChunkID
{
    CHUNK_RDOB = 0x424F4452,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: symbol map (the game's global array operator)
void* operator new[](size_t size);

class TESRegionObjectList;

// src: symbol map (TESRegionObject)
class TESRegionObject
{
public:
    // src: symbol map (TESRegionObject::REGION_OBJECT_FILE_DATA)
    struct REGION_OBJECT_FILE_DATA
    {
        uint32_t m_object;          // 00
        int16_t m_parentIndex;      // 04
        uint8_t pad06[0x34 - 0x06];
    };

    // src: symbol map (TESRegionObject::REGION_OBJECT_FILE_DATA_OLD)
    struct REGION_OBJECT_FILE_DATA_OLD
    {
        uint32_t m_object;          // 00
        int16_t m_parentIndex;      // 04
        uint8_t pad06[0x18 - 0x06];
    };

    virtual ~TESRegionObject();
    virtual void GetID();
    virtual void* GetObjectA();                                         // the placed object, if valid

    TESRegionObject* TESRegionObject_ctor_REGION_OBJECT_FILE_DATA(TESRegionObject* parent, REGION_OBJECT_FILE_DATA* data);   // constructor
    TESRegionObject* TESRegionObject_ctor_REGION_OBJECT_FILE_DATA_OLD(TESRegionObject* parent, REGION_OBJECT_FILE_DATA_OLD* data);   // constructor

    uint8_t pad08[0x40 - 0x08];
    TESRegionObjectList* m_children;    // 40
    uint8_t pad48[0x50 - 0x48];
};

// src: symbol map (TESRegionObjectList::Add)
class TESRegionObjectList
{
public:
    bool Add(TESRegionObject* object);
};

// src: reasoned name (the object behind BSTSingletonSDMBase_pinstanceS_TESDataHandler + 0x1018 reports load progress)
class TESForm
{
public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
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
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
};

// src: reasoned name (the source object at +0x1018)
class TESRegionDataManager
{
public:
    virtual void vf00();
    virtual TESForm* GetLastLoadedRegion();
};

// src: reasoned name (the singleton behind BSTSingletonSDMBase_pinstanceS_TESDataHandler)
struct LoadProgressOwner
{
    uint8_t pad0000[0x1018];
    TESRegionDataManager* m_source;   // 1018
};

extern LoadProgressOwner* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects
{
public:
    virtual ~TESRegionDataObjects();
    virtual void LoadRegionData();
    virtual void Initialize();
    virtual void GetID();
    virtual void Copy();
    virtual void Blend();
    virtual void BlendInto();
    virtual void Validate();
    virtual void vf08();
    virtual void LoadRegionDataObjects();
    virtual TESRegionObjectList* GetObjectList();                 // slot 10
    virtual bool LoadRegionDataObjectsOld(TESFile* file);
};

// src: symbol map (TESRegionDataObjects::LoadRegionDataObjectsOld)
bool TESRegionDataObjects::LoadRegionDataObjectsOld(TESFile* apFile)
{
    if (!apFile || apFile->GetTESChunk() != CHUNK_RDOB)
        return false;
    const uint32_t size = apFile->m_chunkSize;
    const uint32_t count = size / (uint32_t)sizeof(TESRegionObject::REGION_OBJECT_FILE_DATA_OLD);
    const uint32_t remainder = size % (uint32_t)sizeof(TESRegionObject::REGION_OBJECT_FILE_DATA_OLD);
    if (!count)
        return true;
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler && BSTSingletonSDMBase_pinstanceS_TESDataHandler->m_source && BSTSingletonSDMBase_pinstanceS_TESDataHandler->m_source->GetLastLoadedRegion())
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->m_source->GetLastLoadedRegion()->GetFormEditorID();
    if (remainder)
        return false;
    TESRegionObject::REGION_OBJECT_FILE_DATA_OLD* data = new TESRegionObject::REGION_OBJECT_FILE_DATA_OLD[count];
    apFile->GetChunkData(data, size);
    TESRegionObject** objects = new TESRegionObject*[count];
    memset(objects, 0, count * 4);
    for (uint32_t i = 0; i < count; ++i) {
        TESRegionObject* parent;
        if (data[i].m_parentIndex >= 0) {
            parent = objects[data[i].m_parentIndex];
            if (!parent)
                continue;
        } else {
            parent = 0;
        }
        void* memory = GetMemoryManager().Allocate(sizeof(TESRegionObject), 0, false);
        TESRegionObject* object = memory ? static_cast<TESRegionObject*>(memory)->TESRegionObject_ctor_REGION_OBJECT_FILE_DATA_OLD(parent, &data[i]) : 0;
        objects[i] = object;
        if (object && object->GetObjectA()) {
            if (parent)
                parent->m_children->Add(objects[i]);
            else {
                TESRegionObjectList* list = GetObjectList();
                list->Add(objects[i]);
            }
        } else {
            if (objects[i])
                delete objects[i];
            objects[i] = 0;
        }
    }
    GetMemoryManager().Deallocate(data, false);
    GetMemoryManager().Deallocate(objects, false);
    return true;
}
