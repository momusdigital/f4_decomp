#pragma once
// The members of TESFile by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESFile
{
    int m_lastError;   // 0x00
    char pad04[0x4];
    void *pThreadSafeParent;   // 0x08
    char pad10[0xc];
    unsigned int ThreadSafeFileMap_uiSize;   // 0x1c
    unsigned int ThreadSafeFileMap_uiFree;   // 0x20
    unsigned int ThreadSafeFileMap_uiLastFree;   // 0x24
    void *ThreadSafeFileMap_pTerminator;   // 0x28
    char pad30[0x8];
    void *ThreadSafeFileMap_pTable;   // 0x38
    void *spPageCache_pPtr;   // 0x40
    void *m_pLockedFile;   // 0x48
    void *m_pFile;   // 0x50
    void *pFormUserDataBitArray;   // 0x58
    void *pFormVersionBitArray;   // 0x60
    void *pFormIDBitArray;   // 0x68
    char pad70[0x208];
    void *m_pBuffer;   // 0x278
    unsigned int m_uiBufferAllocSize;   // 0x280
    unsigned int m_firstCellOffset;   // 0x284
    unsigned int m_currCellOffset;   // 0x288
    char pad28c[0x4];
    void *m_pCurrCell;   // 0x290
    unsigned int m_currRefOffset;   // 0x298
    unsigned int m_currentform_form;   // 0x29c
    unsigned int m_currentform_length;   // 0x2a0
    unsigned int m_currentform_flags;   // 0x2a4
    unsigned int m_currentform_iFormID;   // 0x2a8
    unsigned int m_currentform_iVersionControl;   // 0x2ac
    unsigned short m_currentform_sFormVersion;   // 0x2b0
    unsigned short m_currentform_sVCVersion;   // 0x2b2
    int m_currentchunkID;   // 0x2b4
    unsigned int m_actualChunkSize;   // 0x2b8
    unsigned int m_filesize;   // 0x2bc
    unsigned int m_fileoffset;   // 0x2c0
    unsigned int m_formoffset;   // 0x2c4
    unsigned int m_chunkoffset;   // 0x2c8
    unsigned int m_saveform_form;   // 0x2cc
    unsigned int m_saveform_length;   // 0x2d0
    unsigned int m_saveform_flags;   // 0x2d4
    unsigned int m_saveform_iFormID;   // 0x2d8
    unsigned int m_saveform_iVersionControl;   // 0x2dc
    unsigned short m_saveform_sFormVersion;   // 0x2e0
    unsigned short m_saveform_sVCVersion;   // 0x2e2
    unsigned int m_saveformoffset;   // 0x2e4
    unsigned int m_savechunkoffset;   // 0x2e8
    char pad2ec[0x4];
    void *m_grouplist_m_item;   // 0x2f0
    void *m_grouplist_m_pkNext;   // 0x2f8
    bool bHasGroups;   // 0x300
    char pad301[0x7];
    unsigned long m_FileInfo_AccessTime_dwLowDateTime;   // 0x308
    unsigned long m_FileInfo_AccessTime_dwHighDateTime;   // 0x30c
    unsigned long m_FileInfo_ModifyTime_dwLowDateTime;   // 0x310
    unsigned long m_FileInfo_ModifyTime_dwHighDateTime;   // 0x314
    unsigned long m_FileInfo_CreateTime_dwLowDateTime;   // 0x318
    unsigned long m_FileInfo_CreateTime_dwHighDateTime;   // 0x31c
    unsigned __int64 m_FileInfo_uiFileSize;   // 0x320
    float fileHeaderInfo_fVersion;   // 0x328
    unsigned int fileHeaderInfo_iFormCount;   // 0x32c
    unsigned int fileHeaderInfo_iNextFormID;   // 0x330
    unsigned int m_Flags;   // 0x334
    void *listMasters_m_item;   // 0x338
    void *listMasters_m_pkNext;   // 0x340
    void *listMastersData_m_item;   // 0x348
    void *listMastersData_m_pkNext;   // 0x350
    unsigned int iMasterCount;   // 0x358
    char pad35c[0x4];
    void *m_pMasterPtrs;   // 0x360
    unsigned long DeletedFormTime_dwLowDateTime;   // 0x368
    unsigned long DeletedFormTime_dwHighDateTime;   // 0x36c
    unsigned char cCompileIndex;   // 0x370
    char pad371[0x1];
    unsigned short sSmallFileCompileIndex;   // 0x372
    char pad374[0x4];
    void *cCreatedBy_pString;   // 0x378
    unsigned short cCreatedBy_sLen;   // 0x380
    unsigned short cCreatedBy_sMaxLen;   // 0x382
    char pad384[0x4];
    void *cSummary_pString;   // 0x388
    unsigned short cSummary_sLen;   // 0x390
    unsigned short cSummary_sMaxLen;   // 0x392
    char pad394[0x4];
    void *pDecompressedFormBuffer;   // 0x398
    unsigned int iDecompressedFormBufferSize;   // 0x3a0
    char pad3a4[0x4];
    void *pReservedDecompressionBuffer;   // 0x3a8
    unsigned int iReservedDecompressionBufferSize;   // 0x3b0
    char pad3b4[0x4];
    void *pInteriorCellOffsetData;   // 0x3b8
};
}
