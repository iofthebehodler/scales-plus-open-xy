#!/usr/bin/env python3
"""Generate retained OP-XY artwork; no native code or bitmap assets required."""
from pathlib import Path
from xml.sax.saxutils import escape
out=['<g id="scalesplus_panel">','<rect x="0" y="0" width="480" height="220" fill="#000000"/>']
def text(id,x,y,caption,size,colour):
    return f'<text id="{id}" transform="matrix(1 0 0 1 {x} {y})" fill="{colour}" font-family="UniversNextPro-Light" font-size="{size}">{escape(caption)}</text>'
def path(id,x,y,w,h,fill,stroke='#101010'):
    return f'<path id="{id}" d="M{x},{y} L{x+w},{y} L{x+w},{y+h} L{x},{y+h} Z" fill="{fill}" stroke="{stroke}" stroke-width="1"/>'
keys=[]; whites=0
for k in range(24):
    black=(53+k)%12 in (1,3,6,8,10)
    x=16+32*whites-(13 if black else 0)
    if not black: whites+=1
    keys.append((k,black,x))
for k,b,x in sorted(keys,key=lambda a:a[1]):
    out.append(path(f'scalesplus_node_{k}',x,82,26 if b else 30,53 if b else 104,'#808080'))
for k,b,x in keys:
    out.append(text(f'scalesplus_text_{k}',x+6,125 if b else 176,'C',13,'#101010'))
for label,x in [('MODE',263),('/',305),('FIT',317)]:
    out.append(text('scalesplus_dim_'+('slash' if label=='/' else label.lower()),x,18,label,13,'#555555'))
out.append(path('scalesplus_node_24',245,0,110,24,'#000000','#000000'))
for i in range(4):
    out.append(text(f'scalesplus_text_{24+i}',30+120*i,43,'-',23,'#F2F2F2'))
for i in range(4):
    out.append(text(f'scalesplus_text_{28+i}',40+120*i,18,'-',13,'#D0D0D0'))
for i,c in enumerate(['#181818','#515255','#AAAAAA','#5890BC','#5A9878','#27292B']):
    out.append(path(f'scalesplus_palette_{i}',630,310,1,1,c))
out.append('</g>')
Path(__file__).with_name('panel.svg.fragment').write_text('\n'.join(out)+'\n')
