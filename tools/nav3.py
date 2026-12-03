import asyncio, sys, json
from playwright.async_api import async_playwright
async def main():
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path='/usr/bin/google-chrome')
        pg = await b.new_page(viewport={'width':1400,'height':1000})
        errs=[]; pg.on('console', lambda m: errs.append(m.type+': '+m.text) if m.type in ('error','warning') else None); pg.on('pageerror', lambda e: errs.append('PAGEERROR: '+str(e)))
        await pg.goto('file://'+sys.argv[1], wait_until='load', timeout=120000); await pg.wait_for_timeout(3000)
        await pg.get_by_role('button', name='Drums', exact=True).first.click(); await pg.wait_for_timeout(1200)
        await pg.get_by_role('button', name='☰ Sound library…').click(); await pg.wait_for_timeout(1500)
        await pg.screenshot(path='lib.png')
        info = await pg.evaluate("() => [...document.querySelectorAll('button,select,.tab,li,a')].filter(b=>b.offsetParent && /Source|Sample|FX 2|FX2/i.test(b.textContent)).map(b=>b.tagName+':'+b.className+':'+b.textContent.trim().slice(0,60)).slice(0,60)")
        print(json.dumps(info,ensure_ascii=False,indent=0)[:4000]); print(errs)
        await b.close()
asyncio.run(main())
