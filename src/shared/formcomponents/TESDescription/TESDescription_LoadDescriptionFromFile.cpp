// src: PC_PDB_2019 0x14014fcb0
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include "TESForm.h"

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

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_FORMS = 0x62
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class TESFile;

// src: PDB 1.10.155 (class, Allocate and Deallocate and their parameters)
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

// src: PDB 1.10.155 (class template, its base, members and methods)
template <class T, int MAXLEN, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<T, MAXLEN>
{
public:
    BSStringT();
    BSStringT(const T* apString);
    ~BSStringT();

    // src: PC_PDB_2019 0x140044040 (the parameters apString and auiMaxLen)
    bool Set(const T* apString, unsigned __int64 auiMaxLen = 0)
    {
        unsigned __int64 uiLength = apString ? strlen(apString) : 0;

        if (!auiMaxLen)
            auiMaxLen = uiLength + 1;
        else
            ++auiMaxLen;

        T* pOldString = pString;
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
                // sLen and sMaxLen are adjacent: both cleared with one 32-bit store
                *reinterpret_cast<unsigned int*>(&sLen) = 0;
            }

            if (pOldString != pString && pOldString)
                Deallocate(pOldString);
        }
        return uiLength != 0;
    }
    unsigned __int64 QMaxLength() const { return sMaxLen; }

protected:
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

namespace BGSLocalizedStrings
{
    // src: PDB 1.10.155 (struct, members and QString)
    struct ScrapStringBuffer
    {
        const char* QString() const { return static_cast<const char*>(Buffer.pPtr) + Offset; }

        MemoryManager::AutoScrapBuffer Buffer;
        unsigned __int64 Offset;
    };
}

// src: PDB 1.10.155 (class, QDelocalized, GetThreadSafeFile, SetOffset, SetOffsetChunk and their parameters)
class TESFile
{
public:
    bool QDelocalized() const;
    TESFile* GetThreadSafeFile(unsigned int auiBufferSize);
    bool SetOffset(unsigned int newoffset);
    bool SetOffsetChunk(unsigned int newoffset);
};

// src: PDB 1.10.155 (class, member and GetText and its parameter)
class BGSLocalizedStringDL
{
public:
    BGSLocalizedStrings::ScrapStringBuffer GetText(TESFile& arFile) const;

    unsigned int uiID;
};

// src: PDB 1.10.155 (class, base, members, static member and the size, 0x18)
class TESDescription : public BaseFormComponent
{
protected:
    void LoadDescriptionFromFile(BSStringT<char, -1, DynamicMemoryManagementPol>& arOutString, const TESForm* apForm) const;

public:
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    static const unsigned int uiComponentType;

    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};

// src: PC_PDB_2019 0x14014fcb0 (the parameters arOutString and apForm, the local text)
void TESDescription::LoadDescriptionFromFile(BSStringT<char, -1, DynamicMemoryManagementPol>& arOutString, const TESForm* apForm) const
{
    AutoMemContext memContext(MC_GAME_FORMS, false, __FILE__, __LINE__);
    arOutString.Set(0, 0);
    if (!apForm)
        return;
    TESFile* pFile = apForm->GetDescriptionOwnerFile();
    const BGSLocalizedStringDL& rDescription = DescriptionText;
    if (!pFile)
        return;
    if (!pFile->QDelocalized())
    {
        unsigned int uiOffset = uiFileOffset;
        if (!uiOffset)
            return;
        pFile = pFile->GetThreadSafeFile(0x4000);
        if (!pFile->SetOffset(uiOffset))
            return;
        if (!pFile->SetOffsetChunk(uiChunkOffset))
            return;
    }
    BGSLocalizedStrings::ScrapStringBuffer text = rDescription.GetText(*pFile);
    arOutString.Set(text.QString(), 0);
}
