#include "f4_common.h"
void* operator new[](size_t);
class MemoryManager {
public:
    void* Allocate(size_t, unsigned, bool);
    void Deallocate(void*, bool);
    static MemoryManager& Get();
protected: static void UpdateInitState(char*, unsigned*);
};
extern unsigned MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
inline MemoryManager& MemoryManager::Get() {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}
enum CHUNK_ID { RDGS = 0x53474452 };
class TESFile { public: char fileState[696]; unsigned m_actualChunkSize; CHUNK_ID GetTESChunk(); bool GetChunkData(void*,unsigned); };
class TESRegionGrassObject {
    char objectData[16];
public:
    struct REGION_GRASS_OBJECT_FILE_DATA { unsigned formID, flags; };
    TESRegionGrassObject(REGION_GRASS_OBJECT_FILE_DATA*);
    virtual ~TESRegionGrassObject(); virtual void CopyData(); virtual void* GetGrass();
    static void* operator new(size_t n) { return MemoryManager::Get().Allocate(n,0,false); }
};
class TESRegionGrassObjectList { public: void AddTailSimple(TESRegionGrassObject*); };
class TESRegionDataGrass {
public:
    virtual ~TESRegionDataGrass(); virtual void Load(); virtual void Save(); virtual void Copy(); virtual void Compare(); virtual void Clear(); virtual void BlendInto(); virtual void Initialize(); virtual void GetType();
    virtual TESRegionGrassObjectList* GetObjects();
    virtual bool LoadRegionDataGrass(TESFile*);
};
// src: PC_PDB_2019 0x14028c770
bool TESRegionDataGrass::LoadRegionDataGrass(TESFile* apFile) {
    if (!apFile || apFile->GetTESChunk() != RDGS) return false;
    typedef TESRegionGrassObject::REGION_GRASS_OBJECT_FILE_DATA GrassRecord;
    unsigned bytes=apFile->m_actualChunkSize, count=bytes/sizeof(GrassRecord);
    if (bytes % sizeof(GrassRecord)) return false;
    if (count) {
        GrassRecord* records=new GrassRecord[count];
        apFile->GetChunkData(records,bytes);
        for (unsigned i=0;i<count;++i) {
            TESRegionGrassObject* object=new TESRegionGrassObject(records+i);
            if (object) {
                if (object->GetGrass()) GetObjects()->AddTailSimple(object);
                else delete object;
            }
        }
        MemoryManager::Get().Deallocate(records,false);
    }
    return true;
}
