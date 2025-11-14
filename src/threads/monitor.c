#include <stdio.h>
#include <string.h>
#include "devices/input.h"
#include "threads/interrupt.h"
#include "threads/synch.h"

/* simples readline mit Echo & Backspace */
static int readline(char *buf, size_t n) {
  size_t k = 0;
  for (;;) {
    char c = input_getc();
    if (c == '\r') c = '\n';

    if (c == '\b' || c == 127) {            // Backspace/DEL
      if (k > 0) {
        k--;
        putchar('\b'); putchar(' '); putchar('\b');
      }
      continue;
    }

    if (k + 1 < n) { buf[k++] = c; }
    putchar(c);                             // Echo

    if (c == '\n') { buf[k] = 0; return (int)k; }
  }
}

void monitor_run(void) {
  printf("Pintos Kernel Monitor\n");
  for (;;) {
    printf("pintos$ ");
    char cmd[64];
    readline(cmd, sizeof cmd);

    if (!strcmp(cmd, "whoami\n") || !strcmp(cmd, "whoami")) {
      printf("Immo Primus <Immo.Primus@stud.uni-goettingen.de>\n");
    } else if (!strcmp(cmd, "exit\n") || !strcmp(cmd, "exit")) {
      printf("[monitor] bye\n");
      break;
    } else if (cmd[0] == '\n' || cmd[0] == 0) {
      /* ignore empty */
    } else {
      /* Trim trailing \n for nicer Ausgabe */
      size_t len = strlen(cmd);
      if (len && cmd[len-1] == '\n') cmd[len-1] = 0;
      printf("unknown command: %s\n", cmd);
    }
  }
}
