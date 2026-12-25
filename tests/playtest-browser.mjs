import assert from "node:assert/strict";
import http from "node:http";
import { readFile } from "node:fs/promises";
import { resolve } from "node:path";
import { chromium } from "playwright";

const staticFiles = new Map([
  ["/playtest.html", { path: resolve("prototype/playtest.html"), type: "text/html; charset=utf-8" }],
  ["/systems/progression-engine.mjs", { path: resolve("prototype/systems/progression-engine.mjs"), type: "text/javascript; charset=utf-8" }],
  ["/systems/combat-action-machine.mjs", { path: resolve("prototype/systems/combat-action-machine.mjs"), type: "text/javascript; charset=utf-8" }],
  ["/systems/warden-combat-ai.mjs", { path: resolve("prototype/systems/warden-combat-ai.mjs"), type: "text/javascript; charset=utf-8" }],
  ["/systems/session-save-store.mjs", { path: resolve("prototype/systems/session-save-store.mjs"), type: "text/javascript; charset=utf-8" }],
  ["/world/initial-wing.json", { path: resolve("world/initial-wing.json"), type: "application/json; charset=utf-8" }],
  ["/world/exploration-progression.json", { path: resolve("world/exploration-progression.json"), type: "application/json; charset=utf-8" }]
]);
const server=http.createServer(async(req,res)=>{
  const pathname=new URL(req.url,"http://127.0.0.1:4173").pathname;
  const file=staticFiles.get(pathname);
  if(!file){res.writeHead(404);res.end("Not found");return;}
  try{res.writeHead(200,{"content-type":file.type,"cache-control":"no-store"});res.end(await readFile(file.path));}
  catch(error){res.writeHead(500);res.end(String(error));}
});
await new Promise(resolveListen=>server.listen(4173,"127.0.0.1",resolveListen));
let browser;
try{
  browser=await chromium.launch({headless:true,args:["--use-gl=angle","--use-angle=swiftshader"]});
  const page=await browser.newPage({viewport:{width:1280,height:800}});
  // Serve the pinned Three.js package locally during CI so CDN availability
  // cannot masquerade as a gameplay regression.
  await page.route("https://cdn.jsdelivr.net/npm/three@0.160.0/build/three.module.js",route=>route.fulfill({
    path:resolve("node_modules/three/build/three.module.js"),
    contentType:"application/javascript"
  }));
  const pageErrors=[],consoleErrors=[],failedRequests=[];
  page.on("pageerror",error=>pageErrors.push(error.message));
  page.on("console",message=>{if(message.type()==="error")consoleErrors.push(message.text())});
  page.on("requestfailed",request=>failedRequests.push(request.url()+" :: "+(request.failure()?.errorText||"failed")));
  await page.goto("http://127.0.0.1:4173/playtest.html",{waitUntil:"domcontentloaded",timeout:60000});
  try{
    await page.waitForFunction(()=>Boolean(window.__playtest),null,{timeout:30000});
  }catch(error){
    throw new Error("Playtest module did not initialize. pageErrors="+JSON.stringify(pageErrors)+" consoleErrors="+JSON.stringify(consoleErrors)+" failedRequests="+JSON.stringify(failedRequests)+" cause="+error.message);
  }
  const start=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(start.ability,false,"Player must start without the first ability");
  assert.match(await page.locator("#objective").innerText(),/encontre a capela/i,"Initial objective must guide the player to the chapel");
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
  await page.waitForFunction(()=>{const s=window.__playtest.getState();return s.level===1&&s.z<=-2.1},null,{timeout:7000});
  await page.keyboard.up("ArrowUp");
  const upper=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(upper.level,1,"Walking the east stair flight must reach the upper gallery");
  assert.equal(upper.regionId,"gallery_east","The progression state must recognize the upper gallery after the stair transition");
  await page.evaluate(()=>window.__playtest.teleport(10,0));
  await page.keyboard.down("a");
  await page.waitForTimeout(350);
  await page.keyboard.up("a");
  const stairwell=await page.evaluate(()=>window.__playtest.getState());
  assert.ok(stairwell.collisions>blocked.collisions,"The upper stairwell void must reject unsupported floor movement");
  await page.evaluate(()=>window.__playtest.teleport(11.4,-3.7));
  await page.keyboard.down("ArrowDown");
  await page.waitForFunction(()=>{const s=window.__playtest.getState();return s.level===0&&s.z>=8.3},null,{timeout:7000});
  await page.keyboard.up("ArrowDown");
  const lower=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(lower.level,0,"Walking back down the stair flight must return to level zero");
  assert.equal(lower.regionId,"arsenal_east","The progression state must return to the lower arsenal after descending");
  await page.evaluate(()=>window.__playtest.teleport(0,-8));
  await page.keyboard.press("e");
  const unlocked=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(unlocked.ability,true,"Interacting at the chapel must grant resonance sense");
  assert.equal(unlocked.regionId,"chapel_north","The ability beat must execute from the chapel region");
  assert.ok(unlocked.visitedRegionIds.includes("chapel_north"),"The chapel must be recorded as discovered");
  const gateText=await page.locator("#gate").innerText();
  assert.match(gateText,/DESBLOQUEIO LÓGICO/,"The gate diagnostic must reflect the unlocked requirement");

  // Combat QA: keep enemy timing deterministic, then verify the real input/state path.
  await page.evaluate(()=>{window.__playtest.reset();window.__playtest.setAIEnabled(false);window.__playtest.teleport(0,0);window.__playtest.faceEnemy();});
  assert.equal((await page.evaluate(()=>window.__playtest.getState())).regionId,"great_hall","Test teleport must traverse the progression graph, not directly assign a region");
  const enemyStart=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(enemyStart.enemyHealth,180,"Warden must spawn with the documented test health");
  await page.keyboard.press("q");
  const gatedSpecial=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(gatedSpecial.resource,100,"Special without the resonance ability must not consume resource");
  assert.equal(gatedSpecial.enemyHealth,180,"Special without the resonance ability must not damage the enemy");
  assert.match(gatedSpecial.lastAction,/habilidade não adquirida/,"Special must report the missing ability");
  await page.evaluate(()=>window.__playtest.triggerEnemyAttack());
  const telegraph=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(telegraph.enemyState,"telegraph","Enemy attack must expose a telegraph state before damage");
  await page.waitForFunction(()=>window.__playtest.getState().playerHealth===82,null,{timeout:2500});
  const enemyHit=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(enemyHit.playerHealth,82,"An unavoided Warden attack must reduce player health by 18; state="+JSON.stringify(enemyHit)+" events="+await page.locator("#events").innerText());

  // Verify the autonomous enemy loop, not only the deterministic test trigger.
  await page.evaluate(()=>{window.__playtest.reset();window.__playtest.setAIEnabled(true);window.__playtest.teleport(0,0);});
  await page.waitForFunction(()=>window.__playtest.getState().playerHealth===64,null,{timeout:7000});
  await page.waitForFunction(()=>window.__playtest.getState().enemyState==="recover",null,{timeout:1500});
  const autonomousAI=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(autonomousAI.playerHealth,64,"The Guardião AI must complete two autonomous attack cycles");
  assert.equal(autonomousAI.enemyState,"recover","The autonomous attack cycle must enter recovery");
  assert.equal(autonomousAI.wardenAI.phase,"recover","The deterministic AI machine must expose its recovery phase");

  // Reacquire the ability after reset and prove dodge invulnerability against the same attack.
  await page.evaluate(()=>{window.__playtest.reset();window.__playtest.setAIEnabled(false);window.__playtest.teleport(0,-8);window.__playtest.interact();window.__playtest.teleport(0,0);window.__playtest.faceEnemy();});
  await page.evaluate(()=>window.__playtest.triggerEnemyAttack());
  await page.keyboard.press(" ");
  const dodgeStarted=await page.evaluate(()=>window.__playtest.getState());
  assert.match(dodgeStarted.lastAction,/Esquiva/,"Space input must activate dodge; state="+JSON.stringify(dodgeStarted));
  assert.equal(dodgeStarted.invulnerable,true,"Dodge must expose its defensive window immediately");
  await page.waitForFunction(()=>window.__playtest.getState().enemyState==="recover",null,{timeout:2500});
  const dodged=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(dodged.playerHealth,100,"A timed dodge must avoid the Warden attack; state="+JSON.stringify(dodged)+" events="+await page.locator("#events").innerText());
  assert.match(dodged.lastAction,/Esquiva/,"Dodge input must activate the defensive action");

  // A confirmed player hit interrupts the Warden's pending telegraph.
  await page.evaluate(()=>{window.__playtest.reset();window.__playtest.setAIEnabled(false);window.__playtest.teleport(0,0);window.__playtest.faceEnemy();});
  await page.evaluate(()=>window.__playtest.triggerEnemyAttack());
  await page.keyboard.press("j");
  await page.waitForFunction(()=>window.__playtest.getState().enemyHealth===162,null,{timeout:1800});
  const interruptedWarden=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(interruptedWarden.playerHealth,100,"Interrupting the telegraph must prevent the pending enemy strike");
  assert.equal(interruptedWarden.wardenAI.phase,"recover","A successful player hit must force Warden recovery");

  // Out-of-range attacks must not damage the enemy.
  await page.waitForTimeout(600);
  await page.evaluate(()=>window.__playtest.teleport(0,9));
  const outOfRangeBefore=await page.evaluate(()=>window.__playtest.getState());
  await page.keyboard.press("j");
  const outOfRangeAfter=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(outOfRangeAfter.enemyHealth,outOfRangeBefore.enemyHealth,"Attacks outside range must not register");
  assert.match(outOfRangeAfter.lastAction,/fora de alcance/,"Out-of-range rejection must be reported");

  // Verify resource depletion and rejection below the 40-point special cost.
  await page.evaluate(()=>{window.__playtest.reset();window.__playtest.setAIEnabled(false);window.__playtest.teleport(0,-8);window.__playtest.interact();window.__playtest.teleport(0,0);window.__playtest.faceEnemy();});
  await page.keyboard.press("q");
  await page.waitForTimeout(800);
  const firstPulse=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(firstPulse.resource,60,"First special must consume 40 resource");
  await page.keyboard.press("q");
  await page.waitForTimeout(800);
  const secondPulse=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(secondPulse.resource,20,"Second special must leave 20 resource");
  const enemyBeforeRejectedPulse=secondPulse.enemyHealth;
  await page.keyboard.press("q");
  const rejectedPulse=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(rejectedPulse.resource,20,"Special below its resource cost must not consume more resource");
  assert.equal(rejectedPulse.enemyHealth,enemyBeforeRejectedPulse,"Special below its resource cost must not damage the enemy");
  assert.match(rejectedPulse.lastAction,/insuficiente/,"Insufficient resource must be reported");

  // Reset to isolate the attack-chain assertions from resource-boundary checks.
  await page.evaluate(()=>{window.__playtest.reset();window.__playtest.setAIEnabled(false);window.__playtest.teleport(0,-8);window.__playtest.interact();window.__playtest.teleport(0,0);window.__playtest.faceEnemy();});
  // Three distinct light-chain inputs, heavy attack, and resource-gated special.
  const beforeCombo=await page.evaluate(()=>window.__playtest.getState());
  for(let i=0;i<3;i++){
    await page.keyboard.press("j");
    await page.waitForTimeout(450);
  }
  await page.waitForTimeout(450);
  const afterCombo=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(afterCombo.enemyHealth,beforeCombo.enemyHealth-68,"Three light attacks must apply the 18/22/28 damage chain exactly once each");
  assert.equal(afterCombo.combat.phase,"idle","Light chain must finish its explicit recovery phase");
  await page.waitForTimeout(450);
  await page.keyboard.press("k");
  await page.waitForFunction(()=>window.__playtest.getState().combat.phase==="idle",null,{timeout:1800});
  const afterHeavy=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(afterHeavy.enemyHealth,afterCombo.enemyHealth-42,"Heavy attack must have a distinct 42-point effect");
  assert.equal(afterHeavy.combat.phase,"idle","Heavy attack must complete startup, active and recovery phases");
  await page.keyboard.press("q");
  const afterSpecial=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(afterSpecial.resource,60,"Quiet Resonance must consume 40 resource");
  assert.equal(afterSpecial.enemyHealth,afterHeavy.enemyHealth-30,"Quiet Resonance must interrupt and damage a nearby enemy");
  assert.ok(afterSpecial.resource>=0,"Resource must never become negative");
  await page.waitForTimeout(800);
  await page.keyboard.press("j");
  await page.waitForTimeout(450);
  await page.keyboard.press("j");
  await page.waitForFunction(()=>window.__playtest.getState().enemyHealth===0,null,{timeout:1500});
  const defeated=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(defeated.enemyHealth,0,"The Warden must enter the defeated state after sufficient valid hits");
  assert.equal(defeated.enemyState,"defeated","Defeated enemy state must be terminal");

  // Player defeat is terminal until reset: movement, attacks and enemy AI stop.
  await page.evaluate(()=>{window.__playtest.reset();window.__playtest.setAIEnabled(false);window.__playtest.teleport(0,0);});
  for(let hit=1;hit<=6;hit++){
    await page.evaluate(()=>window.__playtest.triggerEnemyAttack());
    const expectedHealth=Math.max(0,100-hit*18);
    await page.waitForFunction(expected=>window.__playtest.getState().playerHealth===expected,expectedHealth,{timeout:2200});
    if(hit<6)await page.waitForFunction(()=>window.__playtest.getState().wardenAI.phase==="idle",null,{timeout:2200});
  }
  await page.waitForFunction(()=>window.__playtest.getState().wardenAI.phase==="idle",null,{timeout:1000});
  const playerDefeated=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(playerDefeated.playerDefeated,true,"Zero health must enter the terminal player-defeated state");
  assert.equal(playerDefeated.enemyHealth,180,"Player defeat must not alter enemy health");
  assert.equal(await page.getByRole("dialog",{name:"A ressonância se apagou"}).isVisible(),true,"Player defeat must show an accessible retry dialog");
  assert.equal(await page.evaluate(()=>document.activeElement.id),"retry","Focus must move into the retry dialog on defeat");
  const defeatedPosition={x:playerDefeated.x,z:playerDefeated.z};
  await page.keyboard.down("w");
  await page.waitForTimeout(350);
  await page.keyboard.up("w");
  await page.keyboard.press("j");
  const lockedPlayer=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(lockedPlayer.x,defeatedPosition.x,"Movement must remain locked after player defeat");
  assert.equal(lockedPlayer.z,defeatedPosition.z,"Movement must remain locked after player defeat");
  assert.equal(lockedPlayer.enemyHealth,180,"Combat input must not execute after player defeat");
  await page.locator("#retry").click();
  const revived=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(revived.playerHealth,100,"Reset must restore player health");
  assert.equal(revived.playerDefeated,false,"Reset must restore the active player state");
  assert.equal(await page.getByRole("dialog",{name:"A ressonância se apagou"}).isVisible(),false,"Retry must dismiss the defeat dialog");

  // Mobile viewport: verify touch movement, interaction, and action controls.
  await page.evaluate(()=>window.__playtest.reset());
  await page.setViewportSize({width:390,height:844});
  assert.equal(await page.locator("#touchControls").isVisible(),true,"Touch movement pad must be visible on a mobile viewport");
  const mobileLayout=await page.evaluate(()=>{
    const a=document.querySelector("#help").getBoundingClientRect();
    const b=document.querySelector("#diag").getBoundingClientRect();
    const overlap=a.left<b.right&&a.right>b.left&&a.top<b.bottom&&a.bottom>b.top;
    return {overlap,horizontalOverflow:document.documentElement.scrollWidth>innerWidth};
  });
  assert.equal(mobileLayout.overlap,false,"Help and diagnostic panels must not overlap on mobile");
  assert.equal(mobileLayout.horizontalOverflow,false,"Mobile layout must not overflow horizontally");
  await page.evaluate(()=>window.__playtest.teleport(0,-8));
  await page.evaluate(()=>{
    const button=document.querySelector("#moveUp");
    button.dispatchEvent(new PointerEvent("pointerdown",{bubbles:true,cancelable:true,pointerId:1,pointerType:"touch",isPrimary:true}));
  });
  const touchPressed=await page.evaluate(()=>window.__playtest.getState());
  assert.ok(touchPressed.movementKeys.includes("w"),"Touch pointerdown must hold the forward movement key: "+JSON.stringify(touchPressed));
  await page.waitForTimeout(600);
  await page.evaluate(()=>{
    document.querySelector("#moveUp").dispatchEvent(new PointerEvent("pointerup",{bubbles:true,cancelable:true,pointerId:1,pointerType:"touch",isPrimary:true}));
  });
  const touchMoved=await page.evaluate(()=>window.__playtest.getState());
  assert.ok(touchMoved.z<-8.5,"Holding the touch movement control must move the player");
  await page.evaluate(()=>window.__playtest.teleport(0,-8));
  await page.locator("#interact").click();
  const touchInteraction=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(touchInteraction.ability,true,"The mobile interaction button must acquire the chapel ability");
  assert.match(await page.locator("#objective").innerText(),/retorne ao Grande Salão/i,"Objective must update after acquiring the ability");
  await page.evaluate(()=>window.__playtest.teleport(0,5));
  await page.locator("#interact").click();
  assert.match(await page.locator("#objective").innerText(),/objetivo concluído/i,"Inspecting the unlocked seal must complete the current objective");
  await page.evaluate(()=>{window.__playtest.teleport(0,0);window.__playtest.faceEnemy();});
  await page.locator("#light").click();
  await page.waitForFunction(()=>window.__playtest.getState().enemyHealth===162,null,{timeout:1500});
  const touchAttack=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(touchAttack.enemyHealth,162,"The on-screen light attack button must register one valid hit");

  // Local save/load round-trip must survive a browser reload and reject invalid region-position pairs.
  await page.evaluate(()=>{window.__playtest.reset();window.__playtest.setAIEnabled(false);window.__playtest.teleport(0,-8);window.__playtest.interact();window.__playtest.teleport(0,0);});
  const beforeSave=await page.evaluate(()=>window.__playtest.getState());
  const savedSession=await page.evaluate(()=>window.__playtest.saveSession());
  assert.equal(savedSession.ok,true,"A valid physical-region session must save to local storage");
  await page.reload({waitUntil:"domcontentloaded"});
  await page.waitForFunction(()=>Boolean(window.__playtest),null,{timeout:30000});
  const afterReload=await page.evaluate(()=>window.__playtest.getState());
  assert.equal(afterReload.ability,true,"Progression ability must survive a page reload after save");
  assert.equal(afterReload.regionId,beforeSave.regionId,"Saved progression region must be restored");
  assert.equal(afterReload.x,beforeSave.x,"Saved player X position must be restored");
  assert.equal(afterReload.z,beforeSave.z,"Saved player Z position must be restored");
  const invalidSave=await page.evaluate(()=>{
    localStorage.setItem("sino-mudo:session:v1",JSON.stringify({schemaVersion:1,savedAt:1,progressionState:{schemaVersion:1,currentRegionId:"archive",visitedRegionIds:["archive"],abilityIds:[],worldStateId:"silent",worldEventIds:[],unlockedShortcutIds:[],completedBeatIds:[],checkpointId:null},player:{x:0,z:0,level:0,health:100,resource:100},enemy:{health:180}}));
    return window.__playtest.loadSession();
  });
  assert.equal(invalidSave.ok,false,"Save loader must reject conceptual regions rather than restore them");

  // WCAG automated smoke audit; this is necessary but not a substitute for manual review.
  await page.addScriptTag({path:resolve("node_modules/axe-core/axe.min.js")});
  const accessibility=await page.evaluate(async()=>await axe.run(document,{runOnly:{type:"tag",values:["wcag2a","wcag2aa","wcag21a","wcag21aa"]}}));
  const violations=accessibility.violations.map(v=>({id:v.id,impact:v.impact,help:v.help,targets:v.nodes.map(n=>n.target)}));
  assert.deepEqual(violations,[],"WCAG automated accessibility violations: "+JSON.stringify(violations));

  assert.deepEqual(pageErrors,[],"Browser runtime must not throw page errors");
  assert.deepEqual(consoleErrors,[],"Browser console must not report errors");
  assert.deepEqual(failedRequests,[],"Browser playtest must not leave failed network requests");
  console.log("PLAYTEST PASS: traversal, stair ascent/descent, touch controls, ability gate, enemy telegraph and autonomous AI, damage, dodge, range rejection, resource boundary, light chain, heavy attack and enemy defeat.");
}finally{
  if(browser)await browser.close();
  await new Promise(resolveClose=>server.close(resolveClose));
}
