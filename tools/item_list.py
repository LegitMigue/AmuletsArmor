#!/usr/bin/env python3
"""Writes plan/objetos.csv and plan/OBJETOS.md: every item of the game with its
numbers, as a base for balancing new ones.  The data is only read.

    python tools/item_list.py

An item is described by INVDESC/DESnnnnn.  nnnnn is the object type plus 4096
times its colour, which for equipment means its material.  Weight and value
come from OBJS/ttttt/Info, adjusted by material as OBJECT.C does; names from
OBJDESC2.  Shop stock and monster treasure are read from the sources.
"""
import csv
import os
import re
import struct
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hd_textures as h

ROOT = h.ROOT
MATERIALS = ['', 'madera', 'oxidado', 'bronce', 'hierro', 'plata', 'acero', 'acero templado', 'mithril',
             'obsidiana', 'pirinio', 'adamantio', '?12', '?13', '?14', '?15']
WEIGHT = [100, 100, 100, 125, 100, 100, 100, 125, 50, 100, 75, 50, 100, 100, 100, 100]
VALUE = [100, 5, 25, 50, 100, 150, 200, 300, 400, 600, 800, 1200, 100, 100, 100, 100]
TYPES = ['arma', 'armadura', 'amuleto', 'anillo', 'pocion', 'varita', 'pergamino', 'comida', 'potenciador',
         'cosa', 'moneda', 'virote', 'carcaj']
SUBTYPES = {
    0: ['ninguno', 'hacha', 'daga', 'espada larga', 'espada corta', 'maza', 'baston', 'ballesta', 'varita'],
    1: ['ninguno', 'brazales tela', 'brazales malla', 'brazales placas', 'perneras tela', 'perneras malla',
        'perneras placas', 'casco tela', 'casco malla', 'casco placas', 'peto tela', 'peto malla', 'peto placas',
        'escudo'],
    9: ['runa', 'llave', 'cosa'],
    10: ['cobre', 'plata', 'oro', 'platino', 'cinco'],
    11: ['normal', 'veneno', 'perforante', 'fuego', 'electrico', 'drenaje', 'acido'],
    12: ['normal', 'veneno', 'perforante', 'fuego', 'electrico', 'drenaje', 'acido'],
}
CLASSES = ['Ciudadano', 'Caballero', 'Mago', 'Brujo', 'Sacerdote', 'Picaro', 'Arquero', 'Marinero', 'Paladin',
           'Mercenario', 'Magico']
TRIGGERS = ['', 'al coger', 'al usar', 'al equipar', 'al quitar', 'al soltar', 'al lanzar']


def enum_names(header, last):
    """The names of the enum in a header that ends with the given name."""
    text = open(os.path.join(ROOT, 'Include', header), encoding='latin-1').read()
    text = re.sub(r'//[^\n]*|/\*.*?\*/', '', text, flags=re.S)
    for body in re.findall(r'enum\s*\{([^}]*)\}', text):
        names = [n.split('=')[0].strip() for n in body.split(',') if n.strip()]
        if names and names[-1] == last:
            return names
    raise SystemExit('enum %s not found in %s' % (last, header))


EFFECTS = enum_names('EFFECT.H', 'EFFECT_UNKNOWN')
PLAYER_EFFECTS = enum_names('EFFECT.H', 'PLAYER_EFFECT_UNKNOWN')
MISSILES = enum_names('EFFECT.H', 'EFFECT_MISSILE_UNKNOWN')


def short(name, *prefixes):
    for p in prefixes:
        name = name.replace(p, '')
    return name.lower().replace('_', ' ')


def signed(value, bits):
    return value - (1 << bits) if value >= 1 << (bits - 1) else value


def describe(effect, a, b, c):
    name = EFFECTS[effect] if effect < len(EFFECTS) else 'EFFECT_%d' % effect
    word = short(name, 'EFFECT_')
    if name == 'EFFECT_ADD_PLAYER_EFFECT':
        which = short(PLAYER_EFFECTS[a], 'PLAYER_EFFECT_') if a < len(PLAYER_EFFECTS) else str(a)
        return 'estado %s (duracion %d, potencia %d)' % (which, b, signed(c, 16))
    if name == 'EFFECT_CREATE_PROJECTILE':
        which = short(MISSILES[a], 'EFFECT_MISSILE_', 'EFFECT_') if a < len(MISSILES) else str(a)
        return 'proyectil %s (%d, %d)' % (which, b, c)
    if name.startswith(('EFFECT_MOD_PLAYER', 'EFFECT_TAKE_', 'EFFECT_PLAYER_LEAP')) and name != 'EFFECT_TAKE_COIN':
        return '%s %+d' % (word, signed(c, 16))
    return '%s (%d, %d, %d)' % (word, a, b, c)


def shop_stock():
    """Object ids each source file puts in a shop."""
    found = {}
    for file in sorted(os.listdir(os.path.join(ROOT, 'Source'))):
        if not file.upper().endswith('.C'):
            continue
        text = open(os.path.join(ROOT, 'Source', file), encoding='latin-1').read()
        text = re.sub(r'//[^\n]*|/\*.*?\*/', '', text, flags=re.S)
        for number in re.findall(r'\bStoreAddItem\s*\(\s*(\d+)\s*,', text):
            found.setdefault(int(number), set()).add(file[:-2].upper())
    return found


def treasure_ids():
    text = open(os.path.join(ROOT, 'Source', 'CRELOGIC.C'), encoding='latin-1').read()
    found = set()
    for body in re.findall(r'static T_word16 \w+List\[\d+\]\s*=\s*\{([^}]*)\}', text):
        found.update(int(n) for n in re.findall(r'\d+', body))
    return found


def items():
    data, entries = h.read_resources()

    def blob(name):
        if name not in entries:
            return None
        offset, size = entries[name]
        return data[offset:offset + size]

    stock, treasure = shop_stock(), treasure_ids()
    for name in sorted(k for k in entries if k.startswith('INVDESC/DES')):
        number = int(name[11:16])
        kind, colour = number & 0x0FFF, number >> 12
        d = blob(name)
        if len(d) < 71:
            d = d + bytes(71 - len(d))
        type_, subtype, stack = d[0], d[1], d[2]
        slots = 9 if len(d) == 79 else 8    # the game also accepts nine effects
        triggers = d[3:3 + slots]
        effects = d[3 + slots:3 + 2 * slots]
        at = 3 + 2 * slots
        values = [struct.unpack_from('<3H', d, at + 6 * i) for i in range(slots)]
        destroy, useable, unique = struct.unpack_from('<BHB', d, at + 6 * slots)
        text = None
        for folder in ('OBJDESC2', 'OBJDESC'):
            for candidate in (number, kind):
                text = text or blob('%s/DES%05d.TXT' % (folder, candidate))
        label = text.decode('latin-1').split('\r')[0].split('\n')[0].strip() if text else ''
        weight = value = None
        info = blob('OBJS/%05d/Info' % kind)
        if info and len(info) >= 14:
            weight, value = struct.unpack_from('<HH', info, 10)
            weight = weight * WEIGHT[colour] // 100
            value = value * VALUE[colour] // 100
        item = dict(id=number, tipo_base=kind, material=MATERIALS[colour], nombre=label,
                    clase=TYPES[type_] if type_ < len(TYPES) else str(type_),
                    subclase=(SUBTYPES.get(type_, [])[subtype] if subtype < len(SUBTYPES.get(type_, []))
                              else '' if subtype == 255 or type_ not in SUBTYPES else str(subtype)),
                    apilable=stack, peso_kg=None if weight is None else weight / 10, valor=value,
                    dano='', velocidad='', armadura='', efectos='')
        notes = []
        for i in range(slots):
            trigger, effect = triggers[i], effects[i]
            a, b, c = values[i]
            if not effect:
                continue
            if EFFECTS[effect:effect + 1] in (['EFFECT_READY_WEAPON'], ['EFFECT_SET_ARMOR']):
                # equipping sets the numbers; taking it off sets them back
                if trigger == 3:
                    if EFFECTS[effect] == 'EFFECT_READY_WEAPON':
                        item['dano'], item['velocidad'] = b, signed(c & 255, 8)
                    else:
                        item['armadura'] = a
            else:
                when = TRIGGERS[trigger] if trigger < len(TRIGGERS) else str(trigger)
                notes.append('%s: %s' % (when, describe(effect, a, b, c)))
        item['efectos'] = '; '.join(notes)
        allowed = [c for i, c in enumerate(CLASSES) if useable & (1 << i)]
        item['clases'] = 'todas' if len(allowed) == len(CLASSES) else ' '.join(allowed) or 'ninguna'
        item['unico'] = 'si' if unique else ''
        item['tiendas'] = ' '.join(sorted(stock.get(number, ())))
        item['botin'] = 'si' if number in treasure else ''
        yield item


COLUMNS = ['id', 'tipo_base', 'material', 'nombre', 'clase', 'subclase', 'peso_kg', 'valor', 'dano', 'velocidad',
           'armadura', 'efectos', 'clases', 'apilable', 'unico', 'tiendas', 'botin']


def table(rows, columns, titles):
    out = ['| ' + ' | '.join(titles) + ' |', '|' + '---|' * len(titles)]
    for r in rows:
        out.append('| ' + ' | '.join(str('' if r[c] is None else r[c]).replace('|', '/') for c in columns) + ' |')
    return out


def main():
    every = list(items())
    with open(os.path.join(ROOT, 'plan', 'objetos.csv'), 'w', newline='', encoding='utf-8-sig') as f:
        writer = csv.DictWriter(f, COLUMNS, delimiter=';')
        writer.writeheader()
        writer.writerows(every)

    of = {}
    for item in every:
        of.setdefault(item['clase'], []).append(item)
    out = ['# Objetos del juego', '',
           'Generado por `tools/item_list.py` a partir de `Exe/PICS.RES`; no editar a mano.',
           'La misma lista, para abrir en una hoja de cálculo, está en `plan/objetos.csv`.',
           'Cómo usarla para crear objetos nuevos: `plan/EQUILIBRIO.md`.', '',
           '**%d objetos.** El número es el tipo base más 4096 × material.' % len(every), '',
           '| Categoría | Cuántos |', '|---|---|']
    out += ['| %s | %d |' % (k, len(v)) for k, v in sorted(of.items(), key=lambda p: -len(p[1]))]
    plain = ['id', 'nombre', 'peso_kg', 'valor']
    heads = ['Id', 'Nombre', 'Peso', 'Valor']
    layouts = {
        'arma': (plain[:2] + ['subclase', 'material', 'dano', 'velocidad'] + plain[2:] + ['efectos', 'clases'],
                 heads[:2] + ['Tipo', 'Material', 'Daño', 'Velocidad'] + heads[2:] + ['Efectos', 'Clases']),
        'armadura': (plain[:2] + ['subclase', 'material', 'armadura'] + plain[2:] + ['efectos', 'clases'],
                     heads[:2] + ['Tipo', 'Material', 'Armadura'] + heads[2:] + ['Efectos', 'Clases']),
    }
    other = (plain[:2] + ['subclase'] + plain[2:] + ['efectos', 'clases'],
             heads[:2] + ['Tipo'] + heads[2:] + ['Efectos', 'Clases'])
    for kind in TYPES + sorted(set(of) - set(TYPES)):
        if kind not in of:
            continue
        columns, titles = layouts.get(kind, other)
        rows = sorted(of[kind], key=lambda r: (r['subclase'], r['tipo_base'], r['id']))
        out += ['', '## %s (%d)' % (kind.capitalize(), len(rows)), ''] + table(rows, columns, titles)
    with open(os.path.join(ROOT, 'plan', 'OBJETOS.md'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(out) + '\n')
    print(len(every), 'items;', {k: len(v) for k, v in of.items()})
    print('without name:', sum(not i['nombre'] for i in every), ' in shops:', sum(bool(i['tiendas']) for i in every))


if __name__ == '__main__':
    main()
