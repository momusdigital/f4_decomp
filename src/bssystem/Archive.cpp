// Functions of bssystem/Archive in the original source (src: PDB 1.10.155).
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <io.h>
#include <atomic>
#include <stddef.h>
#include "MemoryManager.h"
#include "NiPointer_NiTexture.h"
#include <new>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "NiPointer.h"
#include "shared/SourceStruct.h"
#include "shared/NiBinaryStream.h"
#include "shared/BSStringT.h"
#include "types/FileFinder.h"
#include "types/BSHash.h"
#include "types/internal_state.h"
#include "types/z_stream_s.h"
#include "types/BSFileEntry.h"
#include "types/BSDirectoryEntry.h"

// @f4 0x141b59f10  bssystem/Archive.cpp:78
namespace ns_FindTexturePathOffset {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* s1, const char* s2, size_t n);

extern "C" int FindTexturePathOffset(const char* apPath, bool abStripTexture)
{
    const char* rbx = apPath;
    if (apPath[1] == ':') {
        rbx = apPath + 3;
    }
    if (*rbx == '\\') {
        ++rbx;
    }
    if (_strnicmp(rbx, "data\\", 5) == 0) {
        rbx += 5;
    }
    if (abStripTexture != 0) {
        if (_strnicmp(rbx, "textures\\", 9) == 0) {
            rbx += 9;
        }
    }
    return static_cast<int>(rbx - apPath);
}
}   // namespace ns_FindTexturePathOffset

// @f4 0x141b59fa0  bssystem/Archive.cpp:124
namespace ns_StandardizeTexturePath {
extern "C" __declspec(dllimport) int __cdecl _strnicmp(const char* a, const char* b, size_t n);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __cdecl _strlwr_s(char* str, size_t size);

// src: PC_PDB_2019 0x141b59fa0
bool StandardizeTexturePath(char const* apInPath, char* apOutPath, unsigned int aiOutSize)
{
    apOutPath[0] = 0;
    const char* path = apInPath;
    const char* current = apInPath;
    unsigned int outSize = aiOutSize;

    if (apInPath[1] == ':')
        current = apInPath + 3;
    if (*current == '\\')
        ++current;
    if (_strnicmp(current, "data\\", 5) == 0)
        current += 5;

    unsigned int skip = (unsigned int)(current - path);
    strcat_s(apOutPath, outSize, path + skip);
    _strlwr_s(apOutPath, outSize);
    return true;
}
}   // namespace ns_StandardizeTexturePath

// @f4 0x141b5a040  bssystem/Archive.cpp:154
namespace ns_StandardizeModelPath {
extern const char str_spt[];  // 3-char extension

// src: PC_PDB_2019 0x141b5a040
void StandardizeModelPath(const char* apFileName, char* apStandardizedFileName, unsigned __int64 auiOutSize)
{
	size_t len = strlen(apFileName);
	if (len > 3 && !_stricmp(apFileName + len - 3, str_spt)) {
		strcpy_s(apStandardizedFileName, auiOutSize, "Trees");
		strcat_s(apStandardizedFileName, auiOutSize, apFileName);
	} else if (_strnicmp(apFileName, "meshes\\", 7)) {
		strcpy_s(apStandardizedFileName, auiOutSize, "meshes\\");
		strcat_s(apStandardizedFileName, auiOutSize, apFileName);
	} else {
		strcpy_s(apStandardizedFileName, auiOutSize, apFileName);
	}
}
}   // namespace ns_StandardizeModelPath

// @f4 0x141b5a110  bssystem/Archive.cpp:326
namespace ns_ArchiveManager_Init {

void MemoryManager_UpdateInitState(void* allocator, int* state);
extern "C" void* MemoryManager_Allocate(void* allocator, size_t count, unsigned int flags, bool zero);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern bool ArchiveManager_bUseArchives;
extern void* ArchiveManager_sMasterArchiveList;
extern char ArchiveManager_sMasterFilePath;
extern uint64_t ArchiveManager_uiArchiveFileBufferSizeS;
extern char str_empty;
extern int (*imp_strcpy_s)(char* strDestination, size_t numberOfElements, const char* strSource);

// src: PC_PDB_2019 0x141b5a110
void ArchiveManager_Init(bool abUseArchives, const char* apMasterFilePath, const char* apArchiveList, uint64_t auiFileBufferSize)
{
    uint64_t size = auiFileBufferSize;

    ArchiveManager_bUseArchives = abUseArchives;

    if (apArchiveList != 0)
    {
        size_t length = strlen(apArchiveList);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* buffer = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, length + 1, 0, false);
        ArchiveManager_sMasterArchiveList = buffer;
        imp_strcpy_s((char*)buffer, length + 1, apArchiveList);
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* buffer = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0, 0, false);
        ArchiveManager_sMasterArchiveList = buffer;
        *(char*)buffer = 0;
    }

    if (apMasterFilePath != 0)
        imp_strcpy_s(&ArchiveManager_sMasterFilePath, 0x104, apMasterFilePath);
    else
        imp_strcpy_s(&ArchiveManager_sMasterFilePath, 0x104, &str_empty);
    ArchiveManager_uiArchiveFileBufferSizeS = size;
}
}   // namespace ns_ArchiveManager_Init

// @f4 0x141b5a250  bssystem/Archive.cpp:368
namespace ns_ArchiveManager_SetInvalidation {
extern char     MemoryManager_Instance_cbuffer[];  // MemoryManager instance
extern uint32_t MemoryManager_Instance_uiinitFence;    // MemoryManager init state

class MemoryManager  // src: RTTI
{
public:
	static MemoryManager& GetSingleton()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
	}

	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned);

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state);
};

extern bool  ArchiveManager_bInvalidateOlderFiles;
extern char* ArchiveManager_sArchiveInvalidationFile;

void ArchiveManager_SetInvalidation(bool abInvalidate, const char* apInvalidationFile)
{
	ArchiveManager_bInvalidateOlderFiles = abInvalidate;
	if (apInvalidationFile) {
		size_t length = strlen(apInvalidationFile);
		ArchiveManager_sArchiveInvalidationFile = static_cast<char*>(MemoryManager::GetSingleton().Allocate(length + 1, 0, false));
		strcpy_s(ArchiveManager_sArchiveInvalidationFile, length + 1, apInvalidationFile);
	}
}
}   // namespace ns_ArchiveManager_SetInvalidation

// @f4 0x141b5a2e0  bssystem/Archive.cpp:379
namespace ns_ArchiveManager_Shutdown {
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern void* ArchiveManager_sArchiveInvalidationFile;
extern void* ArchiveManager_sMasterArchiveList;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Releases the two global buffers through the pool allocator.
void ArchiveManager_Shutdown()
{
    void* first = ArchiveManager_sArchiveInvalidationFile;
    if (first) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, first, 0);
    }
    void* second = ArchiveManager_sMasterArchiveList;
    if (second) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, 0);
    }
}
}   // namespace ns_ArchiveManager_Shutdown

// @f4 0x141b5a7f0  bssystem/Archive.cpp:538
namespace ns_ArchiveManager_OpenArchive {
typedef uint64_t vfunc_t(...);

class Archive;
class ArchiveManager;
class MemoryManager;
void * AllocateDefaultAlignedBytes(unsigned __int64);
class ArchiveManager {
public:
    static Archive * OpenArchive(char const * apArchiveName, unsigned short aiForceArchiveType, bool abInvalidateOtherArchives);
};
class MemoryManager {
    friend class ArchiveManager;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern char ArchiveManager_bUseArchives;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * FileFinder_pFinder;
extern uint8_t * ArchiveManager_pArchiveList;

uint8_t BSTArrayBase_ctor(uint8_t *);
uint8_t BSTArrayHeapAllocator_ctor(uint8_t *);

uint64_t Archive_ctor(uint8_t *, char *, uint64_t, bool, bool);
uint32_t BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141b5a7f0
Archive * ArchiveManager::OpenArchive(char const * apArchiveName, unsigned short aiForceArchiveType, bool abInvalidateOtherArchives)
{
    char * a1 = (char *)apArchiveName;
    uint32_t FVar1;
    uint8_t *v2;
    uint8_t *self;
    char pnewPath [272];
    char pnewPath2 [272];

    if (((ArchiveManager_bUseArchives == '\0') || (strcpy_s(pnewPath,0x104,a1), FileFinder_pFinder == (uint8_t *)0x0)) || (FVar1 = ((uint32_t)(((FileFinder *)(FileFinder_pFinder))->Exist((char const *)(a1), pnewPath, 1, 0xffffffff))), FVar1 == 0)) {
        return (Archive *)((uint8_t *)0x0);
    }
    strcpy_s(pnewPath2,0x104,pnewPath);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x260, 0, false)));
    v2 = v2 != 0 ? (uint8_t *)Archive_ctor(v2,pnewPath2,0x40000,false,abInvalidateOtherArchives) : 0;
    if (v2 != (uint8_t *)0x0) {
        if ((v2[0x4c] != (uint8_t)0x0) && (((uint8_t)v2[0x238] & 1) == 0)) {
            if (ArchiveManager_pArchiveList == (uint8_t *)0x0) {
                self = ((uint8_t *)(AllocateDefaultAlignedBytes(0x18)));
                if (self != (uint8_t *)0x0) {
                    BSTArrayHeapAllocator_ctor(self);
                    BSTArrayBase_ctor((uint8_t *)(self + 0x10));
                    ArchiveManager_pArchiveList = self;
                }
                else {
                    ArchiveManager_pArchiveList = (uint8_t *)0x0;
                }
            }
            BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive(ArchiveManager_pArchiveList,v2);
            if (aiForceArchiveType != 0) {
                *(uint16_t *)(v2 + 0x1e0) = aiForceArchiveType;
            }
        }
        else {
            ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)v2))(v2,1);
            v2 = 0;
        }
    }
    return (Archive *)(v2);
}
}   // namespace ns_ArchiveManager_OpenArchive

// @f4 0x141b5abe0  bssystem/Archive.cpp:664
namespace ns_ArchiveManager_CloseArchive {
struct Localm118;

struct Localm118
{
	char pad00[0x110];
};

extern unsigned __int64 ArchiveManager_pArchiveList;
extern unsigned __int64 FileFinder_pFinder;
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);
unsigned int FileFinder_Exist(unsigned __int64, unsigned __int64, void*, unsigned int, unsigned int);
unsigned __int64 ArchiveManager_GetArchive(void*);
unsigned char ArchiveManager_RemoveArchive(unsigned __int64);

unsigned char ArchiveManager_CloseArchive(unsigned __int64 apArchiveName)
{
	Localm118 pnewPath;
	if (ArchiveManager_pArchiveList)
	{
	strcpy_s((char*)&pnewPath, 0x104, (const char*)apArchiveName);
	unsigned __int64 v0 = FileFinder_pFinder;
	if (v0)
	{
	unsigned int exist = FileFinder_Exist(v0, apArchiveName, &pnewPath, 1, 0xffffffff);
	if ((unsigned int)exist)
	{
	unsigned __int64 archive = ArchiveManager_GetArchive(&pnewPath);
	unsigned char removeArchive = ArchiveManager_RemoveArchive(archive);
	return (unsigned char)removeArchive;
	}
	}
	}
	return 0;
}
}   // namespace ns_ArchiveManager_CloseArchive

// @f4 0x141b5ac70  bssystem/Archive.cpp:684
namespace ns_ArchiveManager_CloseAll {
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
class MemoryManager;
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);

static inline MemoryManager *manager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (!newRefCount)
      DeleteThis();
  }
};
class Archive {
public:
  char streamState[0x1b0];
  NiRefObject ref;
};
struct ArchivePtr {
  Archive *ptr;
  void assign(Archive *other) {
    if (ptr != other) {
      Archive *old = ptr;
      if (other)
        _InterlockedIncrement(&other->ref.m_uiRefCount);
      ptr = other;
      if (old)
        old->ref.DecRefCount();
    }
  }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {};
extern void BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor(ArchiveArray *);
extern ArchiveArray *ArchiveManager_pArchiveList;
struct HashArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSHash *operator[](unsigned i) const {
    return static_cast<BSHash **>(data)[i];
  }
};
extern HashArray *ArchiveManager_pInvalidateFileNameHashes, *ArchiveManager_pInvalidateDirectoryHashes;
struct ArchiveCache {
  ArchivePtr first[9], second[9];
};
extern ArchiveCache ArchiveManager_spMasterArchives;
class ArchiveManager {
public:
  static void CloseAll();
};

// src: PC_PDB_2019 0x141b5ac70
void ArchiveManager::CloseAll() {
  if (ArchiveManager_pArchiveList) {
    ArchiveArray *all = ArchiveManager_pArchiveList;
    BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor(all);
    MemoryManager_Deallocate(manager(), all, false);
    ArchiveManager_pArchiveList = 0;
  }
  if (ArchiveManager_pInvalidateFileNameHashes) {
    for (unsigned i = 0; i < ArchiveManager_pInvalidateFileNameHashes->size; ++i)
      MemoryManager_Deallocate(manager(), (*ArchiveManager_pInvalidateFileNameHashes)[i], false);
    HashArray *files = ArchiveManager_pInvalidateFileNameHashes;
    if (files->data) {
      files->Deallocate();
      files->size = 0;
    }
    BSTArrayBase_dtor(files);
    BSTArrayHeapAllocator_dtor(files);
    MemoryManager_Deallocate(manager(), files, false);
  }
  if (ArchiveManager_pInvalidateDirectoryHashes) {
    for (unsigned i = 0; i < ArchiveManager_pInvalidateDirectoryHashes->size; ++i)
      MemoryManager_Deallocate(manager(), (*ArchiveManager_pInvalidateDirectoryHashes)[i], false);
    HashArray *directories = ArchiveManager_pInvalidateDirectoryHashes;
    if (directories->data) {
      directories->Deallocate();
      directories->size = 0;
    }
    BSTArrayBase_dtor(directories);
    BSTArrayHeapAllocator_dtor(directories);
    MemoryManager_Deallocate(manager(), directories, false);
  }
  for (unsigned i = 0; i < 9; ++i) {
    ArchiveManager_spMasterArchives.first[i].assign(0);
    ArchiveManager_spMasterArchives.second[i].assign(0);
  }
}
}   // namespace ns_ArchiveManager_CloseAll

// @f4 0x141b5b380  bssystem/Archive.cpp:917
void* ArchiveManager_GetArchiveForFile(void* object, void* key);

// src: reasoned; true when ArchiveManager_GetArchiveForFile finds something. Name unknown.
bool ArchiveManager_FindFile(void* object, void* key)
{
    return ArchiveManager_GetArchiveForFile(object, key) != 0;
}

// @f4 0x141b5b3a0  bssystem/Archive.cpp:929
namespace ns_ArchiveManager_GetFileByFileEntry {
enum ARCHIVE_TYPE_INDEX
{
    ARCHIVE_TYPE_INDEX_0 = 0
};

class BSHash
{
public:
    uint64_t hash;
};

class BSFileEntry : public BSHash
{
public:
    unsigned int iSize;
    unsigned int iOffset;

    bool IsGeneral() const
    {
        return (iOffset & 0x80000000) != 0;
    }
};

class ArchiveFile;
class Archive;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRefCount()
    {
        long count0 = _InterlockedDecrement(&uiRefCount);
        if (count0 == 0)
            DeleteThis();
    }
};

class Archive
{
public:
    uint64_t pad00[0x36];
    NiRefObject refObject;
};

extern "C" Archive* ArchiveManager_spMasterArchives[2][9];
extern "C" ArchiveFile* Archive_GetFileByFileEntry(Archive* apArchive, BSFileEntry* apFileEntry, uint64_t auiBufferSize, char const* apFileName);

class ArchiveManager
{
public:
    static ArchiveFile* GetFileByFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, unsigned int aiBufferSize, char const* apFileName);
};

// src: PC_PDB_2019 0x141b5b3a0
ArchiveFile* ArchiveManager::GetFileByFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, unsigned int aiBufferSize, char const* apFileName)
{
    ArchiveFile* pFile = 0;
    Archive* pArchive = ArchiveManager_spMasterArchives[apFileEntry->IsGeneral()][aeArchiveTypeIndex];
    if (pArchive)
    {
        pArchive->refObject.IncRefCount();
        pFile = Archive_GetFileByFileEntry(pArchive, apFileEntry, aiBufferSize, apFileName);
        pArchive->refObject.DecRefCount();
    }
    return pFile;
}
}   // namespace ns_ArchiveManager_GetFileByFileEntry

// @f4 0x141b5b420  bssystem/Archive.cpp:949
namespace ns_ArchiveManager_GetFileEntryForFile {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class NiRefObject
{
public:
    virtual void v0();
    virtual void Destroy();

    volatile long refCount;     // 0x08
};

struct Slot
{
    char pad00[0x1b0];
    NiRefObject counter;   // 0x1b0
};

extern Slot* ArchiveManager_spMasterArchives[];     // two tables of 9 slots; the second is the fallback

void* Archive_GetFileEntryForFile(Slot* slot) throw();

void* ArchiveManager_GetFileEntryForFile(int aeArchiveTypeIndex)
{
    int64_t i = aeArchiveTypeIndex;
    Slot** table = ArchiveManager_spMasterArchives;
    Slot** entry = &table[i];
    if (*entry == 0)
        entry = &table[9 + i];
    Slot* slot = *entry;
    void* result = 0;
    if (slot)
    {
        _InterlockedIncrement(&slot->counter.refCount);
        result = Archive_GetFileEntryForFile(slot);
        NiRefObject* counter = &slot->counter;
        if (AtomicDecrement(&counter->refCount) == 0)
            counter->Destroy();
    }
    return result;
}
}   // namespace ns_ArchiveManager_GetFileEntryForFile

// @f4 0x141b5b4a0  bssystem/Archive.cpp:965
namespace ns_ArchiveManager_GetFileNameForFileEntry {
extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t n, const char* src);

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (AtomicDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
    volatile long m_uiRefCount;
};

struct BSCriticalSection {
    uint64_t f0, f1, f2, f3, f4;
};


class Archive
{
public:
    char* GetFileNameForFileEntry(BSFileEntry* apFileEntry);

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8;
    NiRefObject refCount;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208;
    BSCriticalSection criticalSection;
};

enum ARCHIVE_TYPE_INDEX { ARCHIVE_TYPE_INDEX_0 = 0 };

class ArchiveManager
{
public:
    static bool GetFileNameForFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, char* apFileName);
};
extern Archive* ArchiveManager_spMasterArchives[2][9];
// src: PC_PDB_2019 0x141b5b4a0
bool ArchiveManager::GetFileNameForFileEntry(ARCHIVE_TYPE_INDEX aeArchiveTypeIndex, BSFileEntry* apFileEntry, char* apFileName) {
    bool result = false;
    bool bFlag = (apFileEntry->iOffset & 0x80000000) != 0;
    Archive* pArchive = ArchiveManager_spMasterArchives[bFlag][aeArchiveTypeIndex];
    if (pArchive)
    {
        _InterlockedIncrement(&pArchive->refCount.m_uiRefCount);
        EnterCriticalSection(&pArchive->criticalSection);
        const char* pName = pArchive->GetFileNameForFileEntry(apFileEntry);
        if (pName)
        {
            strcpy_s(apFileName, 260, pName);
            result = true;
        }
        LeaveCriticalSection(&pArchive->criticalSection);
        pArchive->refCount.DecRefCount();
    }
    return result;
}
}   // namespace ns_ArchiveManager_GetFileNameForFileEntry

// @f4 0x141b5c980  bssystem/Archive.cpp:1467
namespace ns_ArchiveManager_WildCardMatch {
class BSHash;
extern "C" void BSHash_ctor(void* self, void* a, uint32_t b);
extern "C" int BSHash_WildCardCompare(void* self, void* a);

extern "C" bool ArchiveManager_WildCardMatch(void* apSearchName, BSHash* apHash)
{
    uint8_t hash[8];
    BSHash_ctor(hash, apSearchName, ::BSHash::HASH_FILENAME);
    return BSHash_WildCardCompare(apHash, hash) == 0;
}
}   // namespace ns_ArchiveManager_WildCardMatch

// @f4 0x141b5c9e0  bssystem/Archive.cpp:1430
namespace ns_ArchiveManager_GetArchiveTypeFromFileExtension {
enum ARCHIVE_TYPE {
};

// One entry of the extension -> archive type table searched below: the extension without its dot, then its type.
struct ArchiveExtensionType {
    char acExtension[4];
    ARCHIVE_TYPE eType;
};

// The extension table (29 entries: "kf", "nif", "egm", ...).
extern ArchiveExtensionType ArchiveManager_ArchiveTypeExtensionsMap[];

class ArchiveManager {
public:
    static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(const char* apExtension);
};

// src: PC_PDB_2019 0x141b5c9e0
ARCHIVE_TYPE ArchiveManager::GetArchiveTypeFromFileExtension(const char* apExtension) {
    unsigned int uiLow = 0;
    unsigned int uiHigh = 29;
    if (*apExtension == '.') {
        ++apExtension;
    } else if (apExtension[1] == '.') {
        apExtension += 2;
    }

    unsigned int uiHalf;
    unsigned int uiMid;
    int iResult;
    do {
        uiHalf = (uiHigh - uiLow) >> 1;
        uiMid = uiHalf + uiLow;
        iResult = _stricmp(apExtension, ArchiveManager_ArchiveTypeExtensionsMap[uiMid].acExtension);
        if (iResult > 0) {
            uiLow = uiMid;
        } else if (iResult < 0) {
            uiHigh = uiMid;
        } else {
            break;
        }
    } while (uiHalf != 0);

    if (iResult == 0) {
        return ArchiveManager_ArchiveTypeExtensionsMap[uiMid].eType;
    }
    return static_cast<ARCHIVE_TYPE>(0x100);
}
}   // namespace ns_ArchiveManager_GetArchiveTypeFromFileExtension

// @f4 0x141b5ca80  bssystem/Archive.cpp:196
// Always false (a trivial override).
bool ArchiveManager_OutputProfileStats()
{
    return false;
}

// @f4 0x141b5ca90  bssystem/Archive.cpp:714
namespace ns_ArchiveManager_CleanupArchiveStringsAfterStartup {
class NiRefObject {
public:
    virtual ~NiRefObject() throw() {}
    virtual void DeleteThis() throw() {}
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw() { long cnt = _InterlockedDecrement(&m_uiRefCount); if (cnt == 0) DeleteThis(); }
    volatile long m_uiRefCount;
};

class ArchiveFileBase {
public:
    virtual ~ArchiveFileBase() throw() {}
    uint8_t unk8[0x1a8];
};

class ArchiveManager;

class Archive : public ArchiveFileBase, public NiRefObject {
protected:


public:
    uint32_t uiTag;
    uint32_t uiVersion;
    uint32_t uiHeaderSize;
    uint32_t uiFlags;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p) throw() : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& sp) throw() : m_pObject(sp.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const throw() { return m_pObject; }
    T* m_pObject;
};

template <class T>
class ArchiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() const throw() { T* first = 0; if (size) first = static_cast<T*>(data); return first; }
    T* end() const throw() { T* last = 0; if (size) last = static_cast<T*>(data) + size; return last; }
};

void Archive_DeleteDirectoryStringArray(Archive* a) throw();
void Archive_DeleteFilenameStringArray(Archive* a, bool preserveOffsets) throw();
extern uint32_t ArchiveManager_iRetainDirectoryStringTable;
extern uint32_t ArchiveManager_iRetainFilenameStringTable;
extern uint32_t ArchiveManager_iRetainFilenameOffsetTable;
extern ArchiveArray<NiPointer<Archive> >* ArchiveManager_pArchiveList;

class ArchiveManager {
public:
    static void CleanupArchiveStringsAfterStartup() throw();
};

// src: PC_PDB_2019 0x141b5ca90
void ArchiveManager::CleanupArchiveStringsAfterStartup() throw()
{
    ArchiveArray<NiPointer<Archive> >* arr = ArchiveManager_pArchiveList;
    if (!arr) return;
    struct It { NiPointer<Archive>* p; };
    It it = { arr->begin() }, *pit = &it;
    NiPointer<Archive>* end = arr->end();
    for (; pit->p != end; ++pit->p) {
        Archive* pArch = pit->p->m_pObject;
        NiPointer<Archive> spArchive = *pit->p;
        bool keepDirs = ArchiveManager_iRetainDirectoryStringTable == 1 ? ((pArch->uiFlags >> 3) & 1) != 0 : ArchiveManager_iRetainDirectoryStringTable != 0;
        if (!keepDirs)
            Archive_DeleteDirectoryStringArray(pArch);
        bool keepNames = ArchiveManager_iRetainFilenameStringTable == 1 ? ((pArch->uiFlags >> 4) & 1) != 0 : ArchiveManager_iRetainFilenameStringTable != 0;
        if (!keepNames) {
            uint32_t offsets = ArchiveManager_iRetainFilenameOffsetTable;
            bool keepOffsets = offsets == 1 ? ((pArch->uiFlags >> 5) & 1) != 0 : offsets != 0;
            Archive_DeleteFilenameStringArray(pArch, keepOffsets);
        }
    }
}
}   // namespace ns_ArchiveManager_CleanupArchiveStringsAfterStartup

// @f4 0x141b5cbc0  bssystem/Archive.cpp:393
namespace ns_ArchiveManager_SetStartupFinished {
extern uint64_t ArchiveManager_uiArchiveFileBufferSizeS;

void ArchiveManager_SetStartupFinished()
{
    ArchiveManager_uiArchiveFileBufferSizeS = 0x20000;
}
}   // namespace ns_ArchiveManager_SetStartupFinished

// @f4 0x141b5d220  bssystem/Archive.cpp:1872
namespace ns_Archive_dtor {
uint64_t Archive_DeleteDirectoryStringArray();
uint64_t Archive_DeleteFilenameStringArray(uint64_t, uint32_t);
uint64_t Archive_DeleteFileData(uint64_t);
uint64_t BSFile_dtor(uint64_t);

extern unsigned char Archive_vftable_BSFile[];
extern unsigned char Archive_vftable_NiRefObject[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t Archive_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Archive_vftable_BSFile);
    *reinterpret_cast<uint64_t*>(self + 0x1b0) = reinterpret_cast<uintptr_t>(Archive_vftable_NiRefObject);
    Archive_DeleteDirectoryStringArray();
    Archive_DeleteFilenameStringArray(self, 0);
    Archive_DeleteFileData(self);
    DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(self + 0x210));
    *reinterpret_cast<uint64_t*>(self + 0x1b0) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return BSFile_dtor(self);
}
}   // namespace ns_Archive_dtor

// @f4 0x141b5d290  bssystem/Archive.cpp:2425
namespace ns_Archive_DoesFileCollide {
struct BSHash;

struct Archive
{
    uint8_t pad0[0x1cc];
    union
    {
        uint8_t flagsByte;
        uint32_t flags;
    };

    const char* DoesFileCollide(BSHash& arDirectoryHash, BSHash& arFileNameHash, char* apFileName);
    __declspec(noalias) bool Archive_FindDirectory(BSHash& arDirectoryHash, uint64_t& aruiDirectoryIndex, const char* apDirectoryName);
    __declspec(noalias) bool Archive_FindFileInDirectory(uint64_t auiDirectoryIndex, BSHash& arFileNameHash, uint64_t& aruiFileIndex, const char* apFileName, bool abSkip);
    __declspec(noalias) char* Archive_GetDirectoryString(uint64_t auiDirectoryIndex);
    __declspec(noalias) char* Archive_GetFileString(uint64_t auiDirectoryIndex, uint64_t auiFileIndex);
};

extern bool ArchiveManager_bCheckRuntimeCollisions;

extern "C" __declspec(dllimport) int __cdecl _splitpath_s(
    const char* path,
    char* drive,
    uint64_t driveNumberOfElements,
    char* dir,
    uint64_t dirNumberOfElements,
    char* fname,
    uint64_t nameNumberOfElements,
    char* ext,
    uint64_t extNumberOfElements);

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* string1, const char* string2);

const char* Archive::DoesFileCollide(BSHash& arDirectoryHash, BSHash& arFileNameHash, char* apFileName)
{
    if (ArchiveManager_bCheckRuntimeCollisions && (this->flagsByte & 1) != 0 && ((uint8_t)(this->flags >> 1) & 1) != 0)
    {
        uint64_t uidirectoryIndex;
        uint64_t uifileIndex;
        char pdirectoryName[260];
        char pfileName[260];

        _splitpath_s(apFileName, 0, 0, pdirectoryName, 260, pfileName, 260, 0, 0);
        if (Archive_FindDirectory(arDirectoryHash, uidirectoryIndex, 0))
        {
            if (Archive_FindFileInDirectory(uidirectoryIndex, arFileNameHash, uifileIndex, 0, false))
            {
                char* dirStr = Archive_GetDirectoryString(uidirectoryIndex);
                char* fileStr = Archive_GetFileString(uidirectoryIndex, uifileIndex);
                if (_stricmp(dirStr, pdirectoryName) != 0)
                {
                    return dirStr;
                }
                if (_stricmp(fileStr, pfileName) != 0)
                {
                    return fileStr;
                }
            }
        }
    }
    return 0;
}
}   // namespace ns_Archive_DoesFileCollide

// @f4 0x141b5d3d0  bssystem/Archive.cpp:2493
namespace ns_Archive_FindNewerAndInvalidate {
struct Hash{unsigned __int64 value;int Compare(unsigned __int64 b)const{if(value<b)return -1;if(value>b)return 1;return 0;}};struct List{Hash** data;void* p8;unsigned count;bool Has(const unsigned __int64& h)const{for(unsigned i=0;i<count;++i)if(data[i]->Compare(h)==0)return true;return false;}};extern List* ArchiveManager_pInvalidateDirectoryHashes;extern List* ArchiveManager_pInvalidateFileNameHashes;extern char str_Data[],str_empty_3[],str_empty[];extern unsigned char ArchiveManager_sMasterFilePath;
struct Sub{unsigned __int64 hash;unsigned f8,flags;void Clear(){flags&=0x80000000u;}};struct Entry{unsigned __int64 hash;unsigned count;Sub* subs;};struct Archive{
void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;void* p138;void* p140;void* p148;void* p150;void* p158;void* p160;void* p168;void* p170;void* p178;void* p180;void* p188;void* p190;void* p198;void* p1a0;void* p1a8;void* p1b0;void* p1b8;void* p1c0;unsigned f1c8,flags,count,f1d4;void* p1d8;void* p1e0;Entry* entries;bool Flag1()const{return(flags&1)!=0;}bool Flag2()const{return(flags>>1)&1;}const char* Archive_GetDirectoryString(size_t);const char* Archive_GetFileString(size_t,size_t);void Archive_PlatformGetLastWriteTime(unsigned __int64*);unsigned Archive_InvalidateOlderFilesByPath(void*,const char*,unsigned __int64*);size_t Archive_FindNewerAndInvalidate();};
size_t Archive::Archive_FindNewerAndInvalidate(){size_t result=0;if(Flag1()&&Flag2()){for(size_t i=0;i<count;++i){Entry* e=entries+i;if(ArchiveManager_pInvalidateDirectoryHashes&&ArchiveManager_pInvalidateDirectoryHashes->Has(e->hash)){for(unsigned k=0;k<e->count;++k)e->subs[k].Clear();result+=e->count;continue;}char pdirectoryName[260];strcpy_s(pdirectoryName,260,str_Data);strcat_s(pdirectoryName,260,Archive_GetDirectoryString(i));if(_access(pdirectoryName,0)!=-1){for(unsigned j=0;j<e->count;++j){Sub* sub=e->subs+j;if(ArchiveManager_pInvalidateFileNameHashes&&ArchiveManager_pInvalidateFileNameHashes->Has(sub->hash)){sub->Clear();++result;continue;}char pfileName[260];strcpy_s(pfileName,260,pdirectoryName);strcat_s(pfileName,260,str_empty_3);strcat_s(pfileName,260,Archive_GetFileString(i,j));if(_access(pfileName,0)!=-1){sub->Clear();++result;}}}}}else{unsigned __int64 LastWriteTime;Archive_PlatformGetLastWriteTime(&LastWriteTime);result=Archive_InvalidateOlderFilesByPath(&ArchiveManager_sMasterFilePath,str_empty,&LastWriteTime);}return result;}
}   // namespace ns_Archive_FindNewerAndInvalidate

// @f4 0x141b5d680  bssystem/Archive.cpp:2131
namespace ns_Archive_FindFile {
struct Arg3;

struct Arg3
{
	unsigned __int64 u0;
};

unsigned char Archive_FindDirectory(unsigned __int64, unsigned __int64, Arg3*, unsigned __int64);
unsigned char Archive_FindFileInDirectory(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

unsigned char Archive_FindFile(unsigned __int64 auiArg0, unsigned __int64 arDirectoryHash, unsigned __int64 arFileNameHash, Arg3* aruiDirectoryIndex, unsigned __int64 aruiFileIndex, unsigned __int64 apFileName)
{
	unsigned char directory = Archive_FindDirectory(auiArg0, arDirectoryHash, aruiDirectoryIndex, apFileName);
	unsigned __int64 v0;
	v0 = directory;
	if ((unsigned char)directory)
	{
	unsigned char fileInDirectory = Archive_FindFileInDirectory(auiArg0, aruiDirectoryIndex->u0, arFileNameHash, aruiFileIndex, apFileName, 0);
	if ((unsigned char)fileInDirectory)
	{
	return 1;
	}
	v0 = fileInDirectory;
	}
	return 0;
}
}   // namespace ns_Archive_FindFile

// @f4 0x141b5d700  bssystem/Archive.cpp:2149
namespace ns_Archive_FindDirectory {
// Reference: saved FO3 archive hash lookup source (read-only), target64-bit indices.
struct BSHash {unsigned __int64 value;int Compare(BSHash* rhs){if(value<rhs->value)return -1;else if(value>rhs->value)return 1;return 0;}};
struct Entry {BSHash key;unsigned count;void* files;};extern bool ArchiveManager_bCheckRuntimeCollisions;
struct Archive {
unsigned int field000;
unsigned int field004;
unsigned int field008;
unsigned int field00c;
unsigned int field010;
unsigned int field014;
unsigned int field018;
unsigned int field01c;
unsigned int field020;
unsigned int field024;
unsigned int field028;
unsigned int field02c;
unsigned int field030;
unsigned int field034;
unsigned int m_kSystemFile_uiFlags;
unsigned int field03c;
unsigned int field040;
unsigned int field044;
unsigned int m_eMode;
unsigned int field04c;
unsigned int field050;
unsigned int field054;
unsigned int field058;
unsigned int field05c;
unsigned int iAuxTrueFilePos;
unsigned int iAuxBufferMinIndex;
unsigned int iAuxBufferMaxIndex;
unsigned int field06c;
unsigned int field070;
unsigned int field074;
unsigned int field078;
unsigned int field07c;
unsigned int field080;
unsigned int field084;
unsigned int field088;
unsigned int field08c;
unsigned int field090;
unsigned int field094;
unsigned int field098;
unsigned int field09c;
unsigned int field0a0;
unsigned int field0a4;
unsigned int field0a8;
unsigned int field0ac;
unsigned int field0b0;
unsigned int field0b4;
unsigned int field0b8;
unsigned int field0bc;
unsigned int field0c0;
unsigned int field0c4;
unsigned int field0c8;
unsigned int field0cc;
unsigned int field0d0;
unsigned int field0d4;
unsigned int field0d8;
unsigned int field0dc;
unsigned int field0e0;
unsigned int field0e4;
unsigned int field0e8;
unsigned int field0ec;
unsigned int field0f0;
unsigned int field0f4;
unsigned int field0f8;
unsigned int field0fc;
unsigned int field100;
unsigned int field104;
unsigned int field108;
unsigned int field10c;
unsigned int field110;
unsigned int field114;
unsigned int field118;
unsigned int field11c;
unsigned int field120;
unsigned int field124;
unsigned int field128;
unsigned int field12c;
unsigned int field130;
unsigned int field134;
unsigned int field138;
unsigned int field13c;
unsigned int field140;
unsigned int field144;
unsigned int field148;
unsigned int field14c;
unsigned int field150;
unsigned int field154;
unsigned int field158;
unsigned int field15c;
unsigned int field160;
unsigned int field164;
unsigned int field168;
unsigned int field16c;
unsigned int field170;
unsigned int field174;
unsigned int field178;
unsigned int field17c;
unsigned int field180;
unsigned int field184;
unsigned int field188;
unsigned int field18c;
unsigned int field190;
unsigned int field194;
unsigned int field198;
unsigned int field19c;
unsigned int PathID_uiID;
unsigned int uiStreamerPriority;
unsigned int field1a8;
unsigned int field1ac;
unsigned int field1b0;
unsigned int field1b4;
unsigned int m_uiRefCount;
unsigned int field1bc;
unsigned int uiTag;
unsigned int uiVersion;
unsigned int uiHeaderSize;
unsigned flags1cc,count,field1d4;unsigned __int64 field1d8,field1e0;Entry* entries;unsigned __int64 field1f0,field1f8;size_t cached;__int64 status;
unsigned int field210;
unsigned int field214;
unsigned int ArchiveCriticalSection_CriticalSection_LockCount;
unsigned int ArchiveCriticalSection_CriticalSection_RecursionCount;
unsigned int field220;
unsigned int field224;
unsigned int field228;
unsigned int field22c;
unsigned int field230;
unsigned int field234;
unsigned flags238;
 BSHash* GetHash(size_t i){return &entries[i].key;}const char* Archive_GetDirectoryString(size_t);bool Archive_FindDirectory(BSHash*,size_t*,const char*);
};
bool Archive::Archive_FindDirectory(BSHash* arDirectoryHash,size_t* aruiDirectoryIndex,const char* apFileName){
 if(flags238&1)return false;
 bool result=false;
 size_t index=cached;
 if(index<count){if(arDirectoryHash->Compare(GetHash(index))==0){*aruiDirectoryIndex=index;result=true;}}
 if(!result){status=-1;if(count){size_t lower=0;size_t upper=count;size_t middle=0;size_t step=1;int comparison=0;
 while(step){step=(upper-lower)>>1;middle=lower+step;comparison=arDirectoryHash->Compare(GetHash(middle));if(comparison>0)lower=middle;else if(comparison<0)upper=middle;else break;}
 if(comparison==0){*aruiDirectoryIndex=middle;cached=middle;result=true;if(apFileName&&ArchiveManager_bCheckRuntimeCollisions&&(flags1cc&1)){char pdirectoryName[260];_splitpath_s(apFileName,0,0,pdirectoryName,260,0,0,0,0);const char* name=Archive_GetDirectoryString(middle);if(_stricmp(name,pdirectoryName))result=false;}}
 }}return result;
}
}   // namespace ns_Archive_FindDirectory

// @f4 0x141b5d8a0  bssystem/Archive.cpp:2231
namespace ns_Archive_FindFileInDirectory {
typedef unsigned __int64 ArchiveIndex;
struct BSHash {
  unsigned __int64 value;
  int compare(const BSHash &other) const {
    if (value < other.value)
      return -1;
    if (value > other.value)
      return 1;
    return 0;
  }
};
struct ArchiveFile {
  BSHash name;
  unsigned size, location;
  bool alternate() const { return (location >> 31) != 0; }
  bool available(unsigned char flags, bool includeBoth) const {
    return (includeBoth || alternate() == bool((flags >> 3) & 1)) &&
           (location & 0x7fffffff) != 0;
  }
};
struct BSDirectoryEntry {
  BSHash name;
  unsigned uiFiles;
  ArchiveFile *pFiles;
};
extern bool ArchiveManager_bCheckRuntimeCollisions;
struct Archive {
  char streamState[0x1cc];
  unsigned oFlags;
  char folderIndex[0x18];
  BSDirectoryEntry *pDirectories;
  char lookupState[0x18];
  ArchiveIndex lastFile;
  char directoryState[0x28];
  unsigned char cArchiveFlags;

  bool hasNames() const { return ((oFlags >> 1) & 1) != 0; }
  bool Archive_CheckInvalidateFile(const ArchiveFile *, const char *) const;
  const char *Archive_GetFileString(ArchiveIndex, ArchiveIndex) const;
    bool FindFileInDirectory(ArchiveIndex folderIndex, const BSHash &name, ArchiveIndex &result, const char *path, bool includeBoth);
};
bool Archive::FindFileInDirectory(ArchiveIndex auiDirectoryIndex,
                   const BSHash &arFileNameHash, ArchiveIndex &aruiFileIndex,
                   const char *apFileName, bool abSkipSecondaryArchiveCheck) {
  if (cArchiveFlags & 1)
    return false;
  bool found = false;
  BSDirectoryEntry &folder = pDirectories[auiDirectoryIndex];
  ArchiveIndex index = lastFile;
  if (index < folder.uiFiles) {
    const ArchiveFile &file = folder.pFiles[index];
    if (file.available(cArchiveFlags, abSkipSecondaryArchiveCheck) &&
        arFileNameHash.compare(file.name) == 0) {
      if (!Archive_CheckInvalidateFile(&file, apFileName)) {
        aruiFileIndex = index;
        found = true;
        goto done;
      }
      return false;
    }
  }
  {
    ArchiveIndex high = folder.uiFiles;
    if (folder.uiFiles) {
      const ArchiveFile *entry;
      ArchiveIndex low = 0, half;
      int order;
      do {
        half = (high - low) / 2;
        index = low + half;
        entry = &folder.pFiles[index];
        order = arFileNameHash.compare(entry->name);
        if (order < 0)
          high = index;
        else if (order > 0)
          low = index;
        else
          break;
      } while (half);
      const ArchiveFile &file = *entry;
      if (!order && file.available(cArchiveFlags, abSkipSecondaryArchiveCheck) &&
          !Archive_CheckInvalidateFile(&file, apFileName)) {
        aruiFileIndex = index;
        found = true;
        lastFile = index;
        if (apFileName && ArchiveManager_bCheckRuntimeCollisions && hasNames()) {
          char pfileName[_MAX_PATH];
          _splitpath_s(apFileName, 0, 0, 0, 0, pfileName, sizeof(pfileName), 0, 0);
          if (_stricmp(Archive_GetFileString(auiDirectoryIndex, index), pfileName))
            found = false;
        }
      }
    }
  }
done:
  return found;
}
}   // namespace ns_Archive_FindFileInDirectory

// @f4 0x141b5dc40  bssystem/Archive.cpp:2394
namespace ns_Archive_GetFileByFileEntry {
struct MemoryManager;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// ArchiveFile / CompressedArchiveFile  // src: RTTI
struct ArchiveFile;
struct Archive;

struct ArchiveEntryInfo {
    uint64_t entryHeader;
    uint32_t packedSize : 30;
    uint32_t isCompressed : 1;
    uint32_t reservedFlag : 1;
    uint32_t dataSize : 31;
    uint32_t useAltStorage : 1;

    bool IsAltStorage() const {
        return useAltStorage != 0;
    }

    bool IsCompressed() const {
        return isCompressed != 0;
    }
};

extern "C" ArchiveFile* ArchiveFile_ctor(
    void* mem,
    void* pathOrName,
    Archive* archive,
    uint32_t dataSize,
    uint64_t packedSize,
    void* extraContext);

extern "C" ArchiveFile* CompressedArchiveFile_ctor(
    void* mem,
    void* pathOrName,
    Archive* archive,
    uint32_t dataSize,
    uint64_t packedSize,
    void* extraContext);

// Archive::CreateArchiveFile  // src: reasoned
struct Archive {
    uint32_t headerWords[0x1CC / 4];
    uint32_t archiveFlags;
    uint8_t midBytes[0x238 - 0x1D0];
    uint8_t stateFlags;

    bool IsAltStorage() const {
        return ((stateFlags >> 3) & 1) != 0;
    }

    bool HasCompressedFlag() const {
        return ((archiveFlags >> 2) & 1) != 0;
    }

    ArchiveFile* CreateArchiveFile(
        const ArchiveEntryInfo* entry,
        void* extraContext,
        void* pathOrName);
};

ArchiveFile* Archive::CreateArchiveFile(
    const ArchiveEntryInfo* apFileEntry,
    void* auiBufferSize,
    void* apFileName) {
    if (apFileEntry && apFileEntry->IsAltStorage() == IsAltStorage() && apFileEntry->dataSize != 0) {
        if (HasCompressedFlag() == apFileEntry->IsCompressed()) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1C0, 0, false);
            if (mem) {
                return ArchiveFile_ctor(mem, apFileName, this, apFileEntry->dataSize, apFileEntry->packedSize, auiBufferSize);
            }
        } else {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1F0, 0, false);
            if (mem) {
                return CompressedArchiveFile_ctor(mem, apFileName, this, apFileEntry->dataSize, apFileEntry->packedSize, auiBufferSize);
            }
        }
    }
    return nullptr;
}
}   // namespace ns_Archive_GetFileByFileEntry

// @f4 0x141b5dda0  bssystem/Archive.cpp:2374
namespace ns_Archive_GetFileEntryForFile {
// Archive::GetFileEntryForFile
// src: PC_PDB_2019 0x141b5dda0
// src: New Vegas twin Archive::GetFileEntryForFile / Archive::FindDirectory (fnv_decomp bssystem/archive.cpp), CC0
// Archive.obj defines FindDirectory (0x141b5d700) ahead of GetFileEntryForFile. Its body is in this unit as in the
// original: with it visible the compiler knows FindDirectory does not keep the address of the directory index, so the
// index is not reloaded after FindFileInDirectory.

class BSHash
{
public:
	bool operator<(const BSHash& arRhs) const { return *(const unsigned __int64*)this < *(const unsigned __int64*)&arRhs; }
	bool operator>(const BSHash& arRhs) const { return *(const unsigned __int64*)this > *(const unsigned __int64*)&arRhs; }
	int Compare(const BSHash& arRhs) const
	{
		if (*this < arRhs)
			return -1;
		if (*this > arRhs)
			return 1;
		return 0;
	}

	unsigned int m_uiCRC;
	unsigned int m_uiExt;
};

class BSFileEntry
{
public:
	BSHash m_hash;
	unsigned int m_uiSize;
	unsigned int m_uiOffset;
};

class BSDirectoryEntry
{
public:
	BSHash m_hash;
	unsigned int m_uiFiles;
	unsigned int pad_000c;
	BSFileEntry* m_pFiles;
};

extern bool ArchiveManager_bCheckRuntimeCollisions;   // archive directory-name check setting

class Archive
{
public:
	bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& ariDirectoryIndex, const char* apFileName);
	bool FindFileInDirectory(unsigned __int64 aiDirectoryIndex, BSHash& arFileNameHash, unsigned __int64& ariFileIndex, const char* apFileName, bool abSkipSecondaryArchiveCheck);
	BSFileEntry* GetFileEntryForFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName);
	char* GetDirectoryString(unsigned __int64 aiDirectoryIndex);

	unsigned char pad_0000[0x1cc];
	unsigned int m_uiArchiveFlags;               // 1cc (bit 0: directory names stored)
	unsigned int m_uiDirectories;                // 1d0
	unsigned char pad_01d4[0x1e8 - 0x1d4];
	BSDirectoryEntry* pDirectories;              // 1e8
	unsigned char pad_01f0[0x200 - 0x1f0];
	unsigned __int64 m_iLastDirectoryIndex;      // 200
	unsigned __int64 m_iLastFileIndex;           // 208
	unsigned char pad_0210[0x238 - 0x210];
	unsigned char m_ucStatus;                    // 238 (bit 0: disabled)
};

bool Archive::FindDirectory(BSHash& arDirectoryHash, unsigned __int64& ariDirectoryIndex, const char* apFileName)
{
	if (m_ucStatus & 1)
		return false;
	bool bfound = false;
	unsigned __int64 itempLastDirectoryIndex = m_iLastDirectoryIndex;
	if (itempLastDirectoryIndex < m_uiDirectories && arDirectoryHash.Compare(pDirectories[itempLastDirectoryIndex].m_hash) == 0)
	{
		ariDirectoryIndex = itempLastDirectoryIndex;
		bfound = true;
	}
	else
	{
		m_iLastFileIndex = (unsigned __int64)-1;
		if (m_uiDirectories)
		{
			unsigned __int64 ilowerBound = 0;
			unsigned __int64 iupperBound = m_uiDirectories;
			unsigned __int64 icurrent = 0;
			unsigned __int64 ioffset = 1;
			int icompare = 0;
			while (ioffset)
			{
				ioffset = (iupperBound - ilowerBound) >> 1;
				icurrent = ilowerBound + ioffset;
				icompare = arDirectoryHash.Compare(pDirectories[icurrent].m_hash);
				if (icompare < 0)
					iupperBound = icurrent;
				else if (icompare > 0)
					ilowerBound = icurrent;
				else
					break;
			}
			if (icompare == 0)
			{
				ariDirectoryIndex = icurrent;
				bfound = true;
				m_iLastDirectoryIndex = icurrent;
				if (apFileName && ArchiveManager_bCheckRuntimeCollisions && (m_uiArchiveFlags & 1))
				{
					char pdirectoryName[260];
					_splitpath_s(apFileName, 0, 0, pdirectoryName, 260, 0, 0, 0, 0);
					if (_stricmp(GetDirectoryString(icurrent), pdirectoryName))
						bfound = false;
				}
			}
		}
	}
	return bfound;
}

BSFileEntry* Archive::GetFileEntryForFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName)
{
	unsigned __int64 uidirectoryIndex = 0;
	unsigned __int64 uifileIndex = 0;
	if (FindDirectory(arDirectoryHash, uidirectoryIndex, apFileName) &&
		FindFileInDirectory(uidirectoryIndex, arFileNameHash, uifileIndex, apFileName, true))
		return &pDirectories[uidirectoryIndex].m_pFiles[uifileIndex];
	return 0;
}
}   // namespace ns_Archive_GetFileEntryForFile

// @f4 0x141b5de40  bssystem/Archive.cpp:2479
namespace ns_Archive_InvalidateFile_uint64 {
// src: PC_PDB_2019 0x141b5de40


class BSFileEntry {
public:
    BSHash nameHash;
    uint32_t fileSize;
    uint32_t flags;
};

struct BSDirectoryEntry {
    uint64_t directoryIndex;
    uint32_t uiFiles;
    uint32_t padC;
    BSFileEntry* pFiles;
};

class Archive {
public:
    char pad0[0x1e8];
    BSDirectoryEntry* directories;

    bool FindFileInDirectory(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, unsigned __int64& aruiFileIndex, char const* apFileName, bool abCheckUncompressed);
    bool InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, char const*);
};

bool Archive::InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, char const*)
{
    unsigned __int64 uifileIndex;
    if (FindFileInDirectory(auiDirectoryIndex, arFileNameHash, uifileIndex, 0, false)) {
        BSFileEntry* file = &directories[auiDirectoryIndex].pFiles[uifileIndex];
        file->flags &= 0x80000000;
        return true;
    }
    return false;
}
}   // namespace ns_Archive_InvalidateFile_uint64

// @f4 0x141b5deb0  bssystem/Archive.cpp:2460
namespace ns_Archive_InvalidateFile {
bool Archive_FindDirectory(__int64, __int64, __int64, int);
__declspec(noalias) bool Archive_FindFileInDirectory(__int64, __int64, __int64, __int64, __int64, unsigned char);

struct U_lframe { __int64 q[2]; U_lframe() {} }; bool Archive_InvalidateFile(__int64 self, __int64 arDirectoryHash, __int64 arFileNameHash, __int64 a3)
{
    U_lframe uidirectoryIndex;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    unsigned char directory;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char fileInDirectory;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    unsigned char v1043;
    unsigned char v1046;
    __int64 t13;
    v1003 = (__int64)((__int64)(arFileNameHash));
    v1004 = (__int64)((__int64)&uidirectoryIndex);
    v1005 = (unsigned int)((unsigned int)0);
    v1006 = (__int64)((__int64)(self));
    directory = (unsigned char)Archive_FindDirectory((__int64)((__int64)(self)), (__int64)((__int64)(arDirectoryHash)), (__int64)(v1004), (int)((int)(v1005)));
    if (directory != (unsigned char)0) {
        v1020 = (__int64)(v1003);
        v1021 = (__int64)(*(__int64*)((char*)((__int64)&uidirectoryIndex)));
        v1022 = (__int64)((__int64)&uidirectoryIndex + (__int64)8);
        v1023 = (__int64)(v1006);
        v1024 = (__int64)(v1021);
        fileInDirectory = (unsigned char)Archive_FindFileInDirectory((__int64)(v1023), (__int64)(v1024), (__int64)(v1020), (__int64)(v1022), (__int64)((__int64)0), (unsigned char)((unsigned char)0));
        if (fileInDirectory != (unsigned char)0) {
            v1038 = (__int64)(*(__int64*)((char*)(v1006) + 488));
            v1039 = (__int64)(*(__int64*)((char*)((__int64)&uidirectoryIndex) + 8));
            t13 = (__int64)(v1021 << (int)1);
            v1040 = (__int64)(v1021 + t13);
            v1041 = (__int64)(v1039 << (unsigned char)4);
            v1042 = (__int64)(v1041 + (__int64)*(__int64*)((char*)(v1038) + (v1040)*8 + 16));
            v1043 = (unsigned char)((unsigned char)1);
            *(int*)((char*)(v1042) + 12) &= (int)((-2147483647 - 1));
            return ((unsigned char)(v1043)) != 0;
        }
    }
    v1046 = (unsigned char)((unsigned char)0);
    return ((unsigned char)(v1046)) != 0;
}
}   // namespace ns_Archive_InvalidateFile

// @f4 0x141b5df60  bssystem/Archive.cpp:1941
namespace ns_Archive_GetDirectoryString {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned*);
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned alignment, bool alignmentRequired);
    void Deallocate(void* mem, bool alignmentRequired);
};

static inline void* malloc_(size_t size) {
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}
static inline void free_(void* mem) {
    MemoryManager::GetSingleton().Deallocate(mem, false);
}

extern int NiFile_ms_iSeekSet;
extern int NiFile_ms_iSeekCur;


class NiFile : public NiBinaryStream {
public:
    virtual void Seek(__int64 aiOffset, int aiWhence);
    char pad10[0x40];
};

class BSFile : public NiFile {
public:
    char pad50[0x1b0 - 0x50];
};

class BSArchive {
public:
    struct Header {
        unsigned int uiTag;
        unsigned int uiVersion;
        unsigned int uiHeaderSize;
        unsigned int uiFlags;
        unsigned int uiDirectories;
        unsigned int uiFiles;
        unsigned int uiDirectoryNamesLength;
        unsigned int uiFileNamesLength;
        unsigned int uiFileFlags;
    };
    struct FileRecord {
        unsigned __int64 uiHash;
        unsigned int uiSize;
        unsigned int uiOffset;
    };
    struct DirectoryRecord {
        unsigned __int64 uiHash;
        unsigned int uiFiles;
        unsigned __int64 uiOffset;
    };
    Header kHeader;
    DirectoryRecord* pDirectories;
};

class Archive : public BSFile, public NiRefObject, public BSArchive {
public:
    __int64 ArchiveFileTime;
    unsigned __int64 uiFileNameArrayOffset;
    unsigned __int64 uiLastDirectoryIndex;
    unsigned __int64 uiLastFileIndex;
    char ArchiveCriticalSection[40];
    unsigned char cArchiveFlags;
    char* pDirectoryStringArray;
    unsigned __int64* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    unsigned __int64** pFileNameStringOffsets;
    char* GetDirectoryString(unsigned __int64 auiDirectoryIndex);
};

// src: PC_PDB_2019 0x141b5df60
char* Archive::GetDirectoryString(unsigned __int64 auiDirectoryIndex) {
    if (cArchiveFlags & 0x10)
        return pDirectoryStringArray + pDirectoryStringOffsets[auiDirectoryIndex];
    if (kHeader.uiFlags & 1) {
        unsigned char clength;
        Seek(sizeof(Header) + kHeader.uiDirectories * sizeof(DirectoryRecord), NiFile_ms_iSeekSet);
        for (unsigned int i = 0; i < auiDirectoryIndex; ++i) {
            Read(&clength, 1);
            Seek(pDirectories[i].uiFiles * sizeof(FileRecord) + clength, NiFile_ms_iSeekCur);
        }
        Read(&clength, 1);
        if (pDirectoryStringArray) {
            free_(pDirectoryStringArray);
            pDirectoryStringArray = 0;
        }
        pDirectoryStringArray = (char*)malloc_(clength);
        Read(pDirectoryStringArray, clength);
        return pDirectoryStringArray;
    }
    return 0;
}
}   // namespace ns_Archive_GetDirectoryString

// @f4 0x141b5e110  bssystem/Archive.cpp:1984
namespace ns_Archive_GetFileString {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence, ArchiveManager_iRetainFilenameOffsetTable;
extern const unsigned NiFile_ms_iSeekSet;
extern void operator_delete_array(void *);
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

struct Archive;
struct ArchiveMethods {
  void *streamOperations[5];
  size_t (*read)(Archive *, void *, size_t);
  void *write;
  void (*seek)(Archive *, size_t, unsigned);
};
union ArchiveFlag {
  unsigned uiFlag;
  struct {
    unsigned directoryNames : 1;
    unsigned names : 1;
    unsigned options : 3;
    unsigned indexed : 1;
  } bits;
};
struct Archive {
  ArchiveMethods *methods;
  size_t position;
  char streamState[0x1bc];
  ArchiveFlag archiveFlags;
  char folderIndex[0x18];
  BSDirectoryEntry *folders;
  size_t folderNames, fileNames;
  char directoryState[0x38];
  unsigned char flags;
  char directoryCache[0x17];
  char *name;
  size_t **offsets;

  void read(char &byte) { position += methods->read(this, &byte, 1); }
  void skipName() {
    char byte = 1;
    while (byte)
      read(byte);
  }
  bool hasNames() const { return ((archiveFlags.uiFlag >> 1) & 1) != 0; }
  bool checkRetain(bool requested, int mode) const {
    if (mode == 1)
      return requested;
    return mode != 0;
  }
  char *GetFileString(size_t folder, size_t file);
};
// src: New Vegas Archive::GetFileString and archive lookup callers
char *Archive::GetFileString(size_t aiDirectoryIndex, size_t aiFileIndex) {
  if (flags & 0x20)
    return name + offsets[aiDirectoryIndex][aiFileIndex];
  if (hasNames()) {
    if (name) {
      operator_delete_array(name);
      name = 0;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    unsigned index = 0;
    name = static_cast<char *>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 256, 0, false));
    if (checkRetain(archiveFlags.bits.indexed, ArchiveManager_iRetainFilenameOffsetTable)) {
      methods->seek(this, fileNames + offsets[aiDirectoryIndex][aiFileIndex], NiFile_ms_iSeekSet);
      read(name[index]);
      while (name[index])
        read(name[++index]);
      return name;
    } else {
      methods->seek(this, fileNames, NiFile_ms_iSeekSet);
      for (unsigned i = 0; i < aiDirectoryIndex; ++i)
        for (unsigned j = 0; j < folders[i].uiFiles; ++j)
          skipName();
      for (unsigned j = 0; j < aiFileIndex; ++j)
        skipName();
      read(name[index]);
      while (name[index])
        read(name[++index]);
    }
    return name;
  }
  return 0;
}
}   // namespace ns_Archive_GetFileString

// @f4 0x141b5e3d0  bssystem/Archive.cpp:2112
namespace ns_Archive_GetFileNameForFileEntry {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// Archive::GetFileNameForFileEntry  (context: PDB 1.10.155; target kept as its FUN_ placeholder)
// src: PDB 1.10.155

class Archive;

// The chunk's mapped representation: the entry count and the byte offset of the record array.
struct BSDirectoryEntry {
    uint64_t unk00;
    uint32_t uiFiles;
    uint32_t unk0C;
    uint64_t pFiles;
};

class Archive {
public:
    char* GetFileString(uint64_t chunkIndex, uint64_t fileIndex);

    uint8_t unk000[0x1D0];
    uint32_t chunkCount;      // +0x1D0
    uint8_t unk1D4[0x14];
    BSDirectoryEntry* chunks;     // +0x1E8
public:
    char* GetFileNameForFileEntry(uint64_t entry);
};

char* Archive::GetFileNameForFileEntry(uint64_t apFileEntry)
{
    uint32_t count = chunkCount;
    uint64_t index;
    index = 0xFFFFFFFF;
    for (uint64_t i = 0; i < count; ++i) {
        BSDirectoryEntry& chunk = chunks[i];
        uint64_t b = chunk.pFiles;
        if (apFileEntry >= b && apFileEntry < b + (uint64_t)chunk.uiFiles * 16) {
            index = i;
            break;
        }
    }
    if (index != 0xFFFFFFFF) {
        BSDirectoryEntry& chunk = chunks[index];
        return GetFileString(index, (uint32_t)((apFileEntry - chunk.pFiles) >> 4));
    }
    return 0;
}
}   // namespace ns_Archive_GetFileNameForFileEntry

// @f4 0x141b5e4d0  bssystem/Archive.cpp:2633
namespace ns_Archive_CheckInvalidateFile {
// src: F03 archive loose-file reference; target imports and entry bits.
extern bool ArchiveManager_bInvalidateOlderFiles;
struct BSFileEntry
{
    unsigned int uiHashLow;
    unsigned int iCRC;
    unsigned int iSize;
    unsigned int iOffset;

    bool IsChecked() const
    {
        return (iSize & 0x80000000) ? true : false;
    }
    void SetChecked(bool b)
    {
        b ? (iSize |= 0x80000000) : (iSize &= ~0x80000000);
    }
    void SetOffset(unsigned int o)
    {
        iOffset = (o & 0x7fffffff) | (iOffset & 0x80000000);
    }
};
struct Archive
{
    bool Archive_CheckInvalidateFile(BSFileEntry* entry, const char* name);
};

bool Archive::Archive_CheckInvalidateFile(BSFileEntry* apFile, const char* apFileName)
{
    char pfilename[0x104];
    if (ArchiveManager_bInvalidateOlderFiles && !apFile->IsChecked())
    {
        if (apFileName)
        {
            strcpy_s(pfilename, 0x104, "Data\\");
            strcat_s(pfilename, 0x104, apFileName);
            if (_access(pfilename, 0) != -1)
            {
                apFile->SetOffset(0);
                return true;
            }
        }
        apFile->SetChecked(true);
    }
    return false;
}
}   // namespace ns_Archive_CheckInvalidateFile

// @f4 0x141b5e5c0  bssystem/Archive.cpp:1881
namespace ns_Archive_DeleteDirectoryStringArray {
struct MemoryManager;
struct ResourceBufferOwner;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* buffer, bool aligned);

struct ResourceBufferState
{
    union
    {
        uint32_t flags;
        struct
        {
            uint8_t bufferMode : 2;
            uint8_t shared : 1;
            uint8_t streaming : 1;
            uint8_t active : 1;
        } state;
    };
    void* inputBuffer;
    void* outputBuffer;
};

inline void ReleaseBuffer(void* buffer)
{
    if (buffer)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
    }
}

void Archive_DeleteDirectoryStringArray(ResourceBufferOwner* owner)
{
    const size_t bufferStateOffset = 0x238;
    unsigned char* storage = reinterpret_cast<unsigned char*>(owner);
    ResourceBufferState& buffers = *reinterpret_cast<ResourceBufferState*>(storage + bufferStateOffset);
    const uint8_t sharedBuffers = 4;
    const uint8_t buffersActive = 0x10;
    if ((buffers.flags & 4) == 0)
    {
        ReleaseBuffer(buffers.inputBuffer);
        ReleaseBuffer(buffers.outputBuffer);
        buffers.inputBuffer = 0;
        buffers.state.active = false;
        buffers.outputBuffer = 0;
    }
    else
    {
        buffers.state.active = false;
    }
}
}   // namespace ns_Archive_DeleteDirectoryStringArray

// @f4 0x141b5e690  bssystem/Archive.cpp:1898
namespace ns_Archive_DeleteFilenameStringArray {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;static void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}struct Archive{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;void* p138;void* p140;void* p148;void* p150;void* p158;void* p160;void* p168;void* p170;void* p178;void* p180;void* p188;void* p190;void* p198;void* p1a0;void* p1a8;void* p1b0;void* p1b8;void* p1c0;void* p1c8;unsigned count,f1d4;void* p1d8;void* p1e0;void* p1e8;void* p1f0;void* p1f8;void* p200;void* p208;void* p210;void* p218;void* p220;void* p228;void* p230;unsigned char flags;void* p240;void* p248;void* memory;void** entries;void DeleteFilenameStringArray(bool);};
void Archive::DeleteFilenameStringArray(bool abPreserveOffsets){if(!(flags&4)){if(memory)Free(memory);memory=0;if(entries&&!abPreserveOffsets){for(unsigned i=0;i<count;++i)Free(entries[i]);Free(entries);entries=0;}}flags&=~32;}
}   // namespace ns_Archive_DeleteFilenameStringArray

// @f4 0x141b5e7e0  bssystem/Archive.cpp:1921
namespace ns_Archive_DeleteFileData {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;static void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}struct Entry{void* field00;void* field08;void* memory;};
struct Archive{void* field000;void* field008;void* field010;void* field018;void* field020;void* field028;void* field030;void* field038;void* field040;void* field048;void* field050;void* field058;void* field060;void* field068;void* field070;void* field078;void* field080;void* field088;void* field090;void* field098;void* field0a0;void* field0a8;void* field0b0;void* field0b8;void* field0c0;void* field0c8;void* field0d0;void* field0d8;void* field0e0;void* field0e8;void* field0f0;void* field0f8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;void* field1a0;void* field1a8;void* field1b0;void* field1b8;void* field1c0;void* field1c8;unsigned count,field1d4;void* field1d8;void* field1e0;Entry* entries;void* field1f0;void* field1f8;void* field200;void* field208;void* field210;void* field218;void* field220;void* field228;void* field230;unsigned char flags;void DeleteFileData();};void Archive::DeleteFileData(){if(!(flags&4)){if(entries){for(unsigned i=0;i<count;++i)Free(entries[i].memory);Free(entries);}entries=0;}}
}   // namespace ns_Archive_DeleteFileData

// @f4 0x141b5e8c0  bssystem/Archive.cpp:2799
namespace ns_ArchiveFile_dtor {
struct ArchiveFile;
struct Archive;
struct NiRefObject;

struct ArchiveFile
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m_pBuffer; // +0x30
    uint8_t pad38[0x14];
    unsigned char m_bGood; // +0x4c
    uint8_t pad4d[0x163];
    Archive* spArchive; // +0x1b0
};

struct Archive
{
    uint8_t pad0[0x1b0];
    unsigned char m1b0; // +0x1b0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char ArchiveFile_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFile_dtor(ArchiveFile*);

void ArchiveFile_dtor(ArchiveFile* apArg1)
{
    void* value = apArg1->m_pBuffer;
    apArg1->m0 = ArchiveFile_vftable;
    if (value != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
    Archive* value4 = apArg1->spArchive;
    apArg1->m_pBuffer = 0;
    apArg1->m_bGood = 0;
    if (value4 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&value4->m1b0;
        long count0 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
        if (count0 == 0)
        {
            sub->DeleteThis();
        }
    }
    BSFile_dtor(apArg1);
}
}   // namespace ns_ArchiveFile_dtor

// @f4 0x141b5e960  bssystem/Archive.cpp:2833
namespace ns_ArchiveFile_Open {
extern "C" void* operator_new_array(void* self);

struct ArchiveFile {
    uint64_t unk00;
    uint64_t m_uiAbsoluteCurrentPos;
    void* m_uiBufferAllocSize;
    uint64_t m_uiBufferReadSize;
    uint64_t m_uiPos;
    uint64_t m_uiCurrentFilePos;
    uint64_t m_pBuffer;
    uint64_t unk38;
    uint64_t m_kSystemFile_hFile;
    uint32_t m_eMode;
    uint8_t m_bGood;
};

extern "C" uint8_t ArchiveFile_Open(ArchiveFile* self)
{
    if (self->m_pBuffer == 0) {
        self->m_uiPos = 0;
        self->m_uiBufferReadSize = 0;
        self->m_pBuffer = 0;
        if (self->m_uiBufferAllocSize != nullptr) {
            self->m_pBuffer = (uint64_t)operator_new_array(self->m_uiBufferAllocSize);
        }
        self->m_bGood = 1;
    }
    return 1;
}
}   // namespace ns_ArchiveFile_Open

// @f4 0x141b5e9b0  bssystem/Archive.cpp:2874
namespace ns_ArchiveFile_Seek {
class ArchiveFile {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual void DoWrite();
    virtual void* Slot07(void* value, unsigned int count);
};

// src: reasoned; vtable slot 7 with the value and a count of 1. Name unknown.
void* ArchiveFile_Seek(ArchiveFile* stream, void* aiOffset)
{
    return stream->Slot07(aiOffset, 1);
}
}   // namespace ns_ArchiveFile_Seek

// @f4 0x141b5e9d0  bssystem/Archive.cpp:2887
namespace ns_ArchiveFile_Seek_int {
// src: RTTI (.?AVArchiveFile@@); fields from this function
class ArchiveFile {
public:
    virtual ~ArchiveFile();

    void* m_uiAbsoluteCurrentPos;
    void* m_uiBufferAllocSize;
    uint64_t bufferEnd;      // 18
    uint64_t bufferOffset;   // 20
    void* m_uiCurrentFilePos;
    void* m_pBuffer;
    void* unk38;
    void* m_kSystemFile_hFile;
    void* unk48;
    void* unk50;
    void* m_pAuxBuffer;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* uiResult;
    void* uiIOSize;
    uint64_t position;       // 180
    uint64_t size;           // 188
};

bool NiFile_Flush(ArchiveFile* file);  // refills the read buffer

// src: RTTI (slot 7 of ArchiveFile's vtable) and a reasoned name (the file seek). Moves the position to offset from
// the start (mode 0), the current position (1) or the end (2), clamped to the file, moves the buffer cursor by the
// same distance and refills the buffer when the cursor leaves it.
void Seek(ArchiveFile* file, int64_t aiOffset, int aiSeekFlags)
{
    uint64_t oldPosition = file->position;
    switch (aiSeekFlags) {
    case 1:
        file->position = oldPosition + aiOffset;
        if (file->position > file->size) {
            file->position = file->size;
        }
        break;
    case 2:
        if (aiOffset < 0) {
            aiOffset = -aiOffset;
        }
        if ((uint64_t)aiOffset > file->size) {
            aiOffset = file->size;
        }
        file->position = file->size - aiOffset;
        break;
    default:
        if ((uint64_t)aiOffset > file->size) {
            aiOffset = file->size;
        }
        file->position = aiOffset;
        break;
    }
    file->bufferOffset += file->position - oldPosition;
    if (file->bufferOffset > file->bufferEnd) {
        NiFile_Flush(file);
    }
}
}   // namespace ns_ArchiveFile_Seek_int

// @f4 0x141b5ea60  bssystem/Archive.cpp:2941
namespace ns_ArchiveFile_GetSize {
struct ArchiveFile {
    char m_pad_0x0[0x188];
    void* uiFileSize;
};

void* ArchiveFile_GetSize(ArchiveFile* self) { return self->uiFileSize; }
}   // namespace ns_ArchiveFile_GetSize

// @f4 0x141b5ea70  bssystem/Archive.cpp:3263
namespace ns_ArchiveFile_Exist {
class Archive;
struct ArchiveFile {
    char m_pad_0x0[0x1b0];
    Archive* spArchive;
};

bool ArchiveFile_Exist(ArchiveFile* self) { return self->spArchive != 0; }
}   // namespace ns_ArchiveFile_Exist

// @f4 0x141b5ea90  bssystem/Archive.cpp:3280
namespace ns_ArchiveFile_RdNoSwap {
extern "C" {
    struct VTable {
        void* unk_0x00;
        void* unk_0x08;
        void* unk_0x10;
        void* unk_0x18;
        void* unk_0x20;
        uint64_t (*func_0x28)(void*);
    };
}

void ArchiveFile_RdNoSwap(void* apThis) {
    VTable* vtable = *(VTable**)apThis;
    uint64_t result = vtable->func_0x28(apThis);
    uint64_t* field_ptr = (uint64_t*)((uint8_t*)apThis + 8);
    *field_ptr += result;
}
}   // namespace ns_ArchiveFile_RdNoSwap

// @f4 0x141b5eab0  bssystem/Archive.cpp:2705
namespace ns_ArchiveFile_ctor {
// Private stand-ins for the engine's file and archive classes.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class BSFile {
public:
    virtual ~BSFile();
    unsigned __int64 ReadFromBuffer(void* apBuffer, unsigned __int64 auiBytes);

protected:
    BSFile() throw();

public:
    char pad0[8];
    unsigned __int64 uiBufferAllocSize;
    unsigned __int64 uiBufferUsed;
    unsigned __int64 uiBufferPos;
    char pad1[8];
    char* pBuffer;
    char pad2[0x14];
    bool bAllocatedBuffer;
    char pad3[0x1f];
    char sFileName[0x104];
    char pad4[0x10];
    __int64 iNameBytes;
    unsigned __int64 uiFileSize;
    char pad5[0x20];
};

class BSArchive {
public:
    char pad0[0xc];
    unsigned int uiArchiveFlags;
};

class Archive : public BSFile, public NiRefObject, public BSArchive {
public:
    char pad6[0x90];
};


extern unsigned __int64 ArchiveManager_uiArchiveFileBufferSizeS;
extern unsigned char ArchiveFile_vftable[];

extern "C" void* operator_new_array(size_t uiSize) throw();

class ArchiveFile : public BSFile {
public:
    unsigned __int64 ReadFromArchive(void* apBuffer, unsigned __int64 auiSize, __int64 aiOffset) throw();

protected:
    ArchiveFile(const char* apFileName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize) throw();

public:
    NiPointer<Archive> spArchive;
    __int64 iArchiveOffset;
};

// src: PC_PDB_2019 0x141b5eab0
ArchiveFile::ArchiveFile(const char* apFileName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize, unsigned __int64 auiBufferSize) throw()
    : BSFile()
{
    if (apFileName) {
        strcpy_s(sFileName, 0x104, apFileName);
    }
    pBuffer = 0;
    spArchive = apArchive;
    iArchiveOffset = aiOffset;
    uiFileSize = auiSize;
    unsigned __int64 uiBufferSize = ArchiveManager_uiArchiveFileBufferSizeS;
    if (auiSize <= uiBufferSize || auiBufferSize == 0xffffffff) {
        uiBufferSize = auiSize;
    }
    uiBufferAllocSize = uiBufferSize;
    if (!pBuffer) {
        uiBufferPos = 0;
        uiBufferUsed = 0;
        pBuffer = 0;
        if (uiBufferSize) {
            pBuffer = (char*)operator_new_array(uiBufferSize);
        }
        bAllocatedBuffer = true;
    }
    if (auiBufferSize == 0xffffffff || ((unsigned char)(spArchive->uiArchiveFlags >> 8) & 1)) {
        uiBufferUsed = ReadFromArchive(pBuffer, uiBufferAllocSize, 0);
        if ((unsigned char)(spArchive->uiArchiveFlags >> 8) & 1) {
            unsigned int uiNameLength = (unsigned char)pBuffer[uiBufferPos];
            memcpy(sFileName, pBuffer + uiBufferPos + 1, uiNameLength);
            sFileName[uiNameLength] = 0;
            int iNameSize = uiNameLength + 1;
            uiBufferPos += iNameSize;
            iNameBytes = iNameSize;
        }
    }
}
}   // namespace ns_ArchiveFile_ctor

// @f4 0x141b5ec30  bssystem/Archive.cpp:2946
namespace ns_ArchiveFile_ReadFromArchive {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

struct Archive {
  void *streamInterface[2];
  size_t capacity, buffered, cursor, truePosition;
  char fileNameAndStream[0x150];
  size_t position, length;
  char archiveIndex[0x80];
  char lock[40];
};
extern char *NiFile_GetBuffer(Archive *);
extern size_t NiFile_DiskRead(Archive *, void *, size_t);
extern void NiFile_Seek_int(Archive *, __int64, unsigned);
extern unsigned NiFile_ms_iSeekCur;
struct ArchiveFile {
  char fileState[0x180];
  size_t position, length;
  char entryState[0x20];
  Archive *archive;
  size_t entryStart;
  size_t ReadFromArchive(void *, size_t, __int64);
};

// src: Fallout 3 and New Vegas ArchiveFile
size_t ArchiveFile::ReadFromArchive(void *apReadBuffer, size_t auiByteCount,
                                    __int64 aiOffset) {
  size_t additional = 0, bytesRead = 0;
  size_t pos = entryStart + position + aiOffset;
  if (archive)
    EnterCriticalSection(archive->lock);
  size_t current = archive->truePosition;
  __int64 start = current - archive->buffered;
  if (start <= (__int64)pos && current > pos) {
    size_t index = pos - start;
    additional = archive->buffered - index;
    if (additional > auiByteCount)
      additional = auiByteCount;
    char *data = NiFile_GetBuffer(archive);
    memcpy(apReadBuffer, data + index, additional);
    apReadBuffer = (char *)apReadBuffer + additional;
    if (auiByteCount == additional) {
      if (archive)
        LeaveCriticalSection(archive->lock);
      return auiByteCount;
    }
    auiByteCount -= additional;
    pos += additional;
  }
  archive->cursor = 0;
  archive->buffered = 0;
  __int64 delta = pos - current;
  if (delta) {
    NiFile_Seek_int(archive, delta, NiFile_ms_iSeekCur);
    archive->position = pos;
  }
  if (position + auiByteCount + aiOffset > length)
    auiByteCount = length - position - aiOffset;
  Archive *input = archive;
  size_t actual;
  if (pos < input->length) {
    if (auiByteCount < input->capacity) {
      actual = NiFile_DiskRead(input, NiFile_GetBuffer(input), input->capacity);
      archive->cursor = 0;
      archive->buffered = actual;
      bytesRead = actual < auiByteCount ? actual : auiByteCount;
      memcpy(apReadBuffer, NiFile_GetBuffer(archive), bytesRead);
    } else {
      bytesRead = actual = NiFile_DiskRead(input, apReadBuffer, auiByteCount);
    }
  } else
    actual = 0;
  archive->position = pos + actual;
  if (archive)
    LeaveCriticalSection(archive->lock);
  return additional + bytesRead;
}
}   // namespace ns_ArchiveFile_ReadFromArchive

// @f4 0x141b5ee60  bssystem/Archive.cpp:3101
namespace ns_ArchiveFile_ReadString_wchar_t {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

// src: reasoned layout from this function: a stream (position override at +0x60, -1 when unused; position at
// +0x180; its lock at +0x210); slot 7 seeks, slot 13 reads
class ArchiveStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual void DoWrite();
    virtual void v07(int64_t position, uint32_t origin);
    virtual void GetFileSize();
    virtual void Open();
    virtual void OpenByFilePointer();
    virtual void GetSize();
    virtual void v12();
    virtual size_t v13(void* buffer, size_t size);

    uint8_t unk008[0x58];
    int32_t positionOverride;   // 60
    uint8_t unk064[0x11c];
    int64_t position;           // 180
    size_t readSize;            // 188
    uint8_t unk190[0x20];
    ArchiveStream* source;      // 1B0 (the archive the file lives in)
    int64_t offset;             // 1B8 (the file's offset in the archive)
    uint8_t unk1C0[0x50];
    uint8_t lock[0x28];         // 210 (a CRITICAL_SECTION)
};

// src: reasoned (a stream's current position: the override when set, else the tracked one)
inline int64_t ArchiveStreamPosition(const ArchiveStream* stream) throw()
{
    return stream->positionOverride != -1 ? stream->positionOverride : stream->position;
}

// src: RTTI (slot 13 of ArchiveFile's vtable); the function's name is not known. Under the archive's lock, seeks the
// archive to this file's position when it is elsewhere, reads the file's read size into the buffer and advances the
// position. Returns the bytes read.
size_t ArchiveFile_ReadString_wchar_t(ArchiveStream* file, void* arString)
{
    if (file->source) {
        EnterCriticalSection(file->source->lock);
    }
    int64_t position = ArchiveStreamPosition(file) + file->offset;
    if (ArchiveStreamPosition(file->source) != position) {
        file->source->v07(position, 0);
    }
    size_t read = file->source->v13(arString, file->readSize);
    file->position += read;
    if (file->source) {
        LeaveCriticalSection(file->source->lock);
    }
    return read;
}
}   // namespace ns_ArchiveFile_ReadString_wchar_t

// @f4 0x141b5ef20  bssystem/Archive.cpp:3175
namespace ns_ArchiveFile_ReadString_char {
// Windows critical section (src: Windows SDK) - opaque pointer
struct RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) void EnterCriticalSection(RTL_CRITICAL_SECTION* lpSection);
extern "C" __declspec(dllimport) void LeaveCriticalSection(RTL_CRITICAL_SECTION* lpSection);

// NiPointer<T>: smart pointer wrapper (src: reasoned)
template <typename T>
struct NiPointer {
    T* m_pObject;
};

// Archive forward declaration (src: PDB 1.10.155)
struct Archive;

// BSStringT forward declaration (src: reasoned)

// ArchiveFile class (src: PDB 1.10.155)
// Offsets from disassembly: iAuxTrueFilePos=0x60, uiTrueFilePos=0x180,
// uiFileSize=0x188, spArchive=0x1b0, iArchiveOffset=0x1b8
struct ArchiveFile {
    char pad0[0x60];
    int32_t iAuxTrueFilePos; // offset 0x60
    char pad64[0x180 - 0x64];
    uint64_t uiTrueFilePos; // offset 0x180
    uint64_t uiFileSize; // offset 0x188
    char pad190[0x1b0 - 0x190];
    NiPointer<Archive> spArchive; // offset 0x1b0
    int64_t iArchiveOffset; // offset 0x1b8
};

// Archive vtable (src: reasoned from disassembly)
struct ArchiveVtbl {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void* slot4;
    void* slot5;
    void* slot6;
    void (__fastcall* Seek)(Archive* pThis, int64_t a2, int a3); // slot 7 at offset 0x38
    void* slot8;
    void* slot9;
    void* slot10;
    void* slot11;
    uint64_t (__fastcall* ReadString)(Archive* pThis, BSStringT<char, -1, int>* arString, uint64_t auiMaxLength); // slot 12 at offset 0x60
};

// Archive minimal struct (src: PDB 1.10.155)
class _RTL_CRITICAL_SECTION_DEBUG;
struct Archive {
    ArchiveVtbl* vtable;
    char pad8[0x58];
    int32_t iAuxTrueFilePos; // offset 0x60
    char pad64[0x180 - 0x64];
    uint64_t uiTrueFilePos; // offset 0x180
    char pad188[0x210 - 0x188];
    _RTL_CRITICAL_SECTION_DEBUG* pCriticalSection; // offset 0x210 (RTL_CRITICAL_SECTION*, embedded address)
};

// ArchiveFile::ReadString  // src: PDB 1.10.155
uint64_t ArchiveFile_ReadString_char(ArchiveFile* pThis, BSStringT<char, -1, int>* arString, uint64_t auiMaxLength)
{
    Archive* pArchive = pThis->spArchive.m_pObject;
    if (pArchive != nullptr) {
        EnterCriticalSection((RTL_CRITICAL_SECTION*)((char*)pArchive + 0x210));
    }

    int32_t auxPos = pThis->iAuxTrueFilePos;
    int64_t pos = auxPos;
    if (auxPos == -1) {
        pos = pThis->uiTrueFilePos;
    }
    int64_t targetPos = pos + pThis->iArchiveOffset;

    Archive* pArchive2 = pThis->spArchive.m_pObject;
    int64_t archivePos = (int64_t)pArchive2->iAuxTrueFilePos;
    if ((int32_t)archivePos == -1) {
        archivePos = pArchive2->uiTrueFilePos;
    }

    if (archivePos != targetPos) {
        pArchive2->vtable->Seek(pArchive2, targetPos, 0);
    }

    Archive* pArchive3 = pThis->spArchive.m_pObject;
    uint64_t result = pArchive3->vtable->ReadString(pArchive3, arString, pThis->uiFileSize);

    pThis->uiTrueFilePos += result;

    Archive* pArchive4 = pThis->spArchive.m_pObject;
    if (pArchive4 != nullptr) {
        LeaveCriticalSection((RTL_CRITICAL_SECTION*)((char*)pArchive4 + 0x210));
    }

    return result;
}
}   // namespace ns_ArchiveFile_ReadString_char

// @f4 0x141b5efe0  bssystem/Archive.cpp:3067
namespace ns_ArchiveFile_DoRead {
// A file inside an archive, read from a position within a known length.  src: RTTI
struct ArchiveFile
{
    uint8_t pad000[0x180];
    size_t position;  // 0x180
    size_t length;    // 0x188

    size_t DoRead(void* buffer, size_t size);
};

size_t ArchiveFile_ReadFromBuffer(ArchiveFile* file, void* buffer, size_t size);

// Reads up to size bytes, clamped to the end of the file, and advances the position.
size_t ArchiveFile::DoRead(void* apReadBuffer, size_t auiByteCount)
{
    if (position + auiByteCount > length)
    {
        if (position > length)
        {
            position = length;
            auiByteCount = 0;
        }
        else
        {
            auiByteCount = length - position;
        }
    }
    size_t read = ArchiveFile_ReadFromBuffer(this, apReadBuffer, auiByteCount);
    position += read;
    return read;
}
}   // namespace ns_ArchiveFile_DoRead

// @f4 0x141b5f040  bssystem/Archive.cpp:3252
namespace ns_ArchiveFile_DoWrite {
class ArchiveFile;

int ArchiveFile_DoWrite(const ArchiveFile*)
{
    return 0;
}
}   // namespace ns_ArchiveFile_DoWrite

// @f4 0x141b5f050  bssystem/Archive.cpp:3322
namespace ns_CompressedArchiveFile_dtor {
struct CompressedArchiveFile;

struct CompressedArchiveFile
{
	void** pVtable;
	char pad08[0x1b8];
	unsigned __int64 pZStream;
	unsigned __int64 pUncompressedBuffer;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CompressedArchiveFile_vftable[];
void inflateEnd_2(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void ArchiveFile_dtor(CompressedArchiveFile*);

void CompressedArchiveFile_dtor(CompressedArchiveFile* apThis)
{
	unsigned __int64 u1c02 = apThis->pZStream;
	apThis->pVtable = CompressedArchiveFile_vftable;
	if (u1c02)
	{
	inflateEnd_2(u1c02);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u1c02, false);
	}
	unsigned __int64 u1c82 = apThis->pUncompressedBuffer;
	if (u1c82)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u1c82, false);
	}
	ArchiveFile_dtor(apThis);
}
}   // namespace ns_CompressedArchiveFile_dtor

// @f4 0x141b5f100  bssystem/Archive.cpp:3345
namespace ns_CompressedArchiveFile_Open {
extern "C" void* operator_new_array(void* self);

struct CompressedArchiveFile {
    uint64_t unk00;
    uint64_t m_uiAbsoluteCurrentPos;
    void* m_uiBufferAllocSize;
    uint64_t m_uiBufferReadSize;
    uint64_t m_uiPos;
    uint64_t m_uiCurrentFilePos;
    uint64_t m_pBuffer;
    uint64_t unk38;
    uint64_t m_kSystemFile_hFile;
    uint32_t m_eMode;
    uint8_t m_bGood;
};

extern "C" uint8_t CompressedArchiveFile_Open(CompressedArchiveFile* self)
{
    if (self->m_pBuffer == 0) {
        self->m_uiPos = 0;
        self->m_uiBufferReadSize = 0;
        self->m_pBuffer = 0;
        if (self->m_uiBufferAllocSize != nullptr) {
            self->m_pBuffer = (uint64_t)operator_new_array(self->m_uiBufferAllocSize);
        }
        self->m_bGood = 1;
    }
    return 1;
}
}   // namespace ns_CompressedArchiveFile_Open

// @f4 0x141b5f150  bssystem/Archive.cpp:3356
namespace ns_CompressedArchiveFile_Seek {
class CompressedArchiveFile {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual void DoWrite();
    virtual void* Slot07(void* value, unsigned int count);
};

// src: reasoned; vtable slot 7 with the value and a count of 1 (a second stream type). Name unknown.
void* CompressedArchiveFile_Seek(CompressedArchiveFile* stream, void* aiOffset)
{
    return stream->Slot07(aiOffset, 1);
}
}   // namespace ns_CompressedArchiveFile_Seek

// @f4 0x141b5f170  bssystem/Archive.cpp:3369
namespace ns_CompressedArchiveFile_Seek_int {
// A file stream over a compressed archive entry.  src: RTTI
class CompressedArchiveFile {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint64_t size);
    virtual void DoWrite();
    virtual void Seek(uint64_t size);

    uint64_t position;
};

// Skips size bytes by reading them into nowhere.
void CompressedArchiveFile::Seek(uint64_t aiOffset) {
    position += Read(0, aiOffset);
}
}   // namespace ns_CompressedArchiveFile_Seek_int

// @f4 0x141b5f1a0  bssystem/Archive.cpp:3385
namespace ns_CompressedArchiveFile_GetSize {
struct CompressedArchiveFile {
    char m_pad_0x0[0x1d0];
    void* uiUncompressedFileSize;
};

void* CompressedArchiveFile_GetSize(CompressedArchiveFile* self) { return self->uiUncompressedFileSize; }
}   // namespace ns_CompressedArchiveFile_GetSize

// @f4 0x141b5f1b0  bssystem/Archive.cpp:3394
namespace ns_CompressedArchiveFile_GetFileSize {
struct CompressedArchiveFile {
    char m_pad_0x0[0x1d0];
    void* uiUncompressedFileSize;
};

void* CompressedArchiveFile_GetFileSize(const CompressedArchiveFile* self) { return self->uiUncompressedFileSize; }
}   // namespace ns_CompressedArchiveFile_GetFileSize

// @f4 0x141b5f1c0  bssystem/Archive.cpp:3542
namespace ns_CompressedArchiveFile_Exist {
class Archive;
struct CompressedArchiveFile {
    char m_pad_0x0[0x1b0];
    Archive* spArchive;
};

bool CompressedArchiveFile_Exist(CompressedArchiveFile* self) { return self->spArchive != 0; }
}   // namespace ns_CompressedArchiveFile_Exist

// @f4 0x141b5f1e0  bssystem/Archive.cpp:3650
extern "C" {
    struct VTable {
        void* unk_0x00;
        void* unk_0x08;
        void* unk_0x10;
        void* unk_0x18;
        void* unk_0x20;
        uint64_t (*func_0x28)(void*);
    };
}

void CompressedArchiveFile_RdNoSwap(void* self) {
    VTable* vtable = *(VTable**)self;
    uint64_t result = vtable->func_0x28(self);
    uint64_t* field_ptr = (uint64_t*)((uint8_t*)self + 8);
    *field_ptr += result;
}

// @f4 0x141b5f3f0  bssystem/Archive.cpp:3405
namespace ns_CompressedArchiveFile_StandardReadF {


extern "C" int inflate(z_stream_s* stream, int flush);
extern "C" int inflateEnd(z_stream_s* stream);

enum ZlibStatus
{
    Z_STREAM_ERROR = -2,
    Z_DATA_ERROR = -3,
    Z_MEM_ERROR = -4,
    Z_STREAM_END = 1,
    Z_NEED_DICT = 2
};

enum ZlibFlush
{
    Z_SYNC_FLUSH = 2
};


// src: PDB 1.10.155 (class, size and buffer members)
class NiFile : public NiBinaryStream
{
protected:
    bool Flush(); // src: PC_PDB_2019 0x141b3ed00

    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
    unsigned __int64 fileStateLow; // src: reasoned name for unclassified file state
    unsigned __int64 fileStateHigh;
    int m_eMode;
    bool m_bGood;
};

// src: PDB 1.10.155 (class, size and file members)
class BSFile : public NiFile
{
protected:
    bool bUseAuxBuffer;
    char* m_pAuxBuffer;
    int iAuxTrueFilePos;
    unsigned int iAuxBufferMinIndex;
    unsigned int iAuxBufferMaxIndex;
    char pFileName[260];
    unsigned __int64 uiResult;
    unsigned __int64 uiIOSize;
    unsigned __int64 uiTrueFilePos;
    unsigned __int64 uiFileSize;
    bool bVirtualAlloc;
    unsigned __int64 fileStateFirst; // src: reasoned name for unclassified derived file state
    unsigned __int64 fileStateSecond;
    unsigned __int64 fileStateThird;
};

class Archive;

// src: PDB 1.10.155 (smart pointer layout)
template <> class NiPointer<Archive>
{
public:
    Archive* m_pObject;
};

// src: PDB 1.10.155 (class, base and archive members)
class ArchiveFile : public BSFile
{
public:
    unsigned __int64 ReadFromArchive(void* apReadBuffer, unsigned __int64 auiByteCount, __int64 aiOffset); // src: PC_PDB_2019 0x141b5ec30

protected:
    NiPointer<Archive> spArchive;
    __int64 iArchiveOffset;
};

// src: PC_PDB_2019 0x141b5f3f0
class CompressedArchiveFile : public ArchiveFile
{
protected:
    unsigned __int64 StandardReadF(void* apReadBuffer, unsigned __int64 auiByteCount);

    void* pZStream;
    char* pUncompressedBuffer;
    unsigned __int64 uiUncompressedFileSize;
    unsigned __int64 uiUncompressedBufferSize;
    unsigned __int64 uiUncompressedBufferPos;
    unsigned __int64 uiUncompressedBufferReadSize;
};

// src: PC_PDB_2019 0x141b5f3f0
unsigned __int64 CompressedArchiveFile::StandardReadF(void* apReadBuffer, unsigned __int64 auiByteCount)
{
    // src: reasoned names for the stream and buffered read progress.
    unsigned __int64 uiRemaining = auiByteCount;
    unsigned __int64 uiBuffered = uiUncompressedBufferReadSize;
    z_stream_s* pStream = static_cast<z_stream_s*>(pZStream);
    auiByteCount = uiUncompressedBufferPos; // Q14: Reuse the byte-count storage for the buffer offset.
    unsigned __int64 uiBytesRead = 0;
    uiBuffered -= auiByteCount;
    if (uiRemaining > uiBuffered)
    {
        if (uiBuffered)
        {
            if (apReadBuffer)
            {
                memcpy(apReadBuffer, pUncompressedBuffer + auiByteCount, uiBuffered);
                apReadBuffer = static_cast<char*>(apReadBuffer) + uiBuffered;
            }
            uiRemaining -= uiBuffered;
            uiBytesRead = uiBuffered;
        }
        uiUncompressedBufferPos = 0;
        uiUncompressedBufferReadSize = 0;
        while (uiRemaining)
        {
            pStream->avail_out = static_cast<unsigned int>(uiUncompressedBufferSize);
            pStream->next_out = reinterpret_cast<unsigned char*>(pUncompressedBuffer);
            while (pStream->avail_out)
            {
                unsigned __int64 uiAvailable = m_uiBufferReadSize - m_uiPos;
                pStream->avail_in = static_cast<unsigned int>(uiAvailable);
                pStream->next_in = reinterpret_cast<unsigned char*>(m_pBuffer + m_uiPos);
                if (uiAvailable)
                {
                    int iStatus = inflate(pStream, Z_SYNC_FLUSH);
                    if (iStatus == Z_DATA_ERROR || iStatus == Z_STREAM_ERROR || iStatus == Z_NEED_DICT || iStatus == Z_MEM_ERROR)
                    {
                        inflateEnd(pStream);
                        uiRemaining = 0;
                        break;
                    }
                    if (iStatus == Z_STREAM_END)
                        break;
                }
                m_uiPos += uiAvailable - pStream->avail_in;
                uiTrueFilePos += uiAvailable - pStream->avail_in;
                if (pStream->avail_in == 0)
                {
                    Flush();
                    m_uiBufferReadSize = ReadFromArchive(m_pBuffer, m_uiBufferAllocSize, 0);
                }
            }
            uiUncompressedBufferReadSize = uiUncompressedBufferSize - pStream->avail_out;
            if (!uiUncompressedBufferReadSize)
                break;
            if (uiRemaining > uiUncompressedBufferReadSize)
            {
                uiRemaining -= uiUncompressedBufferReadSize;
                uiBytesRead += uiUncompressedBufferReadSize;
                if (apReadBuffer)
                {
                    memcpy(apReadBuffer, pUncompressedBuffer, uiUncompressedBufferReadSize);
                    apReadBuffer = static_cast<char*>(apReadBuffer) + uiUncompressedBufferReadSize;
                }
            }
            else
            {
                if (apReadBuffer)
                    memcpy(apReadBuffer, pUncompressedBuffer, uiRemaining);
                uiUncompressedBufferPos += uiRemaining;
                return uiBytesRead + uiRemaining;
            }
        }
    }
    else
    {
        if (apReadBuffer)
            memcpy(apReadBuffer, pUncompressedBuffer + auiByteCount, uiRemaining);
        uiUncompressedBufferPos += uiRemaining;
        return uiRemaining;
    }
    return uiBytesRead;
}
}   // namespace ns_CompressedArchiveFile_StandardReadF

// @f4 0x141b5f5e0  bssystem/Archive.cpp:3513
namespace ns_CompressedArchiveFile_ReadString_wchar_t {
class CompressedArchiveFile;

int CompressedArchiveFile_ReadString_wchar_t(const CompressedArchiveFile*)
{
    return 0;
}
}   // namespace ns_CompressedArchiveFile_ReadString_wchar_t

// @f4 0x141b5f5f0  bssystem/Archive.cpp:3519
namespace ns_CompressedArchiveFile_ReadString_char {
class CompressedArchiveFile;

int CompressedArchiveFile_ReadString_char(const CompressedArchiveFile*)
{
    return 0;
}
}   // namespace ns_CompressedArchiveFile_ReadString_char

// @f4 0x141b5f600  bssystem/Archive.cpp:3500
void CompressedArchiveFile_StandardReadF();

void CompressedArchiveFile_DoRead(void)
{
    CompressedArchiveFile_StandardReadF();
    return;
}

// @f4 0x141b5f610  bssystem/Archive.cpp:3531
namespace ns_CompressedArchiveFile_DoWrite {
class CompressedArchiveFile;

int CompressedArchiveFile_DoWrite(const CompressedArchiveFile*)
{
    return 0;
}
}   // namespace ns_CompressedArchiveFile_DoWrite

// @f4 0x141b5f620  bssystem/Archive.cpp:175
namespace ns_StandardizeDataPath {
// src: PC_PDB_2019 0x141b5f620
void StandardizeDataPath(char const* apFileName, char* apStandardizedFileName, unsigned __int64 auiOutSize)
{
    size_t length = strlen(apFileName);

    const char* source = apFileName;
    if (length > 3 && apFileName[1] == ':')
        source += 3;

    if (_strnicmp(source, "data\\", 5) == 0)
        source += 5;

    strcpy_s(apStandardizedFileName, auiOutSize, source);
}
}   // namespace ns_StandardizeDataPath

// @f4 0x141b5f6a0  bssystem/Archive.cpp:1087
// src: PC_PDB_2019 0x141b5f6a0
// src: fnv_decomp (src/bssystem/archive.cpp, QuickSortSortKeys; names and structure only)


static inline unsigned __int64 HashValue(const BSHash* h)
{
    return *reinterpret_cast<const unsigned __int64*>(h);
}

static inline int CompareHashes(const BSHash* a, const BSHash* b)
{
    if (HashValue(a) < HashValue(b))
        return -1;
    else if (HashValue(a) > HashValue(b))
        return 1;
    return 0;
}

void QuickSortHashArray(BSHash** apHashArray, int aiLeft, int aiRight)
{
    int iLeftStart = aiLeft;
    int iRightStart = aiRight;
    int iPivot = aiLeft;
    BSHash* pPivot = apHashArray[iPivot];
    while (aiLeft < aiRight)
    {
        while (CompareHashes(apHashArray[aiRight], pPivot) >= 0 && aiLeft < aiRight)
            --aiRight;
        if (aiLeft != aiRight)
        {
            apHashArray[aiLeft] = apHashArray[aiRight];
            ++aiLeft;
        }
        while (CompareHashes(apHashArray[aiLeft], pPivot) <= 0 && aiLeft < aiRight)
            ++aiLeft;
        if (aiLeft != aiRight)
        {
            apHashArray[aiRight] = apHashArray[aiLeft];
            --aiRight;
        }
    }
    apHashArray[aiLeft] = pPivot;
    iPivot = aiLeft;
    aiLeft = iLeftStart;
    aiRight = iRightStart;
    if (aiLeft < iPivot)
        QuickSortHashArray(apHashArray, aiLeft, iPivot - 1);
    if (aiRight > iPivot)
        QuickSortHashArray(apHashArray, iPivot + 1, aiRight);
}

// @f4 0x141b5f790  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive {
struct Archive
{
    char pad[0x1b8];
    volatile long refCount;     // 0x1b8
};

struct Elem
{
    Elem(Archive* o) : object(o)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    Archive* object;
};
class Array : public BSTArrayHeapAllocator
{
public:
    uint32_t BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive(Archive* value);

    BSTArrayBase base;
};

uint32_t Array::BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive(Archive* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(Elem));
    if (index != 0xffffffff)
        new ((Elem*)data + index) Elem(aP0);
    return index;
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Add_Archive

// @f4 0x141b5f840  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Archive(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141b5f890  bscore/bstarrayalg.h:220
namespace ns_Find_NiPointer_Archive_BSTArrayHeapAllocator_Archive {
// The same machine code as Find<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&) (0x14001cf40); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_NiPointer_Archive_BSTArrayHeapAllocator_Archive(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_Archive_BSTArrayHeapAllocator_Archive

// @f4 0x141b5f970  bscore/BSTArray.inl:793
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Insert_Archive_uint {
extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, void*, uint32_t, uint32_t, uint32_t);

struct Archive {
    char pad[0x1b8];
    volatile long m_uiRefCount;
};

class ArchiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Insert_Archive(uint32_t aiIndex, Archive* aP0); // src: PDB 1.10.155
};

bool ArchiveArray::BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Insert_Archive(uint32_t aiIndex, Archive* aP0)
{
    uint32_t iAllocSize = capacity;
    void* pBuffer = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> arFunctor(this);
    bool result = BSTArrayBase_InsertUninitialized(this, &arFunctor, pBuffer, iAllocSize, aiIndex, 8u);
    if (result) {
        Archive** slot = &((Archive**)data)[aiIndex];
        if (slot != nullptr) {
            *slot = aP0;
            if (aP0 != nullptr)
                _InterlockedIncrement(&aP0->m_uiRefCount);
        }
    }
    return result;
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Insert_Archive_uint

// @f4 0x141b5fa00  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSHash_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSHash_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_ctor

// @f4 0x141b5fa20  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141b5fad0  bssystem/BSArchive.h:436
namespace ns_BSArchive_ctor {
struct BSArchive
{
	char pad00[0x28];
	unsigned __int64 pDirectories;
};
void BSArchiveHeader_ctor(BSArchive* apThis);

BSArchive* BSArchive_ctor(BSArchive* apThis)
{
	BSArchiveHeader_ctor(apThis);
	apThis->pDirectories = 0;
	return apThis;
}
}   // namespace ns_BSArchive_ctor

// @f4 0x141b5fb20  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_dtor {
struct BSHash;  // BSHash
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSHash*, BSTArrayHeapAllocator>
struct BSHashPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSHash_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSHashPtrArray::BSTArray_BSHash_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_dtor

// @f4 0x141b5fb60  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor {
// src: PC_PDB_2019 0x141b5fb60
// BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>
// Original source file: BSSystem/Archive.cpp
//
// Releases every handle in the block, frees the block through the allocator, clears the count, then
// runs the destructors of the two bases. The allocator's deallocator and both base destructors are
// bound to their own addresses in the shared symbols, so they are called by their placeholder names
// as free functions taking the object pointer, as the shared header convention allows.

// The reference-counted head of every referred object: its own vtable pointer, the destroy routine at
// vtable slot 1, and the reference count at 8.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void Destroy();

	unsigned int m_uiRefCount;
};

class Archive
{
public:
	virtual void Function0();

	void* pPad[53];

	NiRefObject referred;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray();
};

extern "C" void BSTArrayHeapAllocator_Deallocate(void* pAllocator);   // BSTArrayHeapAllocator::Deallocate
extern "C" void BSTArrayBase_dtor(void* pBase);        // BSTArrayBase::~BSTArrayBase
extern "C" void BSTArrayHeapAllocator_dtor(void* pBase);        // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
	if (this->data) {
		if (this->size) {
			Archive** iter = static_cast<Archive**>(this->data);
			for (size_t i = this->size; i > 0; --i) {
				Archive* pObj = *iter;
				if (pObj) {
					// Releasing the last reference asks the object to destroy itself.
					NiRefObject* pRef = &pObj->referred;
					long lCount = _InterlockedDecrement((long*)&pRef->m_uiRefCount);
					if (lCount == 0) {
						pRef->Destroy();
					}
				}
				++iter;
			}
		}
		BSTArrayHeapAllocator_Deallocate(this);
		this->size = 0;
	}
	BSTArrayBase_dtor(&this->size);
	BSTArrayHeapAllocator_dtor(this);
}

template class BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor

// @f4 0x141b5fc20  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_Archive_operator_assign {
// The reference-counted interface embedded at 0x1b0.
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

struct Object
{
    uint8_t              unk000[0x1b0];
    NiRefObject ref; // 0x1b0
};

// A counted pointer to an object.
struct Pointer
{
    Pointer* BSAnimationGraphManager_ResetChannelArray_BSScrapArrayAllocator(const Pointer& other); // operator=

    Object* ptr;
};

Pointer* Pointer::BSAnimationGraphManager_ResetChannelArray_BSScrapArrayAllocator(const Pointer& arPtr)
{
    Object* old = ptr;
    Object* p = arPtr.ptr;
    if (old != p)
    {
        if (p)
        {
            _InterlockedIncrement(&p->ref.refCount);
        }
        ptr = p;
        if (old)
        {
            NiRefObject* r = &old->ref;
            if (_InterlockedDecrement(&r->refCount) == 0)
            {
                r->DeleteThis();
            }
        }
    }
    return this;
}
}   // namespace ns_NiPointer_Archive_operator_assign

// @f4 0x141b5fc70  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_Archive_operator_assign_2 {
struct NiRefObject
{
    virtual void Unused();
    virtual void Destroy();

    volatile long refCount;     // 0x08

    void Release() { if (_InterlockedDecrement(&refCount) == 0) Destroy(); }
};

struct Object
{
    uint8_t pad[0x1b0];
    NiRefObject block;   // 0x1b0
};

struct Handle
{
    Handle* NiPointer_Archive_operator_assign(Object* newObject);

    Object* object;
};

Handle* Handle::NiPointer_Archive_operator_assign(Object* apObject)
{
    Object* old = object;
    if (old != apObject) {
        if (apObject)
            _InterlockedIncrement(&apObject->block.refCount);
        object = apObject;
        if (old)
            old->block.Release();
    }
    return this;
}
}   // namespace ns_NiPointer_Archive_operator_assign_2

// @f4 0x141b5fd70
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BSHash_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x141b5fdf0
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor(void*, int);

void* BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x141b5fe50
namespace ns_NiPointer_Archive_scalar_deleting_dtor {
struct Object;
struct Archive;
struct NiRefObject;

struct Object
{
    Archive* m0; // +0x0
};

struct Archive
{
    uint8_t pad0[0x1b0];
    unsigned char m1b0; // +0x1b0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiPointer_Archive_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&apArg1->m0->m1b0;
        if (_InterlockedDecrement((long*)&sub->m_uiRefCount) == 0)
        {
            sub->DeleteThis(apArg2);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiPointer_Archive_scalar_deleting_dtor

// @f4 0x141b5fec0
namespace ns_Archive_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Archive;

void Archive_dtor(Archive* object);  // Archive's destructor

// src: RTTI (slot 0 of Archive's vtable, .?AVArchive@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Archive* object, unsigned int flags)
{
    Archive_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_Archive_scalar_deleting_dtor

// @f4 0x141b5ff20
namespace ns_ArchiveFile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ArchiveFile;

void ArchiveFile_dtor(ArchiveFile* object);  // ArchiveFile's destructor

// src: RTTI (slot 0 of ArchiveFile's vtable, .?AVArchiveFile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ArchiveFile* object, unsigned int flags)
{
    ArchiveFile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ArchiveFile_scalar_deleting_dtor

// @f4 0x141b5ff80
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CompressedArchiveFile;

void CompressedArchiveFile_dtor(CompressedArchiveFile* object);  // CompressedArchiveFile's destructor

// src: RTTI (slot 0 of CompressedArchiveFile's vtable, .?AVCompressedArchiveFile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CompressedArchiveFile* object, unsigned int flags)
{
    CompressedArchiveFile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x141b60000  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BSHash_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& amValue)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_Add

// @f4 0x141b60060  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_AddUninitialized {
struct BSHash;  // BSHash

// BSTArray<BSHash*, BSTArrayHeapAllocator>
struct BSHashPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSHashPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSHash*));
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141b600a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerArchive;  // NiPointer<Archive>

// BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>
struct NiPointerArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerArchiveArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Archive>) */);
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141b60160  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_Clear {
struct BSHash;  // BSHash

// BSTArray<BSHash*, BSTArrayHeapAllocator>
struct BSHashPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSHashPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_Clear

// @f4 0x141b60190  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Clear {
// The engine's reference-counted base: a vtable, then the count (layout inferred from how this function uses it).
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		uint32_t uiNewRefCount = _InterlockedDecrement(&m_uiRefCount);
		if (uiNewRefCount == 0) {
			DeleteThis();
		}
	}

	uint32_t m_uiRefCount;
};


// The unknown first base of Archive: polymorphic, 0x1B0 bytes in all including the vtable pointer. Only the size is
// inferred (this function shows that the reference-counted base of Archive starts 0x1B0 bytes in); the type's real
// name, purpose and fields are not known, so the name here is a placeholder.
class ArchiveFirstBase {
public:
	virtual ~ArchiveFirstBase();

	uint8_t unknownData[0x1A8];
};

class Archive : public ArchiveFirstBase, public NiRefObject {
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x141b60190
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			item->~T();
		}
	}
};

// Destroys every element, frees the block when asked, and empties the array.
// src: PC_PDB_2019 0x141b60190
template <>
void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
	if (data) {
		DestructItems(0, size);
		if (abFreeMemory) {
			Deallocate();
		}
		size = 0;
	}
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Clear

// @f4 0x141b602b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_DestructItems {
class BSFile {
protected:
    virtual ~BSFile();
    unsigned char fileState[0x1a8];
};


class Archive : public BSFile, public NiRefObject {};

template<class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
private:
    T* ptr;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141b602b0
void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef NiPointer<Archive> Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_DestructItems

// @f4 0x141b60460  bscore/BSTArray.inl:1024
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x141b604d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_MoveItems {
struct NiPointerArchive;  // NiPointer<Archive>

// BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>
struct NiPointerArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerArchiveArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<Archive>) */);
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_MoveItems

// @f4 0x141b60600  bssystem/Archive.h:244
namespace ns_Archive_QLoadStrings {
// True when the object should be skipped: a global switch is on (ArchiveManager_bInvalidateOlderFiles, ArchiveManager_bCheckRuntimeCollisions), its flag bit 7
// (+0x1cc) is set, or one of three mode settings (ArchiveManager_iRetainDirectoryStringTable/dc0/dc4: 1 = follow the object's bit 3/4/5,
// otherwise on/off) says so. Real names unknown.

extern bool ArchiveManager_bInvalidateOlderFiles;
extern bool ArchiveManager_bCheckRuntimeCollisions;
extern int32_t ArchiveManager_iRetainDirectoryStringTable;
extern int32_t ArchiveManager_iRetainFilenameStringTable;
extern int32_t ArchiveManager_iRetainFilenameOffsetTable;

inline bool ModeApplies(int32_t mode, bool objectFlag)
{
    bool applies;
    if (mode == 1)
        applies = objectFlag;
    else
        applies = mode != 0;
    return applies;
}

struct Object
{
    bool IsSkipped() const;
    bool GetFlag(uint32_t bit) const { return (flags >> bit) & 1; }

    char unk000[0x1cc];
    uint32_t flags;   // 1cc
};

bool Object::IsSkipped() const
{
    return ArchiveManager_bInvalidateOlderFiles || ArchiveManager_bCheckRuntimeCollisions || GetFlag(7) || ModeApplies(ArchiveManager_iRetainDirectoryStringTable, GetFlag(3)) ||
           ModeApplies(ArchiveManager_iRetainFilenameStringTable, GetFlag(4)) || ModeApplies(ArchiveManager_iRetainFilenameOffsetTable, GetFlag(5));
}
}   // namespace ns_Archive_QLoadStrings

// @f4 0x141b60680  bssystem/Archive.h:156
namespace ns_ArchiveManager_QMasterFilePath {
extern char ArchiveManager_sMasterFilePath;

class BGSProcedureRangeExecState
{
public:
    const void* ArchiveManager_QMasterFilePath() const;
};

const void* BGSProcedureRangeExecState::ArchiveManager_QMasterFilePath() const
{
    return &ArchiveManager_sMasterFilePath;
}
}   // namespace ns_ArchiveManager_QMasterFilePath

// @f4 0x141b60690  bssystem/BSArchive.h:448
namespace ns_BSArchive_QRetainDirectoryNames {
struct BSArchive
{
    uint32_t BSArchive_QRetainDirectoryNames() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 3; // 0x0C
    uint32_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t BSArchive::BSArchive_QRetainDirectoryNames() const
{
    return flag;
}
}   // namespace ns_BSArchive_QRetainDirectoryNames

// @f4 0x141b606a0  bssystem/Archive.h:241
namespace ns_Archive_QRetainDirectoryStringTable {
extern int32_t ArchiveManager_iRetainDirectoryStringTable;
bool Archive_QRetainDirectoryStringTable(const char* self) {
    if (ArchiveManager_iRetainDirectoryStringTable == 1)
        return (*(const uint32_t*)(self + 0x1CC) & 8) ? true : false;
    return ArchiveManager_iRetainDirectoryStringTable ? true : false;
}
}   // namespace ns_Archive_QRetainDirectoryStringTable

// @f4 0x141b606c0  bssystem/Archive.h:142
// mov eax, dword ptr [rip -> ArchiveManager_iRetainDirectoryStringTable]. // src: reasoned name

extern "C" { extern int ArchiveManager_iRetainDirectoryStringTable; }

int ArchiveManager_QRetainDirectoryStringTable(void)
{
    return ArchiveManager_iRetainDirectoryStringTable;
}

// @f4 0x141b606d0  bssystem/BSArchive.h:452
namespace ns_BSArchive_QRetainFileNameOffsets {
struct BSArchive
{
    uint32_t BSArchive_QRetainFileNameOffsets() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 5; // 0x0C
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t BSArchive::BSArchive_QRetainFileNameOffsets() const
{
    return flag;
}
}   // namespace ns_BSArchive_QRetainFileNameOffsets

// @f4 0x141b606e0  bssystem/BSArchive.h:450
namespace ns_BSArchive_QRetainFileNames {
struct BSArchive
{
    uint32_t BSArchive_QRetainFileNames() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 4; // 0x0C
    uint32_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t BSArchive::BSArchive_QRetainFileNames() const
{
    return flag;
}
}   // namespace ns_BSArchive_QRetainFileNames

// @f4 0x141b606f0  bssystem/Archive.h:243
namespace ns_Archive_QRetainFilenameOffsetTable {
extern int32_t ArchiveManager_iRetainFilenameOffsetTable;

bool Archive_QRetainFilenameOffsetTable(const char* self) {
    if (ArchiveManager_iRetainFilenameOffsetTable == 1)
        return (*(const uint32_t*)(self + 0x1CC) & 0x20) ? true : false;
    return ArchiveManager_iRetainFilenameOffsetTable ? true : false;
}
}   // namespace ns_Archive_QRetainFilenameOffsetTable

// @f4 0x141b60710  bssystem/Archive.h:148
namespace ns_ArchiveManager_QRetainFilenameOffsetTable {
// mov eax, dword ptr [rip -> ArchiveManager_iRetainFilenameOffsetTable]. // src: reasoned name

extern "C" { extern int ArchiveManager_iRetainFilenameOffsetTable; }

int ArchiveManager_QRetainFilenameOffsetTable(void)
{
    return ArchiveManager_iRetainFilenameOffsetTable;
}
}   // namespace ns_ArchiveManager_QRetainFilenameOffsetTable

// @f4 0x141b60720  bssystem/Archive.h:242
namespace ns_Archive_QRetainFilenameStringTable {
extern int ArchiveManager_iRetainFilenameStringTable;
// src: PC_PDB_2019 0x141b60720
class Archive {
    char archiveHeader[0x1cc];
    unsigned flags;
public:
    bool QRetainFilenameStringTable();
};

bool Archive::QRetainFilenameStringTable()
{
    const int policy = ArchiveManager_iRetainFilenameStringTable;
    bool result;
    if (policy == 1) result = (static_cast<unsigned char>(flags >> 4) & 1) != 0; else result = policy != 0;
    return result;
}
}   // namespace ns_Archive_QRetainFilenameStringTable

// @f4 0x141b60740  bssystem/Archive.h:145
// mov eax, dword ptr [rip -> ArchiveManager_iRetainFilenameStringTable]. // src: reasoned name

extern "C" { extern int ArchiveManager_iRetainFilenameStringTable; }

int ArchiveManager_QRetainFilenameStringTable(void)
{
    return ArchiveManager_iRetainFilenameStringTable;
}

// @f4 0x141b60750  bssystem/BSArchive.h:456
namespace ns_BSArchive_QRetainStringsDuringStartup {
struct BSArchive
{
    uint32_t BSArchive_QRetainStringsDuringStartup() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 7; // 0x0C
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t BSArchive::BSArchive_QRetainStringsDuringStartup() const
{
    return flag;
}
}   // namespace ns_BSArchive_QRetainStringsDuringStartup

// @f4 0x141b60760  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_Archive_Release {
// src: reasoned; an embedded reference-counted part (vtable, then the count)
class NiRefObject {
public:
    virtual void Slot00();
    virtual void Release();
    volatile long refCount;  // 08
};

struct Archive {
    char unk000[0x1b0];
    NiRefObject part;  // 1b0
};

// src: reasoned; drops a reference from the object part and releases it at zero. Name unknown.
void NiPointer_Archive_Release(void* unused, Archive* apObject)
{
    if (apObject) {
        NiRefObject* part = &apObject->part;
        if (_InterlockedDecrement(&part->refCount) == 0) {
            part->Release();
        }
    }
}
}   // namespace ns_NiPointer_Archive_Release

// @f4 0x141b60780  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Remove {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;   // 0x08
};

// A scene object whose reference-counted base lives at +0x1B0.
class RefSceneObject;

// Counted pointer element (no destructor; released by hand).
struct ObjectPointer {
    RefSceneObject* object;

    void Release()
    {
        if (object) {
            NiRefObject* ref = reinterpret_cast<NiRefObject*>(reinterpret_cast<uint8_t*>(object) + 0x1B0);
            long count = _InterlockedDecrement(&ref->refCount);
            if (count == 0)
                ref->DeleteThis();
        }
    }
};

struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);
};

// Releases count elements starting at index and closes the gap.
void ObjectArray::BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size) {
        ObjectPointer* items = static_cast<ObjectPointer*>(data);
        if (items) {
            uint32_t total = size;
            for (uint32_t i = 0; i < total; ++i) {
                items->Release();
                ++items;
            }
            size = 0;
        }
    } else {
        ObjectPointer* item = static_cast<ObjectPointer*>(data) + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; ++i) {
            item->Release();
            ++item;
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(ObjectPointer));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Remove

// @f4 0x141b60a00  bssystem/BSArchive.h:126
namespace ns_BSHash_WildCardCompare {
struct BSHash
{
    uint8_t cLast;
    uint8_t cLast2;
    uint8_t cLength;           // byte 2
    uint8_t cFirst;              // type in low 7 bits
    uint32_t iCRC;          // +4

    uint8_t Priority() const
    {
        uint8_t key = ((cFirst >> 5) & 4) + ((cLast >> 6) & 2) + (cLast2 >> 7);
        return key;
    }
    int BSHash_WildCardCompare(const BSHash* other) const;
};

int BSHash::BSHash_WildCardCompare(const BSHash* arHash) const
{
    if ((cFirst & 0x7f) == 0x2a)
        return Priority() != arHash->Priority();
    if (iCRC < arHash->iCRC)
        return -1;
    if (iCRC > arHash->iCRC)
        return 1;
    if (cLength != arHash->cLength)
        return 1;
    return Priority() != arHash->Priority();
}
}   // namespace ns_BSHash_WildCardCompare

// @f4 0x141b60ac0  bscore/BSTArray.inl:286
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}

// @f4 0x141b60ae0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x142aee360  bssystem/Archive.cpp:242
namespace ns_init_ArchiveManager_spLastArchive {
void atexit_ArchiveManager_spLastArchive();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ArchiveManager_spLastArchive()
{
    atexit_atonexit(atexit_ArchiveManager_spLastArchive);
}
}   // namespace ns_init_ArchiveManager_spLastArchive

// @f4 0x142aee370  bssystem/Archive.cpp:243
void atexit_ArchiveManager_spMasterArchives();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ArchiveManager_spMasterArchives()
{
    atexit_atonexit(atexit_ArchiveManager_spMasterArchives);
}

// @f4 0x142bfde70
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace ns_atexit_ArchiveManager_spLastArchive {
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

// The part of the object in front of its reference count.
class ResourcePart
{
public:
    virtual ~ResourcePart();

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    uint64_t unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100;
    uint64_t unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140;
    uint64_t unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180;
    uint64_t unk188, unk190, unk198, unk1A0, unk1A8;
};
class CountedResource : public ResourcePart, public NiRefObject
{
};
extern NiPointer<CountedResource> ArchiveManager_spLastArchive;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void atexit_ArchiveManager_spLastArchive()
{
    ArchiveManager_spLastArchive.~NiPointer<CountedResource>();
}
}   // namespace ns_atexit_ArchiveManager_spLastArchive
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")

// @f4 0x142bfdea0
namespace ns_atexit_ArchiveManager_spMasterArchives {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// The part of the element type that lies before its reference count: its own vtable and 0x1a8 bytes of fields not
// read here.
class OwnerHead
{
public:
	virtual ~OwnerHead();

	uint64_t unk008, unk010, unk018, unk020, unk028, unk030;  // 008-037
	uint64_t unk038, unk040, unk048, unk050, unk058, unk060;  // 038-067
	uint64_t unk068, unk070, unk078, unk080, unk088, unk090;  // 068-097
	uint64_t unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0;  // 098-0C7
	uint64_t unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0;  // 0C8-0F7
	uint64_t unk0F8, unk100, unk108, unk110, unk118, unk120;  // 0F8-127
	uint64_t unk128, unk130, unk138, unk140, unk148, unk150;  // 128-157
	uint64_t unk158, unk160, unk168, unk170, unk178, unk180;  // 158-187
	uint64_t unk188, unk190, unk198, unk1A0, unk1A8;  // 188-1AF
};

// The element type: the reference-counted base sits at +0x1b0, after OwnerHead.
class Owner : public OwnerHead, public NiRefObject
{
};

// A static array of 18 reference-counted pointers to Owner; atexit_ArchiveManager_spMasterArchives is its atexit destructor.
extern NiPointer<Owner> ArchiveManager_spMasterArchives[18];

void atexit_ArchiveManager_spMasterArchives()
{
	NiPointer<Owner>* element = ArchiveManager_spMasterArchives + 18;
	for (int count = 17; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_ArchiveManager_spMasterArchives
