// src: PC_PDB_2019 0x140130bc0
// twin: fnv_decomp src/fallout_shared/tesfile.cpp:1645 TESFile::StartAndEndGroupsForForm (0x004736c0)
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include <errno.h>
#include "types/FORM.h"
#include "types/FORM_GROUP.h"
#include "types/FILE_HEADER.h"

enum TES_RETURN_CODE {
    TES_OK = 0,
    TES_ERR = 10
};




// src: PC_PDB_2019 gamebryo/corelibs/nisystem/nibinarystream.h:37
class NiBinaryStream {
public:
    virtual ~NiBinaryStream() {}
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void GetPosition() = 0;
    virtual void GetBufferInfo() = 0;
    virtual void DoRead() = 0;
    virtual unsigned __int64 DoWrite(const void* apvBuffer, unsigned __int64 auiBytes) = 0;
    virtual void Seek(__int64 aiOffset, int aiWhence) = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 bssystem/bsfile.h:111
class BSFile : public NiBinaryStream {
public:
    unsigned char pad_0010[0x50];
    int iAuxTrueFilePos;
    unsigned char pad_0064[0x11c];
    unsigned __int64 uiTrueFilePos;

    unsigned __int64 GetPosition() const {
        return (iAuxTrueFilePos != -1) ? (__int64)iAuxTrueFilePos : uiTrueFilePos;
    }
};

extern int NiFile_ms_iSeekEnd;
extern int NiFile_ms_iSeekSet;
extern unsigned int formEnumString_2_iFormString;

// src: PC_PDB_2019 shared/fileio/tesfile.h:171
class TESFile {
private:
    TES_RETURN_CODE EasyWrite(void* apBuffer, unsigned int auiSize);

public:
    void OpenGroup(FORM* apForm);
    void CloseGroup();
    void StartAndEndGroupsForForm(TESForm* apForm);

    TES_RETURN_CODE m_lastError;
    unsigned char pad_0004[0x4c];
    BSFile* m_pFile;
    unsigned char pad_0058[0x298];
    BSSimpleList<FORM_GROUP*> m_grouplist;
    unsigned char pad_0300[0x28];
    FILE_HEADER fileHeaderInfo;
};

void TESFile::StartAndEndGroupsForForm(TESForm* apForm) {
    if (!apForm || apForm->cFormType == 1) {
        return;
    }

    FORM_GROUP* pStopGroup = 0;
    BSSimpleList<FORM_GROUP*>* pNode = &m_grouplist;
    while (pNode) {
        FORM_GROUP* pGroup = pNode->m_item;
        if (pGroup && !apForm->BelongsInGroup(&pGroup->GroupData, true, true)) {
            pStopGroup = pGroup;
        }
        pNode = pNode->m_pkNext;
    }

    if (pStopGroup) {
        FORM_GROUP* pGroup = m_grouplist.m_item;
        while (pGroup) {
            // Q14: inlined TESFile::EndGroup() (0x140130740)
            FORM_GROUP* pCur = m_grouplist.m_item;
            if (pCur) {
                if (m_pFile) {
                    m_pFile->Seek(0, NiFile_ms_iSeekEnd);
                    unsigned __int64 uiPos = m_pFile->GetPosition();
                    pCur->GroupData.length = (unsigned int)uiPos - (unsigned int)pCur->iGroupOffset;
                    m_pFile->Seek(pCur->iGroupOffset, NiFile_ms_iSeekSet);
                    EasyWrite(pCur, sizeof(FORM));
                }
                CloseGroup();
            }
            if (pGroup == pStopGroup) {
                break;
            }
            pGroup = m_grouplist.m_item;
        }
    }

    FORM_GROUP* pGroup = m_grouplist.m_item;
    while (!pGroup || !apForm->BelongsInGroup(&pGroup->GroupData, false, true)) {
        FORM groupform;
        apForm->CreateGroupData(&groupform, pGroup);
        if (groupform.form != formEnumString_2_iFormString) {
            return;
        }
        OpenGroup(&groupform);
        if (m_pFile) {
            FORM_GROUP* pNewGroup = m_grouplist.m_item;
            m_pFile->Seek(0, NiFile_ms_iSeekEnd);
            unsigned __int64 uiPos = m_pFile->GetPosition();
            pNewGroup->iGroupOffset = (unsigned int)uiPos;
            BSFile* pFile = m_pFile;
            unsigned __int64 written = pFile->DoWrite(pNewGroup, sizeof(FORM));
            pFile->m_uiAbsoluteCurrentPos += written;
            if (written < sizeof(FORM)) {
                (void)*_errno();
                fileHeaderInfo.iFormCount++;
                m_lastError = TES_ERR;
            } else {
                fileHeaderInfo.iFormCount++;
                m_lastError = TES_OK;
            }
        }
        pGroup = m_grouplist.m_item;
    }
}
