/* { dg-do compile { target { rv64 } } } */
/* { dg-skip-if "" { *-*-* } { "-O0" "-O1" "-O3" "-Og" "-Os" "-Oz" "-flto" } } */
/* { dg-options "-O2 -fno-tree-vectorize -fmem-ref-realize-cost -march=rv64gc_zba -mabi=lp64d" } */

int
f (int *p, long n)
{
  int sum = 0;
  for (long i = 0; i < n; ++i)
    sum += p[i];
  return sum;
}

/* { dg-final { scan-assembler {\msh2add\M} } } */
/* { dg-final { scan-assembler-not {\mslli\M} } } */
/* { dg-final { scan-assembler-not {\mmul\M} } } */
