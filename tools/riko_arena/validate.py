#!/usr/bin/env python3
"""Run actual assembly with engine stubs; validate geometry and saved phase flow.
These checks do not claim rendered emulator playtesting.
"""
from pathlib import Path
import json,re,struct,collections,subprocess,unittest
ROOT=Path(__file__).resolve().parents[2];STATE='VAR_RIKO_CAVERN_STATE'
S=(ROOT/'data/maps/RikoSpiritCavern/scripts.inc').read_text()
MEM=(ROOT/'data/scripts/trio_memories.inc').read_text()
CODE=[];LABELS={}
for line in (S+'\n'+MEM).splitlines():
 line=line.strip()
 if not line or line.startswith('@'):continue
 if re.fullmatch(r'\w+::?',line):LABELS[line.rstrip(':')]=len(CODE)
 else:CODE.append(line)
MAP=json.loads((ROOT/'data/maps/RikoSpiritCavern/map.json').read_text());BASE=struct.unpack('<960H',(ROOT/'data/layouts/RikoSpiritCavern/map.bin').read_bytes())
class Run:
 def __init__(self,state=0,answers=(),outcome=1,room=True,party=True,flags=()):
  self.vars={STATE:state};self.answers=iter(answers);self.outcome=outcome;self.room=room;self.party=party;self.flags=set(flags);self.xy={i+1:(o['x'],o['y']) for i,o in enumerate(MAP['object_events'])};self.visible=set(range(1,9));self.battles=[];self.gifts=0;self.warps=[];self.lock=False;self.camera=False;self.cameraOffset=0
 def val(self,s):
  if s.startswith('VAR_'):return self.vars.get(s,0)
  if re.fullmatch(r'\d+|0x[\da-fA-F]+',s):return int(s,0)
  return {'TRUE':1,'FALSE':0,'YES':1,'NO':0,'B_OUTCOME_WON':1}.get(s,s)
 def run(self,name):
  pc=LABELS[name];stack=[]
  for _ in range(1000):
   op,_,args=CODE[pc].partition(' ');pc+=1;a=[v.strip() for v in args.split(',')]
   if op=='end':return self
   if op=='return':
    if not stack:return self
    pc=stack.pop();continue
   if op=='lockall':self.lock=True;continue
   if op=='releaseall':self.lock=False;continue
   if op=='applymovement' and a[0]=='LOCALID_CAMERA':
    assert self.camera
    movement=S.split(a[1]+':')[1].split('step_end')[0]
    self.cameraOffset+=movement.count('walk_down')-movement.count('walk_up');continue
   if op in ['playse','faceplayer','closemessage','waitstate','playmoncry','waitmoncry','delay','applymovement','waitmovement','fadescreen']:continue
   if op=='msgbox':
    if a[1]=='MSGBOX_YESNO':self.vars['VAR_RESULT']=next(self.answers,1)
    continue
   if op=='setvar':self.vars[a[0]]=self.val(a[1]);continue
   if op=='setflag':self.flags.add(a[0]);continue
   if op=='clearflag':self.flags.discard(a[0]);continue
   if op=='setobjectxyperm':self.xy[int(a[0])]=(int(a[1]),int(a[2]));continue
   if op=='removeobject':
    i=int(a[0]);self.visible.discard(i)
    if 1<=i<=4:self.flags.add('FLAG_TEMP_'+str(i))
    continue
   if op=='addobject':
    i=int(a[0]);assert 'FLAG_TEMP_'+str(i) not in self.flags;self.visible.add(i);continue
   if op=='warp':self.warps.append(tuple(a));continue
   if op=='giveitem':self.gifts+=self.room;self.vars['VAR_RESULT']=int(self.room);continue
   if op=='specialvar':

    if a[1]=='IsRikosAmuletAwake':
     self.vars[a[0]]=int({'FLAG_TRIO_PENNY_SPIRIT_COMPLETE','FLAG_TRIO_BIJUU_SPIRIT_COMPLETE'} <= self.flags);continue
    assert a[1] in ['PrepareRikoCavernBattle','GetBattleOutcome'];self.vars[a[0]]=int(self.party) if a[1]=='PrepareRikoCavernBattle' else self.outcome;continue
   if op=='special':
    if a[0]=='BattleSetup_StartTrioSpiritTrial':self.battles.append(self.vars['VAR_0x8004'])
    elif a[0]=='SpawnCameraObject':self.camera=True
    elif a[0]=='RemoveCameraObject':
     assert self.cameraOffset==0,'Camera must return to the player before detaching'
     self.camera=False
    else:assert a[0]=='HealPlayerParty'
    continue
   jump=False;target=a[-1]
   if op in ['call','goto']:jump=True
   elif '_if_' in op:
    cond=op.split('_if_')[1]
    if cond in ['set','unset']:jump=(a[0] in self.flags)==(cond=='set')
    else:
     x,y=self.val(a[0]),self.val(a[1]);jump={'eq':x==y,'ne':x!=y,'ge':x>=y,'lt':x<y}[cond]
   else:raise AssertionError(CODE[pc-1])
   if jump:
    if op.startswith('call'):stack.append(pc)
    pc=LABELS[target]
  raise AssertionError('loop')
class Checks(unittest.TestCase):
 def test_order_decline_failure_and_no_party(self):
  for stage,npc in enumerate(['Mind','Body','Soul','Spirit']):
   for kw in [dict(answers=[0]),dict(outcome=2),dict(outcome=4),dict(party=False)]:
    r=Run(stage,**kw).run('RikoCavern_'+npc);self.assertEqual(r.vars[STATE],stage);self.assertFalse(r.lock);self.assertFalse(r.camera);self.assertEqual(r.gifts,0)
  for state,npc in [(0,'Body'),(0,'Soul'),(1,'Soul'),(2,'Spirit')]:self.assertFalse(Run(state).run('RikoCavern_'+npc).battles)
 def test_four_fights_reunion_and_retry_pending(self):
  r=Run(room=False)
  for stage,npc in enumerate(['Mind','Body','Soul','Spirit']):
   r.run('RikoCavern_'+npc);self.assertEqual(r.vars[STATE],stage+1);self.assertFalse(r.lock);self.assertFalse(r.camera)
  self.assertEqual(r.battles,[0,1,2,3]);self.assertEqual(r.xy[1],(15,13));self.assertEqual(r.xy[2],(17,13));self.assertEqual(r.visible&{1,2,3,4},{4});self.assertEqual(r.gifts,0)
  r.party=False;r.room=True;r.run('TrioKeepsakes_TryRiko');self.assertEqual(r.gifts,1)
  r.run('RikoCavern_Spirit').run('TrioKeepsakes_TryRiko');self.assertEqual(r.gifts,1);self.assertEqual(r.battles,[0,1,2,3])
  self.assertNotIn('FLAG_DEFEATED_SUICUNE',r.flags)
 def test_reconstruction_and_geometry_all_saved_states(self):
  headers=(ROOT/'src/data/tilesets/headers.h').read_text()
  self.assertIn('sCrownAttributes[1024] = { [7] = 0x65 }',headers)
  self.assertIn('.metatileAttributes = sCrownAttributes',headers.split('gTileset_SpiritCrown =')[1].split('};')[0])
  self.assertTrue(all(0x400 <= (b&0x7ff) < 0x460 for b in BASE))
  self.assertEqual({(i%32,i//32) for i,b in enumerate(BASE) if b&0x7ff==0x407},{(16,28),(17,28)})
  for state in range(5):
   r=Run(state).run('RikoCavern_Transition');occupied={r.xy[i+1] for i,o in enumerate(MAP['object_events']) if o['flag']=='0' or o['flag'] not in r.flags};seen={(16,26)};q=collections.deque(seen)
   while q:
    x,y=q.popleft()
    for p in [(x+1,y),(x-1,y),(x,y+1),(x,y-1)]:
     nx,ny=p
     if 0<=nx<32 and 0<=ny<30 and p not in occupied and p not in seen and not BASE[ny*32+nx]&0x800:seen.add(p);q.append(p)
   for x,y in occupied:self.assertTrue(any(p in seen for p in [(x+1,y),(x-1,y),(x,y+1),(x,y-1)]),(state,x,y))
   for w in MAP['warp_events']:self.assertIn((w['x'],w['y']),seen);self.assertEqual(BASE[w['y']*32+w['x']]&0xfff,0x407)
   # Shrine forces the camera scene's guaranteed south interaction position.
   self.assertIn((16,7),seen);self.assertTrue(all(BASE[y*32+x]&0x800 for x,y in [(15,6),(17,6),(16,5)]))
  self.assertLessEqual(len(MAP['object_events'])+3,16)
 def test_normal_entrance_and_no_test_reset(self):
  self.assertNotIn('RikoCavern_TestOffer',S)
  self.assertNotIn('RikoCavern_OfferReset',S)
  for path in ['data/maps/NewBarkTown/scripts.inc','data/maps/NewBarkTown/scripts.pory']:
   self.assertNotIn('RikoCavern_TestOffer',(ROOT/path).read_text())
  for state in range(5):
   r=Run(state,answers=[0],flags=['FLAG_RIKO_CAVERN_COMPLETE']).run('RikoCavern_Guide')
   self.assertEqual(r.vars[STATE],state);self.assertFalse(r.warps);self.assertFalse(r.lock)
  r=Run(flags=['FLAG_DEFEATED_SUICUNE']).run('TrioKeepsakes_TryRiko');self.assertEqual(r.gifts,1);self.assertEqual(r.vars[STATE],0)
 def test_reunion_returns_camera_before_dialogue_and_uses_bounded_pause(self):
  reveal=S.split('addobject 4')[1].split('RikoCavern_Spirit::')[0]
  self.assertNotIn('waitmoncry',reveal)
  self.assertIn('delay 60',reveal)
  self.assertLess(reveal.index('RikoCavern_CameraReturn'),reveal.index('special RemoveCameraObject'))
  self.assertLess(reveal.index('special RemoveCameraObject'),reveal.index('msgbox RikoCavern_AwakenedText'))
 def test_authoring_refs_and_original_ids(self):
  self.assertEqual((ROOT/'data/maps/RikoSpiritCavern/scripts.pory').read_text().split('`')[1].strip(),S.strip())
  for text in re.findall(r'\.string "(.*)"',S):
   self.assertTrue(text.endswith('$'))
   for page in text[:-1].split(r'\p'):
    lines=page.split(r'\n');self.assertLessEqual(len(lines),2)
    for line in lines:self.assertLessEqual(len(line),26)
  for ref in re.findall(r'\bRikoCavern_\w+\b',S+MEM):self.assertIn(ref,LABELS)
  # Compare the full pre-finale ID lists, including the Echo and road maps.
  def previous(path):
   return subprocess.check_output(['git','show','c76f575dfa121eabb3aaa08babf1c1594ea46ce0:'+path],cwd=ROOT)
  for path,key in [('data/layouts/layouts.json','layouts'),('data/maps/map_groups.json','gMapGroup_IndoorNewBark')]:
   old=json.loads(previous(path))[key];new=json.loads((ROOT/path).read_text())[key]
   if key=='layouts':
    next(v for v in old if v['id']=='LAYOUT_RIKO_SPIRIT_CAVERN')['secondary_tileset']='gTileset_SpiritCrown'
   self.assertEqual(new[:len(old)],old)
  old=struct.unpack('<960H',previous('data/layouts/RikoSpiritCavern/map.bin'))
  self.assertTrue(all((a^b)&0xf800==0 for a,b in zip(BASE,old)))
  self.assertEqual(json.loads(previous('data/maps/NewBarkTown/map.json')),json.loads((ROOT/'data/maps/NewBarkTown/map.json').read_text()))
 def test_spirit_halls(self):
  story=(ROOT/'data/scripts/trio_story_spirit_trials.inc').read_text()
  for name,girl,town,x,y in [('SpiritRampart','Penny','BLACKTHORN_CITY',30,41),('SpiritObservatory','Bijuu','ECRUTEAK_CITY',24,17)]:
   folder=ROOT/'data/maps'/name
   room=json.loads((folder/'map.json').read_text())
   script=(folder/'scripts.inc').read_text()
   self.assertEqual((folder/'scripts.pory').read_text().split('`')[1].strip(),script.strip())
   self.assertIn(f'warp MAP_{town}, {x}, {y}',script)
   self.assertIn('warp '+room['id']+', 9, 12',story)
   tiles=struct.unpack('<323H',(ROOT/'data/layouts'/name/'map.bin').read_bytes())
   self.assertTrue(all(bool(b&0x800) == (not (3<=i%19<=15 and 5<=i//19<=13)) for i,b in enumerate(tiles)))
   self.assertEqual({(o['x'],o['y']) for o in room['object_events']},{(7,12),(9,7)})
   challenge=story.split('TrioStorySpirit_'+girl+'Challenge::')[1].split('TrioStorySpirit_'+girl+'Remember:')[0]
   order=['CheckTrioSpiritMilestone','PrepareTrioSpiritTrial','call '+name+'_Ignite','BattleSetup_StartTrioSpiritTrial','GetBattleOutcome','goto_if_ne VAR_RESULT, B_OUTCOME_WON','setflag FLAG_TRIO_'+girl.upper()+'_SPIRIT_COMPLETE']
   offsets=[challenge.index(step) for step in order]
   self.assertEqual(offsets,sorted(offsets))
   for u,v in re.findall('setmetatile ([0-9]+), ([0-9]+)',script):
    self.assertEqual(tiles[int(v)*19+int(u)]&0xfff,0x40e)
class AmuletTests(unittest.TestCase):
 def test_gift_full_bag_and_retry(self):
  r=Run(room=False).run('RikosAmulet_TryGift');self.assertNotIn('FLAG_RIKOS_AMULET_RECEIVED',r.flags);self.assertEqual(r.gifts,0)
  r.room=True;r.run('RikosAmulet_TryGift');self.assertEqual(r.gifts,1);self.assertIn('FLAG_RIKOS_AMULET_RECEIVED',r.flags)
  r.run('RikosAmulet_TryGift');self.assertEqual(r.gifts,1)
 def test_only_both_final_victories_warp_and_keep_progress(self):
  for mask in range(8):
   flags=['FLAG_TRIO_PENNY_HOME_WIN','FLAG_TRIO_BIJUU_HOME_WIN']
   if mask&4:flags+=['FLAG_TRIO_FESTIVAL_PICNIC']
   if mask&1:flags+=['FLAG_TRIO_PENNY_SPIRIT_COMPLETE']
   if mask&2:flags+=['FLAG_TRIO_BIJUU_SPIRIT_COMPLETE']
   for state in range(5):
    for answer in [0,1]:
     r=Run(state,answers=[answer],flags=flags).run('RikosAmulet_Use')
     self.assertEqual(bool(r.warps),mask==7 and answer==1);self.assertEqual(r.vars[STATE],state);self.assertFalse(r.lock)
 def test_scott_catchup_before_party_and_after_picnic(self):
  f=(ROOT/'data/maps/GoldenrodFestival/scripts.inc').read_text()
  entry=f.split('TrioFestival_Scott::')[1].split('TrioFestival_ScottLost:')[0]
  self.assertLess(entry.index('FLAG_TRIO_FESTIVAL_PICNIC'),entry.index('call TrioFestival_CheckParty'))
  self.assertIn('setflag FLAG_TRIO_FESTIVAL_PICNIC\\n\\tcall RikosAmulet_TryGift'.replace('\\n','\n').replace('\\t','\t'),f)
  for text in re.findall(r'\.string "(.*)"',MEM.split('@ Reusable travel charm.')[1]):
   self.assertTrue(text.endswith('$'))
   for page in text[:-1].split(r'\p'):
    self.assertLessEqual(len(page.split(r'\n')),2)
    for line in page.split(r'\n'):self.assertLessEqual(len(line),26)
if __name__=='__main__':unittest.main()
