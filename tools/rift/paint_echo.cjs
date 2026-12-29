// Native indexed pixels. Run from the repository root with Node.
// Each battle uses at most 512 BG3 characters. Each field uses 384.
const fs=require('fs'), out='graphics/trio_echo/';
const names=['EchoWoods','MirrorHouse','LanternTrail'];
const schemes=[
 '111127 201938 342454 533773 74538b 9c6797 c785ab e2afc3 492249 91376b d65382 fc89a7 ffc8cd dc965f ffda8e fff6d7',
 '0f1029 1c1740 302362 493488 634cb6 8561d5 ae84ed d7baff 162552 23528d 329ecd 68dcf5 c0ffff b0785e f6c47e fff5ca',
 '121730 202347 333566 534676 8a587a c16a72 ee9372 ffb586 162938 20505a 397477 75a499 d2d9af b95b36 ffb144 fff1a8'
].map(s=>s.split(' '));
let W,H,b,n,seed=9731;
const rng=k=>{seed=(Math.imul(seed,1664525)+1013904223)>>>0;return Math.floor(k*seed/4294967296)};
function canvas(w,h,c=1){W=w;H=h;b=new Uint8Array(w*h).fill(c)}
function dot(x,y,c){x=Math.round(x);y=Math.round(y);if(x>=0&&x<W&&y>=0&&y<H)b[y*W+x]=c}
function rect(x,y,w,h,c){for(let j=0;j<h;j++)for(let i=0;i<w;i++)dot(x+i,y+j,c)}
function line(x,y,u,v,c){let d=Math.max(1,Math.ceil(Math.max(Math.abs(u-x),Math.abs(v-y))));for(let i=0;i<=d;i++)dot(x+(u-x)*i/d,y+(v-y)*i/d,c)}
function oval(x,y,w,h,c){for(let j=-h;j<=h;j++){let r=Math.floor(w*Math.sqrt(1-j*j/h/h));rect(x-r,y+j,2*r+1,1,c)}}
function ring(x,y,w,h,c){for(let i=0;i<500;i++){let a=i*Math.PI/250;dot(x+w*Math.cos(a),y+h*Math.sin(a),c)}}
function star(x,y,c=15,r=2){rect(x-r,y,r*2+1,1,c);rect(x,y-r,1,r*2+1,c);dot(x,y,15)}
function glow(x,y,r){oval(x,y,r,r,13);oval(x,y,r-1,r-1,14);oval(x,y,r-2,r-2,15)}
function lamp(x,y,w=4){rect(x-w,y-5,w*2+1,12,1);rect(x-w+1,y-4,2*w-1,10,13);rect(x-w+1,y-3,2*w-1,7,14);rect(x-1,y-3,3,7,15);rect(x-w-1,y-5,w*2+3,1,14);rect(x-w,y+5,w*2+1,1,13);rect(x,y+7,1,3,14)}
function tree(x,y,h,c){rect(x-1,y-h,2,h,c);for(let k=1;k<=4;k++)for(let j=0;j<h*.35;j++){let w=Math.floor(j*.57+k*.4);rect(x-w,y-h+(k-1)*h*.20+j,2*w+1,1,c)}}
function bloom(x,y,r){oval(x,y,r,Math.ceil(.68*r),8);for(let i=0;i<24;i++){let a=rng(r*2)-r,d=rng(r);oval(x+a,y+Math.floor(Math.abs(a)*.24)-d,rng(4)+2,2,d<r*.4?9:d<r*.75?10:11)}for(let i=0;i<10;i++)rect(x+rng(r*2)-r,y-rng(r),2,1,12)}
function home(x,y,w,h){rect(x-w,y-h,2*w+1,h,1);rect(x-w+2,y-h,2*w-3,h,13);for(let j=0;j<h;j+=4)rect(x-w+2,y-h+j,2*w-3,1,8);
 for(let j=0;j<=w;j++){rect(x-j-3,y-h-w+j,2*j+7,1,1);if(j>4)rect(x-j+1,y-h-w+j,2*j-1,1,j%4?8:9)}
 line(x-w-3,y-h,x,y-h-w-3,14);line(x,y-h-w-3,x+w+3,y-h,14);glow(x,y-h-6,3);
 for(let a of [-1,1]){let u=x+a*Math.floor(w*.65);rect(u-4,y-h+3,9,10,1);rect(u-3,y-h+4,7,8,14);rect(u-2,y-h+5,5,6,15);rect(u,y-h+4,1,8,13);rect(u-3,y-h+7,7,1,13)}
 rect(x-4,y-12,9,12,1);rect(x-3,y-11,7,11,8);dot(x+2,y-6,15);rect(x-w-2,y-1,2*w+5,2,1)}
function arch(x,y,r,h){for(let i=r;i>=r-5;i--){let c=[1,13,14,1,5,11][r-i];for(let a=0;a<200;a++)dot(x+i*Math.cos(a*Math.PI/200),y-i*Math.sin(a*Math.PI/200),c);for(let k of [-1,1])rect(x+i*k,y,1,h,c)}
 for(let i=-2;i<=2;i++){let u=x+i*4,v=y-Math.round(Math.sqrt((r-6)**2-(i*4)**2));line(u,v,u,y+h-1,9)}
 star(x,y-r,15,3);star(x,y+2,12,3);line(x-8,y+9,x,y-6,11);line(x+8,y+9,x,y-6,11)}
function pond(x,y,r,h){
 oval(x,y+3,r,h,1);oval(x,y+1,r,h,13);oval(x,y,r,h,2);ring(x,y,r-2,h-1,14);ring(x,y,r-6,h-3,n==1?11:6);oval(x,y,r-10,h-5,n==1?9:n?3:8);
 for(let i=0;i<16;i++){let a=i*Math.PI/8;dot(x+(r-4)*Math.cos(a),y+(h-2)*Math.sin(a),15)}
}
function battle(){
 canvas(256,128);
 for(let y=0;y<60;y++)rect(0,y,W,1,2+Math.floor(y/10));
 for(let i=0;i<88;i++){let x=rng(W),y=rng(46);if(i%10)dot(x,y,15);else star(x,y,7,1)}
 if(n!==1){
  let x=n?159:135;oval(x,21,18,18,6);oval(x,21,15,15,7);oval(x,21,13,13,15);
  if(!n){oval(x-4,19,12,12,4);star(x+1,21,15,2)}
  for(let j=0;j<3;j++)for(let u=0;u<W;u++){let y=40+j*9+Math.sin(u*.056+j*5)*6+Math.sin(u*.124+j)*4+rng(3);rect(u,y,1,45,4-j)}
 }
 if(n===0){
  for(let x of [8,45,218,249]){for(let k=-4;k<=4;k++){line(x+k,68,x+9+k,12,1);line(x+6+k,43,x-22+k,16,1);line(x+8+k,32,x+44+k,6,1)}}
  for(let j=0;j<2;j++)for(let x=-2;x<270;x+=12)if(x<112-j*23||x>165+j*26)bloom(x,10+j*14+rng(8),12);
  for(let x of [36,95,186,228]){rect(x,12,1,23,13);lamp(x,33,3)}
  for(let x=67;x<=113;x+=36){rect(x,29,5,37,8);rect(x+1,29,1,37,11);rect(x-2,52,9,13,1)}
  rect(58,26,59,4,1);rect(60,27,55,1,14);rect(63,34,51,3,8);rect(84,28,9,12,13);star(88,34);
  for(let x=0;x<265;x+=11)bloom(x,67+rng(5),8)
 }else if(n===1){
  for(let x=1;x<280;x+=44){rect(x-20,0,41,67,2);oval(x,31,15,19,4);rect(x-15,30,31,37,4);arch(x,31,21,36);for(let i=0;i<3;i++)line(x-12,49+i*4,x+12,27+i*4,6);rect(x-18,65,37,2,14);star(x,20,12)}
  for(let x=23;x<260;x+=44){rect(x-4,0,9,69,1);rect(x-2,0,3,69,13);rect(x-1,0,1,69,14);for(let y of [4,12,46,61])rect(x-5,y,11,3,13);star(x,44,11,4)}
 }else{
  for(let x=0;x<272;x+=6)tree(x,66,rng(23)+16,9);
  home(111,65,21,20);
  for(let x of [3,16,38,59,154,218,236,249])tree(x,68,rng(24)+35,8);
  for(let x of [24,60,81,138,206,230]){let y=rng(27)+12;rect(x,0,1,y,1);lamp(x,y,4)}
 }
 for(let y=68;y<H;y++)rect(0,y,W,1,y<76?3:y<90?2:1);
 if(n===1){for(let x=-200;x<550;x+=32)line(120+(x-120)*.32,68,x,128,5);for(let y of [70,76,86,102,126])rect(0,y,W,1,5)}
 else for(let i=0;i<180;i++)rect(rng(W),68+rng(54),rng(6)+1,1,n?9:4);
 pond(176,66,55,12);pond(53,108,66,15);
 for(let i=0;i<60;i++){let x=rng(W),y=rng(103);if(i%7===0)star(x,y,n===1?11:14,1);else rect(x,y,2,1,n===0?12:n===1?11:14)}
}
function tile(x,y){
 let r=Buffer.alloc(32);for(let j=0;j<8;j++)for(let i=0;i<8;i+=2){let k=x+i+(y+j)*W;r[j*4+i/2]=b[k]|(b[k+1]<<4)}
 return r
}
function palette(){return schemes[n].map(s=>{let v=parseInt(s,16);return ((v>>19)&31)|(((v>>11)&31)<<5)|(((v>>3)&31)<<10)})}
function saveBattle(){
 let tiles=[],map=Buffer.alloc(4096);
 for(let y=0;y<16;y++)for(let x=0;x<32;x++){
  let t=tile(x*8,y*8),i=tiles.findIndex(a=>a.equals(t));if(i<0)i=tiles.push(t)-1;
  for(let off of [0,2048])map.writeUInt16LE(0x2000|i,off+2*(y*32+x))
 }
 console.log(names[n],tiles.length);
 let data=Buffer.alloc(16384+4096+96);Buffer.concat(tiles).copy(data);map.copy(data,16384);
 for(let j=0;j<48;j++)data.writeUInt16LE(palette()[j%16],20480+j*2);
 fs.writeFileSync(out+names[n]+'.battle.bin',data)
}
for(n=0;n<3;n++){battle();saveBattle()}
// Field blocks 0..3 animate from the first four frames of the sheet.
// 4 and 5 are dormant and lit pedestals. 12 is the original gate opening.
function field(){
 const dir='data/layouts/Trio'+names[n]+'/',map=fs.readFileSync(dir+'map.bin'),w=n===1?13:24;
 const graphics=Buffer.alloc(384*32), meta=Buffer.alloc(96*24),pal=Buffer.alloc(16*32);
 const words=palette();words.forEach((c,i)=>pal.writeUInt16LE(c,224+i*2));
 function slice(start){
  for(let y=0;y<H;y+=16)for(let x=0;x<W;x+=16){
   let id=start+(y/16)*(W/16)+x/16;
   if(id>=96)throw Error(id);
   for(let k=0;k<4;k++){
    tile(x+(k%2)*8,y+(k>>1)*8).copy(graphics,(id*4+k)*32);
    meta.writeUInt16LE(0x7000+640+id*4+k,id*24+8+k*2);
   }
  }
 }
 function floor(){canvas(16,16,n===1?2:n===2?8:2);for(let i=0;i<7;i++)rect(rng(16),rng(16),2,1,n===2?9:3)}
 function paving(){canvas(16,16,2);rect(0,0,15,15,n===2?3:4);rect(0,0,15,1,5);rect(0,0,1,15,5);for(let i=0;i<4;i++)dot(rng(14)+1,rng(14)+1,3)}
 for(let f=0;f<4;f++){
  floor();oval(8,10,7,5,n===1?4:8);
  if(n===2){lamp(7,7);rect(6,5+f%3,3,3,15);star(12,3+f,14,1)}
  if(n===1){oval(8,8,5,7,9);oval(8,7,3,5,10);star(8,7,12,2+f%3);dot(2+f,2,12)}
  if(n===0){for(let i=0;i<5;i++){let a=i*1.256+f*.16;oval(8+Math.sin(a)*4,8+Math.cos(a)*4,3,3,i%2?10:11)}star(8,8,14,1+f%3)}
  slice(f)
 }
 for(let i=4;i<=5;i++){
  paving();oval(7,9,7,5,1);oval(7,8,6,5,i===4?5:14);oval(7,7,5,4,i===4?2:13);star(7,7,i===4?4:15,3);slice(i)
 }
 floor();slice(6);floor();star(4,4,n===1?11:14,1);dot(10,9,15);slice(7)
 floor();if(!n)bloom(7,10,6);else if(n===2)tree(7,15,13,10);else ring(7,8,6,6,5);slice(8)
 floor();rect(5,4,6,12,1);rect(7,5,2,10,13);rect(1,1,14,9,13);rect(2,2,12,7,1);star(7,5,14,2);slice(9);
 for(let i=10;i<12;i++){paving();rect(i===10?1:13,0,2,16,13);rect(i===10?3:12,0,1,16,14);slice(i)}
 paving();slice(12);paving();star(7,7,14,2);slice(13)
 canvas(16,16,1);for(let i=0;i<3;i++)rect(0,i*6,16,2,3);slice(14)
 canvas(16,16,1);rect(1,0,14,16,3);rect(3,0,3,16,13);rect(4,0,1,16,14);rect(11,0,1,16,13);slice(15)
 // Canopy or colonnade, 32 x 32.
 canvas(32,32,1);
 if(n===0){rect(13,9,7,23,8);line(15,26,3,15,9);line(17,26,26,12,9);for(let x of [2,14,27])bloom(x,16+rng(6),10);bloom(13,10,10);star(21,20,14,1)}
 if(n===2){tree(4,26,22,9);tree(24,24,24,9);tree(15,31,28,10);line(13,10,9,15,12);line(18,17,22,21,11)}
 if(n===1){arch(15,16,15,16);star(16,11,11)}
 slice(16)
 // Polished inlaid ceremonial floor, 96 x 64
 canvas(96,64,2);for(let y=0;y<64;y+=8)for(let x=0;x<96;x+=8)if((x+y)%16)rect(x,y,8,8,3)
 oval(47,31,46,30,1);oval(47,31,44,28,n===2?8:3);
 for(let [r,h,c] of [[45,29,13],[43,27,14],[38,23,13],[30,18,5],[22,13,14],[19,11,13]])ring(47,31,r,h,c);
 for(let i=0;i<12;i++){let a=i*Math.PI/6;star(47+40*Math.cos(a),31+25*Math.sin(a),n===1?11:14,2)}
 for(let i=0;i<6;i++){let a=i*Math.PI/3;ring(47+Math.cos(a)*10,31+Math.sin(a)*6,10,6,n===1?11:6)}
 star(47,31,15,4);slice(20);
 // Main facade.
 canvas(128,48,2);
 for(let i=0;i<82;i++)dot(rng(128),rng(40),6);
 if(n===0){
  oval(63,17,16,16,12);oval(63,17,14,14,15);oval(58,14,13,13,3);
  for(let x of [6,17,113,124]){rect(x,18,4,30,8);bloom(x,22,13);bloom(x,11,11)}
  for(let x of [32,88]){rect(x,13,8,35,1);rect(x+1,13,6,35,9);rect(x+2,15,1,28,12);rect(x-2,40,12,8,1);rect(x-2,41,12,2,14)}
  rect(22,11,84,5,8);rect(22,11,84,1,14);rect(28,21,72,3,9);rect(59,11,10,14,13);star(64,18,15,3);
  for(let x of [22,105]){rect(x,11,1,16,14);lamp(x,31)}
 }else if(n===1){
  for(let x of [16,48,80,112]){oval(x,26,14,20,4);arch(x,18,15,30);star(x,12,12)}
 }else{
  oval(92,12,9,9,15);for(let x=3;x<128;x+=9)tree(x,44,rng(18)+18,9)
  home(63,45,22,18);for(let x of [17,109]){rect(x-1,20,3,28,1);lamp(x,19)}
 }
 slice(44);
 // Lower garden beds and glass frames.
 canvas(48,48,2);
 if(n===1){oval(23,22,18,21,4);rect(6,21,36,26,4);arch(23,22,21,25);for(let i=0;i<3;i++)line(10,32+i*4,35,10+i*4,6);rect(0,45,48,3,13);rect(2,45,44,1,14)}
 else for(let x=4;x<48;x+=12){if(!n)bloom(x,35,10);else tree(x,41,30,9)}
 slice(68)
 function put(x,y,id){let i=2*(x+y*w),v=map.readUInt16LE(i);if((v&2047)===(n===1?0xe7:0x1de))return;map.writeUInt16LE((v&0xf800)|0x400|id,i)}
 function stamp(x,y,a,h,id){for(let j=0;j<h;j++)for(let i=0;i<a;i++)put(x+i,y+j,id+j*a+i)}
 if(n===1){
  for(let y=0;y<10;y++)for(let x=0;x<13;x++)put(x,y,x>10||y===9?14:((x+y)%2?6:12))
  for(let x of [1,4,7])stamp(x,0,3,3,68);
  for(let x of [0,10])for(let y=0;y<9;y++)put(x,y,y%3===1?0:15)
  for(let x of [2,5,8])for(let y=3;y<7;y++)put(x,y,y===5?4:13)
  for(let x of [3,7])put(x,1,0)
 }else{
  for(let y=0;y<30;y++)for(let x=0;x<24;x++){
   let id=rng(11)===0?7:6;
   if(x<2||x>=22||[0,1,8,9,16,17,24,25,28,29].includes(y))id=16+x%2+2*(y%2);
   if(y>=2&&y<=27&&[11,12].includes(x))id=[8,9,16,17,24,25].includes(y)?4:x===11?10:11;
   if([3,20].includes(x)&&y%8===5)id=0;
   if([4,19].includes(x)&&y%8===4)id=8;
   put(x,y,id)
  }
  for(let y of [10,18]){
   for(let x of [5,16])stamp(x,y+1,3,3,68)
   for(let x of [9,14])for(let k=0;k<6;k++)put(x,y+k,k%3?8:0)
   for(let x=6;x<=17;x++)put(x,y+3,(x%3===0)?13:12)
  }
  if(n===2)for(let [sx,sy] of [[7,21],[17,13]]){
   for(let j=-3;j<=2;j++){
    let u=11.5+(sx-11.5)*Math.cos(j*.51);
    for(let x=6;x<18;x++)put(x,sy+j,Math.abs(x-u)<1.3?12:(x===11||x===12)?6:Math.abs(x-u)<2.4?7:6);
   }
   for(let a of [-1,1])put(sx+2*a,sy,0);
  }
  for(let y of [26,21,13])for(let x of [8,15])put(x,y,0)
  for(let [x,y] of n===0?[[5,17],[18,9]]:[[4,17],[19,9]])put(x,y,9)
  stamp(8,0,8,3,44);stamp(9,3,6,4,20)
  for(let x of [7,16])for(let y of [3,5,7])put(x,y,0)
  for(let x of [8,15])for(let y of [3,5,7])put(x,y,4)
  for(let x of [10,13])put(x,27,13)
 }
 fs.writeFileSync(dir+'map.bin',map);
 let border=Buffer.alloc(8);for(let i=0;i<4;i++)border.writeUInt16LE(0xC00+(n===1?14:16+i),2*i)
 fs.writeFileSync(dir+'border.bin',border);
 fs.writeFileSync(out+names[n]+'.field.bin',Buffer.concat([graphics,pal,meta]));
}
for(n=0;n<3;n++)field()

// Spirit finales. Panoramas are painted twice, once for BG3 and once
// for the field frieze, so the skyline survives the battle transition.
names.push('SpiritRampart','SpiritObservatory','SpiritCrown','CrownMind','CrownBody','CrownSoul');
for(const colors of [
 '100e22 201632 39213e 553655 915069 c46561 f39462 fdc577 1a283a 245066 428381 8bd1b6 dff8ba c87b36 ffba45 fff7bb',
 '090824 100e33 211454 392475 5c38ac 9659d6 cf77dc ffb3f3 132453 2453a0 168ccc 32e5ff ceffff ab6293 fdb982 fffad6',
 '10091e 210f32 391340 571956 8a2b68 c84079 f97ea6 ffb5c2 251647 473284 7860bd a790ed d1fdff b86245 ffa746 fff5c2',
 '101028 140f33 241549 422177 683aab 9c5cd7 c78ffc f4c7ff 1a2863 295193 448ad6 56deff d0ffff b77595 e6ab80 ffffcb',
 '160e25 200f26 411330 771d31 a53639 df5131 f59143 ffd072 371a27 632837 a23b45 ff8372 ffb689 bd5e25 ffc355 fff6b2',
 '06122a 0d1536 162854 203f78 2d6f96 389fba 71c7d2 b5f9e7 16173e 2c2871 5857a8 a29bff eccbff 6caebb 8cfff5 fffff0'
])schemes.push(colors.split(' '));
function tower(x,y,w,h,roof){
 rect(x-w,y-h,w*2+1,h,1);rect(x-w+2,y-h,w-1,h,3);
 for(let i=0;i<h-5;i+=9)for(let u of [-2,2])rect(x+u,y-h+4+i,1,4,rng(3)?14:5);
 rect(x-w-1,y-h-2,w*2+3,4,1);rect(x-w-1,y-h+1,w*2+3,1,13);
 if(roof){
  for(let j=0;j<=w*2;j++){let r=Math.floor(j*.64);rect(x-r,y-h-2-w*2+j,2*r+1,1,8);rect(x-r,y-h-2-w*2+j,r,1,9);dot(x-r,y-h-2-w*2+j,14)}
  star(x,y-h-2-w*2,15,1)
 }else for(let j=-w;j<=w;j+=4)rect(x+j,y-h-5,2,4,1)
}
function comet(x,y,d){
 for(let i=0;i<d;i++)rect(x+i,y-i*.45,2,2,i<5?12:i<15?11:10);
 star(x,y,15,2)
}
function sky(cx,h){
 for(let y=0;y<h;y++)rect(0,y,W,1,(n===3?3:1)+Math.floor(y*(n===3?5:4)/h));
 for(let i=0;i<130;i++)dot(rng(W),rng(h),n===3?7:12);
 if(n===3){
  for(let r of [29,24,21,18])oval(cx,h-22,r,r,[5,6,7,15][[29,24,21,18].indexOf(r)]);
  for(let i=0;i<26;i++)rect(rng(W),h-10-rng(22),rng(29)+4,1,7);
  for(let j=0;j<3;j++)for(let x=0;x<W;x++){
   let y=h-12+j*5+Math.sin(x*.048+j*3)*6+Math.cos(x*.12+j)*3+rng(2);
   rect(x,y,1,32,4-j)
  }
  for(let k of [-1,1]){
   for(let i=0;i<15;i++)tree(cx+k*(49+i*6),h+3,7+rng(18),8);
   for(let i=0;i<4;i++)tower(cx+k*(18+9*i),h,5,17-i*4,i<2);
   tower(cx+k*12,h,5,26,true);
  }
  tower(cx,h,8,18,false);oval(cx,h-7,5,6,14);rect(cx-5,h-7,11,8,14);rect(cx-3,h-10,7,11,15);
  for(let x=0;x<W;x+=7)if(Math.abs(x-cx)>34)oval(x,h-rng(5),10,4,6);
 }else if(n===4){
  for(let i=0;i<550;i++){
   let a=i*.023,r=i*.12,t=Math.sin(a)*r*.27;
   for(let k of [-1,1])oval(cx+k*Math.cos(a)*r,h*.46+k*(t-Math.cos(a)*r*.31)+rng(5),3,1,3+rng(4))
  }
  oval(cx,h*.46,17,17,11);oval(cx,h*.46,15,15,12);oval(cx+5,h*.46-4,14,14,3);
  star(cx+4,h*.46,15,4);
  for(let i=0;i<10;i++)comet(rng(W),rng(h),22);
  for(let k of [-1,1])for(let i=0;i<4;i++){
   let x=cx+k*(37+22*i),y=h-6-rng(10);tower(x,y,4,10+rng(10),true);
   for(let j=0;j<15;j++)rect(x-7+j/2,y+j,15-j,1,8);
   rect(x-5,y,11,1,11)
  }
 }else if(n===6){
  // Mind. A suspended clock with an open eye in place of hands.
  let y=29;
  for(let i=0;i<6;i++)ring(cx,y,27+i*8,16+i*3,i%2?4:9);
  for(let x of [25,61,82,161,212]){
   for(let j=0;j<36;j+=6)ring(x,j,2,3,5);
   let r=x===82?11:7;oval(x,43,r,r,2);ring(x,43,r,r,14);
   line(x,43,x+3,39,12);line(x,43,x-2,43,11);star(x,43,14,1)
  }
  oval(cx,y,26,26,1);
  for(let r of [26,24,19])ring(cx,y,r,r,14);
  for(let i=0;i<24;i++){let a=i*Math.PI/12;star(cx+22*Math.cos(a),y+22*Math.sin(a),i%2?5:15,i%2?0:1)}
  for(let j=-17;j<=17;j++){
   let v=Math.round(10*Math.cos(j*Math.PI/34));rect(cx+j,y-v,1,v*2+1,12);dot(cx+j,y-v,14)
  }
  oval(cx,y,10,10,5);oval(cx,y,7,8,9);oval(cx,y,2,8,1);star(cx-4,y-4,15);
  for(let i=0;i<5;i++)ring(cx,h-3,13+9*i,2+i,i%2?6:11)
 }else if(n===7){
  // Body. A fractured sun above two lava flows.
  for(let r of [27,22,18])oval(cx,31,r,r,r===27?4:r===22?6:15);
  for(let i=0;i<25;i++)rect(cx-27,30+rng(16),55,1,rng(2)?6:14);
  for(let x=0;x<W;x++){
   let d=Math.abs(x-cx),j=Math.floor(54-Math.min(33,d*.95)+Math.sin(x*.24)*5+rng(6));
   rect(x,j,1,h-j,2);
   for(let t=0;t<4;t++)dot(x,j+t,6-t);
   if(d>44)rect(x,j+6,1,h-j,1);
  }
  for(let k of [-1,1]){
   for(let i=0;i<36;i++){
    let x=cx+k*(42-i*.61+Math.sin(i*.39)*3);
    rect(x-5,26+i,10,1,5);rect(x-2,26+i,4,1,14);dot(x,26+i,15)
   }
   for(let i=0;i<48;i++){
    let x=cx+k*(47+rng(49)),y=21+rng(35);line(x,y,x+3,y-5,5);dot(x,y,15)
   }
  }
  for(let x=0;x<W;x+=6)oval(x,h-rng(4),6,4,3)
 }else if(n===8){
  // Soul. Cascades under two wings of light.
  for(let x=0;x<W;x++){
   let y=24+Math.sin(x*.053)*11;
   rect(x,y,1,h-y,3);
   if(Math.abs(x-cx)>24)rect(x,y,1,48,[4,5,6,3][rng(4)]);
   for(let i=0;i<5;i++)dot(x,y+i,6);
  }
  for(let x=0;x<W;x+=5)oval(x,59-rng(5),8,5,6);
  for(let k of [-1,1])for(let j=0;j<7;j++){
   let x=cx+k*(42-3*j),y=3+j*7;
   for(let i=0;i<6;i++)line(cx+8*k,34+j*2-i,x,y,i===5?15:i===0?9:7);
   star(x,y,12,1)
  }
  oval(cx,30,11,16,10);ring(cx,30,11,16,12);
  for(let y=-12;y<=12;y++){let r=Math.floor((12-Math.abs(y))*.58);rect(cx-r,30+y,r*2+1,1,15)}
  ring(cx,10,13,4,15);star(cx,30,6,3)
 }else{
  for(let j=0;j<4;j++)for(let x=0;x<W;x++){
   let y=h-13+j*5+Math.sin(x*.038+j*3)*7+Math.cos(x*.12+j)*4;
   rect(x,y,1,30,[5,4,3,1][j])
  }
  let cy=Math.round(h*.43);
  for(let k of [-1,1,0]){
   let x=cx+k*22,y=cy+Math.abs(k)*7,r=k?8:15;
   ring(x,y,r+3,r+3,14);oval(x,y,r,r,14);oval(x,y,r-1,r-1,k<0?11:k?12:15);
   if(k)oval(x+4,y-3,r-2,r-2,3);
   if(!k)star(x,y,13,4)
  }
  for(let k of [-1,1]){
   for(let i=0;i<3;i++)tower(cx+k*(37+i*10),h,4,10+5*i,true);
   for(let j=0;j<3;j++)line(cx+k*(j+1)*8,h-1,cx+k*(j+1)*11,h-7-j*3,14);
   for(let i=0;i<4;i++)ring(cx+k*(62+i*14),h-33,9,18,4)
  }
  for(let x=0;x<W;x+=10)if(Math.abs(x-cx)>53)bloom(x,h-3,9);
 }
 for(let i=0;i<14;i++)star(rng(W),rng(h),15,1);
}
function crest(x,y,r){
 for(let a of [-1,1]){
  for(let j=0;j<4;j++){
   let u=x+a*(r+3),v=y-3+j*4;
   for(let k=0;k<4;k++)line(u,v+k,u+a*(14-j*3),v-8+j*2,k===0?15:14)
  }
 }
 if(n===3){
  for(let j=-r;j<=r;j++){let w=Math.round(r*(j<2?1:1-(j-2)/r));rect(x-w,y+j,w*2+1,1,14);if(j>-r+1&&w>2)rect(x-w+2,y+j,2*w-3,1,9)}
 }else if(n===4){
  ring(x,y,r+2,r+2,11);oval(x,y,r,r,12);oval(x+3,y-3,r-1,r-1,2)
 }else{
  for(let j=0;j<3;j++){let u=x+(j-1)*r;for(let i=0;i<=r;i++)rect(u-i/2,y-r+i+(j===1?-3:0),i+1,1,14);star(u,y-r+(j===1?-3:0),15,1)}
  rect(x-r-2,y,r*2+5,4,14);rect(x-r-1,y+5,2*r+3,1,15);
 }
 star(x,y-2,15,3)
}
for(n=3;n<9;n++){
 seed=13435+n;
 canvas(256,128);sky(124,62);
 for(let side of [-1,1]){
  let x=side<0?10:229;
  for(let i=0;i<3;i++){
   let q=x+i*side*9;
   rect(q-4,0,9,69,1);rect(q-3,0,3,69,3);rect(q-3,0,1,69,13);
   for(let y of [3,9,52,58])rect(q-6,y,13,3,14)
  }
  if(n===4){for(let i=0;i<5;i++)ring(x-side*11,7*i,3,5,11);star(x-side*11,36,12,5)}
  else {let u=x-side*14;rect(u-6,0,13,43,13);rect(u-5,0,11,42,n===3?9:4);star(u,34,14,4)}
 }
 rect(0,64,W,64,1);
 for(let i=0;i<430;i++)rect(rng(W),65+rng(48),2+rng(8),1,[2,3,8,9][rng(4)]);
 for(let i=0;i<40;i++)rect(123+rng(12)-6-i/2,65+i,rng(12)+1,1,n===4?11:14);
 for(let x of [53,176]){
  let y=x===53?108:66,w=x===53?65:54;
  for(let j=0;j<3;j++)ring(x,y,w+j*4,12+j*2,j===1?14:5);
  pond(x,y,w,12);
  for(let a=0;a<12;a++){let q=a*Math.PI/6;star(x+(w+4)*Math.cos(q),y+14*Math.sin(q),15,1)}
 }
 for(let i=0;i<36;i++)star(rng(W),rng(104),n===4?11:14,i%3?1:2);
 saveBattle()
}
function spiritField(){
 seed=30004+n;
 const crown=n===5,dir='data/layouts/'+(crown?'RikoSpiritCavern':names[n])+'/',w=crown?32:19,h=crown?30:17;
 const map=crown?fs.readFileSync(dir+'map.bin'):Buffer.alloc(w*h*2),cx=crown?16:9,cy=crown?13:7;
 const graphics=Buffer.alloc(384*32), meta=Buffer.alloc(96*24),pal=Buffer.alloc(16*32);
 const words=palette();words.forEach((c,i)=>pal.writeUInt16LE(c,224+i*2));
 function slice(start){
  for(let y=0;y<H;y+=16)for(let x=0;x<W;x+=16){
   let id=start+(y/16)*(W/16)+x/16;
   if(id>=96)throw Error(id);
   for(let k=0;k<4;k++){
    tile(x+(k%2)*8,y+(k>>1)*8).copy(graphics,(id*4+k)*32);
    meta.writeUInt16LE(0x7000+640+id*4+k,id*24+8+k*2);
   }
  }
 }
 const accent=n===4?11:14;
 for(let f=0;f<4;f++){
  canvas(16,16,2);oval(7,9,7,6,8);
  for(let j=0;j<9;j++){let i=8-j,u=7+Math.sin(j*.6+f)*2;rect(u-j/2,2+j,j+1,1,accent);if(i<6)rect(7-i/2,6+j/2,i+1,1,15)}
  rect(2,12,12,2,13);rect(4,14,8,1,14);star(4+f*2,3,15,1);
  slice(f)
 }
 for(let id=4;id<22;id++){
  canvas(16,16,2);
  if(id===4||id===5){for(let i=0;i<8;i++)dot(rng(16),rng(16),3);if(id===5)star(5,7,accent,1)}
  if(id===6){rect(0,0,15,15,3);rect(0,0,15,1,5);rect(0,0,1,15,4)}
  if(id===7)for(let i=0;i<4;i++)rect(0,4*i,16,2,13);
  if(id===8){ring(8,8,7,7,13);ring(8,8,4,4,5);star(8,8,accent,2)}
  if(id===9){canvas(16,16,1);for(let i=0;i<8;i++)dot(rng(16),rng(16),3);if(n===5)bloom(7,11,7);if(n===3)tree(8,15,14,9);if(n===4)star(6,6,11,1)}
  if(id===10||id===11){rect(0,0,16,16,8);rect(id===10?0:14,0,2,16,14);rect(id===10?3:12,0,1,16,13)}
  if(id===12){rect(0,0,16,16,8);star(8,8,14,1)}
  if(id===13){rect(2,0,12,16,1);rect(3,0,10,16,3);for(let x of [4,6,11])rect(x,0,1,16,13);rect(1,0,14,2,14)}
  if(id===14){oval(8,9,7,5,1);ring(8,9,6,4,5)}
  if(id>=15){let c=[11,14,12,6,10,5,13][id-15];ring(7,7,7,7,c);ring(7,7,5,5,4);star(7,7,c,3)}
  slice(id)
 }
 canvas(208,48);sky(104,48);slice(22);
 canvas(112,80,2);
 for(let i=0;i<110;i++)dot(rng(W),rng(H),4);
 for(let i=0;i<12;i++){
  let a=i*Math.PI/6;line(56+42*Math.cos(a),40+30*Math.sin(a),56+42*Math.cos(a+2.094),40+30*Math.sin(a+2.094),5)
 }
 for(let r of [52,50,44,41,26,24])ring(56,40,r,Math.round(r*.72),r%2?13:accent);
 for(let i=0;i<12;i++){let a=i*Math.PI/6;star(56+47*Math.cos(a),40+34*Math.sin(a),15,2)}
 crest(56,40,9);slice(61);
 function put(x,y,id){
  let off=(x+y*w)*2;
  let flags=crown?map.readUInt16LE(off)&0xf800:((x<3||x>15||y<5||y>13)?0x3800:0x3000);
  map.writeUInt16LE(flags|0x400|id,off)
 }
 for(let y=0;y<h;y++)for(let x=0;x<w;x++){
  let dx=x-cx,dy=y-cy;
  let id=rng(6)?4:5;
  if(crown?(map.readUInt16LE(2*(x+y*w))&2048):(Math.abs(dx)>6||y<5||y>13))id=9;
  else if(dy>2&&Math.abs(dx)<2)id=dx+11;
  else if(crown&&(dy===-3||dx===0&&dy<0))id=6;
  if(Math.abs(dx)===6&&dy>=-2&&dy<=4)id=dy%3===0?0:13;
  if(Math.abs(dx)===4&&[-1,1,3].includes(dy))id=crown?0:14;
  if(Math.abs(dx)===2&&dy>=3&&dy%2===1)id=0;
  if(crown&&y===28&&(x===16||x===17))id=7;
  put(x,y,id)
 }
 function stamp(x,y,a,h,id){for(let j=0;j<h;j++)for(let i=0;i<a;i++)put(x+i,y+j,id+i+j*a)}
 stamp(cx-6,2,13,3,22);stamp(cx-3,cy-2,7,5,61);
 if(crown)for(let [x,y,id] of [[9,10,15],[23,10,16],[16,6,17]]){
  for(let j=-1;j<=1;j++)for(let k=-1;k<=1;k++)put(x+k,y+j,k&&j?0:id)
 }
 fs.writeFileSync(dir+'map.bin',map);
 const border=Buffer.alloc(8);for(let i=0;i<4;i++)border.writeUInt16LE(0xc09,2*i);
 fs.writeFileSync(dir+'border.bin',border);
 fs.writeFileSync(out+names[n]+'.field.bin',Buffer.concat([graphics,pal,meta]))
}
for(n=3;n<6;n++)spiritField()
