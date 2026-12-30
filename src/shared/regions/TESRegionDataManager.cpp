// Functions of shared/regions/TESRegionDataManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/PolymorphicObject.h"
#include "shared/TESRegionData.h"
#include "types/TESRegion.h"
#include "types/TESRegionDataManager.h"
#include "enums/REGION_DATA_ID.h"

// @f4 0x14028e030  shared/regions/TESRegionDataManager.cpp:27
namespace ns_TESRegionDataManager_ctor {
class TESRegionDataManager {
public:
    virtual void dummy() {}
    uint64_t pLastLoadedRegion;
    TESRegionDataManager() : pLastLoadedRegion(0) {}
};

TESRegionDataManager* TESRegionDataManager_ctor(TESRegionDataManager* self)
{
    self->TESRegionDataManager::TESRegionDataManager();
    return self;
}
}   // namespace ns_TESRegionDataManager_ctor

// @f4 0x14028e050  shared/regions/TESRegionDataManager.cpp:37
namespace ns_TESRegionDataManager_ConstructRegionData {
extern __declspec(thread) uint32_t etMemContextS;                 // form type being loaded on this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// RDAT chunk  src: reasoned name (8 bytes; the type is passed to the factory, +4/+5 are copied by LoadHeader)
struct RegionDataHeader
{
    uint32_t m_type;        // 00
    uint8_t m_flags;        // 04
    uint8_t m_priority;     // 05
    uint8_t pad06[2];       // 06
};

class TESFile;


class TESRegionDataSound : public TESRegionData
{
public:
    TESRegionDataSound* TESRegionDataSound_ctor();                         // constructor (TESRegionDataSound::TESRegionDataSound), returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataLandscape : public TESRegionData
{
public:
    TESRegionDataLandscape* TESRegionDataLandscape_ctor();                     // constructor, returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataGrass : public TESRegionData
{
public:
    TESRegionDataGrass* TESRegionDataGrass_ctor();                         // constructor (TESRegionDataGrass::TESRegionDataGrass), returns this

    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataWeather : public TESRegionData
{
public:
    TESRegionDataWeather* TESRegionDataWeather_ctor();                       // constructor, returns this

    virtual bool Load(TESFile* file, TESRegion* region);          // slot 8  src: reasoned name
};

class TESRegionDataMap : public TESRegionData
{
public:
    TESRegionDataMap* TESRegionDataMap_ctor();                           // constructor (TESRegionDataMap::TESRegionDataMap), returns this

    bool TESRegionDataMap_LoadRegionDataMap(TESFile* file);                            // loads the RDMP map name
};

class TESRegionDataObjects : public TESRegionData
{
};

class TESRegionDataManager
{
public:
    virtual ~TESRegionDataManager();
    virtual void GetLastLoadedRegion();
    virtual TESRegionData* CreateData(uint32_t type);                         // slot 2  src: reasoned name
    virtual TESRegionDataObjects* GetObjectsData(TESRegionData* data);       // slot 3  src: reasoned name
    virtual TESRegionDataWeather* GetWeatherData(TESRegionData* data);       // slot 4  src: reasoned name
    virtual TESRegionDataMap* GetMapData(TESRegionData* data);               // slot 5  src: reasoned name
    virtual TESRegionDataLandscape* GetLandscapeData(TESRegionData* data);   // slot 6  src: reasoned name
    virtual TESRegionDataGrass* GetGrassData(TESRegionData* data);           // slot 7  src: reasoned name
    virtual TESRegionDataSound* GetSoundData(TESRegionData* data);           // slot 8  src: reasoned name
    virtual bool LoadData(TESFile* file, TESRegion* region);                 // slot 9  src: reasoned name

    TESRegion* m_region;    // 08
};

// src: reasoned name (vtable slot 2 of TESRegionDataManager; the types follow the getters in slots 4-8)
TESRegionData* TESRegionDataManager::CreateData(uint32_t aType)
{
    FormTypeScope scope(0x62);
    TESRegionData* data = 0;
    switch (aType) {
    case REGION_DATA_WEATHER_ID: {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        if (memory)
            data = static_cast<TESRegionDataWeather*>(memory)->TESRegionDataWeather_ctor();
        break;
    }
    case REGION_DATA_MAP_ID: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataMap*>(memory)->TESRegionDataMap_ctor();
        break;
    }
    case REGION_DATA_LANDSCAPE_ID: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataLandscape*>(memory)->TESRegionDataLandscape_ctor();
        break;
    }
    case REGION_DATA_GRASS_ID: {
        void* memory = GetMemoryManager().Allocate(0x18, 0, false);
        if (memory)
            data = static_cast<TESRegionDataGrass*>(memory)->TESRegionDataGrass_ctor();
        break;
    }
    case REGION_DATA_SOUND_ID: {
        void* memory = GetMemoryManager().Allocate(0x30, 0, false);
        if (memory)
            data = static_cast<TESRegionDataSound*>(memory)->TESRegionDataSound_ctor();
        break;
    }
    }
    scope.Restore();
    return data;
}
}   // namespace ns_TESRegionDataManager_ConstructRegionData

// @f4 0x14028e220  shared/regions/TESRegionDataManager.cpp:83
// The region data as region objects data when its type is 2, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects : public TESRegionData
{
};


TESRegionDataObjects* TESRegionDataManager::IsRegionDataObjects(TESRegionData* data) const
{
    if (data && data->unknown018() == 2)
        return static_cast<TESRegionDataObjects*>(data);
    return 0;
}

// @f4 0x14028e260  shared/regions/TESRegionDataManager.cpp:95
// The region data as region weather data when its type is 3, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// src: RTTI (TESRegionDataWeather)
class TESRegionDataWeather : public TESRegionData
{
};


TESRegionDataWeather* TESRegionDataManager::IsRegionDataWeather(TESRegionData* data) const
{
    if (data && data->unknown018() == 3)
        return static_cast<TESRegionDataWeather*>(data);
    return 0;
}

// @f4 0x14028e2a0  shared/regions/TESRegionDataManager.cpp:107
// The region data as region map data when its type is 4, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// src: RTTI (TESRegionDataMap)
class TESRegionDataMap : public TESRegionData
{
};


TESRegionDataMap* TESRegionDataManager::IsRegionDataMap(TESRegionData* data) const
{
    if (data && data->unknown018() == 4)
        return static_cast<TESRegionDataMap*>(data);
    return 0;
}

// @f4 0x14028e2e0  shared/regions/TESRegionDataManager.cpp:119
// The region data as region landscape data when its type is 5, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// src: RTTI (TESRegionDataLandscape)
class TESRegionDataLandscape : public TESRegionData
{
};


TESRegionDataLandscape* TESRegionDataManager::IsRegionDataLandscape(TESRegionData* data) const
{
    if (data && data->unknown018() == 5)
        return static_cast<TESRegionDataLandscape*>(data);
    return 0;
}

// @f4 0x14028e320  shared/regions/TESRegionDataManager.cpp:131
// The region data as region grass data when its type is 6, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// src: RTTI (TESRegionDataGrass)
class TESRegionDataGrass : public TESRegionData
{
};


TESRegionDataGrass* TESRegionDataManager::IsRegionDataGrass(TESRegionData* data) const
{
    if (data && data->unknown018() == 6)
        return static_cast<TESRegionDataGrass*>(data);
    return 0;
}

// @f4 0x14028e360  shared/regions/TESRegionDataManager.cpp:143
// The region data as region sound data when its type is 7, else null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// src: RTTI (TESRegionDataSound)
class TESRegionDataSound : public TESRegionData
{
};


TESRegionDataSound* TESRegionDataManager::IsRegionDataSound(TESRegionData* data) const
{
    if (data && data->unknown018() == 7)
        return static_cast<TESRegionDataSound*>(data);
    return 0;
}

// @f4 0x14028e3a0  shared/regions/TESRegionDataManager.cpp:156
namespace ns_TESRegionDataManager_LoadRegionData {
enum ChunkID
{
    CHUNK_RDAT = 0x54414452,
    CHUNK_RDWT = 0x54574452,
    CHUNK_RDMP = 0x504D4452,
    CHUNK_RDGS = 0x53474452,
    CHUNK_RDLN = 0x4E4C4452,
    CHUNK_ICON = 0x4E4F4349,
    CHUNK_RDSD = 0x44534452,
    CHUNK_RDMD = 0x444D4452,
    CHUNK_RDSA = 0x41534452,
    CHUNK_RDMO = 0x4F4D4452,
};

class TESFile
{
public:
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool GetChunkData(void* buffer, uint32_t size);              // reads the current chunk
};

extern __declspec(thread) uint32_t etMemContextS;                 // form type being loaded on this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// RDAT chunk  src: reasoned name (8 bytes; the type is passed to the factory, +4/+5 are copied by LoadHeader)
struct RegionDataHeader
{
    uint32_t m_type;        // 00
    uint8_t m_flags;        // 04
    uint8_t m_priority;     // 05
    uint8_t pad06[2];       // 06
};

class TESRegion;

class TESRegionData
{
public:
    virtual ~TESRegionData();
    virtual bool LoadHeader(const RegionDataHeader* header);      // slot 1  src: reasoned name
    virtual void Initialize();
    virtual void GetID();
    virtual void Copy();
    virtual void Blend();
    virtual void BlendInto();
    virtual void Validate();
};

class TESRegionDataSound : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataLandscape : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataGrass : public TESRegionData
{
public:
    virtual bool Load(TESFile* file);                             // slot 8  src: reasoned name
};

class TESRegionDataWeather : public TESRegionData
{
public:
    virtual bool Load(TESFile* file, TESRegion* region);          // slot 8  src: reasoned name
};

class TESRegionDataMap : public TESRegionData
{
public:
    bool TESRegionDataMap_LoadRegionDataMap(TESFile* file);                            // loads the RDMP map name
};

class TESRegionDataObjects : public TESRegionData
{
};

// stand-in: BSSimpleList<TESRegionData*>
class TESRegionDataList
{
public:
    struct Node
    {
        Node(TESRegionData* item) : m_item(item), m_next(0) {}

        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
        void operator delete(void* memory);

        TESRegionData* m_item;
        Node* m_next;
    };

    __forceinline void PushFront(TESRegionData* const& item)
    {
        if (!item)
            return;
        if (m_head.m_item) {
            Node* node = new Node(m_head.m_item);
            node->m_next = m_head.m_next;
            m_head.m_next = node;
        }
        m_head.m_item = item;
    }

    Node m_head;            // 00
};

class TESRegion
{
public:
    uint8_t pad00[0x20];
    TESRegionDataList* m_dataList;    // 20
};

extern TESRegionData* pRegData;                              // the region data being loaded

class TESRegionDataManager
{
public:
    virtual ~TESRegionDataManager();
    virtual void GetLastLoadedRegion();
    virtual TESRegionData* CreateData(uint32_t type);                         // slot 2  src: reasoned name
    virtual TESRegionDataObjects* GetObjectsData(TESRegionData* data);       // slot 3  src: reasoned name
    virtual TESRegionDataWeather* GetWeatherData(TESRegionData* data);       // slot 4  src: reasoned name
    virtual TESRegionDataMap* GetMapData(TESRegionData* data);               // slot 5  src: reasoned name
    virtual TESRegionDataLandscape* GetLandscapeData(TESRegionData* data);   // slot 6  src: reasoned name
    virtual TESRegionDataGrass* GetGrassData(TESRegionData* data);           // slot 7  src: reasoned name
    virtual TESRegionDataSound* GetSoundData(TESRegionData* data);           // slot 8  src: reasoned name
    virtual bool LoadData(TESFile* file, TESRegion* region);                 // slot 9  src: reasoned name

    TESRegion* m_region;    // 08
};

// src: reasoned name (vtable slot 9 of TESRegionDataManager)
bool TESRegionDataManager::LoadData(TESFile* file, TESRegion* apRegion)
{
    FormTypeScope scope(0x62);
    if (!file || !apRegion) {
        scope.Restore();
        return false;
    }
    m_region = apRegion;
    switch (file->TESFile_GetTESChunk()) {
    case CHUNK_RDAT: {
        RegionDataHeader header = {};
        file->GetChunkData(&header, sizeof(header));
        pRegData = CreateData(header.m_type);
        if (pRegData) {
            pRegData->LoadHeader(&header);
            apRegion->m_dataList->PushFront(pRegData);
        }
        break;
    }
    case CHUNK_RDWT: {
        TESRegionDataWeather* weather = GetWeatherData(pRegData);
        if (weather)
            weather->Load(file, apRegion);
        break;
    }
    case CHUNK_RDMP: {
        TESRegionDataMap* map = GetMapData(pRegData);
        if (map)
            map->TESRegionDataMap_LoadRegionDataMap(file);
        break;
    }
    case CHUNK_RDGS: {
        TESRegionDataGrass* grass = GetGrassData(pRegData);
        if (grass)
            grass->Load(file);
        break;
    }
    case CHUNK_RDLN:
    case CHUNK_ICON: {
        TESRegionDataLandscape* landscape = GetLandscapeData(pRegData);
        if (landscape)
            landscape->Load(file);
        break;
    }
    case CHUNK_RDSD:
    case CHUNK_RDMD:
    case CHUNK_RDSA:
    case CHUNK_RDMO: {
        TESRegionDataSound* sound = GetSoundData(pRegData);
        if (sound)
            sound->Load(file);
        break;
    }
    }
    scope.Restore();
    return true;
}
}   // namespace ns_TESRegionDataManager_LoadRegionData

// @f4 0x14028e5f0
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESRegionDataManager_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionDataManager_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESRegionDataManager_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}

// @f4 0x14028e640  shared/regions/TESRegionDataManager.h:63
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* TESRegionDataManager_GetLastLoadedRegion(UnkObject* self) {
    return self->unk08;
}
