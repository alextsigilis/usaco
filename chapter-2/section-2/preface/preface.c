/*
ID: alextsi2
TASK: preface
LANG: C
*/
#include <stdio.h>
#include <assert.h>
#include <string.h>

#define MIN_NUM 1
#define MAX_NUM 3500
#define MAX_DIGITS 4
#define MAX_SIZE 100000

typedef struct
{
  char digits[MAX_SIZE];
  size_t cap;
} RN;

void initrn(RN* rn)
{
  rn->cap = 0;
  for(size_t i=0; i<MAX_SIZE; ++i)
  {
    rn->digits[i] = '\0';
  }
}

void push(RN* rn, const char d)
{
  assert(rn->cap < MAX_SIZE);
  rn->digits[rn->cap] = d;
  rn->cap++;
}


void push_dig(RN* rn, const char d, const char n0, const char n1, const char n2)
{
  switch(d) {
  case '1':
    push(rn, n0);
    break;
  case '2':
    push(rn, n0);
    push(rn, n0);
    break;
  case '3':
    push(rn, n0);
    push(rn, n0);
    push(rn, n0);
    break;
  case '4':
    push(rn, n0);
    push(rn, n1);
    break;
  case '5':
    push(rn, n1);
    break;
  case '6':
    push(rn, n1);
    push(rn, n0);
    break;
  case '7':
    push(rn, n1);
    push(rn, n0);
    push(rn, n0);
    break;
  case '8':
    push(rn, n1);
    push(rn, n0);
    push(rn, n0);
    push(rn, n0);
    break;
  case '9':
    push(rn, n0);
    push(rn, n2);
  }
}

void int2rn(RN* rn, const int num)
{
  char digits[MAX_DIGITS + 1];
  snprintf(digits, sizeof(digits), "%d", num);
  size_t n = strlen(digits);
  size_t p = 0;
  assert(MIN_NUM <= num && num <= MAX_NUM);
  if(n == 4)
  {
    switch(digits[p])
    {
    case '1':
      push(rn, 'M');
      break;
    case '2':
      push(rn, 'M');
      push(rn, 'M');
      break;
    case '3':
      push(rn, 'M');
      push(rn, 'M');
      push(rn, 'M');
      break;
    }
    n -= 1;
    p += 1;
  }

  if (n == 3)
  {
    push_dig(rn, digits[p], 'C', 'D', 'M');
    n -= 1;
    p += 1;
  }

  if (n == 2)
  {
    push_dig(rn, digits[p], 'X', 'L', 'C');
    n -= 1;
    p += 1;
  }

  if (n == 1)
  {
    push_dig(rn, digits[p], 'I', 'V', 'X');
    n -= 1;
    p += 1;
  }
  assert(n == 0);
}
      
int main()
{

  // Read input   
  
  FILE* fin = fopen("preface.in", "r");
  int n = 0;
  fscanf(fin, "%d", &n);

  // Add roman numberals for every number.

  RN rn;
  initrn(&rn);
  for(int m=1; m<=n; m++)
    int2rn(&rn, m);

  // Create and output histogram
  int count[7] = {0};

  for (int i = 0; i < rn.cap; i++) {
    switch (rn.digits[i]) {
    case 'I': count[0]++; break;
    case 'V': count[1]++; break;
    case 'X': count[2]++; break;
    case 'L': count[3]++; break;
    case 'C': count[4]++; break;
    case 'D': count[5]++; break;
    case 'M': count[6]++; break;
    }
  }

  FILE* fout = fopen("preface.out", "w");
  if (count[0]) fprintf(fout, "I %d\n", count[0]);
  if (count[1]) fprintf(fout, "V %d\n", count[1]);
  if (count[2]) fprintf(fout, "X %d\n", count[2]);
  if (count[3]) fprintf(fout, "L %d\n", count[3]);
  if (count[4]) fprintf(fout, "C %d\n", count[4]);
  if (count[5]) fprintf(fout, "D %d\n", count[5]);
  if (count[6]) fprintf(fout, "M %d\n", count[6]);
  fclose(fout);

  //printf("%s\n", rn.digits);
  
  return 0;
}
