/* { dg-do compile { target { rv64 } } } */
/* { dg-skip-if "" { *-*-* } { "-O0" "-O1" "-O3" "-Og" "-Os" "-Oz" "-flto" } } */
/* { dg-options "-O2 -fno-tree-vectorize -fmem-ref-realize-cost -march=rv64gc -mabi=lp64d" } */

struct s12 {
  int a, b, c;
};

void
f (struct s12 *p, long n)
{
  for (long i = 0; i < n; ++i)
    p[i].c = (int) i;
}

/* { dg-final { scan-assembler {\msw\t[a-x0-9]+,0\([a-x0-9]+\)} } } */
/* { dg-final { scan-assembler {\maddi\t[a-x0-9]+,[a-x0-9]+,12\M} } } */
/* { dg-final { scan-assembler-not {\mslli\M} } } */
/* { dg-final { scan-assembler-not {\mmul\M} } } */
