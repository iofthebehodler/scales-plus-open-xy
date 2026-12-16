#!/usr/bin/env python3
from pathlib import Path
import json, math
from xml.sax.saxutils import escape
root=Path(__file__).parent
out=['<g id="scalesplus_panel">','<rect x="0" y="0" width="480" height="220" fill="#000000"/>']
def path(id,d,color):return f'<path id="{id}" d="{d}" fill="{color}" stroke="{color}" stroke-width="0.1"/>'
def text(id,x,y,caption,size,color):return f'<text id="{id}" transform="matrix(1 0 0 1 {x} {y})" fill="{color}" font-family="UniversNextPro-Light" font-size="{size}">{escape(caption)}</text>'
for i,d in enumerate(json.loads((root/'key_geometry.json').read_text())):out.append(path(f'scalesplus_node_{i}',d,'#404040'))
for i,x in enumerate([16,31,46,464,449,434]):
 d='M'+'L'.join(f'{x+5*math.cos(j*math.pi/8):.3f},{192+5*math.sin(j*math.pi/8):.3f}' for j in range(16))+'z';out.append(path(f'scalesplus_node_{24+i}',d,'#000000'))
# Immutable line outlines, origin at the top-left. Each key owns its nodes.
# Use simple explicit M/L/C commands supported by the native SVG parser.
letters=[
 'M7,1 C5,-1 0,0 0,6 C0,12 5,13 7,11', # C
 'M0,0 L0,12 L3,12 C9,12 9,0 3,0 L0,0', # D
 'M7,0 L0,0 L0,12 L7,12 M0,6 L6,6', # E
 'M7,0 L0,0 L0,12 M0,6 L6,6', # F
 'M7,1 C5,-1 0,0 0,6 C0,12 5,13 7,10 L7,7 L4,7', # G
 'M0,12 L4,0 L8,12 M1.5,8 L6.5,8', # A
 'M0,0 L0,12 L4,12 C9,12 9,6 4,6 L0,6 M4,6 C9,6 9,0 4,0 L0,0', # B
 'M0,0 L0,12 M0,6 C6,2 8,12 3,12 L0,12' # b
]
for i in range(24):
 for j,d in enumerate(letters):
  out.append(f'<path id="scalesplus_node_{30+i*8+j}" d="{d}" transform="matrix(1 0 0 1 640 320)" fill="none" stroke="#B0B0B0" stroke-width="1.5"/>')
for i in range(7):
 x=240+8*(i-3)
 d='M'+'L'.join(f'{x+4*math.cos(j*math.pi/8):.3f},{205+4*math.sin(j*math.pi/8):.3f}' for j in range(16))+'z'
 out.append(path(f'scalesplus_node_{222+i}',d,'#000000'))
# Dim / half-dim symbols rendered as native vector outlines.
ring='M'+'L'.join(f'{4*math.cos(j*math.pi/8):.3f},{4*math.sin(j*math.pi/8):.3f}' for j in range(16))+'z'
for i,d in [(229,ring),(230,'M-5,5L5,-5')]:
 out.append(f'<path id="scalesplus_node_{i}" d="{d}" transform="matrix(1 0 0 1 640 320)" fill="none" stroke="#F2F2F2" stroke-width="1.5"/>')
for i in range(4):out.append(text(f'scalesplus_text_{i}',30+120*i,43,'-',23,'#F2F2F2'))
for i in range(4):out.append(text(f'scalesplus_text_{4+i}',40+120*i,18,'-',13,'#D0D0D0'))
out.append(text('scalesplus_text_8',0,0,'-',23,'#F2F2F2'))
out.append(text('scalesplus_text_9',396,210,'-',16,'#909090'))
for i,c in enumerate(['#404040','#909090','#C0C0C0','#72A9D6']):out.append(path(f'scalesplus_palette_{i}','M630,310L631,310L631,311L630,311z',c))
for i,c in enumerate(['#101010','#B0B0B0','#B8B8B8','#505050'],4):
 out.append(f'<path id="scalesplus_palette_{i}" d="M630,310 L631,310 L631,311 L630,311 Z" fill="{c}" stroke="{c}" stroke-width="1.5"/>')
out.append('</g>');(root/'panel.svg.fragment').write_text('\n'.join(out)+'\n')
