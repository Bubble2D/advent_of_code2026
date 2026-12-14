#include <stdlib.h>
#include <stdio.h>

int main () {
  FILE *fp = fopen("./input.txt", "r");
  if (fp == NULL) {
    perror("Error opening file");
    exit(EXIT_FAILURE);
  }

  char pattern[] = {'r', 'o', 'y', 'g', 'b', 'v'};
  int distribution[6] = {0};

  int nextInstruction = 0;
  while ((nextInstruction = fgetc(fp)) != EOF) {
    if (nextInstruction == '\n') break;
    switch (nextInstruction) {
        case 'r':
          distribution[0]++;
          break;
        case 'o':
          distribution[1]++;
          break;
        case 'y':
          distribution[2]++;
          break;
        case 'g':
          distribution[3]++;
          break;
        case 'b':
          distribution[4]++;
          break;
        case 'v':
          distribution[5]++;
          break;
    }
  }

  int distance = 0;
  int start = 0;
   while(true) {
    int end = (start + 6 ) % 6;
    int steps = 6;
    while (steps > 0) {
      if (distribution[end] != 0) break;
      end = (end-1 + 6 ) % 6;
      steps--;
    }
    if (steps == 0) break;
    distance += steps;
    distribution[end]--;

    start = end;
  }
  
  printf("distance = %d\n", distance);

  fclose(fp);
  return 0;
}
