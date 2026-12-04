#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARR_LEN(a) (sizeof(a) / sizeof((a)[0]))

typedef struct {
  char k[8];
  int v;
} KV;

static int
seen(const char *k, KV arr[], size_t arrlen)
{
  for (size_t i = 0; i < arrlen; i++) {
	if (strcmp(arr[i].k, k) == 0) {
	  return (int)i;
	}
  }

  return -1;
}

static int
max_desc(const void *a, const void *b)
{
  return ((KV*)b)->v - ((KV*)a)->v;
}

static int
max_asc(const void *a, const void *b)
{
  return ((KV*)a)->v - ((KV*)b)->v;
}

int
main(void)
{
  FILE *f = fopen("input.txt", "r");
  if (!f) {
	perror("fopen");
	return 1;
  }

  KV arr[1024] = {0};
  size_t n = 0;
  char l[256];
  
  while (fgets(l, sizeof(l), f) != NULL) {
	l[strcspn(l, "\n")] = '\0';
	int s;
	if ((s = seen(l, arr, ARR_LEN(arr))) != -1) {
	  arr[s].v += 1;
	  continue;
	}

	strcpy(arr[n].k, l);
	arr[n].v = 1;
	n++;
  }

  qsort(arr, n, sizeof(KV), max_desc);
  printf("part one: %d\n", atoi(arr[0].k) * atoi(arr[1].k) * atoi(arr[2].k));
  qsort(arr, n, sizeof(KV), max_asc);
  printf("part one: %d\n", atoi(arr[0].k) * atoi(arr[1].k) * atoi(arr[2].k));

  fclose(f);
  return 0;
}
