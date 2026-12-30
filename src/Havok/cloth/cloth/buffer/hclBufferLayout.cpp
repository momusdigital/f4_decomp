// Functions of Havok/cloth/cloth/buffer/hclBufferLayout in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1420101a0  Havok/cloth/cloth/buffer/hclBufferLayout.cpp:29
extern const char str_empty_2[], str_s_vector_size_doesn_t_match_it_s_vector[], str_s_vector_size_should_be_zero_as_it_s_not[],
    str_bytes_does_this_match_it_s_vector_conver[];
extern int hkError_messageWarning(int, const char *, const char *, int);
struct hclBufferLayout {
  enum VectorConversion { Vector4, Vector3, PackedVector, Short3, Half3 };
  struct BufferElement {
    hkEnum<VectorConversion, unsigned char> m_vectorConversion;
    unsigned char m_vectorSize, m_slotId, m_slotStart;
  };
  struct Slot {
    unsigned char m_flags, m_stride;
  };
  BufferElement m_elementsLayout[4];
  Slot m_slots[4];
  void checkLayoutValidity();
};
// src: PC_PDB_2019 0x1420101a0
void hclBufferLayout::checkLayoutValidity() {
  for (int i = 0; i < 4; ++i) {
    const BufferElement &e = m_elementsLayout[i];
    unsigned char slot = e.m_slotId;
    if (e.m_slotStart + m_elementsLayout[i].m_vectorSize >
        m_slots[slot].m_stride) {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof assertBuf);
      ostr << "Component " << i << " goes over the stride size of slot "
             << int(slot) << str_empty_2;
      hkError_messageWarning(0xabba7aaa, assertBuf, "Buffer\\hclBufferLayout.cpp", 40);
    }
    int expected = 0;
    VectorConversion conversion = e.m_vectorConversion;
    switch (conversion) {
    case 0:
      expected = 16;
      break;
    case 1:
      expected = 12;
      break;
    case 2:
      expected = 4;
      break;
    case 3:
      expected = 6;
      break;
    case 4:
      expected = 6;
      break;
    }
    if (e.m_vectorConversion < 20) {
      if (e.m_vectorSize != expected) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof assertBuf);
        ostr << "Component " << i << str_s_vector_size_doesn_t_match_it_s_vector;
        hkError_messageWarning(0xabba7aab, assertBuf, "Buffer\\hclBufferLayout.cpp", 74);
      }
    } else if (e.m_vectorConversion == 250) {
      if (e.m_vectorSize) {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof assertBuf);
        ostr << "Component " << i << str_s_vector_size_should_be_zero_as_it_s_not;
        hkError_messageWarning(0xabba7aac, assertBuf, "Buffer\\hclBufferLayout.cpp", 82);
      }
    } else {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof assertBuf);
      char size = static_cast<char>(e.m_vectorSize);
      ostr << "Component " << i << "'s vector size = " << size
             << str_bytes_does_this_match_it_s_vector_conver;
      hkError_messageWarning(0xabba7aad, assertBuf, "Buffer\\hclBufferLayout.cpp", 87);
    }
  }
  for (int i = 0; i < 4; ++i) {
    for (int j = i + 1; j < 4; ++j) {
      const BufferElement &a = m_elementsLayout[i], &b = m_elementsLayout[j];
      if (a.m_slotId == b.m_slotId) {
        hkBool overlap = true;
        if (a.m_slotStart >= b.m_slotStart + b.m_vectorSize)
          overlap = false;
        if (b.m_slotStart >= a.m_slotStart + a.m_vectorSize)
          overlap = false;
        if (overlap) {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof assertBuf);
          ostr << "Component " << i << " and " << j << " overlap in slot "
                 << int(a.m_slotId) << str_empty_2;
          hkError_messageWarning(0xabba7aae, assertBuf, "Buffer\\hclBufferLayout.cpp", 107);
        }
      }
    }
  }
}
