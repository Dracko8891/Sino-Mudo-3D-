import assert from "node:assert/strict";
import http from "node:http";
import { readFile } from "node:fs/promises";
import { resolve } from "node:path";
import { chromium } from "playwright";

const htmlPath=resolve("prototype/playtest.html");
const server=http.createServer(async(req,res)=>{
  if(req.url!=="/playtest.html"){res.writeHead(404);res.end("Not found");return;}
  try{res.writeHead(200,{"content-type":"text/html; charset=utf-8"});res.end(await readFile(htmlPath));}
  catch(error){res.writeHead(500);res.end(String(error));}
});
await new Promise(resolveListen=>server.listen(4173,"127.0.0.1",resolveListen));
let browser;
try{
  browser=await chromium.launch({headless:true,args:["--use-gl=angle","--use-angle=swiftshader"]});
  const page=await browser.newPage({viewport:{width:1280,height:800}});
  const pageErrors=[];
  page.on("pageerror",error=>pageErrors.push(error.message));
  await page.goto("http://127.0.0.1:4173/playtest.html",{waitUntil:"networkidle",timeout:60000});
  await page.waitForFunction(()=>Boolean(window.__playtest),null,{timeout:30000});
  const start=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(start.ability,false,"Player must start without the first ability");
  await page.keyboard.down("ArrowUp");
  await page.waitForTimeout(700);
  await page.keyboard.up("ArrowUp");
  const moved=await page.evaluate(()=>window.__playtest.getState());
  assert.ok(moved.z<start.z-0.5,"Keyboard movement must change player position");
  await page.evaluate(()=>window.__playtest.teleport(14.5,0));
  await page.keyboard.down("d");
  await page.waitForTimeout(350);
  await page.keyboard.up("d");
  const blocked=await page.evaluate(()=>window.__playtest.getState());
  assert.ok(blocked.collisions>0,"World bounds must block movement and count the collision");
  await page.evaluate(()=>window.__playtest.teleport(11.4,7.8));
  await page.keyboard.down("ArrowUp");
  await page.waitForTimeout(2300);
  await page.keyboard.up("ArrowUp");
  const upper=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(upper.level,1,"Walking the east stair flight must reach the upper gallery");
  await page.evaluate(()=>window.__playtest.teleport(10,0));
  await page.keyboard.down("d");
  await page.waitForTimeout(350);
  await page.keyboard.up("d");
  const stairwell=await page.evaluate(()=>window.__playtest.getState());
  assert.ok(stairwell.collisions>blocked.collisions,"The upper stairwell void must reject unsupported floor movement");
  await page.evaluate(()=>window.__playtest.teleport(11.4,-3.7));
  await page.keyboard.down("ArrowDown");
  await page.waitForTimeout(2300);
  await page.keyboard.up("ArrowDown");
  const lower=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(lower.level,0,"Walking back down the stair flight must return to level zero");
  await page.evaluate(()=>window.__playtest.teleport(0,-8));
  await page.keyboard.press("e");
  const unlocked=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(unlocked.ability,true,"Interacting at the chapel must grant resonance sense");
  const gateText=await page.locator("#gate").innerText();
  assert.match(gateText,/DESBLOQUEIO LÓGICO/,"The gate diagnostic must reflect the unlocked requirement");
  assert.deepEqual(pageErrors,[],"Browser runtime must not throw page errors");
  console.log("PLAYTEST PASS: renderer boot, keyboard traversal, boundary collision, chapel interaction and gate-state update.");
}finally{
  if(browser)await browser.close();
  await new Promise(resolveClose=>server.close(resolveClose));
}
