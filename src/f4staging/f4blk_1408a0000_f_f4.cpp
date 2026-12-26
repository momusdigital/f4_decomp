// src/f4staging/f4blk_1408a0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1408af000
namespace f4m_1408af000 {
// src: PC_PDB_2019 0x1408af000

class BSPathingSolution;
class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
class CombatCoverSearchDebugData;
class BSTSmartPointerIntrusiveRefCount { };

// The raw save block a save game buffer writes into.
class BGSSaveLoadBuffer
{
public:
    void* pBuffer;                  // 0x00
};

// The buffer a save file is written through.
class BGSSaveGameBuffer;

// Grows the save block to hold at least auiSize bytes.
void FUN_140d0a110(BGSSaveGameBuffer* apSaveGameBuffer, unsigned int auiSize);

class BGSSaveGameBuffer
{
public:
    virtual void Unused00();

    void SaveString(const char* apString, unsigned int auiSize);
    void SaveVariableSizedValue(unsigned int auiValue);

    // Appends one 32-bit value to the block, growing it first when it is full.
    void SaveUInt32(unsigned int auiValue)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(auiValue);
        if (uiNewPosition > iBufferSize)
            FUN_140d0a110(this, uiNewPosition);
        *(unsigned int*)((char*)Buffer.pBuffer + iBufferPosition) = auiValue;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;       // 0x08
    unsigned int iBufferSize;       // 0x10
    unsigned int iBufferPosition;   // 0x14
};

// The reference-counted smart pointer the engine keeps its pathing solutions in.
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pObject;                     // 0x00
};

// The write side of the pathing stream hierarchy.
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();                                                                    // 0
    virtual void Unused01();                                                                            // 1
    virtual void Unused02();                                                                            // 2
    virtual void Unused03();                                                                            // 3
    virtual void Unused04();                                                                            // 4
    virtual void Unused05();                                                                            // 5
    virtual void Unused06();                                                                            // 6
    virtual void Unused07();                                                                            // 7
    virtual void Unused08();                                                                            // 8
    virtual void Unused09();                                                                            // 9
    virtual void Unused10();                                                                            // 10
    virtual void Unused11();                                                                            // 11
    virtual void Unused12();                                                                            // 12
    virtual void WritePath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arPath); // 13
};

// A stream that writes pathing data into a save game buffer.
class PathingStreamSaveGame : public BSPathingStreamWrite
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
    virtual ~PathingStreamSaveGame();

    BGSSaveGameBuffer* pBuffer;     // 0x08
};

// A counted pointer that does not touch the reference count.
template <class T>
class NiPointer
{
public:
    T* Get() const { return pObject; }

    T* pObject;                     // 0x00
};

// A pair as the engine stores it in its arrays.
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(data)[index];
    }
};

// The save/load half of the combat object hierarchy.
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    virtual void SaveGame(SaveBuffer* apSaveGameBuffer) const;

    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    uint8_t pad08[8];               // 0x08
};

class CombatCoverSearchDebugData : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// The covered-path debugging data a combat object keeps.
class CombatCoveredPathDebugData : public CombatObject
{
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;                    // 0x10
    BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>
        CoverSearchDataArray;                                                                      // 0x18
    BSFixedString Name;                                                                            // 0x30
};

void CombatCoveredPathDebugData::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    CombatObject::SaveGame(apSaveGameBuffer);

    PathingStreamSaveGame stream(apSaveGameBuffer);
    BSPathingStreamWrite* pStream = &stream;
    pStream->WritePath(spPath);

    apSaveGameBuffer->SaveString(Name.QString(), 0);

    // The array is written only when the data holds one.
    const BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>*
        pSearchData = &CoverSearchDataArray;
    unsigned int uiCount = pSearchData ? CoverSearchDataArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);

    for (unsigned int i = 0; i < uiCount; i++)
    {
        const BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >& entry = (*pSearchData)[i];
        apSaveGameBuffer->SaveUInt32(entry.first);
        CombatObject::Save(apSaveGameBuffer, entry.second.Get());
    }
}
}   // namespace f4m_1408af000

// @f4 0x1408af0f0
namespace f4m_1408af0f0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
    uint32_t LoadVariableSizedValue();

    // Reads a pooled string.  src: PC_PDB_2019 0x140d06d40 (BGSLoadGameBuffer::LoadStringA)
    void FUN_140d06d40(BSFixedString& arFixedString);
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// A pair of values.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (CombatObjectBase)
class CombatObjectBase : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {
public:
    virtual void LoadGame(LoadBuffer* apLoadGameBuffer);

    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatCoverSearchDebugData)
class CombatCoverSearchDebugData : public CombatObject {
};

// A BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData> >, BSTArrayHeapAllocator>.
// src: PC_PDB_2019 CombatCoveredPathDebugData::CoverSearchDataArray
class Unknown1408af0f0SearchDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<BSTTuple<unsigned int,NiPointer<CombatCoverSearchDebugData> >,BSTArrayHeapAllocator>::SetSize)
    bool FUN_1408be9b0(uint32_t auiSize);

    BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >& operator[](uint32_t auiIndex)
    {
        return static_cast<BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >*>(data)[auiIndex];
    }
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class BSTSmartPointer {
public:
    T* pObject;
};

class BSPathingSolution;

// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), RTTI (vtable order)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
    virtual bool Unknown28();
    virtual bool Unknown30();
    virtual bool Unknown38();
    virtual bool Unknown40();
    virtual bool Unknown48();
    virtual bool Unknown50();
    virtual bool Unknown58();
    virtual bool Unknown60();
    virtual bool Unknown68();
    virtual bool Unknown70(BSTSmartPointer<BSPathingSolution>& arspSolution);
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<T>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait {
        static bool Read(BSPathingStreamRead& arStream, T& arValue)
        {
            return arStream.Unknown70(arValue);
        }
    };
}

// Reads pathing data from a save game.  src: PC_PDB_2019 PathingStreamLoadGame
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual ~PathingStreamLoadGame();

    BGSLoadGameBuffer* apLoadGameBuffer;
};

// What a covered path searched, for debugging.  src: PC_PDB_2019 CombatCoveredPathDebugData
class CombatCoveredPathDebugData : public CombatObject {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSTSmartPointer<BSPathingSolution> spPath;
    Unknown1408af0f0SearchDataArray CoverSearchDataArray;
    BSFixedString Name;
};

// Reads the path, the name and the cover searches from a save game.  src: PC_PDB_2019 0x1408af0f0
void CombatCoveredPathDebugData::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatObject::LoadGame(apLoadGameBuffer);
    PathingStreamLoadGame stream(apLoadGameBuffer);
    BSPathingStream::Trait<BSTSmartPointer<BSPathingSolution> >::Read(stream, spPath);
    apLoadGameBuffer->FUN_140d06d40(Name);
    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    CoverSearchDataArray.FUN_1408be9b0(count);
    for (uint32_t i = 0; i < count; ++i) {
        BSTTuple<uint32_t, NiPointer<CombatCoverSearchDebugData> >& data = CoverSearchDataArray[i];
        apLoadGameBuffer->LoadDataEndian(&data.first, sizeof(data.first), sizeof(data.first));
        data.second = static_cast<CombatCoverSearchDebugData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }
}
}   // namespace f4m_1408af0f0
