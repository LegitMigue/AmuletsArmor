#!/usr/bin/env python3
"""Builds Exe/HDART.DAT: the walls, floors, ceilings, objects, creatures,
weapons in hand, skies and interface of PICS.RES enlarged with Real-ESRGAN.  The original data is only read.

    python tools/hd_textures.py path/to/realesrgan-ncnn-vulkan.exe

Real-ESRGAN: https://github.com/xinntao/Real-ESRGAN/releases (the
"realesrgan-ncnn-vulkan" package).  ffmpeg must be on the PATH.  It takes a
good while: there are some eleven thousand pictures.

File layout, little endian: "AAHD6\\0\\0\\0", u32 count, then per picture
(sorted by name) char name[32], u16 a, u16 b (the sizes in the picture's
header), u32 offset, u32 table size, u32 color size; then one block per
picture: the column table, the pixels in the game's colors, and three signed
bytes per pixel, what to add to that color to get the true one.  Pixels of
both sizes, 2 and 4 times the original, follow each other.

In every header a is the height and b the width.  Textures have no column
table; they are stored like the originals, b columns of a bytes.  Objects
have, for each column of both sizes, u16
first row, u16 last row (0xFFFF 0 if empty) and u32 position of the first
row among the pixels.  Skies are stored like textures, and so are interface
pictures, named "UI#" and the 64 bit FNV-1a, in hexadecimal, of their width,
height (u16 each) and pixels: the game loads them in too many ways to follow
by name.  Panels and buttons are only smoothed (ffmpeg's xBR), which keeps
their lettering; drawn art also gets a share of Real-ESRGAN.  Portraits get
a share of the photo model over the original, which keeps their grain: the
smoothing and the drawing model outline them too much.  For the same reason
items and the pieces of the equipment figure have a second copy for the
interface, "ICON/..." instead of "OBJS/...": a smaller share of the photo
model.

Objects, in both copies, have an outline with the stairs taken out (ffmpeg's
xBR on the shape alone).  After their details comes one more byte per pixel,
how much of it the object covers, for the game to blend the edge into what is
behind.  Weapons are stored like objects; their sizes reach
from the picture's origin to its farthest pixel.
"""
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import zlib
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PICS = os.path.join(ROOT, 'Exe', 'PICS.RES')
OUTPUT = os.path.join(ROOT, 'Exe', 'HDART.DAT')
DRAWING = 'realesrgan-x4plus-anime'     # walls, floors, objects
PHOTO = 'realesrgan-x4plus'             # creatures and people
AI_SHARE = 0.7      # the rest is the original, to keep some of its grain
ART_SHARE = 0.4     # of the interface's art and portraits
ICON_SHARE = 0.25   # of the items shown in the interface
ART = re.compile(r'UI/(3DUI/CLOSEDBA|SCREENS/BEGIN1)$')
PORTRAIT = re.compile(r'UI/(3DUI/SMPORT\d\d|CREATEC/CHAR\d\d)$')
# The mouse pointer, and pictures the game does not show with its usual colors.
NOT_UI = re.compile(r'UI/(MOUSE/.*|CREATEC/CHAR013|SCREENS/USA[12])$')
PAD = 8             # context around each picture
FIXED_COLORS = 224  # from here on the game changes the colors while running
RECORD = 48


def is_creature(number):
    """Object types that are living things: body parts of people, monsters,
    animals.  1026 is a boulder."""
    return (500 <= number < 800 or (1000 <= number < 2000 and number != 1026) or
            3000 <= number < 4000 or number == 4080)


def read_resources():
    """Returns the file and {path: (offset, size)} of everything in it."""
    data = open(PICS, 'rb').read()
    entries = {}

    def walk(header, path):
        magic, index, _, count = struct.unpack_from('<4sIIH', data, header)
        assert magic == b'Res!', path
        for i in range(count):
            e = index + 39 * i
            name = data[e + 4:e + 18].split(b'\0')[0].decode('latin-1')
            offset, size = struct.unpack_from('<II', data, e + 18)
            kind = data[e + 28] & 0xF0
            if kind == 0x10:
                walk(offset, path + name + '/')
            elif kind == 0:
                entries[path + name] = (offset, size)

    walk(0, '')
    return data, entries


def texture_size(data, offset, size):
    """The sizes of a wall or floor texture, or None.  Those are the pictures
    with power of two sizes followed by smaller copies of themselves."""
    if size < 4:
        return None
    a, b = struct.unpack_from('<HH', data, offset)
    if any(v < 8 or v > 256 or v & (v - 1) for v in (a, b)):
        return None
    total, w, h = 4 + a * b, a, b
    for _ in range(4):
        w, h = max(w // 2, 1), max(h // 2, 1)
        total += 4 + w * h
        if total == size:
            return a, b
    return None


def object_pixels(data, offset, size):
    """Width, height and pixels, row by row, of a column compressed object
    picture; None if it is not one.  0 is clear."""
    if size < 8:
        return None
    height, width = struct.unpack_from('<HH', data, offset)
    if not (0 < width <= 1024 and 0 < height <= 256 and 4 + 4 * width <= size):
        return None
    pixels = bytearray(width * height)
    for x in range(width):
        at, start, end = struct.unpack_from('<HBB', data, offset + 4 + 4 * x)
        if start == 255:
            continue
        if end < start or end >= height or at + end - start >= size:
            return None
        for y in range(start, end + 1):
            pixels[y * width + x] = data[offset + at + y - start]
    return (width, height, bytes(pixels)) if any(pixels) else None


def overlay_pixels(data, offset, size):
    """Width, height and pixels, row by row, of a weapon in hand: a list of
    runs, u16 with the top bit set for the row, else the column followed by
    u16 length and the pixels; 0xFFFF ends it."""
    runs, at, y = [], offset, 0
    while True:
        entry, = struct.unpack_from('<H', data, at)
        at += 2
        if entry == 0xFFFF:
            break
        if entry & 0x8000:
            y = entry & 0x7FFF
        else:
            length, = struct.unpack_from('<H', data, at)
            runs.append((entry, y, data[at + 2:at + 2 + length]))
            at += 2 + length
        assert at < offset + size
    width = max(x + len(run) for x, _, run in runs)
    height = max(y for _, y, _ in runs) + 1
    pixels = bytearray(width * height)
    for x, y, run in runs:
        pixels[y * width + x:y * width + x + len(run)] = run
    return width, height, bytes(pixels)


def fill_holes(width, height, pixels):
    """Gives every clear pixel the color of the nearest solid one, so holes do
    not bleed into the edges."""
    filled = bytearray(pixels)
    edge = [i for i, p in enumerate(pixels) if p]
    while edge:
        following = []
        for i in edge:
            x = i % width
            for j in (i - 1 if x else -1, i + 1 if x < width - 1 else -1, i - width, i + width):
                if 0 <= j < len(filled) and not filled[j]:
                    filled[j] = filled[i]
                    following.append(j)
        edge = following
    return bytes(filled)


def write_png(path, width, height, rgb):
    raw = b''.join(b'\0' + rgb[y * width * 3:(y + 1) * width * 3] for y in range(height))

    def chunk(tag, body):
        return struct.pack('>I', len(body)) + tag + body + struct.pack('>I', zlib.crc32(tag + body))

    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 2, 0, 0, 0)) +
                chunk(b'IDAT', zlib.compress(raw, 1)) + chunk(b'IEND', b''))


def read_rgb(path):
    return subprocess.run(['ffmpeg', '-loglevel', 'error', '-i', path, '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'],
                          check=True, capture_output=True).stdout


class Colors:
    """Finds colors of the game's palette."""

    def __init__(self, data, entries):
        offset, _ = entries['VIEW00.PAL']
        self.palette = [tuple((data[offset + i * 3 + c] & 63) * 255 // 63 for c in range(3)) for i in range(256)]
        self.cache = {}

    def nearest(self, color, among):
        """among: a tuple of palette indices to choose from."""
        key = (among, color[0] >> 2, color[1] >> 2, color[2] >> 2)
        found = self.cache.get(key)
        if found is None:
            r, g, b = color
            palette = self.palette

            def distance(i):
                dr, dg, db = palette[i][0] - r, palette[i][1] - g, palette[i][2] - b
                # The last term avoids tints, plain to see in dark greys.
                return 3 * dr * dr + 4 * dg * dg + 2 * db * db + 8 * ((dr - dg) ** 2 + (db - dg) ** 2)

            found = self.cache[key] = min(among, key=distance)
        return found


def interface_name(width, height, pixels):
    value = 0xCBF29CE484222325
    for byte in struct.pack('<HH', width, height) + pixels:
        value = (value ^ byte) * 0x100000001B3 & 0xFFFFFFFFFFFFFFFF
    return 'UI#%016x' % value


class Interface:
    """A picture of the interface; a is its height, b its width."""

    def __init__(self, width, height, pixels, model):
        self.name = interface_name(width, height, pixels)
        self.a, self.b, self.width, self.height = height, width, width, height
        self.upright = pixels
        self.model = model      # None: smoothing alone

    def source(self, palette):
        return Picture(self.name, self.a, self.b, self.width, self.height, self.upright,
                       True, self.model, True).source(palette)

    def smoothed(self, colors, factor, work):
        """The picture enlarged by ffmpeg's xBR, as RGB."""
        path = os.path.join(work, 'plain.png')
        write_png(path, self.width, self.height,
                  b''.join(bytes(colors.palette[p]) for p in self.upright))
        return subprocess.run(['ffmpeg', '-loglevel', 'error', '-i', path, '-vf', 'format=rgb32,xbr=%d' % factor,
                               '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], check=True, capture_output=True).stdout

    def block(self, big, colors):
        w, h, upright, palette = self.width, self.height, self.upright, colors.palette
        among = tuple(range(FIXED_COLORS))
        known = {}
        stride = (w + 2 * PAD) * 4 * 3
        pixels, details = bytearray(), bytearray()
        work = tempfile.mkdtemp(prefix='aaui')
        try:
            for factor in (2, 4):
                step = 4 // factor
                # what the share of the model, if any, goes over
                if self.model == PHOTO:
                    under = b''.join(bytes(palette[upright[(y // factor) * w + x // factor]])
                                     for y in range(h * factor) for x in range(w * factor))
                else:
                    under = self.smoothed(colors, factor, work)
                W, H = w * factor, h * factor
                for x in range(W):
                    column, detail = bytearray(H), bytearray(H * 3)
                    for y in range(H):
                        old = upright[(y // factor) * w + x // factor]
                        if old >= FIXED_COLORS:
                            column[y] = old
                            continue
                        at = (y * W + x) * 3
                        mixed = (under[at], under[at + 1], under[at + 2])
                        if self.model:
                            total = [0, 0, 0]
                            for dy in range(step):
                                p = (PAD * 4 + y * step + dy) * stride + (PAD * 4 + x * step) * 3
                                for dx in range(step):
                                    for c in range(3):
                                        total[c] += big[p + dx * 3 + c]
                            mixed = tuple(int(ART_SHARE * total[c] / (step * step) + (1 - ART_SHARE) * mixed[c] + 0.5)
                                          for c in range(3))
                        key = (mixed[0] >> 2, mixed[1] >> 2, mixed[2] >> 2)
                        found = known.get(key)
                        if found is None:
                            found = known[key] = colors.nearest(mixed, among)
                        column[y] = found
                        for c in range(3):
                            detail[y * 3 + c] = max(-128, min(127, mixed[c] - palette[found][c])) & 255
                    pixels += column
                    details += detail
        finally:
            shutil.rmtree(work, ignore_errors=True)
        return b'', bytes(pixels), bytes(details)


class Picture:
    def __init__(self, name, a, b, width, height, upright, wraps, model, sky=False):
        self.name, self.a, self.b = name, a, b
        self.sky = sky          # solid, all of its colors real; does not repeat
        self.width, self.height, self.upright = width, height, upright
        self.wraps = wraps      # a texture, repeating; otherwise an object
        self.model = model
        # objects only: blended into what is behind them
        self.blends = name.startswith(('OBJS/', 'ICON/'))
        self.outlines = None    # by factor, when made beforehand

    def outline(self, factor):
        """How much of each enlarged pixel the object covers, 0 to 255."""
        w, h, m = self.width, self.height, 2
        W, H = w + 2 * m, h + 2 * m
        shape = bytearray(W * H * 3)
        for y in range(h):
            for x in range(w):
                if self.upright[y * w + x]:
                    at = ((y + m) * W + x + m) * 3
                    shape[at:at + 3] = b'\xff\xff\xff'
        work = tempfile.mkdtemp(prefix='aaicon')
        try:
            path = os.path.join(work, 'shape.png')
            write_png(path, W, H, bytes(shape))
            big = subprocess.run(['ffmpeg', '-loglevel', 'error', '-i', path, '-vf', 'format=rgb32,xbr=%d' % factor,
                                  '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], check=True, capture_output=True).stdout
        finally:
            shutil.rmtree(work, ignore_errors=True)
        return bytes(big[((y + m * factor) * factor * W + x + m * factor) * 3]
                     for y in range(h * factor) for x in range(w * factor))

    def source(self, palette):
        """The picture to enlarge, with its surroundings."""
        w, h = self.width, self.height
        if self.wraps and not self.sky:
            solid = [p for p in self.upright if p]
            average = tuple(sum(palette[p][c] for p in solid) // max(len(solid), 1) for c in range(3))
            rgb = bytearray()
            for y in range(-PAD, h + PAD):
                for x in range(-PAD, w + PAD):
                    p = self.upright[(y % h) * w + (x % w)]
                    rgb += bytes(palette[p] if p else average)
        else:
            filled = self.upright if self.sky else fill_holes(w, h, self.upright)
            rgb = bytearray()
            for y in range(-PAD, h + PAD):
                for x in range(-PAD, w + PAD):
                    rgb += bytes(palette[filled[min(max(y, 0), h - 1) * w + min(max(x, 0), w - 1)]])
        return w + 2 * PAD, h + 2 * PAD, bytes(rgb)

    def block(self, big, colors):
        """The column table, pixels and details, from the 4 times larger
        picture."""
        w, h, upright, palette = self.width, self.height, self.upright, colors.palette
        stride = (w + 2 * PAD) * 4 * 3
        if self.wraps:
            among = tuple(range(0 if self.sky else 1, FIXED_COLORS))
            filled = upright
        else:
            # Only colors the object already has, so that the game can still
            # repaint clothes and the like.
            among = tuple(sorted({p for p in upright if 0 < p < FIXED_COLORS})) or tuple(range(1, FIXED_COLORS))
            filled = fill_holes(w, h, upright)
            solid = [1 if p else 0 for p in upright]
        table, pixels, details, covers = bytearray(), bytearray(), bytearray(), bytearray()

        for factor in (2, 4):
            step = 4 // factor
            n = step * step
            W, H = w * factor, h * factor
            if self.blends:
                outline = self.outlines[factor] if self.outlines else self.outline(factor)
            elif not self.wraps:
                # Round off the outline: half way between solid and clear.
                near = []
                for i in range(H):
                    v = (i + 0.5) / factor - 0.5
                    low = int(v // 1)
                    near.append((max(low, 0), min(low + 1, h - 1), v - low))
            for x in range(W):
                column = bytearray(H)
                detail = bytearray(H * 3)
                cover = bytearray(H)
                sx = x // factor
                if not self.wraps and not self.blends:
                    u = (x + 0.5) / factor - 0.5
                    low = int(u // 1)
                    left, right, fx = low, low + 1, u - low
                    if not any(solid[y * w + sx] for y in range(h)):
                        table += struct.pack('<HHI', 0xFFFF, 0, 0)
                        continue
                for y in range(H):
                    sy = y // factor
                    old = upright[sy * w + sx]
                    if self.blends:
                        if outline[y * W + x] < 6:
                            continue
                        cover[y] = outline[y * W + x]
                        old = filled[sy * w + sx] or among[0]
                    elif not self.wraps:
                        top, bottom, fy = near[y]
                        covered = 0.0
                        for row, wy in ((top, 1 - fy), (bottom, fy)):
                            if left >= 0:
                                covered += solid[row * w + left] * (1 - fx) * wy
                            if right < w:
                                covered += solid[row * w + right] * fx * wy
                        if covered < 0.5:
                            continue
                        old = filled[sy * w + sx]
                    if (old == 0 and not self.sky) or old >= FIXED_COLORS:
                        # holes and animated colors stay as they were
                        column[y] = old
                        continue
                    r = g = b = 0
                    for dy in range(step):
                        p = (PAD * 4 + y * step + dy) * stride + (PAD * 4 + x * step) * 3
                        for dx in range(step):
                            r += big[p + dx * 3]
                            g += big[p + dx * 3 + 1]
                            b += big[p + dx * 3 + 2]
                    base = palette[old]
                    mixed = (int(AI_SHARE * r / n + (1 - AI_SHARE) * base[0] + 0.5),
                             int(AI_SHARE * g / n + (1 - AI_SHARE) * base[1] + 0.5),
                             int(AI_SHARE * b / n + (1 - AI_SHARE) * base[2] + 0.5))
                    found = column[y] = colors.nearest(mixed, among)
                    q = palette[found]
                    for c in range(3):
                        detail[y * 3 + c] = max(-128, min(127, mixed[c] - q[c])) & 255
                if self.wraps:
                    pixels += column
                    details += detail
                    continue
                used = [y for y in range(H) if column[y]]
                if not used:
                    table += struct.pack('<HHI', 0xFFFF, 0, 0)
                    continue
                first, last = used[0], used[-1]
                table += struct.pack('<HHI', first, last, len(pixels))
                pixels += column[first:last + 1]
                details += detail[first * 3:(last + 1) * 3]
                if self.blends:
                    covers += cover[first:last + 1]
        return bytes(table), bytes(pixels), bytes(details + covers)


class Icon(Picture):
    """An object as the interface shows it."""

    def block(self, big, colors):
        w, h, upright, palette = self.width, self.height, self.upright, colors.palette
        stride = (w + 2 * PAD) * 4 * 3
        among = tuple(sorted({p for p in upright if 0 < p < FIXED_COLORS})) or tuple(range(1, FIXED_COLORS))
        table, pixels, details, covers = bytearray(), bytearray(), bytearray(), bytearray()
        filled = fill_holes(w, h, upright)
        for factor in (2, 4):
            step = 4 // factor
            W, H = w * factor, h * factor
            outline = self.outlines[factor] if self.outlines else self.outline(factor)
            for x in range(W):
                column, detail, cover = bytearray(H), bytearray(H * 3), bytearray(H)
                for y in range(H):
                    if outline[y * W + x] < 6:
                        continue
                    cover[y] = outline[y * W + x]
                    old = filled[(y // factor) * w + x // factor] or among[0]
                    if old >= FIXED_COLORS:
                        column[y] = old
                        continue
                    total = [0, 0, 0]
                    for dy in range(step):
                        p = (PAD * 4 + y * step + dy) * stride + (PAD * 4 + x * step) * 3
                        for dx in range(step):
                            for c in range(3):
                                total[c] += big[p + dx * 3 + c]
                    mixed = tuple(int(ICON_SHARE * total[c] / (step * step) +
                                      (1 - ICON_SHARE) * palette[old][c] + 0.5) for c in range(3))
                    found = column[y] = colors.nearest(mixed, among)
                    for c in range(3):
                        detail[y * 3 + c] = max(-128, min(127, mixed[c] - palette[found][c])) & 255
                used = [y for y in range(H) if column[y]]
                if not used:
                    table += struct.pack('<HHI', 0xFFFF, 0, 0)
                    continue
                first, last = used[0], used[-1]
                table += struct.pack('<HHI', first, last, len(pixels))
                pixels += column[first:last + 1]
                details += detail[first * 3:(last + 1) * 3]
                covers += cover[first:last + 1]
        return bytes(table), bytes(pixels), bytes(details + covers)


def is_shown_in_interface(name):
    """Items (and what else can be carried) and the equipment figure."""
    _, kind, number = name.split('/')
    return number == '32000' or int(kind) < 500 or 800 <= int(kind) < 1000


def find_pictures(data, entries):
    found = []
    interface = {}
    for name, (offset, size) in entries.items():
        if '/' not in name:
            sizes = texture_size(data, offset, size)
            if sizes:
                a, b = sizes
                pixels = data[offset + 4:offset + 4 + a * b]
                # stored sideways: b columns of a pixels
                upright = bytes(pixels[x * a + y] for y in range(a) for x in range(b))
                found.append(Picture(name, a, b, b, a, upright, True, DRAWING))
        elif name.startswith('UI/') and not NOT_UI.match(name) and size > 4:
            width, height = struct.unpack_from('<HH', data, offset)
            if width and height and size == 4 + width * height:
                model = PHOTO if PORTRAIT.match(name) else DRAWING if ART.match(name) else None
                picture = Interface(width, height, data[offset + 4:offset + size], model)
                if picture.model or picture.name not in interface:
                    interface[picture.name] = picture
        elif name.startswith('BACKDROP/'):
            width, height = struct.unpack_from('<HH', data, offset)
            upright = data[offset + 4:offset + 4 + width * height]
            found.append(Picture(name, height, width, width, height, upright, True, DRAWING, True))
        elif name.startswith('WEAPONS/') and not name.endswith('/Info'):
            width, height, upright = overlay_pixels(data, offset, size)
            found.append(Picture(name, height, width, width, height, upright, False, DRAWING))
        elif name.startswith('OBJS/') and not name.endswith('/Info'):
            decoded = object_pixels(data, offset, size)
            if decoded:
                width, height, upright = decoded
                model = PHOTO if is_creature(int(name.split('/')[1])) else DRAWING
                found.append(Picture(name, height, width, width, height, upright, False, model))
                if is_shown_in_interface(name):
                    found.append(Icon('ICON' + name[4:], height, width, width, height, upright, False, PHOTO))
    found += interface.values()
    found.sort(key=lambda p: p.name.encode('latin-1'))
    return found


def main():
    if len(sys.argv) != 2 or not os.path.isfile(sys.argv[1]):
        sys.exit(__doc__)
    esrgan = os.path.abspath(sys.argv[1])
    if not shutil.which('ffmpeg'):
        sys.exit('ffmpeg is not on the PATH')

    data, entries = read_resources()
    colors = Colors(data, entries)
    pictures = find_pictures(data, entries)
    print(len(pictures), 'pictures,', sum(1 for p in pictures if p.model == PHOTO), 'with the photo model', flush=True)

    work = tempfile.mkdtemp(prefix='aahd')
    try:
        for model in (DRAWING, PHOTO):
            os.makedirs(os.path.join(work, 'in', model))
            os.makedirs(os.path.join(work, 'out', model))
        for number, picture in enumerate(pictures):
            if not picture.model:
                continue
            width, height, rgb = picture.source(colors.palette)
            write_png(os.path.join(work, 'in', picture.model, '%05d.png' % number), width, height, rgb)
        for model in (DRAWING, PHOTO):
            print('Enlarging with', model, flush=True)
            subprocess.run([esrgan, '-i', os.path.join(work, 'in', model), '-o', os.path.join(work, 'out', model),
                            '-n', model, '-s', '4', '-f', 'png', '-m', os.path.join(os.path.dirname(esrgan), 'models')],
                           check=True, capture_output=True)

        print('Outlining...', flush=True)
        blended = [p for p in pictures if getattr(p, 'blends', False)]
        with ThreadPoolExecutor(os.cpu_count()) as pool:
            for picture, made in zip(blended, pool.map(lambda p: {2: p.outline(2), 4: p.outline(4)}, blended)):
                picture.outlines = made

        print('Converting...', flush=True)
        records = bytearray()
        with open(OUTPUT + '.new', 'wb') as f:
            at = 12 + RECORD * len(pictures)
            f.seek(at)
            for number, picture in enumerate(pictures):
                big = (read_rgb(os.path.join(work, 'out', picture.model, '%05d.png' % number))
                       if picture.model else None)
                table, pixels, details = picture.block(big, colors)
                f.write(table + pixels + details)
                records += struct.pack('<32sHHIII', picture.name.encode('latin-1'), picture.a, picture.b,
                                       at, len(table), len(pixels))
                at += len(table) + len(pixels) + len(details)
                if number % 500 == 499:
                    print(' ', number + 1, flush=True)
            assert at < 2 ** 31
            f.seek(0)
            f.write(b'AAHD6\0\0\0' + struct.pack('<I', len(pictures)) + records)
        os.replace(OUTPUT + '.new', OUTPUT)
        print('Wrote', OUTPUT, os.path.getsize(OUTPUT), 'bytes')
    finally:
        shutil.rmtree(work, ignore_errors=True)


if __name__ == '__main__':
    main()
