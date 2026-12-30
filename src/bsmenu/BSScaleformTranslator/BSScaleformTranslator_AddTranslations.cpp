// src: PC_PDB_2019 0x1422e7340 (function name, the parameter arParser, the locals keyBuffer, valueBuffer, delimiters, key
// and value)
// src: PDB 1.10.155 (class, member, method and template names, layouts and template arguments of the stand-in types;
// the parameter names auiCharValue, auiDestOffset, apSrcStart, auiElemCount and auiLen)
#include "f4_common.h"
#include <wchar.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "shared/NiBinaryStream.h"
#include "types/BSStreamParserData.h"
#include "types/BSTranslator.h"

// src: PC_PDB_2019 0x140042ee0 (the parameter aSize)
inline void* operator new[](size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140021bd0 (the parameter apPtr)
inline void operator delete[](void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}


// The parsers' thread-local delimiter bit table (the PDB's uiMatchTableG, src: PDB 1.10.155): one bit per character
// value, at offset 0x1570 of the thread's TLS block. The shared map does not name it, so it is bound by its address.
extern __declspec(thread) unsigned int uiMatchTableG[2048];


// src: PDB 1.10.155 (class template, Allocate and Deallocate)
template <class T, int MAXLEN>
class DynamicMemoryManagementPol
{
protected:
    unsigned __int64 Allocate(unsigned __int64 uiSize, T*& arpArray);
    void Deallocate(T*& arpArray)
    {
        delete[] arpArray;
        arpArray = 0;
    }
};

// src: PC_PDB_2019 0x141b56580 (the parameters uiSize and arpArray)
template <class T, int MAXLEN>
unsigned __int64 DynamicMemoryManagementPol<T, MAXLEN>::Allocate(unsigned __int64 uiSize, T*& arpArray)
{
    if (uiSize > (unsigned __int64)MAXLEN)
        uiSize = MAXLEN;
    arpArray = new T[uiSize];
    return arpArray ? uiSize : 0;
}

// src: PDB 1.10.155 (the engine's minimum helper for this type: its name and the parameters auiA and auiB)
inline unsigned __int64 BSMIN(unsigned __int64 auiA, unsigned __int64 auiB)
{
    return auiA < auiB ? auiA : auiB;
}

// src: PDB 1.10.155 (class template, its base, members and methods)
template <class T, int MAXLEN, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<T, MAXLEN>
{
public:
    BSStringT() { Init(); }
    ~BSStringT()
    {
        if (pString)
            this->Deallocate(pString);
    }
    operator const T*() const { return QString(); }

    const T* QString() const;

    bool Set(const T* apString, unsigned __int64 auiMaxLen = 0);
    unsigned __int64 QLength() const;
    unsigned __int64 QMaxLength() const { return sMaxLen; }
    BSStringT& operator+=(const T* apString);

protected:
    void Init()
    {
        pString = 0;
        sLen = 0;
        sMaxLen = 0;
    }
    // lengths from 0xFFFF up are kept as 0xFFFF (QLength then counts the characters)
    void SetLength(unsigned __int64 auiLen) { sLen = (unsigned short)(auiLen <= 0xFFFF ? auiLen : 0xFFFF); }
    void SetMaxLength(unsigned __int64 auiLen) { sMaxLen = (unsigned short)(auiLen <= 0xFFFF ? auiLen : 0xFFFF); }
    void CopyFrom(unsigned __int64 auiDestOffset, const T* apSrcStart, unsigned __int64 auiElemCount)
    {
        unsigned __int64 uiRoom = QMaxLength() - auiDestOffset;
        unsigned __int64 uiDestCount = uiRoom < auiElemCount ? uiRoom : auiElemCount;
        T* pDest = pString + auiDestOffset;
        const T* pDestEnd = pString + uiDestCount;
        const T* pSrcEnd = apSrcStart + auiElemCount;

        // the source and the destination do not overlap: a plain copy
        if (pSrcEnd <= pDest || pDestEnd <= apSrcStart)
            memcpy_s(pDest, uiDestCount * sizeof(T), apSrcStart, auiElemCount * sizeof(T));
        else
            memmove_s(pDest, uiDestCount * sizeof(T), apSrcStart, auiElemCount * sizeof(T));
    }

public:
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// The wide instance's members that use the wide C library (explicit specializations of the class template's members)
template <>
inline const wchar_t* BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::QString() const
{
    return pString ? pString : L"";
}

// src: PC_PDB_2019 0x141b56770
template <>
inline unsigned __int64 BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::QLength() const
{
    return sLen == 0xFFFF ? (unsigned int)wcslen(pString) : sLen;
}

// src: PC_PDB_2019 0x141b56840 (the parameters apString and auiMaxLen)
template <>
inline bool BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::Set(const wchar_t* apString, unsigned __int64 auiMaxLen)
{
    unsigned __int64 uiLength = apString ? wcslen(apString) : 0;

    if (!auiMaxLen)
        auiMaxLen = uiLength + 1;
    else
        ++auiMaxLen;

    wchar_t* pOldString = pString;
    if (auiMaxLen > QMaxLength())
    {
        SetMaxLength(Allocate(auiMaxLen, pString));
        if (QMaxLength() < auiMaxLen)
            auiMaxLen = QMaxLength();
    }

    if (auiMaxLen <= uiLength)
        uiLength = auiMaxLen - 1;

    if (pString)
    {
        if (apString)
        {
            if (QMaxLength() >= 1)
            {
                CopyFrom(0, apString, uiLength);
                pString[uiLength] = 0;
                SetLength(uiLength);
            }
            else
                SetLength(0);
        }
        else if (auiMaxLen)
        {
            pString[0] = 0;
            SetLength(0);
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }

        if (pOldString != pString && pOldString)
            Deallocate(pOldString);
    }
    return uiLength != 0;
}

// src: PC_PDB_2019 0x141b562d0 (the parameter apString)
template <>
inline BSStringT<wchar_t, -1, DynamicMemoryManagementPol>& BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::operator+=(const wchar_t* apString)
{
    if (apString)
    {
        unsigned __int64 uiAddLength = wcslen(apString);
        unsigned __int64 uiNewLength = QLength() + uiAddLength;

        if (uiNewLength >= QMaxLength())
        {
            Set(pString, uiNewLength);
            uiNewLength = BSMIN(uiNewLength, QMaxLength() - 1);
            uiAddLength = uiNewLength - QLength();
        }

        if (pString)
        {
            CopyFrom(QLength(), apString, uiAddLength);
            pString[uiNewLength] = 0;
            SetLength(uiNewLength);
        }
        else
            Set(apString);
    }
    return *this;
}

// src: PDB 1.10.155 (class template, its constants, members and methods)
template <class T>
class BSStreamParser
{
public:
    static const T NullValueC;
    // the table's size in words for this character type (one bit per character value; our own expression)
    static const unsigned int uiDelimiterTableSizeC = (1 << (sizeof(T) * 8)) / 32;

    bool BeginParse()
    {
        pReadPosition = pReadBufferA;
        return pData->Begin();
    }
    void EndParse()
    {
        pData->End();
        pReadPosition = 0;
    }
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

// src: PC_PDB_2019 0x1422e79d0 (the parameters arToken and apDelimiters)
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

// src: PDB 1.10.155 (class, member, constructor and destructor)
class BSFixedStringWCS
{
public:
    BSFixedStringWCS(const wchar_t* apString);
    ~BSFixedStringWCS();

    BSStringPool::Entry* pData;
};


namespace Scaleform
{
    // src: PDB 1.10.155 (class, the reference count)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base)
    class RefCountImpl : public RefCountImplCore
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Parent, int Kind>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Self, int Kind>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Kind>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class, base, the state kind)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_None
            };

            StateType SType;
        };

        // src: PDB 1.10.155 (class, base, the word-wrapping mode)
        class Translator : public State
        {
        public:
            unsigned int WWMode;
        };
    }
}

// src: PDB 1.10.155 (class, base, member)
class BSScaleformTranslator : public Scaleform::GFx::Translator
{
public:
    void AddTranslations(BSStreamParser<wchar_t>& arParser);

    BSTranslator Translator;
};

void BSScaleformTranslator::AddTranslations(BSStreamParser<wchar_t>& arParser)
{
    BSStringT<wchar_t, -1, DynamicMemoryManagementPol> keyBuffer;
    BSStringT<wchar_t, -1, DynamicMemoryManagementPol> valueBuffer;

    wchar_t delimiters[] = { 0xFEFF, L'\r', L'\t', L'\n', L'\r', L'\0' };

    if (arParser.BeginParse())
    {
        while (arParser.GetToken(keyBuffer, delimiters) && arParser.GetToken(valueBuffer, delimiters))
        {
            BSFixedStringWCS key(keyBuffer);
            BSFixedStringWCS value(valueBuffer);
            Translator.AddTranslation(key, value);
        }
        arParser.EndParse();
    }
}
