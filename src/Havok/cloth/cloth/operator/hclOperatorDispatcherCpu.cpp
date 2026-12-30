// Functions of Havok/cloth/cloth/operator/hclOperatorDispatcherCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141dd9500  Havok/cloth/cloth/operator/hclOperatorDispatcherCpu.cpp:51
struct ClothBuffer { char bufferData[0x100]; int activeIndex; };
struct TransformSet;
struct ClothSimulation;
struct ClothInstance {
    char instanceData[0x20];
    ClothSimulation** simulations;
    char simulationCapacity[8];
    ClothBuffer** buffers;
    char bufferCapacity[8];
    TransformSet** transforms;
    ClothBuffer* Active(int index) const { return buffers[buffers[index]->activeIndex]; }
};
struct hclOperatorExecutionData { float timeStep; void* scratch; ClothInstance* instance; };
struct OperatorResult { OperatorResult(); int status; };
struct hclOperator {
    const void* dispatch;
    char objectData[0x10];
    int m_type;
    OperatorResult hclSimulateOperator_executeCpu(ClothInstance*, float timeStep);
    OperatorResult hclCopyVerticesOperator_executeCpu(ClothBuffer* source, ClothBuffer* destination);
};
struct BufferPair { int first, second; };
struct BasicOperator : hclOperator { BufferPair buffers; };
struct IndexedOperator : hclOperator { char parameters[0x10]; BufferPair buffers; int third; };
struct BlendOperator : hclOperator { char parameters[0x30]; BufferPair buffers; };
struct DeformOperator : hclOperator { char parameters[0x20]; BufferPair buffers; };
struct SkinOperator : hclOperator {
    char skinData[0x44];
    int source, destination, transformSet;
    char mappingData[5];
    bool useNormals;
};
struct GatherOperator : hclOperator { char selection[0x60]; int buffer; };
struct ScatterOperator : hclOperator { char selection[0x90]; int buffer; };
struct ErrorStream { char streamData[0x20]; };
void hkErrStream_ctor(ErrorStream*, char* buffer, int size);
void hkOstream_operator_shl_char_2(ErrorStream*, const char* message);
int hkError_messageError(unsigned id, const char* message, const char* file, int line);
void hkErrStream_dtor(ErrorStream*);

void hclGatherSomeVerticesOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclGatherAllVerticesOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclMeshMeshDeformOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPNOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPNTOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclBoneSpaceMeshMeshDeformPNTBOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPNOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPNTOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclObjectSpaceMeshMeshDeformPNTBOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclSkinOperator_executeCpu_dual(hclOperator*, ClothBuffer*, TransformSet*, ClothBuffer*, void*);
void hclSkinOperator_executeCpu_linear(hclOperator*, ClothBuffer*, TransformSet*, ClothBuffer*, void*);
void hclBoneSpaceSkinPOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclBoneSpaceSkinPNOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclBoneSpaceSkinPNTOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclBoneSpaceSkinPNTBOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPNOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPNTOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclObjectSpaceSkinPNTBOperator_executeCpu(hclOperator*, TransformSet*, ClothBuffer*);
void hclBlendSomeVerticesOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*, ClothBuffer*);
void hclMoveParticlesOperator_executeCpu(hclOperator*, ClothSimulation*, ClothBuffer*);
void hclInputConvertOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclOutputConvertOperator_executeCpu(hclOperator*, ClothBuffer*, ClothBuffer*);
void hclUpdateAllVertexFramesOperator_executeCpu(hclOperator*, ClothBuffer*);
void hclUpdateSomeVertexFramesOperator_executeCpu(hclOperator*, ClothBuffer*);
void hclMeshBoneDeformOperator_executeCpu(hclOperator*, ClothBuffer*, TransformSet*);
void hclSimpleMeshBoneDeformOperator_executeCpu(hclOperator*, ClothBuffer*, TransformSet*);

void hclOperatorDispatcher_dispatchCpu(hclOperator* op, const hclOperatorExecutionData* executionData)
{
    ClothInstance* instance = executionData->instance;
    switch (op->m_type) {
    case 1: {
        op->hclSimulateOperator_executeCpu(instance, executionData->timeStep);
        return;
    }
    case 3: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclGatherSomeVerticesOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 2: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclGatherAllVerticesOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 4: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        op->hclCopyVerticesOperator_executeCpu(instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 5: {
        const BufferPair& indices = static_cast<BlendOperator*>(op)->buffers;
        hclMeshMeshDeformOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second));
        return;
    }
    case 26:
    case 27:
    case 28:
    case 29: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        ClothBuffer* first = instance->Active(indices.first);
        ClothBuffer* second = instance->Active(indices.second);
        switch (op->m_type) {
        case 26:
            hclBoneSpaceMeshMeshDeformPOperator_executeCpu(op, first, second);
            break;
        case 27:
            hclBoneSpaceMeshMeshDeformPNOperator_executeCpu(op, first, second);
            break;
        case 28:
            hclBoneSpaceMeshMeshDeformPNTOperator_executeCpu(op, first, second);
            break;
        case 29:
            hclBoneSpaceMeshMeshDeformPNTBOperator_executeCpu(op, first, second);
            break;
        }
        return;
    }
    case 30:
    case 31:
    case 32:
    case 33: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        ClothBuffer* first = instance->Active(indices.first);
        ClothBuffer* second = instance->Active(indices.second);
        switch (op->m_type) {
        case 30:
            hclObjectSpaceMeshMeshDeformPOperator_executeCpu(op, first, second);
            break;
        case 31:
            hclObjectSpaceMeshMeshDeformPNOperator_executeCpu(op, first, second);
            break;
        case 32:
            hclObjectSpaceMeshMeshDeformPNTOperator_executeCpu(op, first, second);
            break;
        case 33:
            hclObjectSpaceMeshMeshDeformPNTBOperator_executeCpu(op, first, second);
            break;
        }
        return;
    }
    case 8: {
        SkinOperator* skin = static_cast<SkinOperator*>(op);
        ClothBuffer* first = instance->Active(skin->source);
        ClothBuffer* second = instance->Active(skin->destination);
        TransformSet* transforms = instance->transforms[skin->transformSet];
        if (skin->useNormals)
            hclSkinOperator_executeCpu_dual(op, first, transforms, second, executionData->scratch);
        else
            hclSkinOperator_executeCpu_linear(op, first, transforms, second, executionData->scratch);
        return;
    }
    case 18:
    case 19:
    case 20:
    case 21: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        ClothBuffer* second = instance->Active(indices.first);
        TransformSet* transforms = instance->transforms[indices.second];
        switch (op->m_type) {
        case 18:
            hclBoneSpaceSkinPOperator_executeCpu(op, transforms, second);
            break;
        case 19:
            hclBoneSpaceSkinPNOperator_executeCpu(op, transforms, second);
            break;
        case 20:
            hclBoneSpaceSkinPNTOperator_executeCpu(op, transforms, second);
            break;
        case 21:
            hclBoneSpaceSkinPNTBOperator_executeCpu(op, transforms, second);
            break;
        }
        return;
    }
    case 22:
    case 23:
    case 24:
    case 25: {
        const BufferPair& indices = static_cast<DeformOperator*>(op)->buffers;
        ClothBuffer* second = instance->Active(indices.first);
        TransformSet* transforms = instance->transforms[indices.second];
        switch (op->m_type) {
        case 22:
            hclObjectSpaceSkinPOperator_executeCpu(op, transforms, second);
            break;
        case 23:
            hclObjectSpaceSkinPNOperator_executeCpu(op, transforms, second);
            break;
        case 24:
            hclObjectSpaceSkinPNTOperator_executeCpu(op, transforms, second);
            break;
        case 25:
            hclObjectSpaceSkinPNTBOperator_executeCpu(op, transforms, second);
            break;
        }
        return;
    }
    case 10: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclBlendSomeVerticesOperator_executeCpu(op, instance->Active(indices.first), instance->Active(indices.second), instance->Active(static_cast<IndexedOperator*>(op)->third));
        return;
    }
    case 11: {
        const BufferPair& indices = static_cast<IndexedOperator*>(op)->buffers;
        hclMoveParticlesOperator_executeCpu(op, instance->simulations[indices.first], instance->Active(indices.second));
        return;
    }
    case 14: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclInputConvertOperator_executeCpu(op, instance->buffers[indices.first], instance->buffers[indices.second]);
        return;
    }
    case 15: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclOutputConvertOperator_executeCpu(op, instance->buffers[indices.second], instance->buffers[indices.first]);
        return;
    }
    case 12: {
        hclUpdateAllVertexFramesOperator_executeCpu(op, instance->Active(static_cast<GatherOperator*>(op)->buffer));
        return;
    }
    case 13: {
        hclUpdateSomeVertexFramesOperator_executeCpu(op, instance->Active(static_cast<ScatterOperator*>(op)->buffer));
        return;
    }
    case 16: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclMeshBoneDeformOperator_executeCpu(op, instance->Active(indices.first), instance->transforms[indices.second]);
        return;
    }
    case 17: {
        const BufferPair& indices = static_cast<BasicOperator*>(op)->buffers;
        hclSimpleMeshBoneDeformOperator_executeCpu(op, instance->Active(indices.first), instance->transforms[indices.second]);
        return;
    }
    default: {
        char assertBuf[512];
        ErrorStream ostr;
        hkErrStream_ctor(&ostr, assertBuf, sizeof(assertBuf));
        hkOstream_operator_shl_char_2(&ostr, "Unknown operator");
        if (hkError_messageError(0x20238843, assertBuf, "Operator\\hclOperatorDispatcherCpu.cpp", 346))
            __debugbreak();
        hkErrStream_dtor(&ostr);
    }
    }
}
