#!/usr/bin/env python3
"""Builds Exe/HDART.DAT: the wall, floor and ceiling textures of PICS.RES
enlarged with Real-ESRGAN, in the game's own 256 colors.  The original data
is only read.

    python tools/hd_textures.py path/to/realesrgan-ncnn-vulkan.exe

Real-ESRGAN: https://github.com/xinntao/Real-ESRGAN/releases (the
"realesrgan-ncnn-vulkan" package).  ffmpeg must be on the PATH.

File layout, little endian: "AAHD2\\0\\0\\0", u32 count, then per texture
(sorted by name) char name[14], u16 a, u16 b, u32 offset; then one block per
texture.  a and b are the two sizes in the picture's header.  Pixels are
stored like the original ones, b runs of a bytes, 2 and 4 times larger: first
both sizes in the game's colors, then both again as three signed bytes per
pixel, what to add to that color to get the true one.
"""
import os
import shutil
import struct
import subprocess
import sys
import tempfile
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PICS = os.path.join(ROOT, 'Exe', 'PICS.RES')
OUTPUT = os.path.join(ROOT, 'Exe', 'HDART.DAT')
MODEL = 'realesrgan-x4plus-anime'
AI_SHARE = 0.7      # the rest is the original, to keep some of its grain
PAD = 8             # context around each texture, taken from its repetition
FIXED_COLORS = 224  # from here on the game changes the colors while running


def read_resources():
    """Returns the file and {name: (offset, size)} of its top directory."""
    data = open(PICS, 'rb').read()
    magic, index, _, count = struct.unpack_from('<4sIIH', data, 0)
    assert magic == b'Res!'
    entries = {}
    for i in range(count):
        e = index + 39 * i
        name = data[e + 4:e + 18].split(b'\0')[0].decode('latin-1')
        offset, size = struct.unpack_from('<II', data, e + 18)
        if data[e + 28] & 0xF0 == 0:
            entries[name] = (offset, size)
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


def write_png(path, width, height, rgb):
    raw = b''.join(b'\0' + rgb[y * width * 3:(y + 1) * width * 3] for y in range(height))

    def chunk(tag, body):
        return struct.pack('>I', len(body)) + tag + body + struct.pack('>I', zlib.crc32(tag + body))

    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 2, 0, 0, 0)) +
                chunk(b'IDAT', zlib.compress(raw)) + chunk(b'IEND', b''))


def read_rgb(path):
    return subprocess.run(['ffmpeg', '-loglevel', 'error', '-i', path, '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'],
                          check=True, capture_output=True).stdout


def main():
    if len(sys.argv) != 2 or not os.path.isfile(sys.argv[1]):
        sys.exit(__doc__)
    esrgan = os.path.abspath(sys.argv[1])
    if not shutil.which('ffmpeg'):
        sys.exit('ffmpeg is not on the PATH')

    data, entries = read_resources()
    offset, _ = entries['VIEW00.PAL']
    palette = [tuple((data[offset + i * 3 + c] & 63) * 255 // 63 for c in range(3)) for i in range(256)]
    nearest_cache = {}

    def nearest(r, g, b):
        key = (r >> 2, g >> 2, b >> 2)
        found = nearest_cache.get(key)
        if found is None:
            def distance(i):
                dr, dg, db = palette[i][0] - r, palette[i][1] - g, palette[i][2] - b
                # The last term avoids tints, plain to see in dark greys.
                return 3 * dr * dr + 4 * dg * dg + 2 * db * db + 8 * ((dr - dg) ** 2 + (db - dg) ** 2)

            found = min(range(1, FIXED_COLORS), key=distance)
            nearest_cache[key] = found
        return found

    textures = []
    for name in sorted(entries, key=lambda n: n.encode('latin-1')):
        offset, size = entries[name]
        found = texture_size(data, offset, size)
        if found:
            textures.append((name, found[0], found[1], data[offset + 4:offset + 4 + found[0] * found[1]]))
    print(len(textures), 'textures')

    work = tempfile.mkdtemp(prefix='aahd')
    source, result = os.path.join(work, 'in'), os.path.join(work, 'out')
    os.makedirs(source)
    os.makedirs(result)
    try:
        for number, (name, a, b, pixels) in enumerate(textures):
            # The picture is stored sideways: b columns of a pixels.
            width, height = b, a
            upright = [pixels[x * a + y] for y in range(height) for x in range(width)]
            # Color 0 is a hole.  Give holes the color around them, so it does
            # not bleed into the edges.
            solid = [p for p in upright if p]
            average = tuple(sum(palette[p][c] for p in solid) // max(len(solid), 1) for c in range(3))
            rgb = bytearray()
            for y in range(-PAD, height + PAD):
                for x in range(-PAD, width + PAD):
                    p = upright[(y % height) * width + (x % width)]
                    rgb += bytes(palette[p] if p else average)
            write_png(os.path.join(source, '%04d.png' % number), width + 2 * PAD, height + 2 * PAD, bytes(rgb))

        print('Enlarging with Real-ESRGAN...', flush=True)
        subprocess.run([esrgan, '-i', source, '-o', result, '-n', MODEL, '-s', '4', '-f', 'png',
                        '-m', os.path.join(os.path.dirname(esrgan), 'models')], check=True, capture_output=True)

        print('Converting to the colors of the game...', flush=True)
        with open(OUTPUT + '.new', 'wb') as f:
            at = 12 + 22 * len(textures)
            f.write(b'AAHD2\0\0\0' + struct.pack('<I', len(textures)))
            for name, a, b, _ in textures:
                f.write(struct.pack('<14sHHI', name.encode('latin-1'), a, b, at))
                at += 80 * a * b
            for number, (name, a, b, pixels) in enumerate(textures):
                width, height = b, a
                big = read_rgb(os.path.join(result, '%04d.png' % number))
                stride = (width + 2 * PAD) * 4 * 3
                colors, details = [], []
                for factor in (2, 4):
                    step = 4 // factor
                    n = step * step
                    W, H = width * factor, height * factor
                    out = bytearray(W * H)
                    detail = bytearray(W * H * 3)
                    for x in range(W):
                        for y in range(H):
                            old = pixels[(x // factor) * a + (y // factor)]
                            if old == 0 or old >= FIXED_COLORS:
                                # holes and animated colors stay as they were
                                out[x * H + y] = old
                                continue
                            r = g = bl = 0
                            for dy in range(step):
                                p = (PAD * 4 + y * step + dy) * stride + (PAD * 4 + x * step) * 3
                                for dx in range(step):
                                    r += big[p + dx * 3]
                                    g += big[p + dx * 3 + 1]
                                    bl += big[p + dx * 3 + 2]
                            base = palette[old]
                            mixed = (int(AI_SHARE * r / n + (1 - AI_SHARE) * base[0] + 0.5),
                                     int(AI_SHARE * g / n + (1 - AI_SHARE) * base[1] + 0.5),
                                     int(AI_SHARE * bl / n + (1 - AI_SHARE) * base[2] + 0.5))
                            found = nearest(*mixed)
                            out[x * H + y] = found
                            q = palette[found]
                            d = (x * H + y) * 3
                            for c in range(3):
                                detail[d + c] = max(-128, min(127, mixed[c] - q[c])) & 255
                    colors.append(bytes(out))
                    details.append(bytes(detail))
                for part in colors + details:
                    f.write(part)
                if number % 40 == 39:
                    print(' ', number + 1, flush=True)
        os.replace(OUTPUT + '.new', OUTPUT)
        print('Wrote', OUTPUT, os.path.getsize(OUTPUT), 'bytes')
    finally:
        shutil.rmtree(work, ignore_errors=True)


if __name__ == '__main__':
    main()
