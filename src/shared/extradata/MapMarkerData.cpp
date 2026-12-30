// Functions of shared/extradata/MapMarkerData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "fields/MapMarkerData.h"
#include "shared/BGSLocalizedString.h"

// @f4 0x1400de7f0  shared/extradata/MapMarkerData.cpp:122
namespace ns_MapMarkerData_ctor {

struct MapMarkerData
{
	void** pVtable;
	BGSLocalizedString LocationName_strFullName;
	unsigned int u10;
};
extern void* TESFullName_vftable[];
void BGSLocalizedString_ctor(void* apThis);

MapMarkerData* MapMarkerData_ctor(MapMarkerData* apThis)
{
	apThis->pVtable = TESFullName_vftable;
	BGSLocalizedString_ctor(&apThis->LocationName_strFullName);
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_MapMarkerData_ctor

// @f4 0x1400de830  shared/extradata/MapMarkerData.cpp:130
namespace ns_MapMarkerData_dtor {

struct MapMarkerData
{
	void** pVtable;
	BGSLocalizedString k8;
};
void BSFixedStringCS_dtor(void* apThis);
extern void* BaseFormComponent_vftable[];

void MapMarkerData_dtor(MapMarkerData* apThis)
{
	BSFixedStringCS_dtor(&apThis->k8);
	apThis->pVtable = BaseFormComponent_vftable;
}
}   // namespace ns_MapMarkerData_dtor

// @f4 0x1400de860  shared/extradata/MapMarkerData.cpp:148
struct RecordReader;

struct MarkerData
{
    void* vtable;
    void* name;
    uint8_t flags;
    uint8_t savedFlags;
    uint16_t markerType;
};

inline uint32_t RecordTag(char first, char second, char third, char fourth)
{
    return uint32_t(first) | (uint32_t(second) << 8) |
           (uint32_t(third) << 16) | (uint32_t(fourth) << 24);
}

uint32_t TESFile_GetTESChunk(RecordReader* reader);
bool TESFile_NextChunk(RecordReader* reader);
bool TESFile_GetChunkData_uint(RecordReader* reader, void* output, uint32_t size);
void TESFullName_LoadFullNameChunk(MarkerData* marker, RecordReader* reader);

bool MapMarkerData_Load(MarkerData* marker, RecordReader* reader)
{
    if (!reader || TESFile_GetTESChunk(reader) != RecordTag('X', 'M', 'R', 'K') || !TESFile_NextChunk(reader))
        return false;

    if (TESFile_GetTESChunk(reader) == RecordTag('F', 'N', 'A', 'M'))
    {
        TESFile_GetChunkData_uint(reader, &marker->flags, sizeof(marker->flags));
        marker->savedFlags = marker->flags;
        if (!TESFile_NextChunk(reader))
            return false;
    }

    if (TESFile_GetTESChunk(reader) != RecordTag('F', 'U', 'L', 'L'))
        return false;
    TESFullName_LoadFullNameChunk(marker, reader);
    if (!TESFile_NextChunk(reader) || TESFile_GetTESChunk(reader) != RecordTag('T', 'N', 'A', 'M'))
        return false;
    TESFile_GetChunkData_uint(reader, &marker->markerType, sizeof(marker->markerType));
    return true;
}

// @f4 0x1400de950  shared/extradata/MapMarkerData.cpp:199
namespace ns_MapMarkerData_Copy {
class MapMarkerData;
struct Arg1;

class MapMarkerData
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	char pad08[0x8];
	unsigned char u10;
	char pad11[0x1];
	unsigned short u12;
public:
    void Copy(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x10];
	unsigned char u10;
	char pad11[0x1];
	unsigned short u12;
};

void MapMarkerData::Copy(Arg1* apCopy)
{
	V6();
	u10 = (unsigned char)apCopy->u10;
	unsigned short u122 = apCopy->u12;
	u12 = (unsigned short)u122;
}
}   // namespace ns_MapMarkerData_Copy

// @f4 0x1400de990  shared/extradata/MapMarkerData.cpp:210
bool TESFullName_CompareComponent(void*, void*);

bool MapMarkerData_Compare(void* apArg1, void* apArg2)
{
    bool result = TESFullName_CompareComponent(apArg1, apArg2);
    if (result)
    {
        return true;
    }

    uint8_t flag1 = ((fields::MapMarkerData *)apArg1)->cFlags;
    uint8_t flag2 = ((fields::MapMarkerData *)apArg2)->cFlags;
    if (flag1 != flag2)
    {
        return true;
    }

    uint16_t type1 = ((fields::MapMarkerData *)apArg1)->sType;
    uint16_t type2 = ((fields::MapMarkerData *)apArg2)->sType;
    if (type1 != type2)
    {
        return true;
    }

    return false;
}

// @f4 0x1400de9e0  shared/extradata/MapMarkerData.cpp:226
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void MapMarkerData_GetLocationName(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s8();
    return;
}

// @f4 0x1400dea40  shared/extradata/MapMarkerData.cpp:240
struct Self {
    void* f000; void* f008;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x10
bool MapMarkerData_GetVisible(Self* self)
{
    if (self->value & 1)
        return true;
    return false;
}

// @f4 0x1400dea50  shared/extradata/MapMarkerData.cpp:250
namespace ns_MapMarkerData_SetVisible {
// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetVisible(bool set);

    uint8_t pad00[0x10];
    uint8_t flags;
};

// Sets or clears flag 0x1.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetVisible(bool abVal)
{
    if (abVal) {
        flags |= 0x1;
    } else {
        flags &= ~0x1;
    }
}
}   // namespace ns_MapMarkerData_SetVisible

// @f4 0x1400dea70  shared/extradata/MapMarkerData.cpp:260
namespace ns_MapMarkerData_GetTravelLoc {
struct MapMarkerData
{
	char pad00[0x10];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
    bool GetTravelLoc() const;
};

bool MapMarkerData::GetTravelLoc() const
{
	return ucField;
}
}   // namespace ns_MapMarkerData_GetTravelLoc

// @f4 0x1400dea80  shared/extradata/MapMarkerData.cpp:270
namespace ns_MapMarkerData_SetTravelLoc {
// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetTravelLoc(bool set);

    uint8_t pad00[0x10];
    uint8_t flags;
};

// Sets or clears flag 0x2.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetTravelLoc(bool abVal)
{
    if (abVal) {
        flags |= 0x2;
    } else {
        flags &= ~0x2;
    }
}
}   // namespace ns_MapMarkerData_SetTravelLoc

// @f4 0x1400deaa0  shared/extradata/MapMarkerData.cpp:280
namespace ns_MapMarkerData_GetHidden {
struct MapMarkerData
{
	char pad00[0x10];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
    bool GetHidden() const;
};

bool MapMarkerData::GetHidden() const
{
	return ucField;
}
}   // namespace ns_MapMarkerData_GetHidden

// @f4 0x1400deab0  shared/extradata/MapMarkerData.cpp:290
// class key unknown (no RTTI)
class MapMarkerData {
public:
    void SetHidden(bool set);

    uint8_t pad00[0x10];
    uint8_t flags;
};

// Sets or clears flag 0x4.  src: modding community (Buffout 4 PDB)
void MapMarkerData::SetHidden(bool set)
{
    if (set) {
        flags |= 0x4;
    } else {
        flags &= ~0x4;
    }
}

// @f4 0x1400dead0  shared/extradata/MapMarkerData.cpp:300
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

unsigned int MapMarkerData_GetMarkerType(UnkObject* self) {
    return self->unk12;
}

// @f4 0x1400deae0  shared/extradata/MapMarkerData.cpp:307
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned short unk10;
    unsigned short value;
};

void MapMarkerData_SetMarkerType(Record* record, unsigned char value)
{
    record->value = value;
}

// @f4 0x1400deaf0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* MapMarkerData_lambda_566d2136_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1400deb00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MapMarkerData_lambda_566d2136_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MapMarkerData_lambda_566d2136_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MapMarkerData_lambda_566d2136_operator_call

// @f4 0x1400deb80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MapMarkerData_lambda_ff77bec2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool MapMarkerData_lambda_ff77bec2_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_MapMarkerData_lambda_ff77bec2_operator_call

// @f4 0x1400dec10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MapMarkerData_lambda_2f484340_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MapMarkerData_lambda_2f484340_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MapMarkerData_lambda_2f484340_operator_call

// @f4 0x1400dec60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MapMarkerData_lambda_2f484340_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MapMarkerData_lambda_2f484340_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MapMarkerData_lambda_2f484340_helper_func_cdecl

// @f4 0x1400dece0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MapMarkerData_lambda_1ccec8d0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool MapMarkerData_lambda_1ccec8d0_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MapMarkerData_lambda_1ccec8d0_operator_call

// @f4 0x1400ded00  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MapMarkerData_lambda_1ccec8d0_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1429a76e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarkerData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarkerData();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarkerData()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarkerData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarkerData

// @f4 0x1429a76f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarkerData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarkerData();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarkerData()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarkerData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarkerData

// @f4 0x1429a7700  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MapMarkerData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MapMarkerData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MapMarkerData, 0);
}

// @f4 0x142b55190
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarkerData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarkerData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MapMarkerData

// @f4 0x142b551a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarkerData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarkerData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MapMarkerData
