#include <stdlib.h>
#include <stdio.h>

int main () {
  FILE *fp = fopen("./input.txt", "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  int distance = 0;
  char pattern[] = {'r', 'o', 'y', 'g', 'b', 'v'};

  int pos = 0;
  int instruction = 0;
  int nextInstruction = -1;
  while ((nextInstruction = fgetc(fp)) != EOF) {
    printf("instruction|%c\n", ((char) nextInstruction));
    if (nextInstruction == '\n') break;
    if (nextInstruction == instruction){
      distance += 6;
      continue;
    }

    while (pattern[pos % 6] != ((char) nextInstruction)){
      printf("pos|%c\n", pattern[pos % 6]);
      distance++;
      pos++;
    }
    instruction = nextInstruction;
    printf("step|%d\n", distance);
  }

  printf("Distance|%d|\n", distance);

  fclose(fp);
  return 0;
}
