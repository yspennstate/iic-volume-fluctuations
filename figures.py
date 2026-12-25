"""Summaries of the sim.c output for Figures (pgfplots data written as LaTeX)."""
import glob, numpy as np
Z = np.vstack([np.loadtxt(f) for f in sorted(glob.glob('z?.txt'))])
r = np.arange(1, Z.shape[1] + 1)
Y = Z / r**2
n = len(Z)
ts = np.arange(0.0, 3.01, 0.05)
def coords(x, y):
    return ' '.join('(%.4g,%.4g)' % (a, b) for a, b in zip(x, y))
out = []
for rr in (25, 50, 100):
    tail = np.array([(Y[:, rr-1] >= t).mean() for t in ts])
    k = tail*n >= 10
    out.append('\\newcommand{\\tail%s}{%s}' % ({25:'A',50:'B',100:'C'}[rr], coords(ts[k], tail[k])))
    print(rr, 'mean', Y[:, rr-1].mean(), 'q50', np.median(Y[:, rr-1]), 'q99', np.quantile(Y[:, rr-1], .99), 'max', Y[:, rr-1].max())
rs = r[4:]
for name, i in zip('ABCDE', (0, 1, 2, 3, 4)):
    out.append('\\newcommand{\\path%s}{%s}' % (name, coords(rs, Y[i, 4:])))
for name, q in (('Lo', .1), ('Med', .5), ('Hi', .9), ('Top', .999)):
    out.append('\\newcommand{\\quant%s}{%s}' % (name, coords(rs, np.quantile(Y[:, 4:], q, axis=0))))
out.append('\\newcommand{\\quantMax}{%s}' % coords(rs, Y[:, 4:].max(axis=0)))
open('fig_data.tex', 'w', newline='\n').write('\n'.join(out) + '\n')
print('samples', n, 'mean Z_r/r at 100', Z[:, -1].mean()/100)
