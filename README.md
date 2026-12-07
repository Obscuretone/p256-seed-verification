# P-256 seed verification

Unix timestamp `871696354` (1997-08-16 01:52:34 UTC) and candidate 1842 reproduce the 20-byte P-256 (`secp256r1`) seed printed in SEC 2 §2.7.2. Anthropic published the derivation, and Filippo Valsorda independently reproduced it in Go. [Anthropic’s research](https://www.anthropic.com/research/ecdsa-curve-origins) · [Valsorda’s Go reproduction](https://words.filippo.io/seeds-solved/) · [SEC 2 v1.0](https://www.secg.org/SEC2-Ver-1.0.pdf#page=22)

## Run it

Use a C compiler and a Unix-like system with `srand48()` and `lrand48()`, such as macOS or Linux. The verifier uses the system C library and runs offline.

```sh
cc -std=c99 -Wall -Wextra -Werror verify.c -o verify
./verify
```

```text
Candidate 1841     e5df50dd797f1c951c06f58ff57146b4d91f9517
Candidate 1842     c49d360886e704936a6678e1139d26b7819f7e90
SEC 2 seed         c49d360886e704936a6678e1139d26b7819f7e90
PASS: candidate 1842 matches, candidate 1841 differs
```

Each `lrand48()` call supplies one byte, taken by shifting the return value right by 23 bits. The first 20 bytes form candidate 1, and each subsequent group of 20 forms the next candidate. The program exits with a failure status if candidate 1842 differs from SEC 2 or candidate 1841 unexpectedly matches it.

The timestamp and candidate number come from the published research. The check is limited to reproducing the public seed from those inputs.
