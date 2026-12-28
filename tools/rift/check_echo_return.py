"""Check both the saved and live layouts and exercise all three practice fights."""
from collections import deque
from itertools import product
import json
import struct
from validate_rift import ROOT, Run

for area, prefix, girl, charm, start in [
    ('EchoWoods', 'TrioRift', 'RIKO', 'COURAGE', (12, 27)),
    ('MirrorHouse', 'TrioMirror', 'BIJUU', 'FIRE', (4, 7)),
    ('LanternTrail', 'TrioLantern', 'PENNY', 'BRAVERY', (12, 27)),
]:
    key = 'VAR_TRIO_RIFT_' + girl + '_STATE'
    flag = 'FLAG_TRIO_RIFT_' + charm + '_RECEIVED'
    for choice, outcome, present in product([0, 1], range(1, 6), [True, False]):
        r = Run(flags=[flag], girls=present, answers=[choice], outcomes=[outcome])
        r.vars[key] = 5
        r.run(prefix + '_Guardian')
        assert r.battles == int(choice and present)
        assert not r.locked and r.vars[key] == 5 and r.flags == {flag} and r.gifts == 0
    meta = json.loads((ROOT / f'data/maps/Trio{area}/map.json').read_text())
    raw = (ROOT / f'data/layouts/Trio{area}/map.bin').read_bytes()
    w = 13 if area == 'MirrorHouse' else 24
    h = len(raw) // (w * 2)
    actors = {(a['x'], a['y']) for a in meta['object_events']}
    assert len(actors) == len(meta['object_events']) <= 14
    for state in range(6):
        r = Run()
        r.blocks = list(struct.unpack(f'<{w*h}H', raw))
        r.vars[key] = state
        if w in (13,24):
            r.run(prefix + '_Load')
        seen = {start}
        todo = deque(seen)
        while todo:
            x, y = todo.popleft()
            for a, b in ((x-1,y), (x+1,y), (x,y-1), (x,y+1)):
                if 0 <= a < w and 0 <= b < h and (a,b) not in actors | seen and not r.blocks[b*w+a] & 0x800:
                    seen.add((a,b))
                    todo.append((a,b))
        for o in meta['warp_events']:
            assert (o['x'], o['y']) in seen
        for o in meta['object_events'] + meta['bg_events']:
            x, y = o['x'], o['y']
            required = 0 if w == 13 else sum(y < row for row in (8, 16, 24))
            if o in meta['bg_events']:
                required = sum(y < row for row in (8, 16, 24)) if w == 24 else 0
            accessible = any((a,b) in seen for a,b in [(x-1,y),(x+1,y),(x,y-1),(x,y+1)])
            assert accessible == (state >= required), (area, state, o)
print("18 map states and 60 rematch cases passed")

# Johto metatiles have a third layer above actors. A walkable plank with
# pixels in that layer hid both Penny's lantern and the player in mGBA.
for area in ('EchoWoods', 'LanternTrail'):
    raw = (ROOT / f'data/layouts/Trio{area}/map.bin').read_bytes()
    for value in set(struct.unpack('<720H', raw)):
        tile = value & 0x7ff
        if value & 0x800 or tile == 0x1de:
            continue
        if tile >= 1024:
            tiles = (ROOT / f'graphics/trio_echo/{area}.field.bin').read_bytes()[12800:]
        else:
            tiles = (ROOT / 'data/tilesets/primary/johto_general/metatiles.bin').read_bytes()
        assert not any(struct.unpack_from('<4H', tiles, 24 * (tile % 1024) + 16)), (area, tile)
