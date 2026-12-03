import asyncio, sys, json
from playwright.async_api import async_playwright
async def main():
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path='/usr/bin/google-chrome')
        pg = await b.new_page(viewport={'width':1400,'height':1400})
        errs=[]; pg.on('console', lambda m: errs.append(m.type+': '+m.text) if m.type in ('error','warning') else None); pg.on('pageerror', lambda e: errs.append('PAGEERROR: '+str(e)))
        await pg.goto('file://'+sys.argv[1], wait_until='load', timeout=120000); await pg.wait_for_timeout(3000)
        await pg.get_by_role('button', name='Drums', exact=True).first.click(); await pg.wait_for_timeout(1200)
        await pg.get_by_role('button', name='☰ Sound library…').click(); await pg.wait_for_timeout(1200)
        sub = pg.locator('button.dlsub', has_text='Drums FX 2').first; await sub.scroll_into_view_if_needed(); await sub.click(); await pg.wait_for_timeout(800)
        nm = await pg.evaluate("() => { const s=[...document.querySelectorAll('button.dlsub')].find(b=>/Drums FX 2/.test(b.textContent)); const it=s.nextElementSibling.firstElementChild; it.scrollIntoView(); const t=it.textContent; it.click(); return t; }"); print('cargado:',nm); await pg.wait_for_timeout(2500)
        # close library if open
        try:
            x = pg.get_by_role('button', name='×'); 
            if await x.count(): await x.first.click()
        except Exception as e: print('close',e)
        await pg.wait_for_timeout(800)
        await pg.evaluate("() => { const h=[...document.querySelectorAll('h3')].find(h=>/Track sound/.test(h.textContent)); h.scrollIntoView(); }")
        await pg.wait_for_timeout(1500); await pg.screenshot(path='after.png', full_page=False)
        flashes = await pg.evaluate("() => [...document.querySelectorAll('.flash,#flash,.toast')].map(e=>e.textContent)")
        print('flash',flashes); print('\n'.join(errs[:40]))
        await b.close()
asyncio.run(main())
