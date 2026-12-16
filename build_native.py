#!/usr/bin/env python3
"""Build a normal Windows PE with MinGW-w64 (no handcrafted PE loader)."""
import pathlib, struct, subprocess, sys, re
from build import png_icon
root = pathlib.Path(__file__).resolve().parent
def run(*args):
    subprocess.run(args, cwd=root, check=True)
out = pathlib.Path(sys.argv[1] if len(sys.argv) > 1 else "ZeusRecorder.exe")
if not out.is_absolute(): out = root / out
build = root / "build"
build.mkdir(exist_ok=True)
sizes = (32,48,64,128)
images = [png_icon(n) for n in sizes]
ico = bytearray(struct.pack("<HHH",0,1,len(images)))
offset = 6 + 16 * len(images)
for n, image in zip(sizes,images):
    ico.extend(struct.pack("<BBBBHHII",n,n,0,0,1,32,len(image),offset))
    offset += len(image)
for image in images: ico.extend(image)
(build / "zeus.ico").write_bytes(ico)
version = re.search(r'#define VERSION W\("([0-9.]+)"\)',(root / "recorder.c").read_text()).group(1)
manifest=b'<?xml version="1.0" encoding="UTF-8" standalone="yes"?><assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0"><assemblyIdentity version="1.0.0.0" processorArchitecture="amd64" name="ZeusRecorder" type="win32"/><description>ZeusRecorder</description><dependency><dependentAssembly><assemblyIdentity type="win32" name="Microsoft.Windows.Common-Controls" version="6.0.0.0" processorArchitecture="*" publicKeyToken="6595b64144ccf1df" language="*"/></dependentAssembly></dependency><trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges><requestedExecutionLevel level="asInvoker" uiAccess="false"/></requestedPrivileges></security></trustInfo><compatibility xmlns="urn:schemas-microsoft-com:compatibility.v1"><application><supportedOS Id="{8e0f7a12-bfb3-4fe8-b9a5-48fd50a15a9a}"/></application></compatibility></assembly>'
(build / "zeus.manifest").write_bytes(manifest.replace(b'1.0.0.0',(version+".0").encode()))
(build / "zeus.rc").write_text('1 ICON "build/zeus.ico"\n1 24 "build/zeus.manifest"\n', encoding="ascii")
run("x86_64-w64-mingw32-windres","build/zeus.rc","-O","coff","-o","build/zeus-res.o")
run("x86_64-w64-mingw32-gcc","-O2","-fno-builtin","-mwindows","-static","-static-libgcc",
    "-Wall","-Wextra","-Wno-unused-parameter","-Wno-misleading-indentation","-Wno-cast-function-type",
    "-Wl,--dynamicbase,--nxcompat","-s","recorder.c","build/zeus-res.o","-o",str(out))
print(out.name, out.stat().st_size, "bytes")
