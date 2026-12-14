#include <stdio.h>
#include <stdlib.h>
#include <err.h>
#include <stdbool.h>

int main(int argc, char *argv[]){
  FILE *fp = fopen("./input.txt", "r");
  if (fp == NULL){
    err(EXIT_FAILURE, "IO is hard :(");
  }

  char *input = NULL;
  long instructions = 0;
  size_t cap = 0;
  size_t total = 0;
  int c;
  while ((c = fgetc(fp)) != EOF) {
    if (c == '\n' || c == '\r') {
      continue; // Zeilenumbrüche komplett ignorieren
    }
    if (total + 1 >= cap) {
      cap = (cap == 0) ? 1024 : cap * 2;
      input = realloc(input, cap);
    }
    input[total++] = (char)c;
  }
  if (input) {
    input[total] = '\0';
  }

  size_t start = 0;
  size_t end = total;
  while (start < end && input[start] == '?') start++;
  while (end > start && input[end - 1] == '?') end--;

  int length = end-start;
  printf("start: %d| end: %d| length: %d|\t", start, end, length);
  for (int i = start; i < end; i++) {
    printf("%c", input[i]);
  }
  printf("\t");

  if (length <= 1) {
    instructions++;
    printf("\n");
  }
  
  char pattern[length+1];
  char *trimmed = &input[start];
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

  printf("instructions = %ld\n", instructions);

  free(input);
  fclose(fp);
  return EXIT_SUCCESS;
}

