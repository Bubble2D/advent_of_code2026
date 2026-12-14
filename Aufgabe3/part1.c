#include <stdlib.h>
#include <stdio.h>

#define BUFFER 256

int main(int argc, char *argv[]){
  FILE *fp = fopen("./input.txt", "r");
  if (fp == NULL) {
    exit(EXIT_FAILURE);
  }

  char *line = NULL;
  size_t len = 0;
  ssize_t n;
  int forrest[BUFFER][BUFFER];
  int counter = 0;
  while ((n = getline(&line, &len, fp)) != -1){
      //printf("(%zd chars): %s", n, line);
      for (int i = 0; i < n; i++) {
        if (line[i] == '#') {
          forrest[counter][i] = 1;
        } else {
          forrest[counter][i] = 0;
        }
      }
    counter++;
  }

  /*
  printf("counter: %d\n", counter);
  for (int i = 0; i < counter; i++) {
    for (int j = 0; j < counter; j++) {
      printf("%d", forrest[i][j]);
    }
    printf("\n");
  }
  */
  int trees = 0;
  for (int i = 0; i < counter-1; i++) {
    for (int leftTopCorner = 0; leftTopCorner < counter; leftTopCorner++){
      while (leftTopCorner < counter && forrest[i][leftTopCorner] == 0) {
        leftTopCorner++;
      }
      if (leftTopCorner == counter) continue;
      printf("found tree at (%d | %d) = %d\n", i, leftTopCorner, forrest[i][leftTopCorner]);
      for (int righTopCorner = leftTopCorner+1; righTopCorner < counter; righTopCorner++) {
        if (forrest[i][righTopCorner] == 1){
          printf("\t righTopCorner: %d\t", righTopCorner);
          int del_y = righTopCorner - leftTopCorner;
          if (i + del_y < counter && forrest[i + del_y][leftTopCorner] == 1 && forrest[i + del_y][righTopCorner] == 1) trees++;
        }
      }
    }
  }

  printf("trees: %d\n", trees);

  free(line);
  fclose(fp);
  return EXIT_SUCCESS;
}
