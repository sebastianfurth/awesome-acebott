// Run from the repository root with playwright-core and Chrome installed.
const { chromium } = require('playwright-core');
const assert = require('node:assert/strict');
const { execFileSync } = require('node:child_process');
const html = execFileSync('python3',['-c','import prepare,sys;sys.stdout.buffer.write(prepare.dashboard())']);
async function main(){
  const browser=await chromium.launch({channel:'chrome',headless:true});
  try {
    const page=await browser.newPage({locale:'fr-CA',viewport:{width:320,height:800}});
    const errors=[],posts=[];
    let sample='0 0 0 0 0 1 1 2 135 4095 140\nRot';
    page.on('pageerror',err=>errors.push(err.message));
    await page.addInitScript(()=>{
      window.said=[];
      window.speechSynthesis.speak=u=>said.push([u.lang,u.text]);
    });
    await page.route('http://192.168.4.1/**',r=>{
      const req=r.request();
      if(req.method()==='POST'){
        posts.push([new URL(req.url()).pathname,req.headers()['x-qd003']]);
        return r.fulfill({body:'OK'});
      }
      if(req.url().endsWith('/state'))return r.fulfill({body:sample});
      return r.fulfill({contentType:'text/html; charset=utf-8',body:html});
    });
    await page.goto('http://192.168.4.1/');
    const tag=t=>page.waitForFunction(t=>document.getElementById('tag').textContent===t,t,{timeout:3500});
    await tag('Rouge');
    for(const [code,red,locale] of [['de','Rot','de-DE'],['es','Rojo','es-ES'],['it','Rosso','it-IT'],['fr','Rouge','fr-FR'],['en','Red','en-GB']]){
      await page.selectOption('#lang',code);
      await tag(red);
      assert.equal(await page.getAttribute('html','lang'),code);
      await page.click('#voice');
      assert.equal(await page.evaluate(()=>said.at(-1)[0]),locale);
      await page.click('#voice');
      assert(await page.isEnabled('#black'));
      assert.equal(await page.locator('.sensor.on strong').textContent(),'4095');
      await page.evaluate(()=>document.querySelectorAll('details:not(#video)').forEach(d=>d.open=true));
      assert(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),code);

    }
    await page.reload();await tag('Red');
    if(process.env.SHOT){
      await page.setViewportSize({width:390,height:734});
      sample='0 1 0 0 0 0 0 2 135 4095 140\nRed';
      await page.waitForFunction(()=>document.getElementById('test').disabled);
      await page.screenshot({path:process.env.SHOT});
      sample='0 0 0 0 0 1 1 2 135 4095 140\nRot';
      await page.waitForFunction(()=>!document.getElementById('black').disabled);
    }
    await page.click('#cal summary');await page.click('#black');
    await page.waitForFunction(()=>!document.getElementById('combo').disabled);
    await page.click('#combo');
    assert.deepEqual(posts,[['/dunkel','IR'],['/kombi','IR']]);
    sample='1 0 0 1 1 4 5 0 130 125 130\nGesicht 7';
    await tag('Face 7');assert(await page.isDisabled('#test'));
    assert.equal(await page.textContent('#combo'),'Track 2 · Signs on');
    sample='0 1 0 0 1 0 0 0 130 125 130\n';
    await tag('No clear colour');assert(await page.isDisabled('#white'));
    sample='bad';
    await tag('Check Wi-Fi');assert(await page.isDisabled('#combo'));
    sample='0 0 0 0 1 3 0 0 130 125 130\nDurchfahrt verboten';
    await tag('No entry');
    assert.deepEqual(errors,[]);
    console.log('Dashboard OK: 5 languages, voice selection, 320px width, persistence, sensors, commands and reconnection');
  } finally {await browser.close()}
}
main().catch(e=>{console.error(e);process.exitCode=1});
