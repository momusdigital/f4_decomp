#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// hkMatrix4f_set4x4RowMajor: 111 bytes.
// Real name (PC_PDB_2019): hkMatrix4f::set4x4RowMajor
// Declaration: void hkMatrix4f::set4x4RowMajor(double const* p)
// Decorated: ?set4x4RowMajor@hkMatrix4f@@QEAAXPEBN@Z
// Original source file: Havok/Common/Base/Math/Matrix/hkMatrix4f.cpp
// Tag it: // src: PC_PDB_2019 0x14197dbc0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14197dbc0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


// src: PC_PDB_2019 0x14197dbc0
void hkMatrix4f::set4x4RowMajor(const hkDouble64* p)
{
	hkVector4f c0, c1, c2, c3;
	c0.load<4>(p);
	c1.load<4>(p + 4);
	c2.load<4>(p + 8);
	c3.load<4>(p + 12);
	_MM_TRANSPOSE4_PS(c0.m_quad, c1.m_quad, c2.m_quad, c3.m_quad);
	m_col0 = c0;
	m_col1 = c1;
	m_col2 = c2;
	m_col3 = c3;
}
