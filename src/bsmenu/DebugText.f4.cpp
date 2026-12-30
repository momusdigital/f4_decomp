// Functions of bsmenu/DebugText in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <algorithm>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include <string.h>
#include "Setting.h"
#include "shared/IDebugText.h"
#include "shared/NiColorA.h"
#include "NiPointer.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"

// @f4 0x14211a5d0  bsmenu/DebugText.cpp:121
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DebugText_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

namespace Scaleform
{
namespace GFx
{
class DrawText;
}
}

template<class T, int N>
class DynamicMemoryManagementPol
{
protected:
    // src: PC_PDB_2019 0x140043110
    size_t Allocate(size_t count, T*& buffer)
    {
        const size_t limit = static_cast<size_t>(N);
        count = count > limit ? limit : count;
        buffer = static_cast<T*>(MemoryManager::Instance().Allocate(count * sizeof(T), 0, false));
        return buffer ? count : 0;
    }
};

template<class T, int N, template<class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    // src: PC_PDB_2019 0x140044040
    bool Set(const T* source, size_t requested = 0)
    {
        size_t length = source ? strlen(source) : 0;
        size_t count = (requested ? requested : length) + 1;
        T* oldString = pString;
        if (count > sMaxLen) {
            const size_t allocated = this->Allocate(count, pString);
            const size_t capacity = static_cast<unsigned short>(allocated <= 0xffff ? allocated : 0xffff);  // Q14: widen the clamped capacity for the length comparison.
            sMaxLen = static_cast<unsigned short>(capacity);
            count = capacity < count ? capacity : count;
        }
        if (count <= length)
            length = count - 1;

        if (pString) {
            if (source) {
                if (sMaxLen) {
                    const size_t copySize = sMaxLen < length ? sMaxLen : length;
                    if (pString < source + length && source < pString + copySize)
                        memmove_s(pString, sMaxLen, source, length);
                    else
                        memcpy_s(pString, sMaxLen, source, length);
                    pString[length] = 0;
                    sLen = static_cast<unsigned short>(length <= 0xffff ? length : 0xffff);
                } else {
                    sLen = 0;
                }
            } else if (count) {
                pString[0] = 0;
                sLen = 0;
            } else {
                pString = 0;
                sLen = 0;
                sMaxLen = 0;
            }
            if (oldString != pString && oldString)
                MemoryManager::Instance().Deallocate(oldString, false);
        }
        return length != 0;
    }

private:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

struct DebugTextData
{
    float fUnknown0;  // meaning unknown
    float fUnknown4;  // meaning unknown
    uint32_t uiUnknown8;  // meaning unknown
    NiRefObject* pUnknown10;  // meaning unknown
    BSStringT<char, -1, DynamicMemoryManagementPol> sUnknown18;  // meaning unknown
    float fUnknown28;  // meaning unknown
    // The four color channels are read and written by DebugText::SetColor.
    NiColorA kUnknown2C;  // meaning unknown
    // DebugText::SetColor dispatches through this draw-text object.
    Scaleform::GFx::DrawText* pUnknown40;  // meaning unknown
};

extern "C" DebugTextData pDebugTextList[200];

template<class T> class NiTListItem;

template<class T>
class NiTList
{
public:
    NiTList()
    {
        uiUnknown10 = 0;  // Q14: initialize the count before the list links.
        pUnknown0 = 0;
        pUnknown8 = 0;
    }
private:
    NiTListItem<T>* pUnknown0;  // meaning unknown
    NiTListItem<T>* pUnknown8;  // meaning unknown
    unsigned int uiUnknown10;  // meaning unknown
};

class IDebugText
{
public:
    virtual ~IDebugText();
    virtual void Reset() = 0;
};

class DebugText : public IDebugText
{
public:
    DebugText();
    void Reset() override;

private:
    struct sPrintData;
    NiTList<DebugTextData*> xFloatingTextList;
    BSTArray<sPrintData*, BSTArrayHeapAllocator> xPrintData;
    BSSpinLock PrintLock;
    int iFontHeight;
    int iHeight[3];  // Coordinate array from the class layout.
    int iXLocation[3];  // Coordinate array from the class layout.
};

// src: PC_PDB_2019 0x14211a5d0
DebugText::DebugText()
{
    PrintLock.owningThread = 0;
    PrintLock.lockCount = 0;
    PrintLock;  // Q14: retain the read of the initialized lock.
    for (int index = 0; index < 200; ++index) {
        DebugTextData* entry = &pDebugTextList[index];
        entry->fUnknown0 = 0.0f;
        entry->fUnknown4 = 0.0f;
        entry->uiUnknown8 = 0;
        NiRefObject*& pointer = entry->pUnknown10;  // Q14: keep the pointer load after the entry clears.
        if (NiRefObject* object = pointer) {
            pointer = 0;
            object->DecRefCount();
        }

        entry->sUnknown18.Set(0);

        entry->fUnknown28 = -1.0f;
    }

    iFontHeight = 0;
    std::fill_n(reinterpret_cast<unsigned char*>(iHeight), sizeof iHeight, static_cast<unsigned char>(0));  // Q14: keep the font-height store separate.
    std::fill_n(reinterpret_cast<unsigned char*>(iXLocation), sizeof iXLocation, static_cast<unsigned char>(0));  // Q14: preserve the separate array clears.
    DebugText::Reset();
}
}   // namespace ns_DebugText_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14211a760  bsmenu/DebugText.cpp:145
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DebugText_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

class NiAVObject;

class NiNode : public NiRefObject
{
public:
	virtual void GetRTTI();
	virtual void Unk_03();
	virtual void Unk_04();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled();
	virtual void GetObjectByName();
	virtual void SetSelectiveUpdateFlags();
	virtual void UpdateDownwardPass();
	virtual void UpdateSelectedDownwardPass();
	virtual void UpdateRigidDownwardPass();
	virtual void UpdateWorldBound();
	virtual void UpdateWorldData();
	virtual void UpdateTransformAndBounds();
	virtual void UpdateTransforms();
	virtual void PreAttachUpdate();
	virtual void PostAttachUpdate();
	virtual void OnVisible();
	virtual void AttachChild();
	virtual void InsertChildAt();
	virtual void Unk_3C();
	virtual void DetachChild(NiAVObject* apChild);
};

class NiAVObject : public NiRefObject
{
public:
	NiNode* GetParent() const { return m_pkParent; }

	void* pUnk10;
	NiTimeController* pUnk18;
	NiExtraDataContainer* pUnk20;
	NiNode* m_pkParent;
};


struct DebugTextData
{
	~DebugTextData();
	static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

	void* pUnk00;
	void* pUnk08;
	NiPointer<NiAVObject> spTextNode;
};

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
	static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

	NiTListItem* m_pkNext;
	NiTListItem* m_pkPrev;
	T m_element;
};

template <class T>
class DFALL
{
public:
	void Deallocate(T* apItem) { delete apItem; }

	unsigned int m_uiCount;
};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
	~NiTPointerListBase() { RemoveAll(); }

	void RemoveAll();
	T RemoveTail();

	NiTListIterator GetHeadPos() const { return m_pkHead; }
	const T& GetNext(NiTListIterator& kPos) const
	{
		const T& element = ((NiTListItem<T>*)kPos)->m_element;
		kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
		return element;
	}
	void DeleteItem(NiTListItem<T>* pkItem)
	{
		pkItem->m_element = 0;
		m_kAllocator.Deallocate(pkItem);
	}
	NiTListIterator FindPos(const T element, NiTListIterator kStart = 0) const
	{
		if (kStart == 0)
			kStart = GetHeadPos();
		while (kStart)
		{
			NiTListIterator kPos = kStart;
			if (element == GetNext(kStart))
				return kPos;
		}
		return 0;
	}
	T RemoveHead()
	{
		NiTListItem<T>* pkNode = m_pkHead;
		m_pkHead = m_pkHead->m_pkNext;
		if (m_pkHead)
			m_pkHead->m_pkPrev = 0;
		else
			m_pkTail = 0;
		T element = pkNode->m_element;
		DeleteItem(pkNode);
		m_kAllocator.m_uiCount--;
		return element;
	}
	T RemovePos(NiTListIterator& kPos)
	{
		NiTListItem<T>* pkNode = (NiTListItem<T>*)kPos;
		if (pkNode == m_pkHead)
		{
			kPos = pkNode->m_pkNext;
			return RemoveHead();
		}
		if (pkNode == m_pkTail)
		{
			kPos = 0;
			return RemoveTail();
		}
		NiTListItem<T>* pkPrev = pkNode->m_pkPrev;
		NiTListItem<T>* pkNext = pkNode->m_pkNext;
		kPos = pkNext;
		if (pkPrev)
			pkPrev->m_pkNext = pkNext;
		if (pkNext)
			pkNext->m_pkPrev = pkPrev;
		T element = pkNode->m_element;
		DeleteItem(pkNode);
		m_kAllocator.m_uiCount--;
		return element;
	}
	T Remove(const T element)
	{
		NiTListIterator kPos = FindPos(element);
		return kPos ? RemovePos(kPos) : element;
	}

	NiTListItem<T>* m_pkHead;
	NiTListItem<T>* m_pkTail;
	TheAllocator m_kAllocator;
};

template <class T>
class NiTList : public NiTPointerListBase<DFALL<NiTListItem<T> >, T>
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		if (data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

class IDebugText
{
public:
	virtual ~IDebugText() {}
};

class DebugText : public IDebugText
{
public:
	struct sPrintData;

	virtual ~DebugText();
	void DeleteAllDebugText();

	NiTList<DebugTextData*> xFloatingTextList;
	BSTArray<sPrintData*, BSTArrayHeapAllocator> xPrintData;
	BSSpinLock PrintLock;
	int iFontHeight;
	int iHeight[3];
	int iXLocation[3];
};

// src: PC_PDB_2019 0x14211a760
DebugText::~DebugText()
{
	DeleteAllDebugText();

	NiTListIterator kPos = xFloatingTextList.GetHeadPos();
	while (kPos)
	{
		DebugTextData* pData = xFloatingTextList.GetNext(kPos);
		if (pData->spTextNode->GetRefCount() > 2)
		{
			pData->spTextNode->GetParent()->DetachChild(pData->spTextNode);
			pData->spTextNode = 0;
		}
		delete xFloatingTextList.Remove(pData);
	}
}
}   // namespace ns_DebugText_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14211b100  bsmenu/DebugText.cpp:572
namespace ns_DebugText_Print {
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
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *, const char *, size_t);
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
  int Print(const char *apText, int aiIndex);
};
// src: PC_PDB_2019 0x14211b100
int DebugText::Print(const char *apText, int aiIndex) {
  bool found = false;
  MemoryContext context(7);
  {
    BSAutoLock<BSSpinLock> guard(PrintLock);

    for (unsigned i = 0; !found && i < xPrintData.size; ++i) {
      if (xPrintData[i]->iIndex == aiIndex) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(xPrintData[i]->pTextData->pText, apText, 0);
        found = true;
        xPrintData[i]->eType = 0;
      }
    }
    if (!found) {
      DebugTextData *data = new (allocate(sizeof(DebugTextData))) DebugTextData;
      BSStringT_char_1_DynamicMemoryManagementPol_Set(data->pText, apText, 0);
      sPrintData *record =
          static_cast<sPrintData *>(allocate(sizeof(sPrintData)));
      record->iIndex = aiIndex;
      record->pTextData = data;
      record->eType = 0;
      xPrintData.push_back(record);
    }
  }
  return aiIndex;
}
}   // namespace ns_DebugText_Print

// @f4 0x14211b620  bsmenu/DebugText.cpp:288
namespace ns_DebugText_DeleteAllDebugText {
class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager singleton buffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace Scaleform {
void* GetCurrentThreadId();
class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    void Release() const;
    int RefCount;
};
template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
    C* pObject;
};
namespace GFx {
class DrawText : public RefCountNTSImpl {
};
class DrawTextManager : public RefCountNTSImpl {
public:
    void SetCaptureThread(void* captureThreadId);
};
}
}

class BSScaleformManager {
public:
    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& arspManager);
};
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;   // BSScaleformManager::pinstanceS

class DebugTextData {
public:
    ~DebugTextData();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spNode_m_pObject;
    uint64_t pText_pString;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Scaleform::GFx::DrawText* pText;   // 40
};

class DebugText : public IDebugText {
public:
    struct sPrintData {
        DebugTextData* pData;
    };
    struct PrintArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        sPrintData*& operator[](uint32_t i) { return static_cast<sPrintData**>(data)[i]; }
        void clear() {
            if (data) {
                Deallocate();
                size = 0;
            }
        }
    };
    void DeleteAllDebugText();
    uint64_t xFloatingTextList_m_pkHead;
    uint64_t xFloatingTextList_m_pkTail;
    uint64_t unk18;
    PrintArray xPrintData;   // 20
    BSSpinLock PrintLock;    // 38
};

// src: PC_PDB_2019 0x14211b620
void DebugText::DeleteAllDebugText() {
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> textManager;
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->GetTextManager(textManager);
    textManager->SetCaptureThread(Scaleform::GetCurrentThreadId());
    for (uint32_t i = 0; i < xPrintData.size; ++i) {
        xPrintData[i]->pData->pText->Release();
        DebugTextData* pData = xPrintData[i]->pData;
        if (pData) {
            pData->~DebugTextData();
            GetMemoryManager().Deallocate(pData, false);
        }
        sPrintData* pPrint = xPrintData[i];
        GetMemoryManager().Deallocate(pPrint, false);
    }
    xPrintData.clear();
}
}   // namespace ns_DebugText_DeleteAllDebugText

// @f4 0x14211b9b0  bsmenu/DebugText.cpp:306
namespace ns_DebugText_ScaleformDisplayDebugText {
namespace Scaleform
{
class RefCountVImpl
{
public:
    void AddRef();
    void Release();
};

class RefCountNTSImpl
{
public:
    void Release() const;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }

    C* pObject;
};

void* GetCurrentThreadId();

namespace Render
{
class Viewport
{
public:
    Viewport(int bw, int bh, int left, int top, int w, int h, unsigned int flags = 0)
        : BufferWidth(bw), BufferHeight(bh), Left(left), Top(top), Width(w), Height(h), Flags(flags)
    {
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
    }

    int BufferWidth;
    int BufferHeight;
    int Left;
    int Top;
    int Width;
    int Height;
    int ScissorLeft;
    int ScissorTop;
    int ScissorWidth;
    int ScissorHeight;
    unsigned int Flags;
};

class TreeRoot;

namespace ContextImpl
{
class RTHandle
{
public:
    class HandleData : public RefCountVImpl
    {
    };

    ~RTHandle();

    Ptr<HandleData> pData;
};

template <class T>
class DisplayHandle : public RTHandle
{
};
}
}

namespace GFx
{
class DrawTextManager : public RefCountNTSImpl
{
public:
    void SetCaptureThread(void* captureThreadId);
    void SetViewport(const Render::Viewport& viewport);
    void Capture(bool onChangeOnly);
    const Render::ContextImpl::DisplayHandle<Render::TreeRoot>& GetDisplayHandle() const;
};
}
}

class BSScaleformRenderer
{
public:
    bool DisplayMovie(Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot>& ahMovieDisplay, bool abClear);
};

class BSScaleformManager
{
public:
    virtual ~BSScaleformManager();

    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& aspTextManager);

    uint64_t uiUnknown08;             // meaning unknown
    uint64_t uiUnknown10;             // meaning unknown
    BSScaleformRenderer* pRenderer;   // name is a guess
};

extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;   // BSScaleformManager::pinstanceS
extern int BSGraphics_gState_uiBackBufferWidth;                   // screen width (guess)
extern int BSGraphics_gState_uiBackBufferHeight;                   // screen height (guess)

template <class T>
class NiTList
{
public:
    void* m_pkHead;            // list item type not needed here
    void* m_pkTail;
    unsigned int m_uiCount;
};


struct DebugTextData;

class DebugText : public IDebugText
{
public:
    struct sPrintData;

    static DebugText* Instance(bool abCreate);
    static void ScaleformDisplayDebugText();

    NiTList<DebugTextData*> xFloatingTextList;
    BSTArray<sPrintData*, BSTArrayHeapAllocator> xPrintData;
    BSSpinLock PrintLock;
};

// src: PC_PDB_2019 0x14211b9b0
void DebugText::ScaleformDisplayDebugText()
{
    DebugText* pDebugText = Instance(true);
    if (pDebugText) {
        BSAutoLock<BSSpinLock> lock(pDebugText->PrintLock);
        Scaleform::Ptr<Scaleform::GFx::DrawTextManager> textManager;
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->GetTextManager(textManager);
        Scaleform::Render::Viewport viewport(BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight, 0, 0, BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight);
        textManager->SetCaptureThread(Scaleform::GetCurrentThreadId());
        textManager->SetViewport(viewport);
        textManager->Capture(true);
        Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> htextDisplay = textManager->GetDisplayHandle();
        BSTSingletonSDMBase_pinstanceS_BSScaleformManager->pRenderer->DisplayMovie(htextDisplay, true);
    }
}
}   // namespace ns_DebugText_ScaleformDisplayDebugText

// @f4 0x14211bee0  bsmenu/DebugText.cpp:211
namespace ns_ResizeDrawText {
namespace Scaleform
{
// src: Scaleform SDK (MemoryHeap; Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void Free(void* apMem);
};

// src: Scaleform SDK (Memory::pGlobalHeap 0x146577eb0)
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void Free(void* apMem) { pGlobalHeap->Free(apMem); }
};

// src: Scaleform SDK (String: tagged pointer to reference-counted DataDesc)
class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Memory::Free(this);
        }

        unsigned __int64 Size;   // 0x00
        volatile long RefCount;  // 0x08
    };

    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3)); }

    unsigned __int64 HeapTypeBits;
};

// src: PC_PDB_2019 (RefCountNTSImpl: vtable, then count; Release 0x14210ecb0)
class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

    int RefCount;   // 0x08
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const;
    void Release() const;
};

template <class C, int Stat>
class RefCountBaseNTS : public RefCountNTSImpl
{
};

// src: Scaleform SDK (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }

    C* pObject;
};

namespace Render
{
// src: Scaleform SDK (Render::Size<T>)
template <class T>
class Size
{
public:
    Size() : Width(0), Height(0) {}
    Size(T aWidth, T aHeight) : Width(aWidth), Height(aHeight) {}
    Size(const Size<T>& arSize) : Width(arSize.Width), Height(arSize.Height) {}

    T Width;
    T Height;
};

// src: Scaleform SDK (Render::Point<T>)
template <class T>
class Point
{
public:
    Point() : x(0), y(0) {}
    Point(T aX, T aY) : x(aX), y(aY) {}

    T x;
    T y;
};

// src: Scaleform SDK (Render::Rect<T>)
template <class T>
class __declspec(align(16)) Rect
{
public:
    Rect() : x1(0), y1(0), x2(0), y2(0) {}
    Rect(T aLeft, T aTop, T aRight, T aBottom) : x1(aLeft), y1(aTop), x2(aRight), y2(aBottom) {}
    Rect(T aLeft, T aTop, const Size<T>& arSize) : x1(aLeft), y1(aTop), x2(aLeft + arSize.Width), y2(aTop + arSize.Height) {}
    void SetTopLeft(const Point<T>& arPt) { x1 = arPt.x; y1 = arPt.y; }
    void SetSize(const Size<T>& arSize) { x2 = x1 + arSize.Width; y2 = y1 + arSize.Height; }

    T x1;
    T y1;
    T x2;
    T y2;
};
}

namespace GFx
{
// src: PC_PDB_2019 (class DrawText, 16 bytes; virtual slots from DrawTextImpl's vtable)
class DrawText : public RefCountBaseNTS<DrawText, 325>
{
public:
    enum Alignment
    {
        Align_Left = 0,
        Align_Default = Align_Left,
        Align_Right = 1,
        Align_Center = 2,
        Align_Justify = 3
    };

    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual String GetText() const;                                  // 0x20
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void SetRect(const Render::Rect<float>& arViewRect);      // 0x98
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void SetAlignment(Alignment aAlignment);                 // 0xe8
};

// src: PC_PDB_2019 (DrawTextManager::GetTextExtent 0x1422ec0e0)
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, 325>
{
public:
    struct TextParams;
    Render::Size<float> GetTextExtent(const String& arString, float afWidth, const TextParams* apTextParams);
};
}
}

// src: PC_PDB_2019 (BSScaleformManager::GetTextManager 0x142110df0)
class BSScaleformManager
{
public:
    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& arManager);
};

// BSScaleformManager singleton pointer (0x1458de410)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

// src: PC_PDB_2019 0x14211bee0
void ResizeDrawText(Scaleform::GFx::DrawText& arText, float afX, float afY, int aiJustify)
{
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> sptextManager;
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->GetTextManager(sptextManager);
    Scaleform::Render::Size<float> textExtent = sptextManager->GetTextExtent(arText.GetText(), 0.0f, 0);
    Scaleform::Render::Rect<float> textRect;
    // Q14: Point<float> local gives struct-field operand order matching addss xmm6,[rsp+0x80] and /fp:fast subss +0.5f
    Scaleform::Render::Point<float> textPos(afX, afY);

    switch (aiJustify)
    {
    case 1:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Left);
        break;
    case 2:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Center);
        textPos.x -= textExtent.Width * 0.5f;
        break;
    case 3:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Right);
        textPos.x -= textExtent.Width;
        break;
    default:
        arText.SetAlignment(Scaleform::GFx::DrawText::Align_Left);
        break;
    }

    textRect.SetTopLeft(textPos);
    textRect.SetSize(textExtent);
    arText.SetRect(textRect);
}
}   // namespace ns_ResizeDrawText

// @f4 0x14211c040  bsmenu/DebugText.cpp:251
namespace ns_CreateDrawText {
namespace Scaleform {
class MemoryHeap {
    struct VTable {
        void* allocationMethods[12];
        void (*Free)(MemoryHeap* heap, void* memory);
    };
    const VTable* methods;

public:
    void Free(void* memory) { methods->Free(this, memory); }
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
    struct DataDesc {
        size_t size;
        volatile long refCount;
    };
    uintptr_t taggedData;

public:
    String(const String& other);

    ~String() {
        DataDesc* data = reinterpret_cast<DataDesc*>(taggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->refCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(data);
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

template <class T>
class Ptr {
public:
    Ptr() : pointer(nullptr) {}

    ~Ptr() {
        if (pointer) {
            pointer->Release();
        }
    }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

namespace Render {
template <class T>
class Rect {
public:
    T x1;
    T y1;
    T x2;
    T y2;
};

template <>
class Rect<float> {
public:
    Rect() : coordinates(_mm_setzero_ps()) {}

private:
    union {
        __m128 coordinates;
        struct {
            float x1;
            float y1;
            float x2;
            float y2;
        };
    };
};
}

namespace GFx {
class DrawText;

class DrawTextManager : public RefCountNTSImpl {
public:
    enum Align { Align_Left };
    enum VAlign { VAlign_Top };
    enum FontStyleType { Normal };

    struct TextParams {
        unsigned int textColor;
        Align horizontalAlignment;
        VAlign verticalAlignment;
        FontStyleType fontStyle;
        float fontSize;
        String fontName;
        bool underline;
        bool multiline;
        bool wordWrap;
    };

    const TextParams& GetDefaultTextParams() const;
    DrawText* CreateText(const char* text, const Render::Rect<float>& bounds,
                         const TextParams* params, unsigned int depth);
};
}
}

class BSScaleformManager {
public:
    void GetTextManager(Scaleform::Ptr<Scaleform::GFx::DrawTextManager>& manager);
};

extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

void ResizeDrawText(Scaleform::GFx::DrawText& text, float width, float height, int alignment);

// src: PC_PDB_2019 0x14211c040
Scaleform::GFx::DrawText* CreateDrawText(const char* apText, float afX, float afY, int aiJustify) {
    Scaleform::Ptr<Scaleform::GFx::DrawTextManager> sptextManager;
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->GetTextManager(sptextManager);
    const Scaleform::GFx::DrawTextManager::TextParams param = sptextManager->GetDefaultTextParams();
    Scaleform::Render::Rect<float> rect;
    Scaleform::GFx::DrawText* drawText = sptextManager->CreateText(apText, rect, &param, UINT32_MAX);
    ResizeDrawText(*drawText, afX, afY, aiJustify);
    return drawText;
}
}   // namespace ns_CreateDrawText

// @f4 0x14211c350  bsmenu/DebugText.cpp:64
namespace ns_DebugTextData_ctor {
extern unsigned __int64 DynamicMemoryManagementPol_char_1_Allocate(void *, unsigned __int64, char *&);
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
  ~MemoryContext() { etMemContextS = previous; }
};

template <class T, int N> class DynamicMemoryManagementPol {};
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N> {
public:
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  __forceinline void SetEmpty() {
    char *old = pString;
    size_t count = 1;
    if (count > sMaxLen) {
      size_t allocated = DynamicMemoryManagementPol_char_1_Allocate(this, count, pString);
      sMaxLen = static_cast<unsigned short>(allocated <= 0xffff ? allocated : 0xffff);
      if (sMaxLen < count)
        count = sMaxLen;
    }
    if (pString) {
      if (count) {
        pString[0] = 0;
        sLen = 0;
      } else {
        pString = 0;
        sLen = sMaxLen = 0;
      }
      if (old != pString && old)
        MemoryManager::Instance().Deallocate(old, false);
    }
  }
  T *pString;
  unsigned short sLen, sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class NiColorA {
public:
  NiColorA() : r(0), g(0), b(0), a(0) {}
  float r, g, b, a;
};
namespace Scaleform { namespace GFx { class DrawText; } }

class DebugTextData {
public:
  DebugTextData();
  float fX, fY;
  int iJustify;
  NiPointer<NiNode> spNode;
  BSString pText;
  float fDie;
  NiColorA Color;
  Scaleform::GFx::DrawText *pDrawText;
};

// src: PC_PDB_2019 0x14211c350
DebugTextData::DebugTextData() {
  MemoryContext context(7);
  fX = 0.0f;
  fY = 0.0f;
  iJustify = 0;
  spNode = 0;
  pText.SetEmpty();
  fDie = -1.0f;
  pDrawText = 0;
}
}   // namespace ns_DebugTextData_ctor

// @f4 0x14211c590  bsmenu/DebugText.cpp:65
namespace ns_DebugTextData_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 uiSize, T*& rpBuffer);

    void Deallocate(T*& rpBuffer)
    {
        T* pBuffer = rpBuffer;
        if (pBuffer)
        {
            MemoryManager::GetSingleton().Deallocate(pBuffer, false);
            rpBuffer = 0;
        }
    }
};

template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    __forceinline ~BSStringT()
    {
        Set("", 0);
        this->Deallocate(pString);
    }

    __forceinline bool Set(const T* apString, unsigned int auiLength)
    {
        T* pOld = pString;
        unsigned __int64 uiLength = auiLength ? auiLength : (apString ? strlen(apString) : 0);
        unsigned __int64 uiRequired = uiLength + 1;
        if (uiRequired > sMaxLen)
        {
            unsigned __int64 uiAllocated = this->Allocate(uiRequired, pString);
            unsigned short usMaxLen = 0xffff;
            if (uiAllocated <= usMaxLen)
                usMaxLen = (unsigned short)uiAllocated;
            uiAllocated = usMaxLen;
            sMaxLen = (unsigned short)uiAllocated;
            if (uiAllocated < uiRequired)
                uiRequired = uiAllocated;
        }
        if (pString)
        {
            if (uiRequired)
            {
                memcpy(pString, apString, uiLength);
                pString[uiLength] = 0;
                sLen = (unsigned short)uiLength;
            }
            else
            {
                pString = 0;
                sLen = 0;
                sMaxLen = 0;
            }
            if (pOld != pString)
                this->Deallocate(pOld);
        }
        return true;
    }

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};





namespace Scaleform { namespace GFx { class DrawText; } }

struct DebugTextData
{
    float fX;
    float fY;
    int iJustify;
    NiPointer<NiNode> spNode;
    BSStringT<char, -1, DynamicMemoryManagementPol> pText;
    float fDie;
    NiColorA Color;
    Scaleform::GFx::DrawText* pDrawText;

    ~DebugTextData();
};

// src: PC_PDB_2019 0x14211c590
DebugTextData::~DebugTextData()
{
}
}   // namespace ns_DebugTextData_dtor

// @f4 0x142b15c60  bsmenu/DebugText.cpp:48
namespace ns_init_iDebugTextLeftRightOffset {
// src: PC_PDB_2019 0x142b15c60: iDebugTextLeftRightOffset. One definition, two functions: its dynamic initializer 0x142b15c60 and its atexit
// destructor 0x142c01580.
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);
}   // namespace ns_init_iDebugTextLeftRightOffset

// @f4 0x142b15cc0  bsmenu/DebugText.cpp:47
// src: PC_PDB_2019 0x142b15cc0: iDebugTextTopBottomOffset. One definition, two functions: its dynamic initializer 0x142b15cc0 and its atexit
// destructor 0x142c015c0.
SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 20);

// @f4 0x142b15d60  bsmenu/DebugText.cpp:51
namespace ns_init_xDebugTextColor {
// src: PC_PDB_2019 0x142b15d60: xDebugTextColor. One definition, two functions: its dynamic initializer 0x142b15d60 and its atexit
// destructor 0x142c01640.
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", 4294699519u);
}   // namespace ns_init_xDebugTextColor

// @f4 0x142c01580
// src: PC_PDB_2019 0x142b15c60: iDebugTextLeftRightOffset. One definition, two functions: its dynamic initializer 0x142b15c60 and its atexit
// destructor 0x142c01580.
SettingT<INISettingCollection> iDebugTextLeftRightOffset("iDebugTextLeftRightOffset:Display", 10);

// @f4 0x142c015c0
namespace ns_atexit_iDebugTextTopBottomOffset {
// src: PC_PDB_2019 0x142b15cc0: iDebugTextTopBottomOffset. One definition, two functions: its dynamic initializer 0x142b15cc0 and its atexit
// destructor 0x142c015c0.
SettingT<INISettingCollection> iDebugTextTopBottomOffset("iDebugTextTopBottomOffset:Display", 20);
}   // namespace ns_atexit_iDebugTextTopBottomOffset

// @f4 0x142c01640
// src: PC_PDB_2019 0x142b15d60: xDebugTextColor. One definition, two functions: its dynamic initializer 0x142b15d60 and its atexit
// destructor 0x142c01640.
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", 4294699519u);
