"""Generate periodic test values for the visual renderer. No audio input or output."""
from pathlib import Path
from math import exp, sin, tau
from struct import Struct

out = Path('score')
out.mkdir(exist_ok=True)
def write(name, count, width, row):
    fmt = Struct('<' + str(width) + 'f')
    with (out / name).open('wb') as fp:
        for i in range(count):
            fp.write(fmt.pack(*row(i)))

def dynamics(i):
    a = exp(-(i % 30) / 7)
    return (a, .4, .2, a, a, .2, .2, .45)

def trace(i):
    return [.35 * sin(tau * (j / 24 + i / 60)) for j in range(49)]

write('dynamics.bin', 14281, 8, dynamics)
write('handset-full.bin', 14281, 49, trace)
write('handset.bin', 6205, 49, trace)
write('phrase.bin', 4096, 10, lambda i: [-.2, .2] + [.2 + .1*sin(i/20)] * 8)
