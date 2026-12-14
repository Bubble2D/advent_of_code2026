#include <stdio.h>
#include <stdlib.h>
#include <err.h>
#include <stdbool.h>

int main(int argc, char *argv[]){
  FILE *fp = fopen("./input.txt", "r");
  if (fp == NULL){
    err(EXIT_FAILURE, "IO is hard :(");
  }

  ssize_t n;
  size_t len = 0;
  char *line = NULL;
  long instructions = 0;
  while ((n = getline(&line, &len, fp)) != -1){
    int start = 0;
    int end = n;
    while (line[start] == '?') start++;
    while ((end > start) && (line[end-1] == '?' || line[end-1] == '\n' || line[end-1] == '\r')) end--;

    int length = end-start;
    printf("start: %d| end: %d| length: %d|\t", start, end, length);
    for (int i = start; i < end; i++) {
      printf("%c", line[i]);
    }
    printf("\t");

    if (length <= 1) {
      instructions++;
      printf("\n");
      continue;
    }
    
    char pattern[length+1];
    char *trimmed = &line[start];
    bool found = false;
    int instructionLength = length;

    char empty = '\0';
    for (int round = 1; round <= length; round++) {
        for (int i = 0; i < length; i++) {
          pattern[i] = empty;
        }
        found = true;

        for (int j = 0; j < length; j++) {
            if (trimmed[j] == '?') continue;

            int index = j % round;
            if (pattern[index] == empty){
              pattern[index] = trimmed[j];
            } else if (trimmed[j] != pattern[index]){
                found = false;
                break;
            }
        }
        if (found) {
          instructionLength = round;
          break;
        }
    }

    // valid pattern in pattern[]
    printf("pattern: \t");
    int i = 0;
    while (pattern[i] != empty) printf("%c", pattern[i++]);
    printf("\t found: %s\n", found ? "true" : "false");

    instructions += instructionLength;
  }

  printf("instructions = %ld\n", instructions);

  free(line);
  fclose(fp);
  return EXIT_SUCCESS;
}

