from pathlib import Path
import base64
s=Path("Web/index.in.html").read_text()
for f in [Path('Web/blast.wasm'),*Path('Content/Arcade').glob('*.*')]:
 s=s.replace('@'+f.name+'@',base64.b64encode(f.read_bytes()).decode())
Path("Web/index.html").write_text(s)
