#!/usr/bin/env python3
"""Builds Exe/NEWART.DAT: a picture of its own for each new object of
Include/LOOTDATA.H, made from the Dungeon Crawl Stone Soup icons in Art/dcss
(CC0, see Art/dcss/README.md) in the game's colors.  The game's own data is
only read.  Needs what tools/hd_textures.py needs (Real-ESRGAN and ffmpeg)
and Pillow.  Run again after adding objects.

    python tools/new_icons.py path/to/realesrgan-ncnn-vulkan.exe

File layout, little endian: "AAART2\\0\\0", u32 count (one record per line of
the table, in its order), then per record u32 picture offset, u32 picture
size, and twice (the object, then the object in the interface) u32 block
offset, u32 table size, u32 color size.  A picture is laid out like the object
pictures of PICS.RES: u16 height, u16 width, per column u16 offset from the
start, u8 first row, u8 last row (255 first if empty), then the pixels.  A
block holds the copies twice and four times that size, laid out like the
object blocks of HDART.DAT (see tools/hd_textures.py).  The object's are made
the way the game's are, starting from the icon at its own size, which has more
detail than the picture; the interface's are the icon brought straight to each
size, which keeps small things like gems and chains bright.
"""
import colorsys
import csv
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

from PIL import Image

import hd_textures as h

ROOT = h.ROOT
ART = os.path.join(ROOT, 'Art', 'dcss')
OUTPUT = os.path.join(ROOT, 'Exe', 'NEWART.DAT')
FIXED = h.FIXED_COLORS
PAD = h.PAD
RECORD = 32

# The icons for each kind of object, plainest first: the harder the
# difficulty that first gives an object, the further along its list.
POOLS = {
    'dagger': 'dagger dagger3 dagger6 dagger7 urand_morg urand_spriggans_knife urand_knife_of_accuracy '
              'urand_chilly_death spwpn_vampires_tooth urand_gyre',
    'short': 'short_sword1 short_sword2 short_sword3 falchion1 falchion2 falchion3 cutlass1 cutlass3 cutlass4 '
             'scimitar1 rapier1 rapier2 rapier3 scimitar3 katana1 katana2 urand_cutlass urand_katana '
             'spwpn_sword_of_zonguldrok urand_arc_blade urand_flaming_death',
    'long': 'long_sword1 long_sword3 long_sword5 long_sword6 long_sword7 greatsword1 greatsword3 claymore '
            'claymore2 claymore3 golden_sword claymore_blessed urand_bloodbane urand_doom_knight '
            'spwpn_sword_of_power spwpn_sword_of_cerebov urand_jihad urand_wyrmbane urand_plutonium',
    'axe': 'hand_axe1 hand_axe2 hand_axe3 war_axe4 war_axe5 war_axe6 broad_axe4 broad_axe5 broad_axe6 '
           'battle_axe4 battle_axe5 battle_axe6 urand_arga spwpn_wrath_of_trog urand_axe_of_woe',
    'mace': 'mace1 mace2 mace3 flail1 flail2 hammer1 morningstar1 morningstar2 mace_large1 mace_large2 '
            'hammer2 eveningstar1 eveningstar2 spiked_flail1 spiked_flail3 hammer3 urand_eos urand_order '
            'spwpn_sceptre_of_torment urand_undeadhunter urand_skullcrusher spwpn_mace_of_variability',
    'staff': 'quarterstaff quarterstaff2 quarterstaff3 staff00 staff01 staff02 staff03 staff04 staff05 staff06 '
             'staff07 staff08 staff09 urand_elemental spwpn_staff_of_olgreb spwpn_majin spwpn_wucad_mu '
             'urand_octopus_king spwpn_sceptre_of_asmodeus urand_firestarter urand_brilliance '
             'spwpn_staff_of_dispater',
    'bow': 'hand_crossbow hand_crossbow2 hand_crossbow3 arbalest1 arbalest2 arbalest3 urand_sniper urand_hellfire',
    'hood': 'hat1 cap1 hat2 hat3 cornuthaum urand_pondering urand_alchemist urand_high_council',
    'coif': 'elven_leather_helm urand_bear helmet1 helmet2 helmet_ego1 helmet_ego2 helmet_ego3 helmet_ego4 '
            'urand_dragonmask',
    'helm': 'helmet3 helmet4 helmet5 plumed_helmet helmet_art1 helmet_art2 helmet_art3 urand_dyrovepreva '
            'urand_eternal_torment',
    'robe': 'robe1 robe2 robe_ego1 robe_ego2 robe_art1 robe_art2 urand_vines urand_augmentation urand_clouds '
            'urand_misfortune urand_night',
    'mail': 'leather_armour1 ring_mail1 ring_mail2 ring_mail3 scale_mail1 scale_mail2 scale_mail3 urand_lear '
            'urand_kryias urand_salamander urand_faerie',
    'plate': 'plate1 orcish_plate2 quicksilver_dragon_scale_mail silver_dragon_scale_mail ice_dragon_armour '
             'shadow_dragon_scale_mail pearl_dragon_armour gold_dragon_armour urand_orange_crystal urand_zhor '
             'urand_maxwell urand_dragon_king',
    'wraps': 'glove1 glove2 urand_fencer',
    'bracer': 'glove1 glove2 glove4',
    'gauntlet': 'glove4 gauntlet1 glove3 glove5 urand_war',
    'leggings': 'boots1_brown boots3_stripe boots4_green',
    'chausses': 'boots1_brown boots3_stripe boots2_jackboots',
    'greaves': 'boots_iron2 boots2_jackboots urand_assassin',
    'ring': 'ruby tourmaline urand_shadows urand_octoring',
    'amulet': 'bone_gray cylinder_gray stone1_cyan stone1_green stone1_pink stone2_blue stone2_green stone2_red '
              'stone3_blue stone3_green stone3_magenta celtic_blue celtic_red celtic_yellow crystal_green '
              'crystal_red crystal_white cameo_blue cameo_orange eye_cyan eye_green eye_magenta penta_green '
              'penta_orange ring_cyan ring_green ring_red face1_gold face2 urand_finger urand_cekugob '
              'urand_four_winds urand_vitality urand_brooch_of_shielding urand_bloodlust urand_air',
}
# Longest side of the picture, in pixels of the game.
SIZES = {'dagger': 20, 'short': 24, 'long': 26, 'axe': 24, 'mace': 25, 'staff': 26, 'bow': 28,
         'hood': 18, 'coif': 17, 'helm': 17, 'robe': 24, 'mail': 23, 'plate': 24, 'wraps': 17,
         'bracer': 17, 'gauntlet': 19, 'leggings': 19, 'chausses': 19, 'greaves': 20, 'ring': 9, 'amulet': 14}
ARMOUR = {700: 'hood', 701: 'robe', 702: 'wraps', 703: 'leggings', 704: 'coif', 705: 'mail', 706: 'bracer',
          707: 'chausses', 708: 'helm', 709: 'plate', 710: 'gauntlet', 711: 'greaves'}
WEAPON = {'daga': 'dagger', 'espada corta': 'short', 'espada larga': 'long', 'hacha': 'axe', 'maza': 'mace',
          'baston': 'staff'}
# Turns of the color wheel, and brightness, for using an icon again.
VARIANTS = [(0, 1.0), (150, 1.0), (265, 1.0), (60, 1.0), (205, 1.0), (320, 1.0), (105, 1.0), (30, .72),
            (180, .72), (290, .72), (0, .72), (230, 1.2), (85, 1.2), (335, 1.2), (125, .72), (45, 1.2)]


def objects():
    """(difficulty rank, model, kind) of every line of the table."""
    row = re.compile(r'\{\s*(\w+),\s*\d+,\s*\d+,\s*(\d+),\s*KIND_(\w+),')
    ranks = {'HARD_ITEMS': 1, 'EXPERT_ITEMS': 2, 'BRUTAL_ITEMS': 3}
    found = []
    with open(os.path.join(ROOT, 'Include', 'LOOTDATA.H'), encoding='latin-1') as f:
        for line in f:
            m = row.search(line)
            if m:
                rank = ranks[m[1]] if m[1] in ranks else int(m[1]) + 3
                found.append((rank, int(m[2]), m[3]))
    return found


def pool_of(model, kind, classes):
    if kind == 'BOW':
        return 'bow'
    if kind == 'JEWEL':
        return 'ring' if model < 600 else 'amulet'
    if kind == 'ARMOR':
        return ARMOUR[model]
    return WEAPON[classes[model]]


def choose(table):
    """(pool, icon, variant) for every object."""
    with open(os.path.join(ROOT, 'plan', 'objetos.csv'), encoding='utf-8-sig') as f:
        classes = {int(r['id']): r['subclase'] for r in csv.DictReader(f, delimiter=';')}
    kinds = [pool_of(model, kind, classes) for _, model, kind in table]
    chosen = [None] * len(table)
    for pool, text in POOLS.items():
        icons = text.split()
        members = sorted((i for i, k in enumerate(kinds) if k == pool), key=lambda i: (table[i][0], i))
        used = {}
        for place, i in enumerate(members):
            icon = icons[place * len(icons) // len(members)]
            used[icon] = used.get(icon, -1) + 1
            chosen[i] = (pool, icon, used[icon])
            assert used[icon] < len(VARIANTS), (pool, icon)
    assert all(chosen)
    return chosen


def find_art():
    found = {}
    for folder, _, files in os.walk(ART):
        for name in files:
            if name.endswith('.png'):
                assert name[:-4] not in found, name
                found[name[:-4]] = os.path.join(folder, name)
    return found


def recolored(image, variant):
    turn, light = VARIANTS[variant]
    if (turn, light) == (0, 1.0):
        return image
    out = []
    for r, g, b, a in image.getdata():
        hue, sat, value = colorsys.rgb_to_hsv(r / 255, g / 255, b / 255)
        if a and value > .12:
            if sat < .18:
                if turn:                            # greys take on a tint
                    hue, sat = (turn + 15) / 360, .30
            else:
                hue = (hue + turn / 360) % 1
            value = min(1.0, value * light)
        out.append(tuple(int(c * 255 + .5) for c in colorsys.hsv_to_rgb(hue, sat, value)) + (a,))
    result = Image.new('RGBA', image.size)
    result.putdata(out)
    return result


def sized(native, width, height):
    """The picture at a size, each pixel the mean of the area it covers."""
    big = native.resize((native.width * 8, native.height * 8), Image.NEAREST)
    return list(big.convert('RGBa').resize((width, height), Image.BOX).convert('RGBA').getdata())


class Maker:
    def __init__(self):
        data, entries = h.read_resources()
        self.colors = h.Colors(data, entries)
        self.among = tuple(range(1, FIXED))

    def pixel(self, r, g, b):
        return self.colors.nearest((r, g, b), self.among)

    def picture(self, native, width, height):
        """The picture the game draws, and its pixels row by row."""
        upright = bytearray(width * height)
        for i, (r, g, b, a) in enumerate(sized(native, width, height)):
            if a >= 110:
                upright[i] = self.pixel(r, g, b)
        table, body = bytearray(), bytearray()
        start = 4 + 4 * width
        for x in range(width):
            column = upright[x::width]
            used = [y for y in range(height) if column[y]]
            if not used:
                table += struct.pack('<HBB', 0, 255, 0)
                continue
            table += struct.pack('<HBB', start + len(body), used[0], used[-1])
            body += bytes(column[used[0]:used[-1] + 1])
        assert start + len(body) < 0x10000
        return struct.pack('<HH', height, width) + bytes(table) + bytes(body), bytes(upright)

    def crisp(self, native, width, height):
        """The interface's block: table, pixels, and details and covers."""
        table, pixels, details, covers = bytearray(), bytearray(), bytearray(), bytearray()
        for factor in (2, 4):
            W, H = width * factor, height * factor
            data = sized(native, W, H)
            for x in range(W):
                column, detail, cover = bytearray(H), bytearray(3 * H), bytearray(H)
                for y, (r, g, b, a) in enumerate(data[x::W]):
                    if a < 24:
                        continue
                    column[y] = self.pixel(r, g, b)
                    cover[y] = a
                    for c, wanted in enumerate((r, g, b)):
                        detail[3 * y + c] = max(-128, min(127, wanted - self.colors.palette[column[y]][c])) & 255
                used = [y for y in range(H) if column[y]]
                if not used:
                    table += struct.pack('<HHI', 0xFFFF, 0, 0)
                    continue
                first, last = used[0], used[-1]
                table += struct.pack('<HHI', first, last, len(pixels))
                pixels += column[first:last + 1]
                details += detail[3 * first:3 * (last + 1)]
                covers += cover[first:last + 1]
        return bytes(table), bytes(pixels), bytes(details + covers)

    def at_own_size(self, native):
        """The icon as hd_textures.py takes a picture."""
        upright = bytes(self.pixel(r, g, b) if a >= 110 else 0 for r, g, b, a in native.getdata())
        return h.Picture('OBJS/', native.height, native.width, native.width, native.height, upright, False, h.DRAWING)


def enlarge(esrgan, work, model, pictures):
    """The pictures, with their surroundings, four times larger."""
    source, made = os.path.join(work, model, 'in'), os.path.join(work, model, 'out')
    os.makedirs(source)
    os.makedirs(made)
    for number, picture in enumerate(pictures):
        h.write_png(os.path.join(source, '%05d.png' % number), *picture.source(COLORS.palette))
    subprocess.run([esrgan, '-i', source, '-o', made, '-n', model, '-s', '4', '-f', 'png',
                    '-m', os.path.join(os.path.dirname(esrgan), 'models')], check=True, capture_output=True)
    for number, picture in enumerate(pictures):
        image = Image.open(os.path.join(made, '%05d.png' % number)).convert('RGB')
        yield image.crop((PAD * 4, PAD * 4, (PAD + picture.width) * 4, (PAD + picture.height) * 4))


def surrounded(image, width, height):
    """An enlarged picture brought to four times a size, placed as
    hd_textures.py expects it."""
    canvas = Image.new('RGB', ((width + 2 * PAD) * 4, (height + 2 * PAD) * 4))
    canvas.paste(image.resize((width * 4, height * 4), Image.BOX), (PAD * 4, PAD * 4))
    return canvas.tobytes()


def main():
    global COLORS
    if len(sys.argv) != 2 or not os.path.isfile(sys.argv[1]):
        sys.exit(__doc__)
    esrgan = os.path.abspath(sys.argv[1])
    if not shutil.which('ffmpeg'):
        sys.exit('ffmpeg is not on the PATH')
    table = objects()
    chosen = choose(table)
    art = find_art()
    missing = sorted({icon for _, icon, _ in chosen if icon not in art})
    if missing:
        sys.exit('missing from Art/dcss: ' + ' '.join(missing))
    maker = Maker()
    COLORS = maker.colors
    keys = list(dict.fromkeys(chosen))
    natives, sizes = [], []
    for pool, icon, variant in keys:
        native = Image.open(art[icon]).convert('RGBA')
        native = recolored(native.crop(native.getbbox()), variant)
        scale = min(1.0, SIZES[pool] / max(native.size))
        natives.append(native)
        sizes.append((max(1, int(native.width * scale + .5)), max(1, int(native.height * scale + .5))))
    own = [maker.at_own_size(native) for native in natives]
    with ThreadPoolExecutor(os.cpu_count()) as pool:
        shapes = list(pool.map(lambda p: p.outline(4), own))
    work = tempfile.mkdtemp(prefix='aanew')
    try:
        drawn = list(enlarge(esrgan, work, h.DRAWING, own))
    finally:
        shutil.rmtree(work, ignore_errors=True)

    made = {}
    body = bytearray()
    start = 12 + RECORD * len(table)

    def add(data):
        at = start + len(body)
        body.extend(data)
        body.extend(bytes(-len(body) % 4))
        return at

    for key, native, (width, height), shape, large in zip(keys, natives, sizes, shapes, drawn):
        picture, upright = maker.picture(native, width, height)
        shape = Image.frombytes('L', (native.width * 4, native.height * 4), shape)
        record = struct.pack('<II', add(picture), len(picture))
        copy = h.Picture('OBJS/', height, width, width, height, upright, False, h.DRAWING)
        copy.outlines = {f: shape.resize((width * f, height * f), Image.BOX).tobytes() for f in (2, 4)}
        for columns, pixels, rest in (copy.block(surrounded(large, width, height), maker.colors),
                                      maker.crisp(native, width, height)):
            record += struct.pack('<III', add(columns + pixels + rest), len(columns), len(pixels))
        made[key] = record
    records = b''.join(made[key] for key in chosen)
    with open(OUTPUT, 'wb') as f:
        f.write(b'AAART2\0\0' + struct.pack('<I', len(table)) + records + body)
    print(len(table), 'objects,', len(made), 'pictures,', os.path.getsize(OUTPUT), 'bytes')


if __name__ == '__main__':
    main()
