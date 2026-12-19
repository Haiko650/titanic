"""Build the separate, offline 360-degree contact viewer. Requires preview.sh --cube."""
import base64
import json
from pathlib import Path
from bridge_views import marks, order

root = Path(__file__).resolve().parents[1]
src = root / "BuildData"
report = json.loads((src / "Report.json").read_text(encoding="utf-8"))
stops = report["stops"]


def data(label, face):
    blob = (src / "preview" / f"{label}_{face}.webp").read_bytes()
    assert blob[0:4] == b"RIFF" and blob[8:12] == b"WEBP"
    return "data:image/webp;base64," + base64.b64encode(blob).decode("ascii")


views = []
for number in order:
    p = marks[number] if number<0 else stops[number]
    title = p["name"].replace("Ensimmäisen luokan ", "").capitalize() if number in (20, 25) else p["name"]
    deck = "Venekansi" if not p["d"] else "VABCDEFGK"[p["d"]] + "-kansi"
    if number in (20, 25):
        deck += " · 1. luokka"
    views.append(dict(title=title, deck=deck, yaw=p["ang"], pitch=p["up"], bridge=number==-2, face=round(p["ang"]/90) % 4,
                      faces=[[data(f"{phase}{number}", j) for j in range(6)] for phase in ("", "e")]))
template = Path(__file__).with_name("viewer.html").read_text(encoding="utf-8")
payload = json.dumps(views, ensure_ascii=False).replace("<", "\\u003c")
output = src / "Titanic-1912-silta-360.html"
output.write_text(template.replace("__SHIP_VIEWS__", payload).replace("__KEY_PULSES__", json.dumps(report["callNotes"])), encoding="utf-8")
print(output, output.stat().st_size, "bytes")
