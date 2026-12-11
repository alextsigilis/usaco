/*
ID: alextsi2
LANG: C
TASK: runround
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_LEN 41

void normalize(char* digits, size_t len)
{
  for (size_t i=0; i<len; i++) digits[i] = digits[i] - '0';
}

bool runround(unsigned long num)
{
  unsigned int seen[10] = {0};
  char digits[MAX_LEN] = {'\0'};
  size_t d = 0, len = 0;
  
  snprintf(digits, MAX_LEN, "%ld", num);
  len = strnlen(digits, MAX_LEN);
  normalize(digits, len);
  for (size_t i=0; i<len; ++i) {
    d = (d + digits[d]) % len;
    seen[digits[d]] += 1;
  }
  if (seen[0] != 0) return false;
  for (size_t k=0; k<len; k++)
    if (seen[digits[k]] != 1) return false;
  return true;
}

int main ()
{
    FILE *fin = fopen("runround.in", "r");
    FILE *fout = fopen("runround.out", "w");
    unsigned long int num = 0;
    fscanf(fin, "%ld", &num);
    while(true) {
      num++;
      if (runround(num)) break;
    }
    fprintf(fout, "%ld\n", num);
    fclose(fin);
    fclose(fout);
    return 0;
}
