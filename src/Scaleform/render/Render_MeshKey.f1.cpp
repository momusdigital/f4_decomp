// Functions of Scaleform/render/Render_MeshKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <array>
#include <math.h>

// @f4 0x14236da60  Scaleform/render/Render_MeshKey.cpp:224
namespace Scaleform {
namespace Render {
template <class T> class Matrix2x4 {
public:
  T M[2][4];
  void TransformVector(T *x, T *y) const {
    T oldX = *x, oldY = *y;
    *x = M[0][0] * oldX + M[0][1] * oldY;
    *y = M[1][0] * oldX + M[1][1] * oldY;
  }
  Matrix2x4 &SetParlToParl(const T *, const T *);
  Matrix2x4 &SetRectToParl(T x1, T y1, T x2, T y2, const T *dst) {
    std::array<T, 6> src = {{x1, y1, x2, y1, x2, y2}};
    return SetParlToParl(src.data(), dst);
  }
  Matrix2x4 &AppendRotation(T);
};
class MeshKey {
public:
  static bool CalcMatrixKey_NonOpt(const Matrix2x4<float> &m, float *key,
                                   Matrix2x4<float> *m2);
};

// src: PC_PDB_2019 0x14236da60
bool MeshKey::CalcMatrixKey_NonOpt(const Matrix2x4<float> &m, float *key,
                                   Matrix2x4<float> *m2) {
  const float x1 = m.M[0][0], y1 = m.M[1][0];
  const float x2 = m.M[0][1], y2 = m.M[1][1];
  float len1 = x1 * x1 + y1 * y1, len2 = x2 * x2 + y2 * y2;
  if (len1 == 0 || len2 == 0)
    return false;
  float width = sqrtf(len1);
  float height = float(fabs(double(x1 * (y2 - y1) - y1 * (x2 - x1)))) / width;
  if (height < 1e-8f)
    return false;
  float projection = (x1 * x2 + y1 * y2) * width / len1;
  key[0] = width;
  key[1] = sqrtf(len2);
  key[2] = projection >= 0 ? 1 + projection / height
                           : height / (height - projection);
  if (m2) {
    float p[8] = {0, 0, width, 0, width + projection, height};
    m2->SetRectToParl(0, 0, 1, 1, p);
    p[0] = 1;
    p[1] = 0;
    p[2] = 0.70710678f;
    p[3] = 0.70710678f;
    p[4] = 0;
    p[5] = 1.05f;
    p[6] = -0.70710678f;
    p[7] = 0.70710678f;
    float longest = 0;
    unsigned index = 4;
    for (unsigned i = 0; i < 8; i += 2) {
      m2->TransformVector(&p[i], &p[i + 1]);
      float length = p[i] * p[i] + p[i + 1] * p[i + 1];
      if (length > longest) {
        longest = length;
        index = i;
      }
    }
    m2->AppendRotation(1.57079632679f - atan2f(p[index + 1], p[index]));
  }
  return true;
}
} // namespace Render
} // namespace Scaleform
