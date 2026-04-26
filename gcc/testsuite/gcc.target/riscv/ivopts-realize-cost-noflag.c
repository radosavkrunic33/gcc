/* { dg-do compile { target { rv64 } } } */
/* { dg-skip-if "" { *-*-* } { "-O0" "-O1" "-O3" "-Og" "-Os" "-Oz" "-flto" } } */
/* { dg-options "-O2 -fno-tree-vectorize -fdump-tree-ivopts-details -march=rv64gc -mabi=lp64d" } */

void
f (int *p, long n)
{
  for (long i = 0; i < n; ++i)
    p[i * 7] = (int) i;
}

/* The corresponding -fmem-ref-realize-cost test has cand_group_cost: 25.  */
/* { dg-final { scan-tree-dump {cand_group_cost: 17} "ivopts" } } */
