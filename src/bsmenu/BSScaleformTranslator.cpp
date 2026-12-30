// Functions of bsmenu/BSScaleformTranslator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "types/BSStreamParserData.h"

// @f4 0x1422e72f0  bsmenu/BSScaleformTranslator.cpp:20
extern "C" void* BSScaleformTranslator_vftable;
extern "C" void* Scaleform_GFx_State_vftable;
extern "C" void* BSTScatterTableKernel_NoOpFunctor_BSFixedStringWCS;
extern "C" void BSTScatterTableBase_KillTable_BSFixedStringWCS(void* self, void* a, bool b);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);

struct BSScaleformTranslator {
    void* vtable;
    uint8_t unk08[0x20];
};

extern "C" void BSScaleformTranslator_dtor(BSScaleformTranslator* self)
{
    self->vtable = &BSScaleformTranslator_vftable;
    BSTScatterTableBase_KillTable_BSFixedStringWCS(reinterpret_cast<uint8_t*>(self) + 0x28, &BSTScatterTableKernel_NoOpFunctor_BSFixedStringWCS, true);
    self->vtable = &Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(self);
}

// @f4 0x1422e77a0  bscore/bsstring.h:670
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSStringT_wchar_t_1_DynamicMemoryManagementPol_dtor(int64_t *self)
{
  int64_t value1;

  value1 = *self;
  if (value1 != 0) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
    }
    MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
    *self = 0;
  }
  return;
}

// @f4 0x1422e7870  bssystem/BSStreamParser.inl:47
namespace ns_BSStreamParser_wchar_t_BufferStream {
class BSStream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Seek();
    virtual uint64_t GetRemaining();    // 0x18
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* apBuffer, uint64_t aSize);   // 0x28
    uint64_t uiBytesRead;               // 0x08
};

class BSStreamParserData
{
public:
    virtual void v0();
    virtual void Begin();
    virtual void End();
    virtual BSStream* GetStream();      // 0x18
};

template <class T>
class BSStreamParser
{
public:
    bool BufferStream();

    T pReadBufferA[256];
    T* pReadPosition;                   // 0x200
    BSStreamParserData* pData;          // 0x208
    uint64_t StreamSizeInBytes;         // 0x210
};

// src: PC_PDB_2019 0x1422e7870
template <>
bool BSStreamParser<wchar_t>::BufferStream()
{
    uint64_t uiCount = 0;
    BSStream* pStream = pData->GetStream();
    if (pStream)
    {
        uint64_t uiMax = 0x1fe;
        uint64_t uiLeft = StreamSizeInBytes - pStream->GetRemaining();
        uint64_t uiToRead = uiLeft > uiMax ? uiMax : uiLeft;
        uint64_t uiRead = pStream->Read(pReadBufferA, uiToRead);
        pStream->uiBytesRead += uiRead;
        uiCount = uiRead >> 1;
        pReadBufferA[uiCount] = 0;
        pReadPosition = pReadBufferA;
    }
    return uiCount != 0;
}
}   // namespace ns_BSStreamParser_wchar_t_BufferStream

// @f4 0x1422e7940  bssystem/BSStreamParser.h:54
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x200];
    void* m200; // +0x200
    Object2* m208; // +0x208
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void BSStreamParser_wchar_t_EndParse(Object* apArg1)
{
    apArg1->m208->vf2();
    apArg1->m200 = 0;
}

// @f4 0x1422e79d0  bssystem/BSStreamParser.inl:100
namespace ns_BSStreamParser_wchar_t_GetToken {
// src: PC_PDB_2019 0x1422e79d0 (function name, the parameters arToken and apDelimiters)
// src: PDB 1.10.155 (class, member, method and template names, layouts and template arguments of the stand-in types;
// the parameter name auiCharValue)

// The parsers' thread-local delimiter bit table (the PDB's uiMatchTableG, src: PDB 1.10.155): one bit per character
// value, at offset 0x1570 of the thread's TLS block. The shared map does not name it, so it is bound by its address.
extern __declspec(thread) unsigned int uiMatchTableG[2048];


// src: PDB 1.10.155 (class template)
template <class T, int MAXLEN>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (class template, its base, members, Set, QLength and operator+=)
template <class T, int MAXLEN, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<T, MAXLEN>
{
public:
    bool Set(const T* apString, unsigned __int64 auiMaxLen);
    unsigned __int64 QLength() const;
    BSStringT& operator+=(const T* apString);

    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (class template, its constants, members and methods)
template <class T>
class BSStreamParser
{
public:
    static const T NullValueC;
    // the table's size in words for this character type (one bit per character value; our own expression)
    static const unsigned int uiDelimiterTableSizeC = (1 << (sizeof(T) * 8)) / 32;

    bool GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters);

private:
    static const unsigned int uiMatchIndexMaskC;

    bool BufferStream();

    unsigned int GetDelimiterBit(unsigned int auiCharValue)
    {
        return uiMatchTableG[(auiCharValue >> 5) & uiMatchIndexMaskC] & (1 << (auiCharValue & 31));
    }
    void ClearDelimiterBit(unsigned int auiCharValue)
    {
        uiMatchTableG[(auiCharValue >> 5) & uiMatchIndexMaskC] &= ~(1 << (auiCharValue & 31));
    }
    void SetDelimiterBit(unsigned int auiCharValue)
    {
        uiMatchTableG[(auiCharValue >> 5) & uiMatchIndexMaskC] |= 1 << (auiCharValue & 31);
    }

public:
    T pReadBufferA[256];
    T* pReadPosition;
    BSStreamParserData* pData;
    unsigned __int64 StreamSizeInBytes;
};

template <class T>
const T BSStreamParser<T>::NullValueC = 0;

template <class T>
const unsigned int BSStreamParser<T>::uiMatchIndexMaskC = BSStreamParser<T>::uiDelimiterTableSizeC - 1;

template <class T>
bool BSStreamParser<T>::GetToken(BSStringT<T, -1, DynamicMemoryManagementPol>& arToken, const T* apDelimiters)
{
    bool bFound = false;
    T cChar;

    if (pReadPosition)
    {
        // mark the delimiters in the thread's table
        const T* pMark = apDelimiters;
        if (apDelimiters)
        {
            while ((cChar = *pMark) != NullValueC)
            {
                SetDelimiterBit(cChar);
                ++pMark;
            }
        }

        while (*pReadPosition != NullValueC || BufferStream())
        {
            // skip the delimiters before a token (not inside a token carried over from the last buffer)
            while ((cChar = *pReadPosition) != NullValueC && !bFound && GetDelimiterBit(cChar))
                ++pReadPosition;

            if (cChar != NullValueC)
            {
                T* pStart = pReadPosition;
                while ((cChar = *pReadPosition) != NullValueC && !GetDelimiterBit(cChar))
                    ++pReadPosition;

                if (cChar != NullValueC)
                {
                    // the token ends at a delimiter in this buffer
                    *pReadPosition = NullValueC;
                    ++pReadPosition;
                    if (!bFound)
                        arToken.Set(pStart, 0);
                    else
                        arToken += pStart;
                    bFound = true;
                    break;
                }

                // the buffer ends inside the token: keep what was read and buffer the rest
                if (!bFound)
                    arToken.Set(pStart, 0);
                else
                    arToken += pStart;
                bFound = arToken.QLength() != 0;
            }
        }

        // clear the marks again
        if (apDelimiters)
        {
            pMark = apDelimiters;
            while ((cChar = *pMark) != NullValueC)
            {
                ClearDelimiterBit(cChar);
                ++pMark;
            }
        }
    }
    return bFound;
}

// the wide parser's instance (the translation file is read as wide text)
template bool BSStreamParser<wchar_t>::GetToken(BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& arToken,
                                                const wchar_t* apDelimiters);
}   // namespace ns_BSStreamParser_wchar_t_GetToken
