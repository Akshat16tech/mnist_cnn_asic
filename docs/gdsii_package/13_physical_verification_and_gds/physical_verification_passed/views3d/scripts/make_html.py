# Builds the interactive 3D page (three.js) with the clipped GDS data embedded.
import json, base64, os
NM = os.environ.get("THREE_DIR", "node_modules/three/")  # npm install three@0.160.0
def durl(p):
    return "data:text/javascript;base64," + base64.b64encode(open(NM + p, "rb").read()).decode()
from stack import STACK, TECH, load

Q = 0.005  # coordinate step in um, stored as integers
WINS = [
    ("w30_acc7", "30 um around flop _30437_ (s3_acc bit 7)", 1),
    ("sram_inner", "20 um inside an SRAM macro", 1),
    ("die_coarse", "Whole die: met4, via4, met5 and SRAM outlines", 40),
]
data = {}
for name, label, zdef in WINS:
    d = load(name)
    x0, y0, x1, y1 = d["window_um"]
    layers = {}
    for ln, traps in d["layers"].items():
        if not traps:
            continue
        flat = []
        for t in traps:
            for x, y in t:
                flat += [round((x - x0) / Q), round((y - y0) / Q)]
        layers[ln] = flat
    w = {"label": label, "zdef": zdef, "win": [x0, y0, x1, y1], "layers": layers}
    if "macros" in d:
        w["macros"] = [[round(v - o, 3) for v, o in zip(m["box"], (x0, y0, x0, y0))] for m in d["macros"]]
    data[name] = w
stack = [[s[0], s[1], s[2], s[3], s[4]] for s in STACK]
sha = load("w30_acc7")["gds_sha256_16"]

html = r"""<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8">
<title>MNIST CNN ASIC: 3D layer stack from the final GDS</title>
<style>
html,body{margin:0;height:100%;background:#1b1d22;color:#ddd;font:14px "DejaVu Sans",Arial,sans-serif;overflow:hidden}
#v{position:absolute;left:0;top:0;right:330px;bottom:0}
#p{position:absolute;right:0;top:0;width:310px;bottom:0;padding:10px;overflow-y:auto;background:#22252b;border-left:1px solid #333}
h1{font-size:16px;margin:4px 0 8px} select,input[type=range]{width:100%}
.l{display:flex;align-items:center;font:12px "DejaVu Sans Mono",monospace;margin:2px 0}
.l span.c{width:14px;height:14px;margin:0 6px;display:inline-block}
.s{color:#999;font-size:12px;line-height:1.45;margin-top:10px}
label.k{display:block;margin-top:10px}
</style></head><body>
<div id="v"></div>
<div id="p">
<h1>3D layer stack, final GDS</h1>
<select id="win"></select>
<label class="k">Z scale: <b id="zv"></b></label><input id="zs" type="range" min="1" max="80" step="1">
<label class="k">Explode gap (display): <b id="ev"></b></label><input id="ex" type="range" min="0" max="100" step="1" value="0">
<div style="margin-top:10px">Layer, z bottom, thickness (um)</div>
<div id="ls"></div>
<div class="s" id="info"></div>
<div class="s">Drag to rotate, right drag to pan, wheel to zoom.<br>
three.js 0.160.0 (MIT) is embedded, so the page works offline.<br>Shapes are clipped from the final GDS (sha256 __SHA__, layout p119_final_t1550_s2b) with KLayout 0.29.8.
__TECH__. licon uses the alldiffcont line.<br>
Z scale 1 means real heights. Larger values stretch heights only; x and y stay real.
Explode adds a display gap between layers and does not change any shape.</div>
</div>
<script type="importmap">{"imports":{"three":"__THREE__","three/addons/controls/OrbitControls.js":"__ORBIT__"}}</script>
<script type="module">
import * as THREE from "three";
import {OrbitControls} from "three/addons/controls/OrbitControls.js";
const DATA=__DATA__, STACK=__STACK__, Q=__Q__;
const v=document.getElementById("v");
const R=new THREE.WebGLRenderer({antialias:true}); R.setPixelRatio(window.devicePixelRatio); v.appendChild(R.domElement);
const S=new THREE.Scene(); S.background=new THREE.Color(0x1b1d22);
const C=new THREE.PerspectiveCamera(30,1,0.01,1e6); C.up.set(0,0,1);
const O=new OrbitControls(C,R.domElement);
S.add(new THREE.AmbientLight(0xffffff,0.55)); const L1=new THREE.DirectionalLight(0xffffff,0.9); L1.position.set(-1,-2,3); S.add(L1);
const L2=new THREE.DirectionalLight(0xffffff,0.3); L2.position.set(2,1,1); S.add(L2);
let group=null, meshes=[], cur=null, hidden={};
function prismGeo(flat){
  const n=flat.length/8, P=new Float32Array(n*36*3); let k=0;
  const F=[[0,3,2,0,2,1],[4,5,6,4,6,7],[0,1,5,0,5,4],[1,2,6,1,6,5],[2,3,7,2,7,6],[3,0,4,3,4,7]];
  for(let i=0;i<n;i++){
    const v8=[];
    for(let j=0;j<4;j++) v8.push([flat[i*8+j*2]*Q,flat[i*8+j*2+1]*Q,0]);
    for(let j=0;j<4;j++) v8.push([v8[j][0],v8[j][1],1]);
    for(const f of F) for(const idx of f){P[k++]=v8[idx][0];P[k++]=v8[idx][1];P[k++]=v8[idx][2];}
  }
  const g=new THREE.BufferGeometry(); g.setAttribute("position",new THREE.BufferAttribute(P,3)); g.computeVertexNormals(); return g;
}
function build(name){
  if(group){S.remove(group); group.traverse(o=>{if(o.geometry)o.geometry.dispose();});}
  group=new THREE.Group(); meshes=[]; cur=DATA[name];
  const w=cur.win, W=w[2]-w[0], H=w[3]-w[1];
  const base=new THREE.Mesh(new THREE.BoxGeometry(W,H,0.01),new THREE.MeshLambertMaterial({color:0x30343b}));
  base.position.set(W/2,H/2,-0.005); group.add(base);
  STACK.forEach((s,i)=>{const f=cur.layers[s[0]]; if(!f)return;
    const m=new THREE.Mesh(prismGeo(f),new THREE.MeshLambertMaterial({color:s[3]})); m.userData={i:i,z0:s[1],t:s[2],ln:s[0]}; group.add(m); meshes.push(m);});
  if(cur.macros){cur.macros.forEach(b=>{const g=new THREE.BoxGeometry(b[2]-b[0],b[3]-b[1],1);g.translate(0,0,0.5);
    const m=new THREE.Mesh(g,new THREE.MeshLambertMaterial({color:0x4a6fa5,transparent:true,opacity:0.5,depthWrite:false}));
    m.position.set((b[0]+b[2])/2,(b[1]+b[3])/2,0); m.userData={macro:true}; group.add(m); meshes.push(m);});}
  S.add(group);
  document.getElementById("zs").value=cur.zdef; hidden={}; legend(); apply();
  const r=Math.max(W,H); O.target.set(W/2,H/2,0); C.position.set(W/2-1.2*r,H/2-1.7*r,1.3*r); C.near=r/1e4; C.far=r*50; C.updateProjectionMatrix(); O.update();
  document.getElementById("info").innerHTML="Window x "+w[0].toFixed(2)+" to "+w[2].toFixed(2)+" um, y "+w[1].toFixed(2)+" to "+w[3].toFixed(2)+" um."+(cur.macros?"<br>11 SRAM macros drawn as outlines up to the met4 top. Standard cells are not drawn at this scale.":"");
}
function apply(){
  const zs=+document.getElementById("zs").value, ex=+document.getElementById("ex").value;
  const W=cur.win[2]-cur.win[0], gap=ex/100*(W/40);
  document.getElementById("zv").textContent=zs==1?"1 (real heights)":"x"+zs+" (exaggerated)";
  document.getElementById("ev").textContent=gap.toFixed(2)+" um";
  for(const m of meshes){
    if(m.userData.macro){m.scale.z=(4.0211+0.845)*zs; continue;}
    const u=m.userData; m.position.z=u.z0*zs+gap*u.i; m.scale.z=u.t*zs; m.visible=!hidden[u.ln];}
}
function legend(){
  const el=document.getElementById("ls"); el.innerHTML="";
  STACK.forEach(s=>{const has=!!cur.layers[s[0]]; const d=document.createElement("label"); d.className="l";
    d.innerHTML='<input type="checkbox" '+(has?"checked":"disabled")+'><span class="c" style="background:'+(has?s[3]:"#444")+'"></span>'+
    (s[0]+"      ").slice(0,6)+" "+s[1].toFixed(4)+"  "+s[2].toFixed(4);
    if(!has)d.style.color="#555";
    d.querySelector("input").onchange=e=>{hidden[s[0]]=!e.target.checked;apply();}; el.appendChild(d);});
}
const sel=document.getElementById("win");
for(const k in DATA){const o=document.createElement("option");o.value=k;o.textContent=DATA[k].label;sel.appendChild(o);}
sel.onchange=()=>build(sel.value);
document.getElementById("zs").oninput=apply; document.getElementById("ex").oninput=apply;
function size(){const w=v.clientWidth,h=v.clientHeight;R.setSize(w,h);C.aspect=w/h;C.updateProjectionMatrix();}
window.addEventListener("resize",size); size(); build("w30_acc7");
(function loop(){requestAnimationFrame(loop);O.update();R.render(S,C);})();
</script></body></html>
"""
html = (html.replace("__DATA__", json.dumps(data, separators=(",", ":")))
        .replace("__STACK__", json.dumps(stack)).replace("__Q__", str(Q))
        .replace("__SHA__", sha).replace("__THREE__", durl("build/three.module.min.js"))
        .replace("__ORBIT__", durl("examples/jsm/controls/OrbitControls.js")).replace("__TECH__", TECH))
open("mnist_cnn_asic_3d_stack.html", "w").write(html)
print(len(html))
