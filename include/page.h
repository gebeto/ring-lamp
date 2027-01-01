// The lamp's web page.
#pragma once
static const char PAGE[] = R"HTML(<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>Ring lamp</title><style>
:root{color-scheme:light dark;--bg:#f6f1ea;--card:#fff;--ink:#2b2320;--dim:#75675f;--line:#e2d8cd;--clay:#a9553c}
@media(prefers-color-scheme:dark){:root{--bg:#1b1715;--card:#26201d;--ink:#f3ebe3;--dim:#ab9c92;--line:#3b322d;--clay:#d98468}}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--ink);font:16px/1.45 system-ui,sans-serif}
main{max-width:520px;margin:0 auto;padding:20px 16px 48px}h1{font-size:22px;margin:4px 0}h2{font-size:16px;margin:0 0 10px}
section{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:16px;margin:14px 0}
#now{color:var(--dim);margin:0}.g{display:grid;grid-template-columns:repeat(auto-fill,minmax(96px,1fr));gap:8px}
button{font:inherit;min-height:46px;border:1px solid var(--line);border-radius:10px;background:transparent;color:inherit;padding:6px 10px;cursor:pointer}
button.p{background:var(--clay);border-color:var(--clay);color:#fff}@media(prefers-color-scheme:dark){button.p{color:#1b1715}}
button:focus-visible,input:focus-visible,select:focus-visible{outline:3px solid var(--clay);outline-offset:2px}
button i{display:inline-block;width:10px;height:10px;border-radius:50%;margin-right:7px}
label{display:block;margin:10px 0 4px;color:var(--dim);font-size:14px}
input,select{font:inherit;width:100%;min-height:44px;padding:8px 10px;border:1px solid var(--line);border-radius:10px;background:var(--bg);color:inherit}
input[type=range]{padding:0}input[type=color]{padding:4px;width:60px}input[type=checkbox]{width:22px;min-height:22px;vertical-align:middle;margin-right:8px}
.r{display:flex;gap:8px;align-items:end;margin-top:10px}.r>*{flex:1}.r>.s{flex:0 0 auto}summary{cursor:pointer;font-weight:600}
</style></head><body><main><h1>Ring lamp</h1><p id="now" role="status">Connecting…</p>
<section id="net" hidden><h2>Connect to your Wi-Fi</h2><form id="wifi"><label for="ssid">Network name (2.4 GHz)</label><input id="ssid" list="nets" required maxlength="32" autocapitalize="none"><datalist id="nets"></datalist>
<label for="pass">Password</label><input id="pass" type="password" maxlength="63"><div class="r"><button class="p">Save and connect</button></div></form></section>
<section><h2>Ticker</h2><div class="g"><button class="p" data-go="/api/ticker">Show ticker</button></div>
<form id="msg"><div class="r"><div><label for="text">Message in the ticker</label><input id="text" maxlength="120"></div><button class="s">Save</button></div></form></section>
<section><h2>Sign</h2><div class="g" id="signs"></div>
<form id="own"><div class="r"><div><label for="st">Your own sign</label><input id="st" maxlength="60" required></div><input class="s" id="sc" type="color" value="#ff0000" aria-label="Sign color"><button class="s">Show</button></div></form></section>
<section><h2>Timer, minutes</h2><div class="g" id="timers"></div></section>
<section><h2>Lamp</h2><div class="g" id="lamps"></div><div class="r"><input class="s" id="lc" type="color" value="#ff8a2a" aria-label="Lamp color"><button id="solid">Use this color</button></div>
<div class="r"><input class="s" id="rc" type="color" value="#ff8a2a" aria-label="Rings color"><select class="s" id="rl" aria-label="Number of rings" style="width:auto"><option value="1">1 line</option><option value="2">2 lines</option><option value="3">3 lines</option><option value="4">4 lines</option></select><button id="rings">Rising rings</button><button id="bounce">Bouncing rings</button></div>
<label for="bright">Brightness</label><input id="bright" type="range" min="5" max="255">
<label for="fire">Fire intensity</label><input id="fire" type="range" min="0" max="100"></section>
<section><details><summary>Settings</summary><form id="set">
<label for="city">Town for weather and time zone</label><input id="city" maxlength="60">
<label for="units">Temperature</label><select id="units"><option value="c">°C</option><option value="f">°F</option></select>
<label for="speed">Text speed, columns a second</label><input id="speed" type="number" min="3" max="20">
<div class="r"><div><label for="nf">Dim from, hour</label><input id="nf" type="number" min="0" max="23"></div><div><label for="nt">until, hour</label><input id="nt" type="number" min="0" max="23"></div><div><label for="nb">Dimmed to</label><input id="nb" type="number" min="0" max="255"></div></div>
<label for="ma">Current limit, mA</label><input id="ma" type="number" step="100">
<div class="r"><button class="p">Save settings</button></div></form></details></section>
<section><details><summary>Set up the pixels</summary><p>Press Show test, then change these until ABC is upright and readable at the front, with the green line above it.</p>
<div class="g"><button id="test">Show test</button></div><form id="lay">
<label for="corner">First pixel, seen from outside</label><select id="corner"><option value="0">Top left</option><option value="1">Top right</option><option value="2">Bottom left</option><option value="3">Bottom right</option></select>
<label><input id="zig" type="checkbox">Every other line runs backward</label><label><input id="rows" type="checkbox">Lines run round the ring</label>
<label for="turn">Turn the picture, columns</label><input id="turn" type="number" min="0"></form></details></section>
</main><script>
const $=i=>document.getElementById(i),q=o=>new URLSearchParams(o);
const signs=[["On air","ON AIR","ff0000"],["Meeting","MEETING","ff5000"],["Busy","BUSY","ff0000"],["Focus","FOCUS","7800ff"],["Back soon","BACK SOON","ff7800"],["Free","FREE","00c828"]];
let filled=false;
async function go(u,o){try{const r=await fetch(u,o);if(!r.ok)throw 0;show(await r.json())}catch(e){$("now").textContent="No answer from the lamp. Check that it is on."}}
function show(s){$("now").textContent=s.now;$("net").hidden=s.online;
 if(filled)return;filled=true;
 $("turn").max=s.cols-1;$("ma").min=s.maMin;$("ma").max=s.maMax;
 for(const k of ["text","city","units","speed","nf","nt","nb","ma","bright","fire","corner","turn"])$(k).value=s[k];
 $("zig").checked=s.zig;$("rows").checked=s.rows;
 if(!s.online)fetch("/api/scan").then(r=>r.json()).then(l=>l.forEach(n=>{const o=document.createElement("option");o.value=n;$("nets").append(o)})).catch(()=>{})}
function add(box,name,url,color){const b=document.createElement("button");if(color){const i=document.createElement("i");i.style.background="#"+color;b.append(i)}b.append(name);b.onclick=()=>go(url);$(box).append(b)}
signs.forEach(([n,t,c])=>add("signs",n,"/api/sign?"+q({text:t,color:c,fx:"scroll"}),c));
[5,10,15,25,45,60].forEach(m=>add("timers",m,"/api/timer?min="+m));add("timers","Stop","/api/timer?min=0");
[["Campfire","fire"],["Calm fire","calm"],["Wild blaze","blaze"],["Rainbow","rainbow"],["Plasma","plasma"],["Lava lamp","lava"],["Aurora","aurora"],["Police","police"],["Warm white","warm"]].forEach(([n,e])=>add("lamps",n,"/api/lamp?effect="+e));
document.querySelectorAll("[data-go]").forEach(b=>b.onclick=()=>go(b.dataset.go));
const on=(f,h)=>$(f).addEventListener("submit",e=>{e.preventDefault();h()});
on("msg",()=>go("/api/set?"+q({text:$("text").value})));
on("own",()=>go("/api/sign?"+q({text:$("st").value,color:$("sc").value.slice(1),fx:"scroll"})));
$("solid").onclick=()=>go("/api/lamp?"+q({effect:"solid",color:$("lc").value.slice(1)}));
$("rings").onclick=()=>go("/api/lamp?"+q({effect:"rings",color:$("rc").value.slice(1),lines:$("rl").value}));
$("bounce").onclick=()=>go("/api/lamp?"+q({effect:"bounce",color:$("rc").value.slice(1),lines:$("rl").value}));
["bright","fire"].forEach(k=>{let timer;$(k).oninput=()=>{clearTimeout(timer);timer=setTimeout(()=>go("/api/set?"+k+"="+$(k).value),120)}});
on("set",()=>go("/api/set?"+q(Object.fromEntries(["city","units","speed","nf","nt","nb","ma"].map(k=>[k,$(k).value])))));
$("test").onclick=()=>go("/api/test");
$("lay").addEventListener("submit",e=>e.preventDefault());
$("lay").onchange=()=>go("/api/set?"+q({corner:$("corner").value,zig:+$("zig").checked,rows:+$("rows").checked,turn:$("turn").value}));
on("wifi",()=>{const b=q({ssid:$("ssid").value,pass:$("pass").value});go("/api/wifi",{method:"POST",body:b})});
const tick=()=>go("/api/state?tz="+(-new Date().getTimezoneOffset()));tick();setInterval(tick,5000);
</script></body></html>)HTML";
