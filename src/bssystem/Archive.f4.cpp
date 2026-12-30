// Functions of bssystem/Archive in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdio.h>
#include <string.h>
#include <io.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include "BSTArray_inst.h"
#include <windows.h>
#include <stdlib.h>
#include <new>
#include "shared/BSTIteratorBase.h"
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/NiBinaryStream.h"
#include "types/BSHash.h"
#include "types/BSFileEntry.h"
#include "types/BSDirectoryEntry.h"
#include "types/BSArchiveHeader.h"
#include "types/BSArchive.h"
#include "types/internal_state.h"
#include "types/z_stream_s.h"
#include "enums/ARCHIVE_TYPE.h"

// @f4 0x141b5a370  bssystem/Archive.cpp:398
namespace ns_ArchiveManager_OpenMasterArchives {
// src: PC_PDB_2019 0x141b5a370

// src: strings in the executable ("%sPlugins.txt", ".bsa", "Data\").
// Sorts the archive extension list, then opens the archive that goes with
// every plugin named in Plugins.txt and hands it to the archive slots its
// flags ask for.

extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

class NiRefObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    long m_uiRefCount;               // +0x08
};

struct ArchiveName
{
    char text[8];
};

class Archive
{
public:
    uint64_t unk000[2];
    uint64_t dataSize;           // +0x10
    uint64_t unk018[51];
    NiRefObject refs;        // +0x1b0

    void IncRefCount() { _InterlockedIncrement(&refs.m_uiRefCount); }
    uint32_t DecRefCount()
    {
        NiRefObject* prefs = &refs;
        uint32_t count = _InterlockedDecrement(&prefs->m_uiRefCount);
        if (count == 0)
            prefs->DeleteThis();
        return count;
    }
    uint64_t unk1c0[4];
    uint16_t slotFlags;          // +0x1e0
};


bool     BSFile_ChangeBufferSize(Archive* archive, uint64_t size);

static inline void ReserveArchive(Archive* archive, uint32_t size)
{
    if (size > archive->dataSize)
        BSFile_ChangeBufferSize(archive, size);
}

extern bool ArchiveManager_bUseArchives;
extern ArchiveName ArchiveManager_ArchiveTypeExtensionsMap[29];
extern uint32_t MasterArchiveBufferSize[9];
extern NiPointer<Archive> ArchiveManager_spMasterArchives[9];
extern const char* ArchiveManager_sArchiveInvalidationFile;
extern const char* ArchiveManager_sMasterArchiveList;
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern "C" const char str_empty[];
extern "C" const char str_r[];
extern "C" const char str_empty_24[];
extern "C" const char str_empty_14[];

void     MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);
int      FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

class ArchiveManager
{
public:
    static bool OpenMasterArchives();
    static Archive* OpenArchive(const char* apName, uint16_t auiFlags, bool abLoadNow);
    static void LoadInvalidationFile(const char* apFileName);
};

bool ArchiveManager::OpenMasterArchives()
{
    bool bResult = true;
    if (ArchiveManager_bUseArchives) {
        LoadInvalidationFile(ArchiveManager_sArchiveInvalidationFile);
        for (uint32_t i = 0; i < 28; ++i) {
            uint32_t best = i;
            for (uint32_t j = i + 1; j < 29; ++j) {
                if (_stricmp(ArchiveManager_ArchiveTypeExtensionsMap[j].text, ArchiveManager_ArchiveTypeExtensionsMap[best].text) < 0)
                    best = j;
            }
            if (i != best) {
                ArchiveName name = ArchiveManager_ArchiveTypeExtensionsMap[i];
                ArchiveManager_ArchiveTypeExtensionsMap[i] = ArchiveManager_ArchiveTypeExtensionsMap[best];
                ArchiveManager_ArchiveTypeExtensionsMap[best] = name;
            }
        }
        GetTickCount64();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        char* list = (char*)MemoryManager_Instance_cbuffer.Allocate(0x8000, 0, false);
        strcpy_s(list, 0x8000, ArchiveManager_sMasterArchiveList);
        char pPluginsTxtPath[0x104];
        FormatTextBuffer(pPluginsTxtPath, 0x104, "%sPlugins.txt", str_empty);
        FILE* pPlugins = 0;
        fopen_s(&pPlugins, pPluginsTxtPath, str_r);
        if (pPlugins && !feof(pPlugins)) {
            do {
                char pPlugName[0x104];
                fgets(pPlugName, 0x104, pPlugins);
                char first = pPlugName[0];
                if (first != 0 && first != '\n' && first != '#') {
                    char* ext = strstr(pPlugName, ".esp");
                    if (!ext)
                        ext = strstr(pPlugName, ".esl");
                    if (!ext)
                        ext = strstr(pPlugName, ".esm");
                    if (ext) {
                        strcpy_s(ext, pPlugName + sizeof(pPlugName) - ext, ".bsa");
                        char pPlugArchivePath[0x104];
                        strcpy_s(pPlugArchivePath, 0x104, "Data\\");
                        strcat_s(pPlugArchivePath, 0x104, pPlugName);
                        if (_access(pPlugArchivePath, 0) != -1) {
                            if (list[strlen(list) - 2] == '\n')
                                list[strlen(list) - 2] = 0;
                            strcat_s(list, 0x104, str_empty_24);
                            strcat_s(list, 0x104, pPlugName);
                        }
                    }
                }
            } while (!feof(pPlugins));
        }
        char* start = list;
        char* pstring = list;
        strtok_s(list, str_empty_14, &list);
        while (*pstring) {
            while (*pstring == ' ' || (uint8_t)(*pstring - 9) <= 1)
                ++pstring;
            NiPointer<Archive> sparchive = OpenArchive(pstring, 0, false);
            if (sparchive) {
                for (uint32_t i = 0; i < 9; ++i) {
                    if (sparchive->slotFlags & (uint16_t)(1 << i)) {
                        if (!ArchiveManager_spMasterArchives[i]) {
                            ArchiveManager_spMasterArchives[i] = sparchive;
                            ReserveArchive(sparchive, MasterArchiveBufferSize[i]);
                        }
                    }
                }
            } else {
                bResult = false;
            }
            pstring = list;
            strtok_s(list, str_empty_14, &list);
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(start, false);
        GetTickCount64();
    }
    return bResult;
}
}   // namespace ns_ArchiveManager_OpenMasterArchives

// @f4 0x141b5a970  bssystem/Archive.cpp:591
namespace ns_ArchiveManager_GetArchive {
// src: PC_PDB_2019 (sizes); only the file name is read here
struct BSCriticalSection
{
    uint8_t data[40];
};

class BSFile {
public:
    virtual ~BSFile();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint32_t iAuxBufferMaxIndex;
    char cFileName[260];
    uint64_t unk170, unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8;
};


class Archive : public BSFile, public NiRefObject {
public:
    uint64_t ArchiveFileTime;
    uint64_t uiFileNameArrayOffset;
    uint64_t uiLastDirectoryIndex;
    uint64_t uiLastFileIndex;
    BSCriticalSection ArchiveCriticalSection;
    unsigned char cArchiveFlags;
    char* pDirectoryStringArray;
    uint64_t* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    uint64_t** pFileNameStringOffsets;
};


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

extern BSTArray<NiPointer<Archive> >* ArchiveManager_pArchiveList;   // the loaded archives

class ArchiveManager {
public:
    static Archive* GetArchive(const char* apArchiveName);
};

// src: PC_PDB_2019 0x141b5a970
Archive* ArchiveManager::GetArchive(const char* apArchiveName)
{
    Archive* pResult = 0;
    if (ArchiveManager_pArchiveList)
    {
        for (BSTArray<NiPointer<Archive> >::iterator it = ArchiveManager_pArchiveList->begin(), itEnd = ArchiveManager_pArchiveList->end(); it != itEnd; ++it)
        {
            NiPointer<Archive> spArchive = *it;
            if (spArchive && !_stricmp(spArchive->cFileName, apArchiveName))
            {
                pResult = spArchive;
                break;
            }
        }
    }
    return pResult;
}
}   // namespace ns_ArchiveManager_GetArchive

// @f4 0x141b5aea0  bssystem/Archive.cpp:814
namespace ns_ArchiveManager_GetFile {
enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class ArchiveFile;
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
  char archiveHeader[0x20];
  unsigned short types;
};
extern char const *ArchiveManager_TrimFileName(char const *apFileName);
extern ARCHIVE_TYPE ArchiveManager_GetArchiveTypeFromFileExtension(char const *apExtension);
extern void BSHash_MakeDirAndFile(char const *apString, BSHash &arDirHash,
                          BSHash &arFileHash);
extern bool Archive_FindDirectory(Archive *self, BSHash &arDirectoryHash,
                          unsigned __int64 &aruiDirectoryIndex,
                          char const *apFileName);
extern bool Archive_FindFileInDirectory(Archive *self, unsigned __int64 auiDirectoryIndex,
                          BSHash &arFileNameHash,
                          unsigned __int64 &aruiFileIndex,
                          char const *apFileName,
                          bool abSkipSecondaryArchiveCheck);
extern ArchiveFile *Archive_GetFile(Archive *self,
                                  unsigned __int64 auiDirectoryIndex,
                                  unsigned __int64 auiFileIndex,
                                  unsigned __int64 auiBufferSize,
                                  char const *apFileName);

struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(Archive *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->ref.m_uiRefCount);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
  ArchivePtr &operator=(Archive *p) {
    if (ptr != p) {
      Archive *old = ptr;
      if (p)
        _InterlockedIncrement(&p->ref.m_uiRefCount);
      ptr = p;
      if (old)
        old->ref.DecRefCount();
    }
    return *this;
  }
};
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  Archive **ptr;
  ArchiveIterator(Archive **p) : ptr(p) {}
  Archive *&operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(Archive **o) const { return ptr != o; }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    if (!size)
      return ArchiveIterator(0);
    return ArchiveIterator(static_cast<Archive **>(data));
  }
  Archive **end() const {
    if (!size)
      return 0;
    return static_cast<Archive **>(data) + size;
  }
};
extern ArchivePtr ArchiveManager_spLastArchive;
extern ArchiveArray *ArchiveManager_pArchiveList;

class ArchiveManager {
public:
  static ArchiveFile *GetFile(const char *apFileName, unsigned aiBufferSize,
                              ARCHIVE_TYPE aeArchiveType);
};

// src: PC_PDB_2019 0x141b5aea0
ArchiveFile *ArchiveManager::GetFile(const char *apFileName,
                                     unsigned aiBufferSize,
                                     ARCHIVE_TYPE aeArchiveType) {
  ArchiveFile *file = 0;
  unsigned __int64 uidirectoryIndex = 0;
  unsigned __int64 uifileIndex = 0;
  apFileName = ArchiveManager_TrimFileName(apFileName);
  if (aeArchiveType == ARCHIVE_ALL)
    aeArchiveType = ArchiveManager_GetArchiveTypeFromFileExtension(apFileName + strlen(apFileName) - 3);
  BSHash directoryHash, filenameHash;
  BSHash_MakeDirAndFile(apFileName, directoryHash, filenameHash);
  Archive *cachedArchive = ArchiveManager_spLastArchive.ptr;
  if (cachedArchive)
    _InterlockedIncrement(&cachedArchive->ref.m_uiRefCount);
  unsigned __int64 dirIndex;
  if (cachedArchive &&
      (cachedArchive->types & static_cast<unsigned short>(aeArchiveType)) &&
      Archive_FindDirectory(cachedArchive, directoryHash, uidirectoryIndex, apFileName) &&
      (dirIndex = uidirectoryIndex,
       Archive_FindFileInDirectory(cachedArchive, dirIndex, filenameHash, uifileIndex,
                     apFileName, false))) {
    file = Archive_GetFile(cachedArchive, dirIndex, uifileIndex, aiBufferSize,
                         apFileName);
  } else if (ArchiveManager_pArchiveList) {
    ArchiveArray *list = ArchiveManager_pArchiveList;
    ArchiveIterator it = list->begin();
    Archive **end = list->end();
    for (; it != end; ++it) {
      ArchivePtr archive(*it);
      if (archive.ptr && archive.ptr != cachedArchive &&
          (archive.ptr->types & static_cast<unsigned short>(aeArchiveType)) &&
          Archive_FindDirectory(archive.ptr, directoryHash, uidirectoryIndex,
                        apFileName) &&
          Archive_FindFileInDirectory(archive.ptr, uidirectoryIndex, filenameHash,
                        uifileIndex, apFileName, false)) {
        ArchiveManager_spLastArchive = archive.ptr;
        file = Archive_GetFile(archive.ptr, uidirectoryIndex, uifileIndex,
                             aiBufferSize, apFileName);
        if (file)
          break;
      }
    }
  }
  if (cachedArchive)
    cachedArchive->ref.DecRefCount();
  return file;
}
}   // namespace ns_ArchiveManager_GetFile

// @f4 0x141b5b130  bssystem/Archive.cpp:865
namespace ns_ArchiveManager_GetArchiveForFile {
enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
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
  char archiveHeader[0x20];
  unsigned short types;
};
extern char const *ArchiveManager_TrimFileName(char const *apFileName);
extern ARCHIVE_TYPE ArchiveManager_GetArchiveTypeFromFileExtension(char const *apExtension);
extern void BSHash_MakeDirAndFile(char const *apString, BSHash &arDirHash,
                          BSHash &arFileHash);
extern bool Archive_FindDirectory(Archive *self, BSHash &arDirectoryHash,
                          unsigned __int64 &aruiDirectoryIndex,
                          char const *apFileName);
extern bool Archive_FindFileInDirectory(Archive *self, unsigned __int64 auiDirectoryIndex,
                          BSHash &arFileNameHash,
                          unsigned __int64 &aruiFileIndex,
                          char const *apFileName,
                          bool abSkipSecondaryArchiveCheck);
struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(Archive *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->ref.m_uiRefCount);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
  ArchivePtr &operator=(Archive *p) {
    if (ptr != p) {
      Archive *old = ptr;
      if (p)
        _InterlockedIncrement(&p->ref.m_uiRefCount);
      ptr = p;
      if (old)
        old->ref.DecRefCount();
    }
    return *this;
  }
};
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  Archive **ptr;
  ArchiveIterator(Archive **p) : ptr(p) {}
  Archive *&operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(Archive **o) const { return ptr != o; }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    Archive **p = 0;
    if (size)
      p = static_cast<Archive **>(data);
    return ArchiveIterator(p);
  }
  Archive **end() const {
    if (!size)
      return 0;
    return static_cast<Archive **>(data) + size;
  }
};
extern ArchivePtr ArchiveManager_spLastArchive;
extern ArchiveArray *ArchiveManager_pArchiveList;

class ArchiveManager {
public:
  static Archive *GetArchiveForFile(const char *apFileName,
                                    ARCHIVE_TYPE aeArchiveType);
};

// src: PC_PDB_2019 0x141b5b130
Archive *ArchiveManager::GetArchiveForFile(const char *apFileName,
                                           ARCHIVE_TYPE aeArchiveType) {
  Archive *result = 0;
  if (ArchiveManager_pArchiveList) {
  unsigned __int64 uidirectoryIndex;
  unsigned __int64 uifileIndex;
  apFileName = ArchiveManager_TrimFileName(apFileName);
  if (aeArchiveType == ARCHIVE_ALL)
    {
      const char *ext = apFileName + strlen(apFileName) - 3;
      aeArchiveType = ArchiveManager_GetArchiveTypeFromFileExtension(ext);
    }
  BSHash directoryHash, filenameHash;
  BSHash_MakeDirAndFile(apFileName, directoryHash, filenameHash);
  Archive *cachedArchive = ArchiveManager_spLastArchive.ptr;
  if (cachedArchive)
    _InterlockedIncrement(&cachedArchive->ref.m_uiRefCount);
  if (cachedArchive &&
      (cachedArchive->types & static_cast<unsigned short>(aeArchiveType)) &&
      Archive_FindDirectory(cachedArchive, directoryHash, uidirectoryIndex, apFileName) &&
      Archive_FindFileInDirectory(cachedArchive, uidirectoryIndex, filenameHash, uifileIndex,
                     apFileName, false)) {
    result = cachedArchive;
  } else {
    ArchiveArray *list = ArchiveManager_pArchiveList;
    ArchiveIterator it = list->begin();
    Archive **end = list->end();
    for (; it != end; ++it) {
      ArchivePtr archive(*it);
      if (archive.ptr && archive.ptr != cachedArchive &&
          (archive.ptr->types & static_cast<unsigned short>(aeArchiveType)) &&
          Archive_FindDirectory(archive.ptr, directoryHash, uidirectoryIndex,
                        apFileName) &&
          Archive_FindFileInDirectory(archive.ptr, uidirectoryIndex, filenameHash,
                        uifileIndex, apFileName, false)) {
        ArchiveManager_spLastArchive = archive.ptr;
        result = archive.ptr;
        break;
      }
    }
  }
  if (cachedArchive)
    cachedArchive->ref.DecRefCount();
  }
  return result;
}
}   // namespace ns_ArchiveManager_GetArchiveForFile

// @f4 0x141b5b6a0  bssystem/Archive.cpp:1025
namespace ns_ArchiveManager_AddToFileList {
enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class BSHash {
public:
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
  static void MakeDirAndFile(char const *apString, BSHash &arDirHash,
                             BSHash &arFileHash);
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0)
      DeleteThis();
  }
};
class Archive {
public:
  char streamState[0x1b0];
  NiRefObject ref;
  char archiveHeader[0x20];
  unsigned short types;
};
struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(const ArchivePtr &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->ref.m_uiRefCount);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
  Archive *operator->() const { return ptr; }
  operator Archive *() const { return ptr; }
};
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  ArchivePtr *ptr;
  ArchiveIterator(ArchivePtr *p) : ptr(p) {}
  ArchivePtr &operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const ArchiveIterator &o) const { return ptr != o.ptr; }
};
struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    ArchivePtr *p = 0;
    if (size)
      p = static_cast<ArchivePtr *>(data);
    return ArchiveIterator(p);
  }
  ArchiveIterator end() const {
    ArchivePtr *p;
    if (!size)
      p = 0;
    else
      p = static_cast<ArchivePtr *>(data) + size;
    return ArchiveIterator(p);
  }
};
extern ArchiveArray *ArchiveManager_pArchiveList;

class ArchiveManager {
public:
  static void AddToFileList(BSSimpleList<char const *> *apFileNameList,
                            char const *apSearchName,
                            char const *apBaseFilename,
                            ARCHIVE_TYPE aeArchiveType);
  static char const *TrimFileName(char const *apFileName);
  static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(char const *apExtension);
  static BSHash **AddArchiveToFileList(Archive *apArchive, unsigned aiNumFiles,
                                       BSHash **apHashArray,
                                       BSHash &arDirectoryHash,
                                       BSHash &arSearchHash,
                                       BSSimpleList<char const *> *apFileNameList,
                                       char const *apBaseFilename);
};

static inline void Free(void *p) {
  MemoryManager::Instance().Deallocate(p, false);
}

// src: PC_PDB_2019 0x141b5b6a0
void ArchiveManager::AddToFileList(BSSimpleList<char const *> *apFileNameList,
                                   char const *apSearchName,
                                   char const *apBaseFilename,
                                   ARCHIVE_TYPE aeArchiveType) {
  if (ArchiveManager_pArchiveList) {
    char const *pbaseFileName = TrimFileName(apSearchName);
    char path[260];
    strcpy_s(path, 260, apBaseFilename);
    char *slash = strrchr(path, '\\');
    if (slash)
      slash[1] = 0;
    if (aeArchiveType == ARCHIVE_ALL)
      aeArchiveType = GetArchiveTypeFromFileExtension(
          pbaseFileName + strlen(pbaseFileName) - 3);
    BSHash **hashArray = 0;
    BSHash directoryHash, searchHash;
    BSHash::MakeDirAndFile(pbaseFileName, directoryHash, searchHash);
    unsigned count = 0;
    for (BSSimpleList<char const *> *n = apFileNameList; n; n = n->m_pkNext)
      if (n->m_item)
        ++count;
    for (ArchivePtr archive : *ArchiveManager_pArchiveList) {
      if (archive &&
          (archive->types & static_cast<unsigned short>(aeArchiveType))) {
        hashArray =
            AddArchiveToFileList(archive, count, hashArray, directoryHash,
                                 searchHash, apFileNameList, path);
        if (hashArray)
          break;
      }
    }
    if (hashArray) {
      for (unsigned i = 0; i < count; ++i)
        Free(hashArray[i]);
      Free(hashArray);
    }
  }
}
}   // namespace ns_ArchiveManager_AddToFileList

// @f4 0x141b5bc50  bssystem/Archive.cpp:1239
namespace ns_ArchiveManager_GetRandomFileNameForDirectory {
class _RTL_CRITICAL_SECTION_DEBUG;
struct BSCriticalSection {
  _RTL_CRITICAL_SECTION_DEBUG* CriticalSection_DebugInfo;
  long lockCount, recursionCount;
  void *owningThread, *CriticalSection_LockSemaphore;
  size_t CriticalSection_SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(BSCriticalSection *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(BSCriticalSection *);

enum ARCHIVE_TYPE { ARCHIVE_ALL = 0xffff };
class BSHash {
public:
  enum HASHPROCESS { DIRECTORY = 1 };
  BSHash(const char*, HASHPROCESS);
  unsigned char cLast, cLast2, cLength, cFirst;
  unsigned iCRC;
};


// The file base precedes the reference-counted subobject at offset 0x1b0.
class BSFile {
public:
  virtual ~BSFile();
  char streamState[0x1a8];
};
class Archive : public BSFile, public NiRefObject, public BSArchive {
public:
  __int64 ArchiveFileTime;
  size_t uiFileNameArrayOffset, uiLastDirectoryIndex, uiLastFileIndex;
  BSCriticalSection ArchiveCriticalSection;
  unsigned char cArchiveFlags;
  bool FindDirectory(BSHash &, size_t &, const char *);
  char *GetFileString(size_t, size_t);
};

template <> class NiPointer<Archive> {
public:
  Archive *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(Archive *p) {
    if (m_pObject != p) {
      Archive *old = m_pObject;
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  Archive *operator->() const { return m_pObject; }
  operator Archive *() const { return m_pObject; }
};

typedef NiPointer<Archive> ArchivePtr;
class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};
struct ArchiveIterator : ArchiveIteratorBase {
  ArchivePtr *ptr;
  ArchiveIterator(ArchivePtr *p) : ptr(p) {}
  ArchivePtr &operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const ArchiveIterator &o) const { return ptr != o.ptr; }
};
struct ArchiveArray : BSTArray<ArchivePtr, BSTArrayHeapAllocator> {
  ArchiveIterator begin() const {
    ArchivePtr *p = 0;
    if (size)
      p = static_cast<ArchivePtr *>(data);
    return ArchiveIterator(p);
  }
  ArchiveIterator end() const {
    ArchivePtr *p;
    if (!size)
      p = 0;
    else
      p = static_cast<ArchivePtr *>(data) + size;
    return ArchiveIterator(p);
  }
};
extern ArchivePtr ArchiveManager_spLastArchive;
extern ArchiveArray *ArchiveManager_pArchiveList;
namespace BSRandom { unsigned UnsignedInt(unsigned aMax); }
class ArchiveManager {
public:
  static const char *TrimFileName(const char *apFileName);
  static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(const char *apExtension);
  static bool GetRandomFileNameForDirectory(const char *apDirectory, char *apFileName,
                                            ARCHIVE_TYPE aeArchiveType);
};
// src: PC_PDB_2019 0x141b5bc50
bool ArchiveManager::GetRandomFileNameForDirectory(
    const char *apDirectory, char *apFileName, ARCHIVE_TYPE aeArchiveType) {
  bool result = false;
  BSDirectoryEntry *directory = 0;
  size_t uidirectoryIndex = 0;
  apDirectory = TrimFileName(apDirectory);
  if (aeArchiveType == ARCHIVE_ALL && apDirectory[strlen(apDirectory) - 1] != '\\')
    aeArchiveType = GetArchiveTypeFromFileExtension(apDirectory + strlen(apDirectory) - 3);

  BSHash directoryHash(apDirectory, BSHash::DIRECTORY);
  ArchivePtr found;
  Archive *cached = ArchiveManager_spLastArchive;
  if (cached)
    cached->IncRefCount();
  if (cached && (cached->usArchiveType & static_cast<unsigned short>(aeArchiveType)) &&
      cached->FindDirectory(directoryHash, uidirectoryIndex, 0)) {
    found = cached;
    directory = &found->pDirectories[uidirectoryIndex];
  }

  if (!found) {
    for (const ArchivePtr &entry : *ArchiveManager_pArchiveList) {
      Archive *archive = entry;
      if (!archive)
        continue;
      archive->IncRefCount();
      if (archive != cached &&
          (archive->usArchiveType & static_cast<unsigned short>(aeArchiveType)) &&
          archive->FindDirectory(directoryHash, uidirectoryIndex, 0)) {
        ArchiveManager_spLastArchive = archive;
        found = archive;
        directory = &found->pDirectories[uidirectoryIndex];
        if (directory) {
          archive->DecRefCount();
          break;
        }
      }
      archive->DecRefCount();
    }
  }

  if (found && directory && directory->uiFiles) {
    bool useCriticalSection = true;
    if (found->cArchiveFlags & 0x20)
      useCriticalSection = false;
    if (useCriticalSection)
      EnterCriticalSection(&found->ArchiveCriticalSection);
    unsigned index = BSRandom::UnsignedInt(directory->uiFiles);
    const char *name = found->GetFileString(uidirectoryIndex, index);
    strcpy_s(apFileName, 260, apDirectory);
    char *slash = strrchr(apFileName, '\\');
    // The missing separator path skips both the copy and the unlock.
    if (slash) {
      strcpy_s(slash + 1, 259 - (slash - apFileName), name);
      if (useCriticalSection)
        LeaveCriticalSection(&found->ArchiveCriticalSection);
      result = true;
    }
  }

  if (cached)
    cached->DecRefCount();
  return result;
}
}   // namespace ns_ArchiveManager_GetRandomFileNameForDirectory

// @f4 0x141b5bfa0  bssystem/Archive.cpp:1317
namespace ns_ArchiveManager_GetFileNameForSmallestFileInDirectory {
// ArchiveManager::GetFileNameForSmallestFileInDirectory
// src: PC_PDB_2019 0x141b5bfa0

class Archive;
class BSDirectoryEntry;



// src: PC_PDB_2019 (the array over the shared BSTArray.h base types: begin, end)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

enum ARCHIVE_TYPE
{
};

// src: PC_PDB_2019 (member layout)
class BSHash
{
public:
    enum HASHPROCESS
    {
    };

    BSHash(const char* apString, HASHPROCESS aeProcess);

    unsigned char cLast;
    unsigned char cLast2;
    unsigned char cLength;
    unsigned char cFirst;
    unsigned int iCRC;
};

// src: PC_PDB_2019 (the archive and file classes): only the members this function reads, at the offsets the
// class layouts give.
class BSFileEntry : public BSHash
{
public:
    unsigned int iSize;
    unsigned int iOffset;
};

class BSDirectoryEntry : public BSHash
{
public:
    unsigned int iFiles;
    unsigned int unknown00c;
    BSFileEntry* pFiles;
};

class BSFile
{
public:
    virtual ~BSFile();

    unsigned char unknown008[0x1a8];
};

class BSCriticalSection
{
public:
    CRITICAL_SECTION CriticalSection;
};


class BSArchive : public BSArchiveHeader
{
public:
    BSDirectoryEntry* pDirectories;
};

class Archive : public BSFile, public NiRefObject, public BSArchive
{
public:
    bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& auiDirectoryIndex, const char* apDirectoryName);
    char* GetFileString(unsigned __int64 auiDirectoryIndex, unsigned __int64 auiFileIndex);

    __int64 ArchiveFileTime;
    unsigned __int64 uiFileNameArrayOffset;
    unsigned __int64 uiLastDirectoryIndex;
    unsigned __int64 uiLastFileIndex;
    BSCriticalSection ArchiveCriticalSection;
    unsigned char cArchiveFlags;
    unsigned char unknown239[7];
    char* pDirectoryStringArray;
    unsigned __int64* pDirectoryStringOffsets;
    char* pFileNameStringArray;
    unsigned __int64** pFileNameStringOffsets;
};

class ArchiveManager
{
public:
    static const char* TrimFileName(const char* apFileName);
    static ARCHIVE_TYPE GetArchiveTypeFromFileExtension(const char* apExtension);
    static bool GetFileNameForSmallestFileInDirectory(const char* apDirectory, char* apFileName, ARCHIVE_TYPE aeArchiveType);
};

extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* ArchiveManager_pArchiveList;   // ArchiveManager::pArchiveList (src: PC_PDB_2019)
extern NiPointer<Archive> ArchiveManager_spLastArchive;   // ArchiveManager::spLastArchive (src: PC_PDB_2019)

// src: PC_PDB_2019 0x141b5bfa0
bool ArchiveManager::GetFileNameForSmallestFileInDirectory(const char* apDirectory, char* apFileName, ARCHIVE_TYPE aeArchiveType)
{
    unsigned __int64 uidirectoryIndex = 0;
    bool bResult = false;
    const char* pDirectoryName = TrimFileName(apDirectory);
    if (aeArchiveType == ARCHIVE_TYPE_ALL && pDirectoryName[strlen(pDirectoryName) - 1] != '\\')
        aeArchiveType = GetArchiveTypeFromFileExtension(pDirectoryName + strlen(pDirectoryName) - 3);

    BSHash directoryHash(pDirectoryName, static_cast<BSHash::HASHPROCESS>(1));
    BSDirectoryEntry* pDirectory = 0;   // Q14: declared before spArchive (the game zeroes it first; the other order swaps the two stores)
    NiPointer<Archive> spArchive;
    NiPointer<Archive> spLastArchive = ArchiveManager_spLastArchive;
    if (spLastArchive && (spLastArchive->usArchiveType & static_cast<unsigned short>(aeArchiveType)) && spLastArchive->FindDirectory(directoryHash, uidirectoryIndex, 0))
    {
        spArchive = spLastArchive;
        pDirectory = &spArchive->pDirectories[uidirectoryIndex];
    }
    if (!spArchive)
    {
        for (NiPointer<Archive> spCurrent : *ArchiveManager_pArchiveList)
        {
            if (spCurrent && spCurrent != spLastArchive && (spCurrent->usArchiveType & static_cast<unsigned short>(aeArchiveType)) && spCurrent->FindDirectory(directoryHash, uidirectoryIndex, 0))
            {
                ArchiveManager_spLastArchive = spCurrent;
                spArchive = spCurrent;
                pDirectory = &spArchive->pDirectories[uidirectoryIndex];
                if (pDirectory)
                    break;
            }
        }
    }

    if (spArchive && pDirectory && pDirectory->iFiles)
    {
        bool bLocked = true;
        if (spArchive->cArchiveFlags & 0x20)
            bLocked = false;
        else
            EnterCriticalSection(&spArchive->ArchiveCriticalSection.CriticalSection);

        unsigned int uiSmallestSize = 0xffffffff;
        unsigned int uiSmallestIndex = 0;
        for (unsigned int i = 0; i < pDirectory->iFiles; ++i)
        {
            unsigned int uiSize = pDirectory->pFiles[i].iSize & 0x3fffffff;
            if (uiSize < uiSmallestSize)
            {
                uiSmallestSize = uiSize;
                uiSmallestIndex = i;
            }
        }

        char* pFileString = spArchive->GetFileString(uidirectoryIndex, uiSmallestIndex);
        strcpy_s(apFileName, 260, pDirectoryName);
        char* pSlash = strrchr(apFileName, '\\');
        if (pSlash)
        {
            strcpy_s(pSlash + 1, 260 - (pSlash + 1 - apFileName), pFileString);
            if (bLocked)
                LeaveCriticalSection(&spArchive->ArchiveCriticalSection.CriticalSection);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_ArchiveManager_GetFileNameForSmallestFileInDirectory

// @f4 0x141b5c310  bssystem/Archive.cpp:1406
namespace ns_ArchiveManager_InvalidateFileInArchives {
typedef unsigned __int64 ArchiveIndex;

class BSHash {
public:
  unsigned __int64 value;
  int compare(const BSHash &other) const {
    if (value < other.value)
      return -1;
    if (value > other.value)
      return 1;
    return 0;
  }
};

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

struct BSFileEntry {
  BSHash name;
  unsigned int iSize;
  unsigned int iOffset;               // +0x0c
  bool alternate() const { return (iOffset >> 31) != 0; }
  bool available(unsigned char flags, bool includeBoth) const {
    return (includeBoth || alternate() == bool((flags >> 3) & 1)) &&
           (iOffset & 0x7fffffff) != 0;
  }
};

struct BSDirectoryEntry {
  BSHash name;
  unsigned int uiFiles;
  BSFileEntry *pFiles;                        // +0x10
};

extern bool ArchiveManager_bCheckRuntimeCollisions;

class Archive {
public:
  char streamState[0x1b0];
  NiRefObject ref;                            // +0x1b0
  char archiveHead[0xc];                     // +0x1c0..+0x1cc
  unsigned int archiveFlags;                 // +0x1cc
  char folderIndex[0x10];                    // +0x1d0..+0x1e0
  unsigned short usArchiveTypes;             // +0x1e0
  BSDirectoryEntry *pDirectories;             // +0x1e8
  char lookupState[0x18];                    // +0x1f0..+0x208
  ArchiveIndex lastFile;                     // +0x208
  char directoryState[0x28];                 // +0x210..+0x238
  unsigned char flags;                       // +0x238

  bool hasNames() const { return ((archiveFlags >> 1) & 1) != 0; }
  bool Archive_CheckInvalidateFile(const BSFileEntry *, const char *) const;
  const char *Archive_GetFileString(ArchiveIndex, ArchiveIndex) const;
};

extern bool Archive_FindDirectory(Archive *self, BSHash &arDirectoryHash, unsigned __int64 &aruiDirectoryIndex, char const *apFileName);

// Same-TU Archive::FindFileInDirectory body (free-function C signature for @f4-second-body) provides
// non-escaping points-at summary for uiFileIndex so Schedule issues pDirectories load before [rsp+0x40].
// @f4-second-body 0x141b5d8a0
bool Archive_FindFileInDirectory(Archive *archive, ArchiveIndex folderIndex,
                   BSHash &name, ArchiveIndex &result,
                   const char *path, bool includeBoth) {
  if (archive->flags & 1)
    return false;
  bool found = false;
  BSDirectoryEntry &folder = archive->pDirectories[folderIndex];
  ArchiveIndex index = archive->lastFile;
  if (index < folder.uiFiles) {
    const BSFileEntry &file = folder.pFiles[index];
    if (file.available(archive->flags, includeBoth) &&
        name.compare(file.name) == 0) {
      if (!archive->Archive_CheckInvalidateFile(&file, path)) {
        result = index;
        found = true;
        // Cache-hit path at 0x141b5d8a0+0x00c3 jumps directly to the shared return block at +0x0200.
        return found;
      }
      return false;
    }
  }
  {
    ArchiveIndex high = folder.uiFiles;
    if (folder.uiFiles) {
      const BSFileEntry *entry;
      ArchiveIndex low = 0, half;
      int order;
      do {
        half = (high - low) / 2;
        index = low + half;
        entry = &folder.pFiles[index];
        order = name.compare(entry->name);
        if (order < 0)
          high = index;
        else if (order > 0)
          low = index;
        else
          break;
      } while (half);
      const BSFileEntry &file = *entry;
      if (!order && file.available(archive->flags, includeBoth) &&
          !archive->Archive_CheckInvalidateFile(&file, path)) {
        result = index;
        found = true;
        archive->lastFile = index;
        if (path && ArchiveManager_bCheckRuntimeCollisions && archive->hasNames()) {
          char baseName[_MAX_PATH];
          _splitpath_s(path, 0, 0, 0, 0, baseName, sizeof(baseName), 0, 0);
          if (_stricmp(archive->Archive_GetFileString(folderIndex, index), baseName))
            found = false;
        }
      }
    }
  }
  return found;
}

struct ArchivePtr {
  Archive *ptr;
  ArchivePtr(Archive *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->ref.m_uiRefCount);
  }
  ~ArchivePtr() {
    if (ptr)
      ptr->ref.DecRefCount();
  }
};

class ArchiveIteratorBase {
public:
  ~ArchiveIteratorBase() {}
};

struct ArchiveIterator : ArchiveIteratorBase {
  Archive **ptr;
  ArchiveIterator(Archive **p) : ptr(p) {}
  Archive *&operator*() const { return *ptr; }
  ArchiveIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(Archive **o) const { return ptr != o; }
};

struct ArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArchiveIterator begin() const {
    Archive **p = 0;
    if (size)
      p = static_cast<Archive **>(data);
    return ArchiveIterator(p);
  }
  Archive **end() const {
    if (!size)
      return 0;
    return static_cast<Archive **>(data) + size;
  }
};

extern ArchiveArray *ArchiveManager_pArchiveList;

class ArchiveManager {
public:
  static void InvalidateFileInArchives(BSHash &arDirectoryHash, BSHash &arFileHash, unsigned int aiArchiveTypes);
};

// src: PC_PDB_2019 0x141b5c310
void ArchiveManager::InvalidateFileInArchives(BSHash &arDirectoryHash, BSHash &arFileHash, unsigned int aiArchiveTypes) {
  ArchiveArray *list = ArchiveManager_pArchiveList;
  ArchiveIterator it = list->begin();
  Archive **end = list->end();
  for (; it != end; ++it) {
    ArchivePtr archive(*it);
    if (archive.ptr->usArchiveTypes & static_cast<unsigned short>(aiArchiveTypes)) {
      unsigned __int64 uiDirectoryIndex;
      unsigned __int64 uiFileIndex;
      if (Archive_FindDirectory(archive.ptr, arDirectoryHash, uiDirectoryIndex, 0)) {
        unsigned __int64 uiDirectory = uiDirectoryIndex;
        if (Archive_FindFileInDirectory(archive.ptr, uiDirectory, arFileHash, uiFileIndex, 0, false)) {
          BSFileEntry *pFile = archive.ptr->pDirectories[uiDirectory].pFiles + uiFileIndex;
          pFile->iOffset &= 0x80000000;
        }
      }
    }
  }
}
}   // namespace ns_ArchiveManager_InvalidateFileInArchives

// @f4 0x141b5c440  bssystem/Archive.cpp:737
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ArchiveManager_LoadInvalidationFile {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class layout and virtual slots); members at their offsets
class NiFile
{
public:
	enum OpenMode
	{
	};

	virtual ~NiFile();
	virtual operator bool() const;
	virtual void unknown010();
	virtual unsigned __int64 GetPosition() const;
	virtual void GetBufferInfo(void* aBufferInfo);
	virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);
	virtual unsigned __int64 DoWrite(const void* apBuffer, unsigned __int64 auiBytes);
	virtual void Seek(__int64 aPosition, int aOrigin);
	virtual unsigned __int64 GetFileSize() const;

	unsigned __int64 Read(void* apBuffer, unsigned __int64 auiBytes)
	{
		unsigned __int64 uiRead = DoRead(apBuffer, auiBytes);
		m_uiAbsoluteCurrentPos += uiRead;
		return uiRead;
	}

	unsigned __int64 m_uiAbsoluteCurrentPos;   // 0x8
	unsigned __int64 m_uiBufferAllocSize;      // 0x10
	unsigned __int64 m_uiBufferReadSize;       // 0x18
	unsigned __int64 m_uiPos;                  // 0x20
	unsigned __int64 m_uiCurrentFilePos;       // 0x28
	char* m_pBuffer;                           // 0x30
	unsigned char unknown00038[0x10];          // 0x38 to 0x48
	OpenMode m_eMode;                          // 0x48
	bool m_bGood;                              // 0x4c
};

// src: PDB 1.10.155 (virtual slots); the slots this function calls
class BSFile : public NiFile
{
public:
	virtual bool Open(bool abReadOnly, bool abCreate);
	virtual bool OpenByFilePointer(void* apSystemFile);
	virtual unsigned __int64 GetSize();
	virtual unsigned __int64 ReadString(void* apString, unsigned __int64 auiLength);
	virtual unsigned __int64 ReadString(const void* apString, unsigned __int64 auiLength);
	virtual unsigned __int64 GetLine(char* apBuffer, unsigned __int64 auiMaxLength, wchar_t aeDelimiter);
};

class FileFinder
{
public:
	static NiFile* GetFile(const char* apFileName, NiFile::OpenMode aeMode, unsigned int auiBufferSize);   // src: PC_PDB_2019 0x141b4ef00
};

// src: PDB 1.10.155 (member layout)
class BSHash
{
public:
	enum HASHPROCESS
	{
	};

	BSHash(const char* apString, HASHPROCESS aeProcess);

	unsigned char cLast;      // 0x0
	unsigned char cLast2;     // 0x1
	unsigned char cLength;    // 0x2
	unsigned char cFirst;     // 0x3
	unsigned int iCRC;        // 0x4
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	void push_back(const T& arItem)
	{
		unsigned int uiIndex;
		{
			BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
			uiIndex = AddUninitialized(functor, capacity, sizeof(T));
		}
		new (&static_cast<T*>(data)[uiIndex]) T(arItem);
	}
};

extern BSTArray<BSHash*>* ArchiveManager_pInvalidateFileNameHashes;                       // src: PDB 1.10.155 (ArchiveManager::pInvalidateFileNameHashes)
extern BSTArray<BSHash*>* ArchiveManager_pInvalidateDirectoryHashes;                       // src: PDB 1.10.155 (ArchiveManager::pInvalidateDirectoryHashes)

class ArchiveManager
{
public:
	static void LoadInvalidationFile(const char* apFileName);
};

// Reads the invalidation list: lines with a backslash are directory names, the rest file names.
// src: PC_PDB_2019 0x141b5c440
void ArchiveManager::LoadInvalidationFile(const char* apFileName)
{
	if (!apFileName)
		return;
	BSFile* pFile = static_cast<BSFile*>(FileFinder::GetFile(apFileName, static_cast<NiFile::OpenMode>(0), 0x2800));
	if (!pFile)
		return;
	char pstring[260];
	if (pFile->Open(false, false))
	{
		while (pFile->GetLine(pstring, 260, '\r'))
		{
			char c;
			pFile->Read(&c, 1);
			if (strstr(pstring, "\\"))
			{
				if (!ArchiveManager_pInvalidateDirectoryHashes)
					ArchiveManager_pInvalidateDirectoryHashes = new (MemoryManager::Instance().Allocate(sizeof(BSTArray<BSHash*>), 0, false)) BSTArray<BSHash*>;
				const char* pName = pstring;
				if (pstring[0] == '\\')
					pName = pstring + 1;
				ArchiveManager_pInvalidateDirectoryHashes->push_back(new (MemoryManager::Instance().Allocate(sizeof(BSHash), 0, false)) BSHash(pName, static_cast<BSHash::HASHPROCESS>(1)));
			}
			else
			{
				if (!ArchiveManager_pInvalidateFileNameHashes)
					ArchiveManager_pInvalidateFileNameHashes = new (MemoryManager::Instance().Allocate(sizeof(BSTArray<BSHash*>), 0, false)) BSTArray<BSHash*>;
				ArchiveManager_pInvalidateFileNameHashes->push_back(new (MemoryManager::Instance().Allocate(sizeof(BSHash), 0, false)) BSHash(pstring, static_cast<BSHash::HASHPROCESS>(0)));
			}
		}
		// Q14: the file is deleted in each branch; one delete after the if gives an rsi/rdi rotation and moves the
		// final mov rcx, pFile.
		delete pFile;
	}
	else
	{
		delete pFile;
	}
}
}   // namespace ns_ArchiveManager_LoadInvalidationFile
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141b5c780  bssystem/Archive.cpp:789
namespace ns_ArchiveManager_InvalidateFile {
class Archive;

// src: PDB 1.10.155 (BSHash, 8 bytes)
class BSHash
{
public:
    const unsigned __int64& Hash() const { return *reinterpret_cast<const unsigned __int64*>(this); }

    int Compare(BSHash& arHash)
    {
        if (Hash() < arHash.Hash())
            return -1;
        if (Hash() > arHash.Hash())
            return 1;
        return 0;
    }

    static void MakeDirAndFile(const char* apFileName, BSHash& arDirectoryHash, BSHash& arFileNameHash);

    unsigned char cLast;   // 0x00
    unsigned char cLast2;  // 0x01
    unsigned char cLength; // 0x02
    unsigned char cFirst;  // 0x03
    unsigned int iCRC;     // 0x04
};

// src: PDB 1.10.155 (BSFileEntry, 0x10 bytes)
class BSFileEntry : public BSHash
{
public:
    unsigned int iSize;   // 0x08
    unsigned int iOffset; // 0x0c
};

// src: PDB 1.10.155 (BSDirectoryEntry, 0x18 bytes)
class BSDirectoryEntry : public BSHash
{
public:
    unsigned int uiFiles; // 0x08
    unsigned int unk00c;  // 0x0c
    BSFileEntry* pFiles;  // 0x10
};

// src: PDB 1.10.155 (BSArchiveHeader, 0x24 bytes)
class BSArchiveHeader
{
public:
    class ArchiveFlag
    {
    public:
        unsigned int uiFlag; // 0x00
    };

    unsigned int uiTag;                  // 0x00
    unsigned int uiVersion;              // 0x04
    unsigned int uiHeaderSize;           // 0x08
    ArchiveFlag oFlags;                  // 0x0c
    unsigned int uiDirectories;          // 0x10
    unsigned int uiFiles;                // 0x14
    unsigned int uiDirectoryNamesLength; // 0x18
    unsigned int uiFileNamesLength;      // 0x1c
    unsigned short usArchiveType;        // 0x20
    unsigned short unk022;               // 0x22
};

// src: PDB 1.10.155 (BSArchive, 0x30 bytes)
class BSArchive : public BSArchiveHeader
{
public:
    unsigned int unk024;            // 0x24
    BSDirectoryEntry* pDirectories; // 0x28
};

// src: PDB 1.10.155 (BSFile, 0x1b0 bytes)
class BSFile
{
public:
    virtual ~BSFile();

    unsigned char unk008[0x1a8]; // 0x008
};

// src: PDB 1.10.155 (BSCriticalSection, 0x28 bytes)
class BSCriticalSection
{
public:
    unsigned char unk000[0x28]; // 0x00
};

// src: PDB 1.10.155 (Archive, 0x260 bytes)
class Archive : public BSFile, public NiRefObject, public BSArchive
{
public:
    inline bool FindDirectory(BSHash& arDirectoryHash, unsigned __int64& aruiDirectoryIndex, const char* apFileName);
    // Q14: noalias models same-unit /GL+/LTCG knowledge that FindFileInDirectory does not modify pDirectories
    __declspec(noalias) bool FindFileInDirectory(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash,
                                                 unsigned __int64& aruiFileIndex, const char* apFileName,
                                                 bool abSkipSecondaryArchiveCheck);
    inline bool InvalidateFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char* apFileName);
    inline bool InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, const char* apFileName);
    char* GetDirectoryString(unsigned __int64 auiDirectoryIndex);

    __int64 ArchiveFileTime;                   // 0x1f0
    unsigned __int64 uiFileNameArrayOffset;    // 0x1f8
    unsigned __int64 uiLastDirectoryIndex;     // 0x200
    unsigned __int64 uiLastFileIndex;          // 0x208
    BSCriticalSection ArchiveCriticalSection;  // 0x210
    unsigned char cArchiveFlags;               // 0x238
    char* pDirectoryStringArray;               // 0x240
    unsigned __int64* pDirectoryStringOffsets; // 0x248
    char* pFileNameStringArray;                // 0x250
    unsigned __int64** pFileNameStringOffsets; // 0x258
};




// src: PDB 1.10.155 (BSTArray, 0x18 bytes)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (ArchiveManager)
class ArchiveManager
{
public:
    static const char* TrimFileName(const char* apFileName);
    static bool InvalidateFile(const char* apFileName);
};

extern bool ArchiveManager_bCheckRuntimeCollisions;                                                   // ArchiveManager::bCheckRuntimeCollisions
extern BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>* ArchiveManager_pArchiveList;   // ArchiveManager::pArchiveList

// src: PC_PDB_2019 0x141b5d700
inline bool Archive::FindDirectory(BSHash& arDirectoryHash, unsigned __int64& aruiDirectoryIndex, const char* apFileName)
{
    if (cArchiveFlags & 1)
        return false;

    bool bfound = false;
    unsigned __int64 itempLastDirectoryIndex = uiLastDirectoryIndex;
    if (itempLastDirectoryIndex < uiDirectories && arDirectoryHash.Compare(pDirectories[itempLastDirectoryIndex]) == 0)
    {
        aruiDirectoryIndex = itempLastDirectoryIndex;
        bfound = true;
    }
    else
    {
        uiLastFileIndex = (unsigned __int64)-1;
        if (uiDirectories)
        {
            unsigned __int64 ilowerBound = 0;
            unsigned __int64 iupperBound = uiDirectories;
            unsigned __int64 icurrent = 0;
            unsigned __int64 ioffset = 1;
            int icompare = 0;
            while (ioffset)
            {
                ioffset = (iupperBound - ilowerBound) >> 1;
                icurrent = ilowerBound + ioffset;
                icompare = arDirectoryHash.Compare(pDirectories[icurrent]);
                if (icompare < 0)
                    iupperBound = icurrent;
                else if (icompare > 0)
                    ilowerBound = icurrent;
                else
                    break;
            }
            if (icompare == 0)
            {
                aruiDirectoryIndex = icurrent;
                bfound = true;
                uiLastDirectoryIndex = icurrent;
                if (apFileName && ArchiveManager_bCheckRuntimeCollisions && (oFlags.uiFlag & 1))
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

// src: PC_PDB_2019 0x141b5de40
inline bool Archive::InvalidateFile(unsigned __int64 auiDirectoryIndex, BSHash& arFileNameHash, const char*)
{
    unsigned __int64 uifileIndex;
    if (FindFileInDirectory(auiDirectoryIndex, arFileNameHash, uifileIndex, 0, false))
    {
        BSFileEntry* pFileEntry = &pDirectories[auiDirectoryIndex].pFiles[uifileIndex];
        pFileEntry->iOffset &= 0x80000000;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141b5deb0
inline bool Archive::InvalidateFile(BSHash& arDirectoryHash, BSHash& arFileNameHash, const char*)
{
    unsigned __int64 uidirectoryIndex;
    if (FindDirectory(arDirectoryHash, uidirectoryIndex, 0))
        return InvalidateFile(uidirectoryIndex, arFileNameHash, 0);
    return false;
}

// src: PC_PDB_2019 0x141b5c780
bool ArchiveManager::InvalidateFile(const char* apFileName)
{
    bool bRet = false;
    if (ArchiveManager_pArchiveList)
    {
        BSHash directoryHash;
        BSHash filenameHash;
        BSHash::MakeDirAndFile(TrimFileName(apFileName), directoryHash, filenameHash);
        for (auto& rspArchive : *ArchiveManager_pArchiveList)
        {
            // Q14: explicit pointer + refcount keeps archive in rdi, directory index in rbx, and releases before bRet
            Archive* pArchive = rspArchive;
            if (pArchive)
                pArchive->IncRefCount();
            if (pArchive->InvalidateFile(directoryHash, filenameHash, 0))
            {
                pArchive->DecRefCount();
                bRet = true;
                break;
            }
            pArchive->DecRefCount();
        }
    }
    return bRet;
}
}   // namespace ns_ArchiveManager_InvalidateFile

// @f4 0x141b5f200  bssystem/Archive.cpp:3565
namespace ns_CompressedArchiveFile_ctor {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// zlib's stream, as its public header declares it (zlib 1.2.7).  src: zlib.h
// zlib's inflateInit_ and inflateEnd, called by placeholder (the shared symbol map does not bind them).
// src: modding community (Buffout 4 PDB names)
int inflateInit_2(z_stream_s* strm, const char* version, int stream_size);
int inflateEnd_2(z_stream_s* strm);

class Archive;
// A file inside an archive.  src: PC_PDB_2019 (class name); layout src: reasoned
class ArchiveFile : public NiBinaryStream {
protected:
    // src: PC_PDB_2019 (bound name)
    ArchiveFile(const char* apName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize,
        unsigned __int64 auiFlags);
    uint8_t pad10[0x1b0];
};
// The largest read buffer.  src: reasoned
extern unsigned __int64 ArchiveManager_uiArchiveFileBufferSizeS;
// A block from the game's heap.  src: reasoned
inline void* HeapAllocate(size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}
// A zlib stream with its inflate state in the same block.  src: reasoned
struct ArchiveInflateStream {
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    z_stream_s kStream;
    uint8_t kState[0x1be8];
};

// A compressed file inside an archive.  src: PC_PDB_2019 (class name, field names and types)
class CompressedArchiveFile : public ArchiveFile {
protected:
    // src: PC_PDB_2019 (bound name)
    CompressedArchiveFile(const char* apName, Archive* apArchive, __int64 aiOffset, unsigned __int64 auiSize,
        unsigned __int64 auiFlags);
private:
    // src: PC_PDB_2019 (bound name)
    virtual unsigned __int64 DoRead(void* apBuffer, unsigned __int64 auiBytes);

    void* pZStream;                              // +1C0
    char* pUncompressedBuffer;                   // +1C8
    unsigned __int64 uiUncompressedFileSize;     // +1D0
    unsigned __int64 uiUncompressedBufferSize;   // +1D8
    unsigned __int64 uiUncompressedBufferPos;    // +1E0
    unsigned __int64 uiUncompressedBufferReadSize;   // +1E8
};

// Reads the uncompressed size, starts an inflate stream and makes the read buffer; frees the stream when zlib
// refuses it.  src: PC_PDB_2019 0x141b5f200
CompressedArchiveFile::CompressedArchiveFile(const char* apFileName, Archive* apArchive, __int64 aiOffset,
    unsigned __int64 auiSize, unsigned __int64 auiBufferSize) : ArchiveFile(apFileName, apArchive, aiOffset, auiSize, auiBufferSize),
    pZStream(0), pUncompressedBuffer(0), uiUncompressedFileSize(0), uiUncompressedBufferSize(0),
    uiUncompressedBufferPos(0), uiUncompressedBufferReadSize(0)
{
    Read(&uiUncompressedFileSize, 8);
    ArchiveInflateStream* pBlock = new ArchiveInflateStream;
    pZStream = &pBlock->kStream;
    static_cast<z_stream_s*>(pZStream)->zalloc = 0;
    static_cast<z_stream_s*>(pZStream)->zfree = 0;
    static_cast<z_stream_s*>(pZStream)->opaque = 0;
    static_cast<z_stream_s*>(pZStream)->avail_in = 0;
    static_cast<z_stream_s*>(pZStream)->next_in = 0;
    static_cast<z_stream_s*>(pZStream)->state = reinterpret_cast<internal_state*>(pBlock->kState);
    if (inflateInit_2(static_cast<z_stream_s*>(pZStream), "1.2.7", sizeof(z_stream_s)) != 0) {
        inflateEnd_2(static_cast<z_stream_s*>(pZStream));
        delete static_cast<ArchiveInflateStream*>(pZStream);
        pZStream = 0;
    } else {
        unsigned __int64 uiSize = uiUncompressedFileSize;
        uiUncompressedBufferSize = uiSize < ArchiveManager_uiArchiveFileBufferSizeS ? uiSize : ArchiveManager_uiArchiveFileBufferSizeS;
        pUncompressedBuffer = static_cast<char*>(HeapAllocate(uiUncompressedBufferSize));
        uiUncompressedBufferPos = 0;
        uiUncompressedBufferReadSize = 0;
    }
}
}   // namespace ns_CompressedArchiveFile_ctor

// @f4 0x141b5f8e0  bscore/BSTArray.inl:935
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Insert_Archive_BSTArrayIterator {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x141b5f8e0

// Private stand-ins until include/ has the types.

class Archive;


// The heap allocator's buffer accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248f0); the game's code inlines them.// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex and the two Insert member
// templates with their parameters); the inline members with their bodies as the template defines them; an empty array
// gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    template <class Param>
    bool Insert(unsigned int aiIndex, Param aP0);

    template <class Param>
    BSTArrayIterator<T> Insert(BSTArrayIterator<T> aWhere, Param aP0);
};

// src: PDB 1.10.155
template <>
template <>
BSTArrayIterator<NiPointer<Archive> > BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Insert<Archive*>(
    BSTArrayIterator<NiPointer<Archive> > aWhere, Archive* aP0)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    if (!Insert<Archive*>(uiIndex, aP0))
        return end();
    return BSTArrayIterator<NiPointer<Archive> >(static_cast<NiPointer<Archive>*>(QBuffer()) + uiIndex);
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Insert_Archive_BSTArrayIterator
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
