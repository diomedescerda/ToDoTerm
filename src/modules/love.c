#include "../../include/modules.h"
#include <ctype.h>
#include <pwd.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

Deadline *deserializeDeadlines(const char *filename, size_t *size);
char *generateLoveString(struct passwd *pw);

int loveMain() {
  printf("I love you Andreita\n");
  printf("--\n");
  char *display;
  int op;
  uid_t uid = getuid();
  pw = getpwuid(uid);

  size_t size;
  deadline = deserializeDeadlines("~/.config/ToDoTerm/deadline.dat", &size);
  if (deadline != NULL) {
    deadlineCount = size;
  } else {
    deadline = calloc(deadlineCount + 1, sizeof(Deadline));
    if (deadline == NULL) {
      fprintf(stderr, "Memory allocation failed\n");
      return 1;
    }
  }

  do {
    display = generateLoveString(pw);
    updateDisplay(display);
    op = getchar();
    while (getchar() != '\n')
      ;
    switch (toupper(op)) {
    case 'A':
      // addDeadline();
      // insertionSort();
      break;
    case 'R':
      // removeDeadline();
      // insertionSort();
      break;
    case 'E':
      printf(CLEAR_LINE);
      printf("Exiting...\n");
      // serialize("~/.config/ToDoTerm/deadline.dat");
      return 0;
    default:
      strcpy(msg, "Invalid option. Please try again.");
      updateDisplay(display);
    }
  } while (op != 'E');
  return 0;
}

char *generateLoveString(struct passwd *pw) {
  char *result = NULL;
  size_t size = 0;
  FILE *memstream = open_memstream(&result, &size);

  fprintf(
      memstream,
      "🌸═════════════════════════════════════════════════════════════🌸\n");
  fprintf(
      memstream,
      " ║                     Andreita & Diomedes                      ║\n");
  fprintf(
      memstream,
      "🌸═════════════════════════════════════════════════════════════🌸\n");
  fprintf(memstream, "\n\tHey, ");
  fprintf(memstream, "%s%s!%s\n\n", PURPLE, pw->pw_name, RESET);
  for (int i = 0; i < deadlineCount; i++) {
    fprintf(memstream, "\t 🍃 %s \n", deadline[i].name);
  }
  fprintf(
      memstream,
      "\n🌸═════════════════════════════════════════════════════════════🌸\n");
  fprintf(memstream,
          " ║   💕[A - Add]         💕[R - Remove]        💕[E - Exit ]    ║"
          "\n");
  fprintf(memstream, "🌸═══════════════════════════════════════════════════════"
                     "══════🌸\n\n💌 >> ");
  fclose(memstream);
  return result;
}
