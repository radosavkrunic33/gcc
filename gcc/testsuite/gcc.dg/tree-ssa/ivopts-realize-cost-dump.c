/* { dg-do compile } */
/* { dg-options "-O2 -fno-tree-vectorize -fmem-ref-realize-cost -fdump-tree-ivopts-details" } */

void
f (int *p, long n)
{
  for (long i = 0; i < n; ++i)
    p[i] = (int) i;
}

/* { dg-final { scan-tree-dump "realize cost:" "ivopts" } } */
