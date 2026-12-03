import asyncio, sys
from playwright.async_api import async_playwright
async def main():
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path='/usr/bin/google-chrome', args=['--autoplay-policy=no-user-gesture-required'])
        pg = await b.new_page(viewport={'width':1400,'height':1000})
        errs=[]; pg.on('console', lambda m: errs.append(m.type+': '+m.text) if m.type in ('error','warning') else None); pg.on('pageerror', lambda e: errs.append('PAGEERROR: '+str(e)))
        await pg.goto('file://'+sys.argv[1], wait_until='load', timeout=120000); await pg.wait_for_timeout(4000)
        await pg.screenshot(path='load.png')
        # buttons/tabs visible
        txt = await pg.evaluate("() => [...document.querySelectorAll('button')].filter(b=>b.offsetParent).map(b=>b.textContent.trim()).slice(0,120)")
        print(txt); print('\n'.join(errs[:30]))
        await b.close()
asyncio.run(main())
