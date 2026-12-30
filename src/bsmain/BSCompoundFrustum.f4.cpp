// Functions of bsmain/BSCompoundFrustum in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141cf28f0  bsmain/BSCompoundFrustum.cpp:1010
struct ExpressionToken
{
    int32_t op;
    int32_t trueTarget;
    int32_t falseTarget;
};

struct ExpressionTokenArray
{
    ExpressionToken* data;
    uint32_t capacity;
    uint32_t pad0C;
    int32_t size;

    ExpressionToken& operator[](uint32_t index) { return data[index]; }
};

struct ScratchBuffer;
void MemoryManager_AutoScrapBuffer_ctor_uint64(ScratchBuffer* buffer, size_t size, size_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(ScratchBuffer* buffer);

struct ScratchBuffer
{
    void* data;
    ScratchBuffer(size_t size, size_t alignment) { MemoryManager_AutoScrapBuffer_ctor_uint64(this, size, alignment); }
    ~ScratchBuffer() { MemoryManager_AutoScrapBuffer_dtor(this); }
};

extern __declspec(thread) int32_t etMemContextS;
bool BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(ExpressionTokenArray* array, int32_t newSize);

struct AllocationContextScope
{
    int32_t previous;
    AllocationContextScope(int32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~AllocationContextScope() { etMemContextS = previous; }
};

struct BSCompoundFrustum
{
    void* kPlanes_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    ExpressionTokenArray tokens;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t kViewFrustum_m_Pad;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t pCamera;
    uint64_t pCPUFeatures;
    uint32_t iFreePlane;
    int32_t tokenCount;
    int32_t entryIndex;
    uint8_t bSkipViewFrustum;
    bool compiled;

    void BSCompoundFrustum_PrethreadOpList();
};

void BSCompoundFrustum::BSCompoundFrustum_PrethreadOpList()
{
    AllocationContextScope context(0x18);

    if (!compiled && tokenCount > 0)
    {
        int32_t trueIndex = tokenCount + 1;
        int32_t falseIndex = tokenCount + 2;
        if (tokenCount + 3 >= tokens.size)
        {
            BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(&tokens, tokens.size + 10);
        }

        tokens[tokenCount].op = 1;
        tokens[tokenCount + 1].op = 2;
        tokens[tokenCount + 2].op = 3;

        int32_t halfCount = tokenCount / 2;
        ScratchBuffer buffer(static_cast<size_t>(3 * halfCount) * sizeof(int32_t), 8);

        int32_t* groupStack = static_cast<int32_t*>(buffer.data);
        int32_t* groupEnds = groupStack + halfCount;
        int32_t* groupIds = groupEnds + halfCount;

        int32_t nextGroup = 1;
        groupStack[0] = 0;
        int32_t depth = 0;

        for (int32_t i = 0; i < tokenCount + 1; ++i)
        {
            switch (tokens[i].op)
            {
            case 1:
                groupEnds[0] = i;
                if (depth != 0)
                {
                    tokenCount = 0;
                    return;
                }
                break;
            case 4:
            case 5:
                ++depth;
                groupStack[depth] = nextGroup++;
                break;
            case 6:
                groupEnds[groupStack[depth]] = i;
                --depth;
                break;
            case 7:
            case 8:
                ++i;
                break;
            }
        }

        memset(groupStack, 0, halfCount * sizeof(int32_t));
        groupStack[0] = 0;
        groupIds[0] = 0;

        bool hasLeaf = false;
        int32_t nextGroupId = 1;
        int32_t opDepth = 0;

        for (int32_t i = 0; i < tokenCount + 1; ++i)
        {
            int32_t op = tokens[i].op;
            switch (op)
            {
            case 1:
                tokens[i].trueTarget = trueIndex;
                tokens[i].falseTarget = falseIndex;
                break;
            case 6:
                --opDepth;
                switch (groupStack[opDepth])
                {
                case 0:
                    tokens[i].trueTarget = i + 1;
                    tokens[i].falseTarget = i + 1;
                    break;
                case 4:
                    tokens[i].trueTarget = i + 1;
                    tokens[i].falseTarget = groupEnds[groupIds[opDepth]];
                    break;
                case 5:
                    tokens[i].trueTarget = groupEnds[groupIds[opDepth]];
                    tokens[i].falseTarget = i + 1;
                    break;
                }
                break;
            case 7:
            case 8:
                if (!hasLeaf)
                {
                    entryIndex = i;
                    hasLeaf = true;
                }
                switch (groupStack[opDepth])
                {
                case 0:
                    tokens[i].trueTarget = tokenCount;
                    tokens[i].falseTarget = tokenCount;
                    break;
                case 4:
                    tokens[i].trueTarget = i + 2;
                    tokens[i].falseTarget = groupEnds[groupIds[opDepth]];
                    break;
                case 5:
                    tokens[i].trueTarget = groupEnds[groupIds[opDepth]];
                    tokens[i].falseTarget = i + 2;
                    break;
                }
                ++i;
                break;
            case 4:
            case 5:
                groupStack[opDepth + 1] = op;
                groupIds[opDepth + 1] = nextGroupId++;
                ++opDepth;
                tokens[i].trueTarget = i + 1;
                tokens[i].falseTarget = i + 1;
                break;
            }
        }

        if (!hasLeaf)
        {
            entryIndex = trueIndex;
            compiled = true;
            return;
        }

        for (int32_t i = entryIndex; i < tokenCount; ++i)
        {
            int32_t op = tokens[i].op;
            if (op == 7 || op == 8)
            {
                bool done = false;
                while (!done)
                {
                    ExpressionToken& target = tokens[tokens[i].trueTarget];
                    if (target.op == 7 || target.op == 8 || target.op == 2 || target.op == 3)
                        done = true;
                    else
                        tokens[i].trueTarget = target.trueTarget;
                }
                done = false;
                while (!done)
                {
                    ExpressionToken& target = tokens[tokens[i].falseTarget];
                    if (target.op == 7 || target.op == 8 || target.op == 2 || target.op == 3)
                        done = true;
                    else
                        tokens[i].falseTarget = target.falseTarget;
                }
                ++i;
            }
        }

    }

    compiled = true;
}
