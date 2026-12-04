"""Rebuild two illustrated tours from the production Print Player renderer."""
from pathlib import Path
import subprocess, tempfile
from PIL import Image, ImageDraw, ImageFont
root=Path(__file__).resolve().parents[1]
def font(size,bold=False):
    for name in (('DejaVuSans-Bold.ttf' if bold else 'DejaVuSans.ttf'),'/System/Library/Fonts/Supplemental/Arial.ttf'):
        try: return ImageFont.truetype(name,size)
        except OSError: pass
    return ImageFont.load_default(size=size)
def frame(program, mode, shift, cursor, title, caption):
    rgb=subprocess.check_output([program,str(mode),str(shift),str(cursor)])
    panel=Image.frombytes('RGB',(480,220),rgb).resize((960,440),Image.Resampling.NEAREST)
    im=Image.new('RGB',(1024,630),'#e9e7df');draw=ImageDraw.Draw(im)
    draw.text((32,17),'PRINT PLAYER   /   OP-XY',font=font(18,True),fill='#34332f')
    draw.text((32,47),title,font=font(34,True),fill='#151513')
    im.paste(panel,(32,108))
    draw.text((32,567),caption,font=font(23),fill='#242522')
    return im
def gif(name,frames,times):
    frames[0].save(root/'docs'/name,save_all=True,append_images=frames[1:],duration=times,
                   loop=0,disposal=2,optimize=False)
with tempfile.TemporaryDirectory() as td:
    exe=Path(td)/'panel'
    subprocess.run(['c++','-std=c++11','-O2',root/'tools/render_panel.cpp','-o',exe],check=True)
    views=[(0,0,'Choose the tracks','K1 or M1 cycles through Current, All and Selected.'),
           (1,0,'All eight tracks','All includes every instrument destination in the frozen take.'),
           (2,0,'Select just T3 and T4','In Selected, press the numbered track keys to include them.'),
           (3,3,'Set the capture length','M2 opens Settings. K2 chooses the length of one global pass.'),
           (3,4,'Capture two bars','M4 returns to the take. The new capture length applies to future passes.')]
    gif('print-player-controls.gif',[frame(exe,m,s,-1,t,c) for m,s,t,c in views],[1900]*len(views))
    parts=[(0,-1,'The captured groove','T4 answers T3 seventeen ticks later. The first onset is seven ticks late.',2400),
           (1,-1,'Snap the first onset','One K2 detent shifts both tracks back seven ticks. Their spacing stays intact.',2400),
           (2,-1,'Move it one sixteenth','The next detent moves the phrase forward by 24 ticks.',2100),
           (3,-1,'Wrap the last notes','Turn K2 again. The last T4 hit wraps to the left edge of the take.',2200)]
    parts.extend((3,c,'Audition the shifted take','M3 auditions the selection. M4 prints the timing shown here.',125) for c in range(0,384,12))
    parts.append((0,-1,'Restore the capture','Click K2 to return to RAW timing.',2000))
    gif('print-player-shift.gif',[frame(exe,2,s,k,t,c) for s,k,t,c,d in parts],[d for s,k,t,c,d in parts])
