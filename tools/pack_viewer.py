"""Bundle the device's exact glyphs and FastLED permutation with the viewer."""
import gzip
import hashlib
import json
import re
from pathlib import Path

Import("env")
root = Path(env.subst("$PROJECT_DIR"))
src = root / "firmware/GyverTwink_v1.2"
def read(name):
    return (src / name).read_text(encoding="utf-8")

glyphs = {c: json.loads("[" + rows + "]") for c, rows in
          re.findall(r'\{"(.)",\{([\d,]+)\}\}', read("lettering.h"))}
perm = (root / "libraries/FastLED/src/noise.cpp").read_text(encoding="utf-8").split("p[] = {")[1].split("}")[0]
names = json.loads(read("playlistPage.h").split("const names=")[1].split(";")[0])
names.append("Бегущая строка")
assert len(glyphs) >= 79 and len(names) == 33
js = "const assets=" + json.dumps(dict(font=glyphs, perm=json.loads("["+perm+"]"), names=names),ensure_ascii=False) + ";\n"
for path in ["renderer.js", "viewer.js"]:
    js += (root / "web" / path).read_text(encoding="utf-8") + "\n"
packed = gzip.compress(js.encode(),mtime=0)
rev = hashlib.sha256(packed).hexdigest()[:12]
out = Path(env.subst("$PROJECT_BUILD_DIR")) / "viewer"
out.mkdir(parents=True,exist_ok=True)
env.Append(CPPPATH=[str(out)])
code = '#define VIEW_REV "' + rev + '"\nstatic const byte viewerJS[] PROGMEM={' + ','.join(map(str,packed))+'};\n'
header = out / "viewer_data.h"
if not header.exists() or header.read_text()!=code:
    header.write_text(code)
