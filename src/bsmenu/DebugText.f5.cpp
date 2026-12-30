// Functions of bsmenu/DebugText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "shared/BSTIteratorBase.h"
#include "shared/IDebugText.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/NiColorA.h"
#include "MemoryManager.h"

// @f4 0x14211afc0  bsmenu/DebugText.cpp:539
namespace ns_DebugText_ClearText {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (DEBUGTEXT_JUSTIFY)
enum DEBUGTEXT_JUSTIFY
{
    DEBUGTEXT_JUSTIFY_LEFT = 0
};


// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>; Set bound in the shared map)
template <class CharT, int N, class Policy>
class BSStringT
{
public:
    bool Set(const CharT* apText, unsigned __int64 auiLength = 0);

    CharT* pString;
    unsigned short usLen;
    unsigned short usMax;
};

// src: reasoned (the text's on-screen object; slot 3 (+0x18) takes the new text and its length, -1 = to the terminator)
class DrawText
{
public:
    virtual ~DrawText();
    virtual void unknown_1();
    virtual void unknown_2();
    virtual void SetText(const char* apText, __int64 aiLength);
};

// src: reasoned layout (one printed text: position, justification, the text at +0x18, its display object at +0x40)
struct DebugTextData
{
    float fXPos;                    // 0x00
    float fYPos;                    // 0x04
    DEBUGTEXT_JUSTIFY eJustify;     // 0x08
    unsigned char pad0c[0x0c];
    BSStringT<char, -1, DynamicMemoryManagementPol> sText;   // 0x18
    unsigned char pad28[0x18];
    DrawText* pDisplay;     // 0x40
};

// src: modding community, typed view of the array allocator
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator : public BSTIteratorBase
    {
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        T* pItem;
    };
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (NiTList<T>: head, tail, allocator; only its size matters here)
template <class T>
class NiTList
{
public:
    void* pHead;
    void* pTail;
    void* pAllocator;
};


// src: PC_PDB_2019 (DebugText, 0x60 bytes)
class DebugText : public IDebugText
{
public:
    // src: reasoned layout (a printed line: its text data)
    struct sPrintData
    {
        DebugTextData* pData;
    };

    virtual bool ClearText(int aiXPos, int aiYPos, DEBUGTEXT_JUSTIFY aeJustify);

    NiTList<DebugTextData*> xFloatingTextList;      // 0x08
    BSTArray<sPrintData*> xPrintData;               // 0x20
    BSSpinLock PrintLock;                           // 0x38
    int iFontHeight;                                // 0x40
    int iHeight[3];                                 // 0x44
    int iXLocation[3];                              // 0x50
};

// src: reasoned name, the closure of the clearing lambda (captures aiXPos, aiYPos, aeJustify and btextCleared by
// reference; takes the element by value)
struct ClearTextFunctor
{
    BSContainer::ForEachResult operator()(DebugText::sPrintData* apPrint) const
    {
        // Q14: every access spelled through apPrint->pData (a pData local drops the game's dead copy of the pointer)
        if (apPrint->pData && static_cast<float>(aiXPos) == apPrint->pData->fXPos && static_cast<float>(aiYPos) == apPrint->pData->fYPos && apPrint->pData->eJustify == aeJustify)
        {
            if (apPrint->pData->pDisplay)
                apPrint->pData->pDisplay->SetText("", -1);
            apPrint->pData->sText.Set("");
            btextCleared = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
    int& aiXPos;
    int& aiYPos;
    DEBUGTEXT_JUSTIFY& aeJustify;
    bool& btextCleared;
};

// src: PC_PDB_2019 0x14211afc0
bool DebugText::ClearText(int aiXPos, int aiYPos, DEBUGTEXT_JUSTIFY aeJustify)
{
    BSAutoLock<BSSpinLock> kLock(PrintLock);
    bool btextCleared = false;
    ClearTextFunctor kClear = {aiXPos, aiYPos, aeJustify, btextCleared};
    xPrintData.ForEach(kClear);
    return btextCleared;
}
}   // namespace ns_DebugText_ClearText

// @f4 0x14211b2f0  bsmenu/DebugText.cpp:621
namespace ns_DebugText_Print_float {
struct DrawText {
  virtual void Destroy();
  virtual void AddRef();
  virtual void Release();
  virtual void SetText(const char *, size_t);
};
class NiNode;
struct DebugTextData {
  float fX, fY;
  int iJustify;
  NiNode* spNode;
  char pText[16];
  float fDie;
  NiColorA Color;
  DrawText *pDrawText;
  DebugTextData();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned etMemContextS;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void ResizeDrawText(DrawText &, float, float, int);
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *, const char *, size_t);
extern DrawText *CreateDrawText(const char *, float, float, int);
static inline void *allocate(size_t size) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), size,
                       0, false);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(etMemContextS) {
    etMemContextS = next;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class DebugText : public IDebugText {
  struct sPrintData {
    DebugTextData *pTextData;
    int eType, iIndex, iLineNumber;
    float fDie;
    int iFont;
  };
  char xFloatingTextList[24];
  struct PrintArray : BSTArrayHeapAllocator, BSTArrayBase {
    sPrintData *operator[](unsigned i) const {
      return static_cast<sPrintData **>(data)[i];
    }
    void push_back(sPrintData *const &record) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      unsigned index = AddUninitialized(functor, capacity, sizeof(record));
      if (index != ~0u)
        new (&static_cast<sPrintData **>(data)[index]) sPrintData *(record);
    }
  } xPrintData;
  BSSpinLock PrintLock;
  int iFontHeight, iHeight[3], iXLocation[3];

public:
  static void SetColor(DebugTextData &, const NiColorA *);
  int Print(const char *, float, float, int, int, float, int, const NiColorA *);
};
// src: PC_PDB_2019 0x14211b2f0
int DebugText::Print(const char *apText, float afX, float afY, int aiJustify,
                     int aiLine_num, float afDie, int aiFont,
                     const NiColorA *apColor) {
  bool found = false;
  MemoryContext context(7);
  {
    BSAutoLock<BSSpinLock> guard(PrintLock);

    for (unsigned i = 0; !found && i < xPrintData.size; ++i) {
      if (xPrintData[i]->pTextData->fX == afX &&
          xPrintData[i]->pTextData->fY == afY &&
          xPrintData[i]->pTextData->iJustify == aiJustify) {
        xPrintData[i]->pTextData->pDrawText->SetText(apText, ~size_t(0));
        ResizeDrawText(*xPrintData[i]->pTextData->pDrawText, afX, afY,
                      aiJustify);
        BSStringT_char_1_DynamicMemoryManagementPol_Set(xPrintData[i]->pTextData->pText, apText, 0);
        xPrintData[i]->eType = 1;
        xPrintData[i]->iLineNumber = aiLine_num;
        xPrintData[i]->fDie = afDie;
        xPrintData[i]->iFont = aiFont;
        SetColor(*xPrintData[i]->pTextData, apColor);
        found = true;
      }
    }
    if (!found) {
      DebugTextData *data = new (allocate(sizeof(DebugTextData))) DebugTextData;
      BSStringT_char_1_DynamicMemoryManagementPol_Set(data->pText, apText, 0);
      data->fX = afX;
      data->fY = afY;
      data->iJustify = aiJustify;
      data->pDrawText = CreateDrawText(apText, afX, afY, aiJustify);
      SetColor(*data, apColor);
      sPrintData *record =
          static_cast<sPrintData *>(allocate(sizeof(sPrintData)));
      record->pTextData = data;
      record->eType = 1;
      record->iLineNumber = aiLine_num;
      record->fDie = afDie;
      record->iFont = aiFont;
      xPrintData.push_back(record);
    }
  }
  return 0;
}
}   // namespace ns_DebugText_Print_float
