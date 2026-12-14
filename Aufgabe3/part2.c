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

  int trees = 0;
  for (int i = 0; i < counter-1; i++) {
    for (int leftTopCorner = 0; leftTopCorner < counter; leftTopCorner++){
      if (forrest[i][leftTopCorner] == 0) continue;
      printf("found tree at (%d | %d) = %d\n", i, leftTopCorner, forrest[i][leftTopCorner]);

      for(int j = i; j < counter-1; j++){
        for (int righTopCorner = leftTopCorner+1; righTopCorner < counter; righTopCorner++) {
          if (forrest[j][righTopCorner] == 0) continue;
          printf("\t righTopCorner: %d\t\n", righTopCorner);

          int del_y = j-i;
          int del_x = righTopCorner - leftTopCorner;
          if (j + del_x < counter && righTopCorner - del_y >= 0 &&righTopCorner - del_y < counter &&
              i + del_x < counter  && leftTopCorner - del_y >= 0  && leftTopCorner - del_y < counter) {
              if (forrest[i + del_x][leftTopCorner - del_y] == 1 && forrest[j + del_x][righTopCorner - del_y] == 1) trees++;
          } 
        }
      }
    }
  }

  printf("trees: %d\n", trees);

  free(line);
  fclose(fp);
  return EXIT_SUCCESS;
}
