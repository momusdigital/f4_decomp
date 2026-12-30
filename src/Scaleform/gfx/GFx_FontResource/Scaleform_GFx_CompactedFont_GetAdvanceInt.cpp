#include "f4_common.h"
namespace Scaleform {
template<class T,unsigned Shift,unsigned PageCount,unsigned Stat> class ArrayPagedLH_POD {public:unsigned __int64 field00,field08,field10,field18;T** Pages;T operator[](size_t index)const{return Pages[index>>Shift][index&((1u<<Shift)-1)];}};
namespace GFx {
template<class A> class PathDataDecoder {public:A const* Data;unsigned ReadS16(unsigned pos)const{return unsigned((*Data)[pos])|int(static_cast<short>(unsigned((*Data)[pos+1])<<8));}};
template<class A> class CompactedFont {public:unsigned __int64 field00,field08;PathDataDecoder<A> Decoder;unsigned NumGlyphs,GlyphInfoTablePos;unsigned GetAdvanceInt(unsigned glyphIndex)const;};
// src: PC_PDB_2019 0x14230a320
template<> unsigned CompactedFont<ArrayPagedLH_POD<unsigned char,12,256,261> >::GetAdvanceInt(unsigned glyphIndex)const{return Decoder.ReadS16((GlyphInfoTablePos+glyphIndex*8)+2);}
}}

