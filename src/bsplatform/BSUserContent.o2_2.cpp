// Functions of bsplatform/BSUserContent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "havok_base.h"
#include "shared/DynamicMemoryManagementPol.h"

// @f4 0x14256cda0  bsplatform/BSUserContent.cpp:54
extern const char str_empty[];
template<class T,int N,class P> class BSStringT {
    T* data; unsigned short size,capacity;
public:
    bool Set(const T*,size_t);
    BSStringT(const T* initial=str_empty):data(0),size(0),capacity(0){ Set(initial,0); }
    ~BSStringT();
};
typedef BSStringT<char,-1,DynamicMemoryManagementPol> BSString;
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
struct ArrayStorage : BSTArrayHeapAllocator {
    ArrayStorage(){ BSTArrayHeapAllocator_ctor(this); } ~ArrayStorage(){ BSTArrayHeapAllocator_dtor(this); }
};
struct ArrayCount : BSTArrayBase {
    ArrayCount(){ BSTArrayBase_ctor(this); } ~ArrayCount(){ BSTArrayBase_dtor(this); }
};
template<class T> class BSTArray : ArrayStorage, ArrayCount { public: ~BSTArray(); };
namespace BSPlatform {
struct BNetImage { BSString url; union { unsigned long long dims; struct { unsigned width, height; }; }; BNetImage():url(str_empty), dims(0) {} };
enum BNetPlatform : int;
class BSUserContent {
    bool bIsBrief;
    BSString sTitle,sDescription,sAuthorName,sAuthorId,sContentId;
    int iContentId,iEntitlementId; bool bIsPublished,bIsPublic,bIsWIP;
    BSString sLastUpdated;
    int iProjectId,iBranchId,iVersion; uint64_t uiFileSize; float fRating;
    int iRatingCount,iViewCount,iLikeCount,iFollowerCount,iTotalDownloadCount,iWeekDownloadCount;
    BNetImage PreviewImage;
    enum DLC : int; struct ReleaseNote;
    BSTArray<BNetImage> DetailedImages; BSTArray<BNetPlatform> Platforms;
    BSTArray<BSString> Categories,RequiredMods; BSTArray<DLC> RequiredDLC; BSTArray<ReleaseNote> ReleaseNotes;
public: BSUserContent();
};
// src: PC_PDB_2019 0x14256cda0
BSUserContent::BSUserContent():bIsBrief(false),iContentId(0),iEntitlementId(0),bIsPublished(false),bIsPublic(false),bIsWIP(false),iProjectId(-1),iBranchId(-1),iVersion(-1),uiFileSize(0),fRating(0),iRatingCount(0),iViewCount(0),iLikeCount(0),iFollowerCount(0),iTotalDownloadCount(0),iWeekDownloadCount(0),PreviewImage(),sTitle(str_empty),sDescription(str_empty),sAuthorName(str_empty),sAuthorId(str_empty),sContentId(str_empty),sLastUpdated(str_empty) {}
}
