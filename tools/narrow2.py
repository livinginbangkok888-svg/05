import asyncio, sys
from playwright.async_api import async_playwright
async def run(path, out, width):
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path='/usr/bin/google-chrome')
        pg = await b.new_page(viewport={'width':width,'height':1300})
        errs=[]; pg.on('pageerror', lambda e: errs.append('PAGEERROR: '+str(e))); pg.on('console', lambda m: errs.append(m.text) if m.type=='error' else None)
        await pg.goto('file://'+path, wait_until='load', timeout=120000); await pg.wait_for_timeout(3000)
        await pg.get_by_role('button', name='Drums', exact=True).first.click(); await pg.wait_for_timeout(1200)
        await pg.get_by_role('button', name='☰ Sound library…').click(); await pg.wait_for_timeout(1200)
        await pg.evaluate("() => { const s=[...document.querySelectorAll('button.dlsub')].find(b=>/Kick refs/.test(b.textContent)); s.click(); }"); await pg.wait_for_timeout(600)
        nm = await pg.evaluate("() => { const s=[...document.querySelectorAll('button.dlsub')].find(b=>/Kick refs/.test(b.textContent)); const it=s.nextElementSibling.firstElementChild; const t=it.textContent; it.click(); return t; }")
        await pg.wait_for_timeout(2000); await pg.keyboard.press('Escape'); await pg.wait_for_timeout(500)
        await pg.evaluate("() => { const o=[...document.querySelectorAll('div')].find(d=>getComputedStyle(d).position==='fixed' && /SOURCE/.test(d.textContent) && d.offsetHeight>300); if(o) o.style.display='none'; }")
        box = await pg.evaluate("() => { const h=[...document.querySelectorAll('h3')].find(h=>/Track sound/.test(h.textContent)); const c=h.parentElement; c.scrollIntoView(); const r=c.getBoundingClientRect(); return [r.top,r.height]; }")
        await pg.wait_for_timeout(1200)
        await pg.evaluate("() => { const c=[...document.querySelectorAll('b')].find(b=>/CLONE/.test(b.textContent)); c.scrollIntoView({block:'center'}); }"); await pg.wait_for_timeout(800); await pg.screenshot(path=out, full_page=False)
        print(out, nm, errs[:10]); await b.close()
asyncio.run(run(sys.argv[1], sys.argv[2], int(sys.argv[3])))
