// Functions of bsshader/ImageSpaceEffectAmbientOcclusion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"

// @f4 0x14286aba0  bsshader/ImageSpaceEffectAmbientOcclusion.cpp:39
// src: PC_PDB_2019 0x14286aba0
namespace {
double Gauss1D(double aX, double aSigma)
{
    return exp(-(aX * aX) / (aSigma * 2.0 * aSigma)) / sqrt(aSigma * 6.2831853f * aSigma);
}
}
double Gauss1D_double(double aX, double aSigma) { return Gauss1D(aX, aSigma); }

// @f4 0x14286ac00  bsshader/ImageSpaceEffectAmbientOcclusion.cpp:46
extern void BSCoreMessage_DebugString(const char *format, ...);
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *, unsigned, unsigned);
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned,
                          unsigned, unsigned);

struct BlurWeights : BSTArrayHeapAllocator, BSTArrayBase {
  void resize(unsigned count) {
    if (count && count != size && count > capacity) {
      bool ok;
      if (!capacity)
        ok = BSTArrayHeapAllocator_Allocate(this, count, sizeof(float));
      else
        ok = BSTArrayHeapAllocator_Reallocate(this, count, size, 0, 0, sizeof(float));
      if (!ok)
        return;
    }
    size = count;
  }
  bool empty() const { return size == 0; }
  struct Iterator {
    float *p;
    Iterator(float *value) : p(value) {}
    float &operator*() const { return *p; }
    Iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const Iterator &o) const { return p != o.p; }
  };
  Iterator begin() const { return empty() ? 0 : static_cast<float *>(data); }
  Iterator end() const {
    return empty() ? 0 : static_cast<float *>(data) + size;
  }
  float &operator[](unsigned i) { return static_cast<float *>(data)[i]; }
};
extern BlurWeights BlurKernel;

// src: STRING "Computing AO blur kernel"
bool ComputeAOBlurKernel(float afSigma) {
  unsigned width = static_cast<unsigned>(ceilf(afSigma * 6.0f));
  if (!(width & 1))
    ++width;
  BSCoreMessage_DebugString("Computing AO blur kernel with sigma=%f (width=%u)...", afSigma,
                width);
  if (width > 16)
    return false;

  BlurKernel.resize(width);
  float sum = 0.0f;
  float upper = 3.0f * afSigma;
  float lower = -upper;
  for (unsigned i = 0; i < width; ++i) {
    float t = static_cast<float>(i) / (width - 1);
    double x = lower + t * (upper - lower);
    double deviation = afSigma;
    float weight =
        static_cast<float>(exp(-(x * x / (2.0 * deviation * deviation))) /
                           sqrt((2.0 * 3.1415927f) * deviation * deviation));
    BlurKernel[i] = weight;
    sum += weight;
  }
  for (float &weight : BlurKernel)
    weight /= sum;
  return true;
}
