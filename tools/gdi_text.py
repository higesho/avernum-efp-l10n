"""Shaped text for the image tools (Hindi): Pillow here has no shaper (no libraqm), so Devanagari
conjuncts, reph and the short i would come out wrong. With install(), ImageFont.truetype() returns a
font drawn by Windows GDI (which shapes complex scripts), and ImageDraw.text() draws it.

Only the calls make_images.py and make_maps.py use are covered: truetype(path, size), getbbox(text),
Draw.text(xy, text, font=, fill=) on an "L" layer. Text is rendered at 4x and scaled down.
"""
import ctypes
import ctypes.wintypes as W
import os

from PIL import Image, ImageChops, ImageDraw, ImageFont

_gdi = ctypes.windll.gdi32
SCALE = 4


class _BIH(ctypes.Structure):
    _fields_ = [('biSize', W.DWORD), ('biWidth', W.LONG), ('biHeight', W.LONG), ('biPlanes', W.WORD),
                ('biBitCount', W.WORD), ('biCompression', W.DWORD), ('biSizeImage', W.DWORD),
                ('biXPelsPerMeter', W.LONG), ('biYPelsPerMeter', W.LONG), ('biClrUsed', W.DWORD),
                ('biClrImportant', W.DWORD)]


class _TM(ctypes.Structure):
    _fields_ = [(n, W.LONG) for n in ('height', 'ascent', 'descent', 'il', 'el', 'ac', 'mc', 'wt', 'oh', 'dax', 'day')] + \
               [('rest', ctypes.c_byte * 12)]


_loaded = {}


def _face(path):
    """Load a font file privately and return its family name (from the name table via GDI)."""
    if path not in _loaded:
        if not _gdi.AddFontResourceExW(path, 0x10, None):
            raise OSError('cannot load font ' + path)
        name = os.environ.get('L10N_IMAGE_FACE')
        if not name:
            base = os.path.basename(path).split('-')[0].split('.')[0]
            name = base
        _loaded[path] = name
    return _loaded[path]


class GdiFont:
    def __init__(self, path, size):
        self.path, self.size = path, size
        self.face = _face(path)
        self.weight = 700 if 'Bold' in os.path.basename(path) else 400
        self._cache = {}

    def _render(self, text):
        """(alpha image at 1x, x offset of the pen, ascent at 1x) for text."""
        if text in self._cache:
            return self._cache[text]
        px = self.size * SCALE
        dc = _gdi.CreateCompatibleDC(None)
        font = _gdi.CreateFontW(-px, 0, 0, 0, self.weight, 0, 0, 0, 1, 7, 0, 4, 0, self.face)
        old = _gdi.SelectObject(dc, font)
        sz = W.SIZE()
        _gdi.GetTextExtentPoint32W(dc, text, len(text), ctypes.byref(sz))
        tm = _TM()
        _gdi.GetTextMetricsW(dc, ctypes.byref(tm))
        pad = px // 2
        w, h = sz.cx + 2 * pad, tm.height + 2 * pad
        bi = _BIH(ctypes.sizeof(_BIH), w, -h, 1, 32, 0, 0, 0, 0, 0, 0)
        bits = ctypes.c_void_p()
        dib = _gdi.CreateDIBSection(dc, ctypes.byref(bi), 0, ctypes.byref(bits), None, 0)
        _gdi.SelectObject(dc, dib)
        _gdi.SelectObject(dc, font)
        _gdi.SetTextColor(dc, 0xffffff)
        _gdi.SetBkColor(dc, 0)
        _gdi.SetBkMode(dc, 2)
        _gdi.TextOutW(dc, pad, pad, text, len(text))
        _gdi.GdiFlush()
        raw = ctypes.string_at(bits, w * h * 4)
        img = Image.frombuffer('RGBA', (w, h), raw, 'raw', 'BGRA', 0, 1).getchannel('G')
        _gdi.SelectObject(dc, old)
        _gdi.DeleteObject(dib)
        _gdi.DeleteObject(font)
        _gdi.DeleteDC(dc)
        # scale to 1x keeping the pen origin on the pixel grid
        img = img.resize((w // SCALE, h // SCALE), Image.LANCZOS)
        res = (img, pad // SCALE, pad // SCALE, sz.cx / SCALE)
        self._cache[text] = res
        return res

    def getbbox(self, text, *args, **kw):
        img, ox, oy, adv = self._render(text)
        bb = img.point(lambda v: 255 if v > 24 else 0).getbbox()
        if not bb:
            return (0, 0, 0, 0)
        return (bb[0] - ox, bb[1] - oy, bb[2] - ox, bb[3] - oy)

    def getlength(self, text, *args, **kw):
        return self._render(text)[3]


_orig_truetype = ImageFont.truetype
_orig_text = ImageDraw.ImageDraw.text


def _truetype(font=None, size=10, *args, **kw):
    if isinstance(font, str):
        return GdiFont(font, int(size))
    return _orig_truetype(font, size, *args, **kw)


def _text(self, xy, text, fill=None, font=None, *args, **kw):
    if not isinstance(font, GdiFont):
        return _orig_text(self, xy, text, fill, font, *args, **kw)
    img, ox, oy, adv = font._render(text)
    x, y = int(round(xy[0])) - ox, int(round(xy[1])) - oy
    target = self._image
    layer = Image.new('L', target.size, 0)
    layer.paste(img, (x, y))
    if target.mode == 'L':
        target.paste(ImageChops.lighter(target, layer))
    else:
        colour = fill if fill is not None else 255
        target.paste(colour, (0, 0), layer)


def install():
    ImageFont.truetype = _truetype
    ImageDraw.ImageDraw.text = _text
