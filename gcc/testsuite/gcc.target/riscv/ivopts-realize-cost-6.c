/* { dg-do compile { target { rv64 } } } */
/* { dg-skip-if "" { *-*-* } { "-O0" "-O1" "-O3" "-Og" "-Os" "-Oz" "-flto" } } */
/* { dg-options "-O2 -fno-tree-vectorize -fmem-ref-realize-cost -march=rv64gc -mabi=lp64d" } */

int global_arr[8192];

int
f (long n)
{
  int sum = 0;
  for (long i = 0; i < n; ++i)
    sum += global_arr[i];
  return sum;
}

/* { dg-final { scan-assembler {global_arr} } } */
/* { dg-final { scan-assembler {\mlw\t[a-x0-9]+,0\([a-x0-9]+\)} } } */
/* { dg-final { scan-assembler {\maddi\t[a-x0-9]+,[a-x0-9]+,4\M} } } */
