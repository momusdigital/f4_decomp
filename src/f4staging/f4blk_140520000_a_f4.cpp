// src/f4staging/f4blk_140520000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x14052a300
namespace f4m_14052a300 {
extern const char DAT_142ca02e8[], DAT_142c59088[], DAT_142ca0308[];

struct DiagnosticRecord {
    uint32_t id;
    BSFixedString name;
    uint32_t firstKey;
    uint32_t secondKey;
};

struct QueueAllocator_FUN_141b13830 {
    QueueAllocator_FUN_141b13830() throw();
    void* state;
};

template <class T>
struct DiagnosticBlock {
    T entries[32];
    DiagnosticBlock* next;
};

template <class T>
struct DiagnosticQueue {
    typedef DiagnosticBlock<T> Block;

    DiagnosticQueue() throw()
        : firstBlock(0), lastLink(&firstBlock), lastBlock(0),
          spareBlocks(0), back(0), front(0), count(0) {}

    QueueAllocator_FUN_141b13830 allocator;
    Block* firstBlock;
    Block** lastLink;
    Block* lastBlock;
    Block* spareBlocks;
    T* back;
    T* front;
    uint32_t count;
};

typedef DiagnosticQueue<BSFixedString> DiagnosticNames;

class ChunkQueue_14054a010 : public DiagnosticQueue<DiagnosticRecord> {
public:
    ~ChunkQueue_14054a010() throw();
};

void FUN_141b21a30(void*, ChunkQueue_14054a010*, uint32_t*, uint32_t*) throw();
void FUN_141b21cd0(uint32_t, bool, DiagnosticNames*) throw();
void FUN_141b21d20(uint32_t, bool, DiagnosticNames*) throw();
void FUN_14053dd80(const ChunkQueue_14054a010*, DiagnosticNames**) throw();
void FUN_1400390c0(DiagnosticNames*) throw();
void FUN_141262e90(void*, const char*, ...) throw();
int FormatTextBuffer(char*, size_t, const char*, ...) throw();
const char* FUN_141b41fe0(const BSFixedString*) throw();

extern int (*DAT_142c17918)(char*, size_t, const char*);
extern void* DAT_1458e0ae0;
extern void* DAT_1458d0780;
extern const char DAT_142ca0300[], DAT_142ca0304[];

bool FUN_14052a300(const void*, const char*, void*, void*, void*, void*, double*, uint32_t*) {
    uint32_t firstKey;
    uint32_t secondKey;
    ChunkQueue_14054a010 layers;
    FUN_141b21a30(DAT_1458d0780, &layers, &firstKey, &secondKey);

    FUN_141262e90(DAT_1458e0ae0, DAT_142ca02e8);
    DiagnosticNames names;
    FUN_141b21cd0(firstKey, true, &names);
    FUN_141b21d20(secondKey, true, &names);

    char output[256];
    output[0] = 0;
    memset(output + 1, 0, sizeof(output) - 1);
    FormatTextBuffer(output, sizeof(output), DAT_142ca0304);

    uint32_t remaining = names.count;
    if (remaining) {
        DiagnosticNames::Block* block = names.firstBlock;
        const BSFixedString* name = names.front;
        const BSFixedString* end = block->entries + 32;
        bool first = true;
        do {
            --remaining;
            if (!first)
                DAT_142c17918(output, sizeof(output), DAT_142ca0300);
            DAT_142c17918(output, sizeof(output), FUN_141b41fe0(name));
            ++name;
            first = false;
            if (name >= end) {
                block = block->next;
                if (block) {
                    name = block->entries;
                    end = block->entries + 32;
                }
            }
        } while (remaining);
    } else {
        DAT_142c17918(output, sizeof(output), DAT_142c59088);
    }
    FUN_141262e90(DAT_1458e0ae0, output);
    FUN_141262e90(DAT_1458e0ae0, DAT_142ca0308);
    if (layers.count > 0) {
        DiagnosticNames* scratchNames = &names;
        FUN_14053dd80(&layers, &scratchNames);
    }
    FUN_1400390c0(&names);
    return true;
}
}   // namespace f4m_14052a300
