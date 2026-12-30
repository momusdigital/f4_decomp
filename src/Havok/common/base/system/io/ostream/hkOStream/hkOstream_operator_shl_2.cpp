#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14174d620
hkOstream& hkOstream::operator<<(const hkStringPtr& str)
{
    if (str.cString())
    {
        m_writer->write(str.cString(), str.getLength());
    }
    else
    {
        m_writer->write("(null)", 6);
    }
    return *this;
}
