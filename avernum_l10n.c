// Avernum: Escape From the Pit - Japanese text rendering hook (prototype)
//
// Built as a proxy dsound.dll (DirectSoundCreate is passed through to the system dsound.dll).
// On load it replaces the game's "draw text in rect" routine (VA 0x493e80) with
// a UTF-8 aware version. ASCII runs are still drawn with the game's own bitmap
// font; CJK characters are rasterised with GDI into extra textures and drawn
// through the game's own blit routine so clipping/colour/scaling match.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <GL/gl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

#ifndef GL_UNPACK_ROW_LENGTH
#define GL_UNPACK_ROW_LENGTH 0x0CF2
#endif
#ifndef GL_TEXTURE_RECTANGLE
#define GL_TEXTURE_RECTANGLE 0x84F5
#endif
#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

// ---------------------------------------------------------------- addresses
static BYTE *g_base;
#define VA(x) ((void *)(g_base + ((DWORD)(x) - 0x400000)))

// Every address the DLL uses is located at start-up with the byte patterns in
// resolve_addresses() (tools/gen_patterns.py makes them), so that other builds of the
// game (other stores) can work too. The values below are those of the Steam build;
// there each pattern is checked at that exact place first. They are kept as
// unrelocated VAs (0x4xxxxx); VA() adds the load base.
enum
{
    I_DRAW_TEXT, I_DRAW_ASCII, I_BLIT, I_OFFSET_RECT, I_PEN_X, I_PEN_Y, I_CUR_FONT, I_LINE_ACC,
    I_RECT_OFF_X, I_RECT_OFF_Y, I_ORIGIN_A, I_ORIGIN_B, I_COLOR_R, I_COLOR_G, I_COLOR_B, I_CHARMAP,
    I_FONT_TEX, I_BOUND_TEX_CACHE, I_FONT0, I_SPRINTF, I_NAMED_PUSH, I_NAMED_CALL, I_FMT_S_SPACE_S,
    I_TOKCLASS, I_TOK_DIGIT, I_TOK_OTHER, I_TOK_LETTER, I_COUNT
};
static const char *const kAddrName[I_COUNT] = {
    "draw_text", "draw_ascii", "blit", "offset_rect", "pen_x", "pen_y", "cur_font", "line_acc",
    "rect_off_x", "rect_off_y", "origin_a", "origin_b", "color_r", "color_g", "color_b", "charmap",
    "font_tex", "bound_tex_cache", "font0", "sprintf", "named_push", "named_call", "fmt_s_space_s",
    "tok_class", "tok_digit", "tok_other", "tok_letter"};
static const DWORD kSteamVa[I_COUNT] = {
    0x493e80, 0x496500, 0x406a90, 0x498060, 0x6a9b94, 0x6a9b98, 0x6a9b90, 0x6a9980,
    0x6a9984, 0x6a9b88, 0x6a90a8, 0x6a90ac, 0x5fffa4, 0x5fffa8, 0x5fffac, 0x5ed020,
    0x6a9da0, 0x5ec09c, 0x5ec0c8, 0x4ceeb5, 0x47bcfc, 0x47bd02, 0x5d2aa0,
    0x46ed1a, 0x46ed22, 0x46ed29, 0x46ed4a};
static DWORD g_va[I_COUNT]; // found addresses (0 = not found)

#define A_DRAW_TEXT_RECT g_va[I_DRAW_TEXT] /* replaced */
#define A_DRAW_ASCII g_va[I_DRAW_ASCII]    /* cdecl (char*, r, g, b), pen at globals */
#define A_BLIT g_va[I_BLIT]                /* edi = texture obj, cdecl 7 args */
#define A_OFFSET_RECT g_va[I_OFFSET_RECT]  /* eax = rect*, cdecl (a, b) */
#define A_PEN_X g_va[I_PEN_X]
#define A_PEN_Y g_va[I_PEN_Y]
#define A_CUR_FONT g_va[I_CUR_FONT]
#define A_LINE_ACC g_va[I_LINE_ACC]
#define A_RECT_OFF_X g_va[I_RECT_OFF_X]
#define A_RECT_OFF_Y g_va[I_RECT_OFF_Y]
#define A_ORIGIN_A g_va[I_ORIGIN_A]
#define A_ORIGIN_B g_va[I_ORIGIN_B]
#define A_COLOR_R g_va[I_COLOR_R]
#define A_COLOR_G g_va[I_COLOR_G]
#define A_COLOR_B g_va[I_COLOR_B]
#define A_CHARMAP g_va[I_CHARMAP]
#define A_FONT_TEX g_va[I_FONT_TEX]
#define A_BOUND_TEX_CACHE g_va[I_BOUND_TEX_CACHE]
#define A_FONT0 g_va[I_FONT0] /* five fonts, FONT_STRIDE apart */
#define FONT_STRIDE 0x310

#define TEXOBJ_SIZE 0x170
#define TEXOBJ_GLID 0x2c
#define TEXOBJ_PIXELS 0x134
#define TEXOBJ_W 0x13c
#define TEXOBJ_H 0x140
#define TEXOBJ_TARGET 0x144

static const BYTE kExpectedPrologue[] = {0x55, 0x8B, 0xEC, 0x81, 0xEC, 0x3C, 0x08, 0x00, 0x00};

// ---------------------------------------------------------------- logging
static FILE *g_log;
static void jp_log(const char *fmt, ...)
{
    va_list ap;
    if (!g_log)
        return;
    va_start(ap, fmt);
    vfprintf(g_log, fmt, ap);
    va_end(ap);
    fflush(g_log);
}

// ---------------------------------------------------------------- config
static char g_fontFace[64] = "Meiryo";
static int g_fontCharset = SHIFTJIS_CHARSET;
static int g_fontWeight = FW_BOLD;
static float g_alphaGamma = 0.7f; // <1 = darker/thicker strokes
static int g_sizeAdjust = 0;   // px added to CJK em size
static int g_yAdjust = 0;      // px added to CJK vertical placement
static int g_cjkSpacing = 0;   // extra px between CJK glyphs
#define ENC_EUCJP 1
#define ENC_EUCKR 2
#define ENC_MACROMAN 3
#define ENC_DEVA 4 // one byte per Devanagari code point (see deva_cp)
static int g_eucjp = ENC_EUCKR; // text encoding of game files: ENC_EUCJP, ENC_EUCKR, ENC_MACROMAN, ENC_DEVA, 0 = UTF-8
static int g_indic = 0;         // [text] indic=1: Devanagari syllables are drawn whole by GDI (see cluster_indic)
static int g_lineExtra = 0;     // [font] line_extra: px added to the line advance of wrapped text
static int g_markRows = 0;      // [font] mark_rows: % of the cell kept above and below it for marks (0 = by script)
static int g_markDyLower = 0;   // [font] mark_dy_lower: px added to the height of accents over small letters
static int g_markDyUpper = -3;  // [font] mark_dy_upper: the same over capitals
static int g_markDot = 0;       // [font] mark_dot: size of an umlaut dot in px (0 = by font size)
#define MARK_ROW(bh) ((bh) >= 17 ? 2 : 1) // top row of the synthesized umlaut dots in the glyph cell
static int g_markDx = 0;        // [font] mark_dx: px added to the horizontal position of accents
static int g_wrapSpace = 1;     // 1 = break lines only at spaces (Korean, Latin); 0 = between CJK characters (Japanese)
static int g_wrapFrench = 0;    // [text] wrap=french: spaces before ! ? : ; » and after « do not break (French no-break spaces)
static int g_fitFont = 0;       // [text] fit_font: 1 = wrapped text taller than its box drops to a smaller font
static int g_particles = 1;     // 1 = resolve Korean particle markers {A/B} after the preceding word
static int g_lineGap = 1;      // min px between the CJK em box and the next line

#include "arabic_shape.h"
static int g_rtl;                // [text] rtl=1: Arabic, right to left (see shape_arabic)
static int g_rtlNow;             // the text being drawn has Arabic in it (else it keeps the game's left alignment)
static int g_baseline = 88;      // [font] baseline: GDI baseline, in % of the em from the top of the cell
static int g_rtlJoinOverlap = 0; // [font] join_overlap: px a joining glyph overlaps its left neighbour
// initial and medial forms (and tatweel) connect to the glyph drawn on their left
static int joins_left_form(DWORD cp)
{
    int i;
    if (cp == 0x0640)
        return 1;
    if (cp < 0xFE70 || cp > 0xFEFC)
        return 0;
    for (i = 0; i < (int)(sizeof kArabicForms / sizeof kArabicForms[0]); i++)
        if ((kArabicForms[i][3] && kArabicForms[i][3] == cp) || (kArabicForms[i][4] && kArabicForms[i][4] == cp))
            return 1;
    return 0;
}

static void load_config(const char *dir)
{
    char ini[MAX_PATH], enc[16];
    _snprintf(ini, sizeof ini, "%s\\avernum_l10n.ini", dir);
    GetPrivateProfileStringA("text", "encoding", "euckr", enc, sizeof enc, ini);
    g_eucjp = !_stricmp(enc, "eucjp") ? ENC_EUCJP : (!_stricmp(enc, "utf8") || !_stricmp(enc, "utf-8")) ? 0
            : !_stricmp(enc, "macroman") ? ENC_MACROMAN : !_stricmp(enc, "deva1") ? ENC_DEVA : ENC_EUCKR;
    g_indic = GetPrivateProfileIntA("text", "indic", g_eucjp == ENC_DEVA, ini);
    g_lineExtra = GetPrivateProfileIntA("font", "line_extra", 0, ini);
    g_markRows = GetPrivateProfileIntA("font", "mark_rows", 0, ini);
    GetPrivateProfileStringA("text", "wrap", (g_eucjp == ENC_EUCJP || !g_eucjp) ? "cjk" : "space", enc, sizeof enc, ini);
    g_wrapSpace = _stricmp(enc, "cjk") != 0;
    g_wrapFrench = !_stricmp(enc, "french");
    g_particles = GetPrivateProfileIntA("text", "particles", g_eucjp == ENC_EUCKR, ini);
    g_fitFont = GetPrivateProfileIntA("text", "fit_font", 0, ini);
    g_rtl = GetPrivateProfileIntA("text", "rtl", 0, ini);
    g_rtlJoinOverlap = GetPrivateProfileIntA("font", "join_overlap", 0, ini);
    g_baseline = GetPrivateProfileIntA("font", "baseline", 88, ini);
    if (g_eucjp == ENC_EUCKR)
        lstrcpynA(g_fontFace, "Malgun Gothic", sizeof g_fontFace);
    if (g_eucjp == ENC_MACROMAN)
        lstrcpynA(g_fontFace, "Palatino Linotype", sizeof g_fontFace); // the game's own font is a Palatino
    if (g_eucjp == ENC_DEVA)
        lstrcpynA(g_fontFace, "Nirmala UI", sizeof g_fontFace);
    g_markDyLower = GetPrivateProfileIntA("font", "mark_dy_lower", g_markDyLower, ini);
    g_markDyUpper = GetPrivateProfileIntA("font", "mark_dy_upper", g_markDyUpper, ini);
    g_markDx = GetPrivateProfileIntA("font", "mark_dx", g_markDx, ini);
    g_markDot = GetPrivateProfileIntA("font", "mark_dot", g_markDot, ini);
    GetPrivateProfileStringA("font", "face", g_fontFace, g_fontFace, sizeof g_fontFace, ini);
    // GDI charset of the font (134 = GB2312 for Simplified Chinese, 136 = Big5 for Traditional)
    g_fontCharset = GetPrivateProfileIntA("font", "charset", (g_eucjp == ENC_MACROMAN || g_eucjp == ENC_DEVA) ? DEFAULT_CHARSET : SHIFTJIS_CHARSET, ini);
    g_fontWeight = GetPrivateProfileIntA("font", "weight", g_fontWeight, ini);
    g_sizeAdjust = GetPrivateProfileIntA("font", "size_adjust", g_sizeAdjust, ini);
    g_yAdjust = GetPrivateProfileIntA("font", "y_adjust", g_yAdjust, ini);
    g_cjkSpacing = GetPrivateProfileIntA("font", "spacing", g_cjkSpacing, ini);
    g_lineGap = GetPrivateProfileIntA("font", "line_gap", g_lineGap, ini);
    {
        char buf[32];
        GetPrivateProfileStringA("font", "alpha_gamma", "0.7", buf, sizeof buf, ini);
        g_alphaGamma = (float)atof(buf);
        if (g_alphaGamma <= 0.05f)
            g_alphaGamma = 1.0f;
    }
}

// ---------------------------------------------------------------- game font helpers
static short fs(const BYTE *font, int off) { return *(const short *)(font + off); }
static int font_index(const BYTE *font)
{
    int i = (int)((DWORD)font - (DWORD)VA(A_FONT0)) / FONT_STRIDE;
    return (i < 0 || i > 4) ? 0 : i;
}
static int glyph_of(unsigned char c) { return ((short *)VA(A_CHARMAP))[c]; }
static int box_h(const BYTE *font) { return fs(font, 8) - fs(font, 4); }

// Width of an ASCII run, mirroring the game's own position routine (0x496790).
static int ascii_width(const BYTE *font, const unsigned char *s, int n)
{
    int pos = 0, i;
    for (i = 0; i < n; i++)
    {
        int g = glyph_of(s[i]);
        if (i > 0)
        {
            int gp = glyph_of(s[i - 1]);
            short kc = fs(font, 0xc + g * 8 + 6), kp = fs(font, 0xc + gp * 8 + 4);
            if (kc > 0 && kp > 0)
                pos -= kp;
            else
                pos += fs(font, 0xa);
        }
        pos += fs(font, 0xc + g * 8 + 2) - fs(font, 0xc + g * 8 + 0);
    }
    return pos;
}

// ---------------------------------------------------------------- CJK glyph cache
typedef struct
{
    DWORD key; // (fontIdx << 24) | codepoint, 0 = empty
    unsigned char page;
    short x, y, w, h, adv;
    signed char ox;  // px of the bitmap left of the pen position (marks that hang left)
    signed char top; // rows of the bitmap above the cell (marks above the letters)
} CGlyph;

#define CACHE_SIZE 16384
#define MAX_PAGES 32
static CGlyph g_cache[CACHE_SIZE];
static BYTE *g_pages[MAX_PAGES]; // cloned texture objects
static int g_pageCount;
static int g_texW, g_texH;
static GLenum g_target;
static int g_curX, g_curY, g_shelfH = 32;
static HDC g_dc;
static HBITMAP g_dib;
static DWORD *g_dibBits;
#define DIB_W 128
#define DIB_H 64
static HFONT g_hfont[5];
static BYTE g_alphaLut[256];
static int g_emTop[5];

static BYTE *new_page(void)
{
    BYTE *fontObj = *(BYTE **)VA(A_FONT_TEX);
    BYTE *clone;
    GLuint id;
    void *zeros;
    if (!fontObj || g_pageCount >= MAX_PAGES)
        return NULL;
    if (g_pageCount == 0)
    {
        g_texW = (int)*(float *)(fontObj + TEXOBJ_W);
        g_texH = (int)*(float *)(fontObj + TEXOBJ_H);
        g_target = *(GLenum *)(fontObj + TEXOBJ_TARGET);
        jp_log("font texobj=%p glid=%u size=%dx%d target=0x%x\n", fontObj,
             *(DWORD *)(fontObj + TEXOBJ_GLID), g_texW, g_texH, g_target);
        if (g_texW < 64 || g_texH < 64 || g_texW > 4096 || g_texH > 4096)
            return NULL;
    }
    clone = (BYTE *)malloc(TEXOBJ_SIZE);
    memcpy(clone, fontObj, TEXOBJ_SIZE);
    *(DWORD *)(clone + TEXOBJ_PIXELS) = 0;

    glGenTextures(1, &id);
    glBindTexture(g_target, id);
    *(DWORD *)VA(A_BOUND_TEX_CACHE) = id;
    glTexParameteri(g_target, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(g_target, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(g_target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(g_target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    zeros = calloc((size_t)g_texW * g_texH, 4);
    glTexImage2D(g_target, 0, GL_RGBA, g_texW, g_texH, 0, GL_RGBA, GL_UNSIGNED_BYTE, zeros);
    free(zeros);
    *(DWORD *)(clone + TEXOBJ_GLID) = id;
    g_pages[g_pageCount++] = clone;
    g_curX = 1;
    g_curY = 1;
    jp_log("new glyph page %d glid=%u\n", g_pageCount - 1, id);
    return clone;
}

static void ensure_gdi(void)
{
    BITMAPINFO bi;
    int i;
    if (g_dc)
        return;
    for (i = 0; i < 256; i++)
        g_alphaLut[i] = (BYTE)(255.0 * pow(i / 255.0, g_alphaGamma) + 0.5);
    g_dc = CreateCompatibleDC(NULL);
    memset(&bi, 0, sizeof bi);
    bi.bmiHeader.biSize = sizeof bi.bmiHeader;
    bi.bmiHeader.biWidth = DIB_W;
    bi.bmiHeader.biHeight = -DIB_H;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    g_dib = CreateDIBSection(g_dc, &bi, DIB_RGB_COLORS, (void **)&g_dibBits, NULL, 0);
    SelectObject(g_dc, g_dib);
    SetTextColor(g_dc, RGB(255, 255, 255));
    SetBkColor(g_dc, RGB(0, 0, 0));
    SetBkMode(g_dc, OPAQUE);
}

static HFONT get_hfont(int fi, const BYTE *font)
{
    if (!g_hfont[fi])
    {
        // Line advance used by my_draw_text for each font slot (code + 1).
        static const int kLineH[5] = {13, 16, 15, 17, 25};
        TEXTMETRICW tm;
        int bh = box_h(font), em = bh, shift;
        // The ASCII cell (box_h) can be taller than the line advance; a CJK glyph
        // fills its em box, so cap it or consecutive lines overlap.
        if (em > kLineH[fi] - g_lineGap)
            em = kLineH[fi] - g_lineGap;
        em += g_sizeAdjust;
        if (em < 8)
            em = 8;
        shift = bh > em ? (bh - em) / 2 : 0; // centre the smaller em box in the cell
        g_hfont[fi] = CreateFontA(-em, 0, 0, 0, g_fontWeight, 0, 0, 0,
                                  g_fontCharset,
                                  OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                                  DEFAULT_PITCH, g_fontFace);
        SelectObject(g_dc, g_hfont[fi]);
        GetTextMetricsW(g_dc, &tm);
        // Place the baseline [font] baseline % of the em below the top of the cell (88: the ideographic em box fills the cell; Arabic sits higher).
        g_emTop[fi] = tm.tmAscent - (int)(em * g_baseline / 100.0 + 0.5) - shift;
        jp_log("font %d: box=%d em=%d ascent=%d descent=%d emTop=%d\n", fi, bh, em, tm.tmAscent, tm.tmDescent, g_emTop[fi]);
    }
    return g_hfont[fi];
}

// ---------------------------------------------------------------- Devanagari syllables
// A syllable (consonants joined by virama, vowel signs, nasal marks) is shaped by GDI as one
// string and cached as one glyph; its unit carries CLUSTER_BASE + index into this table.
#define CLUSTER_BASE 0x200000u
#define MAX_CLUSTERS 8192
#define CLUSTER_LEN 8
static WCHAR g_clusters[MAX_CLUSTERS][CLUSTER_LEN];
static int g_nClusters;
static int g_clusterHash[MAX_CLUSTERS * 2]; // index + 1, 0 = empty

static int is_deva_consonant(DWORD cp) { return (cp >= 0x0915 && cp <= 0x0939) || (cp >= 0x0958 && cp <= 0x095F) || (cp >= 0x0978 && cp <= 0x097F); }
static int is_deva_mark(DWORD cp)
{
    return (cp >= 0x0900 && cp <= 0x0903) || (cp >= 0x093A && cp <= 0x094F && cp != 0x093D) ||
           (cp >= 0x0951 && cp <= 0x0957) || cp == 0x0962 || cp == 0x0963 || cp == 0x200C || cp == 0x200D;
}

static DWORD cluster_id(const WCHAR *w, int n)
{
    DWORD h = 2166136261u;
    int i, k;
    for (i = 0; i < n; i++)
        h = (h ^ w[i]) * 16777619u;
    for (k = h & (MAX_CLUSTERS * 2 - 1);; k = (k + 1) & (MAX_CLUSTERS * 2 - 1))
    {
        int id = g_clusterHash[k] - 1;
        if (id < 0)
            break;
        // w holds exactly n code units (no terminator): compare n of them, then the stored length
        if (!memcmp(g_clusters[id], w, n * sizeof(WCHAR)) && (n == CLUSTER_LEN || g_clusters[id][n] == 0))
            return CLUSTER_BASE + id;
    }
    if (g_nClusters >= MAX_CLUSTERS)
        return w[0]; // table full: draw the first code point only
    memcpy(g_clusters[g_nClusters], w, n * sizeof(WCHAR));
    if (n < CLUSTER_LEN)
        g_clusters[g_nClusters][n] = 0;
    g_clusterHash[k] = g_nClusters + 1;
    return CLUSTER_BASE + g_nClusters++;
}

static CGlyph *get_glyph(const BYTE *font, DWORD cp)
{
    int fi = font_index(font);
    DWORD key = ((DWORD)fi << 24) | cp;
    DWORD h = (cp * 2654435761u ^ (DWORD)fi * 40503u) & (CACHE_SIZE - 1);
    CGlyph *g;
    WCHAR wc[CLUSTER_LEN];
    int wn, bh, adv, x, y, synth, dot = 0, gap = 0, top, bot = 0, ox = 0, bw;
    SIZE sz;
    DWORD *rgba;
    GLint oldRow, oldAlign;

    for (;;)
    {
        g = &g_cache[h];
        if (g->key == key)
            return g;
        if (g->key == 0)
            break;
        h = (h + 1) & (CACHE_SIZE - 1);
    }

    ensure_gdi();
    SelectObject(g_dc, get_hfont(fi, font));
    if (cp >= CLUSTER_BASE)
    {
        const WCHAR *c = g_clusters[cp - CLUSTER_BASE];
        for (wn = 0; wn < CLUSTER_LEN && c[wn]; wn++)
            wc[wn] = c[wn];
    }
    else if (cp >= 0x10000)
    {
        wc[0] = (WCHAR)(0xD800 + ((cp - 0x10000) >> 10));
        wc[1] = (WCHAR)(0xDC00 + ((cp - 0x10000) & 0x3FF));
        wn = 2;
    }
    else
    {
        wc[0] = (WCHAR)cp;
        wn = 1;
    }
    GetTextExtentPoint32W(g_dc, wc, wn, &sz);
    adv = sz.cx;
    // MacRoman umlauts: the font's own diaeresis is 1-2 faint pixels at these sizes, so draw two
    // solid square dots instead (size and gap follow the cell height).
    synth = cp == 0x00A8 && g_eucjp == ENC_MACROMAN;
    if (synth)
    {
        dot = g_markDot > 0 ? g_markDot : (box_h(font) >= 20 ? 3 : 2);
        gap = box_h(font) >= 17 ? 3 : 2;
        adv = dot * 2 + gap;
    }
    if (adv > DIB_W - 2)
        adv = DIB_W - 2;
    bh = box_h(font);
    // Arabic sits higher in the cell than CJK, so hamza and other marks above the letters would be
    // cut off at the top of the cell: keep some rows above it (drawn above the line, see draw_line_ltr).
    top = g_rtl ? bh / 4 + 1 : 0;
    // Devanagari: vowel signs, nasal marks and reph rise above the cell, u/uu/ri signs hang below it,
    // and a few signs reach left of the pen or right of the advance.
    if (g_indic)
    {
        top = bot = (bh * (g_markRows > 0 ? g_markRows : 40) + 99) / 100;
        ox = 2;
    }
    if (g_markRows > 0 && !g_indic)
        top = (bh * g_markRows + 99) / 100;
    if (bh + top + bot > g_shelfH)
        g_shelfH = bh + top + bot > DIB_H ? DIB_H : bh + top + bot;
    if (bh + top + bot > DIB_H)
        top = bot = (DIB_H - bh) / 2;
    bw = adv + (g_indic ? 2 * ox + 1 : 0);
    if (bw > DIB_W)
        bw = DIB_W;

    memset(g_dibBits, 0, DIB_W * DIB_H * 4);
    TextOutW(g_dc, ox, -g_emTop[fi] + g_yAdjust + top, wc, wn);
    GdiFlush();
    bh += top + bot;

    if (g_pageCount == 0 || g_curX + bw + 2 > g_texW)
    {
        g_curX = 1;
        g_curY += g_shelfH;
    }
    if (g_pageCount == 0 || g_curY + g_shelfH > g_texH)
    {
        if (!new_page())
            return NULL;
    }

    rgba = (DWORD *)malloc((size_t)bw * bh * 4 + 4);
    for (y = 0; y < bh; y++)
        for (x = 0; x < bw; x++)
        {
            DWORD p = (y < DIB_H) ? g_dibBits[y * DIB_W + x] : 0;
            DWORD a = ((p & 0xff) + ((p >> 8) & 0xff) + ((p >> 16) & 0xff)) / 3;
            a = g_alphaLut[a];
            rgba[y * bw + x] = (a << 24) | 0x00ffffff;
        }
    if (synth)
        for (y = 0; y < bh; y++)
            for (x = 0; x < bw; x++)
                rgba[y * bw + x] = (y >= MARK_ROW(bh) && y < MARK_ROW(bh) + dot && (x < dot || x >= dot + gap) ? 0xff000000u : 0) | 0x00ffffff;
#ifdef AVL10N_TEST
    {
        int nz = 0, ymin = 99, ymax = -1;
        for (y = 0; y < bh; y++)
            for (x = 0; x < bw; x++)
                if (rgba[y * bw + x] >> 24)
                    nz++, ymin = y < ymin ? y : ymin, ymax = y > ymax ? y : ymax;
        jp_log("glyph U+%04x font %d adv=%d bh=%d nonzero=%d rows %d-%d at %d,%d\n", cp, fi, adv, bh, nz, ymin, ymax, g_curX, g_curY);
    }
#endif
    glBindTexture(g_target, *(DWORD *)(g_pages[g_pageCount - 1] + TEXOBJ_GLID));
    *(DWORD *)VA(A_BOUND_TEX_CACHE) = *(DWORD *)(g_pages[g_pageCount - 1] + TEXOBJ_GLID);
    glGetIntegerv(GL_UNPACK_ROW_LENGTH, &oldRow);
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &oldAlign);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glTexSubImage2D(g_target, 0, g_curX, g_curY, bw, bh, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, oldRow);
    glPixelStorei(GL_UNPACK_ALIGNMENT, oldAlign);
    free(rgba);

    g->key = key;
    g->page = (unsigned char)(g_pageCount - 1);
    g->x = (short)g_curX;
    g->y = (short)g_curY;
    g->w = (short)bw;
    g->h = (short)bh;
    g->ox = (signed char)ox;
    g->top = (signed char)top;
    g->adv = (short)(adv + g_cjkSpacing - (g_rtl && joins_left_form(cp) ? g_rtlJoinOverlap : 0));
    g_curX += bw + 2;
    return g;
}

// ---------------------------------------------------------------- calls into the game
static void call_blit(void *obj, DWORD src1, DWORD src2, DWORD dst1, DWORD dst2)
{
    void *fn = VA(A_BLIT);
    __asm {
        push edi
        mov edi, obj
        push dst2
        push dst1
        push src2
        push src1
        push 0
        push 0
        push 1
        call fn
        add esp, 0x1c
        pop edi
    }
}

static void call_offset_rect(short *rect, DWORD a, DWORD b)
{
    void *fn = VA(A_OFFSET_RECT);
    __asm {
        mov eax, rect
        push b
        push a
        call fn
        add esp, 8
    }
}

typedef void(__cdecl *DrawAsciiFn)(const char *, int, int, int);

// ---------------------------------------------------------------- text units
typedef struct
{
    DWORD cp;     // codepoint (ASCII for single bytes)
    short x;      // x offset from start of the text (for wrapping)
    short w;      // advance
    BYTE ascii;   // 1 = draw with game font
    WORD mark;    // MacRoman: spacing accent drawn over an ASCII letter (\u00a8 for a o u -> ä ö ü), 0 = none
} Unit;

static unsigned char mac_to_ascii(unsigned char c)
{
    switch (c)
    {
    case 0xc4: case 0xd0: return '-';
    case 0xd2: case 0xd3: return '"';
    case 0xd4: case 0xd5: return '\'';
    }
    return c > 0x7f ? ' ' : c;
}

// EUC-JP pair -> Unicode (0 if not a valid pair). Both bytes are >= 0x8E, so
// they never collide with ASCII control characters the game uses ('_', '|', ...).
// EUC-KR (KS X 1001) uses the same byte ranges without the 0x8E half-width kana; code page 949
// decodes those pairs identically.
static DWORD euc_pair(const unsigned char *s)
{
    WCHAR wc = 0;
    unsigned char c = s[0], d = s[1];
    if (g_eucjp == ENC_EUCKR)
    {
        if (!(c >= 0xA1 && c <= 0xFE && d >= 0xA1 && d <= 0xFE))
            return 0;
        if (MultiByteToWideChar(949, MB_ERR_INVALID_CHARS, (const char *)s, 2, &wc, 1) != 1)
            return 0;
        return wc;
    }
    if (!((c >= 0xA1 && c <= 0xFE && d >= 0xA1 && d <= 0xFE) || (c == 0x8E && d >= 0xA1 && d <= 0xDF)))
        return 0;
    if (MultiByteToWideChar(20932, MB_ERR_INVALID_CHARS, (const char *)s, 2, &wc, 1) != 1)
        return 0;
    return wc;
}

// Spacing form of a combining accent (U+0300 block) or 0.
static WORD spacing_mark(WCHAR m)
{
    switch (m)
    {
    case 0x0308: return 0x00A8; // diaeresis
    case 0x0301: return 0x00B4; // acute
    case 0x0300: return 0x0060; // grave
    case 0x0302: return 0x02C6; // circumflex
    case 0x0303: return 0x02DC; // tilde
    case 0x030A: return 0x02DA; // ring
    }
    return 0;
}

// MacRoman byte >= 0x80 -> unit. Accented letters with an ASCII base (ä ö ü Ä Ö Ü é ...) are drawn
// as the game's own letter plus an accent from the GDI font, so they match the surrounding text.
static void macroman_unit(unsigned char c, Unit *u)
{
    WCHAR wc = 0, d[4];
    int k;
    u->mark = 0;
    if (c == 0xc4 || c == 0xd0 || c == 0xd2 || c == 0xd3 || c == 0xd4 || c == 0xd5)
    {
        u->cp = mac_to_ascii(c); // the game's own dash and quote glyphs
        u->ascii = 1;
        return;
    }
    MultiByteToWideChar(10000, 0, (const char *)&c, 1, &wc, 1);
    k = FoldStringW(MAP_COMPOSITE, &wc, 1, d, 4);
#ifdef AVL10N_TEST
    {
        static int nlog;
        if (nlog++ < 20)
            jp_log("macroman %02x -> U+%04x fold k=%d d0=%04x d1=%04x\n", c, wc, k, d[0], k > 1 ? d[1] : 0);
    }
#endif
    if (k == 2 && d[0] < 0x80 && d[0] != 'i' && spacing_mark(d[1]))
    {
        u->cp = d[0];
        u->ascii = 1;
        u->mark = spacing_mark(d[1]);
        return;
    }
    u->cp = wc ? wc : ' ';
    u->ascii = 0;
}

// Merge each Devanagari syllable of u[0..n) into one unit. Returns the new count.
static int cluster_indic(Unit *u, int n)
{
    int i = 0, o = 0;
    while (i < n)
    {
        int j = i + 1;
        if (u[i].cp >= 0x0900 && u[i].cp <= 0x097F && !is_deva_mark(u[i].cp))
            while (j < n && j - i < CLUSTER_LEN)
            {
                DWORD c = u[j].cp, p = u[j - 1].cp;
                if (is_deva_mark(c))
                    j++;
                else if (is_deva_consonant(c) && (p == 0x094D || ((p == 0x200C || p == 0x200D) && j >= 2 && u[j - 2].cp == 0x094D)))
                    j++;
                else
                    break;
            }
        u[o] = u[i];
        if (j - i > 1)
        {
            WCHAR w[CLUSTER_LEN];
            int k;
            for (k = i; k < j; k++)
                w[k - i] = (WCHAR)u[k].cp;
            u[o].cp = cluster_id(w, j - i);
        }
        o++;
        i = j;
    }
    return o;
}

// One-byte Devanagari (encoding=deva1): byte 0x80 + k is U+0900 + k, except slots of code points
// Hindi never uses, which carry punctuation. 0xD0-0xD5 are the same dashes and quotes as in MacRoman,
// so English text left in the game files still shows them.
static const WORD kDevaSlots[][2] = {
    {0x80, 0x200C}, {0x84, 0x200D}, {0xD0, 0x2013}, {0xD1, 0x2014}, {0xD2, 0x201C},
    {0xD3, 0x201D}, {0xD4, 0x2018}, {0xD5, 0x2019}, {0xD6, 0x2026}};
static DWORD deva_cp(unsigned char c)
{
    int i;
    for (i = 0; i < (int)(sizeof kDevaSlots / sizeof kDevaSlots[0]); i++)
        if (kDevaSlots[i][0] == c)
            return kDevaSlots[i][1];
    return 0x0900 + (c - 0x80);
}
static int deva_byte(WCHAR w)
{
    int i;
    if (w < 0x80)
        return w;
    for (i = 0; i < (int)(sizeof kDevaSlots / sizeof kDevaSlots[0]); i++)
        if (kDevaSlots[i][1] == w)
            return kDevaSlots[i][0];
    if (w >= 0x0900 && w <= 0x097F && deva_cp((unsigned char)(0x80 + w - 0x0900)) == w)
        return 0x80 + w - 0x0900;
    return -1;
}

// Decode EUC-JP, EUC-KR, MacRoman or UTF-8 (per config), falling back to the game's MacRoman
// cleanup for bytes that are not part of a valid sequence.
static int decode(const unsigned char *s, Unit *u, int max)
{
    int n = 0;
    while (*s && n < max)
    {
        DWORD cp;
        int len = 0;
        unsigned char c = *s;
        u[n].mark = 0;
        if (c >= 0x80 && g_eucjp == ENC_MACROMAN)
        {
            macroman_unit(c, &u[n]);
            n++;
            s++;
            continue;
        }
        if (c >= 0x80 && g_eucjp == ENC_DEVA)
        {
            u[n].cp = deva_cp(c);
            u[n].ascii = 0;
            n++;
            s++;
            continue;
        }
        if (c < 0x80)
            cp = c, len = 1;
        else if (g_eucjp)
        {
            cp = euc_pair(s);
            if (cp)
            {
                // a decoded pair is shown as it is (KS X 1001 has \u00b7 and other Latin-1 marks)
                u[n].cp = cp;
                u[n].ascii = 0;
                n++;
                s += 2;
                continue;
            }
            cp = mac_to_ascii(c), len = 1;
        }
        else if ((c & 0xE0) == 0xC0 && (s[1] & 0xC0) == 0x80)
            cp = ((c & 0x1F) << 6) | (s[1] & 0x3F), len = 2;
        else if ((c & 0xF0) == 0xE0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80)
            cp = ((c & 0x0F) << 12) | ((s[1] & 0x3F) << 6) | (s[2] & 0x3F), len = 3;
        else if ((c & 0xF8) == 0xF0 && (s[1] & 0xC0) == 0x80 && (s[2] & 0xC0) == 0x80 && (s[3] & 0xC0) == 0x80)
            cp = ((c & 0x07) << 18) | ((s[1] & 0x3F) << 12) | ((s[2] & 0x3F) << 6) | (s[3] & 0x3F), len = 4;
        else
            cp = mac_to_ascii(c), len = 1;
        if (cp >= 0x80 && cp < 0x100 && len == 1)
            cp = mac_to_ascii((unsigned char)cp); // a stray byte (MacRoman text left in English)
        u[n].cp = cp;
        u[n].ascii = cp < 0x80;
        n++;
        s += len;
    }
    return n;
}

static int is_cjk(DWORD cp) { return cp >= 0x2E80; }

// Kinsoku: characters that must not start a line / must not end a line.
static int no_line_start(DWORD cp)
{
    static const WCHAR *s = L"、。，．・：；？！ー―‐～…‥—）〕］｝〉》」』】’”ぁぃぅぇぉっゃゅょゎァィゥェォッャュョヮヵヶ々ゝゞヽヾ!?),.:;";
    const WCHAR *p;
    for (p = s; *p; p++)
        if (*p == cp)
            return 1;
    return 0;
}
static int no_line_end(DWORD cp)
{
    static const WCHAR *s = L"（〔［｛〈《「『【‘“(";
    const WCHAR *p;
    for (p = s; *p; p++)
        if (*p == cp)
            return 1;
    return 0;
}

// Can we break the line before unit i?
static int can_break_before(Unit *u, int i)
{
    DWORD a = u[i - 1].cp, b = u[i].cp;
    if (a == ' ')
    {
        // French: "mot !" and "« mot »" stay together (u[i] is the first unit of the next line)
        if (g_wrapFrench && (b == '!' || b == '?' || b == ':' || b == ';' || b == 0xBB ||
                             (i >= 2 && u[i - 2].cp == 0xAB)))
            return 0;
        return 1;
    }
    if (g_wrapSpace)
        return 0;
    if (!(is_cjk(a) || is_cjk(b)))
        return 0;
    if (no_line_start(b) || no_line_end(a))
        return 0;
    return 1;
}

// ---------------------------------------------------------------- Korean particles
// Text joined at run time ("<name>{이/가} <name>{을/를} 공격했다.") carries particle markers
// {A/B}: A is used after a syllable with a final consonant, B after a vowel. For 으로/로 a
// final ㄹ counts as a vowel. Digits and Latin letters go by their Korean reading.
static int is_hangul(DWORD cp) { return cp >= 0xAC00 && cp <= 0xD7A3; }

// 0 = no final, 1 = final consonant, 2 = final ㄹ, -1 = unknown
static int final_of(DWORD cp)
{
    if (is_hangul(cp))
    {
        int f = (int)((cp - 0xAC00) % 28);
        return f == 0 ? 0 : f == 8 ? 2 : 1;
    }
    if (cp >= '0' && cp <= '9')
    {
        static const signed char d[10] = {1, 2, 0, 1, 0, 0, 1, 2, 2, 0}; // 영 일 이 삼 사 오 육 칠 팔 구
        return d[cp - '0'];
    }
    if (cp >= 'a' && cp <= 'z')
        cp -= 32;
    if (cp >= 'A' && cp <= 'Z')
        return (cp == 'L' || cp == 'R') ? 2 : (cp == 'M' || cp == 'N') ? 1 : 0;
    return -1;
}

static int resolve_particles(Unit *u, int n)
{
    int i, o = 0;
    for (i = 0; i < n; i++)
    {
        if (u[i].cp == '{' && i + 1 < n && u[i + 1].cp == '}')
        {
            i++; // "{}": attach to the name without a particle
            continue;
        }
        if (u[i].cp == '{')
        {
            int slash = -1, end = -1, k;
            for (k = i + 1; k < n && k < i + 12; k++)
            {
                if (u[k].cp == '/' && slash < 0)
                    slash = k;
                else if (u[k].cp == '}')
                {
                    end = k;
                    break;
                }
                else if (u[k].ascii)
                    break;
            }
            if (slash > i + 1 && end > slash + 1)
            {
                int j = o - 1, f = -1, useA;
                while (j >= 0 && (u[j].cp == ')' || u[j].cp == '\'' || u[j].cp == '"' || u[j].cp == ']' ||
                                  u[j].cp == 0x2019 || u[j].cp == 0x201D))
                    j--;
                if (j >= 0)
                    f = final_of(u[j].cp);
                // 으로/로: B is "로" (a single syllable) -> ㄹ behaves like no final
                if (f == 2)
                    f = (end - slash - 1 == 1 && u[slash + 1].cp == 0xB85C) ? 0 : 1;
                if (f < 0)
                {
                    // unknown: write "A(B)"
                    for (k = i + 1; k < slash; k++)
                        u[o++] = u[k];
                    u[o].cp = '(', u[o].ascii = 1, u[o].mark = 0, o++;
                    for (k = slash + 1; k < end; k++)
                        u[o++] = u[k];
                    u[o].cp = ')', u[o].ascii = 1, u[o].mark = 0, o++;
                }
                else
                {
                    useA = f == 1;
                    for (k = useA ? i + 1 : slash + 1; k < (useA ? slash : end); k++)
                        u[o++] = u[k];
                }
                i = end;
                continue;
            }
        }
        u[o++] = u[i];
    }
    return o;
}

// ---------------------------------------------------------------- Arabic (right to left)
// [text] rtl=1: the text files hold Arabic in logical order (UTF-8). At draw time each letter takes its
// contextual form (presentation forms U+FE70-FEFC, drawn one by one with the GDI font), lam + alef
// become one ligature, and every line is wrapped in logical order first, then reordered for display
// (Arabic right to left, runs of Latin letters and digits left to right) and right-aligned.

static const WORD *arabic_forms(DWORD cp)
{
    int i;
    if (cp < 0x0621 || cp > 0x064A)
        return NULL;
    for (i = 0; i < (int)(sizeof kArabicForms / sizeof kArabicForms[0]); i++)
        if (kArabicForms[i][0] == cp)
            return kArabicForms[i];
    return NULL;
}
static int is_harakah(DWORD cp) { return (cp >= 0x064B && cp <= 0x065F) || cp == 0x0670; }
// joins the following letter (dual-joining or tatweel)
static int joins_next(DWORD cp)
{
    const WORD *f = arabic_forms(cp);
    return cp == 0x0640 || (f && f[3]);
}
// can join the preceding letter
static int joins_prev(DWORD cp)
{
    const WORD *f = arabic_forms(cp);
    return cp == 0x0640 || (f && f[2]);
}
static int is_rtl_cp(DWORD cp) { return (cp >= 0x0590 && cp <= 0x08FF) || (cp >= 0xFB1D && cp <= 0xFEFC); }

// Logical Arabic letters -> contextual forms, in place. Harakat are dropped (the per-glyph drawing
// cannot place them). Returns the new count.
static int shape_arabic(Unit *u, int n)
{
    int i, o = 0;
    for (i = 0; i < n; i++)
        if (!is_harakah(u[i].cp))
            u[o++] = u[i];
    n = o;
    o = 0;
    {
        DWORD prev = 0; // logical letter before u[i] (u[o - 1] already holds a shaped form)
        for (i = 0; i < n; i++)
        {
            DWORD c = u[i].cp, next;
            const WORD *f = arabic_forms(c);
            int jp, jn, k;
            if (!f)
            {
                u[o++] = u[i];
                prev = c;
                continue;
            }
            jp = joins_next(prev) && joins_prev(c);
            if (c == 0x0644 && i + 1 < n)
            {
                for (k = 0; k < (int)(sizeof kLamAlef / sizeof kLamAlef[0]); k++)
                    if (kLamAlef[k][0] == u[i + 1].cp)
                        break;
                if (k < (int)(sizeof kLamAlef / sizeof kLamAlef[0]))
                {
                    u[o] = u[i];
                    u[o].cp = jp ? kLamAlef[k][2] : kLamAlef[k][1];
                    u[o].ascii = 0;
                    o++;
                    prev = u[i + 1].cp; // alef: joins nothing after it
                    i++;
                    continue;
                }
            }
            next = i + 1 < n ? u[i + 1].cp : 0; // not yet overwritten (o <= i)
            jn = joins_next(c) && joins_prev(next);
            u[o] = u[i];
            u[o].cp = jp && jn ? f[4] : jp ? f[2] : jn ? f[3] : f[1];
            u[o].ascii = 0;
            o++;
            prev = c;
        }
    }
    return o;
}

static DWORD mirror_cp(DWORD cp)
{
    switch (cp)
    {
    case '(': return ')';
    case ')': return '(';
    case '[': return ']';
    case ']': return '[';
    case '{': return '}';
    case '}': return '{';
    case '<': return '>';
    case '>': return '<';
    case 0xAB: return 0xBB;
    case 0xBB: return 0xAB;
    }
    return cp;
}

// strong left-to-right: Latin letters and digits (digits keep their order inside Arabic text)
static int is_ltr_unit(const Unit *u)
{
    DWORD c = u->cp;
    if (c < 0x80)
        return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
    return !is_rtl_cp(c) && c >= 0xC0 && c < 0x2000;
}

// Visual order of one line with a right-to-left base: runs of left-to-right units (Latin words,
// numbers, and the spaces or punctuation between two of them, as in "Fort Avernum" or "12.5")
// keep their order; everything else is reversed and brackets are mirrored.
static int reorder_line(const Unit *src, int n, Unit *dst)
{
    int i = 0, o = n;
    while (i < n)
    {
        if (is_ltr_unit(&src[i]))
        {
            int j = i + 1, last = i, k;
            while (j < n)
            {
                if (is_ltr_unit(&src[j]))
                    last = j;
                else if (is_rtl_cp(src[j].cp) || src[j].cp == '|')
                    break;
                j++;
            }
            // units i..last stay in order, placed before (to the left of) what came earlier
            o -= last - i + 1;
            for (k = i; k <= last; k++)
                dst[o + k - i] = src[k];
            i = last + 1;
        }
        else
        {
            o--;
            dst[o] = src[i];
            dst[o].cp = mirror_cp(src[i].cp);
            i++;
        }
    }
    return n;
}

static int line_width(const Unit *u, int n)
{
    int i, w = 0;
    for (i = 0; i < n; i++)
        w += u[i].w;
    return w;
}

static void measure(const BYTE *font, Unit *u, int n)
{
    int i, x = 0;
    for (i = 0; i < n; i++)
    {
        u[i].x = (short)x;
        if (u[i].ascii)
        {
            unsigned char c = (unsigned char)u[i].cp;
            u[i].w = (short)ascii_width(font, &c, 1) + fs(font, 0xa);
        }
        else
        {
            CGlyph *g = get_glyph(font, u[i].cp);
            u[i].w = g ? g->adv : 0;
        }
        x += u[i].w;
    }
}

static void draw_line_ltr(const BYTE *font, Unit *u, int n, int x, int y, int r, int g, int b)
{
    DrawAsciiFn drawAscii = (DrawAsciiFn)VA(A_DRAW_ASCII);
    char buf[1024];
    int i = 0;
    int bh = box_h(font);
    while (i < n)
    {
        if (u[i].ascii)
        {
            int k = 0, i0 = i, j;
            while (i < n && u[i].ascii && k < (int)sizeof buf - 1)
                buf[k++] = (char)u[i++].cp;
            buf[k] = 0;
            *(short *)VA(A_PEN_X) = (short)x;
            *(short *)VA(A_PEN_Y) = (short)y;
            drawAscii(buf, r, g, b);
            for (j = 0; j < k; j++) // accents over letters of this run
                if (u[i0 + j].mark)
                {
                    CGlyph *gm = get_glyph(font, u[i0 + j].mark);
                    int gi = glyph_of((unsigned char)buf[j]);
                    int gw = fs(font, 0xc + gi * 8 + 2) - fs(font, 0xc + gi * 8 + 0);
                    int cx = x + ascii_width(font, (unsigned char *)buf, j + 1) - gw + gw / 2;
                    int up = buf[j] >= 'A' && buf[j] <= 'Z';
#ifdef AVL10N_TEST
                    {
                        static int nlog;
                        if (nlog++ < 20)
                            jp_log("mark %04x over '%c' glyph=%p w=%d page=%d cx=%d y=%d\n", u[i0 + j].mark, buf[j], gm, gm ? gm->w : -1, gm ? gm->page : -1, cx, y);
                    }
#endif
                    if (gm)
                    {
                        int mx = cx - gm->w / 2 + g_markDx, my = y + (up ? g_markDyUpper : g_markDyLower);
                        DWORD src1 = ((DWORD)(WORD)gm->x << 16) | (WORD)gm->y;
                        DWORD src2 = ((DWORD)(WORD)(gm->x + gm->w) << 16) | (WORD)(gm->y + bh);
                        DWORD dst1 = ((DWORD)(WORD)mx << 16) | (WORD)my;
                        DWORD dst2 = ((DWORD)(WORD)(mx + gm->w) << 16) | (WORD)(my + bh);
                        *(float *)VA(A_COLOR_R) = r / 31.0f;
                        *(float *)VA(A_COLOR_G) = g / 31.0f;
                        *(float *)VA(A_COLOR_B) = b / 31.0f;
                        call_blit(g_pages[gm->page], src1, src2, dst1, dst2);
                    }
                }
            x += ascii_width(font, (unsigned char *)buf, k) + fs(font, 0xa);
        }
        else
        {
            CGlyph *gl = get_glyph(font, u[i].cp);
            if (gl && u[i].cp != 0x3000)
            {
                int top = gl->top, gx = x - gl->ox; // rows kept above the cell (Arabic, Devanagari), px left of the pen
                DWORD src1 = ((DWORD)(WORD)gl->x << 16) | (WORD)gl->y;
                DWORD src2 = ((DWORD)(WORD)(gl->x + gl->w) << 16) | (WORD)(gl->y + gl->h);
                DWORD dst1 = ((DWORD)(WORD)gx << 16) | (WORD)(y - top);
                DWORD dst2 = ((DWORD)(WORD)(gx + gl->w) << 16) | (WORD)(y - top + gl->h);
                *(float *)VA(A_COLOR_R) = r / 31.0f;
                *(float *)VA(A_COLOR_G) = g / 31.0f;
                *(float *)VA(A_COLOR_B) = b / 31.0f;
                call_blit(g_pages[gl->page], src1, src2, dst1, dst2);
            }
            x += gl ? gl->adv : 0;
            i++;
        }
    }
}

// Draw one line; with rtl the line is reordered for display first.
static void draw_line(const BYTE *font, Unit *u, int n, int x, int y, int r, int g, int b)
{
    static Unit vis[1024];
    if (g_rtlNow && n <= (int)(sizeof vis / sizeof vis[0]))
    {
        reorder_line(u, n, vis);
        u = vis;
    }
    draw_line_ltr(font, u, n, x, y, r, g, b);
}

// ---------------------------------------------------------------- replacement
#define MAX_UNITS 4096
static Unit g_units[MAX_UNITS];

static const BYTE *font_for_code(int c)
{
    return (BYTE *)VA(c == 16 ? A_FONT0 + 3 * FONT_STRIDE : c == 15 ? A_FONT0 + 1 * FONT_STRIDE
                      : c == 14 ? A_FONT0 + 2 * FONT_STRIDE : c == 24 ? A_FONT0 + 4 * FONT_STRIDE : A_FONT0);
}

// Word-wrap u[0..n) into lines of at most maxw px from (x, y). draw = 0 only counts. Returns the line count.
static int wrap_text(const BYTE *font, Unit *u, int n, int maxw, int x, int y, int lh, int draw, int r, int g, int b)
{
    int start = 0, first = 1, lines = 1, i;
    while (start < n)
    {
        int lastBreak = -1, end = n, next = n;
        while (start < n && u[start].cp == ' ' && !first)
            start++;
        first = 0;
        for (i = start; i < n; i++)
        {
            if (u[i].cp == '|')
            {
                end = i;
                next = i + 1;
                break;
            }
            if (i > start && can_break_before(u, i))
                lastBreak = i;
            if (u[i].x + u[i].w - u[start].x > maxw && i > start)
            {
                if (lastBreak > start)
                    end = next = lastBreak;
                else
                    end = next = i; // force break
                break;
            }
        }
        // trim trailing spaces
        {
            int e = end;
            while (e > start && u[e - 1].cp == ' ')
                e--;
            if (e > start)
            {
                // re-measure x relative to line start
                if (draw)
                    draw_line(font, u + start, e - start,
                              g_rtlNow ? x + maxw - line_width(u + start, e - start) : x, y, r, g, b);
            }
        }
        if (next >= n)
            break;
        y += lh;
        lines++;
        if (draw)
            *(short *)VA(A_LINE_ACC) = (short)(*(short *)VA(A_LINE_ACC) + lh);
        start = next;
    }
    return lines;
}

static void __cdecl my_draw_text(int mode, const char *str, int code, int r, int g, int b, DWORD ra, DWORD rb)
{
    short rect[4]; // top, left, bottom, right
    const BYTE *font;
    int lh, n, i;
    Unit *u = g_units;

    mode = (short)mode;
    code = (short)code;
    rect[0] = (short)(ra & 0xffff);
    rect[1] = (short)(ra >> 16);
    rect[2] = (short)(rb & 0xffff);
    rect[3] = (short)(rb >> 16);
    rect[1] = (short)(rect[1] + *(DWORD *)VA(A_RECT_OFF_X));
    rect[3] = (short)(rect[3] + *(DWORD *)VA(A_RECT_OFF_X));
    rect[0] = (short)(rect[0] + *(short *)VA(A_RECT_OFF_Y));
    rect[2] = (short)(rect[2] + *(short *)VA(A_RECT_OFF_Y));
    call_offset_rect(rect, *(DWORD *)VA(A_ORIGIN_A), *(DWORD *)VA(A_ORIGIN_B));

    if (!str || !*str)
        return;

    switch (code)
    {
    case 14: font = (BYTE *)VA(A_FONT0 + 2 * FONT_STRIDE); break;
    case 15: font = (BYTE *)VA(A_FONT0 + 1 * FONT_STRIDE); break;
    case 16: case 18: font = (BYTE *)VA(A_FONT0 + 3 * FONT_STRIDE); code = 16; break;
    case 20: case 22: case 24: font = (BYTE *)VA(A_FONT0 + 4 * FONT_STRIDE); code = 24; break;
    default: font = (BYTE *)VA(A_FONT0); code = 12; break;
    }
    lh = code + 1;
    *(BYTE **)VA(A_CUR_FONT) = (BYTE *)font;
    *(short *)VA(A_LINE_ACC) = (short)lh;

    n = decode((const unsigned char *)str, u, MAX_UNITS);
    if (g_particles)
        n = resolve_particles(u, n);
    if (g_indic)
        n = cluster_indic(u, n);
    g_rtlNow = 0;
    if (g_rtl)
    {
        n = shape_arabic(u, n);
        for (i = 0; i < n && !g_rtlNow; i++)
            g_rtlNow = is_rtl_cp(u[i].cp);
    }
    if (mode == 2)
        for (i = 0; i < n; i++)
            if (u[i].cp == '|')
            {
                mode = 0;
                break;
            }
    measure(font, u, n);

    if (mode == 1)
    {
        int w = n ? u[n - 1].x + u[n - 1].w : 0;
        int x = (rect[1] + rect[3]) / 2 - w / 2 + 2;
        int y = (rect[2] - lh + rect[0]) / 2 + 2;
        draw_line(font, u, n, x, y, r, g, b);
    }
    else if (mode == 2)
    {
        draw_line(font, u, n, rect[1] + 2, rect[0] + 2, r, g, b);
    }
    else if (mode == 0)
    {
        int maxw = rect[3] - rect[1] - 6;
        lh += g_lineExtra; // Devanagari: room for marks above and below the letters
        // German and other longer languages: text that overflows a fixed box (intro slides, help)
        // gets a smaller game font. The box remembers the smallest font it needed, so all its
        // paragraphs (the intro slides draw each one separately) use the same size.
        static DWORD shrunkKey[8];
        static int shrunkCode[8], nshrunk;
        DWORD boxKey = ((DWORD)(WORD)rect[1] << 16) ^ ((DWORD)(WORD)rect[3] << 4) ^ (DWORD)code;
        int slot = -1, s;
        for (s = 0; s < nshrunk; s++)
            if (shrunkKey[s] == boxKey)
                slot = s;
        if (g_fitFont && code >= 14 && rect[2] - rect[0] > lh * 3 &&
            (slot >= 0 || wrap_text(font, u, n, maxw, 0, 0, lh, 0, 0, 0, 0) * lh > rect[2] - rect[0] - 2))
        {
            static const int smaller[] = {16, 15, 14, 12};
            int k, c2 = 12, lh2;
            const BYTE *f2;
            for (k = 0; k < 4; k++)
            {
                c2 = smaller[k];
                if (c2 >= code)
                    continue;
                if (slot >= 0 && c2 > shrunkCode[slot])
                    continue;
                f2 = font_for_code(c2);
                measure(f2, u, n);
                if (wrap_text(f2, u, n, maxw, 0, 0, c2 + 1 + g_lineExtra, 0, 0, 0, 0) * (c2 + 1 + g_lineExtra) <= rect[2] - rect[0] - 2)
                    break;
            }
            if (k == 4)
                c2 = 12;
            if (slot < 0 && nshrunk < 8)
                slot = nshrunk++, shrunkKey[slot] = boxKey, shrunkCode[slot] = c2;
            if (slot >= 0 && c2 < shrunkCode[slot])
                shrunkCode[slot] = c2;
            f2 = font_for_code(c2);
            lh2 = c2 + 1 + g_lineExtra;
            measure(f2, u, n);
            font = f2;
            lh = lh2;
            *(BYTE **)VA(A_CUR_FONT) = (BYTE *)font;
        }
#ifdef AVL10N_TEST
        {
            static int nlog;
            static char last[32];
            if (rect[2] - rect[0] > 60 && strncmp(last, str, 31) && nlog++ < 60 && strncpy(last, str, 31))
                jp_log("wrap code=%d rect %d,%d-%d,%d lines=%d lh=%d %.20s\n", code, rect[1], rect[0], rect[3], rect[2],
                       wrap_text(font, u, n, maxw, 0, 0, lh, 0, 0, 0, 0), lh, str);
        }
#endif
        wrap_text(font, u, n, maxw, rect[1] + 2, rect[0] + 2, lh, 1, r, g, b);
    }
}

__declspec(naked) static void hook_stub(void)
{
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push dword ptr [ebp + 0x1c]
        push dword ptr [ebp + 0x18]
        push dword ptr [ebp + 0x14]
        push dword ptr [ebp + 0x10]
        push dword ptr [ebp + 0x0c]
        push dword ptr [ebp + 0x08]
        push edx
        push ecx
        call my_draw_text
        add esp, 32
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

static void install(void)
{
    BYTE *target;
    DWORD old;
    if (!A_DRAW_TEXT_RECT)
        return;
    target = (BYTE *)VA(A_DRAW_TEXT_RECT);
    if (memcmp(target, kExpectedPrologue, sizeof kExpectedPrologue) != 0)
    {
        jp_log("unexpected code at draw_text_rect; game version mismatch, hook NOT installed\n");
        return;
    }
    VirtualProtect(target, 5, PAGE_EXECUTE_READWRITE, &old);
    target[0] = 0xE9;
    *(DWORD *)(target + 1) = (DWORD)hook_stub - ((DWORD)target + 5);
    VirtualProtect(target, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), target, 5);
    jp_log("hook installed at %p\n", target);
}

// ---------------------------------------------------------------- exe string replacement
//
// avernum_l10n_exe.tsv (UTF-8, tab separated): va, sink, refs, english, translation.
// For every row with a translation we check that the exe really has the English
// string at that address, then rewrite every relocated pointer to it (code
// immediates and data tables, found via the exe's base relocation table) so it
// points at the translated string instead. The exe file itself is untouched.

#define A_SPRINTF g_va[I_SPRINTF]
static const BYTE kSprintfPrologue[] = {0x8B, 0xFF, 0x55, 0x8B, 0xEC};

typedef struct
{
    DWORD oldPtr;
    DWORD newPtr;
} StrMap;
#define STRMAP_SIZE 4096
static StrMap g_strmap[STRMAP_SIZE];
static int g_strmapCount;

static void strmap_put(DWORD oldPtr, DWORD newPtr)
{
    DWORD h = (oldPtr * 2654435761u) & (STRMAP_SIZE - 1);
    while (g_strmap[h].oldPtr && g_strmap[h].oldPtr != oldPtr)
        h = (h + 1) & (STRMAP_SIZE - 1);
    if (!g_strmap[h].oldPtr)
        g_strmapCount++;
    g_strmap[h].oldPtr = oldPtr;
    g_strmap[h].newPtr = newPtr;
}
static DWORD strmap_get(DWORD oldPtr)
{
    DWORD h = (oldPtr * 2654435761u) & (STRMAP_SIZE - 1);
    while (g_strmap[h].oldPtr)
    {
        if (g_strmap[h].oldPtr == oldPtr)
            return g_strmap[h].newPtr;
        h = (h + 1) & (STRMAP_SIZE - 1);
    }
    return 0;
}

// In-place unescape of \n \r \t \\ (as written by the exporter).
static void unescape(char *s)
{
    char *o = s;
    for (; *s; s++)
    {
        if (*s == '\\' && s[1])
        {
            s++;
            *o++ = *s == 'n' ? '\n' : *s == 'r' ? '\r' : *s == 't' ? '\t' : *s;
        }
        else
            *o++ = *s;
    }
    *o = 0;
}

// UTF-8 -> game encoding (EUC-JP or UTF-8). Returns malloc'd string.
static char *to_game_encoding(const char *utf8, int *unmappable)
{
    int wn = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, NULL, 0), i, n;
    WCHAR *w;
    char *out;
    BOOL usedDefault = FALSE;
    *unmappable = 0;
    if (!g_eucjp)
        return _strdup(utf8);
    if (g_eucjp == ENC_DEVA)
    {
        w = (WCHAR *)malloc(wn * sizeof(WCHAR));
        MultiByteToWideChar(CP_UTF8, 0, utf8, -1, w, wn);
        out = (char *)malloc(wn + 1);
        for (i = n = 0; i < wn && w[i]; i++)
        {
            int b = deva_byte(w[i]);
            if (b < 0)
                b = '?', *unmappable = 1;
            out[n++] = (char)b;
        }
        out[n] = 0;
        free(w);
        return out;
    }
    if (g_eucjp == ENC_MACROMAN)
    {
        w = (WCHAR *)malloc(wn * sizeof(WCHAR));
        MultiByteToWideChar(CP_UTF8, 0, utf8, -1, w, wn);
        for (i = 0; i < wn; i++)
            if (w[i] == 0x1E9E) // capital sharp s: not in MacRoman
                w[i] = 0x00DF;
        n = WideCharToMultiByte(10000, 0, w, wn, NULL, 0, NULL, NULL);
        out = (char *)malloc(n + 1);
        WideCharToMultiByte(10000, 0, w, wn, out, n, "?", &usedDefault);
        out[n] = 0;
        *unmappable = usedDefault;
        free(w);
        return out;
    }
    if (g_eucjp == ENC_EUCKR)
    {
        // code page 949, keeping only KS X 1001 pairs (both bytes 0xA1-0xFE)
        unsigned char *q;
        w = (WCHAR *)malloc(wn * sizeof(WCHAR));
        MultiByteToWideChar(CP_UTF8, 0, utf8, -1, w, wn);
        n = WideCharToMultiByte(949, 0, w, wn, NULL, 0, NULL, NULL);
        out = (char *)malloc(n + 1);
        WideCharToMultiByte(949, 0, w, wn, out, n, "?", &usedDefault);
        out[n] = 0;
        free(w);
        for (q = (unsigned char *)out; *q; q++)
            if (*q >= 0x80)
            {
                if (q[1] >= 0xA1 && q[1] <= 0xFE && q[0] >= 0xA1 && q[0] <= 0xFE)
                    q++;
                else
                {
                    *q = '?';
                    if (q[1] >= 0x41)
                        *++q = '?';
                    usedDefault = TRUE;
                }
            }
        *unmappable = usedDefault;
        return out;
    }
    w = (WCHAR *)malloc(wn * sizeof(WCHAR));
    MultiByteToWideChar(CP_UTF8, 0, utf8, -1, w, wn);
    for (i = 0; i < wn; i++) // same normalisation as tools/jpconv.py
        switch (w[i])
        {
        case 0xFF5E: w[i] = 0x301C; break;
        case 0xFF0D: w[i] = 0x2212; break;
        case 0x2225: w[i] = 0x2016; break;
        }
    n = WideCharToMultiByte(20932, 0, w, wn, NULL, 0, NULL, NULL);
    out = (char *)malloc(n + 1);
    WideCharToMultiByte(20932, 0, w, wn, out, n, "?", &usedDefault);
    out[n] = 0;
    *unmappable = usedDefault;
    free(w);
    return out;
}

static int g_needPositional;
static int g_forceScan; // [debug] force_scan=1: search everything as for another build (tests the search)

static int __cdecl my_sprintf(char *buf, const char *fmt, ...)
{
    va_list ap;
    int r;
    va_start(ap, fmt);
    if (strchr(fmt, '$'))
        r = _vsprintf_p(buf, 65536, fmt, ap); // supports %1$s style reordering
    else
        r = vsprintf(buf, fmt, ap);
    va_end(ap);
    return r;
}

static void install_sprintf_hook(void)
{
    BYTE *target;
    DWORD old;
    if (!A_SPRINTF)
    {
        jp_log("sprintf not found; positional formats NOT supported\n");
        return;
    }
    target = (BYTE *)VA(A_SPRINTF);
    if (memcmp(target, kSprintfPrologue, sizeof kSprintfPrologue) != 0)
    {
        jp_log("unexpected code at sprintf; positional formats NOT supported\n");
        return;
    }
    VirtualProtect(target, 5, PAGE_EXECUTE_READWRITE, &old);
    target[0] = 0xE9;
    *(DWORD *)(target + 1) = (DWORD)my_sprintf - ((DWORD)target + 5);
    VirtualProtect(target, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), target, 5);
    {
        char t[64];
        my_sprintf(t, "%2$s-%1$d-%3$s", 7, "b", "c");
        jp_log("sprintf hook installed (positional arguments enabled), self-test \"%s\" (expect b-7-c)\n", t);
    }
}

static int is_positional(const char *s)
{
    for (; *s; s++)
        if (s[0] == '%' && s[1] >= '1' && s[1] <= '9' && s[2] == '$')
            return 1;
    return 0;
}

// Other builds keep the same strings at other addresses. A string is identified by its
// text and by how many relocated pointers refer to it (the "refs" column, counted in
// the Steam build), so short texts that also occur as plain data are not mistaken.
static DWORD *g_relocTargets; // values of all relocated pointers, sorted
static int g_relocCount;

static int cmp_dword(const void *a, const void *b)
{
    DWORD x = *(const DWORD *)a, y = *(const DWORD *)b;
    return x < y ? -1 : x > y;
}

static void build_reloc_targets(void)
{
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)g_base;
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(g_base + dos->e_lfanew);
    IMAGE_DATA_DIRECTORY *rd = &nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    BYTE *rel = g_base + rd->VirtualAddress, *end = rel + rd->Size;
    int cap = rd->Size / 2 + 1;
    g_relocTargets = (DWORD *)malloc(cap * sizeof(DWORD));
    g_relocCount = 0;
    while (g_relocTargets && rd->VirtualAddress && rel < end)
    {
        IMAGE_BASE_RELOCATION *blk = (IMAGE_BASE_RELOCATION *)rel;
        WORD *e = (WORD *)(blk + 1);
        int n = (blk->SizeOfBlock - sizeof *blk) / 2, i;
        if (blk->SizeOfBlock < sizeof *blk)
            break;
        for (i = 0; i < n && g_relocCount < cap; i++)
            if ((e[i] >> 12) == IMAGE_REL_BASED_HIGHLOW)
                g_relocTargets[g_relocCount++] = *(DWORD *)(g_base + blk->VirtualAddress + (e[i] & 0xfff));
        rel += blk->SizeOfBlock;
    }
    if (g_relocTargets)
        qsort(g_relocTargets, g_relocCount, sizeof(DWORD), cmp_dword);
}

static int reloc_refs(DWORD ptr)
{
    int lo = 0, hi = g_relocCount, n = 0;
    while (lo < hi)
    {
        int mid = (lo + hi) / 2;
        if (g_relocTargets[mid] < ptr)
            lo = mid + 1;
        else
            hi = mid;
    }
    while (lo + n < g_relocCount && g_relocTargets[lo + n] == ptr)
        n++;
    return n;
}

// Returns the RVA of a whole NUL-terminated occurrence of s in the data sections with
// exactly `refs` references (refs < 0: any number above zero) that is not in used[].
static DWORD find_string_rva(const char *s, int refs, const DWORD *used, int nUsed)
{
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)g_base;
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(g_base + dos->e_lfanew);
    IMAGE_SECTION_HEADER *sec = IMAGE_FIRST_SECTION(nt);
    size_t len = strlen(s);
    int i, j, r;
    if (!len)
        return 0;
    if (!g_relocTargets)
        build_reloc_targets();
    for (i = 0; i < nt->FileHeader.NumberOfSections; i++)
    {
        BYTE *a, *p, *end;
        if ((sec[i].Characteristics & IMAGE_SCN_CNT_CODE) || !(sec[i].Characteristics & IMAGE_SCN_CNT_INITIALIZED_DATA))
            continue;
        a = g_base + sec[i].VirtualAddress;
        end = a + min(sec[i].Misc.VirtualSize, sec[i].SizeOfRawData);
        for (p = a; p + len < end; p++)
            if (*p == (BYTE)s[0] && (p == a || p[-1] == 0) && p[len] == 0 && memcmp(p, s, len) == 0)
            {
                DWORD rva = (DWORD)(p - g_base);
                r = reloc_refs((DWORD)p);
                for (j = 0; j < nUsed && used[j] != rva; j++)
                    ;
                if (j == nUsed && (refs < 0 ? r > 0 : r == refs))
                    return rva;
                p += len;
            }
    }
    return 0;
}

static void load_exe_strings(const char *dir)
{
    DWORD *used = (DWORD *)calloc(4096, sizeof(DWORD)); // RVAs of strings already taken
    int nUsed = 0, foundBySearch = 0;
    char path[MAX_PATH];
    FILE *f;
    long size;
    char *buf, *line, *next;
    int lineno = 0, ok = 0, skipped = 0, slotSize;
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)g_base;
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(g_base + dos->e_lfanew);
    DWORD imageSize = nt->OptionalHeader.SizeOfImage;

    _snprintf(path, sizeof path, "%s\\avernum_l10n_exe.tsv", dir);
    f = fopen(path, "rb");
    if (!f)
    {
        jp_log("no %s (exe strings stay English)\n", path);
        free(used);
        return;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    buf = (char *)malloc(size + 1);
    fread(buf, 1, size, f);
    buf[size] = 0;
    fclose(f);

    for (line = buf; line && *line; line = next)
    {
        char *col[5] = {0};
        char *p;
        int c = 0, unmappable;
        DWORD va, rva;
        next = strchr(line, '\n');
        if (next)
            *next++ = 0;
        lineno++;
        if ((p = strchr(line, '\r')) != NULL)
            *p = 0;
        if (lineno == 1 && (strncmp(line, "va\t", 3) == 0 || strncmp(line, "\xEF\xBB\xBFva\t", 6) == 0))
            continue;
        col[0] = line;
        for (p = line; *p && c < 4; p++)
            if (*p == '\t')
            {
                *p = 0;
                col[++c] = p + 1;
            }
        if (c < 4 || !col[4][0])
            continue; // untranslated
        unescape(col[3]);
        unescape(col[4]);
        va = strtoul(col[0], NULL, 16);
        rva = va - 0x400000;
        // "slotN": one entry of a table of fixed-size N-byte names in .data (keyboard
        // commands, world map places). The code indexes the table from its start, so the
        // entry is rewritten in place instead of redirecting pointers to it.
        slotSize = strncmp(col[1], "slot", 4) == 0 ? atoi(col[1] + 4) : 0;
        if (g_forceScan || va < 0x400000 || rva >= imageSize || strcmp((char *)g_base + rva, col[3]) != 0)
        {
            // not at the Steam build's address: look for the same text elsewhere
            char *e;
            long refs = strtol(col[2], &e, 10);
            if (slotSize)
                rva = find_string_rva(col[3], (e != col[2] && refs >= 0) ? (int)refs : -1, used, nUsed);
            else
                rva = find_string_rva(col[3], (e != col[2] && refs > 0) ? (int)refs : -1, used, nUsed);
            if (!rva)
            {
                jp_log("exe_tsv line %d: English text not found in this exe (%s), skipped\n", lineno, col[0]);
                skipped++;
                continue;
            }
            if (rva != va - 0x400000)
                foundBySearch++;
        }
        if (nUsed < 4096)
            used[nUsed++] = rva;
        {
            char *jp = to_game_encoding(col[4], &unmappable);
            if (unmappable)
                jp_log("exe_tsv line %d: characters not in the game encoding were replaced with '?'\n", lineno);
            if (strstr(col[1], "float") && strlen(jp) > 39)
                jp_log("exe_tsv line %d: floating text is %u bytes (max 39), it will not be shown\n", lineno, (unsigned)strlen(jp));
            if (slotSize)
            {
                BYTE *slot = g_base + rva;
                DWORD old;
                if ((int)strlen(jp) >= slotSize)
                {
                    jp_log("exe_tsv line %d: %u bytes do not fit the %d-byte table entry, skipped\n", lineno, (unsigned)strlen(jp), slotSize);
                    free(jp);
                    skipped++;
                    continue;
                }
                VirtualProtect(slot, slotSize, PAGE_READWRITE, &old);
                memset(slot, 0, slotSize);
                memcpy(slot, jp, strlen(jp));
                VirtualProtect(slot, slotSize, old, &old);
                free(jp);
                ok++;
                continue;
            }
            if (is_positional(jp))
                g_needPositional = 1;
            strmap_put((DWORD)(g_base + rva), (DWORD)jp);
            ok++;
        }
    }
    free(buf);
    free(used);
    free(g_relocTargets);
    g_relocTargets = NULL;
    if (foundBySearch)
        jp_log("exe strings: %d found at other addresses than in the Steam build\n", foundBySearch);

    // Walk the exe's base relocations and redirect every pointer to a translated string.
    {
        IMAGE_DATA_DIRECTORY *rd = &nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
        BYTE *rel = g_base + rd->VirtualAddress, *end = rel + rd->Size;
        int patched = 0;
        while (rd->VirtualAddress && rel < end)
        {
            IMAGE_BASE_RELOCATION *blk = (IMAGE_BASE_RELOCATION *)rel;
            WORD *e = (WORD *)(blk + 1);
            int n = (blk->SizeOfBlock - sizeof *blk) / 2, i;
            if (blk->SizeOfBlock < sizeof *blk)
                break;
            for (i = 0; i < n; i++)
            {
                if ((e[i] >> 12) == IMAGE_REL_BASED_HIGHLOW)
                {
                    DWORD *site = (DWORD *)(g_base + blk->VirtualAddress + (e[i] & 0xfff));
                    DWORD np = strmap_get(*site);
                    if (np)
                    {
                        DWORD old;
                        VirtualProtect(site, 4, PAGE_EXECUTE_READWRITE, &old);
                        *site = np;
                        VirtualProtect(site, 4, old, &old);
                        patched++;
                    }
                }
            }
            rel += blk->SizeOfBlock;
        }
        FlushInstructionCache(GetCurrentProcess(), NULL, 0);
        jp_log("exe strings: %d translated, %d skipped, %d references patched\n", ok, skipped, patched);
    }
    if (g_needPositional)
        install_sprintf_hook();
}

// ---------------------------------------------------------------- dsound passthrough
typedef HRESULT(WINAPI *DSCreateFn)(const GUID *, void **, void *);
static HMODULE g_realDsound;
static FARPROC real_dsound(const char *name)
{
    if (!g_realDsound)
    {
        char path[MAX_PATH];
        GetSystemDirectoryA(path, MAX_PATH);
        strcat(path, "\\dsound.dll");
        g_realDsound = LoadLibraryA(path);
    }
    return g_realDsound ? GetProcAddress(g_realDsound, name) : NULL;
}
HRESULT WINAPI DirectSoundCreate(const GUID *dev, void **out, void *outer)
{
    DSCreateFn fn = (DSCreateFn)real_dsound("DirectSoundCreate");
    return fn ? fn(dev, out, outer) : E_FAIL;
}

// ---------------------------------------------------------------- script token estimate
// Before tokenizing a script, 0x46ecc0 estimates the token count to size an array of
// (short)(count + 2) * 6 bytes. It counts every byte that is not a digit, letter, '_'
// or blank as its own token -- also inside string literals -- so a Japanese string
// adds 2 per character, and a long dialogue file overflows the short count, the
// allocation fails and the CRT aborts. The real token count does not change (a
// literal is one token), so classify bytes >= 0x80 like letters.
//   0x46ed1a: cmp al,30h / jl 46ed29 / cmp al,39h / jg 46ed29   -> jmp tok_class_stub
#define A_TOKCLASS g_va[I_TOKCLASS]
static const BYTE kTokClassOrig[8] = {0x3C, 0x30, 0x7C, 0x0B, 0x3C, 0x39, 0x7F, 0x07};
static DWORD g_tokDigit, g_tokOther, g_tokLetter; // 0x46ed22, 0x46ed29, 0x46ed4a

__declspec(naked) static void tok_class_stub(void)
{
    __asm {
        test al, al
        js letter
        cmp al, 0x30
        jl other
        cmp al, 0x39
        jg other
        jmp dword ptr [g_tokDigit]
    other:
        jmp dword ptr [g_tokOther]
    letter:
        jmp dword ptr [g_tokLetter]
    }
}

static void install_token_estimate_fix(void)
{
    BYTE *p;
    DWORD old;
    if (!A_TOKCLASS)
        return;
    p = (BYTE *)VA(A_TOKCLASS);
    if (memcmp(p, kTokClassOrig, sizeof kTokClassOrig) != 0)
    {
        jp_log("token estimate fix skipped: unexpected bytes at %06x\n", A_TOKCLASS);
        return;
    }
    g_tokDigit = (DWORD)VA(g_va[I_TOK_DIGIT]);
    g_tokOther = (DWORD)VA(g_va[I_TOK_OTHER]);
    g_tokLetter = (DWORD)VA(g_va[I_TOK_LETTER]);
    VirtualProtect(p, 8, PAGE_EXECUTE_READWRITE, &old);
    p[0] = 0xE9;
    *(DWORD *)(p + 1) = (DWORD)tok_class_stub - (DWORD)(p + 5);
    p[5] = p[6] = p[7] = 0x90;
    VirtualProtect(p, 8, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, 8);
    jp_log("token estimate fix installed\n");
}

// ---------------------------------------------------------------- print_named_str
// The script command print_named_str(who, "text") builds the message with
//   0x47bcfc: push 5d2aa0h ("%s %s") / push eax / call sprintf   (buffer: 264 bytes)
// i.e. "<name> <text>". A Japanese text continues the name directly
// ("<name>が応じない。"), so drop the space when the text starts with a non-ASCII byte.
#define A_NAMED_PUSH g_va[I_NAMED_PUSH]
#define A_NAMED_CALL g_va[I_NAMED_CALL]
#define A_FMT_S_SPACE_S g_va[I_FMT_S_SPACE_S]
// The buffer is [ebp-108h, ebp); its last dword (ebp-4) holds the /GS cookie, so
// stay well inside it.
#define NAMED_BUF 256

static int __cdecl named_sprintf(char *buf, const char *fmt, const char *name, const char *text)
{
    int n;
    (void)fmt;
    if (!name)
        name = "";
    if (!text)
        text = "";
    // Japanese and Chinese (UTF-8) continue the name directly; Korean keeps the space unless the text starts
    // with a particle marker ("{이/가} 응하지 않는다.") or a particle-like piece is wanted.
    n = _snprintf(buf, NAMED_BUF - 1,
                  (text[0] == '{' || ((g_eucjp == ENC_EUCJP || !g_eucjp) && (unsigned char)text[0] >= 0x80)) ? "%s%s" : "%s %s",
                  name, text);
    if (n < 0) // truncated: _snprintf does not terminate
    {
        buf[NAMED_BUF - 1] = 0;
        n = NAMED_BUF - 1;
    }
    return n;
}

static void install_named_str_fix(void)
{
    BYTE *push, *call;
    DWORD old;
    if (!A_NAMED_PUSH || !A_NAMED_CALL || !A_FMT_S_SPACE_S || !A_SPRINTF ||
        strcmp((const char *)VA(A_FMT_S_SPACE_S), "%s %s") != 0)
    {
        jp_log("print_named_str fix skipped: code not found\n");
        return;
    }
    push = (BYTE *)VA(A_NAMED_PUSH);
    call = (BYTE *)VA(A_NAMED_CALL);
    if (push[0] != 0x68 || *(DWORD *)(push + 1) != (DWORD)VA(A_FMT_S_SPACE_S) || call[0] != 0xE8 ||
        (DWORD)(call + 5) + *(DWORD *)(call + 1) != (DWORD)VA(A_SPRINTF))
    {
        jp_log("print_named_str fix skipped: unexpected code at %06x\n", A_NAMED_PUSH);
        return;
    }
    VirtualProtect(call, 5, PAGE_EXECUTE_READWRITE, &old);
    *(DWORD *)(call + 1) = (DWORD)named_sprintf - (DWORD)(call + 5);
    VirtualProtect(call, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), call, 5);
    jp_log("print_named_str fix installed\n");
}

// ---------------------------------------------------------------- crash diagnostics
typedef int(WINAPI *MessageBox_t)(HWND, const void *, const void *, UINT);
static MessageBox_t g_msgBoxBodyA, g_msgBoxBodyW; // entry + 2 (past the hot-patch "mov edi,edi")

static void log_stack(DWORD *sp)
{
    DWORD lo = (DWORD)g_base + 0x1000, hi = (DWORD)g_base + 0x1d0000;
    int i, n = 0;
    jp_log("  exe return addresses on stack:");
    for (i = 0; i < 0x2000 && n < 40; i++)
    {
        DWORD v;
        if (IsBadReadPtr(sp + i, 4))
            break;
        v = sp[i];
        if (v >= lo && v < hi)
        {
            jp_log(" %06x", v - (DWORD)g_base + 0x400000);
            n++;
        }
    }
    jp_log("\n");
}

static int WINAPI my_MessageBoxA(HWND h, const void *text, const void *caption, UINT type)
{
    jp_log("MessageBoxA: %s / %s\n", caption ? (const char *)caption : "", text ? (const char *)text : "");
    log_stack((DWORD *)&h);
    return g_msgBoxBodyA(h, text, caption, type);
}

static int WINAPI my_MessageBoxW(HWND h, const void *text, const void *caption, UINT type)
{
    jp_log("MessageBoxW: %ls / %ls\n", caption ? (const wchar_t *)caption : L"", text ? (const wchar_t *)text : L"");
    log_stack((DWORD *)&h);
    return g_msgBoxBodyW(h, text, caption, type);
}

static void hot_patch(const char *name, void *hook, MessageBox_t *body)
{
    BYTE *f = (BYTE *)GetProcAddress(GetModuleHandleA("user32.dll"), name);
    DWORD old;
    int i;
    if (!f || f[0] != 0x8B || f[1] != 0xFF)
    {
        jp_log("%s hook skipped (not hot-patchable: %02x %02x)\n", name, f ? f[0] : 0, f ? f[1] : 0);
        return;
    }
    for (i = 1; i <= 5; i++)
        if (f[-i] != 0x90 && f[-i] != 0xCC)
        {
            jp_log("%s hook skipped (no padding)\n", name);
            return;
        }
    *body = (MessageBox_t)(f + 2);
    VirtualProtect(f - 5, 7, PAGE_EXECUTE_READWRITE, &old);
    f[-5] = 0xE9;
    *(DWORD *)(f - 4) = (DWORD)hook - (DWORD)f;
    f[0] = 0xEB; // jmp short -7 -> the long jmp above
    f[1] = 0xF9;
    VirtualProtect(f - 5, 7, old, &old);
    FlushInstructionCache(GetCurrentProcess(), f - 5, 7);
    jp_log("%s hook installed\n", name);
}

// The CRT reports abort() and other runtime errors with a message box. Log the exe
// return addresses found on the stack (as unrelocated 0x4xxxxx addresses) first.
static void install_msgbox_hook(void)
{
    hot_patch("MessageBoxA", (void *)my_MessageBoxA, &g_msgBoxBodyA);
    hot_patch("MessageBoxW", (void *)my_MessageBoxW, &g_msgBoxBodyW);
}

// ---------------------------------------------------------------- translated data files (drop-in mode)
// The game's own files are never changed. avernum_jp\jp_patch.bin holds deltas against the
// original files; on start-up they are applied into avernum_jp\cache\ (only when the
// original's SHA-256 matches), and the exe's CreateFileA/W and FindFirstFileExA are
// redirected there. Removing dsound.dll restores the English game.
typedef struct
{
    DWORD h[8];
    BYTE buf[64];
    unsigned __int64 len;
    int n;
} Sha256;

static const DWORD kShaK[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};

#define ROR(x, n) (((x) >> (n)) | ((x) << (32 - (n))))

static void sha_block(Sha256 *s, const BYTE *p)
{
    DWORD w[64], a, b, c, d, e, f, g, h, t1, t2;
    int i;
    for (i = 0; i < 16; i++)
        w[i] = (DWORD)p[i * 4] << 24 | (DWORD)p[i * 4 + 1] << 16 | (DWORD)p[i * 4 + 2] << 8 | p[i * 4 + 3];
    for (i = 16; i < 64; i++)
        w[i] = (ROR(w[i - 2], 17) ^ ROR(w[i - 2], 19) ^ (w[i - 2] >> 10)) + w[i - 7] +
               (ROR(w[i - 15], 7) ^ ROR(w[i - 15], 18) ^ (w[i - 15] >> 3)) + w[i - 16];
    a = s->h[0], b = s->h[1], c = s->h[2], d = s->h[3], e = s->h[4], f = s->h[5], g = s->h[6], h = s->h[7];
    for (i = 0; i < 64; i++)
    {
        t1 = h + (ROR(e, 6) ^ ROR(e, 11) ^ ROR(e, 25)) + ((e & f) ^ (~e & g)) + kShaK[i] + w[i];
        t2 = (ROR(a, 2) ^ ROR(a, 13) ^ ROR(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
        h = g, g = f, f = e, e = d + t1, d = c, c = b, b = a, a = t1 + t2;
    }
    s->h[0] += a, s->h[1] += b, s->h[2] += c, s->h[3] += d, s->h[4] += e, s->h[5] += f, s->h[6] += g, s->h[7] += h;
}

static void sha256(const BYTE *data, DWORD size, BYTE out[32])
{
    static const DWORD init[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                                  0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    Sha256 s;
    DWORD i;
    unsigned __int64 bits = (unsigned __int64)size * 8;
    memcpy(s.h, init, sizeof init);
    for (i = 0; i + 64 <= size; i += 64)
        sha_block(&s, data + i);
    s.n = size - i;
    memcpy(s.buf, data + i, s.n);
    s.buf[s.n++] = 0x80;
    if (s.n > 56)
    {
        memset(s.buf + s.n, 0, 64 - s.n);
        sha_block(&s, s.buf);
        s.n = 0;
    }
    memset(s.buf + s.n, 0, 56 - s.n);
    for (i = 0; i < 8; i++)
        s.buf[56 + i] = (BYTE)(bits >> (56 - 8 * i));
    sha_block(&s, s.buf);
    for (i = 0; i < 8; i++)
    {
        out[i * 4] = (BYTE)(s.h[i] >> 24);
        out[i * 4 + 1] = (BYTE)(s.h[i] >> 16);
        out[i * 4 + 2] = (BYTE)(s.h[i] >> 8);
        out[i * 4 + 3] = (BYTE)s.h[i];
    }
}

static BYTE *read_all(const char *path, DWORD *size)
{
    FILE *f = fopen(path, "rb");
    long n;
    BYTE *buf;
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    buf = (BYTE *)malloc(n > 0 ? n : 1);
    if (buf && fread(buf, 1, n, f) != (size_t)n)
    {
        free(buf);
        buf = NULL;
    }
    fclose(f);
    *size = (DWORD)n;
    return buf;
}

static void make_parent_dirs(const char *path)
{
    char tmp[MAX_PATH];
    char *p;
    lstrcpynA(tmp, path, MAX_PATH);
    for (p = tmp + 3; *p; p++)
        if (*p == '\\')
        {
            *p = 0;
            CreateDirectoryA(tmp, NULL);
            *p = '\\';
        }
}

#define MAX_REDIRECTS 1024
typedef struct
{
    char rel[MAX_PATH];   // lower case, '\' separated, relative to the game folder
    char cache[MAX_PATH]; // translated copy
} Redirect;
static Redirect *g_redir;
static int g_redirCount;
static char g_gameDirLower[MAX_PATH];
static int g_gameDirLen;

static void lower_path(char *s)
{
    for (; *s; s++)
        *s = *s == '/' ? '\\' : (*s >= 'A' && *s <= 'Z') ? *s + 32 : *s;
}

static const char *redirect_for(const char *path)
{
    char full[MAX_PATH * 2];
    DWORD n;
    int i;
    if (!g_redirCount || !path)
        return NULL;
    n = GetFullPathNameA(path, sizeof full, full, NULL);
    if (!n || n >= sizeof full)
        return NULL;
    lower_path(full);
    if (strncmp(full, g_gameDirLower, g_gameDirLen) != 0 || full[g_gameDirLen] != '\\')
        return NULL;
    for (i = 0; i < g_redirCount; i++)
        if (strcmp(full + g_gameDirLen + 1, g_redir[i].rel) == 0)
            return g_redir[i].cache;
    return NULL;
}

typedef HANDLE(WINAPI *CreateFileA_t)(LPCSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
typedef HANDLE(WINAPI *CreateFileW_t)(LPCWSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
typedef HANDLE(WINAPI *FindFirstFileExA_t)(LPCSTR, FINDEX_INFO_LEVELS, LPVOID, FINDEX_SEARCH_OPS, LPVOID, DWORD);
static CreateFileA_t g_realCreateFileA;
static CreateFileW_t g_realCreateFileW;
static FindFirstFileExA_t g_realFindFirstFileExA;
static int g_redirLogged;

static void log_redirect(const char *from, const char *to)
{
    if (g_redirLogged < 5) // the first few, to confirm the redirect works
    {
        g_redirLogged++;
        jp_log("redirect %s -> %s\n", from, to);
    }
}

static HANDLE WINAPI my_CreateFileA(LPCSTR name, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES sa,
                                   DWORD disp, DWORD flags, HANDLE tmpl)
{
    const char *to = (access & (GENERIC_WRITE | GENERIC_ALL)) ? NULL : redirect_for(name);
    if (to)
    {
        log_redirect(name, to);
        name = to;
    }
    return g_realCreateFileA(name, access, share, sa, disp, flags, tmpl);
}

static HANDLE WINAPI my_CreateFileW(LPCWSTR name, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES sa,
                                   DWORD disp, DWORD flags, HANDLE tmpl)
{
    char a[MAX_PATH * 2];
    WCHAR w[MAX_PATH];
    const char *to = NULL;
    if (name && !(access & (GENERIC_WRITE | GENERIC_ALL)) && g_redirCount &&
        WideCharToMultiByte(CP_ACP, 0, name, -1, a, sizeof a, NULL, NULL))
        to = redirect_for(a);
    if (to && MultiByteToWideChar(CP_ACP, 0, to, -1, w, MAX_PATH))
    {
        log_redirect(a, to);
        name = w;
    }
    return g_realCreateFileW(name, access, share, sa, disp, flags, tmpl);
}

static HANDLE WINAPI my_FindFirstFileExA(LPCSTR name, FINDEX_INFO_LEVELS level, LPVOID data,
                                         FINDEX_SEARCH_OPS op, LPVOID filter, DWORD flags)
{
    const char *to = redirect_for(name); // stat() of a translated file reports the translated size
    return g_realFindFirstFileExA(to ? to : name, level, data, op, filter, flags);
}

// Replace one entry of the exe's import address table; returns the original function.
static void *patch_iat(const char *dll, const char *func, void *hook)
{
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)g_base;
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(g_base + dos->e_lfanew);
    IMAGE_DATA_DIRECTORY dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    IMAGE_IMPORT_DESCRIPTOR *d = (IMAGE_IMPORT_DESCRIPTOR *)(g_base + dir.VirtualAddress);
    for (; dir.VirtualAddress && d->Name; d++)
    {
        IMAGE_THUNK_DATA *names, *addrs;
        if (_stricmp((const char *)(g_base + d->Name), dll) != 0)
            continue;
        names = (IMAGE_THUNK_DATA *)(g_base + (d->OriginalFirstThunk ? d->OriginalFirstThunk : d->FirstThunk));
        addrs = (IMAGE_THUNK_DATA *)(g_base + d->FirstThunk);
        for (; names->u1.AddressOfData; names++, addrs++)
        {
            IMAGE_IMPORT_BY_NAME *ibn;
            DWORD old;
            void *orig;
            if (IMAGE_SNAP_BY_ORDINAL(names->u1.Ordinal))
                continue;
            ibn = (IMAGE_IMPORT_BY_NAME *)(g_base + names->u1.AddressOfData);
            if (strcmp((const char *)ibn->Name, func) != 0)
                continue;
            orig = (void *)addrs->u1.Function;
            VirtualProtect(&addrs->u1.Function, sizeof(DWORD), PAGE_READWRITE, &old);
            addrs->u1.Function = (DWORD)hook;
            VirtualProtect(&addrs->u1.Function, sizeof(DWORD), old, &old);
            return orig;
        }
    }
    return NULL;
}

static DWORD rd32(const BYTE *p) { return *(const DWORD *)p; }

// Apply one patch entry; returns a malloc'ed buffer of dst_len bytes or NULL.
static BYTE *apply_entry(const BYTE *ops, DWORD count, const BYTE *src, DWORD srcLen, DWORD dstLen)
{
    BYTE *o = (BYTE *)malloc(dstLen ? dstLen : 1);
    DWORD k, w = 0;
    for (k = 0; o && k < count; k++)
    {
        BYTE t = *ops++;
        DWORD off, len, i;
        if (t == 2)
        {
            len = rd32(ops), ops += 4;
            if (w + len > dstLen)
                goto bad;
            memcpy(o + w, ops, len);
            ops += len;
        }
        else
        {
            off = rd32(ops), len = rd32(ops + 4), ops += 8;
            if (w + len > dstLen || !srcLen)
                goto bad;
            if (t == 1)
            {
                if (off + len > srcLen)
                    goto bad;
                memcpy(o + w, src + off, len);
            }
            else
            {
                for (i = 0; i < len; i++)
                    o[w + i] = (BYTE)(ops[i] + src[(off + i) % srcLen]);
                ops += len;
            }
        }
        w += len;
    }
    if (o && w == dstLen)
        return o;
bad:
    free(o);
    return NULL;
}

// Skip over the ops of one entry (to reach the next entry).
static const BYTE *skip_ops(const BYTE *p, DWORD count)
{
    DWORD k;
    for (k = 0; k < count; k++)
    {
        BYTE t = *p++;
        p += t == 1 ? 8 : t == 2 ? 4 + rd32(p) : 8 + rd32(p + 4);
    }
    return p;
}

static void prepare_redirects(const char *gameDir, const char *dataDir)
{
    char path[MAX_PATH], stampPath[MAX_PATH], line[MAX_PATH + 64];
    BYTE *patch, h[32];
    const BYTE *p, *end;
    DWORD size, n, i;
    WIN32_FILE_ATTRIBUTE_DATA pa;
    char *stamps = NULL; // old stamp file contents, searched by line
    DWORD stampsLen = 0;
    FILE *out;
    int made = 0, reused = 0, already = 0, mismatch = 0;

    _snprintf(path, sizeof path, "%s\\l10n_patch.bin", dataDir);
    patch = read_all(path, &size);
    if (!patch)
    {
        jp_log("no %s (data files are used as they are)\n", path);
        return;
    }
    if (size < 12 || memcmp(patch, "AJPATCH1", 8) != 0 || !GetFileAttributesExA(path, GetFileExInfoStandard, &pa))
    {
        jp_log("%s is broken\n", path);
        free(patch);
        return;
    }
    lstrcpynA(g_gameDirLower, gameDir, MAX_PATH);
    lower_path(g_gameDirLower);
    g_gameDirLen = (int)strlen(g_gameDirLower);
    g_redir = (Redirect *)calloc(MAX_REDIRECTS, sizeof(Redirect));

    // A stamp line per cached file: "rel <TAB> original size <TAB> original mtime <TAB> patch stamp".
    // A cached file is reused while the original and the patch file are unchanged.
    _snprintf(stampPath, sizeof stampPath, "%s\\cache\\stamp.txt", dataDir);
    stamps = (char *)read_all(stampPath, &stampsLen);
    if (stamps)
    {
        // keep a leading '\n' so that a search for "\n<line>" only matches whole lines
        char *s = (char *)malloc(stampsLen + 2);
        s[0] = '\n';
        memcpy(s + 1, stamps, stampsLen);
        s[stampsLen + 1] = 0;
        free(stamps);
        stamps = s;
    }
    make_parent_dirs(stampPath);
    out = fopen(stampPath, "wb");

    n = rd32(patch + 8);
    p = patch + 12;
    end = patch + size;
    for (i = 0; i < n && p < end && g_redirCount < MAX_REDIRECTS; i++)
    {
        char rel[MAX_PATH], target[MAX_PATH], cache[MAX_PATH], *q;
        WORD plen = *(const WORD *)p;
        const BYTE *srcHash, *dstHash, *ops;
        DWORD srcLen, dstLen, count;
        WIN32_FILE_ATTRIBUTE_DATA fa;
        p += 2;
        if (plen >= MAX_PATH)
            break;
        memcpy(rel, p, plen);
        rel[plen] = 0;
        p += plen;
        srcLen = rd32(p), srcHash = p + 4, p += 36;
        dstLen = rd32(p), dstHash = p + 4, p += 36;
        count = rd32(p), p += 4;
        ops = p;
        p = skip_ops(p, count);
        for (q = rel; *q; q++)
            if (*q == '/')
                *q = '\\';
        _snprintf(target, sizeof target, "%s\\%s", gameDir, rel);
        _snprintf(cache, sizeof cache, "%s\\cache\\%s", dataDir, rel);
        if (!GetFileAttributesExA(target, GetFileExInfoStandard, &fa))
            continue;
        _snprintf(line, sizeof line, "\n%s\t%lu\t%lu.%lu\t%lu.%lu\n", rel, fa.nFileSizeLow,
                  fa.ftLastWriteTime.dwHighDateTime, fa.ftLastWriteTime.dwLowDateTime,
                  pa.ftLastWriteTime.dwHighDateTime, pa.ftLastWriteTime.dwLowDateTime);
        if (stamps && strstr(stamps, line) && GetFileAttributesExA(cache, GetFileExInfoStandard, &fa) &&
            fa.nFileSizeLow == dstLen)
        {
            reused++;
        }
        else
        {
            DWORD olen;
            BYTE *orig = read_all(target, &olen), *res = NULL;
            if (!orig)
                continue;
            sha256(orig, olen, h);
            if (olen == dstLen && memcmp(h, dstHash, 32) == 0)
            {
                already++; // the game file is already the Japanese one
                free(orig);
                continue;
            }
            if (olen == srcLen && memcmp(h, srcHash, 32) == 0)
                res = apply_entry(ops, count, orig, olen, dstLen);
            if (res)
                sha256(res, dstLen, h);
            if (!res || memcmp(h, dstHash, 32) != 0)
            {
                if (mismatch++ < 10)
                    jp_log("not translated (the original differs): %s\n", rel);
                free(orig);
                free(res);
                continue;
            }
            {
                FILE *f;
                make_parent_dirs(cache);
                f = fopen(cache, "wb");
                if (!f || fwrite(res, 1, dstLen, f) != dstLen)
                {
                    jp_log("cannot write %s\n", cache);
                    if (f)
                        fclose(f);
                    free(orig);
                    free(res);
                    continue;
                }
                fclose(f);
            }
            made++;
            free(orig);
            free(res);
        }
        if (out)
            fputs(line + 1, out);
        lstrcpynA(g_redir[g_redirCount].rel, rel, MAX_PATH);
        lower_path(g_redir[g_redirCount].rel);
        lstrcpynA(g_redir[g_redirCount].cache, cache, MAX_PATH);
        g_redirCount++;
    }
    if (out)
        fclose(out);
    free(stamps);
    free(patch);
    jp_log("data files: %d translated (%d built, %d cached), %d already Japanese, %d left as they are\n",
           g_redirCount, made, reused, already, mismatch);
    if (!g_redirCount)
        return;
    g_realCreateFileA = (CreateFileA_t)patch_iat("kernel32.dll", "CreateFileA", (void *)my_CreateFileA);
    g_realCreateFileW = (CreateFileW_t)patch_iat("kernel32.dll", "CreateFileW", (void *)my_CreateFileW);
    g_realFindFirstFileExA = (FindFirstFileExA_t)patch_iat("kernel32.dll", "FindFirstFileExA", (void *)my_FindFirstFileExA);
    if (!g_realCreateFileA)
        g_realCreateFileA = CreateFileA;
    if (!g_realCreateFileW)
        g_realCreateFileW = CreateFileW;
    if (!g_realFindFirstFileExA)
        g_realFindFirstFileExA = FindFirstFileExA;
    jp_log("file redirect installed\n");
}

// ---------------------------------------------------------------- finding the hook points
// Patterns made by tools/gen_patterns.py from the Steam build. "??" bytes are absolute
// addresses or call targets, which differ between builds. A pattern with an anchor is
// searched in the 0x400 bytes after the anchor's match; the others must be unique in
// the code section.
typedef struct
{
    const char *name, *anchor;
    DWORD steamVa;
    const char *pat;
} Pattern;

static const Pattern kPatterns[] = {
    {"draw_text", NULL, 0x493e80,
     "55 8B EC 81 EC 3C 08 00 00 A1 ?? ?? ?? ?? 33 C5 89 45 FC 53 33 C0 56 8B D9 8B 4D 18 8B F2 8B 55 1C 89 85 D0 F7 FF FF 89 85 CC F7 FF FF 89 85 D8 F7 FF FF 88 85 DF F7 FF FF A1 ?? ?? ?? ?? C1 E9 10 03 C8 C1 EA 10 03 D0 66 A1 ?? ?? ?? ?? 66 01 45 1C 66 01 45 18 A1 ?? ?? ?? ?? 57 8B 7D 08 66 89 4D 1A 8B 0D ?? ?? ?? ?? 50 51 8D 45 18 66 89 55 1E E8 ?? ?? ?? ??"},
    {"font_select", "draw_text", 0x493f8f,
     "BF 0C 00 00 00 C7 05 ?? ?? ?? ?? ?? ?? ?? ?? 47 33 C9 89 7D 08 66 89 3D ?? ?? ?? ??"},
    {"draw_ascii", NULL, 0x496500,
     "55 8B EC 83 EC 2C 0F B7 05 ?? ?? ?? ?? 0F B7 0D ?? ?? ?? ?? 53 56 57 8B 3D ?? ?? ?? ?? 33 DB 89 5D EC 89 45 E4 89 4D E8 81 FF ?? ?? ?? ??"},
    {"charmap", "draw_ascii", 0x4965dc,
     "0F B7 04 55 ?? ?? ?? ??"},
    {"ascii_blit", "draw_ascii", 0x49670f,
     "8B 3D ?? ?? ?? ?? 50 8B 45 E0 D8 C1 D9 1D ?? ?? ?? ?? DB 45 E4 89 4D E4 8B 4D D4 51 D8 F2 50 52 6A 00 6A 00 6A 01 D8 C1 D9 1D ?? ?? ?? ?? DB 45 E4 DE F2 DE C1 D9 1D ?? ?? ?? ?? E8 ?? ?? ?? ??"},
    {"bind_tex", NULL, 0x49cebd,
     "8B 07 53 68 01 14 00 00 A3 ?? ?? ?? ?? 8A 45 14 68 08 19 00 00"},
    {"named_str", NULL, 0x47bce5,
     "0F BF D0 69 D2 CC 15 00 00 56 81 C2 ?? ?? ?? ?? 52 8D 85 F8 FE FF FF 68 ?? ?? ?? ?? 50 E8 ?? ?? ?? ??"},
    {"tok_class", NULL, 0x46ed0e,
     "3C 20 74 34 3C 0D 74 30 3C 09 74 2C 3C 30 7C 0B 3C 39 7F 07 B8 02 00 00 00 EB 26 3C 61 7C 04 3C 7A 7E 19"},
};
enum { P_DRAW_TEXT, P_FONT_SELECT, P_DRAW_ASCII, P_CHARMAP, P_ASCII_BLIT, P_BIND_TEX, P_NAMED_STR, P_TOK_CLASS, P_COUNT };

static BYTE *g_textStart, *g_textEnd;

static int parse_pattern(const char *s, BYTE *bytes, BYTE *mask)
{
    int n = 0;
    while (*s)
    {
        if (*s == ' ')
        {
            s++;
            continue;
        }
        if (s[0] == '?')
            bytes[n] = 0, mask[n] = 0;
        else
            bytes[n] = (BYTE)strtoul(s, NULL, 16), mask[n] = 1;
        n++;
        s += 2;
    }
    return n;
}

static int match_at(const BYTE *p, const BYTE *bytes, const BYTE *mask, int n)
{
    int i;
    if (p < g_textStart || p + n > g_textEnd)
        return 0;
    for (i = 0; i < n; i++)
        if (mask[i] && p[i] != bytes[i])
            return 0;
    return 1;
}

// Returns the match, or NULL (not found, or not unique).
static BYTE *find_pattern(int idx, BYTE **found, int forceScan, int *viaScan)
{
    const Pattern *pt = &kPatterns[idx];
    BYTE bytes[256], mask[256], *p, *from, *to, *hit = NULL;
    int n = parse_pattern(pt->pat, bytes, mask), hits = 0, a;
    *viaScan = 0;
    if (!forceScan && match_at((BYTE *)VA(pt->steamVa), bytes, mask, n))
        return (BYTE *)VA(pt->steamVa); // the Steam build: the known place
    *viaScan = 1;
    from = g_textStart;
    to = g_textEnd - n;
    if (pt->anchor)
    {
        for (a = 0; a < P_COUNT && strcmp(kPatterns[a].name, pt->anchor) != 0; a++)
            ;
        if (a == P_COUNT || !found[a])
            return NULL;
        from = found[a];
        if (from + 0x400 < to)
            to = from + 0x400;
    }
    for (p = from; p <= to; p++)
        if ((!mask[0] || p[0] == bytes[0]) && match_at(p, bytes, mask, n))
        {
            if (pt->anchor)
                return p; // the first one after the anchor
            hits++;
            hit = p;
        }
    if (hits != 1)
    {
        jp_log("pattern %s: %d matches\n", pt->name, hits);
        return NULL;
    }
    return hit;
}

static DWORD unreloc(DWORD runtime) { return runtime - (DWORD)g_base + 0x400000; }
static DWORD abs_at(const BYTE *p) { return unreloc(*(const DWORD *)p); }
static DWORD call_at(const BYTE *p) { return unreloc((DWORD)(p + 4) + *(const DWORD *)p); } // rel32 at p

// Fills g_va. Returns 1 when everything needed for Japanese text was found.
static int resolve_addresses(int forceScan)
{
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)g_base;
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(g_base + dos->e_lfanew);
    IMAGE_SECTION_HEADER *sec = IMAGE_FIRST_SECTION(nt);
    BYTE *m[P_COUNT] = {0};
    int i, scanned = 0, viaScan, core;
    for (i = 0; i < nt->FileHeader.NumberOfSections; i++)
        if (sec[i].Characteristics & IMAGE_SCN_CNT_CODE)
        {
            g_textStart = g_base + sec[i].VirtualAddress;
            g_textEnd = g_textStart + sec[i].Misc.VirtualSize;
            break;
        }
    if (!g_textStart)
        return 0;
    for (i = 0; i < P_COUNT; i++)
    {
        m[i] = find_pattern(i, m, forceScan, &viaScan);
#ifdef AVL10N_TEST
        if (forceScan == 2 && i == P_TOK_CLASS)
            m[i] = NULL; // [debug] force_scan=2: pretend one is missing (tests the fall-back to English)
#endif
        scanned += viaScan;
        if (!m[i])
            jp_log("not found in this Avernum.exe: %s\n", kPatterns[i].name);
    }
    memset(g_va, 0, sizeof g_va);
    if (m[P_DRAW_TEXT])
    {
        g_va[I_DRAW_TEXT] = unreloc((DWORD)m[P_DRAW_TEXT]);
        g_va[I_RECT_OFF_X] = abs_at(m[P_DRAW_TEXT] + 58);
        g_va[I_RECT_OFF_Y] = abs_at(m[P_DRAW_TEXT] + 74);
        g_va[I_ORIGIN_B] = abs_at(m[P_DRAW_TEXT] + 87);
        g_va[I_ORIGIN_A] = abs_at(m[P_DRAW_TEXT] + 101);
        g_va[I_OFFSET_RECT] = call_at(m[P_DRAW_TEXT] + 115);
    }
    if (m[P_FONT_SELECT])
    {
        g_va[I_CUR_FONT] = abs_at(m[P_FONT_SELECT] + 7);
        g_va[I_FONT0] = abs_at(m[P_FONT_SELECT] + 11);
        g_va[I_LINE_ACC] = abs_at(m[P_FONT_SELECT] + 24);
    }
    if (m[P_DRAW_ASCII])
    {
        g_va[I_DRAW_ASCII] = unreloc((DWORD)m[P_DRAW_ASCII]);
        g_va[I_PEN_X] = abs_at(m[P_DRAW_ASCII] + 9);
        g_va[I_PEN_Y] = abs_at(m[P_DRAW_ASCII] + 16);
        // the same current-font pointer and first font must be used here
        if (abs_at(m[P_DRAW_ASCII] + 25) != g_va[I_CUR_FONT] || abs_at(m[P_DRAW_ASCII] + 42) != g_va[I_FONT0])
        {
            jp_log("draw_ascii does not match font_select\n");
            g_va[I_DRAW_ASCII] = 0;
        }
    }
    if (m[P_CHARMAP])
        g_va[I_CHARMAP] = abs_at(m[P_CHARMAP] + 4);
    if (m[P_ASCII_BLIT])
    {
        g_va[I_FONT_TEX] = abs_at(m[P_ASCII_BLIT] + 2);
        g_va[I_COLOR_R] = abs_at(m[P_ASCII_BLIT] + 14);
        g_va[I_COLOR_G] = abs_at(m[P_ASCII_BLIT] + 42);
        g_va[I_COLOR_B] = abs_at(m[P_ASCII_BLIT] + 55);
        g_va[I_BLIT] = call_at(m[P_ASCII_BLIT] + 60);
    }
    if (m[P_BIND_TEX])
        g_va[I_BOUND_TEX_CACHE] = abs_at(m[P_BIND_TEX] + 9);
    if (m[P_NAMED_STR])
    {
        g_va[I_NAMED_PUSH] = unreloc((DWORD)(m[P_NAMED_STR] + 23));
        g_va[I_FMT_S_SPACE_S] = abs_at(m[P_NAMED_STR] + 24);
        g_va[I_NAMED_CALL] = unreloc((DWORD)(m[P_NAMED_STR] + 29));
        g_va[I_SPRINTF] = call_at(m[P_NAMED_STR] + 30);
    }
    if (m[P_TOK_CLASS])
    {
        BYTE *p = m[P_TOK_CLASS];
        g_va[I_TOKCLASS] = unreloc((DWORD)(p + 12));
        g_va[I_TOK_DIGIT] = unreloc((DWORD)(p + 20));
        g_va[I_TOK_OTHER] = unreloc((DWORD)(p + 27));
        g_va[I_TOK_LETTER] = unreloc((DWORD)(p + 35 + (signed char)p[34]));
    }

    {
        int same = 1;
        for (i = 0; i < I_COUNT; i++)
            if (g_va[i] != kSteamVa[i])
            {
                same = 0;
                jp_log("  %-16s %06x (Steam build: %06x)\n", kAddrName[i], g_va[i], kSteamVa[i]);
            }
        jp_log("hook points: %s%s\n", same ? "same as the Steam build" : "differ from the Steam build (see above)",
               scanned ? (forceScan ? " [search forced by force_scan]" : " [searched]") : "");
    }
    // Japanese text needs the renderer and the script loader fix; without them the
    // game is left completely untouched (English).
    core = 1;
    for (i = 0; i < I_COUNT; i++)
        if (!g_va[i] && i != I_SPRINTF && i != I_NAMED_PUSH && i != I_NAMED_CALL && i != I_FMT_S_SPACE_S)
            core = 0;
    return core;
}

BOOL WINAPI DllMain(HINSTANCE inst, DWORD reason, LPVOID reserved)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        char dir[MAX_PATH], data[MAX_PATH], path[MAX_PATH], *p;
        DWORD attr;
        DisableThreadLibraryCalls(inst);
        GetModuleFileNameA(inst, dir, MAX_PATH);
        p = strrchr(dir, '\\');
        if (p)
            *p = 0;
        // Files of the patch live in the "avernum_l10n" folder (drop-in layout); the game
        // folder itself is still searched for them, as in the earlier layout.
        _snprintf(data, sizeof data, "%s\\avernum_l10n", dir);
        attr = GetFileAttributesA(data);
        if (attr == INVALID_FILE_ATTRIBUTES || !(attr & FILE_ATTRIBUTE_DIRECTORY))
            lstrcpynA(data, dir, MAX_PATH);
        _snprintf(path, sizeof path, "%s\\avernum_l10n.log", data);
        g_log = fopen(path, "w");
        load_config(dir);
        g_base = (BYTE *)GetModuleHandleA(NULL);
        jp_log("Avernum l10n hook loaded. base=%p face=%s\n", g_base, g_fontFace);
        _snprintf(path, sizeof path, "%s\\avernum_l10n.ini", dir);
#ifdef AVL10N_TEST
        // 試験版（build.bat test）だけ: [debug] force_scan=1 で探索を強制、=2 で 1 つ見つからないふりをする
        g_forceScan = GetPrivateProfileIntA("debug", "force_scan", 0, path);
#endif
        if (!resolve_addresses(g_forceScan))
        {
            jp_log("this Avernum.exe is not supported: the translation is turned off and the game runs unchanged\n");
            return TRUE;
        }
        install();
        _snprintf(path, sizeof path, "%s\\avernum_l10n_exe.tsv", data);
        load_exe_strings(GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES ? data : dir);
        prepare_redirects(dir, data);
        install_token_estimate_fix();
        install_named_str_fix();
        install_msgbox_hook();
    }
    return TRUE;
}
