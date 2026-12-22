#!/usr/bin/env python3

from z3 import *

# Coordinates for each point
x0_x, x0_y = Ints('x0_x x0_y')
x1_x, x1_y = Ints('x1_x x1_y')
x2_x, x2_y = Ints('x2_x x2_y')
x3_x, x3_y = Ints('x3_x x3_y')

s = Solver()

# Same equations, applied component-wise
s.add(2*x0_x + 2*x1_x == 6)
s.add(2*x0_y + 2*x1_y == 6)

s.add(x1_x + x2_x == 5)
s.add(x1_y + x2_y == 5)

s.add(x2_x + x3_x == 7)
s.add(x2_y + x3_y == 7)

s.add(x0_x + x3_x == 5)
s.add(x0_y + x3_y == 5)

if s.check() == sat:
    m = s.model()

    print("Solution:")
    print("x0 =", (m[x0_x], m[x0_y]))
    print("x1 =", (m[x1_x], m[x1_y]))
    print("x2 =", (m[x2_x], m[x2_y]))
    print("x3 =", (m[x3_x], m[x3_y]))
else:
    print("No solution")
