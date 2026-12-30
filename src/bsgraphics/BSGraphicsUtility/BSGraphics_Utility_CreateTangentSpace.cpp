#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "types/ScrapHeap.h"

namespace BSGraphics {
namespace Utility {

// src: PC_PDB_2019 0x141d287c0
void CreateTangentSpace(unsigned auiNumTriangles, unsigned short *apIndices,
                        unsigned auiNumVertices, NiPoint3 *apPositions,
                        NiPoint2 *apTexCoords, NiPoint3 *apNormals,
                        NiPoint3 *apBinormals_out, NiPoint3 *apTangents_out) {
  ScrapHeap *heap = MemoryManager::Instance().GetThreadScrapHeap();
  const unsigned bytes = auiNumVertices * unsigned(sizeof(NiPoint3));
  void *buffer = heap->Allocate(bytes, 8);
  memset(buffer, 0, bytes);
  NiPoint3 *tangents = static_cast<NiPoint3 *>(buffer);

  for (unsigned i = 0; i < auiNumTriangles; ++i) {
    const unsigned index = i * 3;
    // Each index is sign-extended before addressing a vertex.
    const short a = static_cast<short>(apIndices[index]),
                b = static_cast<short>(apIndices[index + 1]),
                c = static_cast<short>(apIndices[index + 2]);
    if (a == b || b == c || a == c)
      continue;
    const NiPoint3 &p0 = apPositions[a], &p1 = apPositions[b],
                   &p2 = apPositions[c];
    const NiPoint2 &uv0 = apTexCoords[a], &uv1 = apTexCoords[b],
                   &uv2 = apTexCoords[c];
    const float x1 = p1.x - p0.x;
    const float y1 = p1.y - p0.y;
    const float z1 = p1.z - p0.z;
    const float x2 = p2.x - p0.x;
    const float y2 = p2.y - p0.y;
    const float z2 = p2.z - p0.z;
    const float s1 = uv1.x - uv0.x;
    const float s2 = uv2.x - uv0.x;
    const float t1 = uv1.y - uv0.y;
    const float t2 = uv2.y - uv0.y;
    const float r = 1.0f / (s1 * t2 - s2 * t1);
    const float tx = (t2 * x1 - t1 * x2) * r, ty = (t2 * y1 - t1 * y2) * r,
                tz = (t2 * z1 - t1 * z2) * r;
    const NiPoint3 tangent(tx, ty, tz);
    NiPoint3 &tangentA = tangents[a], &tangentB = tangents[b],
             &tangentC = tangents[c];
    tangentA += tangent;
    tangentB += tangent;
    tangentC += tangent;
  }

  for (unsigned short i = 0; i < auiNumVertices; ++i) {
    const NiPoint3 &normal = apNormals[i];
    NiPoint3 &binormal = apBinormals_out[i];
    apTangents_out[i] = normal;
    apTangents_out[i] *= -normal.Dot(tangents[i]);
    apTangents_out[i] += tangents[i];
    const NiPoint3 direction = apTangents_out[i];
    binormal = normal.Cross(direction);

    {
      const float length = apTangents_out[i].Length();
      if (length > 1e-6f) {
        const float reciprocal = 1.0f / length;
        apTangents_out[i] = apTangents_out[i] * reciprocal;
      } else {
        apTangents_out[i] = NiPoint3(0, 0, 0);
      }
    }
    {
      const float length = binormal.Length();
      if (length > 1e-6f) {
        const float reciprocal = 1.0f / length;
        binormal = binormal * reciprocal;
      } else {
        binormal = NiPoint3(0, 0, 0);
      }
    }
  }
  heap->Deallocate(tangents);
}
} // namespace Utility
} // namespace BSGraphics
