#!/usr/bin/env python3
"""Deterministic, dependency-free Gothic OBJ/MTL generator. Units: metres, Z-up."""
from pathlib import Path
import math
ROOT=Path(__file__).resolve().parents[2]
OUTS=(ROOT/"Unreal/SinoMudoUE5/Content/SinoMudo/Meshes",ROOT/"prototype/models")
PALETTE={"Stone":(.235,.255,.285),"StoneTrim":(.34,.355,.38),"Copper":(.32,.19,.105),"DarkIron":(.075,.085,.10)}
class Mesh:
 def __init__(self,name): self.name=name; self.v=[]; self.faces=[]
 def vertex(self,p): self.v.append(tuple(p)); return len(self.v)
 def tri(self,a,b,c,mat): self.faces.append((a,b,c,mat))
 def quad(self,a,b,c,d,mat): self.tri(a,b,c,mat); self.tri(a,c,d,mat)
 def box(self,c,s,mat="Stone"):
  x,y,z=c; a,b,d=[q/2 for q in s]; ids=[self.vertex((x+u*a,y+v*b,z+w*d)) for u,v,w in [(-1,-1,-1),(1,-1,-1),(1,1,-1),(-1,1,-1),(-1,-1,1),(1,-1,1),(1,1,1),(-1,1,1)]]
  for f in ((0,3,2,1),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)): self.quad(*(ids[i] for i in f),mat)
 def beam(self,a,b,w,d,mat="StoneTrim"):
  delta=[b[i]-a[i] for i in range(3)]; length=math.sqrt(sum(q*q for q in delta)); u=[q/length for q in delta]; ref=(0,0,1) if abs(u[2])<.9 else (0,1,0)
  v=(u[1]*ref[2]-u[2]*ref[1],u[2]*ref[0]-u[0]*ref[2],u[0]*ref[1]-u[1]*ref[0]); vl=math.sqrt(sum(q*q for q in v)); v=tuple(q/vl for q in v); q=(u[1]*v[2]-u[2]*v[1],u[2]*v[0]-u[0]*v[2],u[0]*v[1]-u[1]*v[0]); c=tuple((a[i]+b[i])/2 for i in range(3)); start=len(self.v)
  for t in (-length/2,length/2):
   for s,r in ((-1,-1),(1,-1),(1,1),(-1,1)): self.vertex(tuple(c[i]+u[i]*t+v[i]*s*w/2+q[i]*r*d/2 for i in range(3)))
  k=[start+i+1 for i in range(8)]; self.quad(k[0],k[1],k[2],k[3],mat); self.quad(k[4],k[7],k[6],k[5],mat)
  for i in range(4): self.quad(k[i],k[(i+1)%4],k[(i+1)%4+4],k[i+4],mat)
 def lathe(self,profile,sides=20,mat="Copper"):
  rings=[]
  for radius,z in profile: rings.append([self.vertex((radius*math.cos(2*math.pi*i/sides),radius*math.sin(2*math.pi*i/sides),z)) for i in range(sides)])
  lo=self.vertex((0,0,profile[0][1])); hi=self.vertex((0,0,profile[-1][1]))
  for i in range(sides):
   j=(i+1)%sides; self.tri(lo,rings[0][j],rings[0][i],mat); self.tri(hi,rings[-1][i],rings[-1][j],mat)
  for a,b in zip(rings,rings[1:]):
   for i in range(sides): self.quad(a[i],a[(i+1)%sides],b[(i+1)%sides],b[i],mat)
 def export(self,folder):
  folder.mkdir(parents=True,exist_ok=True); obj=folder/(self.name+".obj"); mtl=folder/(self.name+".mtl")
  with mtl.open("w",encoding="utf-8") as f:
   for name,c in PALETTE.items(): f.write("newmtl %s\nKd %.5f %.5f %.5f\nKa .025 .025 .03\nKs .12 .12 .14\nNs 28\nillum 2\n\n"%(name,*c))
  with obj.open("w",encoding="utf-8") as f:
   f.write("# %s | metres | Z-up\nmtllib %s.mtl\no %s\n"%(self.name,self.name,self.name))
   for p in self.v: f.write("v %.6f %.6f %.6f\n"%p)
   uvlist=[]; normals=[]; rows=[]
   for a,b,c,mat in self.faces:
    p=[self.v[i-1] for i in (a,b,c)]; u=[p[1][i]-p[0][i] for i in range(3)]; v=[p[2][i]-p[0][i] for i in range(3)]
    n=(u[1]*v[2]-u[2]*v[1],u[2]*v[0]-u[0]*v[2],u[0]*v[1]-u[1]*v[0]); ln=math.sqrt(sum(x*x for x in n)) or 1; n=tuple(x/ln for x in n); axis=max(range(3),key=lambda i:abs(n[i])); dims=[i for i in range(3) if i!=axis]; uv=[(p[j][dims[0]],p[j][dims[1]]) for j in range(3)]; mn=[min(x[i] for x in uv) for i in range(2)]; mx=[max(x[i] for x in uv) for i in range(2)]; ids=[]
    for x in uv: uvlist.append(tuple((x[i]-mn[i])/max(1e-6,mx[i]-mn[i]) for i in range(2))); ids.append(len(uvlist))
    normals.append(n); rows.append((mat,(a,b,c),ids,len(normals)))
   for p in uvlist: f.write("vt %.6f %.6f\n"%p)
   for p in normals: f.write("vn %.6f %.6f %.6f\n"%p)
   active=""
   for mat,verts,uvs,ni in rows:
    if mat!=active: f.write("usemtl %s\n"%mat); active=mat
    f.write("f "+" ".join("%d/%d/%d"%(v,t,ni) for v,t in zip(verts,uvs))+"\n")
def arch():
 m=Mesh("SM_GothicArchPortal"); w=4.6; spring=3.15; apex=5.6
 for side in (-1,1):
  for i in range(18):
   a=math.pi*i/36; b=math.pi*(i+1)/36; p=(side*w/2*math.cos(a),0,spring+(apex-spring)*math.sin(a)); q=(side*w/2*math.cos(b),0,spring+(apex-spring)*math.sin(b)); m.beam((p[0],-.28,p[2]),(q[0],-.28,q[2]),.48,.55); m.beam((p[0],.28,p[2]),(q[0],.28,q[2]),.48,.55)
 for x in (-2.05,2.05): m.box((x,0,1.55),(.78,.72,3.1)); m.box((x,0,3.12),(1.02,.92,.22),"StoneTrim"); m.box((x,0,.18),(1.18,1.02,.36),"StoneTrim")
 m.box((0,0,5.63),(.54,.78,.34),"StoneTrim"); m.box((0,.02,5.93),(4.9,.72,.18))
 for x in (-1.55,-.95,.95,1.55): m.box((x,-.39,1.65),(.1,.1,2.7),"StoneTrim")
 return m
def stair():
 m=Mesh("SM_GothicGrandStair"); n=14; w=4.2; h=2.8; run=5.6
 for i in range(n):
  y=(i+.5)*run/n; z=(i+.5)*h/n; m.box((0,y,z),(w+.08,run/n+.035,h/n+.035)); m.box((0,y,z+h/n/2),(w+.12,run/n*.22,.055),"StoneTrim")
 for side in (-1,1):
  x=side*2.32; m.beam((x,0,.62),(x,run,h+.62),.28,.34); m.beam((x,0,.2),(x,run,h+.2),.18,.24)
  for i in range(9):
   y=.28+i*(run-.56)/8; m.box((x,y,y/run*h+.4),(.2,.2,.62),"StoneTrim")
  for y,z in ((.1,.78),(run-.1,h+.78)): m.box((x,y,z),(.48,.48,.92),"StoneTrim")
 m.box((0,run+.52,h-.12),(w+1.2,1.1,.34),"StoneTrim"); return m
def pillar():
 m=Mesh("SM_GothicPillar"); m.box((0,0,.16),(1.22,1.22,.32),"StoneTrim"); m.box((0,0,.38),(1.02,1.02,.18)); m.lathe(((.43,.47),(.43,2.95)),12,"Stone")
 for i in range(8):
  a=2*math.pi*i/8; x=.425*math.cos(a); y=.425*math.sin(a); m.beam((x,y,.52),(x,y,2.88),.07,.07,"StoneTrim")
 m.box((0,0,3.02),(1.06,1.06,.24),"StoneTrim"); m.box((0,0,3.24),(1.3,1.3,.2))
 for i in range(4):
  a=math.pi*i/2; m.beam((.42*math.cos(a),.42*math.sin(a),3.28),(.24*math.cos(a),.24*math.sin(a),3.66),.16,.16,"StoneTrim")
 m.box((0,0,3.72),(.72,.72,.18),"StoneTrim"); return m
def bell():
 m=Mesh("SM_MonumentalBell"); m.lathe(((.52,0),(.62,.12),(.70,.32),(.83,.62),(.98,.95),(1.08,1.30),(1.10,1.52),(1,1.62),(.86,1.68),(.78,1.76)),24,"Copper")
 m.lathe(((.99,1.48),(1.10,1.52),(1.11,1.58),(1.02,1.60)),24,"StoneTrim"); m.lathe(((.76,1.68),(.86,1.70),(.88,1.76),(.78,1.78)),24,"Copper")
 m.box((0,0,1.88),(.48,.48,.28),"DarkIron"); m.beam((-.16,0,2.1),(-.16,0,2.55),.12,.12,"DarkIron"); m.beam((.16,0,2.1),(.16,0,2.55),.12,.12,"DarkIron"); m.beam((-.16,0,2.55),(.16,0,2.55),.12,.12,"DarkIron"); m.beam((0,0,1.55),(0,0,.48),.1,.1,"DarkIron"); m.box((0,0,.4),(.28,.28,.25),"DarkIron"); m.beam((-.95,0,2.72),(.95,0,2.72),.18,.2)
 for x in (-.85,.85): m.box((x,0,2.35),(.2,.22,.75)); m.box((x,0,2.78),(.32,.32,.18),"StoneTrim")
 return m
def wall():
 m=Mesh("SM_GothicWallSegment"); m.box((0,0,1.85),(8,.55,3.7))
 for x in (-3.45,3.45): m.box((x,-.12,1.65),(.82,.95,3.3),"StoneTrim"); m.box((x,-.18,3.28),(1.12,1.12,.30)); m.box((x,-.18,.2),(1.18,1.15,.4),"StoneTrim")
 m.box((0,0,3.78),(8.3,.72,.22),"StoneTrim")
 for x in (-3.45,-2.30,-1.15,0,1.15,2.30,3.45): m.box((x,0,4.16),(.68,.72,.60))
 for x in (-2.65,-1.35,0,1.35,2.65): m.box((x,-.31,1.85),(.1,.08,2.65),"StoneTrim")
 return m
if __name__=="__main__":
 for build in (arch,stair,pillar,bell,wall):
  mesh=build()
  for out in OUTS: mesh.export(out)
  print("%s: %d vertices / %d triangles"%(mesh.name,len(mesh.v),len(mesh.faces)))
