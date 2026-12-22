#!/usr/bin/env python3

from z3 import *

# Unknown integer variables
x0 = Int('x0')
x1 = Int('x1')
x2 = Int('x2')
x3 = Int('x3')

s = Solver()

# Equations
s.add(2*x0 + 2*x1 == 6)
s.add(x1 + x2 == 5)
s.add(x2 + x3 == 7)
s.add(x0 + x3 == 5)

if s.check() == sat:
    m = s.model()

    print("Solution:")
    print("x0 =", m[x0])
    print("x1 =", m[x1])
    print("x2 =", m[x2])
    print("x3 =", m[x3])
else:
    print("No solution")
