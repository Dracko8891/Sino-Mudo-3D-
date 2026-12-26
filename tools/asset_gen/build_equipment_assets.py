#!/usr/bin/env python3
"""Deterministic dependency-free Sino Mudo OBJ/MTL and transparent PNG factory."""
from __future__ import annotations
import argparse, json, math, pathlib, struct, zlib
ROOT=pathlib.Path(__file__).resolve().parents[2]
ASSETS=[
("WP_ShortSword","weapon","steel","short_sword"),("WP_ShadowBlade","weapon","shadow","shadow_blade"),("WP_GaleBlade","weapon","sapphire","gale_blade"),("WP_RuneRod","staff","copper","rune_rod"),("WP_Dagger","weapon","steel","dagger"),("WP_ThrowingAxe","axe","copper","throwing_axe"),("WP_SacredCross","cross","gold","sacred_cross"),
("SH_LeatherShield","shield","leather","leather_shield"),("SH_IronShield","shield","steel","iron_shield"),("SH_MedusaShield","shield","jade","medusa_shield"),("SH_DarkShield","shield","shadow","dark_shield"),("SH_SovereignShield","shield","gold","sovereign_shield"),
("RL_EchoBell","bell","copper","echo_bell"),("RL_SpiritOrb","orb","sapphire","spirit_orb"),("RL_ClockRing","ring","gold","clock_ring"),("RL_TruthGlasses","glasses","gold","truth_glasses"),
("FM_GuideFairy","fairy","sapphire","guide_fairy"),("FM_ElementalIncubus","incubus","copper","elemental_incubus"),("FM_AutonomousSword","floating_sword","steel","autonomous_sword"),("FM_EchoBat","bat","shadow","echo_bat"),("FM_DrainingWraith","wraith","shadow","draining_wraith")]
PALETTE={"steel":(.58,.68,.76),"shadow":(.20,.17,.30),"sapphire":(.18,.36,.78),"copper":(.62,.34,.20),"gold":(.78,.59,.22),"leather":(.34,.20,.12),"jade":(.22,.58,.46)}
def box(v,f,cx,cy,cz,sx,sy,sz):
 i=len(v); x0,x1=cx-sx/2,cx+sx/2; y0,y1=cy-sy/2,cy+sy/2; z0,z1=cz-sz/2,cz+sz/2
 v.extend([(x0,y0,z0),(x1,y0,z0),(x1,y1,z0),(x0,y1,z0),(x0,y0,z1),(x1,y0,z1),(x1,y1,z1),(x0,y1,z1)])
 f.extend([[i+a+1 for a in q] for q in [(0,3,2,1),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)]])
def cyl(v,f,cx,cy,cz,r,h,n=16):
 i=len(v)
 for z in (cz-h/2,cz+h/2):
  for k in range(n):
   a=2*math.pi*k/n; v.append((cx+r*math.cos(a),cy+r*math.sin(a),z))
 f.append([i+k+1 for k in range(n-1,-1,-1)]); f.append([i+n+k+1 for k in range(n)])
 for k in range(n):
  j=(k+1)%n; f.append([i+k+1,i+j+1,i+n+j+1,i+n+k+1])
def octa(v,f,x,y,z,r):
 i=len(v); v.extend([(x+r,y,z),(x-r,y,z),(x,y+r,z),(x,y-r,z),(x,y,z+r),(x,y,z-r)])
 f.extend([[i+a+1,i+b+1,i+c+1] for a,b,c in [(0,2,4),(2,1,4),(1,3,4),(3,0,4),(2,0,5),(1,2,5),(3,1,5),(0,3,5)]])
def torus(v,f,R=.36,r=.08,n=24,m=8):
 base=len(v)
 for a in range(n):
  t=2*math.pi*a/n
  for b in range(m):
   q=2*math.pi*b/m; rr=R+r*math.cos(q); v.append((rr*math.cos(t),rr*math.sin(t),r*math.sin(q)))
 for a in range(n):
  for b in range(m):
   aa=(a+1)%n; bb=(b+1)%m; f.append([base+a*m+b+1,base+aa*m+b+1,base+aa*m+bb+1,base+a*m+bb+1])
def build(kind):
 v=[]; f=[]
 if kind in ("weapon","floating_sword","axe","cross","staff"):
  if kind=="staff": cyl(v,f,0,0,0,.055,1.7); octa(v,f,0,0,.94,.22)
  else:
   cyl(v,f,0,0,-.42,.055,.52); box(v,f,0,0,-.12,.42,.10,.08)
   if kind=="axe": box(v,f,.30,0,.35,.48,.10,.68); octa(v,f,.53,0,.35,.20)
   elif kind=="cross": box(v,f,0,0,.30,.18,.12,1.20); box(v,f,0,0,.55,.75,.12,.18)
   else: box(v,f,0,0,.43,.13,.08,1.20); octa(v,f,0,0,1.08,.12)
 elif kind=="shield": box(v,f,0,0,0,.92,.18,1.12); octa(v,f,0,-.12,.08,.30)
 elif kind=="bell": cyl(v,f,0,0,.12,.34,.58); cyl(v,f,0,0,.48,.30,.12); octa(v,f,0,0,-.30,.10)
 elif kind=="orb": octa(v,f,0,0,0,.50)
 elif kind=="ring": torus(v,f)
 elif kind=="glasses": torus(v,f,.22,.045,20,6); torus(v,f,.22,.045,20,6); box(v,f,0,0,0,.18,.07,.06)
 elif kind=="fairy": octa(v,f,0,0,0,.18); octa(v,f,-.32,0,.12,.26); octa(v,f,.32,0,.12,.26)
 elif kind=="incubus": octa(v,f,0,0,0,.30); octa(v,f,-.20,0,.38,.15); octa(v,f,.20,0,.38,.15)
 elif kind=="bat": octa(v,f,0,0,0,.18); octa(v,f,-.42,0,.04,.30); octa(v,f,.42,0,.04,.30)
 elif kind=="wraith": octa(v,f,0,0,.10,.42); octa(v,f,-.25,0,-.35,.22); octa(v,f,.25,0,-.35,.22)
 return v,f
def write_obj(folder,name,kind,material):
 folder.mkdir(parents=True,exist_ok=True); v,f=build(kind)
 (folder/(name+".mtl")).write_text("newmtl "+material+"\nKd %.4f %.4f %.4f\nKa 0.08 0.08 0.08\nKs 0.35 0.35 0.35\nNs 48\nd 1.0\nillum 2\n"%PALETTE[material],encoding="utf-8")
 lines=["mtllib "+name+".mtl","o "+name,"usemtl "+material]+["v %.6f %.6f %.6f"%p for p in v]+["f "+" ".join(map(str,q)) for q in f]
 (folder/(name+".obj")).write_text("\n".join(lines)+"\n",encoding="utf-8")
def save_png(path,pixels):
 h=len(pixels); w=len(pixels[0]); raw=b"".join(b"\0"+bytes(sum((list(px) for px in row),[])) for row in pixels)
 def chunk(tag,data): return struct.pack(">I",len(data))+tag+data+struct.pack(">I",zlib.crc32(tag+data)&0xffffffff)
 path.parent.mkdir(parents=True,exist_ok=True); path.write_bytes(b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",struct.pack(">2I5B",w,h,8,6,0,0,0))+chunk(b"IDAT",zlib.compress(raw,9))+chunk(b"IEND",b""))
def icon(path,kind,mat):
 w=h=128; im=[[(0,0,0,0) for _ in range(w)] for _ in range(h)]
 base=tuple(int(c*255) for c in PALETTE[mat]); hi=tuple(min(255,int(c*1.28)) for c in base)
 def poly(ps,col):
  for y in range(max(0,min(p[1] for p in ps)),min(h,max(p[1] for p in ps)+1)):
   xs=[]
   for i,(x1,y1) in enumerate(ps):
    x2,y2=ps[(i+1)%len(ps)]
    if y1!=y2 and min(y1,y2)<=y<max(y1,y2): xs.append(int(x1+(y-y1)*(x2-x1)/(y2-y1)))
   xs.sort()
   for a,b in zip(xs[::2],xs[1::2]):
    for x in range(max(0,a),min(w,b+1)): im[y][x]=(*col,255)
 def rect(a,b,c,d,col): poly([(a,b),(c,b),(c,d),(a,d)],col)
 def circle(cx,cy,r,col):
  for y in range(max(0,cy-r),min(h,cy+r+1)):
   dx=int(math.sqrt(max(0,r*r-(y-cy)**2)))
   for x in range(max(0,cx-dx),min(w,cx+dx+1)): im[y][x]=(*col,255)
 if kind in ("weapon","floating_sword","staff"):
  poly([(58,112),(70,112),(70,48),(64,18),(58,48)],base); rect(42,48,86,55,hi); rect(58,105,70,121,hi)
  if kind=="staff": circle(64,18,13,hi)
 elif kind=="axe": rect(59,20,69,116,base); poly([(64,22),(102,34),(91,74),(65,60)],hi)
 elif kind=="cross": rect(56,16,72,112,base); rect(28,42,100,58,hi)
 elif kind=="shield":
  poly([(24,22),(104,22),(98,83),(64,116),(30,83)],base); poly([(34,32),(94,32),(89,78),(64,103),(39,78)],hi); circle(64,65,11,base)
 elif kind=="bell": poly([(40,35),(88,35),(96,88),(32,88)],base); rect(27,86,101,96,hi); circle(64,104,8,hi); rect(58,18,70,34,base)
 elif kind=="orb": circle(64,64,38,base); circle(52,49,12,hi)
 elif kind=="ring": circle(64,64,43,hi); circle(64,64,28,(0,0,0))
 elif kind=="glasses":
  circle(42,62,25,hi); circle(86,62,25,hi); circle(42,62,16,(0,0,0)); circle(86,62,16,(0,0,0)); rect(63,56,65,64,base)
 elif kind=="fairy": poly([(64,38),(24,18),(38,66),(64,80),(90,66),(104,18)],hi); circle(64,55,15,base); circle(64,92,9,base)
 elif kind=="incubus": circle(64,67,28,base); poly([(42,47),(28,12),(56,40)],hi); poly([(86,47),(100,12),(72,40)],hi)
 elif kind=="bat": poly([(64,42),(18,20),(10,88),(52,75),(64,100),(76,75),(118,88),(110,20)],base); circle(64,48,13,hi)
 elif kind=="wraith": poly([(64,15),(102,47),(94,98),(64,118),(34,98),(26,47)],base); circle(52,58,5,hi); circle(76,58,5,hi)
 save_png(path,im)
def main():
 p=argparse.ArgumentParser(); p.add_argument("--root",type=pathlib.Path,default=ROOT); root=p.parse_args().root
 ue=root/"Unreal/SinoMudoUE5/Content/SinoMudo"; proto=root/"prototype"; manifest=[]
 for name,kind,mat,item_id in ASSETS:
  for folder in (ue/"Meshes/Equipment",proto/"models/equipment"): write_obj(folder,name,kind,mat)
  for folder in (ue/"UI/Icons",proto/"icons"): icon(folder/(name+".png"),kind,mat)
  manifest.append({"id":item_id,"asset":name,"kind":kind,"material":mat,"obj":"Meshes/Equipment/"+name+".obj","icon":"UI/Icons/"+name+".png"})
 for folder in (ue/"UI",proto):
  folder.mkdir(parents=True,exist_ok=True); (folder/"equipment_asset_manifest.json").write_text(json.dumps({"version":1,"assets":manifest},ensure_ascii=False,indent=2)+"\n",encoding="utf-8")
 print(json.dumps({"assets":len(ASSETS),"obj_mtl_pairs":len(ASSETS)*2,"icons":len(ASSETS)*2}))
if __name__=="__main__": main()
