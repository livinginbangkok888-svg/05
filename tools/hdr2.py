import asyncio, sys, json
from playwright.async_api import async_playwright
async def main(path):
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path='/usr/bin/google-chrome'); pg = await b.new_page(viewport={'width':1440,'height':900})
        await pg.goto('file://'+path, wait_until='load', timeout=120000); await pg.wait_for_timeout(2500)
        r = await pg.evaluate("""() => { const sa=[...document.querySelectorAll('button')].find(b=>/Start audio/.test(b.textContent)); const out=[]; let e=sa; for(let i=0;i<6&&e;i++){ const cs=getComputedStyle(e); out.push({tag:e.tagName,id:e.id,cls:e.className,disp:cs.display,wrap:cs.flexWrap,w:Math.round(e.getBoundingClientRect().width),ov:cs.overflowX,kids:e.children.length}); e=e.parentElement; }
          const hdr=sa.parentElement; const kids=[...hdr.children].map(k=>({tag:k.tagName,id:k.id,cls:k.className,txt:(k.textContent||'').trim().slice(0,30),w:Math.round(k.getBoundingClientRect().width)})); return {chain:out,kids}; }""")
        print(json.dumps(r,ensure_ascii=False,indent=0)); await b.close()
asyncio.run(main(sys.argv[1]))
