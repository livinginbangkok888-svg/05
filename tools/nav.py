import asyncio, sys, json
from playwright.async_api import async_playwright
async def main():
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path='/usr/bin/google-chrome')
        pg = await b.new_page(viewport={'width':1400,'height':1000})
        errs=[]; pg.on('console', lambda m: errs.append(m.type+': '+m.text) if m.type in ('error',) else None); pg.on('pageerror', lambda e: errs.append('PAGEERROR: '+str(e)))
        await pg.goto('file://'+sys.argv[1], wait_until='load', timeout=120000); await pg.wait_for_timeout(3000)
        await pg.get_by_role('button', name='Drums', exact=True).first.click(); await pg.wait_for_timeout(1500)
        txt = await pg.evaluate("() => [...document.querySelectorAll('button,select,h3')].filter(b=>b.offsetParent).map(b=>b.tagName+':'+(b.tagName=='SELECT'?[...b.options].map(o=>o.text).slice(0,40).join('|'):b.textContent.trim().slice(0,40)))")
        print(json.dumps(txt, ensure_ascii=False)[:6000]); print(errs[:20])
        await pg.screenshot(path='drums.png', full_page=False)
        await b.close()
asyncio.run(main())
