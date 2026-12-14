#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <err.h>

void append(int *display, int input);
void multiply(int *display, int input);
void divide(int *display, int input);
void replace(int *display, int A, int B);
void octal(int *display);
void backspace(int *display);

#define COMMANDS 9

typedef enum {
    OP_APPEND,
    OP_MULTIPLY,
    OP_DIVIDE,
    OP_REPLACE,
    OP_OCTAL,
    OP_BACKSPACE
} OpType;

typedef struct {
    OpType type;
    int a;
    int b;
} Command;

Command parse_command(const char *token) {
    Command cmd = {0};

    if (strcmp(token, "[oct]") == 0) {
        cmd.type = OP_OCTAL;
    } else if (strcmp(token, "[bksp]") == 0) {
        cmd.type = OP_BACKSPACE;
    } else if (sscanf(token, "[*%d]", &cmd.a) == 1) {
        cmd.type = OP_MULTIPLY;
    } else if (sscanf(token, "[/%d]", &cmd.a) == 1) {
        cmd.type = OP_DIVIDE;
    } else if (sscanf(token, "[%d->%d]", &cmd.a, &cmd.b) == 2) {
        cmd.type = OP_REPLACE;
    } else if (sscanf(token, "[%d]", &cmd.a) == 1) {
        cmd.type = OP_APPEND;
    } else {
        errx(EXIT_FAILURE, "Unbekanntes Kommando: %s", token);
    }

    return cmd;
}

void execute_command(int *display, Command cmd) {
    switch (cmd.type) {
        case OP_APPEND:    append(display, cmd.a); break;
        case OP_MULTIPLY:  multiply(display, cmd.a); break;
        case OP_DIVIDE:    divide(display, cmd.a); break;
        case OP_REPLACE:   replace(display, cmd.a, cmd.b); break;
        case OP_OCTAL:     octal(display); break;
        case OP_BACKSPACE: backspace(display); break;
    }
}

int main(int argc, char *argv[]){
  FILE *fp = fopen("./input.txt", "r");
  if (!fp) {
    err(EXIT_FAILURE, "IO is very hard");
  }

  char input[16];
  Command cmds[COMMANDS];
  int count = 0;
  while (fcount < COMMANDS && scanf(fp, "%s", input) == 1) {
    printf("word: %s\n", input); 
    cmds[count++] = parse_command(input);
  }

  int *display;
  *display = 0;
 
  int distinct_sum = 0;
  for (size_t pressed = 0; pressed < 3; pressed++) {
    for (size_t i = 0; i < pressed; i++) {
      // find combinations of all cmds
      size_t combinations = i*i;
      execute_command(display, cmds[i]);
      
      // is distinct sum? 

    } 

  }
  int combinations(Command cmd, int toExecute, int display){
    int newValue = display;
    if (toExecute == 0) return newValue;
    for (size_t i = 0; i < count; i++) {
      cmds[i];
    }
    

  }

  free(fp);
  return EXIT_SUCCESS;
}


void append(int *display, int input){
  *display = *display*10 + input;
}

void multiply(int *display, int input){
  *display = *display * input;
}

void divide(int *display, int input){
  *display = *display / input;
}

void replace(int *display, int A, int B){
  int newValue = *display;
  int p = 1;
  while (newValue / (p*10) != 0) {
    if ((newValue % (p*10) - (newValue % p)) == A*p) {
      newValue = newValue - ((newValue / p) % 10) * p + B*p;
    }
    p *= 10;
  }
  if (newValue / p != 0) {
    if ((newValue % (p*10) - (newValue % p)) == A*p) {
      newValue = newValue - ((newValue / p) % 10) * p + B*p;
    }
  }

  *display = newValue;
}

void octal(int *display) {
    int n = *display;
    int octal = 0, place = 1;
    while (n > 0) {
        octal += (n % 8) * place; // append last remainder
        n /= 8;                   // move to next digit
        place *= 10;              // shift left one decimal position
    }
    *display = octal;
}   

void backspace(int *display){
  *display = *display / 10;
}
