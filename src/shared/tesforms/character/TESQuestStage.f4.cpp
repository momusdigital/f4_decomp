// Functions of shared/tesforms/character/TESQuestStage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "CHUNK_ID.h"
#include "shared/DynamicMemoryManagementPol.h"

// @f4 0x1405f93b0  shared/tesforms/character/TESQuestStage.cpp:423

class TESFile {
public:
    bool QDelocalized() const;
    TESFile* GetThreadSafeFile(unsigned int bufferSize);
    bool FindForm(TESForm* form);
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* data, unsigned int size);
    bool NextChunk();
};

class TESQuest : public TESForm {
public:
    TESFile* GetQuestDataFile() const;
};

namespace BGSLocalizedStrings {
    struct ScrapStringBuffer {
        MemoryManager::AutoScrapBuffer buffer;
        size_t offset;
        operator const char*() const
        {
            return static_cast<const char*>(buffer.pPtr) + offset;
        }
    };
}

class BGSLocalizedStringDL {
public:
    BGSLocalizedStrings::ScrapStringBuffer GetText(TESFile& file) const;
    unsigned int id;
};


template <class Char, int Limit, class Policy>
class BSStringT {
public:
    bool Set(const Char* text, size_t length);

    // Q14: Keep the requested size and the available space separate in this inline reset.
    __forceinline void Clear()
    {
        Char* old = data;
        size_t requested = 1; // Space for the terminator.
        size_t needed = requested;
        if (needed > capacity) {
            data = static_cast<Char*>(
                MemoryManager::Instance().Allocate(needed * sizeof(Char), 0, false));
            size_t allocated = data ? needed : 0;
            capacity = static_cast<unsigned short>(allocated <= 0xffff ? allocated : 0xffff);
            needed = capacity < requested ? capacity : requested;
        }
        if (data) {
            if (needed) {
                data[0] = 0;
                length = 0;
            } else {
                data = 0;
                length = capacity = 0;
            }
            if (old != data && old)
                MemoryManager::Instance().Deallocate(old, false);
        }
    }

    const Char* GetData() const
    {
        static const Char empty[] = { 0 };
        return data ? data : empty;
    }

    operator const Char*() const { return GetData(); }

    Char* data;
    unsigned short length;
    unsigned short capacity;
};

struct QUEST_STAGE_DATA {
    unsigned short index;
    unsigned char flags;
    QUEST_STAGE_DATA() : index(0), flags(0) {}
};

class TESQuestStage {
public:
    unsigned char pad_0000[0x18];
    QUEST_STAGE_DATA data;
};

class TESQuestStageItem {
public:
    const char* GetLogEntry(const TESQuest* apOwnerQuest) const;

    unsigned char objConditions[8]; // TESCondition storage
    TESQuest* m_pNextQuest;
    BGSLocalizedStringDL LogEntry;
    unsigned char m_Data;
    unsigned char ucIndex;
    bool m_bHasLogEntry;
    TESQuest* m_pOwner;
    TESQuestStage* pOwningStage;
};

static_assert(sizeof(TESQuestStageItem) == 0x28, "Quest stage item size");

extern "C" {
    extern const TESQuestStageItem* pCurrentItemS_2;
    extern BSStringT<char, -1, DynamicMemoryManagementPol> LogEntryS_2;
}

// src: PC_PDB_2019 0x1405f93b0
const char* TESQuestStageItem::GetLogEntry(const TESQuest* apOwnerQuest) const
{
    if (!apOwnerQuest || !pOwningStage)
        return 0;

    const TESQuestStageItem*& pCurrentItemS = pCurrentItemS_2;
    BSStringT<char, -1, DynamicMemoryManagementPol>& LogEntryS = LogEntryS_2;
    if (this != pCurrentItemS) {
        pCurrentItemS = this;
        LogEntryS.Clear();

        TESFile* file = apOwnerQuest->GetQuestDataFile();
        if (file) {
            if (file->QDelocalized()) {
                BGSLocalizedStrings::ScrapStringBuffer text = LogEntry.GetText(*file);
                LogEntryS.Set(text, 0);
            } else {
                TESFile* reader = file->GetThreadSafeFile(0x4000);
                reader->FindForm(const_cast<TESQuest*>(apOwnerQuest));

                // Each INDX starts a stage. QSDT numbers its items, and CNAM holds the log text.
                bool inStage = false;
                bool inItem = false;
                bool done = false;
                unsigned int currentItem = 0;
                CHUNK_ID chunk = reader->GetTESChunk();
                while (chunk && !done) {
                    switch (static_cast<unsigned int>(chunk)) {
                    case 0x58444e49: { // INDX
                        QUEST_STAGE_DATA stagedata;
                        reader->GetChunkData(&stagedata, sizeof(stagedata));
                        if (stagedata.index == pOwningStage->data.index)
                            inStage = true;
                        else if (inStage)
                            done = true;
                        break;
                    }
                    case 0x54445351: // QSDT
                        if (inStage) {
                            if (currentItem == ucIndex)
                                inItem = true;
                            else if (inItem)
                                done = true;
                            ++currentItem;
                        }
                        break;
                    case 0x4d414e43: // CNAM
                        if (inItem) {
                            BGSLocalizedStrings::ScrapStringBuffer text = LogEntry.GetText(*reader);
                            LogEntryS.Set(text, 0);
                            done = true;
                        }
                        break;
                    }
                    if (!reader->NextChunk())
                        done = true;
                    chunk = reader->GetTESChunk();
                }
            }
        }
    }

    // Q14: Retain the conversion test before returning the cached pointer.
    return LogEntryS ? LogEntryS.GetData() : 0;
}
