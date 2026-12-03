import asyncio, sys
from playwright.async_api import async_playwright
async def main():
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path='/usr/bin/google-chrome')
        for nm,path in [('V58','/home/claude/w/N00000_V58_Drums_2_fix2.html'),('NUEVA','/home/claude/w/work.html')]:
            for w in [2560,1920,1440]:
                pg = await b.new_page(viewport={'width':w,'height':1400})
                errs=[]; pg.on('pageerror', lambda e: errs.append(str(e)))
                await pg.goto('file://'+path, wait_until='load', timeout=120000); await pg.wait_for_timeout(2500)
                r = await pg.evaluate("""() => { const h=document.getElementById('top'); const sa=[...h.querySelectorAll('button')].find(b=>/Start audio/.test(b.textContent)); const r=sa.getBoundingClientRect(); const mc=document.getElementById('mclipb'); return {alto:Math.round(h.getBoundingClientRect().height), startAudio:[Math.round(r.left),Math.round(r.top)], visible: r.right<=innerWidth && r.left>=0, masterClip: mc? (mc.closest('#top')?'barra superior':'tarjeta '+(mc.closest('.card')||{}).id):'no'}; }""")
                print(nm, w, r, errs[:3])
                await pg.screenshot(path=f'top_{nm}_{w}.png', clip={'x':0,'y':0,'width':w,'height':110})
                await pg.close()
        await b.close()
asyncio.run(main())
