"""Writes catalog.json, the list the reader shows, from dist/. With --check, validates everything instead."""
import json, pathlib, re, sys
ROOT = pathlib.Path(__file__).resolve().parent.parent
REPO, PLUGIN = "mf348/found-objects.crosspoint-plugin", "found-objects"
plugin = ROOT / f"{PLUGIN}.crosspoint-plugin"
version = json.loads((plugin / "manifest.json").read_text())["version"]
themes = []
for m in sorted((ROOT / "dist").glob("*/manifest.json")):
    t = json.loads(m.read_text())
    themes.append({"name": t["name"], "title": t["title"], "description": t["description"], "author": t["author"],
                   "version": t["version"], "repository": f"https://github.com/{REPO}",
                   # pinned to the release tag, so what is installed never changes under a version number
                   "base": f"https://raw.githubusercontent.com/{REPO}/v{version}/dist/{m.parent.name}/", "files": t["files"]})
text = json.dumps({"themes": themes}, indent=2) + "\n"
if "--check" not in sys.argv:
    (ROOT / "catalog.json").write_text(text)
    sys.exit(print(f"catalog.json: {len(themes)} themes at v{version}"))
bad = []
def need(ok, what): ok or bad.append(what)
need((ROOT / "catalog.json").read_text() == text, "catalog.json is out of date: run make catalog")
p = json.loads((plugin / "manifest.json").read_text())
need(p["name"] == PLUGIN and re.fullmatch(r"\d+\.\d+\.\d+", p["version"]), "plugin name or version")
need(json.loads((plugin / "device.json").read_text())["version"] == version, "device.json version differs")
need(sorted(p["files"]) == sorted(f.name for f in plugin.iterdir()), "plugin files list differs from the folder")
need((plugin / "README.md").read_text().isascii(), "the on-reader README must be plain ASCII")
need(len(themes) == len(list((ROOT / "themes").iterdir())), "a theme is missing from dist/")
for m in (ROOT / "dist").glob("*/manifest.json"):
    t, app = json.loads(m.read_text()), (m.parent / "app.bin").read_bytes()
    need(t["name"] == m.parent.name and t.get("home") is True, f"{m.parent.name}: name or home flag")
    need(all((m.parent / f).is_file() for f in t["files"]), f"{m.parent.name}: missing file")
    need(m.read_text() == (ROOT / "themes" / m.parent.name.removesuffix("-home") / "manifest.json").read_text(), f"{m.parent.name}: stale manifest")
    need(len(app) <= int.from_bytes(app[4:8], "little") <= 65536, f"{m.parent.name}: does not fit 64 KB")
sys.exit("\n".join(bad) if bad else print(f"ok: {len(themes)} themes, v{version}"))
