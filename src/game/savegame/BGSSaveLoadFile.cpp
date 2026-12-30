// Functions of game/savegame/BGSSaveLoadFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "fields/BGSSaveLoadFileEntry.h"
#include "shared/BSSystemFile.h"
#include "types/BGSSaveLoadFile.h"
#include "enums/UI_SCREENSHOT_TYPE.h"
#include "shared/BGSSaveLoadManager.h"

// @f4 0x140cda2f0  game/savegame/BGSSaveLoadFile.cpp:18
namespace ns_BGSSaveLoadFile_ctor {
struct Manager {
    uint8_t unk00[0x3c];
    uint8_t disabled;       // 3c
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

extern Manager* pSaveLoadManager;

struct Source;
struct Object;

struct BGSSaveLoadFile {
    uint8_t flag;                   // 00
    uint8_t unk01[0x107];
    Object* pFile;       // 108
    uint64_t unk110;                // 110
};

Object* BSFile_ctor_char(void* memory, Source* source, uint32_t flag, uint64_t extra, bool last);

BGSSaveLoadFile* BGSSaveLoadFile_ctor(BGSSaveLoadFile* holder, Source* apFileName, bool abWrite, uint32_t aiBufferSize)
{
    holder->pFile = 0;
    holder->unk110 = 0;
    holder->flag = 0;
    if (!pSaveLoadManager->disabled) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1b0, 0, false);
        holder->pFile = memory ? BSFile_ctor_char(memory, apFileName, abWrite != 0, aiBufferSize, false) : 0;
    }
    return holder;
}
}   // namespace ns_BGSSaveLoadFile_ctor

// @f4 0x140cda3c0  game/savegame/BGSSaveLoadFile.cpp:40
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFile_dtor(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x108));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
    }
}

// @f4 0x140cda3e0  game/savegame/BGSSaveLoadFile.cpp:45
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFile_Read(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x108));
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*)>(value1))[5](value1);
    *reinterpret_cast<uint64_t*>((value1 + 0x8)) += reinterpret_cast<uint64_t>(result3);
}

// @f4 0x140cda410  game/savegame/BGSSaveLoadFile.cpp:50
namespace ns_BGSSaveLoadFile_Write {
// A file object whose concrete write routine sits at vtable slot 0x30 (BSFile::DoWrite).
struct BSFileVtbl {
    char pad[0x30];
    __int64(__fastcall* DoWrite)(void* apFile, const void* apBuffer, unsigned __int64 aiBytes);
};

struct BSFile {
    BSFileVtbl* vtable;             // 0x00
    __int64 m_uiAbsoluteCurrentPos; // 0x08

    __int64 DoWrite(const void* apBuffer, unsigned __int64 aiBytes) {
        return vtable->DoWrite(this, apBuffer, aiBytes);
    }
};

// src: PDB 1.10.155
struct BGSSaveLoadFile {
    char pSaveFileName[260];             // 0x000
    BSFile* pFile;                       // 0x108
    unsigned int iSimulatedFileSize;     // 0x110
    unsigned int iSimulatedFilePosition; // 0x114

    unsigned __int64 Write(const void* apBuffer, unsigned __int64 aiBytes);
};

// src: PDB 1.10.155 (the save/load manager behind pSaveLoadManager)
struct BGSSaveLoadManager {
    char pad[0x3C];
    bool bSimulatedMode;
};

extern BGSSaveLoadManager* pSaveLoadManager; // src: PDB 1.10.155

// src: PDB 1.10.155  BGSSaveLoadFile::Write
unsigned __int64 BGSSaveLoadFile::Write(const void* apBuffer, unsigned __int64 aiBytes) {
    if (pSaveLoadManager->bSimulatedMode) {
        unsigned int iSize = iSimulatedFileSize;
        unsigned int iPosition = iSimulatedFilePosition;
        unsigned int iRoom = iSize - iPosition;
        if (aiBytes > iRoom) {
            iSimulatedFileSize = iSimulatedFileSize - iRoom + (unsigned int)aiBytes;
        }
        unsigned int iNewPosition = iSimulatedFilePosition + (unsigned int)aiBytes;
        iSimulatedFilePosition = iNewPosition;
        return aiBytes;
    }

    BSFile* pFile = this->pFile;
    __int64 iWritten = pFile->DoWrite(apBuffer, aiBytes);
    pFile->m_uiAbsoluteCurrentPos += iWritten;
    return iWritten;
}
}   // namespace ns_BGSSaveLoadFile_Write

// @f4 0x140cda490  game/savegame/BGSSaveLoadFile.cpp:73
namespace ns_BGSSaveLoadFile_Open {
extern char* pSaveLoadManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool BGSSaveLoadFile_Open(char* self)
{
    char* value1 = pSaveLoadManager;
    uint8_t value2 = *((value1 + 0x3C));
    if (value2 != 0) {
        return true;
    }
    char* value3 = *reinterpret_cast<char**>((self + 0x108));
    char* value4 = *reinterpret_cast<char**>(value3);
    return (*reinterpret_cast<bool (***)(char*, uint32_t, uint32_t)>(value3))[9](value3, 0, 0);
}
}   // namespace ns_BGSSaveLoadFile_Open

// @f4 0x140cda4c0  game/savegame/BGSSaveLoadFile.cpp:81
extern uint64_t pSaveLoadManager;

uint64_t BGSSaveLoadFile_GetFilePosition(uint64_t self)
{
    const uint64_t value1 = pSaveLoadManager;
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x3c);
    if (!(value2 == 0)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x114);
        return static_cast<uint64_t>(value3);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x108);
    const int32_t value4 = *reinterpret_cast<const int32_t*>(value3 + 0x60);
    if (!(static_cast<uint32_t>(static_cast<int64_t>(value4)) == 0xffffffffu)) {
        return static_cast<uint64_t>(static_cast<int64_t>(value4));
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3 + 0x180);
    return value5;
}

// @f4 0x140cda500  game/savegame/BGSSaveLoadFile.cpp:89
namespace ns_BGSSaveLoadFile_GetFileSize {
extern char* pSaveLoadManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadFile_GetFileSize(char* self)
{
    char* value1 = pSaveLoadManager;
    uint8_t value2 = *((value1 + 0x3C));
    if (value2 != 0) {
        uint32_t value5 = *reinterpret_cast<uint32_t*>((self + 0x110));
        return value5;
    }
    char* value3 = *reinterpret_cast<char**>((self + 0x108));
    char* value4 = *reinterpret_cast<char**>(value3);
    return (*reinterpret_cast<uint32_t (***)(char*)>(value3))[8](value3);
}
}   // namespace ns_BGSSaveLoadFile_GetFileSize

// @f4 0x140cda530  game/savegame/BGSSaveLoadFile.cpp:98
namespace ns_BGSSaveLoadFile_SeekSet {
struct Type;
struct BGSSaveLoadFile;
class BSFile;

struct Type
{
	char pad00[0x3c];
	unsigned char u3c;
};

struct BGSSaveLoadFile
{
	char pad00[0x108];
	BSFile* pFile;
	char pad110[0x4];
	unsigned int iSimulatedFilePosition;
    void SeekSet(int auiArg1);
};

class BSFile
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual void DoRead();
	virtual void DoWrite();
	virtual void V7(unsigned __int64, unsigned int);
};

extern Type* pSaveLoadManager;
extern unsigned int NiFile_ms_iSeekSet;

void BGSSaveLoadFile::SeekSet(int aiPosition)
{
	Type* v0 = pSaveLoadManager;
	if (pSaveLoadManager->u3c)
	{
	iSimulatedFilePosition = (unsigned int)aiPosition;
	return;
	}
	pFile->V7((int)((unsigned int)aiPosition), NiFile_ms_iSeekSet);
}
}   // namespace ns_BGSSaveLoadFile_SeekSet

// @f4 0x140cda570  game/savegame/BGSSaveLoadFile.cpp:106
namespace ns_BGSSaveLoadFile_SeekCurrent {
struct Type;
struct BGSSaveLoadFile;
class BSFile;

struct Type
{
	char pad00[0x3c];
	unsigned char u3c;
};

struct BGSSaveLoadFile
{
	char pad00[0x108];
	BSFile* pFile;
	char pad110[0x4];
	unsigned int iSimulatedFilePosition;
    void SeekCurrent(int auiArg1);
};

class BSFile
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual void DoRead();
	virtual void DoWrite();
	virtual void V7(unsigned __int64, unsigned int);
};

extern Type* pSaveLoadManager;
extern unsigned int NiFile_ms_iSeekCur;

void BGSSaveLoadFile::SeekCurrent(int aiPosition)
{
	Type* v0 = pSaveLoadManager;
	if (pSaveLoadManager->u3c)
	{
	iSimulatedFilePosition = iSimulatedFilePosition + (unsigned int)aiPosition;
	return;
	}
	pFile->V7((int)((unsigned int)aiPosition), NiFile_ms_iSeekCur);
}
}   // namespace ns_BGSSaveLoadFile_SeekCurrent

// @f4 0x140cda5b0  game/savegame/BGSSaveLoadFile.cpp:114
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BGSSaveLoadFile_GetFileName(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x108));
    if (value1 != 0) {
        return (value1 + 0x6C);
    }
    return "Unknown";
}

// @f4 0x140cda5d0  game/savegame/BGSSaveLoadFile.cpp:124
namespace ns_BGSSaveLoadFile_CreateFileA {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BSFile;

class BGSSaveLoadFile
{
public:
    BGSSaveLoadFile(const char* apFileName, bool abWrite, unsigned int aiBufferSize) throw();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    static BGSSaveLoadFile* CreateFileA(const char* apFileName, bool abWrite, unsigned int aiBufferSize);

    char pSaveFileName[260];
    BSFile* pFile;
    unsigned int iSimulatedFileSize;
    unsigned int iSimulatedFilePosition;
};

// src: PC_PDB_2019 0x140cda5d0
BGSSaveLoadFile* BGSSaveLoadFile::CreateFileA(const char* apFileName, bool abWrite, unsigned int aiBufferSize)
{
    ScopedMemoryContext context(0x58);
    return new BGSSaveLoadFile(apFileName, abWrite, aiBufferSize);
}
}   // namespace ns_BGSSaveLoadFile_CreateFileA

// @f4 0x140cda690  game/savegame/BGSSaveLoadFile.cpp:119
// Copies a_source into a 260-character buffer (MAX_PATH) with the bounds-checked C runtime copy.
void BGSSaveLoadFile_SetSaveFileName(char* a_buffer, const char* a_source)
{
	strcpy_s(a_buffer, 260, a_source);
}

// @f4 0x140cda6b0  game/savegame/BGSSaveLoadFile.cpp:137
// src: PC_PDB_2019 0x140cda6b0 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint64_t BGSSaveLoadFileEntry_ctor(uint8_t* self, uint8_t* apFileName, uint32_t aiDeviceID)
{
    uint64_t v0;
    uint8_t* allocate;
    *(uint32_t*)((uint8_t*)(self + 0x34) + 4) = (uint32_t)0xffffffff; ((fields::BGSSaveLoadFileEntry *)self)->uiSaveGameNumber = (uint32_t)0xffffffff;
    *(uint32_t *)&((fields::BGSSaveLoadFileEntry *)self)->iDeviceID = aiDeviceID;
    *(uint64_t *)&((fields::BGSSaveLoadFileEntry *)self)->pPlayerName = (uint64_t)0;
    *(uint64_t *)&((fields::BGSSaveLoadFileEntry *)self)->pPlayerTitle = (uint64_t)0;
    ((uint64_t*)(self + 0x18))[0] = (uint64_t)0;
    *(uint64_t *)&((fields::BGSSaveLoadFileEntry *)self)->pPlayTime = (uint64_t)0;
    *(uint64_t *)&((fields::BGSSaveLoadFileEntry *)self)->pRaceName = (uint64_t)0;
    *(uint32_t *)&((fields::BGSSaveLoadFileEntry *)self)->iVersion = 0;
    *(uint64_t*)(self + 0x3c) = (uint64_t)0;
    *(uint64_t*)(self + 0x44) = (uint64_t)0;
    ((fields::BGSSaveLoadFileEntry *)self)->iScreenshotOffset = 0;
    *(uint16_t*)(self + 0x64) = (uint16_t)0x0;
    *(uint8_t *)&((fields::BGSSaveLoadFileEntry *)self)->NeedsSync = (uint8_t)0x0;
    *(uint64_t*)(self + 0x50) = (uint64_t)0;
    *(uint64_t*)(self + 0x58) = (uint64_t)0;
    v0 = strlen((const char*)apFileName);
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (v0 + (uint64_t)1), 0, false);
    *(uint64_t*)(self) = (uint64_t)allocate;
    strcpy_s((char*)allocate, (v0 + (uint64_t)1), (const char*)apFileName);
    return (uint64_t)self;
}

// @f4 0x140cda780  game/savegame/BGSSaveLoadFile.cpp:146
namespace ns_BGSSaveLoadFileEntry_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_dtor(char* self)
{
    int value1 = MemoryManager_Instance_uiinitFence;
    char* value2 = *reinterpret_cast<char**>(self);
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(value2, false);
    int value5 = MemoryManager_Instance_uiinitFence;
    char* value6 = *reinterpret_cast<char**>((self + 0x20));
    if (value5 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(value6, false);
    int value10 = MemoryManager_Instance_uiinitFence;
    char* value11 = *reinterpret_cast<char**>((self + 0x18));
    if (value10 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(value11, false);
    int value15 = MemoryManager_Instance_uiinitFence;
    char* value16 = *reinterpret_cast<char**>((self + 0x8));
    if (value15 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(value16, false);
    int value20 = MemoryManager_Instance_uiinitFence;
    char* value21 = *reinterpret_cast<char**>((self + 0x10));
    if (value20 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(value21, false);
    int value25 = MemoryManager_Instance_uiinitFence;
    char* value26 = *reinterpret_cast<char**>((self + 0x28));
    if (value25 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(value26, false);
}
}   // namespace ns_BGSSaveLoadFileEntry_dtor

// @f4 0x140cda8d0  game/savegame/BGSSaveLoadFile.cpp:159
namespace ns_BGSSaveLoadFileEntry_SaveGame {
struct BGSSaveLoadFileEntry;

class BGSSaveLoadManager
{
public:
    void RemoveSaveGame(BGSSaveLoadFileEntry* entry);
};

struct SaveFile
{
    char pad00;
};

struct BGSSaveLoadFileEntry
{
    SaveFile* file;           // 0x00
    char pad08[0x60 - 8];
    uint32_t id;                        // 0x60

    bool SaveGame();
};

extern BGSSaveLoadManager* pSaveLoadManager;

bool BGSSaveLoadManager_IsSaveFileNameGenerated(SaveFile* file);
bool BGSSaveLoadManager_IsSaveFileNameAutosave(SaveFile* file);
bool BGSSaveLoadManager_IsSaveFileNameQuicksave(SaveFile* file);
bool BGSSaveLoadManager_IsSaveFileNameExitsave(SaveFile* file);
bool BGSSaveLoadManager_SaveGame(BGSSaveLoadManager* manager, SaveFile* file, uint32_t id, uint32_t flags, bool flag);
void BGSSaveLoadManager_DeleteSaveFile(BGSSaveLoadManager* manager, SaveFile* file, uint32_t id, uint32_t flags);

bool BGSSaveLoadFileEntry::SaveGame()
{
    if (BGSSaveLoadManager_IsSaveFileNameGenerated(file) || BGSSaveLoadManager_IsSaveFileNameAutosave(file) || BGSSaveLoadManager_IsSaveFileNameQuicksave(file) || BGSSaveLoadManager_IsSaveFileNameExitsave(file))
    {
        if (!BGSSaveLoadManager_SaveGame(pSaveLoadManager, 0, id, 0, true))
            return false;
        BGSSaveLoadManager_DeleteSaveFile(pSaveLoadManager, file, id, 0);
    }
    else
    {
        if (!BGSSaveLoadManager_SaveGame(pSaveLoadManager, file, id, 0, true))
            return false;
    }
    pSaveLoadManager->RemoveSaveGame(this);
    return true;
}
}   // namespace ns_BGSSaveLoadFileEntry_SaveGame

// @f4 0x140cda990  game/savegame/BGSSaveLoadFile.cpp:184
namespace ns_BGSSaveLoadFileEntry_LoadGame {
void BGSSaveLoadManager_LoadGame(char*, char*, uint32_t, uint32_t, uint8_t, uint8_t);
extern char* pSaveLoadManager;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_LoadGame(char* self)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x60));
    char* value2 = *reinterpret_cast<char**>(self);
    char* value3 = pSaveLoadManager;
    BGSSaveLoadManager_LoadGame(value3, value2, value1, 0, 0x1, 0x0);
}
}   // namespace ns_BGSSaveLoadFileEntry_LoadGame

// @f4 0x140cda9c0  game/savegame/BGSSaveLoadFile.cpp:190
namespace ns_BGSSaveLoadFileEntry_DeleteGame {
void BGSSaveLoadManager_DeleteSaveFile(char*, char*, uint32_t, uint32_t);
void BGSSaveLoadManager_RemoveSaveGame(char*, char*);
extern char* pSaveLoadManager;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveLoadFileEntry_DeleteGame(char* self)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x60));
    char* value2 = *reinterpret_cast<char**>(self);
    char* value3 = pSaveLoadManager;
    BGSSaveLoadManager_DeleteSaveFile(value3, value2, value1, 0);
    char* value5 = pSaveLoadManager;
    BGSSaveLoadManager_RemoveSaveGame(value5, self);
}
}   // namespace ns_BGSSaveLoadFileEntry_DeleteGame

// @f4 0x140cdaa00  game/savegame/BGSSaveLoadFile.cpp:355
struct LazyObject {
    void* source;
    void* object;

    void BGSSaveLoadFileEntry_LoadData();
    void* BGSSaveLoadFileEntry_GetPlayerName();
};

// Returns the object, creating it first when it does not exist yet.
void* LazyObject::BGSSaveLoadFileEntry_GetPlayerName()
{
    if (!object) {
        BGSSaveLoadFileEntry_LoadData();
    }
    return object;
}

// @f4 0x140cdaa30  game/savegame/BGSSaveLoadFile.cpp:393
namespace ns_BGSSaveLoadFileEntry_GetPlayerLevel {
struct BGSSaveLoadFileEntry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t iVersion;
    uint32_t uiSaveGameNumber;
    int iPlayerLevel;
    int GetPlayerLevel();
};

void BGSSaveLoadFileEntry_LoadData(BGSSaveLoadFileEntry* self);

// BGSSaveLoadFileEntry_GetPlayerLevel: returns the index, computing it on first use (-1 means not computed).  src: reasoned name (placeholder kept)
int BGSSaveLoadFileEntry::GetPlayerLevel()
{
    if (iPlayerLevel == -1)
        BGSSaveLoadFileEntry_LoadData(this);
    return iPlayerLevel;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetPlayerLevel

// @f4 0x140cdaa60  game/savegame/BGSSaveLoadFile.cpp:366
namespace ns_BGSSaveLoadFileEntry_GetPlayTime {
// A game object whose cached data pointer is created on first access.
// src: reasoned from the lazy-init getter at 0x140cdaa60 and its initializer
// at 0x140cdad80 (which allocates through the global allocator).
struct CachedDataHolder {
    char pad[0x20];
    void* data;  // +0x20
};

void BGSSaveLoadFileEntry_LoadData(CachedDataHolder* self);

// Returns the cached data, creating it on first access.
void* CachedDataHolder_GetData(CachedDataHolder* self)
{
    if (!self->data)
        BGSSaveLoadFileEntry_LoadData(self);
    return self->data;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetPlayTime

// @f4 0x140cdaa90  game/savegame/BGSSaveLoadFile.cpp:414
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
    uint16_t unk64;
    uint8_t unk66;
};

unsigned int BGSSaveLoadFileEntry_GetNeedsSync(UnkObject* self) {
    return self->unk66;
}

// @f4 0x140cdaaa0  game/savegame/BGSSaveLoadFile.cpp:204
namespace ns_BGSSaveLoadFileEntry_GetScreenshot {
struct Manager;
struct Entry;
struct Target;

struct BGSSaveLoadFileEntry {
	void* pFileName;
	uint8_t unk08[0x3c];
	uint32_t iScreenshotWidth;
	uint32_t iScreenshotHeight;
	uint32_t iScreenshotOffset;
	uint8_t unk50[0x10];
	uint32_t iDeviceID;
	uint8_t bLoaded;
    void GetScreenshot(uint32_t mode, Target* target, uint32_t last);
};

extern Manager* pSaveLoadManager;

Entry* BGSSaveLoadManager_OpenSaveFile(Manager* manager, void* source, uint32_t first, uint32_t second, uint32_t extra);
void BGSSaveLoadFileEntry_LoadData_BGSSaveLoadFile(BGSSaveLoadFileEntry* request, Entry* entry);
void BGSSaveLoadHeader_LoadScreenshot(Target* target, Entry* entry, uint32_t a, uint32_t b, uint32_t c, uint32_t mode, uint32_t d);
void BGSSaveLoadManager_CloseSaveFile(Manager* manager, Entry* entry, uint32_t flags);

void BGSSaveLoadFileEntry::GetScreenshot(uint32_t type, Target* aspTexture, uint32_t aeUsage)
{
	uint32_t a, b, c;
	if (type == UIST_SCENE) {
		a = iScreenshotOffset;
		b = iScreenshotWidth;
		c = iScreenshotHeight;
	} else {
		c = b = a = 0;
	}
	Entry* entry = BGSSaveLoadManager_OpenSaveFile(pSaveLoadManager, pFileName, 0, BGSSaveLoadManager::SAVEFILE_SCREENSHOT, iDeviceID);
	if (entry) {
		if (!bLoaded)
			BGSSaveLoadFileEntry_LoadData_BGSSaveLoadFile(this, entry);
		BGSSaveLoadHeader_LoadScreenshot(aspTexture, entry, a, b, c, type, aeUsage);
		BGSSaveLoadManager_CloseSaveFile(pSaveLoadManager, entry, 0);
	}
}
}   // namespace ns_BGSSaveLoadFileEntry_GetScreenshot

// @f4 0x140cdab70  game/savegame/BGSSaveLoadFile.cpp:340
namespace ns_BGSSaveLoadFileEntry_GetScreenshotHeight_UI_SCREENSHOT_TYPE {
struct BGSSaveLoadFileEntry;

struct BGSSaveLoadFileEntry
{
	char pad00[0x48];
	unsigned int iScreenshotHeight;
    unsigned int GetScreenshotHeight(unsigned int auiArg1);
};

void BGSSaveLoadFileEntry_LoadData();

unsigned int BGSSaveLoadFileEntry::GetScreenshotHeight(unsigned int type)
{
	BGSSaveLoadFileEntry_LoadData();
	if (!(unsigned int)type)
	{
	return iScreenshotHeight;
	}
	return 0;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetScreenshotHeight_UI_SCREENSHOT_TYPE

// @f4 0x140cdabb0  game/savegame/BGSSaveLoadFile.cpp:378
namespace ns_BGSSaveLoadFileEntry_GetSaveCreationFileTime {
extern "C" void BGSSaveLoadFileEntry_LoadData(void* self);

struct BGSSaveLoadFileEntry {
    uint64_t unk00[11];
    uint32_t SaveTime_dwLowDateTime;
    uint32_t SaveTime_dwHighDateTime;
};

extern "C" void BGSSaveLoadFileEntry_GetSaveCreationFileTime(BGSSaveLoadFileEntry* self, uint64_t* arFileTime)
{
    if (self->SaveTime_dwHighDateTime == 0 && self->SaveTime_dwLowDateTime == 0) {
        BGSSaveLoadFileEntry_LoadData(self);
    }
    *arFileTime = *reinterpret_cast<uint64_t*>(&self->SaveTime_dwLowDateTime);
}
}   // namespace ns_BGSSaveLoadFileEntry_GetSaveCreationFileTime

// @f4 0x140cdac00  game/savegame/BGSSaveLoadFile.cpp:271
namespace ns_BGSSaveLoadFileEntry_CalculateFileTime {
struct Manager;

extern Manager* pSaveLoadManager;

union _FILETIME {
    uint64_t full;
    struct {
        uint32_t low;
        uint32_t high;
    } halves;
};

struct BGSSaveLoadFileEntry {
    void* pFileName;
    uint8_t unk08[0x48];
    _FILETIME FileTime;
    void CalculateFileTime();
};

struct WorkBuffer {
    uint8_t data[0x110];
};


struct Info {
    uint64_t AccessTime;
    uint64_t ModifyTime;
    uint64_t CreateTime;
    uint64_t uiFileSize;
};

void BGSSaveLoadManager_GetFullPath(void* manager, void* source, WorkBuffer* work, uint32_t flags);
void BSSystemFile_ctor_char(BSSystemFile* result, WorkBuffer* work, uint32_t a, uint32_t b, uint8_t c, uint64_t d, uint8_t e);
uint32_t BSSystemFile_DoGetInfo(BSSystemFile* result, Info* out);
void BSSystemFile_dtor(BSSystemFile* result);

void BGSSaveLoadFileEntry::CalculateFileTime()
{
    if (FileTime.halves.high != 0 || FileTime.halves.low != 0)
        return;

    BSSystemFile infofile;
    Info info;
    WorkBuffer pfullFileName;

    BGSSaveLoadManager_GetFullPath((*&pSaveLoadManager), pFileName, &pfullFileName, 0);
    BSSystemFile_ctor_char(&infofile, &pfullFileName, BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE, 0, 0, 0);

    if ((infofile.uiFlags & 0x3fffffff) == 0)
    {
        uint32_t code = BSSystemFile_DoGetInfo(&infofile, &info);
        infofile.uiFlags = (infofile.uiFlags & 0x80000000u) | code;
        if (code == 0)
            FileTime.full = info.ModifyTime;
    }

    BSSystemFile_dtor(&infofile);
}
}   // namespace ns_BGSSaveLoadFileEntry_CalculateFileTime

// @f4 0x140cdacb0  game/savegame/BGSSaveLoadFile.cpp:328
// An object holding a pair of 32-bit values at +0x58/+0x5C (its earlier fields are not known here).
struct ValuePairHolder
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	int m_first;   // 58
	int m_second;  // 5C

	void BGSSaveLoadFileEntry_SetSaveTime(int a_first, int a_second);
};

// Sets both values of the pair.
void ValuePairHolder::BGSSaveLoadFileEntry_SetSaveTime(int a_first, int a_second)
{
	m_first = a_first;
	m_second = a_second;
}

// @f4 0x140cdacc0  game/savegame/BGSSaveLoadFile.cpp:347
extern "C" void BGSSaveLoadFileEntry_LoadData(void* self);

extern "C" uint32_t BGSSaveLoadFileEntry_GetScreenShotsSize(void* self)
{
    BGSSaveLoadFileEntry_LoadData(self);
    uint32_t a = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x44);
    BGSSaveLoadFileEntry_LoadData(self);
    uint32_t b = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x48);
    return (a * b) << 2;
}

// @f4 0x140cdad10  game/savegame/BGSSaveLoadFile.cpp:298
namespace ns_BGSSaveLoadFileEntry_IsExitsave {
class BGSSaveLoadFileEntry;
void BGSSaveLoadManager_IsSaveFileNameExitsave(void*);

void BGSSaveLoadFileEntry_IsExitsave(BGSSaveLoadFileEntry* apArg1)
{
    BGSSaveLoadManager_IsSaveFileNameExitsave(*(void**)apArg1);
}
}   // namespace ns_BGSSaveLoadFileEntry_IsExitsave

// @f4 0x140cdad20  game/savegame/BGSSaveLoadFile.cpp:303
namespace ns_BGSSaveLoadFileEntry_IsQuicksave {
class BGSSaveLoadFileEntry;
void BGSSaveLoadManager_IsSaveFileNameQuicksave(void*);

void BGSSaveLoadFileEntry_IsQuicksave(BGSSaveLoadFileEntry* apArg1)
{
    BGSSaveLoadManager_IsSaveFileNameQuicksave(*(void**)apArg1);
}
}   // namespace ns_BGSSaveLoadFileEntry_IsQuicksave

// @f4 0x140cdad30  game/savegame/BGSSaveLoadFile.cpp:308
namespace ns_BGSSaveLoadFileEntry_IsAutosave {
class BGSSaveLoadFileEntry;
void BGSSaveLoadManager_IsSaveFileNameAutosave(void*);

void BGSSaveLoadFileEntry_IsAutosave(BGSSaveLoadFileEntry* apArg1)
{
    BGSSaveLoadManager_IsSaveFileNameAutosave(*(void**)apArg1);
}
}   // namespace ns_BGSSaveLoadFileEntry_IsAutosave

// @f4 0x140cdad40  game/savegame/BGSSaveLoadFile.cpp:313
void BGSSaveLoadManager_IsSaveFileNameModded(void*);

void BGSSaveLoadFileEntry_IsModded(void* apArg1)
{
    BGSSaveLoadManager_IsSaveFileNameModded(*(void**)apArg1);
}

// @f4 0x140cdad50  game/savegame/BGSSaveLoadFile.cpp:318
namespace ns_BGSSaveLoadFileEntry_IsCorrupt {
struct BGSSaveLoadFileEntry
{
    bool Failed() const
    {
        return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x65);
    }
    bool IsCorrupt();
};

void BGSSaveLoadFileEntry_LoadData(BGSSaveLoadFileEntry* load);

bool BGSSaveLoadFileEntry::IsCorrupt()
{
    if (Failed())
        return true;

    BGSSaveLoadFileEntry_LoadData(this);
    return Failed();
}
}   // namespace ns_BGSSaveLoadFileEntry_IsCorrupt

// @f4 0x140cdad80  game/savegame/BGSSaveLoadFile.cpp:224
struct BGSSaveLoadFileEntry;
struct Result1;

struct BGSSaveLoadFileEntry
{
	unsigned __int64 pFileName;
	char pad08[0x58];
	unsigned int iDeviceID;
	unsigned char bLoaded;
	unsigned char bCorrupt;
	unsigned char NeedsSync;
    void LoadData();
};

struct Result1
{
	char pad00[0x258];
	unsigned int u258;
};

extern unsigned __int64 pSaveLoadManager;
unsigned __int64 BGSSaveLoadManager_OpenSaveFile(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned int);
Result1* BSSaveDataSystemUtility_QInstance();
void BGSSaveLoadFileEntry_LoadData_BGSSaveLoadFile(BGSSaveLoadFileEntry*, unsigned __int64);
void BGSSaveLoadManager_CloseSaveFile(unsigned __int64, unsigned __int64, unsigned int);

void BGSSaveLoadFileEntry::LoadData()
{
	if (!bLoaded)
	{
	if (!bCorrupt)
	{
	unsigned __int64 u602 = BGSSaveLoadManager_OpenSaveFile(pSaveLoadManager, pFileName, 0, BGSSaveLoadManager::SAVEFILE_LOAD, iDeviceID);
	if (!u602)
	{
	bCorrupt = 1;
	return;
	}
	Result1* instance = BSSaveDataSystemUtility_QInstance();
	if (!instance->u258)
	{
	BGSSaveLoadFileEntry_LoadData_BGSSaveLoadFile(this, u602);
	NeedsSync = 0;
	}
	else
	{
	unsigned int u2582 = instance->u258;
	if (u2582 == 1)
	{
	NeedsSync = (unsigned char)u2582;
	}
	}
	BGSSaveLoadManager_CloseSaveFile(pSaveLoadManager, u602, 0);
	}
	}
}

// @f4 0x140cdae20  game/savegame/BGSSaveLoadFile.cpp:254
namespace ns_BGSSaveLoadFileEntry_LoadData_BGSSaveLoadFile {
extern "C" void BGSSaveLoadHeader_LoadHeaderData(void* self, void* a);
extern "C" bool BGSSaveLoadManager_IsSaveFileNameCustom(void* self, void* a);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* pSaveLoadManager;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dest, size_t size, const char* src);

struct BGSSaveLoadFileEntry {
    void* pFileName;
    uint8_t unk08[0x10];
    void* pLocation;
    uint8_t unk20[0x44];
    uint8_t bLoaded;
};

extern "C" void BGSSaveLoadFileEntry_LoadData_BGSSaveLoadFile(BGSSaveLoadFileEntry* self, BGSSaveLoadFile* apFile)
{
    BGSSaveLoadHeader_LoadHeaderData(apFile, self);
    char* ptr = static_cast<char*>(self->pFileName);
    if (BGSSaveLoadManager_IsSaveFileNameCustom(pSaveLoadManager, ptr)) {
        void* rbx = self->pLocation;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        int64_t len = -1;
        char* rax = static_cast<char*>(self->pFileName);
        do {
            ++len;
        } while (rax[len] != 0);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (uint64_t)(len + 1), 0, false);
        self->pLocation = mem;
        strcpy_s(static_cast<char*>(mem), (size_t)(len + 1), static_cast<const char*>(self->pFileName));
    }
    self->bLoaded = 1;
}
}   // namespace ns_BGSSaveLoadFileEntry_LoadData_BGSSaveLoadFile

// @f4 0x140cdaf00  game/savegame/BGSSaveLoadFile.h:83
namespace ns_BGSSaveLoadFileEntry_GetScreenshotHeight {
void BGSSaveLoadFileEntry_LoadData(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadFileEntry_GetScreenshotHeight(char* self)
{
    BGSSaveLoadFileEntry_LoadData(self);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((self + 0x48));
    return value2;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetScreenshotHeight

// @f4 0x140cdaf20  game/savegame/BGSSaveLoadFile.h:82
namespace ns_BGSSaveLoadFileEntry_GetScreenshotWidth {
void BGSSaveLoadFileEntry_LoadData(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t BGSSaveLoadFileEntry_GetScreenshotWidth(char* self)
{
    BGSSaveLoadFileEntry_LoadData(self);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((self + 0x44));
    return value2;
}
}   // namespace ns_BGSSaveLoadFileEntry_GetScreenshotWidth
