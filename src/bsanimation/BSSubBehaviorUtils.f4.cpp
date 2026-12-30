// Functions of bsanimation/BSSubBehaviorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x1414afc10  bsanimation/BSSubBehaviorUtils.cpp:21
namespace ns_BSSubBehaviorUtils_JoinAnimationPaths {
class BSFixedString {
  const char *data;

public:
  explicit BSFixedString(const char *);
  BSFixedString &operator=(BSFixedString &&);
  ~BSFixedString();
  const char *QString() const;
};


template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->entries + N) {
        page = page->next;
        if (page)
          cur = page->entries;
      }
    }
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  T *EndCursor() const {
    T *e = write;
    if (tail && e >= tail->entries + N) {
      Page *n = tail->next;
      if (n)
        e = n->entries;
    }
    return e;
  }
  iterator end() const { return iterator(EndCursor(), 0); }
  iterator begin() const {
    return read == write ? iterator(EndCursor(), 0)
                         : iterator(head ? read : 0, head);
  }
};

template <class T, int N, class Policy> class BSStringT {
  T buffer[N];
  T *pString;
  unsigned short sLen, sMaxLen;

public:
  BSStringT() : pString(0), sLen(0), sMaxLen(0) { Set("", 0); }
  bool Set(const char *, size_t);
  BSStringT &operator+=(const char *);
  const char *c_str() const { return pString ? pString : ""; }
  unsigned Length() const {
    return sLen == 65535 ? unsigned(strlen(pString)) : sLen;
  }
  void ToLower() {
    if (pString)
      _strlwr_s(pString, sLen + 1);
  }
};
namespace BSSubBehaviorUtils {
// src: PC_PDB_2019 0x1414afc10
bool JoinAnimationPaths(
    const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>
        &arAnimationPathA,
    BSFixedString &arJoinedPath) {
  bool success = false;
  if (arAnimationPathA.count) {
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> joinedPathName;
    auto it = arAnimationPathA.begin(), end = arAnimationPathA.end();
    joinedPathName.Set((*it).QString(), 0);
    ++it;
    for (; it != end; ++it) {
      joinedPathName += "|";
      joinedPathName += (*it).QString();
    }
    joinedPathName.ToLower();
    if (joinedPathName.Length()) {
      arJoinedPath = BSFixedString(joinedPathName.c_str());
      success = true;
    }
  }
  return success;
}
} // namespace BSSubBehaviorUtils
}   // namespace ns_BSSubBehaviorUtils_JoinAnimationPaths

// @f4 0x1414afe30  bsanimation/BSSubBehaviorUtils.cpp:52
struct ScrapBuffer {
    __forceinline ScrapBuffer() {
        BSTObjectArenaScrapAllocBase_ctor();
    }

    void BSTObjectArenaScrapAllocBase_ctor();

    void* data;
};

struct QueryContext {
    __forceinline QueryContext() : head(0), tail(&head), unk38(0), unk40(_mm_setzero_si128()), unk50(0), unk58(0) {}
    __forceinline ~QueryContext() {
        BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor();
    }

    void BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_dtor();

    ScrapBuffer buffer;
    void* head;
    void** tail;
    uint64_t unk38;
    __m128i unk40;
    uint64_t unk50;
    uint32_t unk58;
};

struct QuerySource {
    bool BSSubBehaviorUtils_CreateID_BSTObjectArena(QueryContext* context, void* filter);
    bool BSSubBehaviorUtils_CreateID(void* filter);
};

// Runs the query with a fresh context.
bool QuerySource::BSSubBehaviorUtils_CreateID(void* filter) {
    QueryContext context;
    bool result = BSSubBehaviorUtils_CreateID_BSTObjectArena(&context, filter);
    return result;
}

// @f4 0x1414afeb0  bsanimation/BSSubBehaviorUtils.cpp:63
namespace ns_BSSubBehaviorUtils_CreateID_BSTObjectArena {
template <class CharT, int Size, class AllocPolicy>
class BSStringT {
public:
    BSStringT() : pString(0), usSize(0), usMaxSize(0) {}

    bool Set(const char* apText, size_t aiLength = 0);

    void ToLower() {
        if (pString) {
            _strlwr_s(pString, usSize + 1);
        }
    }

    uint32_t Length() const {
        return usSize == 0xFFFF ? static_cast<uint32_t>(strlen(pString)) : usSize;
    }

    const char* QString() const {
        return pString ? pString : "";
    }

    CharT pBuffer[Size];
    CharT* pString;
    uint16_t usSize;
    uint16_t usMaxSize;
};


template <class T, class Alloc, int PageSize>
class BSTObjectArena : public Alloc {
public:
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

    void* pData;
};

namespace BSCRC32 {
    enum ForceCaseMode {
        kForceCase_None = 0
    };

    unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apData, size_t auiSize, ForceCaseMode aeForceCase = kForceCase_None, unsigned int auiInitialCRC = 0);
}

struct SubgraphIdentifier {
    explicit SubgraphIdentifier(uint64_t aulIdentifier = 0);
    uint64_t ulIdentifier;
};

namespace BSSubBehaviorUtils {
    bool JoinAnimationPaths(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPathA, BSFixedString& arJoinedPath);

    // src: PC_PDB_2019 0x1414afeb0
    bool CreateID(const char* apGraphFilename, const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPathA, SubgraphIdentifier& arIdentifier) {
        union {
            uint64_t ull;
            struct {
                uint32_t uiGraphCRC;
                uint32_t uiPathCRC;
            };
        } returnID;
        returnID.ull = 0;

        if (apGraphFilename) {
            BSStringT<char, 260, FixedLengthMemoryManagementPol> graphName;
            graphName.Set(apGraphFilename, 0);
            graphName.ToLower();
            BSCRC32::GenerateCRC(returnID.uiGraphCRC, graphName.QString(), graphName.Length(), BSCRC32::kForceCase_None, 0);
        }

        BSFixedString joinedPath;
        if (JoinAnimationPaths(arAnimationPathA, joinedPath)) {
            BSCRC32::GenerateCRC(returnID.uiPathCRC, joinedPath.QString(), strlen(joinedPath.QString()), BSCRC32::kForceCase_None, 0);
        }

        arIdentifier = SubgraphIdentifier(returnID.ull);
        return arIdentifier.ulIdentifier != 0;
    }
}
}   // namespace ns_BSSubBehaviorUtils_CreateID_BSTObjectArena
