"""Build and independently verify the public package in a fresh private folder."""
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile

root=Path(__file__).resolve().parents[1]
manifest=json.loads((root/'extension-bundle.json').read_text())
choice=subprocess.run(['osascript','-e','POSIX path of (choose file with prompt "Choose your stock OP-XY OS 1.2.1 os.ldr")'],
                      text=True,capture_output=True)
if choice.returncode:
    sys.exit('Build cancelled.')
stock=Path(choice.stdout.rstrip('\n'))
if hashlib.sha256(stock.read_bytes()).hexdigest()!='60358afdaa9b58ed40411602f6d5d4e1e3e02553ff2da7e25038e71dd002b52f':
    sys.exit('Select the original stock OS 1.2.1 image.')
private=Path.home()/'Library/Application Support/OPXY-SDK/private/Print-Player'
private.mkdir(parents=True,exist_ok=True)
run=Path(tempfile.mkdtemp(prefix='public-0.1.0-',dir=private))
print('Build folder:',run,flush=True)
sdk=run/'open-xy'
subprocess.run(['git','clone','--no-checkout','https://github.com/etcetc000/open-xy.git',sdk],check=True)
subprocess.run(['git','-C',sdk,'checkout','--detach',manifest['sdkCommit']],check=True)
for tool in ('prepare_sdk.py','check.py'):
    subprocess.run([sys.executable,root/'tools'/tool,sdk],check=True)
args=[sys.executable,sdk/'sdk.py']
# The SDK checks each binutils and compiler file against its host profile.
pins=json.loads((sdk/'profiles/toolchains.json').read_text())['hosts']['darwin-arm64']
hashes=dict(pins['compiler'])
hashes.update({'bin/bfin-elf-'+tool:digest for tool,digest in pins['tools'].items()})
key=hashlib.sha256(json.dumps(hashes,sort_keys=True).encode()).hexdigest()
cache=Path.home()/'Documents/TE_Builder/XY/Runtime/Blackfin'/key
tools=[]
if (cache/'bin/bfin-elf-g++').is_file():
    tools=['--toolchain',cache/'bin','--compiler',cache]
else:
    subprocess.run(args+['toolchain','fetch'],cwd=sdk,check=True)
out=run/'package'
subprocess.run(args+['build','--stock-os',stock,'--out',out,'--profiling','off','--extension',root/manifest['extension'],*tools],
               cwd=sdk,check=True)
record=json.loads((out/'verification.json').read_text())
report=json.loads((out/'analysis/compile-report.json').read_text())
if not record['fresh_source_rebuild_matches'] or 'print_player' not in report['services']:
    sys.exit('The package did not verify as Print Player.')
print('Verified public build:',out,flush=True)
subprocess.run(['open','-R',out/'candidate/os.ldr'],check=False)
