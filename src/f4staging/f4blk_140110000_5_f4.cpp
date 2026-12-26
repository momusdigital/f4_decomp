// src/f4staging/f4blk_140110000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x140115440
namespace f4m_140115440 {
class TESFile {
public:
  ~TESFile();
  static void operator delete(void *p);
};
typedef BSSimpleList<TESFile *> FileList;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
inline void TESFile::operator delete(void *p) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(&DAT_1438cc980, p, false);
}
extern void FUN_14012b960(FileList *, void *, void *);
struct FileArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct TESFileCollection {
  FileArray files, smallFiles;
  bool Remove(TESFile *file);
};
extern bool FUN_1401225d0(FileArray &, TESFile *const &);
inline bool TESFileCollection::Remove(TESFile *file) {
  if (FUN_1401225d0(files, file))
    return true;
  return FUN_1401225d0(smallFiles, file);
}
extern __declspec(thread) unsigned DAT_146a8c9c0;
class TESDataHandler {
  void*unk0;void*unk8;void*unk10;void*unk18;void*unk20;void*unk28;void*unk30;void*unk38;void*unk40;void*unk48;void*unk50;void*unk58;void*unk60;void*unk68;void*unk70;void*unk78;void*unk80;void*unk88;void*unk90;void*unk98;void*unka0;void*unka8;void*unkb0;void*unkb8;void*unkc0;void*unkc8;void*unkd0;void*unkd8;void*unke0;void*unke8;void*unkf0;void*unkf8;void*unk100;void*unk108;void*unk110;void*unk118;void*unk120;void*unk128;void*unk130;void*unk138;void*unk140;void*unk148;void*unk150;void*unk158;void*unk160;void*unk168;void*unk170;void*unk178;void*unk180;void*unk188;void*unk190;void*unk198;void*unk1a0;void*unk1a8;void*unk1b0;void*unk1b8;void*unk1c0;void*unk1c8;void*unk1d0;void*unk1d8;void*unk1e0;void*unk1e8;void*unk1f0;void*unk1f8;void*unk200;void*unk208;void*unk210;void*unk218;void*unk220;void*unk228;void*unk230;void*unk238;void*unk240;void*unk248;void*unk250;void*unk258;void*unk260;void*unk268;void*unk270;void*unk278;void*unk280;void*unk288;void*unk290;void*unk298;void*unk2a0;void*unk2a8;void*unk2b0;void*unk2b8;void*unk2c0;void*unk2c8;void*unk2d0;void*unk2d8;void*unk2e0;void*unk2e8;void*unk2f0;void*unk2f8;void*unk300;void*unk308;void*unk310;void*unk318;void*unk320;void*unk328;void*unk330;void*unk338;void*unk340;void*unk348;void*unk350;void*unk358;void*unk360;void*unk368;void*unk370;void*unk378;void*unk380;void*unk388;void*unk390;void*unk398;void*unk3a0;void*unk3a8;void*unk3b0;void*unk3b8;void*unk3c0;void*unk3c8;void*unk3d0;void*unk3d8;void*unk3e0;void*unk3e8;void*unk3f0;void*unk3f8;void*unk400;void*unk408;void*unk410;void*unk418;void*unk420;void*unk428;void*unk430;void*unk438;void*unk440;void*unk448;void*unk450;void*unk458;void*unk460;void*unk468;void*unk470;void*unk478;void*unk480;void*unk488;void*unk490;void*unk498;void*unk4a0;void*unk4a8;void*unk4b0;void*unk4b8;void*unk4c0;void*unk4c8;void*unk4d0;void*unk4d8;void*unk4e0;void*unk4e8;void*unk4f0;void*unk4f8;void*unk500;void*unk508;void*unk510;void*unk518;void*unk520;void*unk528;void*unk530;void*unk538;void*unk540;void*unk548;void*unk550;void*unk558;void*unk560;void*unk568;void*unk570;void*unk578;void*unk580;void*unk588;void*unk590;void*unk598;void*unk5a0;void*unk5a8;void*unk5b0;void*unk5b8;void*unk5c0;void*unk5c8;void*unk5d0;void*unk5d8;void*unk5e0;void*unk5e8;void*unk5f0;void*unk5f8;void*unk600;void*unk608;void*unk610;void*unk618;void*unk620;void*unk628;void*unk630;void*unk638;void*unk640;void*unk648;void*unk650;void*unk658;void*unk660;void*unk668;void*unk670;void*unk678;void*unk680;void*unk688;void*unk690;void*unk698;void*unk6a0;void*unk6a8;void*unk6b0;void*unk6b8;void*unk6c0;void*unk6c8;void*unk6d0;void*unk6d8;void*unk6e0;void*unk6e8;void*unk6f0;void*unk6f8;void*unk700;void*unk708;void*unk710;void*unk718;void*unk720;void*unk728;void*unk730;void*unk738;void*unk740;void*unk748;void*unk750;void*unk758;void*unk760;void*unk768;void*unk770;void*unk778;void*unk780;void*unk788;void*unk790;void*unk798;void*unk7a0;void*unk7a8;void*unk7b0;void*unk7b8;void*unk7c0;void*unk7c8;void*unk7d0;void*unk7d8;void*unk7e0;void*unk7e8;void*unk7f0;void*unk7f8;void*unk800;void*unk808;void*unk810;void*unk818;void*unk820;void*unk828;void*unk830;void*unk838;void*unk840;void*unk848;void*unk850;void*unk858;void*unk860;void*unk868;void*unk870;void*unk878;void*unk880;void*unk888;void*unk890;void*unk898;void*unk8a0;void*unk8a8;void*unk8b0;void*unk8b8;void*unk8c0;void*unk8c8;void*unk8d0;void*unk8d8;void*unk8e0;void*unk8e8;void*unk8f0;void*unk8f8;void*unk900;void*unk908;void*unk910;void*unk918;void*unk920;void*unk928;void*unk930;void*unk938;void*unk940;void*unk948;void*unk950;void*unk958;void*unk960;void*unk968;void*unk970;void*unk978;void*unk980;void*unk988;void*unk990;void*unk998;void*unk9a0;void*unk9a8;void*unk9b0;void*unk9b8;void*unk9c0;void*unk9c8;void*unk9d0;void*unk9d8;void*unk9e0;void*unk9e8;void*unk9f0;void*unk9f8;void*unka00;void*unka08;void*unka10;void*unka18;void*unka20;void*unka28;void*unka30;void*unka38;void*unka40;void*unka48;void*unka50;void*unka58;void*unka60;void*unka68;void*unka70;void*unka78;void*unka80;void*unka88;void*unka90;void*unka98;void*unkaa0;void*unkaa8;void*unkab0;void*unkab8;void*unkac0;void*unkac8;void*unkad0;void*unkad8;void*unkae0;void*unkae8;void*unkaf0;void*unkaf8;void*unkb00;void*unkb08;void*unkb10;void*unkb18;void*unkb20;void*unkb28;void*unkb30;void*unkb38;void*unkb40;void*unkb48;void*unkb50;void*unkb58;void*unkb60;void*unkb68;void*unkb70;void*unkb78;void*unkb80;void*unkb88;void*unkb90;void*unkb98;void*unkba0;void*unkba8;void*unkbb0;void*unkbb8;void*unkbc0;void*unkbc8;void*unkbd0;void*unkbd8;void*unkbe0;void*unkbe8;void*unkbf0;void*unkbf8;void*unkc00;void*unkc08;void*unkc10;void*unkc18;void*unkc20;void*unkc28;void*unkc30;void*unkc38;void*unkc40;void*unkc48;void*unkc50;void*unkc58;void*unkc60;void*unkc68;void*unkc70;void*unkc78;void*unkc80;void*unkc88;void*unkc90;void*unkc98;void*unkca0;void*unkca8;void*unkcb0;void*unkcb8;void*unkcc0;void*unkcc8;void*unkcd0;void*unkcd8;void*unkce0;void*unkce8;void*unkcf0;void*unkcf8;void*unkd00;void*unkd08;void*unkd10;void*unkd18;void*unkd20;void*unkd28;void*unkd30;void*unkd38;void*unkd40;void*unkd48;void*unkd50;void*unkd58;void*unkd60;void*unkd68;void*unkd70;void*unkd78;void*unkd80;void*unkd88;void*unkd90;void*unkd98;void*unkda0;void*unkda8;void*unkdb0;void*unkdb8;void*unkdc0;void*unkdc8;void*unkdd0;void*unkdd8;void*unkde0;void*unkde8;void*unkdf0;void*unkdf8;void*unke00;void*unke08;void*unke10;void*unke18;void*unke20;void*unke28;void*unke30;void*unke38;void*unke40;void*unke48;void*unke50;void*unke58;void*unke60;void*unke68;void*unke70;void*unke78;void*unke80;void*unke88;void*unke90;void*unke98;void*unkea0;void*unkea8;void*unkeb0;void*unkeb8;void*unkec0;void*unkec8;void*unked0;void*unked8;void*unkee0;void*unkee8;void*unkef0;void*unkef8;void*unkf00;void*unkf08;void*unkf10;void*unkf18;void*unkf20;void*unkf28;void*unkf30;void*unkf38;void*unkf40;void*unkf48;void*unkf50;void*unkf58;void*unkf60;void*unkf68;void*unkf70;void*unkf78;void*unkf80;void*unkf88;void*unkf90;void*unkf98;void*unkfa0;void*unkfa8;
  FileList listFiles;
  TESFileCollection CompiledFileCollection;

public:
  bool RemoveListFile(TESFile *apFile);
};
struct FileContext {
  unsigned previous;
  FileContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 97; }
  ~FileContext() { DAT_146a8c9c0 = previous; }
};
// src: PC_PDB_2019 0x140115440
bool TESDataHandler::RemoveListFile(TESFile *apFile) {
  FileContext context;
  FileList *prev = 0;
  FileList *node = &listFiles;
  while (node ? node->m_item != 0 : false) {
    TESFile *item = node->m_item;
    if (apFile == item) {
      FileList *next = node->m_pkNext;
      if (!node->m_pkNext && prev) {
        if (apFile) {
          FileList *firstNext = prev->m_pkNext;
          if (firstNext || prev->m_item) {
            FileList *current = prev, *before = prev;
            for (; current; before = current, current = current->m_pkNext) {
              if (current->m_item != apFile)
                continue;
              if (current == prev) {
                if (firstNext) {
                  prev->m_pkNext = firstNext->m_pkNext;
                  prev->m_item = firstNext->m_item;
                  firstNext->m_pkNext = 0;
                  FUN_14012b960(firstNext, 0, 0);
                  if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                  FUN_141b0f2e0(&DAT_1438cc980, firstNext, false);
                } else
                  prev->m_item = 0;
              } else {
                before->m_pkNext = current->m_pkNext;
                current->m_pkNext = 0;
                FUN_14012b960(current, 0, 0);
                if (DAT_1438cce00 != 2)
                  FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, current, false);
              }
              break;
            }
          }
        }
      } else if (node->m_pkNext) {
        node->m_pkNext = next->m_pkNext;
        node->m_item = next->m_item;
        next->m_pkNext = 0;
        FUN_14012b960(next, 0, 0);
        if (DAT_1438cce00 != 2)
          FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, next, false);
      } else
        node->m_item = 0;

      CompiledFileCollection.Remove(apFile);
      delete (item ? apFile : apFile);

      return true;
    }
    prev = node;
    node = node->m_pkNext;
  }

  return false;
}
}   // namespace f4m_140115440

// @f4 0x140115990
namespace f4m_140115990 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern const char DAT_142e0f798;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class FixedLengthMemoryManagementPol;
template <class T, int N, class Pol> class BSStringT {
public:
  T storage[N];
  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  int SPrintF(const char *, ...);
  const char *c_str() const { return pString ? pString : ""; }
};

struct FixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct iterator {
    BSFixedString *current;
    iterator(BSFixedString *p) : current(p) {}
    BSFixedString *operator->() const { return current; }
    iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const iterator &other) const {
      return current != other.current;
    }
  };
  iterator begin() { return !size ? 0 : static_cast<BSFixedString *>(data); }
  iterator end() {
    return !size ? 0 : static_cast<BSFixedString *>(data) + size;
  }
};

class BSSystemUtility {
public:
  static BSSystemUtility &QInstance();
};

class BSGameDataSystemUtility {
public:
  virtual ~BSGameDataSystemUtility();
  static BSGameDataSystemUtility &QInstance();
  char platformState[0x444];
  char cRootPath[0x27c];
  FixedStringArray DLCPackages;
};

class NiFile {
public:
  enum OpenMode { READ_ONLY };
};

class BSSystemFile {
public:
  enum AccessMode { Read };
  enum OpenMode { OpenExisting };
  unsigned uiFlags;
  void *hFile;
  BSSystemFile(const char *, AccessMode, OpenMode, bool, unsigned __int64,
               bool);
  ~BSSystemFile();
};

enum TES_RETURN_CODE { TES_OK };

class TESFile {
public:
  char headerState[0x70];
  char m_Filename[260];
  char m_Path[260];
  char bufferAndFormState[0x3c0 - 0x278];
  TESFile(const char *, const char *, unsigned, NiFile::OpenMode, TESFile *);
  ~TESFile();
  TES_RETURN_CODE LoadTESInfo(TESFile *);
  bool CloseTES(bool);
  void SetChecked(bool);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *memory) {
    MemoryManager::Instance().Deallocate(memory, false);
  }
};

typedef BSSimpleList<TESFile *> FileListNode;
extern void FUN_14012b960(FileListNode *self,
                          void (*apDeallocateFn)(FileListNode *, void *),
                          void *apArg);

struct FileNode : FileListNode {
  FileNode(TESFile *file) {
    m_item = file;
    m_pkNext = 0;
  }
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};

__forceinline void DeleteNode(FileListNode *node) {
  FUN_14012b960(node, 0, 0);
  MemoryManager::Instance().Deallocate(node, false);
}

__forceinline void RemoveHead(FileListNode *list) {
  FileListNode *next = list->m_pkNext;
  if (next) {
    list->m_pkNext = next->m_pkNext;
    list->m_item = next->m_item;
    next->m_pkNext = 0;
    DeleteNode(next);
  } else {
    list->m_item = 0;
  }
}

__forceinline void Remove(FileListNode *list, TESFile *file) {
  if (!file || (!list->m_pkNext && !list->m_item))
    return;
  FileListNode *node = list;
  FileListNode *prev = list;
  for (; node; prev = node, node = node->m_pkNext) {
    if (node->m_item == file) {
      if (node == list) {
        RemoveHead(list);
      } else {
        prev->m_pkNext = node->m_pkNext;
        node->m_pkNext = 0;
        DeleteNode(node);
      }
      return;
    }
  }
}

__forceinline void AddTail(FileListNode *node, TESFile *file) {
  while (node->m_pkNext)
    node = node->m_pkNext;
  if (node->m_item)
    node->m_pkNext = new FileNode(file);
  else
    node->m_item = file;
}

__forceinline TESFile *FindFile(FileListNode *list, const char *filename) {
  for (FileListNode *node = list; node && node->m_item; node = node->m_pkNext) {
    TESFile *pFile = node->m_item;
    if (!_stricmp(filename, pFile->m_Filename))
      return pFile;
  }
  return 0;
}

__forceinline void CopyPath(char *dest, const char *const &path) {
  const char *source = path;
  for (int ch = *source++; ch; ch = *source++) {
    if (ch == '\\' || ch == '/')
      ch = DAT_142e0f798;
    *dest++ = static_cast<char>(ch);
  }
  *dest = 0;
}

class TESDataHandler;
struct TESDataHandlerPostBuildFileListEvent {
  TESDataHandler *pDataHandler;
};
template <class Event> class BSTEventSource {
public:
  void Notify(const Event &);
};
extern BSTEventSource<TESDataHandlerPostBuildFileListEvent> *DAT_1458d32e8;

class TESDataHandler {
public:
  char formState[0xfb0];
  FileListNode listFiles;
  bool BuildFileList(const char *);
  void FindAndInsertFiles(const char *);
  bool SortAndLoadPluginsFromPluginsFile(bool);
};

// src: PC_PDB_2019 0x140115990
bool TESDataHandler::BuildFileList(const char *pdirectory) {
  MemoryContext context(0x61);
  char pPath[260];
  char szFileName[260];
  CopyPath(pPath, pdirectory);

  FileListNode *node = &listFiles;
  while (node) {
    TESFile *pFile = node->m_item;
    if (pFile) {
      if (pFile->LoadTESInfo(0) != TES_OK)
        RemoveHead(node);
      else
        node = node->m_pkNext;
      pFile->CloseTES(false);
    } else {
      node = node->m_pkNext;
    }
  }

  FindAndInsertFiles(pPath);

  BSSystemUtility::QInstance();
  FixedStringArray &packages = BSGameDataSystemUtility::QInstance().DLCPackages;
  FixedStringArray::iterator it = packages.begin();
  FixedStringArray::iterator itEnd = packages.end();
  for (; it != itEnd; ++it) {
    char pdlcFilename[260];
    char pdlcDirectory[260];
    char pextension[260];
    const char *pdlcPath = it->QString();
    _splitpath_s(pdlcPath, 0, 0, pdlcDirectory, 260, pdlcFilename, 260,
                 pextension, 260);
    strcat_s(pdlcFilename, 260, pextension);
    TESFile *pFile = FindFile(&listFiles, pdlcFilename);
    if (pFile) {
      pFile->CloseTES(false);
      pFile->SetChecked(true);
    } else {
      pFile = new TESFile(pdlcDirectory, pdlcFilename, 0x800,
                          NiFile::READ_ONLY, 0);
      if (pFile) {
        pFile->CloseTES(false);
        pFile->SetChecked(true);
        AddTail(&listFiles, pFile);
      }
    }
  }

  BSStringT<char, 260, FixedLengthMemoryManagementPol> strModsDataFilepath;
  strModsDataFilepath.SPrintF("%sdata/",
                              BSGameDataSystemUtility::QInstance().cRootPath);
  FindAndInsertFiles(strModsDataFilepath.c_str());

  node = &listFiles;
  FileListNode *prev = 0;
  while (node && node->m_item) {
    TESFile *pFile = node->m_item;
    CopyPath(szFileName, pFile->m_Path);
    strcat_s(szFileName, 260, pFile->m_Filename);
    BSSystemFile file(szFileName, BSSystemFile::Read,
                      BSSystemFile::OpenExisting, false, 0, false);
    if (file.uiFlags & 0x3fffffff) {
      if (node->m_pkNext || !prev) {
        RemoveHead(node);
      } else {
        Remove(prev, pFile);
        node = prev->m_pkNext;
      }
      delete pFile;
    } else {
      prev = node;
      node = node->m_pkNext;
    }
  }

  SortAndLoadPluginsFromPluginsFile(true);

  for (node = &listFiles; node && node->m_item; node = node->m_pkNext)
    node->m_item->CloseTES(false);

  {
    TESDataHandlerPostBuildFileListEvent event;
    event.pDataHandler = this;
    DAT_1458d32e8->Notify(event);
  }
  return true;
}
}   // namespace f4m_140115990
