# acceleration-calculator
## Collaborators:
- Naomi Reyes  | S30D
- Andrea Bayos | S30B

## Results

| Y (rows) | Correctness | ASM avg time (µs) | C avg time (µs) |
|---|---|---|---|
| 10 | PASSED (0 mismatches out of 10) | 0.0455 | 0.0823 |
| 100 | PASSED (0 mismatches out of 100) | 0.3244 | 0.3385 |
| 1000 | PASSED (0 mismatches out of 1000) | 2.3601 | 4.1327 |
| 10000 | PASSED (0 mismatches out of 10000) | 30.7394 | 56.0380 |

*Average of 30 runs per size.*

## Performance Analysis

The assembly function was faster than the C version at every input size.
At Y = 10, 1000, and 10000, assembly was about 1.8 times as fast as C.
At Y = 10000, assembly took about 45% less time (30.74 µs vs. 56.04 µs).
At Y = 100, the two were almost the same (0.32 µs vs. 0.34 µs). This is
likely because the run is so short that small timing noise has a bigger effect.

Assembly is faster because it uses only a few scalar SIMD instructions
(`mulss`, `subss`, `divss`, `cvtss2si`) and keeps all values in XMM
registers. The C version has extra overhead from the code the compiler
adds around each calculation.

Both versions grew in a roughly linear way. Each size is 10 times bigger
than the last, and the times grew by about 9 times per step on average.
This makes sense, since every row needs the same amount of work.

Correctness passed at all four sizes, with 0 mismatches across 11,110 rows,
so the assembly output matches the C output on every row.

## Correctness Check
### Y = 10
<img width="341" height="191" alt="output_y10" src="https://github.com/user-attachments/assets/46a567b2-93d4-4bf0-b351-9801e3a506db" />

### Y = 100
<img width="341" height="46" alt="output_y100" src="https://github.com/user-attachments/assets/7803def5-babc-4b1f-8b5e-f3b3e1baf729" />

### Y = 1000
<img width="341" height="46" alt="output_y1000" src="https://github.com/user-attachments/assets/3c08f980-96f5-4444-852e-8d9a7b8814bd" />

### Y = 10000
<img width="341" height="46" alt="output_y10000" src="https://github.com/user-attachments/assets/bf86db30-06a1-407e-89db-3c9ece9acdcd" />

## Video Link
[Demo Video](https://youtu.be/ANibG5oaC-k?si=WKLn8GulHx2HBkAC)
