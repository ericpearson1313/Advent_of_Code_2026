from z3 import *

A = [Int(f"A_{i}") for i in range(13)]

s = Solver()
							# A[0] is out unknow
s.add( A[ 1] == If( A[0] < 460, A[0] + 48, A[0] ) 	) # acc = acc + 48 if acc < 460
s.add( A[ 2] == 1538 - A[1]  				) # acc = 1538 - acc
s.add( A[ 3] == If( A[2] > 1055, 2109 - A[2], A[2] )	) # acc = 2109 - acc if acc > 1055
s.add( A[ 4] == A[3] + 513				) # acc = acc + 513
s.add( A[ 5] == If( A[4] > 1554, A[4] - 8, A[4] )	) # acc = acc + -8 if acc > 1554
s.add( A[ 6] == 3937 - A[5]				) # acc = 3937 - acc
s.add( A[ 7] == If( A[6] > 2385, 4773 - A[6], A[6] )	) # acc = 4773 - acc if acc > 2385
s.add( A[ 8] == If( A[7] > 2380, A[7] + 1, A[7] )	) # acc = acc + 1 if acc > 2380
s.add( A[ 9] == If( A[8] < 2382, 4765 - A[8], A[8] )	) # acc = 4765 - acc if acc < 2382
s.add( A[10] == If( A[9] < 2384, A[9] - 1, A[9] )	) # acc = acc + -1 if acc < 2384
s.add( A[11] == If( A[10] < 2385, 4769 - A[10], A[10] )	) # acc = 4769 - acc if acc < 2385
s.add( A[12] == A[11] - 359				) # acc = acc + -359
s.add( A[12] == 2026 )

count = 0;
vals = []
while s.check() == sat:
    count = count + 1;
    m = s.model()
    a0 = m[A[0]]
    #a0 = m.eval(A[0], model_completion=True)
    vals.append(a0)
    s.add(A[0] != a0)

print("Count =", count )
print(vals)
