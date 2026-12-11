/*
ID: alextsi2
TASK: subset
LANG: C
*/
#include <stdio.h>

#define MAX_N 39
#define MAX_SUM 390

int N = 0;
int CACHE[MAX_N + 1][MAX_SUM + 1] = {-1};

int count(int x, int sum)
{
  if (sum == 0)             return 1;
  if ((x > N) || (sum < 0)) return 0;
  if (CACHE[x][sum] != -1)  return CACHE[x][sum];

  int c = 0;
  for (int y = x + 1; y <= N; y += 1) {
    c += count(y, sum - y);
  }

  CACHE[x][sum] = c;
  return c;
}	

int main()
{
  FILE* fin = fopen("subset.in", "r");
  FILE* fout = fopen("subset.out","w");

  fscanf(fin, "%d", &N);
  fclose(fin);

  int sum = N * (N + 1) / 2;

  for (int x = 1; x <= N; x += 1)
    for (int s = 0; s <= MAX_SUM; s += 1)
      CACHE[x][s] = -1;
  
  if (sum % 2 != 0) {
    fprintf(fout, "%d\n", 0);
    return 0;
  }

  fprintf(fout, "%d\n", count(1, sum / 2));
  fclose(fout);

  return 0;
}
