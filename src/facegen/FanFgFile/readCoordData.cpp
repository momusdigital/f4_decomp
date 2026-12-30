#include <vector>
#include "types/MemoryManager.h"
#include "types/FutBinaryFileC.h"
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
inline void operator delete(void *p) throw() {
  if (!p)
    return;
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
}
struct CoordMatrix {
  std::vector<float> data;
  unsigned rows, cols;
  void resize(int count) {
    rows = count;
    cols = 1;
    data.resize(count);
  }
};
// src: PC_PDB_2019 0x142931720
bool readCoordData(FutBinaryFileC &bfile, unsigned &egmKey, unsigned &egtKey,
                   unsigned &numResiduals, unsigned &detailTexture,
                   CoordMatrix &coordGs, CoordMatrix &coordGa,
                   CoordMatrix &coordTs, CoordMatrix &coordTa) {
  unsigned numGs, numGa, numTs, numTa;
  if (!bfile.read(&egmKey, 4, 1))
    return false;
  if (!bfile.read(&egtKey, 4, 1))
    return false;
  if (!bfile.read(&numGs, 4, 1))
    return false;
  if (!bfile.read(&numGa, 4, 1))
    return false;
  if (!bfile.read(&numTs, 4, 1))
    return false;
  if (!bfile.read(&numTa, 4, 1))
    return false;
  if (!bfile.read(&numResiduals, 4, 1))
    return false;
  if (!bfile.read(&detailTexture, 4, 1))
    return false;
  coordGs.resize(numGs);
  coordGa.resize(numGa);
  coordTs.resize(numTs);
  coordTa.resize(numTa);
  std::vector<short> tmpVect;
  if (numGs) {
    tmpVect.resize(numGs);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numGs))
      return false;
    for (unsigned i = 0; i < numGs; ++i) {
      float &entry = coordGs.data[(size_t)i * coordGs.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numGa) {
    tmpVect.resize(numGa);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numGa))
      return false;
    for (unsigned i = 0; i < numGa; ++i) {
      float &entry = coordGa.data[(size_t)i * coordGa.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numTs) {
    tmpVect.resize(numTs);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numTs))
      return false;
    for (unsigned i = 0; i < numTs; ++i) {
      float &entry = coordTs.data[(size_t)i * coordTs.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numTa) {
    tmpVect.resize(numTa);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numTa))
      return false;
    for (unsigned i = 0; i < numTa; ++i) {
      float &entry = coordTa.data[(size_t)i * coordTa.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  return true;
}
