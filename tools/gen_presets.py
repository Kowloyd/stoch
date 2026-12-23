#!/usr/bin/env python3
"""Generate 420 factory-preset variations from the 80 calibrated base presets.
Static validation only (IDs, types, ranges) against PARAMETER_REFERENCE.md - no compilation."""
import re, sys
from collections import OrderedDict
import os
REPO = os.path.dirname (os.path.dirname (os.path.abspath (__file__)))

# ---- parameter table from the generated reference -----------------------------------
P = {}
for line in open(f'{REPO}/PARAMETER_REFERENCE.md', encoding='utf-8'):
    m = re.match(r'^\| `([^`]+)` \| [^|]* \| (\w+) \| ([^|]*) \| ([^|]*) \|', line)
    if not m: continue
    pid, typ, rng, dflt = m.group(1), m.group(2), m.group(3).strip(), m.group(4).strip()
    if typ == 'choice':
        ch = [c.strip() for c in rng.strip('[]').split(',')]
        P[pid] = dict(t='choice', n=len(ch), d=ch.index(dflt) if dflt in ch else 0)
    elif typ == 'bool':
        P[pid] = dict(t='bool', d=1.0 if dflt == 'on' else 0.0)
    else:
        mm = re.match(r'([-\d.e]+) … ([-\d.e]+)', rng)
        P[pid] = dict(t=typ, lo=float(mm.group(1)), hi=float(mm.group(2)), d=float(dflt))
print('params', len(P))

# ---- base presets ------------------------------------------------------------------------
src = open(f'{REPO}/Source/plugin/FactoryPresets.cpp', encoding='utf-8').read()
if 'set 4: 420 curated variations' in src:
    sys.exit ('Variations already generated (remove the "set 4" block first to regenerate).')
bases = []
for m in re.finditer(r'\{ "([^"]+)", "([^"]+)", \{(.*?)\} \} \},', src, re.S):
    vals = OrderedDict()
    for e in re.finditer(r'\{ "([^"]+)", ([^}]+?)\s*\}', m.group(3)):
        vals[e.group(1)] = e.group(2).strip()
    bases.append((m.group(1), m.group(2), vals))
print('bases', len(bases))
names = {b[0] for b in bases}

def num(v):
    v = v.strip()
    if v.startswith('(float)'): return None
    return float(v.rstrip('f'))

class V:
    def __init__(s, vals): s.v = OrderedDict(vals)
    def get(s, k):
        if k in s.v:
            x = num(s.v[k]);  return x if x is not None else P[k]['d']
        return P[k]['d']
    def set(s, k, x):
        p = P[k]
        if p['t'] in ('choice', 'bool', 'int'): x = int(round(x))
        if p['t'] == 'choice': x = max(0, min(p['n'] - 1, x))
        elif p['t'] == 'bool': x = 1 if x else 0
        else: x = max(p['lo'], min(p['hi'], x))
        s.v[k] = (f'{x:g}' if isinstance(x, int) else (f'{x:.4g}f' if '.' in f'{x:.4g}' or 'e' in f'{x:.4g}' else f'{x:.4g}'))
    def setexpr(s, k, e): s.v[k] = e
    def on(s, k): return s.get(k) > 0.5
    def free_slot(s, pre):
        for i in range(1, 33):
            if not any(k.startswith(f'{pre}{i}_') for k in s.v): return i
        return None
    def free_lfo(s, pre, n):
        for i in range(1, n + 1):
            if not any(k.startswith(f'{pre}{i}_') for k in s.v): return i
        return None

synth_on = lambda x: x.on('s_on')
noise_on = lambda x: [e for e in range(1, 9) if x.on(f'n{e}_on')]

# ---- variation transforms (timbre / space / motion; level-neutral as far as possible) ----
def dark(x):
    if synth_on(x): x.set('s_cutoff', x.get('s_cutoff') * 0.55); x.set('s_res', x.get('s_res') + 0.05)
    if x.on('fa_on'): x.set('fa_cutoff', x.get('fa_cutoff') * 0.45)
    for e in noise_on(x): x.set(f'n{e}_color', x.get(f'n{e}_color') - 0.3)
    if x.on('c_on'): x.set('sp_tilt', x.get('sp_tilt') - 0.25); x.set('r_damping', x.get('r_damping') + 0.15)
    x.set('rv_highcut', x.get('rv_highcut') * 0.6)
    return True
def bright(x):
    if synth_on(x): x.set('s_cutoff', x.get('s_cutoff') * 1.7)
    if x.on('fa_on') and x.get('fa_type') == 0: x.set('fa_cutoff', x.get('fa_cutoff') * 1.6)
    for e in noise_on(x): x.set(f'n{e}_color', x.get(f'n{e}_color') + 0.3)
    if x.on('c_on'): x.set('sp_tilt', x.get('sp_tilt') + 0.25); x.set('r_damping', x.get('r_damping') - 0.15)
    x.set('rv_highcut', min(16000, x.get('rv_highcut') * 1.5))
    return True
def vast(x):
    x.set('rv_on', 1); x.set('rv_algo', 2 if x.get('rv_algo') < 2 else x.get('rv_algo'))
    x.set('rv_decay', max(6, x.get('rv_decay') * 2.0)); x.set('rv_mix', x.get('rv_mix') + 0.15)
    x.set('rv_predelay', 45); x.set('spa_width', 1.35)
    if not x.on('ch_on'): x.set('ch_on', 1); x.set('ch_mix', 0.25)
    return True
def drift(x):
    if synth_on(x):
        l = x.free_lfo('s_l', 6); sl = x.free_slot('sm')
        if not l or not sl: return False
        x.set(f's_l{l}_on', 1); x.set(f's_l{l}_rate', 0.11 + 0.05 * l); x.set(f's_l{l}_wave', 8)
        x.setexpr(f'sm{sl}_src', f'(float) SSrc::Lfo{l}'); x.setexpr(f'sm{sl}_dst', '(float) SDst::Cutoff'); x.set(f'sm{sl}_amt', 0.22)
        x.set('s_drift', x.get('s_drift') + 0.15)
    else:
        l = x.free_lfo('g_l', 4); sl = x.free_slot('gm')
        if not l or not sl: return False
        x.set(f'g_l{l}_on', 1); x.set(f'g_l{l}_rate', 0.07 + 0.03 * l); x.set(f'g_l{l}_wave', 8)
        x.setexpr(f'gm{sl}_src', f'(float) GSrc::GLfo{l}')
        if x.on('c_on'): x.setexpr(f'gm{sl}_dst', '(float) GDst::SpMorph' if x.get('c_mode') >= 1 else '(float) GDst::ResDecay'); x.set(f'gm{sl}_amt', 0.25)
        else:
            e = (noise_on(x) or [1])[0]; x.setexpr(f'gm{sl}_dst', f'(float) (GDst::NColor1 + {e - 1})'); x.set(f'gm{sl}_amt', 0.35)
        x.set('spa_move', max(x.get('spa_move'), 0.3))
    return True
def tape(x):
    x.set('sa_on', 1); x.set('sa_mode', 0); x.set('sa_drive', max(0.18, x.get('sa_drive'))); x.set('sa_tone', -0.25)
    x.set('dl_on', 1); x.set('dl_algo', 1); x.set('dl_wow', 0.35); x.set('dl_flutter', 0.25); x.set('dl_mix', max(0.18, x.get('dl_mix')))
    if synth_on(x): x.set('s_drift', x.get('s_drift') + 0.2)
    return True
def bloom(x):
    if synth_on(x):
        x.set('s_evolve', max(0.45, x.get('s_evolve'))); x.set('s_evolverate', 0.06)
        x.set('s_e1a', x.get('s_e1a') * 2.5 + 0.2); x.set('s_e1r', x.get('s_e1r') * 1.6 + 0.3)
    x.set('nenv_a', x.get('nenv_a') * 2.5 + 0.2); x.set('nenv_r', x.get('nenv_r') * 1.6 + 0.3)
    if x.on('c_on'): x.set('sp_blur', max(0.55, x.get('sp_blur'))); x.set('sp_random', x.get('sp_random') + 0.2)
    x.set('sx_on', 1); x.set('sx_blur', 0.7); x.set('sx_mix', 0.25)
    return True
def short(x):
    if synth_on(x):
        for e, k in (('1', 0.45), ('2', 0.5)):
            x.set(f's_e{e}d', x.get(f's_e{e}d') * k); x.set(f's_e{e}r', x.get(f's_e{e}r') * 0.4)
        x.set('s_e1s', x.get('s_e1s') * 0.5)
    x.set('nenv_d', x.get('nenv_d') * 0.5); x.set('nenv_r', x.get('nenv_r') * 0.4)
    x.set('dl_on', 1); x.set('dl_algo', 3); x.set('dl_mix', max(0.2, x.get('dl_mix')))
    return True
def shimmer(x):
    x.set('rv_on', 1); x.set('rv_algo', 4); x.set('rv_decay', max(7, x.get('rv_decay'))); x.set('rv_mix', x.get('rv_mix') + 0.1)
    x.set('rpe_on', 1); x.set('rpe_lc', 300)
    return True
def pulse(x):
    if x.on('pu_on') or x.on('sq_on') or x.on('ar_on'): return False
    x.set('pu_on', 1); x.set('pu_mode', 0); x.set('pu_wave', 5); x.set('pu_div', 4); x.set('pu_depth', 0.75); x.set('pu_gate', 0.55); x.set('pu_swing', 0.15)
    return True
def grain(x):
    x.set('gr_on', 1); x.set('gr_size', 140); x.set('gr_density', 25); x.set('gr_random', 0.55); x.set('gr_pitch', 12 if x.get('gr_pitch') == 0 else 0); x.set('gr_mix', 0.35)
    return True

T = [('Noir', dark), ('Lumen', bright), ('Vast', vast), ('Drift', drift), ('Tape', tape),
     ('Bloom', bloom), ('Short', short), ('Shimmer', shimmer), ('Pulse', pulse), ('Grain', grain)]
# per category: which transforms make musical sense (in order of preference)
pref = {
    'Bass': ['Noir', 'Lumen', 'Drift', 'Tape', 'Short', 'Pulse'],
    'Percussion': ['Noir', 'Lumen', 'Vast', 'Tape', 'Grain', 'Shimmer'],
    'Sequences': ['Noir', 'Lumen', 'Vast', 'Tape', 'Drift', 'Grain'],
}
default_pref = ['Noir', 'Lumen', 'Vast', 'Drift', 'Tape', 'Bloom', 'Shimmer', 'Short', 'Pulse', 'Grain']
fn = dict(T)

TARGET = 500
need = TARGET - len(bases)
out = []
round_ = 0
while len(out) < need:
    for (bn, cat, vals) in bases:
        order = pref.get(cat, default_pref)
        if round_ >= len(order): continue
        suffix = order[round_]
        nm = f'{bn} {suffix}'
        if nm in names: continue
        x = V(vals)
        if not fn[suffix](x): continue
        names.add(nm); out.append((nm, cat, x.v))
        if len(out) >= need: break
    round_ += 1
    if round_ > 12: break
print('generated', len(out))

# ---- static validation -------------------------------------------------------------
errs = 0
for nm, cat, v in out:
    for k, val in v.items():
        if k not in P: print('UNKNOWN', nm, k); errs += 1; continue
        x = num(val)
        if x is None: continue
        p = P[k]
        if p['t'] == 'choice' and not (0 <= x < p['n'] and x == int(x)): print('BAD CHOICE', nm, k, val); errs += 1
        if p['t'] in ('float', 'int') and not (p['lo'] - 1e-6 <= x <= p['hi'] + 1e-6): print('RANGE', nm, k, val); errs += 1
        if p['t'] == 'int' and x != int(x): print('INT', nm, k, val); errs += 1
    for k, val in v.items():
        if val.startswith('(float)') and not re.match(r'^\(float\) (\(GDst::NColor1 \+ \d\)|(SSrc|SDst|GSrc|GDst)::\w+)$', val): print('EXPR', nm, k, val); errs += 1
print('validation errors', errs)
if errs: sys.exit(1)

# ---- emit -----------------------------------------------------------------------------
lines = ['\n        // ---------------------------------------------------------------- set 4: 420 curated variations',
         '        // Generated by tools/gen_presets.py from the loudness-calibrated base presets (level kept),',
         '        // statically validated against PARAMETER_REFERENCE.md.']
for nm, cat, v in out:
    body = ', '.join(f'{{ "{k}", {val} }}' for k, val in v.items())
    lines.append(f'        {{ "{nm}", "{cat}", {{ {body} }} }},')
gen = '\n'.join(lines) + '\n'
marker = '    };\n    return presets;'
assert src.count(marker) == 1
src = src.replace(marker, gen + marker)
open(f'{REPO}/Source/plugin/FactoryPresets.cpp', 'w', encoding='utf-8').write(src)
from collections import Counter
print(Counter(c for _, c, _ in out))
