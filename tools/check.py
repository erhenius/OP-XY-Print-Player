"""Run the Print Player host tests against a prepared SDK checkout."""
import argparse, hashlib, json, os, subprocess, sys, tempfile
from pathlib import Path
root=Path(__file__).resolve().parents[1]
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument("sdk",type=Path)
sdk=parser.parse_args().sdk.resolve()
platform=sdk/'sdk/platform/opxy-1.2.1'
manifest=json.loads((root/'extension-bundle.json').read_text())
for item in manifest['patches']:
    if hashlib.sha256((root/item['path']).read_bytes()).hexdigest()!=item['sha256']:
        sys.exit("Patch checksum mismatch: "+item['path'])
for source in (root/'native').iterdir():
    if source.read_bytes()!=(platform/source.name).read_bytes():
        sys.exit('SDK differs from the release source: '+source.name)
if (root/'extension/print_player/pp_engine.hpp').read_bytes()!=(root/'native/pp_engine.hpp').read_bytes():
    sys.exit('Catalog engine header differs')
extension=root/manifest['extension']
subprocess.run([sys.executable,sdk/'sdk.py','test','--extension',extension],check=True)
with tempfile.TemporaryDirectory() as td:
    for source in ('check','device'):
        executable=Path(td)/source
        subprocess.run([os.environ.get('CXX','c++'),'-std=c++11','-Wall','-Werror',
                        '-I'+str(root/'tests/fake'),'-I'+str(root/'native'),'-I'+str(sdk/'sdk/include'),
                        '-I'+str(platform),root/'tests'/(source+'.cpp'),'-o',executable],check=True)
        subprocess.run([executable],check=True)
    sys.path.insert(0,str(sdk))
    from tooling import native,print_player_units
    profile,machines,_=native.configuration([{'extension':str(extension)}])
    planned={step for _,_,step in native.plan(machines,profile)}
    services=native.active_services(profile,native.service_users(machines))
    if not {'pp_device','pp_turn','pp_stock_bank','pp_delivery','extension_stock'}<=planned or 'print_player' not in services:
        sys.exit('Standalone build did not select Print Player')
    generated = [print_player_units.source(platform, Path(td), unit)
                 for unit in ('extension_stock', 'drum_controls_stock', 'players')]
    native_units = [platform / (name + '.cpp') for name in ('pp_device', 'pp_delivery', 'pp_stock_bank')]
    subprocess.run([os.environ.get('CXX', 'c++'), '-std=c++11', '-fsyntax-only',
                    '-D__builtin_bfin_ssync()=((void)0)', '-I' + str(sdk / 'sdk/include'),
                    '-I' + str(platform), *generated, *native_units], check=True)
print('PASS: capture, writer, undo, audition, shifted notes, UI routing and SDK service selection')
