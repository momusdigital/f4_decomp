/* Stock expat 2.1.0 (xmltok.c: getEncodingIndex), Visual C++ 2010 route. */
// src: expat 2.1.0
#include <stddef.h>
#define FASTCALL
#define ASCII_a 0x61
#define ASCII_z 0x7A
#define ASCII_A 0x41
#define ASCII_Z 0x5A
enum { UNKNOWN_ENC = -1, ISO_8859_1_ENC = 0, US_ASCII_ENC, UTF_8_ENC, UTF_16_ENC, UTF_16BE_ENC, UTF_16LE_ENC, NO_ENC };
extern const char * const XmlInitEncoding_helper_data[6]; /* encodingNames */
static int FASTCALL
streqci(const char *s1, const char *s2)
{
  for (;;) {
    char c1 = *s1++;
    char c2 = *s2++;
    if (ASCII_a <= c1 && c1 <= ASCII_z)
      c1 += ASCII_A - ASCII_a;
    if (ASCII_a <= c2 && c2 <= ASCII_z)
      c2 += ASCII_A - ASCII_a;
    if (c1 != c2)
      return 0;
    if (!c1)
      break;
  }
  return 1;
}
int getEncodingIndex(const char *name) {
  int i;
  if (name == NULL) return NO_ENC;
  for (i = 0; i < (int)(sizeof(XmlInitEncoding_helper_data)/sizeof(XmlInitEncoding_helper_data[0])); i++)
    if (streqci(name, XmlInitEncoding_helper_data[i])) return i;
  return UNKNOWN_ENC;
}