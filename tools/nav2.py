import asyncio, sys, json
from playwright.async_api import async_playwright
async def main():
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path='/usr/bin/google-chrome')
        pg = await b.new_page(viewport={'width':1400,'height':1000})
        errs=[]; pg.on('console', lambda m: errs.append(m.type+': '+m.text) if m.type=='error' else None); pg.on('pageerror', lambda e: errs.append('PAGEERROR: '+str(e)))
        await pg.goto('file://'+sys.argv[1], wait_until='load', timeout=120000); await pg.wait_for_timeout(3000)
        await pg.get_by_role('button', name='Drums', exact=True).first.click(); await pg.wait_for_timeout(1500)
        info = await pg.evaluate("""() => { const h=[...document.querySelectorAll('h3')].find(h=>/Track sound/.test(h.textContent)); if(!h) return 'no card'; const c=h.closest('.card')||h.parentElement; c.scrollIntoView(); return {title:h.textContent, btns:[...c.querySelectorAll('button')].filter(b=>b.offsetParent).map(b=>b.textContent.trim()).slice(0,40)} }""")
        print(json.dumps(info,ensure_ascii=False)); print(errs)
        await pg.wait_for_timeout(500); await pg.screenshot(path='track.png')
        await b.close()
asyncio.run(main())
