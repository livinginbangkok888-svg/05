import asyncio, sys
from playwright.async_api import async_playwright
async def main(path):
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path='/usr/bin/google-chrome')
        for w in [1280,1366,1440,1920]:
            pg = await b.new_page(viewport={'width':w,'height':900})
            await pg.goto('file://'+path, wait_until='load', timeout=120000); await pg.wait_for_timeout(2500)
            r = await pg.evaluate("""() => { const h=document.getElementById('top'); const bs=[...h.querySelectorAll('button,select,input')].filter(b=>b.offsetParent); const cut=bs.filter(b=>{const r=b.getBoundingClientRect(); return r.right>innerWidth+1||r.left<-1}).map(b=>b.textContent.trim()||b.tagName); const sa=bs.find(b=>/Start audio/.test(b.textContent)); return {altoBarra:Math.round(h.getBoundingClientRect().height), startAudio:sa?[Math.round(sa.getBoundingClientRect().left),Math.round(sa.getBoundingClientRect().right)]:null, cortados:cut}; }""")
            print(w, r)
            if w in (1280,1920): await pg.screenshot(path=f'hdr_{w}.png', clip={'x':0,'y':0,'width':w,'height':110})
            await pg.close()
        await b.close()
asyncio.run(main(sys.argv[1]))
