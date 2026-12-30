/* PCRE 8.21 pcre_compile.c: compile_branch with its in-file callees (stock text, comments removed); Visual C++ 2010 route, built as C, /Ob1 */
#include <stddef.h>
#include <string.h>
#include <limits.h>
typedef unsigned char uschar;
typedef const unsigned char *USPTR;
typedef unsigned short pcre_uint16;
typedef unsigned int pcre_uint32;
typedef int BOOL;
typedef int pcre_int32;
typedef unsigned char pcre_uint8;
extern const unsigned char pcre_digitab[];  /* digitab */
#define digitab pcre_digitab
#define TRUE 1
#define FALSE 0
enum { ESC_A = 1, ESC_G, ESC_K, ESC_B, ESC_b, ESC_D, ESC_d, ESC_S, ESC_s, ESC_W, ESC_w, ESC_N, ESC_dum, ESC_C, ESC_P, ESC_p, ESC_R, ESC_H,
 ESC_h, ESC_V, ESC_v, ESC_X, ESC_Z, ESC_z, ESC_E, ESC_Q, ESC_g, ESC_k, ESC_DU, ESC_du, ESC_SU, ESC_su, ESC_WU, ESC_wu,
 ESC_REF };
enum { OP_END, OP_SOD, OP_SOM, OP_SET_SOM, OP_NOT_WORD_BOUNDARY, OP_WORD_BOUNDARY, OP_NOT_DIGIT, OP_DIGIT,
 OP_NOT_WHITESPACE, OP_WHITESPACE, OP_NOT_WORDCHAR, OP_WORDCHAR, OP_ANY, OP_ALLANY, OP_ANYBYTE, OP_NOTPROP,
 OP_PROP, OP_ANYNL, OP_NOT_HSPACE, OP_HSPACE, OP_NOT_VSPACE, OP_VSPACE, OP_EXTUNI, OP_EODN, OP_EOD, OP_CIRC,
 OP_CIRCM, OP_DOLL, OP_DOLLM, OP_CHAR, OP_CHARI, OP_NOT, OP_NOTI, OP_STAR, OP_MINSTAR, OP_PLUS, OP_MINPLUS,
 OP_QUERY, OP_MINQUERY, OP_UPTO, OP_MINUPTO, OP_EXACT, OP_POSSTAR, OP_POSPLUS, OP_POSQUERY, OP_POSUPTO,
 OP_STARI, OP_MINSTARI, OP_PLUSI, OP_MINPLUSI, OP_QUERYI, OP_MINQUERYI, OP_UPTOI, OP_MINUPTOI, OP_EXACTI,
 OP_POSSTARI, OP_POSPLUSI, OP_POSQUERYI, OP_POSUPTOI, OP_NOTSTAR, OP_NOTMINSTAR, OP_NOTPLUS, OP_NOTMINPLUS,
 OP_NOTQUERY, OP_NOTMINQUERY, OP_NOTUPTO, OP_NOTMINUPTO, OP_NOTEXACT, OP_NOTPOSSTAR, OP_NOTPOSPLUS, OP_NOTPOSQUERY,
 OP_NOTPOSUPTO, OP_NOTSTARI, OP_NOTMINSTARI, OP_NOTPLUSI, OP_NOTMINPLUSI, OP_NOTQUERYI, OP_NOTMINQUERYI,
 OP_NOTUPTOI, OP_NOTMINUPTOI, OP_NOTEXACTI, OP_NOTPOSSTARI, OP_NOTPOSPLUSI, OP_NOTPOSQUERYI, OP_NOTPOSUPTOI,
 OP_TYPESTAR, OP_TYPEMINSTAR, OP_TYPEPLUS, OP_TYPEMINPLUS, OP_TYPEQUERY, OP_TYPEMINQUERY, OP_TYPEUPTO,
 OP_TYPEMINUPTO, OP_TYPEEXACT, OP_TYPEPOSSTAR, OP_TYPEPOSPLUS, OP_TYPEPOSQUERY, OP_TYPEPOSUPTO, OP_CRSTAR,
 OP_CRMINSTAR, OP_CRPLUS, OP_CRMINPLUS, OP_CRQUERY, OP_CRMINQUERY, OP_CRRANGE, OP_CRMINRANGE, OP_CLASS,
 OP_NCLASS, OP_XCLASS, OP_REF, OP_REFI, OP_RECURSE, OP_CALLOUT, OP_ALT, OP_KET, OP_KETRMAX, OP_KETRMIN,
 OP_KETRPOS, OP_REVERSE, OP_ASSERT, OP_ASSERT_NOT, OP_ASSERTBACK, OP_ASSERTBACK_NOT, OP_ONCE, OP_ONCE_NC,
 OP_BRA, OP_BRAPOS, OP_CBRA, OP_CBRAPOS, OP_COND, OP_SBRA, OP_SBRAPOS, OP_SCBRA, OP_SCBRAPOS, OP_SCOND,
 OP_CREF, OP_NCREF, OP_RREF, OP_NRREF, OP_DEF, OP_BRAZERO, OP_BRAMINZERO, OP_BRAPOSZERO, OP_MARK, OP_PRUNE,
 OP_PRUNE_ARG, OP_SKIP, OP_SKIP_ARG, OP_THEN, OP_THEN_ARG, OP_COMMIT, OP_FAIL, OP_ACCEPT, OP_ASSERT_ACCEPT,
 OP_CLOSE, OP_SKIPZERO, OP_TABLE_LENGTH };
enum { ERR0,  ERR1,  ERR2,  ERR3,  ERR4,  ERR5,  ERR6,  ERR7,  ERR8,  ERR9, ERR10, ERR11, ERR12, ERR13, ERR14, ERR15, ERR16, ERR17, ERR18, ERR19,
 ERR20, ERR21, ERR22, ERR23, ERR24, ERR25, ERR26, ERR27, ERR28, ERR29, ERR30, ERR31, ERR32, ERR33, ERR34, ERR35, ERR36, ERR37, ERR38, ERR39,
 ERR40, ERR41, ERR42, ERR43, ERR44, ERR45, ERR46, ERR47, ERR48, ERR49, ERR50, ERR51, ERR52, ERR53, ERR54, ERR55, ERR56, ERR57, ERR58, ERR59,
 ERR60, ERR61, ERR62, ERR63, ERR64, ERR65, ERR66, ERR67, ERR68, ERR69, ERR70, ERR71, ERR72, ERRCOUNT };
typedef struct open_capitem {
struct open_capitem *next;
pcre_uint16 number;
pcre_uint16 flag;
} open_capitem;
typedef struct compile_data {
const uschar *lcc;
const uschar *fcc;
const uschar *cbits;
const uschar *ctypes;
const uschar *start_workspace;
const uschar *start_code;
const uschar *start_pattern;
const uschar *end_pattern;
open_capitem *open_caps;
uschar *hwm;
uschar *name_table;
int  names_found;
int  name_entry_size;
int  workspace_size;
int  bracount;
int  final_bracount;
int  top_backref;
unsigned int backref_map;
int  assert_depth;
int  external_options;
int  external_flags;
int  req_varyopt;
BOOL had_accept;
BOOL check_lookbehind;
int  nltype;
int  nllen;
uschar nl[4];
} compile_data;
typedef struct branch_chain {
struct branch_chain *outer;
uschar *current_branch;
} branch_chain;
typedef struct {
pcre_uint16 name_offset;
pcre_uint16 type;
pcre_uint16 value;
} ucp_type_table;
typedef struct {
uschar script;
uschar chartype;
pcre_int32 other_case;
} ucd_record;
#define MAX_NAME_COUNT 10000
#define MAX_NAME_SIZE 32
extern const int _pcre_utf8_table1[];
extern const int _pcre_utf8_table2[];
extern const int _pcre_utf8_table3[];
extern const uschar pcre_utf8_table4[];  /* _pcre_utf8_table4 */
#define _pcre_utf8_table4 pcre_utf8_table4
extern const uschar _pcre_utf8_char_sizes[];
extern const int _pcre_utf8_table1_size;
extern const char _pcre_utt_names[];
extern const ucp_type_table _pcre_utt[];
extern const int _pcre_utt_size;
extern const uschar _pcre_default_tables[];
extern const uschar pcre_OP_lengths[];  /* _pcre_OP_lengths */
#define _pcre_OP_lengths pcre_OP_lengths
extern const uschar *_pcre_find_bracket(const uschar *, BOOL, int);
extern BOOL _pcre_is_newline(USPTR, int, USPTR, int *, BOOL);
extern int _pcre_ord2utf8(int, uschar *);
extern const ucd_record _pcre_ucd_records[];
extern const uschar _pcre_ucd_stage1[];
extern const pcre_uint16 _pcre_ucd_stage2[];
extern const int _pcre_ucp_gentype[];
extern const int _pcre_ucp_typerange[];
extern void *(*pcre_malloc)(size_t);
extern void (*pcre_free)(void *);
#define cbit_digit 64
#define cbit_space 0
#define cbit_word 160
#define CHAR_0 '\060'
#define CHAR_1 '\061'
#define CHAR_2 '\062'
#define CHAR_3 '\063'
#define CHAR_4 '\064'
#define CHAR_5 '\065'
#define CHAR_6 '\066'
#define CHAR_7 '\067'
#define CHAR_8 '\070'
#define CHAR_9 '\071'
#define CHAR_A '\101'
#define CHAR_a '\141'
#define CHAR_AMPERSAND '\046'
#define CHAR_APOSTROPHE '\047'
#define CHAR_ASTERISK '\052'
#define CHAR_BACKSLASH '\134'
#define CHAR_BS '\010'
#define CHAR_C '\103'
#define CHAR_c '\143'
#define CHAR_CIRCUMFLEX_ACCENT '\136'
#define CHAR_COLON '\072'
#define CHAR_CR '\015'
#define CHAR_DOLLAR_SIGN '\044'
#define CHAR_DOT '\056'
#define CHAR_E '\105'
#define CHAR_EQUALS_SIGN '\075'
#define CHAR_ESC '\033'
#define CHAR_EXCLAMATION_MARK '\041'
#define CHAR_GREATER_THAN_SIGN '\076'
#define CHAR_i '\151'
#define CHAR_J '\112'
#define CHAR_l '\154'
#define CHAR_L '\114'
#define CHAR_LEFT_CURLY_BRACKET '\173'
#define CHAR_LEFT_PARENTHESIS '\050'
#define CHAR_LEFT_SQUARE_BRACKET '\133'
#define CHAR_LESS_THAN_SIGN '\074'
#define CHAR_m '\155'
#define CHAR_MINUS '\055'
#define CHAR_NL '\012'
#define CHAR_NUMBER_SIGN '\043'
#define CHAR_P '\120'
#define CHAR_PLUS '\053'
#define CHAR_Q '\121'
#define CHAR_QUESTION_MARK '\077'
#define CHAR_R '\122'
#define CHAR_RIGHT_CURLY_BRACKET '\175'
#define CHAR_RIGHT_PARENTHESIS '\051'
#define CHAR_RIGHT_SQUARE_BRACKET '\135'
#define CHAR_s '\163'
#define CHAR_U '\125'
#define CHAR_u '\165'
#define CHAR_VERTICAL_LINE '\174'
#define CHAR_X '\130'
#define CHAR_x '\170'
#define ctype_digit 0x04
#define ctype_letter 0x02
#define ctype_space 0x01
#define ctype_word 0x10
#define DPRINTF(p)
#define ESC_e CHAR_ESC
#define ESC_n CHAR_NL
#define ESC_r CHAR_CR
#define GET(a,n) (((a)[n] << 8) | (a)[(n)+1])
#define GET2(a,n) (((a)[n] << 8) | (a)[(n)+1])
#define GETCHARLEN(c,eptr,len) c = *eptr; if (c >= 0xc0) GETUTF8LEN(c, eptr, len);
#define GETUTF8LEN(c,eptr,len) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } }
#define INT64_OR_DOUBLE double
#define IS_NEWLINE(p) ((NLBLOCK->nltype != NLTYPE_FIXED)? ((p) < NLBLOCK->PSEND && _pcre_is_newline((p), NLBLOCK->nltype, NLBLOCK->PSEND, &(NLBLOCK->nllen), utf8)) : ((p) <= NLBLOCK->PSEND - NLBLOCK->nllen && (p)[0] == NLBLOCK->nl[0] && (NLBLOCK->nllen == 1 || (p)[1] == NLBLOCK->nl[1]) ) )
#define LINK_SIZE 2
#define NLBLOCK cd
#define NLTYPE_FIXED 0
#define OFLOW_MAX (INT_MAX - 20)
#define PCRE_AUTO_CALLOUT 0x00004000
#define PCRE_CASELESS 0x00000001
#define PCRE_DOTALL 0x00000004
#define PCRE_DUPNAMES 0x00080000
#define PCRE_EXTENDED 0x00000008
#define PCRE_EXTRA 0x00000040
#define PCRE_HASCRORLF 0x0020
#define PCRE_HASTHEN 0x0040
#define PCRE_JAVASCRIPT_COMPAT 0x02000000
#define PCRE_JCHANGED 0x0010
#define PCRE_MULTILINE 0x00000002
#define PCRE_NO_AUTO_CAPTURE 0x00001000
#define PCRE_UCP 0x20000000
#define PCRE_UNGREEDY 0x00000200
#define PCRE_UTF8 0x00000800
#define PSEND end_pattern
#define PUT(a,n,d) (a[n] = (d) >> 8), (a[(n)+1] = (d) & 255)
#define PUT2(a,n,d) a[n] = (d) >> 8; a[(n)+1] = (d) & 255
#define PUT2INC(a,n,d) PUT2(a,n,d), a += 2
#define PUTINC(a,n,d) PUT(a,n,d), a += LINK_SIZE
#define REQ_CASELESS 0x0100
#define REQ_NONE (-1)
#define REQ_UNSET (-2)
#define REQ_VARY 0x0200
#define RREF_ANY 0xffff
#define SETBIT(a,b) a[b/8] |= (1 << (b%8))
#define STR_a "\141"
#define STR_A "\101"
#define STR_BACKSLASH "\134"
#define STR_C "\103"
#define STR_c "\143"
#define STR_D "\104"
#define STR_d "\144"
#define STR_e "\145"
#define STR_E "\105"
#define STR_F "\106"
#define STR_h "\150"
#define STR_H "\110"
#define STR_i "\151"
#define STR_I "\111"
#define STR_k "\153"
#define STR_K "\113"
#define STR_L "\114"
#define STR_l "\154"
#define STR_m "\155"
#define STR_M "\115"
#define STR_N "\116"
#define STR_n "\156"
#define STR_o "\157"
#define STR_O "\117"
#define STR_P "\120"
#define STR_p "\160"
#define STR_Q "\121"
#define STR_R "\122"
#define STR_r "\162"
#define STR_S "\123"
#define STR_s "\163"
#define STR_T "\124"
#define STR_t "\164"
#define STR_U "\125"
#define STR_u "\165"
#define STRING(a) #a
#define STRING_DEFINE STR_D STR_E STR_F STR_I STR_N STR_E
#define WORK_SIZE_SAFETY_MARGIN (100)
#define XCL_END 0
#define XCL_MAP 0x02
#define XCL_NOT 0x01
#define XCL_RANGE 2
#define XCL_SINGLE 1
static void *
pcre_memmove(void *d, const void *s, size_t n) {
size_t i;
unsigned char *dest = (unsigned char *)d;
const unsigned char *src = (const unsigned char *)s;
if (dest > src) {
dest += n;
src += n;
for (i = 0; i < n; ++i) *(--dest) = *(--src);
return dest;
} else {
for (i = 0; i < n; ++i) *dest++ = *src++;
return (void *)(dest - n);
}
}
#define memmove(a, b, c) pcre_memmove(a, b, c)

typedef struct verbitem {
int   len;
int   op;
int   op_arg;
} verbitem;
extern const char pcre_verbnames[];  /* verbnames */
#define verbnames pcre_verbnames
extern const verbitem pcre_verbs[9];  /* verbs */
#define verbs pcre_verbs
static const int verbcount = sizeof(verbs)/sizeof(verbitem);


extern const int pcre_posix_class_maps[];  /* posix_class_maps */
#define posix_class_maps pcre_posix_class_maps
#define STRING(a)  # a
BOOL compile_regex(int, uschar **, const uschar **, int *, BOOL, BOOL, int, int, int *, int *, branch_chain *, compile_data *, int *);
int expand_workspace(compile_data *cd);
BOOL is_counted_repeat(const uschar *p);
int check_escape(const uschar **ptrptr, int *errorcodeptr, int bracount,   int options, BOOL isclass);
const uschar * read_repeat_counts(const uschar *p, int *minp, int *maxp, int *errorcodeptr);
int find_parens_sub(uschar **ptrptr, compile_data *cd, const uschar *name, int lorn,   BOOL xmode, BOOL utf8, int *count);
int find_parens(compile_data *cd, const uschar *name, int lorn, BOOL xmode,   BOOL utf8);
const uschar* first_significant_code(const uschar *code, BOOL skipassert);
int find_fixedlength(uschar *code, BOOL utf8, BOOL atend, compile_data *cd);
const uschar * find_recurse(const uschar *code, BOOL utf8);
BOOL could_be_empty_branch(const uschar *code, const uschar *endcode, BOOL utf8,   compile_data *cd);
BOOL could_be_empty(const uschar *code, const uschar *endcode, branch_chain *bcptr,   BOOL utf8, compile_data *cd);
BOOL check_posix_syntax(const uschar *ptr, const uschar **endptr);
int check_posix_name(const uschar *ptr, int len);
void adjust_recurse(uschar *group, int adjust, BOOL utf8, compile_data *cd,   uschar *save_hwm);
uschar * auto_callout(uschar *code, const uschar *ptr, compile_data *cd);
void complete_callout(uschar *previous_callout, const uschar *ptr, compile_data *cd);
BOOL check_auto_possessive(const uschar *previous, BOOL utf8, const uschar *ptr,   int options, compile_data *cd);
BOOL
compile_branch(int *optionsptr, uschar **codeptr, const uschar **ptrptr,
int *errorcodeptr, int *firstbyteptr, int *reqbyteptr, branch_chain *bcptr,
int cond_depth, compile_data *cd, int *lengthptr) {
int repeat_type, op_type;
int repeat_min = 0, repeat_max = 0;
int bravalue = 0;
int greedy_default, greedy_non_default;
int firstbyte, reqbyte;
int zeroreqbyte, zerofirstbyte;
int req_caseopt, reqvary, tempreqvary;
int options = *optionsptr;
int after_manual_callout = 0;
int length_prevgroup = 0;
register int c;
register uschar *code = *codeptr;
uschar *last_code = code;
uschar *orig_code = code;
uschar *tempcode;
BOOL inescq = FALSE;
BOOL groupsetfirstbyte = FALSE;
const uschar *ptr = *ptrptr;
const uschar *tempptr;
const uschar *nestptr = NULL;
uschar *previous = NULL;
uschar *previous_callout = NULL;
uschar *save_hwm = NULL;
uschar classbits[32];
BOOL class_utf8;
BOOL utf8 = (options & PCRE_UTF8) != 0;
uschar *class_utf8data;
uschar *class_utf8data_base;
uschar utf8_char[6];
greedy_default = ((options & PCRE_UNGREEDY) != 0);
greedy_non_default = greedy_default ^ 1;
firstbyte = reqbyte = zerofirstbyte = zeroreqbyte = REQ_UNSET;
req_caseopt = ((options & PCRE_CASELESS) != 0)? REQ_CASELESS : 0;
for (;; ptr++) {
BOOL negate_class;
BOOL should_flip_negation;
BOOL possessive_quantifier;
BOOL is_quantifier;
BOOL is_recurse;
BOOL reset_bracount;
int class_charcount;
int class_lastchar;
int newoptions;
int recno;
int refsign;
int skipbytes;
int subreqbyte;
int subfirstbyte;
int terminator;
int mclength;
int tempbracount;
uschar mcbuffer[8];
c = *ptr;
if (c == 0 && nestptr != NULL) {
ptr = nestptr;
nestptr = NULL;
c = *ptr;
}
if (lengthptr != NULL) {
if (code > cd->start_workspace + cd->workspace_size -
WORK_SIZE_SAFETY_MARGIN) {
*errorcodeptr = ERR52;
goto FAILED;
}
if (code < last_code) code = last_code;
if (OFLOW_MAX - *lengthptr < code - last_code) {
*errorcodeptr = ERR20;
goto FAILED;
}
*lengthptr += (int)(code - last_code);
DPRINTF(("length=%d added %d c=%c\n", *lengthptr, (int)(code - last_code),
c));
if (previous != NULL) {
if (previous > orig_code) {
memmove(orig_code, previous, code - previous);
code -= previous - orig_code;
previous = orig_code;
}
} else code = orig_code;
last_code = code;
} else if (cd->hwm > cd->start_workspace + cd->workspace_size -
WORK_SIZE_SAFETY_MARGIN) {
*errorcodeptr = ERR52;
goto FAILED;
}
if (inescq && c != 0) {
if (c == CHAR_BACKSLASH && ptr[1] == CHAR_E) {
inescq = FALSE;
ptr++; continue;
} else {
if (previous_callout != NULL) {
if (lengthptr == NULL)
complete_callout(previous_callout, ptr, cd);
previous_callout = NULL;
}
if ((options & PCRE_AUTO_CALLOUT) != 0) {
previous_callout = code;
code = auto_callout(code, ptr, cd);
}
goto NORMAL_CHAR;
}
}
is_quantifier =
c == CHAR_ASTERISK || c == CHAR_PLUS || c == CHAR_QUESTION_MARK ||
(c == CHAR_LEFT_CURLY_BRACKET && is_counted_repeat(ptr+1));
if (!is_quantifier && previous_callout != NULL &&
after_manual_callout-- <= 0) {
if (lengthptr == NULL)
complete_callout(previous_callout, ptr, cd);
previous_callout = NULL;
}
if ((options & PCRE_EXTENDED) != 0) {
if ((cd->ctypes[c] & ctype_space) != 0) continue;
if (c == CHAR_NUMBER_SIGN) {
ptr++;
while (*ptr != 0) {
if (IS_NEWLINE(ptr)) { ptr += cd->nllen - 1; break; }
ptr++;
if (utf8) while ((*ptr & 0xc0) == 0x80) ptr++;
}
if (*ptr != 0) continue;
c = 0;
}
}
if ((options & PCRE_AUTO_CALLOUT) != 0 && !is_quantifier) {
previous_callout = code;
code = auto_callout(code, ptr, cd);
}
switch(c) {
case 0:
case CHAR_VERTICAL_LINE:
case CHAR_RIGHT_PARENTHESIS: *firstbyteptr = firstbyte;
*reqbyteptr = reqbyte;
*codeptr = code;
*ptrptr = ptr;
if (lengthptr != NULL) {
if (OFLOW_MAX - *lengthptr < code - last_code) {
*errorcodeptr = ERR20;
goto FAILED;
}
*lengthptr += (int)(code - last_code);
DPRINTF((">> end branch\n"));
}
return TRUE;
case CHAR_CIRCUMFLEX_ACCENT: previous = NULL;
if ((options & PCRE_MULTILINE) != 0) {
if (firstbyte == REQ_UNSET) firstbyte = REQ_NONE;
*code++ = OP_CIRCM;
} else *code++ = OP_CIRC; break;
case CHAR_DOLLAR_SIGN: previous = NULL;
*code++ = ((options & PCRE_MULTILINE) != 0)? OP_DOLLM : OP_DOLL; break;
case CHAR_DOT: if (firstbyte == REQ_UNSET) firstbyte = REQ_NONE;
zerofirstbyte = firstbyte;
zeroreqbyte = reqbyte;
previous = code;
*code++ = ((options & PCRE_DOTALL) != 0)? OP_ALLANY: OP_ANY; break;
case CHAR_RIGHT_SQUARE_BRACKET: if ((cd->external_options & PCRE_JAVASCRIPT_COMPAT) != 0) {
*errorcodeptr = ERR64;
goto FAILED;
}
goto NORMAL_CHAR;
case CHAR_LEFT_SQUARE_BRACKET: previous = code;
if ((ptr[1] == CHAR_COLON || ptr[1] == CHAR_DOT ||
ptr[1] == CHAR_EQUALS_SIGN) &&
check_posix_syntax(ptr, &tempptr)) {
*errorcodeptr = (ptr[1] == CHAR_COLON)? ERR13 : ERR31;
goto FAILED;
}
negate_class = FALSE;
for (;;) {
c = *(++ptr);
if (c == CHAR_BACKSLASH) {
if (ptr[1] == CHAR_E)
ptr++;
else if (strncmp(ptr+1,
STR_Q STR_BACKSLASH STR_E, 3) == 0)
ptr += 3;
else break;
} else if (!negate_class && c == CHAR_CIRCUMFLEX_ACCENT)
negate_class = TRUE;
else break;
}
if (c == CHAR_RIGHT_SQUARE_BRACKET &&
(cd->external_options & PCRE_JAVASCRIPT_COMPAT) != 0) {
*code++ = negate_class? OP_ALLANY : OP_FAIL;
if (firstbyte == REQ_UNSET) firstbyte = REQ_NONE;
zerofirstbyte = firstbyte; break;
}
should_flip_negation = FALSE;
class_charcount = 0;
class_lastchar = -1;
memset(classbits, 0, 32 * sizeof(uschar));
class_utf8 = FALSE;
class_utf8data = code + LINK_SIZE + 2;
class_utf8data_base = class_utf8data;
if (c != 0) do {
const uschar *oldptr;
if (utf8 && c > 127) {
GETCHARLEN(c, ptr, ptr);
}
if (lengthptr != NULL) {
*lengthptr += (int)(class_utf8data - class_utf8data_base);
class_utf8data = class_utf8data_base;
}
if (inescq) {
if (c == CHAR_BACKSLASH && ptr[1] == CHAR_E) {
inescq = FALSE;
ptr++; continue;
}
goto CHECK_RANGE;
}
if (c == CHAR_LEFT_SQUARE_BRACKET &&
(ptr[1] == CHAR_COLON || ptr[1] == CHAR_DOT ||
ptr[1] == CHAR_EQUALS_SIGN) && check_posix_syntax(ptr, &tempptr)) {
BOOL local_negate = FALSE;
int posix_class, taboffset, tabopt;
register const uschar *cbits = cd->cbits;
uschar pbits[32];
if (ptr[1] != CHAR_COLON) {
*errorcodeptr = ERR31;
goto FAILED;
}
ptr += 2;
if (*ptr == CHAR_CIRCUMFLEX_ACCENT) {
local_negate = TRUE;
should_flip_negation = TRUE;
ptr++;
}
posix_class = check_posix_name(ptr, (int)(tempptr - ptr));
if (posix_class < 0) {
*errorcodeptr = ERR30;
goto FAILED;
}
if ((options & PCRE_CASELESS) != 0 && posix_class <= 2)
posix_class = 0;
posix_class *= 3;
memcpy(pbits, cbits + posix_class_maps[posix_class],
32 * sizeof(uschar));
taboffset = posix_class_maps[posix_class + 1];
tabopt = posix_class_maps[posix_class + 2];
if (taboffset >= 0) {
if (tabopt >= 0)
for (c = 0; c < 32; c++) pbits[c] |= cbits[c + taboffset];
else
for (c = 0; c < 32; c++) pbits[c] &= ~cbits[c + taboffset];
}
if (tabopt < 0) tabopt = -tabopt;
if (tabopt == 1) pbits[1] &= ~0x3c;
else if (tabopt == 2) pbits[11] &= 0x7f;
if (local_negate)
for (c = 0; c < 32; c++) classbits[c] |= ~pbits[c];
else
for (c = 0; c < 32; c++) classbits[c] |= pbits[c];
ptr = tempptr + 1;
class_charcount = 10; continue;
}
if (c == CHAR_BACKSLASH) {
c = check_escape(&ptr, errorcodeptr, cd->bracount, options, TRUE);
if (*errorcodeptr != 0) goto FAILED;
if (-c == ESC_b) c = CHAR_BS;
else if (-c == ESC_N) {
*errorcodeptr = ERR71;
goto FAILED;
} else if (-c == ESC_Q) {
if (ptr[1] == CHAR_BACKSLASH && ptr[2] == CHAR_E) {
ptr += 2;
} else inescq = TRUE; continue;
} else if (-c == ESC_E) continue;
if (c < 0) {
register const uschar *cbits = cd->cbits;
class_charcount += 2;
switch (-c) {
case ESC_d: for (c = 0; c < 32; c++) classbits[c] |= cbits[c+cbit_digit]; continue;
case ESC_D: should_flip_negation = TRUE;
for (c = 0; c < 32; c++) classbits[c] |= ~cbits[c+cbit_digit]; continue;
case ESC_w: for (c = 0; c < 32; c++) classbits[c] |= cbits[c+cbit_word]; continue;
case ESC_W: should_flip_negation = TRUE;
for (c = 0; c < 32; c++) classbits[c] |= ~cbits[c+cbit_word]; continue;
case ESC_s: classbits[0] |= cbits[cbit_space];
classbits[1] |= cbits[cbit_space+1] & ~0x08;
for (c = 2; c < 32; c++) classbits[c] |= cbits[c+cbit_space]; continue;
case ESC_S: should_flip_negation = TRUE;
for (c = 0; c < 32; c++) classbits[c] |= ~cbits[c+cbit_space];
classbits[1] |= 0x08; continue;
case ESC_h: SETBIT(classbits, 0x09);
SETBIT(classbits, 0x20);
SETBIT(classbits, 0xa0);
if (utf8) {
class_utf8 = TRUE;
*class_utf8data++ = XCL_SINGLE;
class_utf8data += _pcre_ord2utf8(0x1680, class_utf8data);
*class_utf8data++ = XCL_SINGLE;
class_utf8data += _pcre_ord2utf8(0x180e, class_utf8data);
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(0x2000, class_utf8data);
class_utf8data += _pcre_ord2utf8(0x200A, class_utf8data);
*class_utf8data++ = XCL_SINGLE;
class_utf8data += _pcre_ord2utf8(0x202f, class_utf8data);
*class_utf8data++ = XCL_SINGLE;
class_utf8data += _pcre_ord2utf8(0x205f, class_utf8data);
*class_utf8data++ = XCL_SINGLE;
class_utf8data += _pcre_ord2utf8(0x3000, class_utf8data);
} continue;
case ESC_H: for (c = 0; c < 32; c++) {
int x = 0xff;
switch (c) {
case 0x09/8: x ^= 1 << (0x09%8); break;
case 0x20/8: x ^= 1 << (0x20%8); break;
case 0xa0/8: x ^= 1 << (0xa0%8); break;
default: break;
}
classbits[c] |= x;
}
if (utf8) {
class_utf8 = TRUE;
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(0x0100, class_utf8data);
class_utf8data += _pcre_ord2utf8(0x167f, class_utf8data);
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(0x1681, class_utf8data);
class_utf8data += _pcre_ord2utf8(0x180d, class_utf8data);
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(0x180f, class_utf8data);
class_utf8data += _pcre_ord2utf8(0x1fff, class_utf8data);
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(0x200B, class_utf8data);
class_utf8data += _pcre_ord2utf8(0x202e, class_utf8data);
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(0x2030, class_utf8data);
class_utf8data += _pcre_ord2utf8(0x205e, class_utf8data);
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(0x2060, class_utf8data);
class_utf8data += _pcre_ord2utf8(0x2fff, class_utf8data);
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(0x3001, class_utf8data);
class_utf8data += _pcre_ord2utf8(0x7fffffff, class_utf8data);
} continue;
case ESC_v: SETBIT(classbits, 0x0a);
SETBIT(classbits, 0x0b);
SETBIT(classbits, 0x0c);
SETBIT(classbits, 0x0d);
SETBIT(classbits, 0x85);
if (utf8) {
class_utf8 = TRUE;
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(0x2028, class_utf8data);
class_utf8data += _pcre_ord2utf8(0x2029, class_utf8data);
} continue;
case ESC_V: for (c = 0; c < 32; c++) {
int x = 0xff;
switch (c) {
case 0x0a/8: x ^= 1 << (0x0a%8);
x ^= 1 << (0x0b%8);
x ^= 1 << (0x0c%8);
x ^= 1 << (0x0d%8); break;
case 0x85/8: x ^= 1 << (0x85%8); break;
default: break;
}
classbits[c] |= x;
}
if (utf8) {
class_utf8 = TRUE;
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(0x0100, class_utf8data);
class_utf8data += _pcre_ord2utf8(0x2027, class_utf8data);
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(0x2029, class_utf8data);
class_utf8data += _pcre_ord2utf8(0x7fffffff, class_utf8data);
} continue;
default: if ((options & PCRE_EXTRA) != 0) {
*errorcodeptr = ERR7;
goto FAILED;
}
class_charcount -= 2;
c = *ptr; break;
}
}
}
CHECK_RANGE:
while (ptr[1] == CHAR_BACKSLASH && ptr[2] == CHAR_E) {
inescq = FALSE;
ptr += 2;
}
oldptr = ptr;
if (c == CHAR_CR || c == CHAR_NL) cd->external_flags |= PCRE_HASCRORLF;
if (!inescq && ptr[1] == CHAR_MINUS) {
int d;
ptr += 2;
while (*ptr == CHAR_BACKSLASH && ptr[1] == CHAR_E) ptr += 2;
while (*ptr == CHAR_BACKSLASH && ptr[1] == CHAR_Q) {
ptr += 2;
if (*ptr == CHAR_BACKSLASH && ptr[1] == CHAR_E)
{ ptr += 2; continue; }
inescq = TRUE; break;
}
if (*ptr == 0 || (!inescq && *ptr == CHAR_RIGHT_SQUARE_BRACKET)) {
ptr = oldptr;
goto LONE_SINGLE_CHARACTER;
}
if (utf8) {
GETCHARLEN(d, ptr, ptr);
} else
d = *ptr;
if (!inescq && d == CHAR_BACKSLASH) {
d = check_escape(&ptr, errorcodeptr, cd->bracount, options, TRUE);
if (*errorcodeptr != 0) goto FAILED;
if (d < 0) {
if (d == -ESC_b) d = CHAR_BS; else {
ptr = oldptr;
goto LONE_SINGLE_CHARACTER;
}
}
}
if (d < c) {
*errorcodeptr = ERR8;
goto FAILED;
}
if (d == c) goto LONE_SINGLE_CHARACTER;
if (d == CHAR_CR || d == CHAR_NL) cd->external_flags |= PCRE_HASCRORLF;
if (utf8 && (d > 255 || ((options & PCRE_CASELESS) != 0 && d > 127))) {
class_utf8 = TRUE;
*class_utf8data++ = XCL_RANGE;
class_utf8data += _pcre_ord2utf8(c, class_utf8data);
class_utf8data += _pcre_ord2utf8(d, class_utf8data);
if ((options & PCRE_CASELESS) == 0 || c > 127) continue;
d = 127;
}
class_charcount += d - c + 1;
class_lastchar = d;
if (lengthptr == NULL) for (; c <= d; c++) {
classbits[c/8] |= (1 << (c&7));
if ((options & PCRE_CASELESS) != 0) {
int uc = cd->fcc[c];
classbits[uc/8] |= (1 << (uc&7));
}
} continue;
}
LONE_SINGLE_CHARACTER:
if (utf8 && (c > 255 || ((options & PCRE_CASELESS) != 0 && c > 127))) {
class_utf8 = TRUE;
*class_utf8data++ = XCL_SINGLE;
class_utf8data += _pcre_ord2utf8(c, class_utf8data);
} else {
classbits[c/8] |= (1 << (c&7));
if ((options & PCRE_CASELESS) != 0) {
c = cd->fcc[c];
classbits[c/8] |= (1 << (c&7));
}
class_charcount++;
class_lastchar = c;
}
}
while (((c = *(++ptr)) != 0 ||
(nestptr != NULL &&
(ptr = nestptr, nestptr = NULL, c = *(++ptr)) != 0)) &&
(c != CHAR_RIGHT_SQUARE_BRACKET || inescq));
if (c == 0) {
*errorcodeptr = ERR6;
goto FAILED;
}
if (class_charcount == 1 && !class_utf8 &&
(!utf8 || !negate_class || class_lastchar < 128)) {
zeroreqbyte = reqbyte;
if (negate_class) {
if (firstbyte == REQ_UNSET) firstbyte = REQ_NONE;
zerofirstbyte = firstbyte;
*code++ = ((options & PCRE_CASELESS) != 0)? OP_NOTI: OP_NOT;
*code++ = class_lastchar; break;
}
if (utf8 && class_lastchar > 127)
mclength = _pcre_ord2utf8(class_lastchar, mcbuffer);
else {
mcbuffer[0] = class_lastchar;
mclength = 1;
}
break;
}
if (firstbyte == REQ_UNSET) firstbyte = REQ_NONE;
zerofirstbyte = firstbyte;
zeroreqbyte = reqbyte;
if (class_utf8 && (!should_flip_negation || (options & PCRE_UCP) != 0)) {
*class_utf8data++ = XCL_END;
*code++ = OP_XCLASS;
code += LINK_SIZE;
*code = negate_class? XCL_NOT : 0;
if (class_charcount > 0) {
*code++ |= XCL_MAP;
memmove(code + 32, code, class_utf8data - code);
memcpy(code, classbits, 32);
code = class_utf8data + 32;
} else code = class_utf8data;
PUT(previous, 1, (int)(code - previous)); break;
}
*code++ = (negate_class == should_flip_negation) ? OP_CLASS : OP_NCLASS;
if (negate_class) {
if (lengthptr == NULL)
for (c = 0; c < 32; c++) code[c] = ~classbits[c];
} else {
memcpy(code, classbits, 32);
}
code += 32; break;
case CHAR_LEFT_CURLY_BRACKET: if (!is_quantifier) goto NORMAL_CHAR;
ptr = read_repeat_counts(ptr+1, &repeat_min, &repeat_max, errorcodeptr);
if (*errorcodeptr != 0) goto FAILED;
break;
case CHAR_ASTERISK: repeat_min = 0;
repeat_max = -1;
break;
case CHAR_PLUS: repeat_min = 1;
repeat_max = -1;
break;
case CHAR_QUESTION_MARK: repeat_min = 0;
repeat_max = 1;
if (previous == NULL) {
*errorcodeptr = ERR9;
goto FAILED;
}
if (repeat_min == 0) {
firstbyte = zerofirstbyte;
reqbyte = zeroreqbyte;
}
reqvary = (repeat_min == repeat_max)? 0 : REQ_VARY;
op_type = 0;
possessive_quantifier = FALSE;
tempcode = previous;
if (ptr[1] == CHAR_PLUS) {
repeat_type = 0;
possessive_quantifier = TRUE;
ptr++;
} else if (ptr[1] == CHAR_QUESTION_MARK) {
repeat_type = greedy_non_default;
ptr++;
} else repeat_type = greedy_default;
if (*previous == OP_RECURSE) {
memmove(previous + 1 + LINK_SIZE, previous, 1 + LINK_SIZE);
*previous = OP_ONCE;
PUT(previous, 1, 2 + 2*LINK_SIZE);
previous[2 + 2*LINK_SIZE] = OP_KET;
PUT(previous, 3 + 2*LINK_SIZE, 2 + 2*LINK_SIZE);
code += 2 + 2 * LINK_SIZE;
length_prevgroup = 3 + 3*LINK_SIZE;
if (lengthptr == NULL && cd->hwm >= cd->start_workspace + LINK_SIZE) {
int offset = GET(cd->hwm, -LINK_SIZE);
if (offset == previous + 1 - cd->start_code)
PUT(cd->hwm, -LINK_SIZE, offset + 1 + LINK_SIZE);
}
}
if (*previous == OP_CHAR || *previous == OP_CHARI) {
op_type = (*previous == OP_CHAR)? 0 : OP_STARI - OP_STAR;
if (utf8 && (code[-1] & 0x80) != 0) {
uschar *lastchar = code - 1;
while((*lastchar & 0xc0) == 0x80) lastchar--;
c = (int)(code - lastchar);
memcpy(utf8_char, lastchar, c);
c |= 0x80;
} else {
c = code[-1];
if (repeat_min > 1) reqbyte = c | req_caseopt | cd->req_varyopt;
}
if (!possessive_quantifier &&
repeat_max < 0 &&
check_auto_possessive(previous, utf8, ptr + 1, options, cd)) {
repeat_type = 0;
possessive_quantifier = TRUE;
}
break;
} else if (*previous == OP_NOT || *previous == OP_NOTI) {
op_type = ((*previous == OP_NOT)? OP_NOTSTAR : OP_NOTSTARI) - OP_STAR;
c = previous[1];
if (!possessive_quantifier &&
repeat_max < 0 &&
check_auto_possessive(previous, utf8, ptr + 1, options, cd)) {
repeat_type = 0;
possessive_quantifier = TRUE;
}
break;
} else if (*previous < OP_EODN) {
uschar *oldcode;
int prop_type, prop_value;
op_type = OP_TYPESTAR - OP_STAR;
c = *previous;
if (!possessive_quantifier &&
repeat_max < 0 &&
check_auto_possessive(previous, utf8, ptr + 1, options, cd)) {
repeat_type = 0;
possessive_quantifier = TRUE;
}
if (*previous == OP_PROP || *previous == OP_NOTPROP) {
prop_type = previous[1];
prop_value = previous[2];
} else prop_type = prop_value = -1;
oldcode = code;
code = previous;
if (repeat_max == 0) break;
repeat_type += op_type;
if (repeat_min == 0) {
if (repeat_max == -1) *code++ = OP_STAR + repeat_type;
else if (repeat_max == 1) *code++ = OP_QUERY + repeat_type;
else {
*code++ = OP_UPTO + repeat_type;
PUT2INC(code, 0, repeat_max);
}
} else if (repeat_min == 1) {
if (repeat_max == -1)
*code++ = OP_PLUS + repeat_type;
else {
code = oldcode;
if (repeat_max == 1) break;
*code++ = OP_UPTO + repeat_type;
PUT2INC(code, 0, repeat_max - 1);
}
} else {
*code++ = OP_EXACT + op_type;
PUT2INC(code, 0, repeat_min);
if (repeat_max < 0) {
if (utf8 && c >= 128) {
memcpy(code, utf8_char, c & 7);
code += c & 7;
} else {
*code++ = c;
if (prop_type >= 0) {
*code++ = prop_type;
*code++ = prop_value;
}
}
*code++ = OP_STAR + repeat_type;
} else if (repeat_max != repeat_min) {
if (utf8 && c >= 128) {
memcpy(code, utf8_char, c & 7);
code += c & 7;
} else
*code++ = c;
if (prop_type >= 0) {
*code++ = prop_type;
*code++ = prop_value;
}
repeat_max -= repeat_min;
if (repeat_max == 1) {
*code++ = OP_QUERY + repeat_type;
} else {
*code++ = OP_UPTO + repeat_type;
PUT2INC(code, 0, repeat_max);
}
}
}
if (utf8 && c >= 128) {
memcpy(code, utf8_char, c & 7);
code += c & 7;
} else
*code++ = c;
} else if (*previous == OP_CLASS ||
*previous == OP_NCLASS ||
*previous == OP_XCLASS ||
*previous == OP_REF ||
*previous == OP_REFI) {
if (repeat_max == 0) {
code = previous;
break;
}
if (repeat_min == 0 && repeat_max == -1)
*code++ = OP_CRSTAR + repeat_type;
else if (repeat_min == 1 && repeat_max == -1)
*code++ = OP_CRPLUS + repeat_type;
else if (repeat_min == 0 && repeat_max == 1)
*code++ = OP_CRQUERY + repeat_type;
else {
*code++ = OP_CRRANGE + repeat_type;
PUT2INC(code, 0, repeat_min);
if (repeat_max == -1) repeat_max = 0;
PUT2INC(code, 0, repeat_max);
}
} else if (*previous >= OP_ASSERT && *previous <= OP_COND) {
register int i;
int len = (int)(code - previous);
uschar *bralink = NULL;
uschar *brazeroptr = NULL;
if (*previous == OP_COND && previous[LINK_SIZE+1] == OP_DEF)
break;
if (*previous < OP_ONCE) {
if (repeat_min > 0) break;
if (repeat_max < 0 || repeat_max > 1) repeat_max = 1;
}
if (repeat_min == 0) {
if (repeat_max <= 1) {
*code = OP_END;
adjust_recurse(previous, 1, utf8, cd, save_hwm);
memmove(previous+1, previous, len);
code++;
if (repeat_max == 0) {
*previous++ = OP_SKIPZERO;
break;
}
brazeroptr = previous;
*previous++ = OP_BRAZERO + repeat_type;
} else {
int offset;
*code = OP_END;
adjust_recurse(previous, 2 + LINK_SIZE, utf8, cd, save_hwm);
memmove(previous + 2 + LINK_SIZE, previous, len);
code += 2 + LINK_SIZE;
*previous++ = OP_BRAZERO + repeat_type;
*previous++ = OP_BRA;
offset = (bralink == NULL)? 0 : (int)(previous - bralink);
bralink = previous;
PUTINC(previous, 0, offset);
}
repeat_max--;
} else {
if (repeat_min > 1) {
if (lengthptr != NULL) {
int delta = (repeat_min - 1)*length_prevgroup;
if ((INT64_OR_DOUBLE)(repeat_min - 1)*
(INT64_OR_DOUBLE)length_prevgroup >
(INT64_OR_DOUBLE)INT_MAX ||
OFLOW_MAX - *lengthptr < delta) {
*errorcodeptr = ERR20;
goto FAILED;
}
*lengthptr += delta;
} else {
if (groupsetfirstbyte && reqbyte < 0) reqbyte = firstbyte;
for (i = 1; i < repeat_min; i++) {
uschar *hc;
uschar *this_hwm = cd->hwm;
memcpy(code, previous, len);
while (cd->hwm > cd->start_workspace + cd->workspace_size -
WORK_SIZE_SAFETY_MARGIN - (this_hwm - save_hwm)) {
int save_offset = (int)(save_hwm - cd->start_workspace);
int this_offset = (int)(this_hwm - cd->start_workspace);
*errorcodeptr = expand_workspace(cd);
if (*errorcodeptr != 0) goto FAILED;
save_hwm = cd->start_workspace + save_offset;
this_hwm = cd->start_workspace + this_offset;
}
for (hc = save_hwm; hc < this_hwm; hc += LINK_SIZE) {
PUT(cd->hwm, 0, GET(hc, 0) + len);
cd->hwm += LINK_SIZE;
}
save_hwm = this_hwm;
code += len;
}
}
}
if (repeat_max > 0) repeat_max -= repeat_min;
}
if (repeat_max >= 0) {
if (lengthptr != NULL && repeat_max > 0) {
int delta = repeat_max * (length_prevgroup + 1 + 2 + 2*LINK_SIZE) -
2 - 2*LINK_SIZE;
if ((INT64_OR_DOUBLE)repeat_max *
(INT64_OR_DOUBLE)(length_prevgroup + 1 + 2 + 2*LINK_SIZE)
> (INT64_OR_DOUBLE)INT_MAX ||
OFLOW_MAX - *lengthptr < delta) {
*errorcodeptr = ERR20;
goto FAILED;
}
*lengthptr += delta;
} else for (i = repeat_max - 1; i >= 0; i--) {
uschar *hc;
uschar *this_hwm = cd->hwm;
*code++ = OP_BRAZERO + repeat_type;
if (i != 0) {
int offset;
*code++ = OP_BRA;
offset = (bralink == NULL)? 0 : (int)(code - bralink);
bralink = code;
PUTINC(code, 0, offset);
}
memcpy(code, previous, len);
while (cd->hwm > cd->start_workspace + cd->workspace_size -
WORK_SIZE_SAFETY_MARGIN - (this_hwm - save_hwm)) {
int save_offset = (int)(save_hwm - cd->start_workspace);
int this_offset = (int)(this_hwm - cd->start_workspace);
*errorcodeptr = expand_workspace(cd);
if (*errorcodeptr != 0) goto FAILED;
save_hwm = cd->start_workspace + save_offset;
this_hwm = cd->start_workspace + this_offset;
}
for (hc = save_hwm; hc < this_hwm; hc += LINK_SIZE) {
PUT(cd->hwm, 0, GET(hc, 0) + len + ((i != 0)? 2+LINK_SIZE : 1));
cd->hwm += LINK_SIZE;
}
save_hwm = this_hwm;
code += len;
}
while (bralink != NULL) {
int oldlinkoffset;
int offset = (int)(code - bralink + 1);
uschar *bra = code - offset;
oldlinkoffset = GET(bra, 1);
bralink = (oldlinkoffset == 0)? NULL : bralink - oldlinkoffset;
*code++ = OP_KET;
PUTINC(code, 0, offset);
PUT(bra, 1, offset);
}
} else {
uschar *ketcode = code - 1 - LINK_SIZE;
uschar *bracode = ketcode - GET(ketcode, 1);
if ((*bracode == OP_ONCE || *bracode == OP_ONCE_NC) &&
possessive_quantifier) *bracode = OP_BRA;
if (*bracode == OP_ONCE || *bracode == OP_ONCE_NC)
*ketcode = OP_KETRMAX + repeat_type;
else {
if (lengthptr == NULL) {
uschar *scode = bracode;
do {
if (could_be_empty_branch(scode, ketcode, utf8, cd)) {
*bracode += OP_SBRA - OP_BRA; break;
}
scode += GET(scode, 1);
}
while (*scode == OP_ALT);
}
if (possessive_quantifier) {
if (*bracode == OP_COND || *bracode == OP_SCOND) {
int nlen = (int)(code - bracode);
*code = OP_END;
adjust_recurse(bracode, 1 + LINK_SIZE, utf8, cd, save_hwm);
memmove(bracode + 1+LINK_SIZE, bracode, nlen);
code += 1 + LINK_SIZE;
nlen += 1 + LINK_SIZE;
*bracode = OP_BRAPOS;
*code++ = OP_KETRPOS;
PUTINC(code, 0, nlen);
PUT(bracode, 1, nlen);
} else {
*bracode += 1;
*ketcode = OP_KETRPOS;
}
if (brazeroptr != NULL) *brazeroptr = OP_BRAPOSZERO;
if (repeat_min < 2) possessive_quantifier = FALSE;
} else *ketcode = OP_KETRMAX + repeat_type;
}
}
} else if (*previous == OP_FAIL) break;
else {
*errorcodeptr = ERR11;
goto FAILED;
}
if (possessive_quantifier) {
int len;
if (*tempcode == OP_TYPEEXACT)
tempcode += _pcre_OP_lengths[*tempcode] +
((tempcode[3] == OP_PROP || tempcode[3] == OP_NOTPROP)? 2 : 0);
else if (*tempcode == OP_EXACT || *tempcode == OP_NOTEXACT) {
tempcode += _pcre_OP_lengths[*tempcode];
if (utf8 && tempcode[-1] >= 0xc0)
tempcode += _pcre_utf8_table4[tempcode[-1] & 0x3f];
}
len = (int)(code - tempcode);
if (len > 0) switch (*tempcode) {
case OP_STAR:  *tempcode = OP_POSSTAR; break;
case OP_PLUS:  *tempcode = OP_POSPLUS; break;
case OP_QUERY: *tempcode = OP_POSQUERY; break;
case OP_UPTO:  *tempcode = OP_POSUPTO; break;
case OP_STARI:  *tempcode = OP_POSSTARI; break;
case OP_PLUSI:  *tempcode = OP_POSPLUSI; break;
case OP_QUERYI: *tempcode = OP_POSQUERYI; break;
case OP_UPTOI:  *tempcode = OP_POSUPTOI; break;
case OP_NOTSTAR:  *tempcode = OP_NOTPOSSTAR; break;
case OP_NOTPLUS:  *tempcode = OP_NOTPOSPLUS; break;
case OP_NOTQUERY: *tempcode = OP_NOTPOSQUERY; break;
case OP_NOTUPTO:  *tempcode = OP_NOTPOSUPTO; break;
case OP_NOTSTARI:  *tempcode = OP_NOTPOSSTARI; break;
case OP_NOTPLUSI:  *tempcode = OP_NOTPOSPLUSI; break;
case OP_NOTQUERYI: *tempcode = OP_NOTPOSQUERYI; break;
case OP_NOTUPTOI:  *tempcode = OP_NOTPOSUPTOI; break;
case OP_TYPESTAR:  *tempcode = OP_TYPEPOSSTAR; break;
case OP_TYPEPLUS:  *tempcode = OP_TYPEPOSPLUS; break;
case OP_TYPEQUERY: *tempcode = OP_TYPEPOSQUERY; break;
case OP_TYPEUPTO:  *tempcode = OP_TYPEPOSUPTO; break;
default: *code = OP_END;
adjust_recurse(tempcode, 1 + LINK_SIZE, utf8, cd, save_hwm);
memmove(tempcode + 1+LINK_SIZE, tempcode, len);
code += 1 + LINK_SIZE;
len += 1 + LINK_SIZE;
tempcode[0] = OP_ONCE;
*code++ = OP_KET;
PUTINC(code, 0, len);
PUT(tempcode, 1, len); break;
}
}
previous = NULL;
cd->req_varyopt |= reqvary; break;
case CHAR_LEFT_PARENTHESIS: newoptions = options;
skipbytes = 0;
bravalue = OP_CBRA;
save_hwm = cd->hwm;
reset_bracount = FALSE;
if (*(++ptr) == CHAR_ASTERISK &&
((cd->ctypes[ptr[1]] & ctype_letter) != 0 || ptr[1] == ':')) {
int i, namelen;
int arglen = 0;
const char *vn = verbnames;
const uschar *name = ptr + 1;
const uschar *arg = NULL;
previous = NULL;
while ((cd->ctypes[*++ptr] & ctype_letter) != 0) {};
namelen = (int)(ptr - name);
if (*ptr == CHAR_COLON) {
arg = ++ptr;
while (*ptr != 0 && *ptr != CHAR_RIGHT_PARENTHESIS) ptr++;
arglen = (int)(ptr - arg);
}
if (*ptr != CHAR_RIGHT_PARENTHESIS) {
*errorcodeptr = ERR60;
goto FAILED;
}
for (i = 0; i < verbcount; i++) {
if (namelen == verbs[i].len &&
strncmp(name, vn, namelen) == 0) {
if (verbs[i].op == OP_ACCEPT) {
open_capitem *oc;
if (arglen != 0) {
*errorcodeptr = ERR59;
goto FAILED;
}
cd->had_accept = TRUE;
for (oc = cd->open_caps; oc != NULL; oc = oc->next) {
*code++ = OP_CLOSE;
PUT2INC(code, 0, oc->number);
}
*code++ = (cd->assert_depth > 0)? OP_ASSERT_ACCEPT : OP_ACCEPT;
if (firstbyte == REQ_UNSET) firstbyte = REQ_NONE;
} else if (arglen == 0) {
if (verbs[i].op < 0) {
*errorcodeptr = ERR66;
goto FAILED;
}
*code = verbs[i].op;
if (*code++ == OP_THEN) cd->external_flags |= PCRE_HASTHEN;
} else {
if (verbs[i].op_arg < 0) {
*errorcodeptr = ERR59;
goto FAILED;
}
*code = verbs[i].op_arg;
if (*code++ == OP_THEN_ARG) cd->external_flags |= PCRE_HASTHEN;
*code++ = arglen;
memcpy(code, arg, arglen);
code += arglen;
*code++ = 0;
} break;
}
vn += verbs[i].len + 1;
}
if (i < verbcount) continue;
*errorcodeptr = ERR60;
goto FAILED;
} else if (*ptr == CHAR_QUESTION_MARK) {
int i, set, unset, namelen;
int *optset;
const uschar *name;
uschar *slot;
switch (*(++ptr)) {
case CHAR_NUMBER_SIGN: ptr++;
while (*ptr != 0 && *ptr != CHAR_RIGHT_PARENTHESIS) ptr++;
if (*ptr == 0) {
*errorcodeptr = ERR18;
goto FAILED;
} continue;
case CHAR_VERTICAL_LINE: reset_bracount = TRUE;
case CHAR_COLON: bravalue = OP_BRA;
ptr++; break;
case CHAR_LEFT_PARENTHESIS: bravalue = OP_COND;
if (ptr[1] == CHAR_QUESTION_MARK && (ptr[2] == CHAR_EQUALS_SIGN ||
ptr[2] == CHAR_EXCLAMATION_MARK || ptr[2] == CHAR_LESS_THAN_SIGN)) break;
code[1+LINK_SIZE] = OP_CREF;
skipbytes = 3;
refsign = -1;
if (ptr[1] == CHAR_R && ptr[2] == CHAR_AMPERSAND) {
terminator = -1;
ptr += 2;
code[1+LINK_SIZE] = OP_RREF;
} else if (ptr[1] == CHAR_LESS_THAN_SIGN) {
terminator = CHAR_GREATER_THAN_SIGN;
ptr++;
} else if (ptr[1] == CHAR_APOSTROPHE) {
terminator = CHAR_APOSTROPHE;
ptr++;
} else {
terminator = 0;
if (ptr[1] == CHAR_MINUS || ptr[1] == CHAR_PLUS) refsign = *(++ptr);
}
if ((cd->ctypes[ptr[1]] & ctype_word) == 0) {
ptr += 1;
*errorcodeptr = ERR28;
goto FAILED;
}
recno = 0;
name = ++ptr;
while ((cd->ctypes[*ptr] & ctype_word) != 0) {
if (recno >= 0)
recno = ((digitab[*ptr] & ctype_digit) != 0)?
recno * 10 + *ptr - CHAR_0 : -1;
ptr++;
}
namelen = (int)(ptr - name);
if ((terminator > 0 && *ptr++ != terminator) ||
*ptr++ != CHAR_RIGHT_PARENTHESIS) {
ptr--;
*errorcodeptr = ERR26;
goto FAILED;
}
if (lengthptr != NULL) break;
if (refsign > 0) {
if (recno <= 0) {
*errorcodeptr = ERR58;
goto FAILED;
}
recno = (refsign == CHAR_MINUS)?
cd->bracount - recno + 1 : recno +cd->bracount;
if (recno <= 0 || recno > cd->final_bracount) {
*errorcodeptr = ERR15;
goto FAILED;
}
PUT2(code, 2+LINK_SIZE, recno); break;
}
slot = cd->name_table;
for (i = 0; i < cd->names_found; i++) {
if (strncmp(name, (char *)&slot[2], namelen) == 0) break;
slot += cd->name_entry_size;
}
if (i < cd->names_found) {
recno = GET2(slot, 0);
PUT2(code, 2+LINK_SIZE, recno);
code[1+LINK_SIZE]++;
} else if ((i = find_parens(cd, name, namelen,
(options & PCRE_EXTENDED) != 0, utf8)) > 0) {
PUT2(code, 2+LINK_SIZE, i);
code[1+LINK_SIZE]++;
} else if (terminator != 0) {
*errorcodeptr = ERR15;
goto FAILED;
} else if (*name == CHAR_R) {
recno = 0;
for (i = 1; i < namelen; i++) {
if ((digitab[name[i]] & ctype_digit) == 0) {
*errorcodeptr = ERR15;
goto FAILED;
}
recno = recno * 10 + name[i] - CHAR_0;
}
if (recno == 0) recno = RREF_ANY;
code[1+LINK_SIZE] = OP_RREF;
PUT2(code, 2+LINK_SIZE, recno);
} else if (namelen == 6 && strncmp(name, STRING_DEFINE, 6) == 0) {
code[1+LINK_SIZE] = OP_DEF;
skipbytes = 1;
} else if (recno > 0 && recno <= cd->final_bracount) {
PUT2(code, 2+LINK_SIZE, recno);
} else {
*errorcodeptr = (recno == 0)? ERR35: ERR15;
goto FAILED;
} break;
case CHAR_EQUALS_SIGN: bravalue = OP_ASSERT;
cd->assert_depth += 1;
ptr++; break;
case CHAR_EXCLAMATION_MARK: ptr++;
if (*ptr == CHAR_RIGHT_PARENTHESIS) {
*code++ = OP_FAIL;
previous = NULL; continue;
}
bravalue = OP_ASSERT_NOT;
cd->assert_depth += 1; break;
case CHAR_LESS_THAN_SIGN: switch (ptr[1]) {
case CHAR_EQUALS_SIGN: bravalue = OP_ASSERTBACK;
cd->assert_depth += 1;
ptr += 2; break;
case CHAR_EXCLAMATION_MARK: bravalue = OP_ASSERTBACK_NOT;
cd->assert_depth += 1;
ptr += 2; break;
default: if ((cd->ctypes[ptr[1]] & ctype_word) != 0) goto DEFINE_NAME;
ptr++;
*errorcodeptr = ERR24;
goto FAILED;
} break;
case CHAR_GREATER_THAN_SIGN: bravalue = OP_ONCE;
ptr++; break;
case CHAR_C: previous_callout = code;
after_manual_callout = 1;
*code++ = OP_CALLOUT;
{
int n = 0;
while ((digitab[*(++ptr)] & ctype_digit) != 0)
n = n * 10 + *ptr - CHAR_0;
if (*ptr != CHAR_RIGHT_PARENTHESIS) {
*errorcodeptr = ERR39;
goto FAILED;
}
if (n > 255) {
*errorcodeptr = ERR38;
goto FAILED;
}
*code++ = n;
PUT(code, 0, (int)(ptr - cd->start_pattern + 1));
PUT(code, LINK_SIZE, 0);
code += 2 * LINK_SIZE;
}
previous = NULL; continue;
case CHAR_P: if (*(++ptr) == CHAR_EQUALS_SIGN ||
*ptr == CHAR_GREATER_THAN_SIGN) {
is_recurse = *ptr == CHAR_GREATER_THAN_SIGN;
terminator = CHAR_RIGHT_PARENTHESIS;
goto NAMED_REF_OR_RECURSE;
} else if (*ptr != CHAR_LESS_THAN_SIGN) {
*errorcodeptr = ERR41;
goto FAILED;
}
DEFINE_NAME:
case CHAR_APOSTROPHE: {
terminator = (*ptr == CHAR_LESS_THAN_SIGN)?
CHAR_GREATER_THAN_SIGN : CHAR_APOSTROPHE;
name = ++ptr;
while ((cd->ctypes[*ptr] & ctype_word) != 0) ptr++;
namelen = (int)(ptr - name);
if (lengthptr != NULL) {
if (*ptr != terminator) {
*errorcodeptr = ERR42;
goto FAILED;
}
if (cd->names_found >= MAX_NAME_COUNT) {
*errorcodeptr = ERR49;
goto FAILED;
}
if (namelen + 3 > cd->name_entry_size) {
cd->name_entry_size = namelen + 3;
if (namelen > MAX_NAME_SIZE) {
*errorcodeptr = ERR48;
goto FAILED;
}
}
} else {
BOOL dupname = FALSE;
slot = cd->name_table;
for (i = 0; i < cd->names_found; i++) {
int crc = memcmp(name, slot+2, namelen);
if (crc == 0) {
if (slot[2+namelen] == 0) {
if (GET2(slot, 0) != cd->bracount + 1 &&
(options & PCRE_DUPNAMES) == 0) {
*errorcodeptr = ERR43;
goto FAILED;
} else dupname = TRUE;
} else crc = -1;
}
if (crc < 0) {
memmove(slot + cd->name_entry_size, slot,
(cd->names_found - i) * cd->name_entry_size); break;
}
slot += cd->name_entry_size;
}
if (!dupname) {
uschar *cslot = cd->name_table;
for (i = 0; i < cd->names_found; i++) {
if (cslot != slot) {
if (GET2(cslot, 0) == cd->bracount + 1) {
*errorcodeptr = ERR65;
goto FAILED;
}
} else i--;
cslot += cd->name_entry_size;
}
}
PUT2(slot, 0, cd->bracount + 1);
memcpy(slot + 2, name, namelen);
slot[2+namelen] = 0;
}
}
cd->names_found++;
ptr++;
goto NUMBERED_GROUP;
case CHAR_AMPERSAND: terminator = CHAR_RIGHT_PARENTHESIS;
is_recurse = TRUE;
NAMED_REF_OR_RECURSE:
name = ++ptr;
while ((cd->ctypes[*ptr] & ctype_word) != 0) ptr++;
namelen = (int)(ptr - name);
if (lengthptr != NULL) {
const uschar *temp;
if (namelen == 0) {
*errorcodeptr = ERR62;
goto FAILED;
}
if (*ptr != terminator) {
*errorcodeptr = ERR42;
goto FAILED;
}
if (namelen > MAX_NAME_SIZE) {
*errorcodeptr = ERR48;
goto FAILED;
}
temp = cd->end_pattern;
cd->end_pattern = ptr;
recno = find_parens(cd, name, namelen,
(options & PCRE_EXTENDED) != 0, utf8);
cd->end_pattern = temp;
if (recno < 0) recno = 0;
} else {
slot = cd->name_table;
for (i = 0; i < cd->names_found; i++) {
if (strncmp(name, (char *)&slot[2], namelen) == 0 &&
slot[2+namelen] == 0) break;
slot += cd->name_entry_size;
}
if (i < cd->names_found) {
recno = GET2(slot, 0);
} else if ((recno =
find_parens(cd, name, namelen,
(options & PCRE_EXTENDED) != 0, utf8)) <= 0) {
*errorcodeptr = ERR15;
goto FAILED;
}
}
if (is_recurse) break;
else goto HANDLE_REFERENCE;
case CHAR_R: ptr++;
case CHAR_MINUS: case CHAR_PLUS:
case CHAR_0: case CHAR_1: case CHAR_2: case CHAR_3: case CHAR_4:
case CHAR_5: case CHAR_6: case CHAR_7: case CHAR_8: case CHAR_9: {
const uschar *called;
terminator = CHAR_RIGHT_PARENTHESIS;
HANDLE_NUMERICAL_RECURSION:
if ((refsign = *ptr) == CHAR_PLUS) {
ptr++;
if ((digitab[*ptr] & ctype_digit) == 0) {
*errorcodeptr = ERR63;
goto FAILED;
}
} else if (refsign == CHAR_MINUS) {
if ((digitab[ptr[1]] & ctype_digit) == 0)
goto OTHER_CHAR_AFTER_QUERY;
ptr++;
}
recno = 0;
while((digitab[*ptr] & ctype_digit) != 0)
recno = recno * 10 + *ptr++ - CHAR_0;
if (*ptr != terminator) {
*errorcodeptr = ERR29;
goto FAILED;
}
if (refsign == CHAR_MINUS) {
if (recno == 0) {
*errorcodeptr = ERR58;
goto FAILED;
}
recno = cd->bracount - recno + 1;
if (recno <= 0) {
*errorcodeptr = ERR15;
goto FAILED;
}
} else if (refsign == CHAR_PLUS) {
if (recno == 0) {
*errorcodeptr = ERR58;
goto FAILED;
}
recno += cd->bracount;
}
previous = code;
called = cd->start_code;
if (lengthptr == NULL) {
*code = OP_END;
if (recno != 0)
called = _pcre_find_bracket(cd->start_code, utf8, recno);
if (called == NULL) {
if (find_parens(cd, NULL, recno,
(options & PCRE_EXTENDED) != 0, utf8) < 0) {
*errorcodeptr = ERR15;
goto FAILED;
}
called = cd->start_code + recno;
if (cd->hwm >= cd->start_workspace + cd->workspace_size -
WORK_SIZE_SAFETY_MARGIN) {
*errorcodeptr = expand_workspace(cd);
if (*errorcodeptr != 0) goto FAILED;
}
PUTINC(cd->hwm, 0, (int)(code + 1 - cd->start_code));
} else if (GET(called, 1) == 0 && cond_depth <= 0 &&
could_be_empty(called, code, bcptr, utf8, cd)) {
*errorcodeptr = ERR40;
goto FAILED;
}
}
*code = OP_RECURSE;
PUT(code, 1, (int)(called - cd->start_code));
code += 1 + LINK_SIZE;
groupsetfirstbyte = FALSE;
}
if (firstbyte == REQ_UNSET) firstbyte = REQ_NONE; continue;
default: OTHER_CHAR_AFTER_QUERY:
set = unset = 0;
optset = &set;
while (*ptr != CHAR_RIGHT_PARENTHESIS && *ptr != CHAR_COLON) {
switch (*ptr++) {
case CHAR_MINUS: optset = &unset; break;
case CHAR_J: *optset |= PCRE_DUPNAMES;
cd->external_flags |= PCRE_JCHANGED; break;
case CHAR_i: *optset |= PCRE_CASELESS; break;
case CHAR_m: *optset |= PCRE_MULTILINE; break;
case CHAR_s: *optset |= PCRE_DOTALL; break;
case CHAR_x: *optset |= PCRE_EXTENDED; break;
case CHAR_U: *optset |= PCRE_UNGREEDY; break;
case CHAR_X: *optset |= PCRE_EXTRA; break;
default:  *errorcodeptr = ERR12;
ptr--;
goto FAILED;
}
}
newoptions = (options | set) & (~unset);
if (*ptr == CHAR_RIGHT_PARENTHESIS) {
if (code == cd->start_code + 1 + LINK_SIZE &&
(lengthptr == NULL || *lengthptr == 2 + 2*LINK_SIZE)) {
cd->external_options = newoptions;
} else {
greedy_default = ((newoptions & PCRE_UNGREEDY) != 0);
greedy_non_default = greedy_default ^ 1;
req_caseopt = ((newoptions & PCRE_CASELESS) != 0)? REQ_CASELESS : 0;
}
*optionsptr = options = newoptions;
previous = NULL; continue;
}
bravalue = OP_BRA;
ptr++;
}
} else if ((options & PCRE_NO_AUTO_CAPTURE) != 0) {
bravalue = OP_BRA;
} else {
NUMBERED_GROUP:
cd->bracount += 1;
PUT2(code, 1+LINK_SIZE, cd->bracount);
skipbytes = 2;
}
previous = code;
*code = bravalue;
tempcode = code;
tempreqvary = cd->req_varyopt;
tempbracount = cd->bracount;
length_prevgroup = 0;
if (!compile_regex(
newoptions,
&tempcode,
&ptr,
errorcodeptr,
(bravalue == OP_ASSERTBACK ||
bravalue == OP_ASSERTBACK_NOT),
reset_bracount,
skipbytes,
cond_depth +
((bravalue == OP_COND)?1:0),
&subfirstbyte,
&subreqbyte,
bcptr,
cd,
(lengthptr == NULL)? NULL :
&length_prevgroup
))
goto FAILED;
if (bravalue == OP_ONCE && cd->bracount <= tempbracount)
*code = OP_ONCE_NC;
if (bravalue >= OP_ASSERT && bravalue <= OP_ASSERTBACK_NOT)
cd->assert_depth -= 1;
if (bravalue == OP_COND && lengthptr == NULL) {
uschar *tc = code;
int condcount = 0;
do {
condcount++;
tc += GET(tc,1);
}
while (*tc != OP_KET);
if (code[LINK_SIZE+1] == OP_DEF) {
if (condcount > 1) {
*errorcodeptr = ERR54;
goto FAILED;
}
bravalue = OP_DEF;
} else {
if (condcount > 2) {
*errorcodeptr = ERR27;
goto FAILED;
}
if (condcount == 1) subfirstbyte = subreqbyte = REQ_NONE;
}
}
if (*ptr != CHAR_RIGHT_PARENTHESIS) {
*errorcodeptr = ERR14;
goto FAILED;
}
if (lengthptr != NULL) {
if (OFLOW_MAX - *lengthptr < length_prevgroup - 2 - 2*LINK_SIZE) {
*errorcodeptr = ERR20;
goto FAILED;
}
*lengthptr += length_prevgroup - 2 - 2*LINK_SIZE;
code++;
PUTINC(code, 0, 1 + LINK_SIZE);
*code++ = OP_KET;
PUTINC(code, 0, 1 + LINK_SIZE); break;
}
code = tempcode;
if (bravalue == OP_DEF) break;
zeroreqbyte = reqbyte;
zerofirstbyte = firstbyte;
groupsetfirstbyte = FALSE;
if (bravalue >= OP_ONCE) {
if (firstbyte == REQ_UNSET) {
if (subfirstbyte >= 0) {
firstbyte = subfirstbyte;
groupsetfirstbyte = TRUE;
} else firstbyte = REQ_NONE;
zerofirstbyte = REQ_NONE;
} else if (subfirstbyte >= 0 && subreqbyte < 0)
subreqbyte = subfirstbyte | tempreqvary;
if (subreqbyte >= 0) reqbyte = subreqbyte;
} else if (bravalue == OP_ASSERT && subreqbyte >= 0) reqbyte = subreqbyte; break;
case CHAR_BACKSLASH: tempptr = ptr;
c = check_escape(&ptr, errorcodeptr, cd->bracount, options, FALSE);
if (*errorcodeptr != 0) goto FAILED;
if (c < 0) {
if (-c == ESC_Q) {
if (ptr[1] == CHAR_BACKSLASH && ptr[2] == CHAR_E)
ptr += 2;
else inescq = TRUE; continue;
}
if (-c == ESC_E) continue;
if (firstbyte == REQ_UNSET && -c > ESC_b && -c < ESC_Z)
firstbyte = REQ_NONE;
zerofirstbyte = firstbyte;
zeroreqbyte = reqbyte;
if (-c == ESC_g) {
const uschar *p;
save_hwm = cd->hwm;
terminator = (*(++ptr) == CHAR_LESS_THAN_SIGN)?
CHAR_GREATER_THAN_SIGN : CHAR_APOSTROPHE;
skipbytes = 0;
reset_bracount = FALSE;
if (ptr[1] != CHAR_PLUS && ptr[1] != CHAR_MINUS) {
BOOL isnumber = TRUE;
for (p = ptr + 1; *p != 0 && *p != terminator; p++) {
if ((cd->ctypes[*p] & ctype_digit) == 0) isnumber = FALSE;
if ((cd->ctypes[*p] & ctype_word) == 0) break;
}
if (*p != terminator) {
*errorcodeptr = ERR57; break;
}
if (isnumber) {
ptr++;
goto HANDLE_NUMERICAL_RECURSION;
}
is_recurse = TRUE;
goto NAMED_REF_OR_RECURSE;
}
p = ptr + 2;
while ((digitab[*p] & ctype_digit) != 0) p++;
if (*p != terminator) {
*errorcodeptr = ERR57; break;
}
ptr++;
goto HANDLE_NUMERICAL_RECURSION;
}
if (-c == ESC_k) {
if ((ptr[1] != CHAR_LESS_THAN_SIGN &&
ptr[1] != CHAR_APOSTROPHE && ptr[1] != CHAR_LEFT_CURLY_BRACKET)) {
*errorcodeptr = ERR69; break;
}
is_recurse = FALSE;
terminator = (*(++ptr) == CHAR_LESS_THAN_SIGN)?
CHAR_GREATER_THAN_SIGN : (*ptr == CHAR_APOSTROPHE)?
CHAR_APOSTROPHE : CHAR_RIGHT_CURLY_BRACKET;
goto NAMED_REF_OR_RECURSE;
}
if (-c >= ESC_REF) {
open_capitem *oc;
recno = -c - ESC_REF;
HANDLE_REFERENCE:
if (firstbyte == REQ_UNSET) firstbyte = REQ_NONE;
previous = code;
*code++ = ((options & PCRE_CASELESS) != 0)? OP_REFI : OP_REF;
PUT2INC(code, 0, recno);
cd->backref_map |= (recno < 32)? (1 << recno) : 1;
if (recno > cd->top_backref) cd->top_backref = recno;
for (oc = cd->open_caps; oc != NULL; oc = oc->next) {
if (oc->number == recno) {
oc->flag = TRUE; break;
}
}
} else if (-c == ESC_X || -c == ESC_P || -c == ESC_p) {
*errorcodeptr = ERR45;
goto FAILED;
} else { {
previous = (-c > ESC_b && -c < ESC_Z)? code : NULL;
*code++ = (!utf8 && c == -ESC_C)? OP_ALLANY : -c;
}
} continue;
}
if (utf8 && c > 127)
mclength = _pcre_ord2utf8(c, mcbuffer);
else {
mcbuffer[0] = c;
mclength = 1;
}
break;
default: NORMAL_CHAR:
mclength = 1;
mcbuffer[0] = c;
if (utf8 && c >= 0xc0) {
while ((ptr[1] & 0xc0) == 0x80)
mcbuffer[mclength++] = *(++ptr);
}
previous = code;
*code++ = ((options & PCRE_CASELESS) != 0)? OP_CHARI : OP_CHAR;
for (c = 0; c < mclength; c++) *code++ = mcbuffer[c];
if (mcbuffer[0] == CHAR_CR || mcbuffer[0] == CHAR_NL)
cd->external_flags |= PCRE_HASCRORLF;
if (firstbyte == REQ_UNSET) {
zerofirstbyte = REQ_NONE;
zeroreqbyte = reqbyte;
if (mclength == 1 || req_caseopt == 0) {
firstbyte = mcbuffer[0] | req_caseopt;
if (mclength != 1) reqbyte = code[-1] | cd->req_varyopt;
} else firstbyte = reqbyte = REQ_NONE;
} else {
zerofirstbyte = firstbyte;
zeroreqbyte = reqbyte;
if (mclength == 1 || req_caseopt == 0)
reqbyte = code[-1] | req_caseopt | cd->req_varyopt;
} break;
}
}
FAILED:
*ptrptr = ptr;
return FALSE;
}
BOOL
compile_regex(int options, uschar **codeptr, const uschar **ptrptr,
int *errorcodeptr, BOOL lookbehind, BOOL reset_bracount, int skipbytes,
int cond_depth, int *firstbyteptr, int *reqbyteptr, branch_chain *bcptr,
compile_data *cd, int *lengthptr) {
const uschar *ptr = *ptrptr;
uschar *code = *codeptr;
uschar *last_branch = code;
uschar *start_bracket = code;
uschar *reverse_count = NULL;
open_capitem capitem;
int capnumber = 0;
int firstbyte, reqbyte;
int branchfirstbyte, branchreqbyte;
int length;
int orig_bracount;
int max_bracount;
branch_chain bc;
bc.outer = bcptr;
bc.current_branch = code;
firstbyte = reqbyte = REQ_UNSET;
length = 2 + 2*LINK_SIZE + skipbytes;
if (*code == OP_CBRA) {
capnumber = GET2(code, 1 + LINK_SIZE);
capitem.number = capnumber;
capitem.next = cd->open_caps;
capitem.flag = FALSE;
cd->open_caps = &capitem;
}
PUT(code, 1, 0);
code += 1 + LINK_SIZE + skipbytes;
orig_bracount = max_bracount = cd->bracount;
for (;;) {
if (reset_bracount) cd->bracount = orig_bracount;
if (lookbehind) {
*code++ = OP_REVERSE;
reverse_count = code;
PUTINC(code, 0, 0);
length += 1 + LINK_SIZE;
}
if (!compile_branch(&options, &code, &ptr, errorcodeptr, &branchfirstbyte,
&branchreqbyte, &bc, cond_depth, cd,
(lengthptr == NULL)? NULL : &length)) {
*ptrptr = ptr;
return FALSE;
}
if (cd->bracount > max_bracount) max_bracount = cd->bracount;
if (lengthptr == NULL) {
if (*last_branch != OP_ALT) {
firstbyte = branchfirstbyte;
reqbyte = branchreqbyte;
} else {
if (firstbyte >= 0 && firstbyte != branchfirstbyte) {
if (reqbyte < 0) reqbyte = firstbyte;
firstbyte = REQ_NONE;
}
if (firstbyte < 0 && branchfirstbyte >= 0 && branchreqbyte < 0)
branchreqbyte = branchfirstbyte;
if ((reqbyte & ~REQ_VARY) != (branchreqbyte & ~REQ_VARY))
reqbyte = REQ_NONE;
else reqbyte |= branchreqbyte;
}
if (lookbehind) {
int fixed_length;
*code = OP_END;
fixed_length = find_fixedlength(last_branch,  (options & PCRE_UTF8) != 0,
FALSE, cd);
DPRINTF(("fixed length = %d\n", fixed_length));
if (fixed_length == -3) {
cd->check_lookbehind = TRUE;
} else if (fixed_length < 0) {
*errorcodeptr = (fixed_length == -2)? ERR36 :
(fixed_length == -4)? ERR70: ERR25;
*ptrptr = ptr;
return FALSE;
} else { PUT(reverse_count, 0, fixed_length); }
}
}
if (*ptr != CHAR_VERTICAL_LINE) {
if (lengthptr == NULL) {
int branch_length = (int)(code - last_branch);
do {
int prev_length = GET(last_branch, 1);
PUT(last_branch, 1, branch_length);
branch_length = prev_length;
last_branch -= branch_length;
}
while (branch_length > 0);
}
*code = OP_KET;
PUT(code, 1, (int)(code - start_bracket));
code += 1 + LINK_SIZE;
if (capnumber > 0) {
if (cd->open_caps->flag) {
memmove(start_bracket + 1 + LINK_SIZE, start_bracket,
code - start_bracket);
*start_bracket = OP_ONCE;
code += 1 + LINK_SIZE;
PUT(start_bracket, 1, (int)(code - start_bracket));
*code = OP_KET;
PUT(code, 1, (int)(code - start_bracket));
code += 1 + LINK_SIZE;
length += 2 + 2*LINK_SIZE;
}
cd->open_caps = cd->open_caps->next;
}
cd->bracount = max_bracount;
*codeptr = code;
*ptrptr = ptr;
*firstbyteptr = firstbyte;
*reqbyteptr = reqbyte;
if (lengthptr != NULL) {
if (OFLOW_MAX - *lengthptr < length) {
*errorcodeptr = ERR20;
return FALSE;
}
*lengthptr += length;
}
return TRUE;
}
if (lengthptr != NULL) {
code = *codeptr + 1 + LINK_SIZE + skipbytes;
length += 1 + LINK_SIZE;
} else {
*code = OP_ALT;
PUT(code, 1, (int)(code - last_branch));
bc.current_branch = last_branch = code;
code += 1 + LINK_SIZE;
}
ptr++;
}
}





