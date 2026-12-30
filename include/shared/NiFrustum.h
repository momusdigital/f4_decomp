#pragma once
#include "f4_common.h"

class NiFrustum {
public:
  float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
  bool m_bOrtho;
};
