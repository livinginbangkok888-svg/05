import asyncio, sys, json
from playwright.async_api import async_playwright
async def main():
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path='/usr/bin/google-chrome')
        pg = await b.new_page(viewport={'width':1400,'height':1100})
        errs=[]; pg.on('console', lambda m: errs.append(m.type+': '+m.text) if m.type in ('error','warning') else None); pg.on('pageerror', lambda e: errs.append('PAGEERROR: '+str(e)))
        await pg.goto('file://'+sys.argv[1], wait_until='load', timeout=120000); await pg.wait_for_timeout(3000)
        await pg.get_by_role('button', name='Drums', exact=True).first.click(); await pg.wait_for_timeout(1200)
        await pg.get_by_role('button', name='☰ Sound library…').click(); await pg.wait_for_timeout(1200)
        sub = pg.locator('button.dlsub', has_text='Drums FX 2').first; await sub.scroll_into_view_if_needed(); await sub.click(); await pg.wait_for_timeout(1000)
        items = await pg.evaluate("() => { const s=[...document.querySelectorAll('button.dlsub')].find(b=>/Drums FX 2/.test(b.textContent)); let n=s.nextElementSibling; const out=[]; while(n && out.length<6){ out.push(n.tagName+':'+n.className+':'+n.textContent.trim().slice(0,200)); n=n.nextElementSibling;} return out; }")
        print(json.dumps(items,ensure_ascii=False,indent=0)[:2000])
        await pg.screenshot(path='lib2.png')
        await b.close(); print(errs)
asyncio.run(main())
