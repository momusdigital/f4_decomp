/* expat 2.1.0, xmlparse.c: normalizePublicId, the library's own text, unchanged. The declarations before it are copied from the
 * library's own headers and files, with the game's build configuration applied. */

// src: expat 2.1.0 expat_external.h
typedef char XML_Char;

// src: expat 2.1.0 xmlparse.c
#define XML_T(x) x

// src: expat 2.1.0 internal.h
#define FASTCALL

// src: f4decomp symbol map
/* expat declares this function static (file-local); it is written here with external linkage, because the checker cannot see a static function that nothing in this file calls. */
void FASTCALL
normalizePublicId(XML_Char *publicId)
{
  XML_Char *p = publicId;
  XML_Char *s;
  for (s = publicId; *s; s++) {
    switch (*s) {
    case 0x20:
    case 0xD:
    case 0xA:
      if (p != publicId && p[-1] != 0x20)
        *p++ = 0x20;
      break;
    default:
      *p++ = *s;
    }
  }
  if (p != publicId && p[-1] == 0x20)
    --p;
  *p = XML_T('\0');
}
