#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "Scaleform_GFx_Value.h"
#include "MemoryManager.h"
#include <functional>
#include <string.h>

// The fixed categories call the one-argument allocator before construction.
extern void *AllocateDefaultAlignedBytes(size_t aSize);

template <class T, int N> class DynamicMemoryManagementPol {
public:
  static void Deallocate(T *p) { MemoryManager::Instance().Deallocate(p, false); }
};

template <class T, int N, template <class, int> class Pol> class BSStringT;
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The destination string is the receiver of the assignment call.
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *, const char *, size_t);

template <class T, int N, template <class, int> class Pol> class BSStringT : public Pol<T, N> {
public:
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  BSStringT(const T *str) : pString(0), sLen(0), sMaxLen(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(this, str, 0); }
  ~BSStringT() {
    if (pString) {
      Pol<T, N>::Deallocate(pString);
      pString = 0;
    }
  }
  unsigned GetLength() const { return sLen == 65535 ? (unsigned)strlen(pString) : sLen; }
  const T *c_str() const { return pString ? pString : ""; }

  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

// The allocation call passes the policy object first and writes through the third argument.
// @f4-second-body 0x140043110
unsigned __int64 DynamicMemoryManagementPol_char_1_Allocate(DynamicMemoryManagementPol<char, -1> *self, unsigned __int64 uiSize, char *&arpArray) {
  const size_t limit = static_cast<size_t>(-1);
  const size_t size = limit < uiSize ? limit : uiSize;
  arpArray = static_cast<char *>(MemoryManager::Instance().Allocate(size, 0, false));
  return arpArray ? size : 0;
}

// The destination string precedes the source and length limit.
// @f4-second-body 0x140044040
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString *self, const char *apString, unsigned __int64 auiMaxLen) {
  size_t length = apString ? strlen(apString) : 0;
  if (!auiMaxLen)
    auiMaxLen = length + 1;
  else
    ++auiMaxLen;
  char *old = self->pString;
  if (auiMaxLen > self->sMaxLen) {
    size_t capacity = DynamicMemoryManagementPol_char_1_Allocate(self, auiMaxLen, self->pString);
    self->sMaxLen = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
    if (self->sMaxLen < auiMaxLen)
      auiMaxLen = self->sMaxLen;
  }
  if (auiMaxLen <= length)
    length = auiMaxLen - 1;
  if (self->pString) {
    if (apString) {
      if (self->sMaxLen >= 1) {
        size_t copied = self->sMaxLen < length ? self->sMaxLen : length;
        if (apString + length > self->pString && self->pString + copied > apString)
          memmove_s(self->pString, copied, apString, length);
        else
          memcpy_s(self->pString, copied, apString, length);
        self->pString[length] = 0;
        self->sLen = static_cast<unsigned short>(length <= 65535 ? length : 65535);
      } else {
        self->sLen = 0;
      }
    } else if (auiMaxLen) {
      *self->pString = 0;
      self->sLen = 0;
    } else {
      self->pString = 0;
      self->sLen = self->sMaxLen = 0;
    }
    if (old != self->pString && old)
      MemoryManager::Instance().Deallocate(old, false);
  }
  return length != 0;
}

// Appending takes the destination first and returns it by reference.
// @f4-second-body 0x14006e150
BSString &BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(BSString *self, const char *apString) {
  if (apString) {
    size_t added = strlen(apString);
    size_t newLength = self->GetLength() + added;
    if (newLength >= self->sMaxLen) {
      BSStringT_char_1_DynamicMemoryManagementPol_Set(self, self->pString, newLength);
      size_t available = size_t(self->sMaxLen) - 1;
      newLength = newLength < available ? newLength : available;
      added = newLength - self->GetLength();
    }
    if (self->pString) {
      unsigned start = self->GetLength();
      size_t room = self->sMaxLen - size_t(start);
      size_t size = room < added ? room : added;
      if (apString + added > self->pString + start && self->pString + size > apString)
        memmove_s(self->pString + start, size, apString, added);
      else
        memcpy_s(self->pString + start, size, apString, added);
      self->pString[newLength] = 0;
      self->sLen = (unsigned short)(newLength <= 65535 ? newLength : 65535);
    } else
      BSStringT_char_1_DynamicMemoryManagementPol_Set(self, apString, 0);
  }
  return *self;
}

template <> class BSTArray<BSString, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  BSTArray() {}
  ~BSTArray() {
    if (QBuffer()) {
      DestructItems(0, size);
      Deallocate();
      size = 0;
    }
  }
  void DestructItems(unsigned int auiStartIndex, unsigned int auiCount) {
    BSString *pItem = static_cast<BSString *>(QBuffer()) + auiStartIndex;
    for (unsigned int i = 0; i < auiCount; ++i, ++pItem)
      pItem->~BSString();
  }
  BSString &operator[](unsigned int auiIndex) { return static_cast<BSString *>(data)[auiIndex]; }
};

namespace Scaleform {
namespace GFx {
class Value::ObjectInterface {
public:
  virtual ~ObjectInterface();
  void ObjectRelease(Value *val, void *pobj);
  bool GetMember(void *pdata, const char *name, Value *pval, bool isdobj) const;
  bool SetMember(void *pdata, const char *name, const Value &value, bool isdobj);
  bool Invoke(void *pdata, Value *presult, const char *name, const Value *pargs, unsigned __int64 nargs,
              bool isdobj);
  bool PushBack(void *pdata, const Value &value);
  Movie *pMovieRoot;
};

// Release managed values when their scope ends.
class ScopedValue : public Value {
public:
  ScopedValue() {
    pObjectInterface = 0;
    Type = VT_Undefined;
  }
  ScopedValue(int v) {
    pObjectInterface = 0;
    Type = VT_Int;
    mValue.IValue = v;
  }
  ScopedValue(unsigned v) {
    pObjectInterface = 0;
    Type = VT_UInt;
    mValue.UIValue = v;
  }
  ScopedValue(bool v) {
    pObjectInterface = 0;
    Type = VT_Boolean;
    mValue.BValue = v;
  }
  ScopedValue(const char *v) {
    pObjectInterface = 0;
    Type = VT_String;
    mValue.pString = v;
  }
  ~ScopedValue() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const { return ((static_cast<unsigned>(Type) >> 6) & 1) != 0; }
  void ReleaseManagedValue() {
    pObjectInterface->ObjectRelease(this, mValue.pData);
    pObjectInterface = 0;
  }
  bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
  Movie *GetMovie() const { return pObjectInterface->pMovieRoot; }
  bool GetMember(const char *name, Value *pval) const {
    return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
  }
  bool SetMember(const char *name, const Value &val) {
    return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
  }
  bool Invoke(const char *name, Value *presult, const Value *pargs, unsigned __int64 nargs) {
    return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
  }
  bool PushBack(const Value &val) { return pObjectInterface->PushBack(mValue.pData, val); }
};
class Movie {
public:
  void CreateArray(Value *pvalue);
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::ScopedValue;
using Scaleform::GFx::Value;

// The five arguments include a class name, array and count, as in Movie::CreateObject.
extern void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::Movie *self, Value *pvalue, const char *className, const Value *pargs,
                          unsigned nargs);
namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie &arMovie, Value *apDestVal, const char *apInputString);
}

namespace BSPlatform {
enum BNetResult {};
class BSCreation;
typedef std::function<void(BNetResult, unsigned __int64, const BSTArray<BSCreation, BSTArrayHeapAllocator> &)>
    CreationListCallback;
class BSSearchParams {
public:
  BSSearchParams() : iSearchType(1), uiPageSize(500), uiProductId(0) {}
  void AddCategory(const char *apCategory);

  int iSearchType;
  unsigned uiPageSize;
  unsigned uiProductId;
  BSString strText;
  BSString strSort;
  BSTArray<BSString, BSTArrayHeapAllocator> Categories;
};
class BSBethesdaPlatform {
public:
  unsigned __int64 GetPurchasedCreationsListAsync(const BSSearchParams &arSearchParams,
                                                  CreationListCallback aCallback);
  unsigned __int64 GetFeaturedCreationsListAsync(CreationListCallback aCallback);
  unsigned __int64 SearchCreationsAsync(const BSSearchParams &arSearchParams, CreationListCallback aCallback);
};
} // namespace BSPlatform
// The call passes one array of category names and tests the result for zero.
extern int BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListCached(BSPlatform::BSBethesdaPlatform *self,
                         BSTArray<BSString, BSTArrayHeapAllocator> &arCategories);

namespace CreationClub {
enum ASYNC_REQUEST_TYPE { ASYNC_CATEGORY_SEARCH = 9 };
struct AsyncModRequest {
  AsyncModRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 auiRequestId, const char *apContentId)
      : uiRequestId(auiRequestId), eType(aType), eResult(0x145), pContentId(apContentId) {}
  virtual ~AsyncModRequest();
  unsigned __int64 uiRequestId;
  ASYNC_REQUEST_TYPE eType;
  int eResult;
  const char *pContentId;
};
struct CreationListRequest : public AsyncModRequest {
  CreationListRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 auiRequestId, const char *apContentId)
      : AsyncModRequest(aType, auiRequestId, apContentId) {}
  virtual ~CreationListRequest();
  BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> Creations;
};
struct CategorySearchRequest : public CreationListRequest {
  CategorySearchRequest(ASYNC_REQUEST_TYPE aType, unsigned __int64 auiRequestId, const char *apContentId)
      : CreationListRequest(aType, auiRequestId, apContentId), uiCategory(0) {}
  virtual ~CategorySearchRequest();
  unsigned uiCategory;
};
// The two fixed categories call the constructor out of line and use its returned object pointer.
extern CategorySearchRequest *CreationClub_CategorySearchRequest_ctor(void *storage, ASYNC_REQUEST_TYPE type, unsigned __int64 requestId,
                                            const char *contentId);

static inline CategorySearchRequest *CreateCategoryRequest(unsigned __int64 requestId) {
  void *storage = AllocateDefaultAlignedBytes(sizeof(CategorySearchRequest));
  return storage ? CreationClub_CategorySearchRequest_ctor(storage, ASYNC_CATEGORY_SEARCH, requestId, 0) : 0;
}
void AddAsyncRequest_NoCreate(AsyncModRequest *apAddRequest);
void BnetCreationListCallbackFn(BSPlatform::BNetResult aResult, unsigned __int64 auiRequestId,
                                const BSTArray<BSPlatform::BSCreation, BSTArrayHeapAllocator> &arCreations);
void RefreshDownloadedCreationsInfo();
void PopulateCCData();
} // namespace CreationClub

extern BSPlatform::BSBethesdaPlatform *BSTSingletonSDMBase_pinstanceS_BSPlatform; // the platform singleton
extern ScopedValue CreationClub_ManagerObj;                     // the Creation Club menu's root object
extern ScopedValue CreationClub_CreationCategoryArray;                     // its "dataArray"
extern unsigned CreationClub_QueuedActions;                        // menu state flags
extern int CreationClub_ModDataInitState;                             // data load state
extern unsigned CreationClub_DefaultSortOrder;                        // search product id (16)
extern int CreationClub_DefaultNumResults;                             // search page size (500)

// src: PC_PDB_2019 0x140b4ce90
void CreationClub::PopulateCCData() {
  BSTArray<BSString, BSTArrayHeapAllocator> categories;
  if (BSPlatform_BSBethesdaPlatform_GetCreationClubCategoriesListCached(BSTSingletonSDMBase_pinstanceS_BSPlatform, categories) == 0) {
    CreationClub_QueuedActions &= ~2u;
    ScopedValue newObject;
    ScopedValue newArray;
    ScopedValue newString;
    CreationClub_ManagerObj.GetMember("dataArray", &CreationClub_CreationCategoryArray);
    for (unsigned i = 0; i < 3; ++i) {
      Scaleform_GFx_Movie_CreateObject(CreationClub_ManagerObj.GetMovie(), &newObject, 0, 0, 0);
      newObject.SetMember("loaded", ScopedValue(false));
      CreationClub_ManagerObj.GetMovie()->CreateArray(&newArray);
      newObject.SetMember("entries", newArray);
      switch (i) {
      case 0: {
        newObject.SetMember("text", ScopedValue("$Featured"));
        newObject.SetMember("order", ScopedValue(0));
        newObject.SetMember("category", ScopedValue(0u));
        unsigned __int64 uiRequestId = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetFeaturedCreationsListAsync(
            BSPlatform::CreationListCallback(BnetCreationListCallbackFn));
        if (uiRequestId != (unsigned __int64)-1) {
          CategorySearchRequest *pRequest = CreateCategoryRequest(uiRequestId);
          AddAsyncRequest_NoCreate(pRequest);
          if (pRequest)
            pRequest->uiCategory = 0;
        }
        break;
      }
      case 1:
        newObject.SetMember("text", ScopedValue("$Update"));
        newObject.SetMember("order", ScopedValue(1));
        newObject.SetMember("category", ScopedValue(1u));
        break;
      case 2: {
        newObject.SetMember("text", ScopedValue("$Purchased"));
        newObject.SetMember("order", ScopedValue((int)categories.size + 2));
        newObject.SetMember("category", ScopedValue(2u));
        BSPlatform::BSSearchParams params;
        params.uiProductId = CreationClub_DefaultSortOrder;
        params.uiPageSize = CreationClub_DefaultNumResults > 0 ? CreationClub_DefaultNumResults : 1;
        unsigned __int64 uiRequestId = BSTSingletonSDMBase_pinstanceS_BSPlatform->GetPurchasedCreationsListAsync(
            params, BSPlatform::CreationListCallback(BnetCreationListCallbackFn));
        if (uiRequestId != (unsigned __int64)-1) {
          CategorySearchRequest *pRequest = CreateCategoryRequest(uiRequestId);
          AddAsyncRequest_NoCreate(pRequest);
          if (pRequest)
            pRequest->uiCategory = 2;
        }
        break;
      }
      }
      CreationClub_CreationCategoryArray.PushBack(newObject);
    }
    for (unsigned i = 0; i < categories.size; ++i) {
      const BSString &category = categories[i];
      BSString categoryKey("$");
      BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&categoryKey, category.c_str());
      Scaleform_GFx_Movie_CreateObject(CreationClub_ManagerObj.GetMovie(), &newObject, 0, 0, 0);
      newObject.SetMember("loaded", ScopedValue(false));
      CreationClub_ManagerObj.GetMovie()->CreateArray(&newArray);
      newObject.SetMember("entries", newArray);
      UIUtils::CreateManagedString(*CreationClub_ManagerObj.GetMovie(), &newString, categoryKey.c_str());
      newObject.SetMember("text", newString);
      newObject.SetMember("order", ScopedValue((int)(i + 2)));
      newObject.SetMember("category", ScopedValue(i + 3));
      CreationClub_CreationCategoryArray.PushBack(newObject);
      BSPlatform::BSSearchParams params;
      params.AddCategory(category.c_str());
      params.uiProductId = CreationClub_DefaultSortOrder;
      params.uiPageSize = CreationClub_DefaultNumResults > 0 ? CreationClub_DefaultNumResults : 1;
      unsigned __int64 uiRequestId =
          BSTSingletonSDMBase_pinstanceS_BSPlatform->SearchCreationsAsync(params, BSPlatform::CreationListCallback(BnetCreationListCallbackFn));
      if (uiRequestId != (unsigned __int64)-1) {
        void *storage = MemoryManager::Instance().Allocate(sizeof(CategorySearchRequest), 0, false);
        CategorySearchRequest *pRequest =
            new (storage) CategorySearchRequest(ASYNC_CATEGORY_SEARCH, uiRequestId, 0);
        AddAsyncRequest_NoCreate(pRequest);
        if (pRequest)
          pRequest->uiCategory = i + 3;
      }
    }
    CreationClub_ManagerObj.Invoke("SortDataArray", 0, 0, 0);
  }
  RefreshDownloadedCreationsInfo();
  CreationClub_ModDataInitState = 1;
}
