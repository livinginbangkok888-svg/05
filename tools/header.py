import asyncio, sys, json
from playwright.async_api import async_playwright
async def main(path):
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path='/usr/bin/google-chrome')
        for w in [1280,1366,1440,1536,1920]:
            pg = await b.new_page(viewport={'width':w,'height':900})
            await pg.goto('file://'+path, wait_until='load', timeout=120000); await pg.wait_for_timeout(2500)
            r = await pg.evaluate("""() => { const bs=[...document.querySelectorAll('button')].filter(b=>b.offsetParent && b.getBoundingClientRect().top<80); const sa=bs.find(b=>/Start audio/.test(b.textContent)); const last=bs.reduce((m,b)=>Math.max(m,b.getBoundingClientRect().right),0); return {startRight: sa? Math.round(sa.getBoundingClientRect().right):null, maxRight: Math.round(last), docW: document.documentElement.scrollWidth}; }""")
            print(w, r)
            if w==1366: await pg.screenshot(path='hdr1366.png', clip={'x':0,'y':0,'width':1366,'height':60})
            await pg.close()
        await b.close()
asyncio.run(main(sys.argv[1]))
