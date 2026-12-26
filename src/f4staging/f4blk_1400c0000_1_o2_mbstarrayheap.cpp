// src/f4staging/f4blk_1400c0000_1_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <string.h>
#include <pshpack1.h>
#include <poppack.h>

// @f4 0x1400c1170
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1400c1170 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400c1170 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (class and its virtual destructor)
class TESForm
{
public:
    virtual ~TESForm();
};

// src: PDB 1.10.155 (class and base)
class BGSMessage : public TESForm
{
};

// src: PDB 1.10.155 (class and base)
class BGSStoryManagerTreeForm : public TESForm
{
};

// src: PDB 1.10.155 (class and base)
class TESQuest : public BGSStoryManagerTreeForm
{
};

class TESObjectREFR;
class Actor;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (class, member, QLength, QString, operator<< and their parameters)
class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    const char* QString() const;
    BSFixedStringCS& operator<<(const char* apString);

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (struct template, members at their offsets, the size, 0x10)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

// src: PDB 1.10.155 (class template, member and size, 0x8; the parameter name is ours)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator() : pCurrent(0) {}
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    const T* operator->() const { return pCurrent; }
    const T& operator*() const { return *pCurrent; }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: the element access)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    unsigned int QSize() const { return size; }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(!size ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(!size ? 0 : static_cast<const T*>(this->data) + size); }
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (member, the constructors, members at their offsets, the size, 0x3)
struct BGSNumericIDIndex
{
    BGSNumericIDIndex();
    uint8_t cData1;
    uint8_t cData2;
    uint8_t cData3;
};

// src: PDB 1.10.155 (member, the constructors, member at its offset, the size, 0x4)
class BGSChangeFlags
{
public:
    BGSChangeFlags(int aiFlags);
    BGSChangeFlags();

    int iFlags;
};

// src: PDB 1.10.155 (member, the constructor, member at its offset, the size, 0x1)
struct BGSSaveLoadFormInfo
{
    BGSSaveLoadFormInfo();

    unsigned char cData;
};

// src: PDB 1.10.155 (members): the form header is packed, as the PDB lays it out (the change flags at 3)
struct BGSSaveLoadFormHeader
{
    BGSNumericIDIndex FormIDIndex;
    BGSChangeFlags iChangeFlags;
    BGSSaveLoadFormInfo FormInfo;
    unsigned char cVersion;
};

// src: PDB 1.10.155 (base, the virtual destructor, SaveFormID, SaveString, SaveVariableSizedValue, ExpandBuffer and
// their parameters, the SaveSimpleData template, members at their offsets, the size, 0x18); SaveSimpleData grows the
// buffer when needed, as the game's own copies of it do
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    void SaveVariableSizedValue(unsigned int aiVariableValue);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned short* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned short))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned short), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

protected:
    void ExpandBuffer(unsigned int auiMinSize);
};

// src: PDB 1.10.155 (base, the virtual slots, members at their offsets, the size, 0x30)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* GetForm();
    virtual class TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x48)
class ExtraTextDisplayData : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSFixedStringCS DisplayName;
    BGSMessage* pDisplayNameText;
    TESQuest* pOwnerQuest;
    unsigned int uiOwnerInstance;
    BSTArray<BSTTuple<BSFixedString, TESForm*>, BSTArrayHeapAllocator>* pTextPairA;
    unsigned short usCustomNameLength;
};

void ExtraTextDisplayData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveFormID(pDisplayNameText, 0);
    apSaveGameBuffer->SaveFormID(pOwnerQuest, 0);
    apSaveGameBuffer->SaveSimpleData(uiOwnerInstance);
    unsigned short uiflags = usFlags;
    apSaveGameBuffer->SaveData(&uiflags, sizeof(uiflags), 0);

    if (pDisplayNameText == 0 && pOwnerQuest == 0 && uiOwnerInstance == 0xfffffffe)
    {
        if (DisplayName.QLength() > usCustomNameLength)
        {
            char acBuffer[260];
            size_t uiLength = (unsigned int)(usCustomNameLength >= sizeof(acBuffer) - 1 ? sizeof(acBuffer) - 1 : usCustomNameLength);
            strncpy_s(acBuffer, uiLength + 1, DisplayName.QString(), uiLength);
            acBuffer[uiLength] = '\0';
            DisplayName << acBuffer;
        }
        apSaveGameBuffer->SaveString(DisplayName.QString(), 0);
    }

    unsigned int uiCount = pTextPairA ? pTextPairA->QSize() : 0; // Q14: the text-pair count, kept for the bytes (the PDB lists no such local)
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    if (uiCount)
    {
        for (const BSTTuple<BSFixedString, TESForm*>& Item : *pTextPairA)
        {
            apSaveGameBuffer->SaveString(Item.First.QString(), 0);
            apSaveGameBuffer->SaveFormID(Item.Second, 0);
        }
    }
}
}   // namespace f4m_1400c1170
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
