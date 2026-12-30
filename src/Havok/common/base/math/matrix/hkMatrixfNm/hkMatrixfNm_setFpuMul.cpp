#include "hkPlanarPrelude.h"
// src: PC_PDB_2019 0x1418ca4c0
void hkMatrixfNm::setFpuMul(const hkMatrixfNm &a, const hkMatrixfNm &b) {
  setSize(a.m_numRows, b.m_numCols);
  for (int c = 0; c < b.m_numCols; ++c) {
    for (int r = 0; r < a.m_numRows; ++r) {
      float sum = 0.0f;
      for (int k = 0; k < b.m_numRows; ++k)
        sum += a(r, k) * b(k, c);
      (*this)(r, c) = sum;
    }
  }
}
