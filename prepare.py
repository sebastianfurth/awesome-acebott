"""Generate a local Arduino sketchbook. Never write to a board or the tutorial."""
import argparse
import gzip
import json
from hashlib import sha256
from io import BytesIO
from pathlib import Path
import shutil
import sys
import tempfile
from urllib.request import urlopen
from zipfile import ZipFile

ROOT = Path(__file__).resolve().parent
BASE = ("https://raw.githubusercontent.com/pepeangell5/SMART-CAR-QD001/"
        "be0bd4d28a84f0203f86ad3067589b38bc9e4d1e/Archivo%20de%20Librerias%20arduinoIDE/")
LIBS = {
    "ACB_SmartCar_V2": (BASE + "ACB_SmartCar_V2.zip",
        "7871239c71974ee652d85adaa14d2ebfdf7421b432f107950704eaff8520a5cf"),
    "EspSoftwareSerial": (BASE + "EspSoftwareSerial.zip",
        "92f86333f9612b85c7247a1b9025843fcf16e3dce53a3fb7fbdb1259ea53d1d3"),
    "ESP32Servo": ("https://downloads.arduino.cc/libraries/github.com/madhephaestus/ESP32Servo-1.2.1.zip",
        "b8354f2c663f9ae1653cc3babbf37e074be39e908bf4f350c5f1b03bc71d6874"),
}
ORIGINAL = {
    "QD003.ino": "87b47c196c6164ef94ef9d79f75e82577487eec69d4e8888d4a0f169d4b696e8",
    "ACB_CanMV.h": "b0605234727c2c9a9d3936782ef1f9f97df7a383cc95362dce8e88b69f6ba2c7",
    "ACB_CanMV.cpp": "dd0c36a52b9a6c3956caccf52ec32f4da11cd2cfc9662ade2589a62fc78ec76e",
}


def patch(source, target):
    text = source.decode("utf-8").replace("\r\n", "\n")
    if sha256(text.encode()).hexdigest() != ORIGINAL[target.name]:
        raise ValueError(f"{target.name}: expected English QD003 V2 V1.2. Check tutorial version.")
    lines = text.splitlines(True)
    pos = 0
    delta = ROOT / "patches" / (target.name + ".delta")
    with target.open("w", encoding="utf-8", newline="\n") as out:
        for line in delta.read_text(encoding="utf-8").splitlines(True):
            if line.startswith("@@ "):
                start, count = map(int, line[3:].split())
                start -= 1
                if not pos <= start <= start + count <= len(lines):
                    raise ValueError(f"Invalid edit in {delta}")
                out.writelines(lines[pos:start])
                pos = start + count
            else:
                out.write(line)
        out.writelines(lines[pos:])


def dashboard():
    """Bundle the offline web page in flash, with one column per locale."""
    lines = (ROOT / "web/strings.txt").read_text(encoding="utf-8").splitlines()
    langs = lines[0].split("|")[1:]
    catalog = {code: {} for code in langs}
    for number, line in enumerate(lines[1:], 2):
        key, *values = line.split("|")
        if len(values) != len(langs) or not all(values) or key in catalog["en"]:
            raise ValueError(f"Check web/strings.txt line {number}")
        for code, value in zip(langs, values):
            catalog[code][key] = value
    html = (ROOT / "web/index.html").read_text(encoding="utf-8")
    translations = json.dumps(catalog, ensure_ascii=False, separators=(",", ":"))
    return html.replace("/*STRINGS*/", translations.replace("<", r"\u003c")).encode()


def web_header(build):
    data = gzip.compress(dashboard(), mtime=0)
    with (build / "QD003/Web.h").open("w", encoding="ascii") as output:
        output.write("#pragma once\nstatic const unsigned char seite[] PROGMEM={\n")
        for i in range(0, len(data), 24):
            output.write(",".join(map(str, data[i:i+24])) + ",\n")
        output.write("};\n")


def tutorial(folder, build):
    for ino in folder.rglob("8.APP_Control.ino"):
        if sha256(ino.read_bytes().replace(b"\r\n", b"\n")).hexdigest() != ORIGINAL["QD003.ino"]:
            continue
        archive = ino.parents[2] / "4.library" / "ACB_CanMV.zip"
        if archive.is_file():
            break
    else:
        raise ValueError("No matching 8.APP_Control.ino + ACB_CanMV.zip. Select the unpacked English QD003 V2 V1.2 folder.")
    shutil.copytree(ROOT / "QD003", build / "QD003")
    web_header(build)
    patch(ino.read_bytes(), build / "QD003/QD003.ino")
    lib = build / "libraries/ACB_CanMV"
    lib.mkdir(parents=True)
    with ZipFile(archive) as z:
        for name in ("ACB_CanMV.h", "ACB_CanMV.cpp"):
            patch(z.read("ACB_CanMV/" + name), lib / name)
    shutil.copy(ROOT / "patches/Empfang.h", lib)


def dependencies(build):
    for name, (url, digest) in LIBS.items():
        print("Downloading", name, flush=True)
        with urlopen(url, timeout=45) as response:
            data = response.read(8 * 1024 * 1024)
        if sha256(data).hexdigest() != digest:
            raise ValueError(f"{name}: unexpected archive checksum")
        with ZipFile(BytesIO(data)) as z:
            z.extractall(build / "libraries")
    (build / "libraries/ESP32Servo-1.2.1").rename(build / "libraries/ESP32Servo")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("tutorial", type=Path)
    parser.add_argument("--download", action="store_true", help="Download the three pinned dependencies")
    args = parser.parse_args()
    dest = ROOT / "build"
    if dest.exists():
        sys.exit("build already exists. Rename it to preserve your changes and try again.")
    with tempfile.TemporaryDirectory(dir=ROOT) as temp:
        stage = Path(temp) / "build"
        tutorial(args.tutorial.resolve(), stage)
        if args.download:
            dependencies(stage)
        stage.rename(dest)
    print("Ready:", dest / "QD003/QD003.ino")
    if not args.download:
        print("Offline mode. Add the three libraries described in README.md before compiling.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError) as error:
        sys.exit(str(error))
