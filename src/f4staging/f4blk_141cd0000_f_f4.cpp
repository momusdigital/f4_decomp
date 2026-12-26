// src/f4staging/f4blk_141cd0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141cdf900
namespace f4m_141cdf900 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_14018a1b0(float *pSin, float *pCos, float Value);
extern const __m128 DAT_142c5aeb0; // g_XMIdentityR0
extern const __m128 DAT_142c86a60; // g_XMNegateY

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 &operator=(const NiPoint3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};
class NiPoint4 {
public:
  NiPoint4 &operator=(const NiPoint4 &o) {
    float d = o.v.w;
    float c = o.v.z;
    float b = o.v.y;
    float a = o.v.x;
    v.x = a;
    v.y = b;
    v.z = c;
    v.w = d;
    return *this;
  }
  struct NiPoint4Struct {
    float x, y, z, w;
  };
  union {
    NiPoint4Struct v;
    float pt[4];
  };
};
class __declspec(align(16)) NiMatrix3 {
public:
  NiPoint4 entry[3];
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiColorA;

struct XMMATRIX {
  __m128 r[4];
};
static inline XMMATRIX XMMatrixRotationX(float Angle) {
  float fSinAngle, fCosAngle;
  FUN_14018a1b0(&fSinAngle, &fCosAngle, Angle);
  __m128 vSin = _mm_set_ss(fSinAngle);
  __m128 vCos = _mm_set_ss(fCosAngle);
  vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
  XMMATRIX M;
  M.r[0] = DAT_142c5aeb0;
  M.r[1] = vCos;
  vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
  vCos = _mm_mul_ps(vCos, DAT_142c86a60);
  M.r[2] = vCos;
  M.r[3] = DAT_142c5aeb0;
  return M;
}

class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void vf01();
  virtual void vf02();
  virtual void vf03();
  virtual void vf04();
  virtual void vf05();
  virtual void vf06();
  virtual void vf07();
  virtual void vf08();
  virtual void vf09();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void vf21();
  virtual void vf22();
  virtual void vf23();
  virtual void vf24();
  virtual void vf25();
  virtual void vf26();
  virtual void vf27();
  virtual void vf28();
  virtual void vf29();
  virtual void vf30();
  virtual void vf31();
  virtual void vf32();
  virtual void vf33();
  virtual void vf34();
  virtual void vf35();
  virtual void vf36();
  virtual void vf37();
  virtual void vf38();
  virtual void vf39();
  virtual void vf40();
  virtual void vf41();
  virtual void vf42();
  virtual void vf43();
  virtual void vf44();
  virtual void vf45();
  virtual void vf46();
  virtual void vf47();
  virtual void vf48();
  virtual void vf49();
  virtual void vf50();
  virtual void vf51();
  virtual void vf52();
  virtual void vf53();
  virtual void vf54();
  virtual void vf55();
  virtual void vf56();
  virtual void vf57();
  virtual void AttachChild(NiAVObject *apChild, bool abFirstAvail);
  long refCount;
  unsigned char objectState[0x30 - 0xc];
  NiTransform m_kLocal;
  static void *operator new(size_t size) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), size, 16, true);
  }
};
class NiNode : public NiAVObject {
public:
  unsigned char nodeState[0x140 - 0x70];
  NiNode(unsigned);
};

class BSTestObjects {
public:
  static NiAVObject *CreateCappedCylinder(float afBaseRadius, float afTopRadius, float afHeight,
                                          unsigned short aiSlices, unsigned short aiStacks,
                                          const NiColorA *apColor);
};


// src: PC_PDB_2019 0x141cdf900
NiAVObject *BSTestObjects::CreateCappedCylinder(float afBaseRadius, float afTopRadius, float afHeight,
                                                unsigned short aiSlices, unsigned short aiStacks,
                                                const NiColorA *apColor) {
  NiNode *pNode = new NiNode(0);
  NiAVObject *pCylinder = 0;
  NiAVObject *pBaseCap = 0;
  NiAVObject *pTopCap = 0;
  XMMATRIX M = XMMatrixRotationX(-3.1415927f);
  pBaseCap->m_kLocal.m_Rotate = reinterpret_cast<const NiMatrix3 &>(M);
  pTopCap->m_kLocal.m_Translate = NiPoint3(0.0f, 0.0f, afHeight);
  pNode->AttachChild(pCylinder, true);
  pNode->AttachChild(pBaseCap, true);
  pNode->AttachChild(pTopCap, true);
  return pNode;
}
}   // namespace f4m_141cdf900

// @f4 0x141cdff60
namespace f4m_141cdff60 {
// src: PC_PDB_2019 0x141cdff60

struct NiRTTI
{
    const char* pcName;
    const NiRTTI* pkBaseRTTI;
};

extern "C" NiRTTI DAT_145c08ea8;   // NiObjectNET RTTI

class NiRefObject
{
public:
    virtual ~NiRefObject();
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        const long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }
    virtual void DeleteThis();
    volatile long m_uiRefCount;   // +08
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    bool IsKindOf(const NiRTTI& arRTTI) const
    {
        for (const NiRTTI* p = GetRTTI(); p; p = p->pkBaseRTTI) {
            if (p == &arRTTI)
                return true;
        }
        return false;
    }
};

inline bool NiIsKindOf(const NiRTTI* apRTTI, const NiObject* apObject)
{
    return apObject && apObject->IsKindOf(*apRTTI);
}

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // +10
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther) { return operator=(arOther.m_pObject); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    bool operator==(const T* apObject) const { return m_pObject == apObject; }
    bool operator!=(const T* apObject) const { return m_pObject != apObject; }
    bool operator==(const NiPointer& arOther) const { return m_pObject == arOther.m_pObject; }
    bool operator!=(const NiPointer& arOther) const { return m_pObject != arOther.m_pObject; }
    T* m_pObject;
};

class BSStream;

class BSReference : public NiObject
{
protected:
    friend class BSStream;
    BSReference(const char* apName);
    char pad10[0x18 - 0x10];
};

class BSNodeReferences : public NiObject
{
protected:
    friend class BSStream;
    bool AddParentRef(BSStream& arStream, NiObject* apObject);
};

template <class T>
class NiTNewInterface;

template <class T, class TAlloc>
class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();
    void SetSize(unsigned int uiMaxSize);
    unsigned int GetSize() const { return m_uiSize; }
    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_uiSize) {
            m_uiSize = uiIndex + 1;
            if (element != T(0))
                m_uiESize++;
        }
        else {
            if (element != T(0)) {
                if (m_pBase[uiIndex] == T(0))
                    m_uiESize++;
            }
            else {
                if (m_pBase[uiIndex] != T(0))
                    m_uiESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
    unsigned int SetAtGrow(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_uiMaxSize)
            SetSize(uiIndex + m_uiGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }
    unsigned int Add(const T& element) { return SetAtGrow(m_uiSize, element); }

    T* m_pBase;               // +08
    unsigned int m_uiMaxSize; // +10
    unsigned int m_uiSize;    // +14
    unsigned int m_uiESize;   // +18
    unsigned int m_uiGrowBy;  // +1C
};

template <class T>
class NiTPointerAllocator;

template <class TKEY, class TVAL>
struct NiTMapItem
{
    NiTMapItem* m_pkNext;   // +00
    TKEY m_key;             // +08
    TVAL m_val;             // +10
};

template <class TAlloc, class TKEY, class TVAL>
class NiTMapBase
{
public:
    typedef NiTMapItem<TKEY, TVAL> Item;
    virtual ~NiTMapBase();
    virtual unsigned int KeyToHashIndex(TKEY key) const;
    virtual bool IsKeysEqual(TKEY key1, TKEY key2) const;

    bool GetAt(TKEY key, TVAL& val) const
    {
        unsigned int uiIndex = KeyToHashIndex(key);
        Item* pkItem = m_ppkHashTable[uiIndex];
        while (pkItem) {
            if (IsKeysEqual(key, pkItem->m_key)) {
                val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        }
        return false;
    }
    void SetAt(TKEY key, TVAL val);

    unsigned int m_uiHashSize;   // +08
    Item** m_ppkHashTable;       // +10
    unsigned int m_uiCount;      // +18
};

class NiStream
{
public:
    virtual ~NiStream();
    virtual bool RegisterSaveObject(NiObject* apObject);

    char pad008[0x318 - 0x8];
    NiTLargeArray<NiPointer<NiObject>, NiTNewInterface<NiPointer<NiObject> > > m_kObjects;   // +318
    char pad338[0x3b0 - 0x338];
    NiTMapBase<NiTPointerAllocator<unsigned __int64>, const NiObject*, unsigned int> m_kRegisterMap;   // +3B0
};

class BSStream : public NiStream
{
public:
    virtual bool RegisterSaveObject(NiObject* apObject);
    NiObjectNET* GetObjectReference(const char* apName);

    char pad3d0[0x6f8 - 0x3d0];
    void* pObjectRefMap;                         // +6F8
    NiPointer<BSNodeReferences> spNodeReferences; // +700
};

bool BSStream::RegisterSaveObject(NiObject* apObject)
{
    if (pObjectRefMap) {
        NiObject* pSaveObject = apObject;
        unsigned int uiLinkID;
        if (m_kRegisterMap.GetAt(apObject, uiLinkID))
            return false;

        NiPointer<BSReference> spReference;
        NiObjectNET* pObjectNET = apObject ? (apObject->IsKindOf(DAT_145c08ea8) ? static_cast<NiObjectNET*>(apObject) : 0) : 0;
        if (pObjectNET && GetObjectReference(pObjectNET->m_kName.QString())) {
            spReference = new BSReference(pObjectNET->m_kName.QString());
            pSaveObject = spReference;
        }
        else {
            spNodeReferences->AddParentRef(*this, apObject);
        }
        m_kRegisterMap.SetAt(apObject, m_kObjects.GetSize());
        m_kObjects.Add(NiPointer<NiObject>(pSaveObject));
        return true;
    }
    return NiStream::RegisterSaveObject(apObject);
}
}   // namespace f4m_141cdff60
