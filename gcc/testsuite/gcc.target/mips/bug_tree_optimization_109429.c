/* { dg-do compile} */
/* { dg-skip-if "" { *-*-* }  { "*" } { "-O2" } } */
/* { dg-options "-march=mips64r6 -mabi=64" } */

static void daxpy (float *vector1, float *vector2, int n, float fp_const)
{
       for (int i = 0; i < n; ++i)
               vector1[i] += fp_const * vector2[i];
}

void dgefa (float *vector, int m, int n, int l)
{
       for (int i = 0; i < n - 1; ++i)
       {
               for (int j = i + 1; j < n; ++j)
               {
                       float t = vector[m * j + l];
                       daxpy (&vector[m * i + i + 1],
                               &vector[m * j + i + 1], n - (i + 1), t);
               }
       }
}

/* { dg-final { scan-assembler-not "\\.L6:\\n\tdaddu\t\\\$3,\\\$9,\\\$2\\n\tlwc1\t\\\$f0,0\\\(\\\$2\\\)\\n\tdaddu\t\\\$3,\\\$3,\\\$8\\n\t\tdaddiu\t\\\$2,\\\$2,4\\n\tlwc1\t\\\$f1,0\\\(\\\$3\\\)" } } */
/* { dg-final { scan-assembler "\\.L6:\\n\\tlwc1\t\\\$f1,0\\\(\\\$7\\\)\\n\tdaddiu\t\\\$2,\\\$2,4\\n\tlwc1\t\\\$f0,-4\\\(\\\$2\\\)" } } */