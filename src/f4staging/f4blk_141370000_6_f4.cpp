// src/f4staging/f4blk_141370000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x141376930
namespace f4m_141376930 {
namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  struct Buffer {
    char *start;
    char *end;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> int WriteData(T &value) {
    int error;
    if (buffered && buffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        Buffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

namespace BSScript {
class ErrorLogger;
}

struct UserLogEntry {
  BSFixedString key;
  BSScript::ErrorLogger *value;
  UserLogEntry *next;
};

struct UserLogIterator {
  UserLogEntry *cur;
  UserLogEntry *limit;
};

struct UserLogMap {
  __forceinline UserLogIterator Begin() const {
    UserLogIterator it = {0, 0};
    if (entries) {
      it.limit = entries + capacity;
      it.cur = entries;
      bool found = false;
      while (!found && it.cur < it.limit) {
        if (it.cur->next)
          found = true;
        else
          ++it.cur;
      }
    }
    return it;
  }

  __forceinline UserLogIterator End() const {
    UserLogIterator it;
    if (entries) {
      it.limit = entries + capacity;
      it.cur = it.limit;
    } else {
      it.cur = 0;
      it.limit = 0;
    }
    return it;
  }

  template <class F> __forceinline void ForEach(F &f) const {
    UserLogIterator it = Begin();
    UserLogIterator end = End();
    int result = 1;
    while (it.cur != end.cur && result == 1) {
      result = f(it.cur->key, it.cur->value);
      do {
        ++it.cur;
      } while (it.cur < it.limit && !it.cur->next);
    }
  }

  uint64_t pad00;
  uint32_t pad08;
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t good;
  void *sentinel;
  void *allocator;
  UserLogEntry *entries;
};

struct SaveUserLogFunctor {
  bool bResult;
  BSStorage *pStorage;
  BSContainer::ForEachResult operator()(const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger);
};
extern int FUN_14137f800(SaveUserLogFunctor *self, const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger);
inline BSContainer::ForEachResult SaveUserLogFunctor::operator()(const BSFixedString &asLogName, const BSScript::ErrorLogger *apLogger) {
  return static_cast<BSContainer::ForEachResult>(FUN_14137f800(this, asLogName, apLogger));
}

class GameVM {
private:
  bool SaveUserLogs(BSStorage &arkStorage);
  char pad[0x8750];
  BSSpinLock kUserLogLock;
  UserLogMap kUserLogs;
};

// src: PC_PDB_2019 0x141376930
bool GameVM::SaveUserLogs(BSStorage &arkStorage) {
  BSAutoLock<BSSpinLock> kAutoLock(kUserLogLock);
  unsigned int uiCount = kUserLogs.capacity - kUserLogs.freeCount;
  bool bResult = arkStorage.WriteData(uiCount) == 0;
  if (bResult) {
    SaveUserLogFunctor kfunctor;
    kfunctor.bResult = true;
    kfunctor.pStorage = &arkStorage;
    kUserLogs.ForEach(kfunctor);
    bResult = kfunctor.bResult;
  }
  return bResult;
}
}   // namespace f4m_141376930

// @f4 0x141376bd0
namespace f4m_141376bd0 {
// src: PC_PDB_2019 0x141376bd0

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

void FUN_141b41ca0(BSFixedString* apString);
void FUN_141b41e60(BSFixedString* apString);

extern const void* const DAT_142d8dce0[];
extern const void* const DAT_142d93488[];
extern const char DAT_142d93200[];
extern const char DAT_142d93250[];

struct ICachedErrorMessage {
    const void* const* pVTable;
};
void FUN_14270a120(ICachedErrorMessage* apMessage);
void FUN_14270a140(ICachedErrorMessage* apMessage);

struct CachedStringErrorMessage : ICachedErrorMessage {
    explicit CachedStringErrorMessage(const char* apText)
    {
        FUN_14270a120(this);
        pVTable = DAT_142d8dce0;
        pText = apText;
        FUN_141b41ca0(&sCached);
    }
    ~CachedStringErrorMessage()
    {
        FUN_141b41e60(&sCached);
        FUN_14270a140(this);
    }
    const char* pText;
    BSFixedString sCached;
};

struct VersionErrorFunctor {
    const uint16_t* pVersion;
};

struct CachedVersionErrorMessage : ICachedErrorMessage {
    explicit CachedVersionErrorMessage(const VersionErrorFunctor& arFunctor)
    {
        FUN_14270a120(this);
        pVTable = DAT_142d93488;
        pFunctor = &arFunctor;
        FUN_141b41ca0(&sCached);
    }
    ~CachedVersionErrorMessage()
    {
        FUN_141b41e60(&sCached);
        FUN_14270a140(this);
    }
    const VersionErrorFunctor* pFunctor;
    BSFixedString sCached;
};

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning = 1, kError = 2 };
};
void FUN_14270a8f0(ErrorLogger* apLogger, const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity);

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int Read(uint64_t auiSize, void* apBuffer) const;
};

struct IHandleReaderWriter {
    const void* pVTable;
    const void* pPolicy;
};
void FUN_1412e4950(IHandleReaderWriter* apThis, const void* apPolicy);
void FUN_1426edab0(IHandleReaderWriter* apThis);

struct SaveFileHandleReaderWriter : IHandleReaderWriter {
    explicit SaveFileHandleReaderWriter(const void* apPolicy) { FUN_1412e4950(this, apPolicy); }
    ~SaveFileHandleReaderWriter() { FUN_1426edab0(this); }
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void Unk01();
    virtual bool LoadGame(const BSStorage& aStorage, IHandleReaderWriter& arHandles, bool& arbDataValid, bool& arbDataMissing);
};

class TypeInfo {
public:
    enum RawType { kNone = 0 };
    TypeInfo(RawType aType) : data(0) { rawType = aType; }
    union {
        RawType rawType;
        uint64_t data;
    };
};

class Variable {
public:
    Variable() : varType(TypeInfo::kNone), uiValue(0) {}
    ~Variable() { FUN_1426f0960(this); }
    static void FUN_1426f0960(Variable* apThis);
    TypeInfo varType;
    uint64_t uiValue;
};

class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};
void FUN_141b114b0(BSScrapArrayAllocator* apThis);
void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        FUN_141b10d00(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    struct iterator {
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& ar) const { return p != ar.p; }
        T* p;
    };
    iterator begin() const { return iterator(!size ? 0 : (T*)pBuffer); }
    iterator end() const { return iterator(!size ? 0 : (T*)pBuffer + size); }
};

struct Handler;
extern Handler* DAT_1459da230;
extern Handler* DAT_1459da228;
extern Handler* DAT_145add090;
extern Handler* DAT_145add3c8;
extern Handler* DAT_145adcde0;
extern Handler* DAT_145adccc0;
extern Handler* DAT_145adcbb0;
extern Handler* DAT_1459da220;
extern Handler* DAT_145adcf00;
extern Handler* DAT_145add3d0;
extern Handler* DAT_145add3c0;
extern Handler* DAT_145adc8f8;
extern Handler* DAT_145adcf30;
extern Handler* DAT_145adcff0;
extern Handler* DAT_145add0c8;

bool FUN_14146d2a0(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool FUN_141330490(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, uint16_t ausVersion, const BSStorage& aStorage, bool& arbDataValid);
bool FUN_141353d30(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool FUN_141474b60(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, uint16_t ausVersion, const BSStorage& aStorage, bool& arbDataValid);
bool FUN_141326e10(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool FUN_141312e60(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool FUN_1412ea9b0(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool FUN_14147a800(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, bool& arbDataValid);
bool FUN_141336ca0(Handler* apThis, const IVMSaveLoadInterface& arSLI, const IHandleReaderWriter& arHandles, const BSStorage& aStorage, uint16_t ausVersion, bool& arbDataValid);
bool FUN_14147fa10(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool FUN_14146c130(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool FUN_1413e70a0(const BSStorage& aStorage);
bool FUN_1412cb710(Handler* apThis, const IVMSaveLoadInterface& arSLI, const BSStorage& aStorage, bool& arbDataValid);
bool FUN_141340230(Handler* apThis, const BSStorage& aStorage);
bool FUN_14134a690(Handler* apThis, const BSStorage& aStorage);
bool FUN_141356070(Handler* apThis, const BSStorage& aStorage);

class GameVM;
bool FUN_1413771f0(GameVM* apThis, const BSStorage& aStorage, bool& arbDataValid);
bool FUN_1413773f0(GameVM* apThis, const BSStorage& aStorage, uint16_t ausVersion, BSScrapArray<uint32_t>& arForceReturnLatents, bool& arbDataValid);
void FUN_14131c0c0(void* apPolicy);

class VirtualMachine {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48();
    virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arValue);
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual void V58(); virtual void V59();
    virtual void TraceStack(const ICachedErrorMessage& arMessage, uint32_t auiStackID, ErrorLogger::Severity aeSeverity);
};

class GameVM {
public:
    char pad000[0xb0];
    VirtualMachine* pImpl;
    IVMSaveLoadInterface* pSaveLoadInterface;
    char pad0c0[0x130 - 0xc0];
    ErrorLogger kLogger;
    char pad131[0x1e0 - 0x131];
    char kHandlePolicy[0xa8];
    char kObjectBindPolicy[0xd8];

private:
    bool LoadGameImpl(const BSStorage& aStorage, bool& arbFatalLoad);
};

static inline bool ReadVersion(const BSStorage& aStorage, uint16_t& arusVersion)
{
    uint16_t usValue;
    if (aStorage.Read(sizeof(usValue), &usValue) == 0) {
        arusVersion = usValue;
        return true;
    }
    return false;
}

bool GameVM::LoadGameImpl(const BSStorage& aStorage, bool& arbFatalLoad)
{
    FUN_14270a8f0(&kLogger, CachedStringErrorMessage("Loading game..."), ErrorLogger::kInfo);
    FUN_14131c0c0(kObjectBindPolicy);
    SaveFileHandleReaderWriter handleReaderWriter(kHandlePolicy);
    bool bdataValid = true;
    bool bdataMissing = false;
    bool bloaded = pSaveLoadInterface->LoadGame(aStorage, handleReaderWriter, bdataValid, bdataMissing);
    MemoryContextScope scope(0x12);
    uint16_t usloadedVersion = 0;
    bloaded = bloaded && ReadVersion(aStorage, usloadedVersion);
    bdataMissing = bdataMissing || usloadedVersion == 0xffff;
    BSScrapArray<uint32_t> forceReturnLatents;
    if (!bdataMissing) {
        if (usloadedVersion > 0x11) {
            VersionErrorFunctor functor = { &usloadedVersion };
            FUN_14270a8f0(&kLogger, CachedVersionErrorMessage(functor), ErrorLogger::kError);
            bloaded = false;
        } else if (bloaded) {
            bool bok = FUN_14146d2a0(DAT_1459da230, *pSaveLoadInterface, aStorage, bdataValid)
                && FUN_1413771f0(this, aStorage, bdataValid)
                && FUN_1413773f0(this, aStorage, usloadedVersion, forceReturnLatents, bdataValid)
                && FUN_141330490(DAT_1459da228, *pSaveLoadInterface, handleReaderWriter, usloadedVersion, aStorage, bdataValid)
                && FUN_141353d30(DAT_145add090, *pSaveLoadInterface, aStorage, bdataValid)
                && FUN_141474b60(DAT_145add3c8, *pSaveLoadInterface, handleReaderWriter, usloadedVersion, aStorage, bdataValid)
                && FUN_141326e10(DAT_145adcde0, *pSaveLoadInterface, aStorage, usloadedVersion, bdataValid)
                && FUN_141312e60(DAT_145adccc0, *pSaveLoadInterface, aStorage, bdataValid);
            if (usloadedVersion >= 2)
                bok = bok && FUN_1412ea9b0(DAT_145adcbb0, *pSaveLoadInterface, handleReaderWriter, aStorage, usloadedVersion, bdataValid);
            if (usloadedVersion >= 3)
                bok = bok && FUN_14147a800(DAT_1459da220, *pSaveLoadInterface, handleReaderWriter, aStorage, bdataValid);
            if (usloadedVersion >= 5)
                bok = bok && FUN_141336ca0(DAT_145adcf00, *pSaveLoadInterface, handleReaderWriter, aStorage, usloadedVersion, bdataValid);
            if (usloadedVersion >= 9)
                bok = bok && FUN_14147fa10(DAT_145add3d0, *pSaveLoadInterface, aStorage, bdataValid)
                    && FUN_14146c130(DAT_145add3c0, *pSaveLoadInterface, aStorage, bdataValid);
            bloaded = bok && FUN_1413e70a0(aStorage)
                && FUN_1412cb710(DAT_145adc8f8, *pSaveLoadInterface, aStorage, bdataValid)
                && FUN_141340230(DAT_145adcf30, aStorage)
                && FUN_14134a690(DAT_145adcff0, aStorage)
                && FUN_141356070(DAT_145add0c8, aStorage);
        }
    } else {
        FUN_14270a8f0(&kLogger, CachedStringErrorMessage(DAT_142d93200), ErrorLogger::kError);
    }
    arbFatalLoad = !bloaded || bdataMissing;
    Variable noneVal;
    for (uint32_t uiStackID : forceReturnLatents) {
        VirtualMachine* pVM = pImpl;
        pVM->TraceStack(CachedStringErrorMessage(DAT_142d93250), uiStackID, ErrorLogger::kError);
        pImpl->ReturnFromLatent(uiStackID, noneVal);
    }
    return bloaded && bdataValid;
}
}   // namespace f4m_141376bd0
