"""Exercise the public interface in fresh, uncredentialed Chromium contexts."""
import sys
from playwright.sync_api import sync_playwright

url = sys.argv[1] if len(sys.argv) > 1 else "http://127.0.0.1:8090/"
with sync_playwright() as engine:
    browser = engine.chromium.launch(executable_path=sys.argv[sys.argv.index("--browser")+1] if "--browser" in sys.argv else None)
    for width, height in [(1280, 850), (390, 844)]:
        errors = []
        page = browser.new_page(viewport={"width": width, "height": height}, has_touch=width < 500)
        page.on("pageerror", lambda exc: errors.append(str(exc)))
        page.on("console", lambda msg: errors.append(msg.text) if msg.type == "error" else None)
        page.on("requestfailed", lambda req: errors.append((req.url, req.failure)))
        page.on("response", lambda resp: errors.append(resp.url) if resp.status >= 400 else None)
        assert page.goto(url).status == 200
        page.wait_for_function("document.querySelector('#status').textContent.startsWith('Drag')")
        assert page.evaluate("document.documentElement.scrollWidth <= innerWidth")
        board = page.locator("canvas")
        def point(x,y):
            box = board.bounding_box()
            step = box["width"]/21
            return (box["x"]+(x+1)*step, box["y"]+(y+1)*step)
        def text(selector):
            return page.locator(selector).inner_text()
        def colors():
            return board.evaluate("""c=>{
              const p=c.getContext('2d').getImageData(0,0,c.width,c.height).data;
              let gray=0, blue=0, red=0;
              for(let i=0;i<p.length;i+=4){
                if(p[i+3]>100 && p[i]==32 && p[i+2]==219) blue++;
                if(p[i+3]>100 && p[i]>=216 && p[i+2]<65) red++;
              }
              for(let x=1;x<=20;x++)for(let y=1;y<=20;y++){
                let i=4*(Math.floor(y*c.width/21)*c.width+Math.floor(x*c.width/21));
                if(p[i]==149 && p[i+1]==158 && p[i+2]==171) gray++;
              }
              return [gray,blue,red]
            }""")
        assert colors() == [400,0,0], colors()
        page.mouse.move(*point(9.25,9.75))
        page.mouse.down()
        page.mouse.move(*point(15.25,9.75), steps=6)
        assert abs(float(text("#radius"))-6)<0.1
        page.mouse.up()
        assert abs(float(text("#center").split(",")[0])-9.25)<0.1
        gray,blue,red = colors()
        assert 300<gray<390 and blue>red>0, (gray,blue,red)
        assert float(text("#inner"))<6<float(text("#outer"))
        before = text("#total")
        if width>500 and "--capture" in sys.argv:
            page.screenshot(path="docs/raster.png")
        page.set_viewport_size({"width":width-24,"height":height-20})
        page.wait_for_timeout(150)
        assert text("#total")==before and colors()[2]>0
        page.mouse.move(*point(3,3))
        page.mouse.down()
        assert text("#total")=="0 selected" and text("#inner")=="—"
        page.mouse.up()
        page.click("#fit")
        page.wait_for_selector("#generate")
        tap = page.touchscreen.tap if width < 500 else page.mouse.click
        tap(*point(5,10))
        tap(*point(5,10))
        assert text("#total")=="0 selected"
        page.keyboard.press("g")
        assert "three" in text("#status")
        for x in [5,10,15]:
            tap(*point(x,10))
        page.click("#generate")
        assert "line" in text("#status")
        tap(*point(10,10))
        tap(*point(10,5))
        tap(*point(10,15))
        page.keyboard.press("G")
        assert text("#radius")=="5.00" and text("#center")=="10.00, 10.00"
        page.keyboard.press("C")
        assert colors()==[400,0,0] and text("#radius")=="—"
        page.keyboard.press("e")
        assert "five" in text("#status")
        for x,y in [(1,1),(17,17),(5,13),(13,5),(1,9),(9,1),(9,17),(17,9)]:
            tap(*point(x,y))
        page.click("#ellipse")
        assert text("#metric")=="Semi-major" and float(text("#radius"))>float(text("#minor"))
        assert colors()[1]>100
        page.click("#reset")
        assert colors()==[400,0,0]
        assert not errors, errors
        print(width, "PASS grid, drag, bounds, resize, reset, toggle, invalid input, circle, ellipse, clear. No browser errors.")
        page.close()
    browser.close()
