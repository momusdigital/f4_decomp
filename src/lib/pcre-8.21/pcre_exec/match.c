#include "f4_common.h"
#include <limits.h>
typedef unsigned short pcre_uint16;
typedef short pcre_int16;
typedef unsigned int pcre_uint32;
typedef int pcre_int32;
typedef unsigned char uschar;
struct real_pcre;
typedef struct real_pcre pcre;
struct real_pcre_jit_stack;
typedef struct real_pcre_jit_stack pcre_jit_stack;
typedef struct pcre_extra {
unsigned long int flags;
void *study_data;
unsigned long int match_limit;
void *callout_data;
const unsigned char *tables;
unsigned long int match_limit_recursion;
unsigned char **mark;
void *executable_jit;
} pcre_extra;
typedef struct pcre_callout_block {
int version;
int callout_number;
int *offset_vector;
const char * subject;
int subject_length;
int start_match;
int current_position;
int capture_top;
int capture_last;
void *callout_data;
int pattern_position;
int next_item_length;
const unsigned char *mark;
} pcre_callout_block;
extern void *(*pcre_malloc)(size_t);
extern void (*pcre_free)(void *);
extern void *(*pcre_stack_malloc)(size_t);
extern void (*pcre_stack_free)(void *);
extern int (*pcre_callout)(pcre_callout_block *);
typedef pcre_jit_stack *(*pcre_jit_callback)(void *);
extern pcre *pcre_compile(const char *, int, const char **, int *,
const unsigned char *);
extern pcre *pcre_compile2(const char *, int, int *, const char **,
int *, const unsigned char *);
extern int pcre_config(int, void *);
extern int pcre_copy_named_substring(const pcre *, const char *,
int *, int, const char *, char *, int);
extern int pcre_copy_substring(const char *, int *, int, int, char *,
int);
extern int pcre_dfa_exec(const pcre *, const pcre_extra *,
const char *, int, int, int, int *, int , int *, int);
extern int pcre_exec(const pcre *, const pcre_extra *, const char *,
int, int, int, int *, int);
extern void pcre_free_substring(const char *);
extern void pcre_free_substring_list(const char **);
extern int pcre_fullinfo(const pcre *, const pcre_extra *, int,
void *);
extern int pcre_get_named_substring(const pcre *, const char *,
int *, int, const char *, const char **);
extern int pcre_get_stringnumber(const pcre *, const char *);
extern int pcre_get_stringtable_entries(const pcre *, const char *,
char **, char **);
extern int pcre_get_substring(const char *, int *, int, int,
const char **);
extern int pcre_get_substring_list(const char *, int *, int,
const char ***);
extern int pcre_info(const pcre *, int *, int *);
extern const unsigned char *pcre_maketables(void);
extern int pcre_refcount(pcre *, int);
extern pcre_extra *pcre_study(const pcre *, int, const char **);
extern void pcre_free_study(pcre_extra *);
extern const char *pcre_version(void);
extern pcre_jit_stack *pcre_jit_stack_alloc(int, int);
extern void pcre_jit_stack_free(pcre_jit_stack *);
extern void pcre_assign_jit_stack(pcre_extra *, pcre_jit_callback, void *);
enum {
ucp_C,
ucp_L,
ucp_M,
ucp_N,
ucp_P,
ucp_S,
ucp_Z
};
enum {
ucp_Cc,
ucp_Cf,
ucp_Cn,
ucp_Co,
ucp_Cs,
ucp_Ll,
ucp_Lm,
ucp_Lo,
ucp_Lt,
ucp_Lu,
ucp_Mc,
ucp_Me,
ucp_Mn,
ucp_Nd,
ucp_Nl,
ucp_No,
ucp_Pc,
ucp_Pd,
ucp_Pe,
ucp_Pf,
ucp_Pi,
ucp_Po,
ucp_Ps,
ucp_Sc,
ucp_Sk,
ucp_Sm,
ucp_So,
ucp_Zl,
ucp_Zp,
ucp_Zs
};
enum {
ucp_Arabic,
ucp_Armenian,
ucp_Bengali,
ucp_Bopomofo,
ucp_Braille,
ucp_Buginese,
ucp_Buhid,
ucp_Canadian_Aboriginal,
ucp_Cherokee,
ucp_Common,
ucp_Coptic,
ucp_Cypriot,
ucp_Cyrillic,
ucp_Deseret,
ucp_Devanagari,
ucp_Ethiopic,
ucp_Georgian,
ucp_Glagolitic,
ucp_Gothic,
ucp_Greek,
ucp_Gujarati,
ucp_Gurmukhi,
ucp_Han,
ucp_Hangul,
ucp_Hanunoo,
ucp_Hebrew,
ucp_Hiragana,
ucp_Inherited,
ucp_Kannada,
ucp_Katakana,
ucp_Kharoshthi,
ucp_Khmer,
ucp_Lao,
ucp_Latin,
ucp_Limbu,
ucp_Linear_B,
ucp_Malayalam,
ucp_Mongolian,
ucp_Myanmar,
ucp_New_Tai_Lue,
ucp_Ogham,
ucp_Old_Italic,
ucp_Old_Persian,
ucp_Oriya,
ucp_Osmanya,
ucp_Runic,
ucp_Shavian,
ucp_Sinhala,
ucp_Syloti_Nagri,
ucp_Syriac,
ucp_Tagalog,
ucp_Tagbanwa,
ucp_Tai_Le,
ucp_Tamil,
ucp_Telugu,
ucp_Thaana,
ucp_Thai,
ucp_Tibetan,
ucp_Tifinagh,
ucp_Ugaritic,
ucp_Yi,
ucp_Balinese,
ucp_Cuneiform,
ucp_Nko,
ucp_Phags_Pa,
ucp_Phoenician,
ucp_Carian,
ucp_Cham,
ucp_Kayah_Li,
ucp_Lepcha,
ucp_Lycian,
ucp_Lydian,
ucp_Ol_Chiki,
ucp_Rejang,
ucp_Saurashtra,
ucp_Sundanese,
ucp_Vai,
ucp_Avestan,
ucp_Bamum,
ucp_Egyptian_Hieroglyphs,
ucp_Imperial_Aramaic,
ucp_Inscriptional_Pahlavi,
ucp_Inscriptional_Parthian,
ucp_Javanese,
ucp_Kaithi,
ucp_Lisu,
ucp_Meetei_Mayek,
ucp_Old_South_Arabian,
ucp_Old_Turkic,
ucp_Samaritan,
ucp_Tai_Tham,
ucp_Tai_Viet,
ucp_Batak,
ucp_Brahmi,
ucp_Mandaic
};
typedef int BOOL;
enum { ESC_A = 1, ESC_G, ESC_K, ESC_B, ESC_b, ESC_D, ESC_d, ESC_S, ESC_s,
ESC_W, ESC_w, ESC_N, ESC_dum, ESC_C, ESC_P, ESC_p, ESC_R, ESC_H,
ESC_h, ESC_V, ESC_v, ESC_X, ESC_Z, ESC_z,
ESC_E, ESC_Q, ESC_g, ESC_k,
ESC_DU, ESC_du, ESC_SU, ESC_su, ESC_WU, ESC_wu,
ESC_REF };
enum {
OP_END,
OP_SOD,
OP_SOM,
OP_SET_SOM,
OP_NOT_WORD_BOUNDARY,
OP_WORD_BOUNDARY,
OP_NOT_DIGIT,
OP_DIGIT,
OP_NOT_WHITESPACE,
OP_WHITESPACE,
OP_NOT_WORDCHAR,
OP_WORDCHAR,
OP_ANY,
OP_ALLANY,
OP_ANYBYTE,
OP_NOTPROP,
OP_PROP,
OP_ANYNL,
OP_NOT_HSPACE,
OP_HSPACE,
OP_NOT_VSPACE,
OP_VSPACE,
OP_EXTUNI,
OP_EODN,
OP_EOD,
OP_CIRC,
OP_CIRCM,
OP_DOLL,
OP_DOLLM,
OP_CHAR,
OP_CHARI,
OP_NOT,
OP_NOTI,
OP_STAR,
OP_MINSTAR,
OP_PLUS,
OP_MINPLUS,
OP_QUERY,
OP_MINQUERY,
OP_UPTO,
OP_MINUPTO,
OP_EXACT,
OP_POSSTAR,
OP_POSPLUS,
OP_POSQUERY,
OP_POSUPTO,
OP_STARI,
OP_MINSTARI,
OP_PLUSI,
OP_MINPLUSI,
OP_QUERYI,
OP_MINQUERYI,
OP_UPTOI,
OP_MINUPTOI,
OP_EXACTI,
OP_POSSTARI,
OP_POSPLUSI,
OP_POSQUERYI,
OP_POSUPTOI,
OP_NOTSTAR,
OP_NOTMINSTAR,
OP_NOTPLUS,
OP_NOTMINPLUS,
OP_NOTQUERY,
OP_NOTMINQUERY,
OP_NOTUPTO,
OP_NOTMINUPTO,
OP_NOTEXACT,
OP_NOTPOSSTAR,
OP_NOTPOSPLUS,
OP_NOTPOSQUERY,
OP_NOTPOSUPTO,
OP_NOTSTARI,
OP_NOTMINSTARI,
OP_NOTPLUSI,
OP_NOTMINPLUSI,
OP_NOTQUERYI,
OP_NOTMINQUERYI,
OP_NOTUPTOI,
OP_NOTMINUPTOI,
OP_NOTEXACTI,
OP_NOTPOSSTARI,
OP_NOTPOSPLUSI,
OP_NOTPOSQUERYI,
OP_NOTPOSUPTOI,
OP_TYPESTAR,
OP_TYPEMINSTAR,
OP_TYPEPLUS,
OP_TYPEMINPLUS,
OP_TYPEQUERY,
OP_TYPEMINQUERY,
OP_TYPEUPTO,
OP_TYPEMINUPTO,
OP_TYPEEXACT,
OP_TYPEPOSSTAR,
OP_TYPEPOSPLUS,
OP_TYPEPOSQUERY,
OP_TYPEPOSUPTO,
OP_CRSTAR,
OP_CRMINSTAR,
OP_CRPLUS,
OP_CRMINPLUS,
OP_CRQUERY,
OP_CRMINQUERY,
OP_CRRANGE,
OP_CRMINRANGE,
OP_CLASS,
OP_NCLASS,
OP_XCLASS,
OP_REF,
OP_REFI,
OP_RECURSE,
OP_CALLOUT,
OP_ALT,
OP_KET,
OP_KETRMAX,
OP_KETRMIN,
OP_KETRPOS,
OP_REVERSE,
OP_ASSERT,
OP_ASSERT_NOT,
OP_ASSERTBACK,
OP_ASSERTBACK_NOT,
OP_ONCE,
OP_ONCE_NC,
OP_BRA,
OP_BRAPOS,
OP_CBRA,
OP_CBRAPOS,
OP_COND,
OP_SBRA,
OP_SBRAPOS,
OP_SCBRA,
OP_SCBRAPOS,
OP_SCOND,
OP_CREF,
OP_NCREF,
OP_RREF,
OP_NRREF,
OP_DEF,
OP_BRAZERO,
OP_BRAMINZERO,
OP_BRAPOSZERO,
OP_MARK,
OP_PRUNE,
OP_PRUNE_ARG,
OP_SKIP,
OP_SKIP_ARG,
OP_THEN,
OP_THEN_ARG,
OP_COMMIT,
OP_FAIL,
OP_ACCEPT,
OP_ASSERT_ACCEPT,
OP_CLOSE,
OP_SKIPZERO,
OP_TABLE_LENGTH
};
enum { ERR0, ERR1, ERR2, ERR3, ERR4, ERR5, ERR6, ERR7, ERR8, ERR9,
ERR10, ERR11, ERR12, ERR13, ERR14, ERR15, ERR16, ERR17, ERR18, ERR19,
ERR20, ERR21, ERR22, ERR23, ERR24, ERR25, ERR26, ERR27, ERR28, ERR29,
ERR30, ERR31, ERR32, ERR33, ERR34, ERR35, ERR36, ERR37, ERR38, ERR39,
ERR40, ERR41, ERR42, ERR43, ERR44, ERR45, ERR46, ERR47, ERR48, ERR49,
ERR50, ERR51, ERR52, ERR53, ERR54, ERR55, ERR56, ERR57, ERR58, ERR59,
ERR60, ERR61, ERR62, ERR63, ERR64, ERR65, ERR66, ERR67, ERR68, ERR69,
ERR70, ERR71, ERR72, ERRCOUNT };
typedef struct real_pcre {
pcre_uint32 magic_number;
pcre_uint32 size;
pcre_uint32 options;
pcre_uint16 flags;
pcre_uint16 dummy1;
pcre_uint16 top_bracket;
pcre_uint16 top_backref;
pcre_uint16 first_byte;
pcre_uint16 req_byte;
pcre_uint16 name_table_offset;
pcre_uint16 name_entry_size;
pcre_uint16 name_count;
pcre_uint16 ref_count;
const unsigned char *tables;
const unsigned char *nullpad;
} real_pcre;
typedef struct pcre_study_data {
pcre_uint32 size;
pcre_uint32 flags;
uschar start_bits[32];
pcre_uint32 minlength;
} pcre_study_data;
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
int names_found;
int name_entry_size;
int workspace_size;
int bracount;
int final_bracount;
int top_backref;
unsigned int backref_map;
int assert_depth;
int external_options;
int external_flags;
int req_varyopt;
BOOL had_accept;
BOOL check_lookbehind;
int nltype;
int nllen;
uschar nl[4];
} compile_data;
typedef struct branch_chain {
struct branch_chain *outer;
uschar *current_branch;
} branch_chain;
typedef struct recursion_info {
struct recursion_info *prevrec;
int group_num;
int *offset_save;
int saved_max;
const unsigned char * subject_position;
} recursion_info;
typedef struct dfa_recursion_info {
struct dfa_recursion_info *prevrec;
int group_num;
const unsigned char * subject_position;
} dfa_recursion_info;
typedef struct eptrblock {
struct eptrblock *epb_prev;
const unsigned char * epb_saved_eptr;
} eptrblock;
typedef struct match_data {
unsigned long int match_call_count;
unsigned long int match_limit;
unsigned long int match_limit_recursion;
int *offset_vector;
int offset_end;
int offset_max;
int nltype;
int nllen;
int name_count;
int name_entry_size;
uschar *name_table;
uschar nl[4];
const uschar *lcc;
const uschar *ctypes;
BOOL offset_overflow;
BOOL notbol;
BOOL noteol;
BOOL utf8;
BOOL jscript_compat;
BOOL use_ucp;
BOOL endonly;
BOOL notempty;
BOOL notempty_atstart;
BOOL hitend;
BOOL bsr_anycrlf;
BOOL hasthen;
BOOL ignore_skip_arg;
const uschar *start_code;
const unsigned char * start_subject;
const unsigned char * end_subject;
const unsigned char * start_match_ptr;
const unsigned char * end_match_ptr;
const unsigned char * start_used_ptr;
int partial;
int end_offset_top;
int capture_last;
int start_offset;
int match_function_type;
eptrblock *eptrchain;
int eptrn;
recursion_info *recursive;
void *callout_data;
const uschar *mark;
const uschar *nomatch_mark;
const uschar *once_target;
} match_data;
typedef struct dfa_match_data {
const uschar *start_code;
const uschar *start_subject;
const uschar *end_subject;
const uschar *start_used_ptr;
const uschar *tables;
int start_offset;
int moptions;
int poptions;
int nltype;
int nllen;
uschar nl[4];
void *callout_data;
dfa_recursion_info *recursive;
} dfa_match_data;
typedef struct {
pcre_uint16 name_offset;
pcre_uint16 type;
pcre_uint16 value;
} ucp_type_table;
extern const int _pcre_utf8_table1[];
extern const int _pcre_utf8_table2[];
extern const int _pcre_utf8_table3[];
extern const uschar _pcre_utf8_table4[];
extern const int _pcre_utf8_table1_size;
extern const char _pcre_utt_names[];
extern const ucp_type_table _pcre_utt[];
extern const int _pcre_utt_size;
extern const uschar _pcre_default_tables[];
extern const uschar pcre_OP_lengths[];
extern const uschar *_pcre_find_bracket(const uschar *, BOOL, int);
extern BOOL pcre_is_newline(const unsigned char *, int, const unsigned char *, int *, BOOL);
extern int _pcre_ord2utf8(int, uschar *);
extern real_pcre *_pcre_try_flipped(const real_pcre *, real_pcre *,
const pcre_study_data *, pcre_study_data *);
extern int _pcre_valid_utf8(const unsigned char *, int, int *);
extern BOOL pcre_was_newline(const unsigned char *, int, const unsigned char *, int *, BOOL);
extern BOOL pcre_xclass(int, const uschar *);
typedef struct {
uschar script;
uschar chartype;
pcre_int32 other_case;
} ucd_record;
extern const ucd_record _pcre_ucd_records[];
extern const uschar _pcre_ucd_stage1[];
extern const pcre_uint16 _pcre_ucd_stage2[];
extern const int _pcre_ucp_gentype[];
extern const char pcre_rep_min[];
extern const char pcre_rep_max[];
int match_ref(int offset, const unsigned char * eptr, int length, match_data *md, BOOL caseless);
int
match_2(const unsigned char * eptr, const uschar *ecode, const unsigned char * mstart,
int offset_top, match_data *md, eptrblock *eptrb, unsigned int rdepth)
{
int rrc;
int i;
unsigned int c;
BOOL utf8;
BOOL minimize, possessive;
BOOL caseless;
int condcode;
const uschar *charptr;
const uschar *callpat;
const uschar *data;
const uschar *next;
const unsigned char * pp;
const uschar *prev;
const unsigned char * saved_eptr;
recursion_info new_recursive;
BOOL cur_is_word;
BOOL condition;
BOOL prev_is_word;
int codelink;
int ctype;
int length;
int max;
int min;
int number;
int offset;
int op;
int save_capture_last;
int save_offset1, save_offset2, save_offset3;
int stacksave[30];
eptrblock newptrb;
TAIL_RECURSE:
utf8 = md->utf8;
if (md->match_call_count++ >= md->match_limit) return (-8);
if (rdepth >= md->match_limit_recursion) return (-21);
if (md->match_function_type == 2)
{
newptrb.epb_saved_eptr = eptr;
newptrb.epb_prev = eptrb;
eptrb = &newptrb;
md->match_function_type = 0;
}
for (;;)
{
minimize = possessive = 0;
op = *ecode;
switch(op)
{
case OP_MARK:
md->nomatch_mark = ecode + 2;
md->mark = NULL;
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode] + ecode[1],mstart,offset_top,md,eptrb,rdepth+1);
if ((rrc == 1 || rrc == (-999)) &&
md->mark == NULL) md->mark = ecode + 2;
else if (rrc == (-993) &&
strcmp((char *)(ecode + 2), (char *)(md->start_match_ptr)) == 0)
{
md->start_match_ptr = eptr;
return (-994);
}
return rrc;
case OP_FAIL:
return 0;
case OP_COMMIT:
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode],mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0 && rrc != (-995) &&
rrc != (-994) && rrc != (-993) &&
rrc != (-992))
return rrc;
return (-998);
case OP_PRUNE:
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode],mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0 && rrc != (-992)) return rrc;
return (-995);
case OP_PRUNE_ARG:
md->nomatch_mark = ecode + 2;
md->mark = NULL;
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode] + ecode[1],mstart,offset_top,md,eptrb,rdepth+1);
if ((rrc == 1 || rrc == (-999)) &&
md->mark == NULL) md->mark = ecode + 2;
if (rrc != 0 && rrc != (-992)) return rrc;
return (-995);
case OP_SKIP:
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode],mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0 && rrc != (-995) && rrc != (-992))
return rrc;
md->start_match_ptr = eptr;
return (-994);
case OP_SKIP_ARG:
if (md->ignore_skip_arg)
{
ecode += pcre_OP_lengths[*ecode] + ecode[1];
break;
}
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode] + ecode[1],mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0 && rrc != (-995) && rrc != (-992))
return rrc;
md->start_match_ptr = ecode + 2;
return (-993);
case OP_THEN:
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode],mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
md->start_match_ptr = ecode;
return (-992);
case OP_THEN_ARG:
md->nomatch_mark = ecode + 2;
md->mark = NULL;
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode] + ecode[1],mstart,offset_top,md,eptrb,rdepth+1);
if ((rrc == 1 || rrc == (-999)) &&
md->mark == NULL) md->mark = ecode + 2;
if (rrc != 0) return rrc;
md->start_match_ptr = ecode;
return (-992);
case OP_ONCE_NC:
prev = ecode;
saved_eptr = eptr;
do
{
rrc = match_2(eptr,ecode + 1 + 2,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc == 1)
{
mstart = md->start_match_ptr;
break;
}
if (rrc == (-992))
{
next = ecode + (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (md->start_match_ptr < next &&
(*ecode == OP_ALT || *next == OP_ALT))
rrc = 0;
}
if (rrc != 0) return rrc;
ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]);
}
while (*ecode == OP_ALT);
if (*ecode != OP_ONCE_NC && *ecode != OP_ALT) return 0;
do ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]); while (*ecode == OP_ALT);
offset_top = md->end_offset_top;
eptr = md->end_match_ptr;
if (*ecode == OP_KET || eptr == saved_eptr)
{
ecode += 1+2;
break;
}
if (*ecode == OP_KETRMIN)
{
rrc = match_2(eptr,ecode + 1 + 2,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
ecode = prev;
goto TAIL_RECURSE;
}
else
{
md->match_function_type = 2;
rrc = match_2(eptr,prev,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
ecode += 1 + 2;
goto TAIL_RECURSE;
}
case OP_CBRA:
case OP_SCBRA:
number = (((ecode)[1+2] << 8) | (ecode)[(1+2)+1]);
offset = number << 1;
if (offset < md->offset_max)
{
save_offset1 = md->offset_vector[offset];
save_offset2 = md->offset_vector[offset+1];
save_offset3 = md->offset_vector[md->offset_end - number];
save_capture_last = md->capture_last;
;
md->offset_vector[md->offset_end - number] =
(int)(eptr - md->start_subject);
for (;;)
{
if (op >= OP_SBRA) md->match_function_type = 2;
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode],mstart,offset_top,md,eptrb,rdepth+1);
if (rrc == (-996)) break;
if (rrc == (-992))
{
next = ecode + (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (md->start_match_ptr < next &&
(*ecode == OP_ALT || *next == OP_ALT))
rrc = 0;
}
if (rrc != 0) return rrc;
md->capture_last = save_capture_last;
ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (*ecode != OP_ALT) break;
}
;
md->offset_vector[offset] = save_offset1;
md->offset_vector[offset+1] = save_offset2;
md->offset_vector[md->offset_end - number] = save_offset3;
return rrc;
}
;
case OP_ONCE:
case OP_BRA:
case OP_SBRA:
;
for (;;)
{
if (op >= OP_SBRA || op == OP_ONCE) md->match_function_type = 2;
else if (!md->hasthen && ecode[(((ecode)[1] << 8) | (ecode)[(1)+1])] != OP_ALT)
{
ecode += pcre_OP_lengths[*ecode];
goto TAIL_RECURSE;
}
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode],mstart,offset_top,md,eptrb,rdepth+1);
if (rrc == (-992))
{
next = ecode + (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (md->start_match_ptr < next &&
(*ecode == OP_ALT || *next == OP_ALT))
rrc = 0;
}
if (rrc != 0)
{
if (rrc == (-996))
{
const uschar *scode = ecode;
if (*scode != OP_ONCE)
{
while (*scode == OP_ALT) scode += (((scode)[1] << 8) | (scode)[(1)+1]);
scode -= (((scode)[1] << 8) | (scode)[(1)+1]);
}
if (md->once_target == scode) rrc = 0;
}
return rrc;
}
ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (*ecode != OP_ALT) break;
}
return 0;
case OP_CBRAPOS:
case OP_SCBRAPOS:
cur_is_word = 0;
POSSESSIVE_CAPTURE:
number = (((ecode)[1+2] << 8) | (ecode)[(1+2)+1]);
offset = number << 1;
if (offset < md->offset_max)
{
prev_is_word = 0;
codelink = (int)(ecode - md->start_code);
save_offset1 = md->offset_vector[offset];
save_offset2 = md->offset_vector[offset+1];
save_offset3 = md->offset_vector[md->offset_end - number];
save_capture_last = md->capture_last;
;
for (;;)
{
md->offset_vector[md->offset_end - number] =
(int)(eptr - md->start_subject);
if (op >= OP_SBRA) md->match_function_type = 2;
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode],mstart,offset_top,md,eptrb,rdepth+1);
if (rrc == (-997))
{
offset_top = md->end_offset_top;
eptr = md->end_match_ptr;
ecode = md->start_code + codelink;
save_capture_last = md->capture_last;
prev_is_word = 1;
continue;
}
if (rrc == (-992))
{
next = ecode + (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (md->start_match_ptr < next &&
(*ecode == OP_ALT || *next == OP_ALT))
rrc = 0;
}
if (rrc != 0) return rrc;
md->capture_last = save_capture_last;
ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (*ecode != OP_ALT) break;
}
if (!prev_is_word)
{
md->offset_vector[offset] = save_offset1;
md->offset_vector[offset+1] = save_offset2;
md->offset_vector[md->offset_end - number] = save_offset3;
}
if (cur_is_word || prev_is_word)
{
ecode += 1 + 2;
break;
}
return 0;
}
;
case OP_BRAPOS:
case OP_SBRAPOS:
cur_is_word = 0;
POSSESSIVE_NON_CAPTURE:
prev_is_word = 0;
codelink = (int)(ecode - md->start_code);
for (;;)
{
if (op >= OP_SBRA) md->match_function_type = 2;
rrc = match_2(eptr,ecode + pcre_OP_lengths[*ecode],mstart,offset_top,md,eptrb,rdepth+1);
if (rrc == (-997))
{
offset_top = md->end_offset_top;
eptr = md->end_match_ptr;
ecode = md->start_code + codelink;
prev_is_word = 1;
continue;
}
if (rrc == (-992))
{
next = ecode + (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (md->start_match_ptr < next &&
(*ecode == OP_ALT || *next == OP_ALT))
rrc = 0;
}
if (rrc != 0) return rrc;
ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (*ecode != OP_ALT) break;
}
if (prev_is_word || cur_is_word)
{
ecode += 1 + 2;
break;
}
return 0;
case OP_COND:
case OP_SCOND:
codelink = (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (ecode[2 +1] == OP_CALLOUT)
{
if (pcre_callout != NULL)
{
pcre_callout_block cb;
cb.version = 2;
cb.callout_number = ecode[2 +2];
cb.offset_vector = md->offset_vector;
cb.subject = md->start_subject;
cb.subject_length = (int)(md->end_subject - md->start_subject);
cb.start_match = (int)(mstart - md->start_subject);
cb.current_position = (int)(eptr - md->start_subject);
cb.pattern_position = (((ecode)[2 + 3] << 8) | (ecode)[(2 + 3)+1]);
cb.next_item_length = (((ecode)[3 + 2*2] << 8) | (ecode)[(3 + 2*2)+1]);
cb.capture_top = offset_top/2;
cb.capture_last = md->capture_last;
cb.callout_data = md->callout_data;
cb.mark = md->nomatch_mark;
if ((rrc = (*pcre_callout)(&cb)) > 0) return 0;
if (rrc < 0) return rrc;
}
ecode += pcre_OP_lengths[OP_CALLOUT];
}
condcode = ecode[2 +1];
if (condcode == OP_RREF || condcode == OP_NRREF)
{
if (md->recursive == NULL)
{
condition = 0;
ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]);
}
else
{
int recno = (((ecode)[2 + 2] << 8) | (ecode)[(2 + 2)+1]);
condition = (recno == 0xffff || recno == md->recursive->group_num);
if (!condition && condcode == OP_NRREF)
{
uschar *slotA = md->name_table;
for (i = 0; i < md->name_count; i++)
{
if ((((slotA)[0] << 8) | (slotA)[(0)+1]) == recno) break;
slotA += md->name_entry_size;
}
if (i < md->name_count)
{
uschar *slotB = slotA;
while (slotB > md->name_table)
{
slotB -= md->name_entry_size;
if (strcmp(slotA + 2, slotB + 2) == 0)
{
condition = (((slotB)[0] << 8) | (slotB)[(0)+1]) == md->recursive->group_num;
if (condition) break;
}
else break;
}
if (!condition)
{
slotB = slotA;
for (i++; i < md->name_count; i++)
{
slotB += md->name_entry_size;
if (strcmp(slotA + 2, slotB + 2) == 0)
{
condition = (((slotB)[0] << 8) | (slotB)[(0)+1]) == md->recursive->group_num;
if (condition) break;
}
else break;
}
}
}
}
ecode += condition? 3 : (((ecode)[1] << 8) | (ecode)[(1)+1]);
}
}
else if (condcode == OP_CREF || condcode == OP_NCREF)
{
offset = (((ecode)[2 +2] << 8) | (ecode)[(2 +2)+1]) << 1;
condition = offset < offset_top && md->offset_vector[offset] >= 0;
if (!condition && condcode == OP_NCREF)
{
int refno = offset >> 1;
uschar *slotA = md->name_table;
for (i = 0; i < md->name_count; i++)
{
if ((((slotA)[0] << 8) | (slotA)[(0)+1]) == refno) break;
slotA += md->name_entry_size;
}
if (i < md->name_count)
{
uschar *slotB = slotA;
while (slotB > md->name_table)
{
slotB -= md->name_entry_size;
if (strcmp(slotA + 2, slotB + 2) == 0)
{
offset = (((slotB)[0] << 8) | (slotB)[(0)+1]) << 1;
condition = offset < offset_top &&
md->offset_vector[offset] >= 0;
if (condition) break;
}
else break;
}
if (!condition)
{
slotB = slotA;
for (i++; i < md->name_count; i++)
{
slotB += md->name_entry_size;
if (strcmp(slotA + 2, slotB + 2) == 0)
{
offset = (((slotB)[0] << 8) | (slotB)[(0)+1]) << 1;
condition = offset < offset_top &&
md->offset_vector[offset] >= 0;
if (condition) break;
}
else break;
}
}
}
}
ecode += condition? 3 : (((ecode)[1] << 8) | (ecode)[(1)+1]);
}
else if (condcode == OP_DEF)
{
condition = 0;
ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]);
}
else
{
md->match_function_type = 1;
rrc = match_2(eptr,ecode + 1 + 2,mstart,offset_top,md,NULL,rdepth+1);
if (rrc == 1)
{
if (md->end_offset_top > offset_top)
offset_top = md->end_offset_top;
condition = 1;
ecode += 1 + 2 + (((ecode)[2 + 2] << 8) | (ecode)[(2 + 2)+1]);
while (*ecode == OP_ALT) ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]);
}
else if (rrc != 0 && rrc != (-992))
{
return rrc;
}
else
{
condition = 0;
ecode += codelink;
}
}
if (condition || *ecode == OP_ALT)
{
if (op != OP_SCOND)
{
ecode += 1 + 2;
goto TAIL_RECURSE;
}
md->match_function_type = 2;
rrc = match_2(eptr,ecode + 1 + 2,mstart,offset_top,md,eptrb,rdepth+1);
return rrc;
}
else
{
ecode += 1 + 2;
}
break;
case OP_CLOSE:
number = (((ecode)[1] << 8) | (ecode)[(1)+1]);
offset = number << 1;
md->capture_last = number;
if (offset >= md->offset_max) md->offset_overflow = 1; else
{
md->offset_vector[offset] =
md->offset_vector[md->offset_end - number];
md->offset_vector[offset+1] = (int)(eptr - md->start_subject);
if (offset_top <= offset) offset_top = offset + 2;
}
ecode += 3;
break;
case OP_END:
case OP_ACCEPT:
case OP_ASSERT_ACCEPT:
if (eptr == mstart && op != OP_ASSERT_ACCEPT &&
md->recursive == NULL &&
(md->notempty ||
(md->notempty_atstart &&
mstart == md->start_subject + md->start_offset)))
return 0;
md->end_match_ptr = eptr;
md->end_offset_top = offset_top;
md->start_match_ptr = mstart;
rrc = (op == OP_END)? 1 : (-999);
return rrc;
case OP_ASSERT:
case OP_ASSERTBACK:
if (md->match_function_type == 1)
{
condition = 1;
md->match_function_type = 0;
}
else condition = 0;
do
{
rrc = match_2(eptr,ecode + 1 + 2,mstart,offset_top,md,NULL,rdepth+1);
if (rrc == 1 || rrc == (-999))
{
mstart = md->start_match_ptr;
break;
}
if (rrc != 0 && rrc != (-992)) return rrc;
ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]);
}
while (*ecode == OP_ALT);
if (*ecode == OP_KET) return 0;
if (condition) return 1;
do ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]); while (*ecode == OP_ALT);
ecode += 1 + 2;
offset_top = md->end_offset_top;
continue;
case OP_ASSERT_NOT:
case OP_ASSERTBACK_NOT:
if (md->match_function_type == 1)
{
condition = 1;
md->match_function_type = 0;
}
else condition = 0;
do
{
rrc = match_2(eptr,ecode + 1 + 2,mstart,offset_top,md,NULL,rdepth+1);
if (rrc == 1 || rrc == (-999)) return 0;
if (rrc == (-994) || rrc == (-995) || rrc == (-998))
{
do ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]); while (*ecode == OP_ALT);
break;
}
if (rrc != 0 && rrc != (-992)) return rrc;
ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]);
}
while (*ecode == OP_ALT);
if (condition) return 1;
ecode += 1 + 2;
continue;
case OP_REVERSE:
if (utf8)
{
i = (((ecode)[1] << 8) | (ecode)[(1)+1]);
while (i-- > 0)
{
eptr--;
if (eptr < md->start_subject) return 0;
while((*eptr & 0xc0) == 0x80) eptr--;
}
}
else
{
eptr -= (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (eptr < md->start_subject) return 0;
}
if (eptr < md->start_used_ptr) md->start_used_ptr = eptr;
ecode += 1 + 2;
break;
case OP_CALLOUT:
if (pcre_callout != NULL)
{
pcre_callout_block cb;
cb.version = 2;
cb.callout_number = ecode[1];
cb.offset_vector = md->offset_vector;
cb.subject = md->start_subject;
cb.subject_length = (int)(md->end_subject - md->start_subject);
cb.start_match = (int)(mstart - md->start_subject);
cb.current_position = (int)(eptr - md->start_subject);
cb.pattern_position = (((ecode)[2] << 8) | (ecode)[(2)+1]);
cb.next_item_length = (((ecode)[2 + 2] << 8) | (ecode)[(2 + 2)+1]);
cb.capture_top = offset_top/2;
cb.capture_last = md->capture_last;
cb.callout_data = md->callout_data;
cb.mark = md->nomatch_mark;
if ((rrc = (*pcre_callout)(&cb)) > 0) return 0;
if (rrc < 0) return rrc;
}
ecode += 2 + 2*2;
break;
case OP_RECURSE:
{
recursion_info *ri;
int recno;
callpat = md->start_code + (((ecode)[1] << 8) | (ecode)[(1)+1]);
recno = (callpat == md->start_code)? 0 :
(((callpat)[1 + 2] << 8) | (callpat)[(1 + 2)+1]);
for (ri = md->recursive; ri != NULL; ri = ri->prevrec)
if (recno == ri->group_num && eptr == ri->subject_position)
return (-26);
new_recursive.group_num = recno;
new_recursive.subject_position = eptr;
new_recursive.prevrec = md->recursive;
md->recursive = &new_recursive;
ecode += 1 + 2;
new_recursive.saved_max = md->offset_end;
if (new_recursive.saved_max <= 30)
new_recursive.offset_save = stacksave;
else
{
new_recursive.offset_save =
(int *)(pcre_malloc)(new_recursive.saved_max * sizeof(int));
if (new_recursive.offset_save == NULL) return (-6);
}
memcpy(new_recursive.offset_save, md->offset_vector,
new_recursive.saved_max * sizeof(int));
;
condition = (*callpat >= OP_SBRA);
do
{
if (condition) md->match_function_type = 2;
rrc = match_2(eptr,callpat + pcre_OP_lengths[*callpat],mstart,offset_top,md,eptrb,rdepth+1);
memcpy(md->offset_vector, new_recursive.offset_save,
new_recursive.saved_max * sizeof(int));
md->recursive = new_recursive.prevrec;
if (rrc == 1 || rrc == (-999))
{
;
if (new_recursive.offset_save != stacksave)
(pcre_free)(new_recursive.offset_save);
eptr = md->end_match_ptr;
mstart = md->start_match_ptr;
goto RECURSION_MATCHED;
}
else if (rrc != 0 && rrc != (-992))
{
;
if (new_recursive.offset_save != stacksave)
(pcre_free)(new_recursive.offset_save);
return rrc;
}
md->recursive = &new_recursive;
callpat += (((callpat)[1] << 8) | (callpat)[(1)+1]);
}
while (*callpat == OP_ALT);
;
md->recursive = new_recursive.prevrec;
if (new_recursive.offset_save != stacksave)
(pcre_free)(new_recursive.offset_save);
return 0;
}
RECURSION_MATCHED:
break;
case OP_ALT:
do ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]); while (*ecode == OP_ALT);
break;
case OP_BRAZERO:
next = ecode + 1;
rrc = match_2(eptr,next,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
do next += (((next)[1] << 8) | (next)[(1)+1]); while (*next == OP_ALT);
ecode = next + 1 + 2;
break;
case OP_BRAMINZERO:
next = ecode + 1;
do next += (((next)[1] << 8) | (next)[(1)+1]); while (*next == OP_ALT);
rrc = match_2(eptr,next + 1+2,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
ecode++;
break;
case OP_SKIPZERO:
next = ecode+1;
do next += (((next)[1] << 8) | (next)[(1)+1]); while (*next == OP_ALT);
ecode = next + 1 + 2;
break;
case OP_BRAPOSZERO:
op = *(++ecode);
cur_is_word = 1;
if (op == OP_CBRAPOS || op == OP_SCBRAPOS) goto POSSESSIVE_CAPTURE;
goto POSSESSIVE_NON_CAPTURE;
case OP_KET:
case OP_KETRMIN:
case OP_KETRMAX:
case OP_KETRPOS:
prev = ecode - (((ecode)[1] << 8) | (ecode)[(1)+1]);
if (*prev >= OP_SBRA || *prev == OP_ONCE)
{
saved_eptr = eptrb->epb_saved_eptr;
eptrb = eptrb->epb_prev;
}
else saved_eptr = NULL;
if ((*prev >= OP_ASSERT && *prev <= OP_ASSERTBACK_NOT) ||
*prev == OP_ONCE_NC)
{
md->end_match_ptr = eptr;
md->end_offset_top = offset_top;
md->start_match_ptr = mstart;
return 1;
}
if (*prev == OP_CBRA || *prev == OP_SCBRA ||
*prev == OP_CBRAPOS || *prev == OP_SCBRAPOS)
{
number = (((prev)[1+2] << 8) | (prev)[(1+2)+1]);
offset = number << 1;
if (md->recursive != NULL && md->recursive->group_num == number)
{
md->end_match_ptr = eptr;
md->start_match_ptr = mstart;
return 1;
}
md->capture_last = number;
if (offset >= md->offset_max) md->offset_overflow = 1; else
{
if (offset > offset_top)
{
int *iptr = md->offset_vector + offset_top;
int *iend = md->offset_vector + offset;
while (iptr < iend) *iptr++ = -1;
}
md->offset_vector[offset] =
md->offset_vector[md->offset_end - number];
md->offset_vector[offset+1] = (int)(eptr - md->start_subject);
if (offset_top <= offset) offset_top = offset + 2;
}
}
if (*ecode == OP_KET || eptr == saved_eptr)
{
if (*prev == OP_ONCE)
{
rrc = match_2(eptr,ecode + 1 + 2,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
md->once_target = prev;
return (-996);
}
ecode += 1 + 2;
break;
}
if (*ecode == OP_KETRPOS)
{
md->end_match_ptr = eptr;
md->end_offset_top = offset_top;
return (-997);
}
if (*ecode == OP_KETRMIN)
{
rrc = match_2(eptr,ecode + 1 + 2,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (*prev == OP_ONCE)
{
rrc = match_2(eptr,prev,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
md->once_target = prev;
return (-996);
}
if (*prev >= OP_SBRA)
{
md->match_function_type = 2;
rrc = match_2(eptr,prev,mstart,offset_top,md,eptrb,rdepth+1);
return rrc;
}
ecode = prev;
goto TAIL_RECURSE;
}
else
{
if (*prev >= OP_SBRA) md->match_function_type = 2;
rrc = match_2(eptr,prev,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc == (-996) && md->once_target == prev) rrc = 0;
if (rrc != 0) return rrc;
if (*prev == OP_ONCE)
{
rrc = match_2(eptr,ecode + 1 + 2,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
md->once_target = prev;
return (-996);
}
ecode += 1 + 2;
goto TAIL_RECURSE;
}
case OP_CIRC:
if (md->notbol && eptr == md->start_subject) return 0;
case OP_SOD:
if (eptr != md->start_subject) return 0;
ecode++;
break;
case OP_CIRCM:
if (md->notbol && eptr == md->start_subject) return 0;
if (eptr != md->start_subject &&
(eptr == md->end_subject || !((md->nltype != 0)? ((eptr) > md->start_subject && pcre_was_newline((eptr), md->nltype, md->start_subject, &(md->nllen), utf8)) : ((eptr) >= md->start_subject + md->nllen && (eptr)[-md->nllen] == md->nl[0] && (md->nllen == 1 || (eptr)[-md->nllen+1] == md->nl[1]) ) )))
return 0;
ecode++;
break;
case OP_SOM:
if (eptr != md->start_subject + md->start_offset) return 0;
ecode++;
break;
case OP_SET_SOM:
mstart = eptr;
ecode++;
break;
case OP_DOLLM:
if (eptr < md->end_subject)
{ if (!((md->nltype != 0)? ((eptr) < md->end_subject && pcre_is_newline((eptr), md->nltype, md->end_subject, &(md->nllen), utf8)) : ((eptr) <= md->end_subject - md->nllen && (eptr)[0] == md->nl[0] && (md->nllen == 1 || (eptr)[1] == md->nl[1]) ) )) return 0; }
else
{
if (md->noteol) return 0;
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
}
ecode++;
break;
case OP_DOLL:
if (md->noteol) return 0;
if (!md->endonly) goto ASSERT_NL_OR_EOS;
case OP_EOD:
if (eptr < md->end_subject) return 0;
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
ecode++;
break;
case OP_EODN:
ASSERT_NL_OR_EOS:
if (eptr < md->end_subject &&
(!((md->nltype != 0)? ((eptr) < md->end_subject && pcre_is_newline((eptr), md->nltype, md->end_subject, &(md->nllen), utf8)) : ((eptr) <= md->end_subject - md->nllen && (eptr)[0] == md->nl[0] && (md->nllen == 1 || (eptr)[1] == md->nl[1]) ) ) || eptr != md->end_subject - md->nllen))
return 0;
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
ecode++;
break;
case OP_NOT_WORD_BOUNDARY:
case OP_WORD_BOUNDARY:
{
if (utf8)
{
if (eptr == md->start_subject) prev_is_word = 0; else
{
const unsigned char * lastptr = eptr - 1;
while((*lastptr & 0xc0) == 0x80) lastptr--;
if (lastptr < md->start_used_ptr) md->start_used_ptr = lastptr;
c = *lastptr; if (c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (lastptr[1] & 0x3f); else if ((c & 0x10) == 0) c = ((c & 0x0f) << 12) | ((lastptr[1] & 0x3f) << 6) | (lastptr[2] & 0x3f); else if ((c & 0x08) == 0) c = ((c & 0x07) << 18) | ((lastptr[1] & 0x3f) << 12) | ((lastptr[2] & 0x3f) << 6) | (lastptr[3] & 0x3f); else if ((c & 0x04) == 0) c = ((c & 0x03) << 24) | ((lastptr[1] & 0x3f) << 18) | ((lastptr[2] & 0x3f) << 12) | ((lastptr[3] & 0x3f) << 6) | (lastptr[4] & 0x3f); else c = ((c & 0x01) << 30) | ((lastptr[1] & 0x3f) << 24) | ((lastptr[2] & 0x3f) << 18) | ((lastptr[3] & 0x3f) << 12) | ((lastptr[4] & 0x3f) << 6) | (lastptr[5] & 0x3f); };;
prev_is_word = c < 256 && (md->ctypes[c] & 0x10) != 0;
}
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
cur_is_word = 0;
}
else
{
c = *eptr; if (c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); else if ((c & 0x10) == 0) c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); else if ((c & 0x08) == 0) c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); else if ((c & 0x04) == 0) c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); else c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); };;
cur_is_word = c < 256 && (md->ctypes[c] & 0x10) != 0;
}
}
else
{
if (eptr == md->start_subject) prev_is_word = 0; else
{
if (eptr <= md->start_used_ptr) md->start_used_ptr = eptr - 1;
prev_is_word = ((md->ctypes[eptr[-1]] & 0x10) != 0);
}
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
cur_is_word = 0;
}
else
cur_is_word = ((md->ctypes[*eptr] & 0x10) != 0);
}
if ((*ecode++ == OP_WORD_BOUNDARY)?
cur_is_word == prev_is_word : cur_is_word != prev_is_word)
return 0;
}
break;
case OP_ANY:
if (((md->nltype != 0)? ((eptr) < md->end_subject && pcre_is_newline((eptr), md->nltype, md->end_subject, &(md->nllen), utf8)) : ((eptr) <= md->end_subject - md->nllen && (eptr)[0] == md->nl[0] && (md->nllen == 1 || (eptr)[1] == md->nl[1]) ) )) return 0;
case OP_ALLANY:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
eptr++;
if (utf8) while (eptr < md->end_subject && (*eptr & 0xc0) == 0x80) eptr++;
ecode++;
break;
case OP_ANYBYTE:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
eptr++;
ecode++;
break;
case OP_NOT_DIGIT:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (
c < 256 &&
(md->ctypes[c] & 0x04) != 0
)
return 0;
ecode++;
break;
case OP_DIGIT:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (
c >= 256 ||
(md->ctypes[c] & 0x04) == 0
)
return 0;
ecode++;
break;
case OP_NOT_WHITESPACE:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (
c < 256 &&
(md->ctypes[c] & 0x01) != 0
)
return 0;
ecode++;
break;
case OP_WHITESPACE:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (
c >= 256 ||
(md->ctypes[c] & 0x01) == 0
)
return 0;
ecode++;
break;
case OP_NOT_WORDCHAR:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (
c < 256 &&
(md->ctypes[c] & 0x10) != 0
)
return 0;
ecode++;
break;
case OP_WORDCHAR:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (
c >= 256 ||
(md->ctypes[c] & 0x10) == 0
)
return 0;
ecode++;
break;
case OP_ANYNL:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
switch(c)
{
default: return 0;
case 0x000d:
if (eptr < md->end_subject && *eptr == 0x0a) eptr++;
break;
case 0x000a:
break;
case 0x000b:
case 0x000c:
case 0x0085:
case 0x2028:
case 0x2029:
if (md->bsr_anycrlf) return 0;
break;
}
ecode++;
break;
case OP_NOT_HSPACE:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
switch(c)
{
default: break;
case 0x09:
case 0x20:
case 0xa0:
case 0x1680:
case 0x180e:
case 0x2000:
case 0x2001:
case 0x2002:
case 0x2003:
case 0x2004:
case 0x2005:
case 0x2006:
case 0x2007:
case 0x2008:
case 0x2009:
case 0x200A:
case 0x202f:
case 0x205f:
case 0x3000:
return 0;
}
ecode++;
break;
case OP_HSPACE:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
switch(c)
{
default: return 0;
case 0x09:
case 0x20:
case 0xa0:
case 0x1680:
case 0x180e:
case 0x2000:
case 0x2001:
case 0x2002:
case 0x2003:
case 0x2004:
case 0x2005:
case 0x2006:
case 0x2007:
case 0x2008:
case 0x2009:
case 0x200A:
case 0x202f:
case 0x205f:
case 0x3000:
break;
}
ecode++;
break;
case OP_NOT_VSPACE:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
switch(c)
{
default: break;
case 0x0a:
case 0x0b:
case 0x0c:
case 0x0d:
case 0x85:
case 0x2028:
case 0x2029:
return 0;
}
ecode++;
break;
case OP_VSPACE:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
switch(c)
{
default: return 0;
case 0x0a:
case 0x0b:
case 0x0c:
case 0x0d:
case 0x85:
case 0x2028:
case 0x2029:
break;
}
ecode++;
break;
case OP_REF:
case OP_REFI:
caseless = op == OP_REFI;
offset = (((ecode)[1] << 8) | (ecode)[(1)+1]) << 1;
ecode += 3;
if (offset >= offset_top || md->offset_vector[offset] < 0)
length = (md->jscript_compat)? 0 : -1;
else
length = md->offset_vector[offset+1] - md->offset_vector[offset];
switch (*ecode)
{
case OP_CRSTAR:
case OP_CRMINSTAR:
case OP_CRPLUS:
case OP_CRMINPLUS:
case OP_CRQUERY:
case OP_CRMINQUERY:
c = *ecode++ - OP_CRSTAR;
minimize = (c & 1) != 0;
min = pcre_rep_min[c];
max = pcre_rep_max[c];
if (max == 0) max = INT_MAX;
break;
case OP_CRRANGE:
case OP_CRMINRANGE:
minimize = (*ecode == OP_CRMINRANGE);
min = (((ecode)[1] << 8) | (ecode)[(1)+1]);
max = (((ecode)[3] << 8) | (ecode)[(3)+1]);
if (max == 0) max = INT_MAX;
ecode += 5;
break;
default:
if ((length = match_ref(offset, eptr, length, md, caseless)) < 0)
{
if (md->partial != 0 && eptr >= md->end_subject && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
eptr += length;
continue;
}
if (length == 0) continue;
for (i = 1; i <= min; i++)
{
int slength;
if ((slength = match_ref(offset, eptr, length, md, caseless)) < 0)
{
if (md->partial != 0 && eptr >= md->end_subject && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
eptr += slength;
}
if (min == max) continue;
if (minimize)
{
for (i = min;; i++)
{
int slength;
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if ((slength = match_ref(offset, eptr, length, md, caseless)) < 0)
{
if (md->partial != 0 && eptr >= md->end_subject && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
eptr += slength;
}
}
else
{
pp = eptr;
for (i = min; i < max; i++)
{
int slength;
if ((slength = match_ref(offset, eptr, length, md, caseless)) < 0)
{
if (md->partial != 0 && eptr >= md->end_subject && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
eptr += slength;
}
while (eptr >= pp)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
eptr -= length;
}
return 0;
}
case OP_NCLASS:
case OP_CLASS:
{
data = ecode + 1;
ecode += 33;
switch (*ecode)
{
case OP_CRSTAR:
case OP_CRMINSTAR:
case OP_CRPLUS:
case OP_CRMINPLUS:
case OP_CRQUERY:
case OP_CRMINQUERY:
c = *ecode++ - OP_CRSTAR;
minimize = (c & 1) != 0;
min = pcre_rep_min[c];
max = pcre_rep_max[c];
if (max == 0) max = INT_MAX;
break;
case OP_CRRANGE:
case OP_CRMINRANGE:
minimize = (*ecode == OP_CRMINRANGE);
min = (((ecode)[1] << 8) | (ecode)[(1)+1]);
max = (((ecode)[3] << 8) | (ecode)[(3)+1]);
if (max == 0) max = INT_MAX;
ecode += 5;
break;
default:
min = max = 1;
break;
}
if (utf8)
{
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (c > 255)
{
if (op == OP_CLASS) return 0;
}
else
{
if ((data[c/8] & (1 << (c&7))) == 0) return 0;
}
}
}
else
{
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++;
if ((data[c/8] & (1 << (c&7))) == 0) return 0;
}
}
if (min == max) continue;
if (minimize)
{
if (utf8)
{
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (c > 255)
{
if (op == OP_CLASS) return 0;
}
else
{
if ((data[c/8] & (1 << (c&7))) == 0) return 0;
}
}
}
else
{
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++;
if ((data[c/8] & (1 << (c&7))) == 0) return 0;
}
}
}
else
{
pp = eptr;
if (utf8)
{
for (i = min; i < max; i++)
{
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
if (c > 255)
{
if (op == OP_CLASS) break;
}
else
{
if ((data[c/8] & (1 << (c&7))) == 0) break;
}
eptr += len;
}
for (;;)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (eptr-- == pp) break;
while((*eptr & 0xc0) == 0x80) eptr--;
}
}
else
{
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr;
if ((data[c/8] & (1 << (c&7))) == 0) break;
eptr++;
}
while (eptr >= pp)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
eptr--;
}
}
return 0;
}
}
case OP_XCLASS:
{
data = ecode + 1 + 2;
ecode += (((ecode)[1] << 8) | (ecode)[(1)+1]);
switch (*ecode)
{
case OP_CRSTAR:
case OP_CRMINSTAR:
case OP_CRPLUS:
case OP_CRMINPLUS:
case OP_CRQUERY:
case OP_CRMINQUERY:
c = *ecode++ - OP_CRSTAR;
minimize = (c & 1) != 0;
min = pcre_rep_min[c];
max = pcre_rep_max[c];
if (max == 0) max = INT_MAX;
break;
case OP_CRRANGE:
case OP_CRMINRANGE:
minimize = (*ecode == OP_CRMINRANGE);
min = (((ecode)[1] << 8) | (ecode)[(1)+1]);
max = (((ecode)[3] << 8) | (ecode)[(3)+1]);
if (max == 0) max = INT_MAX;
ecode += 5;
break;
default:
min = max = 1;
break;
}
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (!pcre_xclass(c, data)) return 0;
}
if (min == max) continue;
if (minimize)
{
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (!pcre_xclass(c, data)) return 0;
}
}
else
{
pp = eptr;
for (i = min; i < max; i++)
{
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
if (!pcre_xclass(c, data)) break;
eptr += len;
}
for(;;)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (eptr-- == pp) break;
if (utf8) while((*eptr & 0xc0) == 0x80) eptr--;
}
return 0;
}
}
case OP_CHAR:
if (utf8)
{
length = 1;
ecode++;
c = *ecode; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (ecode[1] & 0x3f); length++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((ecode[1] & 0x3f) << 6) | (ecode[2] & 0x3f); length += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((ecode[1] & 0x3f) << 12) | ((ecode[2] & 0x3f) << 6) | (ecode[3] & 0x3f); length += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((ecode[1] & 0x3f) << 18) | ((ecode[2] & 0x3f) << 12) | ((ecode[3] & 0x3f) << 6) | (ecode[4] & 0x3f); length += 4; } else { c = ((c & 0x01) << 30) | ((ecode[1] & 0x3f) << 24) | ((ecode[2] & 0x3f) << 18) | ((ecode[3] & 0x3f) << 12) | ((ecode[4] & 0x3f) << 6) | (ecode[5] & 0x3f); length += 5; } };;
if (length > md->end_subject - eptr)
{
if (md->partial != 0 && eptr >= md->end_subject && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
while (length-- > 0) if (*ecode++ != *eptr++) return 0;
}
else
{
if (md->end_subject - eptr < 1)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (ecode[1] != *eptr++) return 0;
ecode += 2;
}
break;
case OP_CHARI:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (utf8)
{
length = 1;
ecode++;
c = *ecode; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (ecode[1] & 0x3f); length++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((ecode[1] & 0x3f) << 6) | (ecode[2] & 0x3f); length += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((ecode[1] & 0x3f) << 12) | ((ecode[2] & 0x3f) << 6) | (ecode[3] & 0x3f); length += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((ecode[1] & 0x3f) << 18) | ((ecode[2] & 0x3f) << 12) | ((ecode[3] & 0x3f) << 6) | (ecode[4] & 0x3f); length += 4; } else { c = ((c & 0x01) << 30) | ((ecode[1] & 0x3f) << 24) | ((ecode[2] & 0x3f) << 18) | ((ecode[3] & 0x3f) << 12) | ((ecode[4] & 0x3f) << 6) | (ecode[5] & 0x3f); length += 5; } };;
if (c < 128)
{
if (md->lcc[*ecode++] != md->lcc[*eptr++]) return 0;
}
else
{
unsigned int dc;
dc = *eptr++; if (dc >= 0xc0) { if ((dc & 0x20) == 0) dc = ((dc & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((dc & 0x10) == 0) { dc = ((dc & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((dc & 0x08) == 0) { dc = ((dc & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((dc & 0x04) == 0) { dc = ((dc & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { dc = ((dc & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
ecode += length;
if (c != dc)
{
return 0;
}
}
}
else
{
if (md->lcc[ecode[1]] != md->lcc[*eptr++]) return 0;
ecode += 2;
}
break;
case OP_EXACT:
case OP_EXACTI:
min = max = (((ecode)[1] << 8) | (ecode)[(1)+1]);
ecode += 3;
goto REPEATCHAR;
case OP_POSUPTO:
case OP_POSUPTOI:
possessive = 1;
case OP_UPTO:
case OP_UPTOI:
case OP_MINUPTO:
case OP_MINUPTOI:
min = 0;
max = (((ecode)[1] << 8) | (ecode)[(1)+1]);
minimize = *ecode == OP_MINUPTO || *ecode == OP_MINUPTOI;
ecode += 3;
goto REPEATCHAR;
case OP_POSSTAR:
case OP_POSSTARI:
possessive = 1;
min = 0;
max = INT_MAX;
ecode++;
goto REPEATCHAR;
case OP_POSPLUS:
case OP_POSPLUSI:
possessive = 1;
min = 1;
max = INT_MAX;
ecode++;
goto REPEATCHAR;
case OP_POSQUERY:
case OP_POSQUERYI:
possessive = 1;
min = 0;
max = 1;
ecode++;
goto REPEATCHAR;
case OP_STAR:
case OP_STARI:
case OP_MINSTAR:
case OP_MINSTARI:
case OP_PLUS:
case OP_PLUSI:
case OP_MINPLUS:
case OP_MINPLUSI:
case OP_QUERY:
case OP_QUERYI:
case OP_MINQUERY:
case OP_MINQUERYI:
c = *ecode++ - ((op < OP_STARI)? OP_STAR : OP_STARI);
minimize = (c & 1) != 0;
min = pcre_rep_min[c];
max = pcre_rep_max[c];
if (max == 0) max = INT_MAX;
REPEATCHAR:
if (utf8)
{
length = 1;
charptr = ecode;
c = *ecode; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (ecode[1] & 0x3f); length++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((ecode[1] & 0x3f) << 6) | (ecode[2] & 0x3f); length += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((ecode[1] & 0x3f) << 12) | ((ecode[2] & 0x3f) << 6) | (ecode[3] & 0x3f); length += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((ecode[1] & 0x3f) << 18) | ((ecode[2] & 0x3f) << 12) | ((ecode[3] & 0x3f) << 6) | (ecode[4] & 0x3f); length += 4; } else { c = ((c & 0x01) << 30) | ((ecode[1] & 0x3f) << 24) | ((ecode[2] & 0x3f) << 18) | ((ecode[3] & 0x3f) << 12) | ((ecode[4] & 0x3f) << 6) | (ecode[5] & 0x3f); length += 5; } };;
ecode += length;
if (length > 1)
{
for (i = 1; i <= min; i++)
{
if (eptr <= md->end_subject - length &&
memcmp(eptr, charptr, length) == 0) eptr += length;
else
{
if (md->partial != 0 && eptr >= md->end_subject && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
}
if (min == max) continue;
if (minimize)
{
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr <= md->end_subject - length &&
memcmp(eptr, charptr, length) == 0) eptr += length;
else
{
if (md->partial != 0 && eptr >= md->end_subject && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
}
}
else
{
pp = eptr;
for (i = min; i < max; i++)
{
if (eptr <= md->end_subject - length &&
memcmp(eptr, charptr, length) == 0) eptr += length;
else
{
if (md->partial != 0 && eptr >= md->end_subject && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
}
if (possessive) continue;
for(;;)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (eptr == pp) { return 0; }
eptr -= length;
}
}
}
}
else
c = *ecode++;
;
if (op >= OP_STARI)
{
c = md->lcc[c];
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (c != md->lcc[*eptr++]) return 0;
}
if (min == max) continue;
if (minimize)
{
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (c != md->lcc[*eptr++]) return 0;
}
}
else
{
pp = eptr;
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if (c != md->lcc[*eptr]) break;
eptr++;
}
if (possessive) continue;
while (eptr >= pp)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
eptr--;
if (rrc != 0) return rrc;
}
return 0;
}
}
else
{
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (c != *eptr++) return 0;
}
if (min == max) continue;
if (minimize)
{
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (c != *eptr++) return 0;
}
}
else
{
pp = eptr;
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if (c != *eptr) break;
eptr++;
}
if (possessive) continue;
while (eptr >= pp)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
eptr--;
if (rrc != 0) return rrc;
}
return 0;
}
}
case OP_NOT:
case OP_NOTI:
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
ecode++;
c = *eptr++; if (utf8 && c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (op == OP_NOTI)
{
if (c < 256)
c = md->lcc[c];
if (md->lcc[*ecode++] == c) return 0;
}
else
{
if (*ecode++ == c) return 0;
}
break;
case OP_NOTEXACT:
case OP_NOTEXACTI:
min = max = (((ecode)[1] << 8) | (ecode)[(1)+1]);
ecode += 3;
goto REPEATNOTCHAR;
case OP_NOTUPTO:
case OP_NOTUPTOI:
case OP_NOTMINUPTO:
case OP_NOTMINUPTOI:
min = 0;
max = (((ecode)[1] << 8) | (ecode)[(1)+1]);
minimize = *ecode == OP_NOTMINUPTO || *ecode == OP_NOTMINUPTOI;
ecode += 3;
goto REPEATNOTCHAR;
case OP_NOTPOSSTAR:
case OP_NOTPOSSTARI:
possessive = 1;
min = 0;
max = INT_MAX;
ecode++;
goto REPEATNOTCHAR;
case OP_NOTPOSPLUS:
case OP_NOTPOSPLUSI:
possessive = 1;
min = 1;
max = INT_MAX;
ecode++;
goto REPEATNOTCHAR;
case OP_NOTPOSQUERY:
case OP_NOTPOSQUERYI:
possessive = 1;
min = 0;
max = 1;
ecode++;
goto REPEATNOTCHAR;
case OP_NOTPOSUPTO:
case OP_NOTPOSUPTOI:
possessive = 1;
min = 0;
max = (((ecode)[1] << 8) | (ecode)[(1)+1]);
ecode += 3;
goto REPEATNOTCHAR;
case OP_NOTSTAR:
case OP_NOTSTARI:
case OP_NOTMINSTAR:
case OP_NOTMINSTARI:
case OP_NOTPLUS:
case OP_NOTPLUSI:
case OP_NOTMINPLUS:
case OP_NOTMINPLUSI:
case OP_NOTQUERY:
case OP_NOTQUERYI:
case OP_NOTMINQUERY:
case OP_NOTMINQUERYI:
c = *ecode++ - ((op >= OP_NOTSTARI)? OP_NOTSTARI: OP_NOTSTAR);
minimize = (c & 1) != 0;
min = pcre_rep_min[c];
max = pcre_rep_max[c];
if (max == 0) max = INT_MAX;
REPEATNOTCHAR:
c = *ecode++;
;
if (op >= OP_NOTSTARI)
{
c = md->lcc[c];
if (utf8)
{
unsigned int d;
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
d = *eptr++; if (d >= 0xc0) { if ((d & 0x20) == 0) d = ((d & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((d & 0x10) == 0) { d = ((d & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((d & 0x08) == 0) { d = ((d & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((d & 0x04) == 0) { d = ((d & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { d = ((d & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (d < 256) d = md->lcc[d];
if (c == d) return 0;
}
}
else
{
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (c == md->lcc[*eptr++]) return 0;
}
}
if (min == max) continue;
if (minimize)
{
if (utf8)
{
unsigned int d;
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
d = *eptr++; if (d >= 0xc0) { if ((d & 0x20) == 0) d = ((d & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((d & 0x10) == 0) { d = ((d & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((d & 0x08) == 0) { d = ((d & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((d & 0x04) == 0) { d = ((d & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { d = ((d & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (d < 256) d = md->lcc[d];
if (c == d) return 0;
}
}
else
{
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (c == md->lcc[*eptr++]) return 0;
}
}
}
else
{
pp = eptr;
if (utf8)
{
unsigned int d;
for (i = min; i < max; i++)
{
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
d = *eptr; if (d >= 0xc0) { if ((d & 0x20) == 0) { d = ((d & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((d & 0x10) == 0) { d = ((d & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((d & 0x08) == 0) { d = ((d & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((d & 0x04) == 0) { d = ((d & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { d = ((d & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
if (d < 256) d = md->lcc[d];
if (c == d) break;
eptr += len;
}
if (possessive) continue;
for(;;)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (eptr-- == pp) break;
while((*eptr & 0xc0) == 0x80) eptr--;
}
}
else
{
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if (c == md->lcc[*eptr]) break;
eptr++;
}
if (possessive) continue;
while (eptr >= pp)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
eptr--;
}
}
return 0;
}
}
else
{
if (utf8)
{
unsigned int d;
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
d = *eptr++; if (d >= 0xc0) { if ((d & 0x20) == 0) d = ((d & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((d & 0x10) == 0) { d = ((d & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((d & 0x08) == 0) { d = ((d & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((d & 0x04) == 0) { d = ((d & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { d = ((d & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (c == d) return 0;
}
}
else
{
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (c == *eptr++) return 0;
}
}
if (min == max) continue;
if (minimize)
{
if (utf8)
{
unsigned int d;
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
d = *eptr++; if (d >= 0xc0) { if ((d & 0x20) == 0) d = ((d & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((d & 0x10) == 0) { d = ((d & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((d & 0x08) == 0) { d = ((d & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((d & 0x04) == 0) { d = ((d & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { d = ((d & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (c == d) return 0;
}
}
else
{
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (c == *eptr++) return 0;
}
}
}
else
{
pp = eptr;
if (utf8)
{
unsigned int d;
for (i = min; i < max; i++)
{
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
d = *eptr; if (d >= 0xc0) { if ((d & 0x20) == 0) { d = ((d & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((d & 0x10) == 0) { d = ((d & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((d & 0x08) == 0) { d = ((d & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((d & 0x04) == 0) { d = ((d & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { d = ((d & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
if (c == d) break;
eptr += len;
}
if (possessive) continue;
for(;;)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (eptr-- == pp) break;
while((*eptr & 0xc0) == 0x80) eptr--;
}
}
else
{
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if (c == *eptr) break;
eptr++;
}
if (possessive) continue;
while (eptr >= pp)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
eptr--;
}
}
return 0;
}
}
case OP_TYPEEXACT:
min = max = (((ecode)[1] << 8) | (ecode)[(1)+1]);
minimize = 1;
ecode += 3;
goto REPEATTYPE;
case OP_TYPEUPTO:
case OP_TYPEMINUPTO:
min = 0;
max = (((ecode)[1] << 8) | (ecode)[(1)+1]);
minimize = *ecode == OP_TYPEMINUPTO;
ecode += 3;
goto REPEATTYPE;
case OP_TYPEPOSSTAR:
possessive = 1;
min = 0;
max = INT_MAX;
ecode++;
goto REPEATTYPE;
case OP_TYPEPOSPLUS:
possessive = 1;
min = 1;
max = INT_MAX;
ecode++;
goto REPEATTYPE;
case OP_TYPEPOSQUERY:
possessive = 1;
min = 0;
max = 1;
ecode++;
goto REPEATTYPE;
case OP_TYPEPOSUPTO:
possessive = 1;
min = 0;
max = (((ecode)[1] << 8) | (ecode)[(1)+1]);
ecode += 3;
goto REPEATTYPE;
case OP_TYPESTAR:
case OP_TYPEMINSTAR:
case OP_TYPEPLUS:
case OP_TYPEMINPLUS:
case OP_TYPEQUERY:
case OP_TYPEMINQUERY:
c = *ecode++ - OP_TYPESTAR;
minimize = (c & 1) != 0;
min = pcre_rep_min[c];
max = pcre_rep_max[c];
if (max == 0) max = INT_MAX;
REPEATTYPE:
ctype = *ecode++;
if (min > 0)
{
if (utf8) switch(ctype)
{
case OP_ANY:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (((md->nltype != 0)? ((eptr) < md->end_subject && pcre_is_newline((eptr), md->nltype, md->end_subject, &(md->nllen), utf8)) : ((eptr) <= md->end_subject - md->nllen && (eptr)[0] == md->nl[0] && (md->nllen == 1 || (eptr)[1] == md->nl[1]) ) )) return 0;
eptr++;
while (eptr < md->end_subject && (*eptr & 0xc0) == 0x80) eptr++;
}
break;
case OP_ALLANY:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
eptr++;
while (eptr < md->end_subject && (*eptr & 0xc0) == 0x80) eptr++;
}
break;
case OP_ANYBYTE:
if (eptr > md->end_subject - min) return 0;
eptr += min;
break;
case OP_ANYNL:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
switch(c)
{
default: return 0;
case 0x000d:
if (eptr < md->end_subject && *eptr == 0x0a) eptr++;
break;
case 0x000a:
break;
case 0x000b:
case 0x000c:
case 0x0085:
case 0x2028:
case 0x2029:
if (md->bsr_anycrlf) return 0;
break;
}
}
break;
case OP_NOT_HSPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
switch(c)
{
default: break;
case 0x09:
case 0x20:
case 0xa0:
case 0x1680:
case 0x180e:
case 0x2000:
case 0x2001:
case 0x2002:
case 0x2003:
case 0x2004:
case 0x2005:
case 0x2006:
case 0x2007:
case 0x2008:
case 0x2009:
case 0x200A:
case 0x202f:
case 0x205f:
case 0x3000:
return 0;
}
}
break;
case OP_HSPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
switch(c)
{
default: return 0;
case 0x09:
case 0x20:
case 0xa0:
case 0x1680:
case 0x180e:
case 0x2000:
case 0x2001:
case 0x2002:
case 0x2003:
case 0x2004:
case 0x2005:
case 0x2006:
case 0x2007:
case 0x2008:
case 0x2009:
case 0x200A:
case 0x202f:
case 0x205f:
case 0x3000:
break;
}
}
break;
case OP_NOT_VSPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
switch(c)
{
default: break;
case 0x0a:
case 0x0b:
case 0x0c:
case 0x0d:
case 0x85:
case 0x2028:
case 0x2029:
return 0;
}
}
break;
case OP_VSPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
switch(c)
{
default: return 0;
case 0x0a:
case 0x0b:
case 0x0c:
case 0x0d:
case 0x85:
case 0x2028:
case 0x2029:
break;
}
}
break;
case OP_NOT_DIGIT:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
c = *eptr++; if (c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
if (c < 128 && (md->ctypes[c] & 0x04) != 0)
return 0;
}
break;
case OP_DIGIT:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (*eptr >= 128 || (md->ctypes[*eptr++] & 0x04) == 0)
return 0;
}
break;
case OP_NOT_WHITESPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (*eptr < 128 && (md->ctypes[*eptr] & 0x01) != 0)
return 0;
while (++eptr < md->end_subject && (*eptr & 0xc0) == 0x80);
}
break;
case OP_WHITESPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (*eptr >= 128 || (md->ctypes[*eptr++] & 0x01) == 0)
return 0;
}
break;
case OP_NOT_WORDCHAR:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (*eptr < 128 && (md->ctypes[*eptr] & 0x10) != 0)
return 0;
while (++eptr < md->end_subject && (*eptr & 0xc0) == 0x80);
}
break;
case OP_WORDCHAR:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (*eptr >= 128 || (md->ctypes[*eptr++] & 0x10) == 0)
return 0;
}
break;
default:
return (-14);
}
else
switch(ctype)
{
case OP_ANY:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (((md->nltype != 0)? ((eptr) < md->end_subject && pcre_is_newline((eptr), md->nltype, md->end_subject, &(md->nllen), utf8)) : ((eptr) <= md->end_subject - md->nllen && (eptr)[0] == md->nl[0] && (md->nllen == 1 || (eptr)[1] == md->nl[1]) ) )) return 0;
eptr++;
}
break;
case OP_ALLANY:
if (eptr > md->end_subject - min)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
eptr += min;
break;
case OP_ANYBYTE:
if (eptr > md->end_subject - min)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
eptr += min;
break;
case OP_ANYNL:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
switch(*eptr++)
{
default: return 0;
case 0x000d:
if (eptr < md->end_subject && *eptr == 0x0a) eptr++;
break;
case 0x000a:
break;
case 0x000b:
case 0x000c:
case 0x0085:
if (md->bsr_anycrlf) return 0;
break;
}
}
break;
case OP_NOT_HSPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
switch(*eptr++)
{
default: break;
case 0x09:
case 0x20:
case 0xa0:
return 0;
}
}
break;
case OP_HSPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
switch(*eptr++)
{
default: return 0;
case 0x09:
case 0x20:
case 0xa0:
break;
}
}
break;
case OP_NOT_VSPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
switch(*eptr++)
{
default: break;
case 0x0a:
case 0x0b:
case 0x0c:
case 0x0d:
case 0x85:
return 0;
}
}
break;
case OP_VSPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
switch(*eptr++)
{
default: return 0;
case 0x0a:
case 0x0b:
case 0x0c:
case 0x0d:
case 0x85:
break;
}
}
break;
case OP_NOT_DIGIT:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if ((md->ctypes[*eptr++] & 0x04) != 0) return 0;
}
break;
case OP_DIGIT:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if ((md->ctypes[*eptr++] & 0x04) == 0) return 0;
}
break;
case OP_NOT_WHITESPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if ((md->ctypes[*eptr++] & 0x01) != 0) return 0;
}
break;
case OP_WHITESPACE:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if ((md->ctypes[*eptr++] & 0x01) == 0) return 0;
}
break;
case OP_NOT_WORDCHAR:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if ((md->ctypes[*eptr++] & 0x10) != 0)
return 0;
}
break;
case OP_WORDCHAR:
for (i = 1; i <= min; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if ((md->ctypes[*eptr++] & 0x10) == 0)
return 0;
}
break;
default:
return (-14);
}
}
if (min == max) continue;
if (minimize)
{
if (utf8)
{
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (ctype == OP_ANY && ((md->nltype != 0)? ((eptr) < md->end_subject && pcre_is_newline((eptr), md->nltype, md->end_subject, &(md->nllen), utf8)) : ((eptr) <= md->end_subject - md->nllen && (eptr)[0] == md->nl[0] && (md->nllen == 1 || (eptr)[1] == md->nl[1]) ) ))
return 0;
c = *eptr++; if (c >= 0xc0) { if ((c & 0x20) == 0) c = ((c & 0x1f) << 6) | (*eptr++ & 0x3f); else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((*eptr & 0x3f) << 6) | (eptr[1] & 0x3f); eptr += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((*eptr & 0x3f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); eptr += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((*eptr & 0x3f) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); eptr += 4; } else { c = ((c & 0x01) << 30) | ((*eptr & 0x3f) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); eptr += 5; } };;
switch(ctype)
{
case OP_ANY:
case OP_ALLANY:
case OP_ANYBYTE:
break;
case OP_ANYNL:
switch(c)
{
default: return 0;
case 0x000d:
if (eptr < md->end_subject && *eptr == 0x0a) eptr++;
break;
case 0x000a:
break;
case 0x000b:
case 0x000c:
case 0x0085:
case 0x2028:
case 0x2029:
if (md->bsr_anycrlf) return 0;
break;
}
break;
case OP_NOT_HSPACE:
switch(c)
{
default: break;
case 0x09:
case 0x20:
case 0xa0:
case 0x1680:
case 0x180e:
case 0x2000:
case 0x2001:
case 0x2002:
case 0x2003:
case 0x2004:
case 0x2005:
case 0x2006:
case 0x2007:
case 0x2008:
case 0x2009:
case 0x200A:
case 0x202f:
case 0x205f:
case 0x3000:
return 0;
}
break;
case OP_HSPACE:
switch(c)
{
default: return 0;
case 0x09:
case 0x20:
case 0xa0:
case 0x1680:
case 0x180e:
case 0x2000:
case 0x2001:
case 0x2002:
case 0x2003:
case 0x2004:
case 0x2005:
case 0x2006:
case 0x2007:
case 0x2008:
case 0x2009:
case 0x200A:
case 0x202f:
case 0x205f:
case 0x3000:
break;
}
break;
case OP_NOT_VSPACE:
switch(c)
{
default: break;
case 0x0a:
case 0x0b:
case 0x0c:
case 0x0d:
case 0x85:
case 0x2028:
case 0x2029:
return 0;
}
break;
case OP_VSPACE:
switch(c)
{
default: return 0;
case 0x0a:
case 0x0b:
case 0x0c:
case 0x0d:
case 0x85:
case 0x2028:
case 0x2029:
break;
}
break;
case OP_NOT_DIGIT:
if (c < 256 && (md->ctypes[c] & 0x04) != 0)
return 0;
break;
case OP_DIGIT:
if (c >= 256 || (md->ctypes[c] & 0x04) == 0)
return 0;
break;
case OP_NOT_WHITESPACE:
if (c < 256 && (md->ctypes[c] & 0x01) != 0)
return 0;
break;
case OP_WHITESPACE:
if (c >= 256 || (md->ctypes[c] & 0x01) == 0)
return 0;
break;
case OP_NOT_WORDCHAR:
if (c < 256 && (md->ctypes[c] & 0x10) != 0)
return 0;
break;
case OP_WORDCHAR:
if (c >= 256 || (md->ctypes[c] & 0x10) == 0)
return 0;
break;
default:
return (-14);
}
}
}
else
{
for (i = min;; i++)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (i >= max) return 0;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
return 0;
}
if (ctype == OP_ANY && ((md->nltype != 0)? ((eptr) < md->end_subject && pcre_is_newline((eptr), md->nltype, md->end_subject, &(md->nllen), utf8)) : ((eptr) <= md->end_subject - md->nllen && (eptr)[0] == md->nl[0] && (md->nllen == 1 || (eptr)[1] == md->nl[1]) ) ))
return 0;
c = *eptr++;
switch(ctype)
{
case OP_ANY:
case OP_ALLANY:
case OP_ANYBYTE:
break;
case OP_ANYNL:
switch(c)
{
default: return 0;
case 0x000d:
if (eptr < md->end_subject && *eptr == 0x0a) eptr++;
break;
case 0x000a:
break;
case 0x000b:
case 0x000c:
case 0x0085:
if (md->bsr_anycrlf) return 0;
break;
}
break;
case OP_NOT_HSPACE:
switch(c)
{
default: break;
case 0x09:
case 0x20:
case 0xa0:
return 0;
}
break;
case OP_HSPACE:
switch(c)
{
default: return 0;
case 0x09:
case 0x20:
case 0xa0:
break;
}
break;
case OP_NOT_VSPACE:
switch(c)
{
default: break;
case 0x0a:
case 0x0b:
case 0x0c:
case 0x0d:
case 0x85:
return 0;
}
break;
case OP_VSPACE:
switch(c)
{
default: return 0;
case 0x0a:
case 0x0b:
case 0x0c:
case 0x0d:
case 0x85:
break;
}
break;
case OP_NOT_DIGIT:
if ((md->ctypes[c] & 0x04) != 0) return 0;
break;
case OP_DIGIT:
if ((md->ctypes[c] & 0x04) == 0) return 0;
break;
case OP_NOT_WHITESPACE:
if ((md->ctypes[c] & 0x01) != 0) return 0;
break;
case OP_WHITESPACE:
if ((md->ctypes[c] & 0x01) == 0) return 0;
break;
case OP_NOT_WORDCHAR:
if ((md->ctypes[c] & 0x10) != 0) return 0;
break;
case OP_WORDCHAR:
if ((md->ctypes[c] & 0x10) == 0) return 0;
break;
default:
return (-14);
}
}
}
}
else
{
pp = eptr;
if (utf8)
{
switch(ctype)
{
case OP_ANY:
if (max < INT_MAX)
{
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if (((md->nltype != 0)? ((eptr) < md->end_subject && pcre_is_newline((eptr), md->nltype, md->end_subject, &(md->nllen), utf8)) : ((eptr) <= md->end_subject - md->nllen && (eptr)[0] == md->nl[0] && (md->nllen == 1 || (eptr)[1] == md->nl[1]) ) )) break;
eptr++;
while (eptr < md->end_subject && (*eptr & 0xc0) == 0x80) eptr++;
}
}
else
{
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if (((md->nltype != 0)? ((eptr) < md->end_subject && pcre_is_newline((eptr), md->nltype, md->end_subject, &(md->nllen), utf8)) : ((eptr) <= md->end_subject - md->nllen && (eptr)[0] == md->nl[0] && (md->nllen == 1 || (eptr)[1] == md->nl[1]) ) )) break;
eptr++;
while (eptr < md->end_subject && (*eptr & 0xc0) == 0x80) eptr++;
}
}
break;
case OP_ALLANY:
if (max < INT_MAX)
{
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
eptr++;
while (eptr < md->end_subject && (*eptr & 0xc0) == 0x80) eptr++;
}
}
else
{
eptr = md->end_subject;
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
}
break;
case OP_ANYBYTE:
c = max - min;
if (c > (unsigned int)(md->end_subject - eptr))
{
eptr = md->end_subject;
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
}
else eptr += c;
break;
case OP_ANYNL:
for (i = min; i < max; i++)
{
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
if (c == 0x000d)
{
if (++eptr >= md->end_subject) break;
if (*eptr == 0x000a) eptr++;
}
else
{
if (c != 0x000a &&
(md->bsr_anycrlf ||
(c != 0x000b && c != 0x000c &&
c != 0x0085 && c != 0x2028 && c != 0x2029)))
break;
eptr += len;
}
}
break;
case OP_NOT_HSPACE:
case OP_HSPACE:
for (i = min; i < max; i++)
{
BOOL gotspace;
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
switch(c)
{
default: gotspace = 0; break;
case 0x09:
case 0x20:
case 0xa0:
case 0x1680:
case 0x180e:
case 0x2000:
case 0x2001:
case 0x2002:
case 0x2003:
case 0x2004:
case 0x2005:
case 0x2006:
case 0x2007:
case 0x2008:
case 0x2009:
case 0x200A:
case 0x202f:
case 0x205f:
case 0x3000:
gotspace = 1;
break;
}
if (gotspace == (ctype == OP_NOT_HSPACE)) break;
eptr += len;
}
break;
case OP_NOT_VSPACE:
case OP_VSPACE:
for (i = min; i < max; i++)
{
BOOL gotspace;
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
switch(c)
{
default: gotspace = 0; break;
case 0x0a:
case 0x0b:
case 0x0c:
case 0x0d:
case 0x85:
case 0x2028:
case 0x2029:
gotspace = 1;
break;
}
if (gotspace == (ctype == OP_NOT_VSPACE)) break;
eptr += len;
}
break;
case OP_NOT_DIGIT:
for (i = min; i < max; i++)
{
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
if (c < 256 && (md->ctypes[c] & 0x04) != 0) break;
eptr+= len;
}
break;
case OP_DIGIT:
for (i = min; i < max; i++)
{
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
if (c >= 256 ||(md->ctypes[c] & 0x04) == 0) break;
eptr+= len;
}
break;
case OP_NOT_WHITESPACE:
for (i = min; i < max; i++)
{
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
if (c < 256 && (md->ctypes[c] & 0x01) != 0) break;
eptr+= len;
}
break;
case OP_WHITESPACE:
for (i = min; i < max; i++)
{
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
if (c >= 256 ||(md->ctypes[c] & 0x01) == 0) break;
eptr+= len;
}
break;
case OP_NOT_WORDCHAR:
for (i = min; i < max; i++)
{
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
if (c < 256 && (md->ctypes[c] & 0x10) != 0) break;
eptr+= len;
}
break;
case OP_WORDCHAR:
for (i = min; i < max; i++)
{
int len = 1;
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr; if (c >= 0xc0) { if ((c & 0x20) == 0) { c = ((c & 0x1f) << 6) | (eptr[1] & 0x3f); len++; } else if ((c & 0x10) == 0) { c = ((c & 0x0f) << 12) | ((eptr[1] & 0x3f) << 6) | (eptr[2] & 0x3f); len += 2; } else if ((c & 0x08) == 0) { c = ((c & 0x07) << 18) | ((eptr[1] & 0x3f) << 12) | ((eptr[2] & 0x3f) << 6) | (eptr[3] & 0x3f); len += 3; } else if ((c & 0x04) == 0) { c = ((c & 0x03) << 24) | ((eptr[1] & 0x3f) << 18) | ((eptr[2] & 0x3f) << 12) | ((eptr[3] & 0x3f) << 6) | (eptr[4] & 0x3f); len += 4; } else { c = ((c & 0x01) << 30) | ((eptr[1] & 0x3f) << 24) | ((eptr[2] & 0x3f) << 18) | ((eptr[3] & 0x3f) << 12) | ((eptr[4] & 0x3f) << 6) | (eptr[5] & 0x3f); len += 5; } };;
if (c >= 256 || (md->ctypes[c] & 0x10) == 0) break;
eptr+= len;
}
break;
default:
return (-14);
}
if (possessive) continue;
for(;;)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
if (eptr-- == pp) break;
while((*eptr & 0xc0) == 0x80) eptr--;
if (ctype == OP_ANYNL && eptr > pp && *eptr == '\n' &&
eptr[-1] == '\r') eptr--;
}
}
else
{
switch(ctype)
{
case OP_ANY:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if (((md->nltype != 0)? ((eptr) < md->end_subject && pcre_is_newline((eptr), md->nltype, md->end_subject, &(md->nllen), utf8)) : ((eptr) <= md->end_subject - md->nllen && (eptr)[0] == md->nl[0] && (md->nllen == 1 || (eptr)[1] == md->nl[1]) ) )) break;
eptr++;
}
break;
case OP_ALLANY:
case OP_ANYBYTE:
c = max - min;
if (c > (unsigned int)(md->end_subject - eptr))
{
eptr = md->end_subject;
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
}
else eptr += c;
break;
case OP_ANYNL:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr;
if (c == 0x000d)
{
if (++eptr >= md->end_subject) break;
if (*eptr == 0x000a) eptr++;
}
else
{
if (c != 0x000a &&
(md->bsr_anycrlf ||
(c != 0x000b && c != 0x000c && c != 0x0085)))
break;
eptr++;
}
}
break;
case OP_NOT_HSPACE:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr;
if (c == 0x09 || c == 0x20 || c == 0xa0) break;
eptr++;
}
break;
case OP_HSPACE:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr;
if (c != 0x09 && c != 0x20 && c != 0xa0) break;
eptr++;
}
break;
case OP_NOT_VSPACE:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr;
if (c == 0x0a || c == 0x0b || c == 0x0c || c == 0x0d || c == 0x85)
break;
eptr++;
}
break;
case OP_VSPACE:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
c = *eptr;
if (c != 0x0a && c != 0x0b && c != 0x0c && c != 0x0d && c != 0x85)
break;
eptr++;
}
break;
case OP_NOT_DIGIT:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if ((md->ctypes[*eptr] & 0x04) != 0) break;
eptr++;
}
break;
case OP_DIGIT:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if ((md->ctypes[*eptr] & 0x04) == 0) break;
eptr++;
}
break;
case OP_NOT_WHITESPACE:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if ((md->ctypes[*eptr] & 0x01) != 0) break;
eptr++;
}
break;
case OP_WHITESPACE:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if ((md->ctypes[*eptr] & 0x01) == 0) break;
eptr++;
}
break;
case OP_NOT_WORDCHAR:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if ((md->ctypes[*eptr] & 0x10) != 0) break;
eptr++;
}
break;
case OP_WORDCHAR:
for (i = min; i < max; i++)
{
if (eptr >= md->end_subject)
{
if (md->partial != 0 && eptr > md->start_used_ptr) { md->hitend = 1; if (md->partial > 1) return (-12); };
break;
}
if ((md->ctypes[*eptr] & 0x10) == 0) break;
eptr++;
}
break;
default:
return (-14);
}
if (possessive) continue;
while (eptr >= pp)
{
rrc = match_2(eptr,ecode,mstart,offset_top,md,eptrb,rdepth+1);
if (rrc != 0) return rrc;
eptr--;
if (ctype == OP_ANYNL && eptr > pp && *eptr == '\n' &&
eptr[-1] == '\r') eptr--;
}
}
return 0;
}
default:
;
return (-5);
}
}
}
