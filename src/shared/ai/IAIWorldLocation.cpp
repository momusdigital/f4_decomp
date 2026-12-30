// Functions of shared/ai/IAIWorldLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/IBSTCreator.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSWorldLocation.h"

// @f4 0x14002ab20  shared/ai/IAIWorldLocation.cpp:28
namespace ns_IAIWorldLocationSaveLoadUtils_SaveGame {
// src: PC_PDB_2019 0x14002ab20 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here and
// SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size to
// SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// bool 0x140006c00; SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }
    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};


// src: PDB 1.10.155 (the virtual destructor, slots 1 to 22, QType and SaveGame in slots 23 and 24)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void unknownVirtual008();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual const BSFixedString& QType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;
};

namespace IAIWorldLocationSaveLoadUtils
{
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const IAIWorldLocation* apLocation);
}

// Saves whether there is a location and, when there is, its type's name and then the location itself. The metadata
// argument is unused by these writes and the game's code shows no value for it: written 0.
void IAIWorldLocationSaveLoadUtils::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, const IAIWorldLocation* apLocation)
{
    bool bhasLocation = apLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation), 0);
    if (bhasLocation)
    {
        apSaveGameBuffer->SaveString(apLocation->QType().QString(), 0);
        apLocation->SaveGame(apSaveGameBuffer);
    }
}
}   // namespace ns_IAIWorldLocationSaveLoadUtils_SaveGame

// @f4 0x14002abc0  shared/ai/IAIWorldLocation.cpp:44
namespace ns_IAIWorldLocationSaveLoadUtils_LoadGame {
// src: PC_PDB_2019 0x14002abc0
// IAIWorldLocationSaveLoadUtils::LoadGame (Shared/AI/IAIWorldLocation.cpp): reads the saved location's factory name,
// creates the location through the IAIWorldLocation factory and lets it load itself.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    const char* data;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}


// BGSLoadGameBuffer::LoadString (src: PC_PDB_2019)
void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer* apBuffer, BSFixedString& arString);


class TESWorldSpace;

// src: PC_PDB_2019 (IAIWorldLocation; slot names from the BGSAIWorldLocationRefRadius vtable)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();                                         // 00
    virtual IAIWorldLocation* Clone() const = 0;                         // 01
    virtual void RecycleChildren() const = 0;                            // 02
    virtual void IsInSameSpaceAs() = 0;                                           // 03
    virtual void GetRefDistanceSqFrom() = 0;                                           // 04
    virtual bool IsRefAt(TESObjectREFR* apRef) const = 0;                // 05
    virtual void GetOrientation() = 0;                                           // 06
    virtual void GetLocationCoord() = 0;                                           // 07
    virtual void GetParentCell() = 0;                                           // 08
    virtual TESWorldSpace* GetWorldSpace() const = 0;                    // 09
    virtual float GetOuterBoundRadius() const = 0;                       // 0a
    virtual void GetRadius() = 0;                                           // 0b
    virtual bool IsMobile() const = 0;                                   // 0c
    virtual bool GetPathingShouldOrientAtEnd() const = 0;                // 0d
    virtual void GetPreferSoftPathing() = 0;                                           // 0e
    virtual void GetPathingOrientAtEndTolerance() = 0;                                           // 0f
    virtual bool GetWorldLocation(BGSWorldLocation& arLocation) const = 0;   // 10
    virtual void IsSpherical() = 0;                                           // 11
    virtual void GetAsRef() = 0;                                           // 12
    virtual bool IsValid() const = 0;                                    // 13
    virtual void IsAirborne() = 0;                                           // 14
    virtual float GetHeight() const = 0;                                 // 15
    virtual void SetRadius();                                               // 16
    virtual void QType() = 0;                                           // 17
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const = 0;    // 18
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer) = 0;      // 19
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, const IBSTCreator<T>*>)
template <class T>
struct CreatorMapEntry
{
    BSFixedString key;                  // 00
    const IBSTCreator<T>* value;        // 08
    CreatorMapEntry* next;              // 10
};


// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<BSFixedString, const IBSTCreator<T>*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef CreatorMapEntry<IAIWorldLocation> Entry;

    Entry* find(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.data, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->next)
            {
                do
                {
                    if (pEntry->key == akKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->next;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(const Key& akKey, const Creator*& arValue) const
    {
        Entry* pEntry = find(akKey);
        if (pEntry)
        {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    char pad00[0xc];                    // 00
    unsigned int uiCapacity;            // 0c
    char pad10[0x8];                    // 10
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 1a0
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> IAIWorldLocationFactory;

namespace IAIWorldLocationSaveLoadUtils
{
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, const IAIWorldLocation*& apLocation);
}

void IAIWorldLocationSaveLoadUtils::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, const IAIWorldLocation*& apLocation) throw()
{
    bool bhasLocation = false;
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, 1, 1);
    if (bhasLocation) {
        BSFixedString string;
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, string);
        IAIWorldLocation* pLocation = 0;
        const IBSTCreator<IAIWorldLocation>* pCreator;
        if (BSTSingletonImplicit<IAIWorldLocationFactory>::QInstance().GetAt(string, pCreator) && pCreator)
            pLocation = pCreator->Create();
        pLocation->LoadGame(apLoadGameBuffer);
        apLocation = pLocation;
    }
}
}   // namespace ns_IAIWorldLocationSaveLoadUtils_LoadGame
