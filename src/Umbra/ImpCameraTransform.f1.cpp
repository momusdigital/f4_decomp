// Functions of Umbra/ImpCameraTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stddef.h>

// @f4 0x1429017a0
namespace Umbra
{
    // src: modding community, Umbra matrix and camera transform types.
    struct Matrix4x4
    {
        float elements[16];

        Matrix4x4& operator=(const Matrix4x4& source)
        {
            for (unsigned int element = 0; element < 16; ++element)
                elements[element] = source.elements[element];
            return *this;
        }
    };

    struct Vector4
    {
        float x, y, z, w;
    };

    struct Vector3
    {
        float x, y, z;
    };

    // src: reasoned names from the perspective matrix and camera state.
    struct Frustum
    {
        float left, right, top, bottom, nearPlane, farPlane;
        float aspectRatio;
    };

    class ImpCameraTransform
    {
    public:
        void update();

    private:
        Matrix4x4 worldToClip;
        Vector4 userClipPlanes[16];
        Vector3 cameraPosition;
        int userClipPlaneCount;
        int depthRange;
        Matrix4x4 worldToCamera;
        Frustum frustum;
        int matrixFormat;
        bool hasFrustum;
    };
}

void UmbraMatrix4x4Transpose(float (*matrix)[4]);
Umbra::Matrix4x4 Umbra_operator_mul_Matrix4x4(const Umbra::Matrix4x4& view, const Umbra::Matrix4x4& projection);
void Umbra_Matrix4x4_invert(Umbra::Matrix4x4* result, const Umbra::Matrix4x4* matrix);

// src: reasoned name, rebuilds the combined camera projection and position.
void Umbra::ImpCameraTransform::update()
{
    if (hasFrustum)
    {
        // Q14: Declare the projection before copying the view in adjacent pairs.
        Matrix4x4 projection;
        Matrix4x4 view;
        for (int element = 0; element < 16; element += 2)
            memcpy(&view.elements[element], &worldToCamera.elements[element], 2 * sizeof(float));
        if (matrixFormat == 0)
            UmbraMatrix4x4Transpose(reinterpret_cast<float (*)[4]>(view.elements));

        // Q14: Fill each projection row before calculating the next.
        const float twiceNear = frustum.nearPlane * 2.0f;
        const float width = frustum.right - frustum.left;
        projection.elements[0] = twiceNear / width;
        projection.elements[1] = 0.0f;
        projection.elements[2] = (frustum.left + frustum.right) / width;
        projection.elements[3] = 0.0f;
        projection.elements[4] = 0.0f;

        const float height = frustum.top - frustum.bottom;
        projection.elements[5] = twiceNear / height;
        projection.elements[6] = (frustum.bottom + frustum.top) / height;
        projection.elements[7] = 0.0f;
        projection.elements[8] = 0.0f;
        projection.elements[9] = 0.0f;

        const float depth = frustum.farPlane - frustum.nearPlane;
        projection.elements[10] = frustum.farPlane / depth;
        projection.elements[11] = (frustum.nearPlane * -1.0f) * frustum.farPlane / depth;
        projection.elements[12] = 0.0f;
        projection.elements[13] = 0.0f;
        projection.elements[14] = 1.0f;
        projection.elements[15] = 0.0f;

        worldToClip = Umbra_operator_mul_Matrix4x4(view, projection);

        Umbra_Matrix4x4_invert(&view, &view);
        const Vector3 position = {view.elements[3], view.elements[7], view.elements[11]};
        cameraPosition = position;
    }
}
