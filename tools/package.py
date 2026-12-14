"""Produce the public TE Builder source ZIP, or verify its exact contents."""
import argparse,hashlib
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED
root=Path(__file__).resolve().parents[1]
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--check', action='store_true')
args=parser.parse_args()
out=root/'release/Print-Player-0.1.1-SDK1.46.zip'
paths=sorted(p for p in root.rglob('*') if p.is_file()
             and not any(part.startswith('.') or part in ('__pycache__','release') for part in p.relative_to(root).parts)
             and p.suffix!='.pyc')
if args.check:
    with ZipFile(out) as z:
        if z.testzip() or z.namelist()!=[p.relative_to(root).as_posix() for p in paths]:
            raise SystemExit('Archive contents differ')
        for p in paths:
            if z.read(p.relative_to(root).as_posix())!=p.read_bytes():
                raise SystemExit('Archive source differs: '+str(p))
else:
    out.parent.mkdir(exist_ok=True)
    with ZipFile(out,'w') as z:
        for path in paths:
            entry=ZipInfo(path.relative_to(root).as_posix())
            entry.create_system=3
            entry.external_attr=(0o100755 if path.suffix=='.command' else 0o100644)<<16
            z.writestr(entry,path.read_bytes(),compress_type=ZIP_DEFLATED)
sums=out.with_suffix('.sha256')
line=hashlib.sha256(out.read_bytes()).hexdigest()+'  '+out.name+'\n'
if args.check:
    if sums.read_text()!=line: raise SystemExit('Release checksum differs')
else: sums.write_text(line)
print(out)
