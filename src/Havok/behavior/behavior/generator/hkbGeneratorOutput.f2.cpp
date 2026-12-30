// Functions of Havok/behavior/behavior/generator/hkbGeneratorOutput in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14187da00  Havok/behavior/behavior/generator/hkbGeneratorOutput.cpp:73
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setPoseLocalDense@hkbGeneratorOutput@@QEAAXXZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/hkbGeneratorOutput.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkbGeneratorOutput;
class hkbGeneratorOutput
{
public:
	struct TrackHeader;
	struct TrackMasterHeader;
	struct Tracks;
	enum TrackTypes {};
	enum TrackFlags {};
	struct TrackHeader
	{
		short m_capacity;
		short m_numData;
		short m_dataOffset;
		short m_elementSizeBytes;
		float m_onFraction;
		hkFlags<hkbGeneratorOutput::TrackFlags,signed char> m_flags;
		hkEnum<hkbGeneratorOutput::TrackTypes,signed char> m_type;
	};
	struct TrackMasterHeader
	{
		int m_numBytes;
		int m_numTracks;
		char m_unused[8];
	};
	struct Tracks
	{
		hkbGeneratorOutput::TrackMasterHeader m_masterHeader;
		hkbGeneratorOutput::TrackHeader m_trackHeaders[1];
	};
	void setPoseLocalDense();
	hkbGeneratorOutput::Tracks* m_tracks;
	bool m_deleteTracks;
};
void hkbGeneratorOutput::setPoseLocalDense()
{
    hkbGeneratorOutput::Tracks* __restrict t = m_tracks;
    if (t->m_masterHeader.m_numTracks > 2)
    {
        hkbGeneratorOutput::TrackHeader& h = t->m_trackHeaders[2];
        if (h.m_flags.noneIsSet(0x10))
        {
            int n = h.m_numData + 1;
            float* w = (float*)((char*)t + (__int64)h.m_numData * 48 + h.m_dataOffset);
            for (long long i = 0; n > i; i++)
            {
                if (0.0f == w[i])
                {
                    w[i] = 1.0f;
                }
            }
        }
    }
}
