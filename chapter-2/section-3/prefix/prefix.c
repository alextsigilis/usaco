/*
ID: alextsi2
TASK: prefix
LANG: C
*/
#include <stdio.h>
#include <stdbool.h>

#define MAX_NUM_RPIM 200
#define MAX_PRIM_LEN 10
#define MAX_SEQ_LEN 200000

bool isvalid(char c)
{
  return (65 <= c) && (c <= 90);
}

size_t primitives_fsm(FILE* f,
		      char prims[MAX_NUM_RPIM][MAX_PRIM_LEN + 1],
		      size_t primlen[MAX_NUM_RPIM])
{
  // INIT
  size_t n = 0, i = 0;
  char c = fgetc(f);
  
 PRIM:
  i = 0;
  do {
    prims[n][i++] = c;
  } while ( isvalid(c = fgetc(f)) );
  primlen[n++] = i;
  switch (c) {
  case '.':  goto FIN;
  case ' ':  goto SPC;
  case '\n': goto SPC;
  default:   return 0;
  }

 SPC:
  do {
    c = fgetc(f);
  } while ((c == ' ') || (c == '\n'));
  if (c == '.') goto FIN;
  goto PRIM;

 FIN:
  fgetc(f); // The is a '\n' next to '.'
  return n;
}

size_t read_seq(FILE* f,
		char seq[MAX_SEQ_LEN + 1])
{
  size_t l = 0;
  int r;
  char c;
  while ((r = fgetc(f)) != EOF) {
    c = (char) r;
    if (isvalid(c)) seq[l++] = c;
  }
  return l;
}

bool fits(char* seq,
	  char* prim,
	  size_t seqlen,
	  size_t primlen)
{
  if (seqlen < primlen) return false;
  for (size_t i=0; i<primlen; i++)
    if (seq[i] != prim[i]) return false;
  return true;
}

size_t solution(char seq[MAX_SEQ_LEN + 1],
                size_t seqlen,
                char prims[MAX_NUM_RPIM][MAX_PRIM_LEN + 1],
                size_t primlen[MAX_NUM_RPIM],
                size_t nprim)
{
    size_t dp[MAX_SEQ_LEN + 1] = {0};

    /* dp[pos] is the maximum matchable length starting at seq[pos].
       The empty suffix has length zero. */
    for (size_t pos = seqlen; pos-- > 0; ) {
        size_t remaining = seqlen - pos;

        for (size_t i = 0; i < nprim; ++i) {
            size_t len = primlen[i];

            if (len == 0 || len > remaining)
                continue;

            if (fits(seq + pos, prims[i], remaining, len)) {
                size_t candidate = len + dp[pos + len];
                if (candidate > dp[pos])
                    dp[pos] = candidate;
            }
        }
    }

    return dp[0];
}

int main()
{
  /* Allocate memory */
  size_t
    nprims, seqlen, primlen[MAX_NUM_RPIM] = {0},
    sol;
  char
    seq[MAX_SEQ_LEN + 1] = {'\0'},
    primitives[MAX_NUM_RPIM][MAX_PRIM_LEN + 1] = {'\0'};
  FILE
    *fin = fopen("prefix.in", "r"),
    *fout = fopen("prefix.out", "w");
  // Read input
  nprims = primitives_fsm(fin, primitives, primlen);
  seqlen = read_seq(fin, seq);
  fclose(fin);
  // compute solution
  sol = solution(seq,
		 seqlen,
		 primitives,
		 primlen,
		 nprims);
  // Write output
  fprintf(fout, "%zu\n", sol);
  fclose(fout);
  return 0;
}
 
