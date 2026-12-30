// Functions of shared/tesforms/world/BGSCombinedCellGeometryDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x14035d330  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1511
// src: PC_PDB_2019 0x14035d330
// BGSCombinedCellGeometryDB::CheckHandleForCell
// (Shared/TESForms/World/BGSCombinedCellGeometryDB.cpp)
//
// Reports the state of a cell's combined-geometry handle. A handle with no usable
// entry is looked up again in the database cache by the cell's key; when the
// cache has the entry, the handle takes it and its state is reported instead.

class TESObjectCELL;

namespace BSResource
{
    enum ErrorCode
    {
        ERROR_NONE      = 0,
        ERROR_NOT_EXIST = 1,
        ERROR_BUSY      = 6
    };

    struct FileID
    {
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int file;   // 0x0
        unsigned int ext;    // 0x4
    };

    struct ID : FileID
    {
        // From a 64-bit key: the low half (without its low seven bits) is the
        // file id, the high half the directory id.
        explicit ID(unsigned __int64 auiKey)
            : FileID(static_cast<unsigned int>(auiKey) & 0xffffff80, 0), dir(static_cast<unsigned int>(auiKey >> 32))
        {
        }

        unsigned int dir;    // 0x8
    };

    struct EntryBase
    {
        enum
        {
            STATE_MASK    = 0x70000000,
            STATE_LOADED  = 0x30000000,
            STATE_READY   = 0x40000000,
            STATE_DROPPED = 0x50000000
        };

        unsigned char pad_00[0xc];
        unsigned int  uiCtrl;      // 0x0c
    };

    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // The entry database, as far as this function uses it: the entry cache.
    template <class TTraits>
    class EntryDB
    {
    public:
        unsigned char pad_000[0x180];
        unsigned char kCache;   // 0x180 REntryCache<...>
    };

    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        // No entry, or a dropped one, reads as not existing; a loaded entry as
        // no error; anything else is still busy.
        ErrorCode QState() const
        {
            ErrorCode eState = ERROR_NOT_EXIST;
            if (pEntry)
            {
                unsigned int uiState = pEntry->uiCtrl & EntryBase::STATE_MASK;
                if (uiState != EntryBase::STATE_DROPPED)
                {
                    if (uiState == EntryBase::STATE_LOADED || uiState == EntryBase::STATE_READY)
                        eState = ERROR_NONE;
                    else
                        eState = ERROR_BUSY;
                }
            }
            return eState;
        }

        TEntry* pEntry;   // 0x0
    };
}

namespace BGSCombinedCellGeometryDB
{
    class Data;
    struct DBTraits;

    typedef BSResource::EntryDB<DBTraits>                                                   DB;
    typedef BSResource::Entry<Data*, BSResource::EntryDBTraits<DBTraits, DB>::CArgs>        DataEntry;
    typedef BSResource::RHandleType<DataEntry, DB>                                          Handle;

    struct CDXInfoKey
    {
        CDXInfoKey(const TESObjectCELL& arCell);

        unsigned __int64 uiKey;         // 0x0
        unsigned __int64 uiUnknown08;   // 0x8
    };

    BSResource::ErrorCode CheckHandleForCell(Handle& arHandle, const TESObjectCELL* apCell);
}

extern BGSCombinedCellGeometryDB::DB* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;   // the database's instance pointer

// BSResource::REntryCache<...>::AcquireIfAvailOrBusy
BGSCombinedCellGeometryDB::DataEntry* BSResource_REntryCache_AcquireIfAvailOrBusy_BGSCombinedCellGeometryDB(void* apCache, const BSResource::ID* apID);
// BSResource::RHandleType<...>::operator=
BGSCombinedCellGeometryDB::Handle& BSResource_RHandleType_operator_assign_Data(BGSCombinedCellGeometryDB::Handle* apThis, BGSCombinedCellGeometryDB::DataEntry* apEntry);

BSResource::ErrorCode BGSCombinedCellGeometryDB::CheckHandleForCell(Handle& arHandle, const TESObjectCELL* apCell)
{
    BSResource::ErrorCode eResult = arHandle.QState();
    if (eResult == BSResource::ERROR_NOT_EXIST)
    {
        CDXInfoKey cellKey(*apCell);
        BSResource::ID id(cellKey.uiKey);
        DataEntry* pEntry = BSResource_REntryCache_AcquireIfAvailOrBusy_BGSCombinedCellGeometryDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB->kCache, &id);
        bool bFound = pEntry != 0;
        if (arHandle.pEntry == pEntry)
            BSResource_RHandleType_operator_assign_Data(&arHandle, 0);
        BSResource_RHandleType_operator_assign_Data(&arHandle, pEntry);
        if (bFound)
            eResult = arHandle.QState();
    }
    return eResult;
}

// @f4 0x14036b960  bssystem/BSTBTreeFile.h:324
#pragma push_macro("memmove_s")
namespace ns_BSBTreeFile_PageBasics_MoveLeft {
extern int (__cdecl *imp_memmove_s)(void*, size_t, const void*, size_t);
#define memmove_s imp_memmove_s

struct Block
{
    char pad[0xaa8];
    char small[1];

    void BSBTreeFile_PageBasics_MoveLeft(uint32_t to, uint32_t from, uint32_t count);
};

void Block::BSBTreeFile_PageBasics_MoveLeft(uint32_t auiDest, uint32_t auiStart, uint32_t auiCount)
{
    if (auiStart == auiDest) return;
    if (auiCount == 0) return;
    uint32_t bytes = auiCount << 4;
    uint32_t bytes8 = auiCount * 8;
    memmove_s((char*)this + (uint64_t)auiDest * 16, bytes, (char*)this + (uint64_t)auiStart * 16, bytes);
    memmove_s((char*)this + 0xaa8 + (uint64_t)auiDest * 8, bytes8, (char*)this + 0xaa8 + (uint64_t)auiStart * 8, bytes8);
}
}   // namespace ns_BSBTreeFile_PageBasics_MoveLeft
#pragma pop_macro("memmove_s")
