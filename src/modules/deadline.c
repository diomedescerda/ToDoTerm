#include "../../include/modules.h"
#include <pwd.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

void serializeDeadlines(const char *filename);
Day *deserializeDeadlines(const char *filename, size_t *size);

char *generateDeadlinesString(struct passwd *pw);

void addDeadline();
void removeDeadline();

int deadlineMain() {
  char *display;
  int op;
  uid_t uid = getuid();
  pw = getpwuid(uid);

  display = generateDeadlinesString(pw);
  updateDisplay(display);
  return 0;
}

char *generateDeadlinesString(struct passwd *pw) {
  char *result = NULL;
  size_t size = 0;
  FILE *memstream = open_memstream(&result, &size);

  fprintf(
      memstream,
      "┌───────────────────────────────────────────────────────────────┐ \n");
  fprintf(
      memstream,
      "│                 Deadlines in your Terminal!                   │ \n");
  fprintf(
      memstream,
      "└───────────────────────────────────────────────────────────────┘ \n");
  fprintf(memstream, "\n\tHey, ");
  fprintf(memstream, "%s%s!%s\n\n", PURPLE, pw->pw_name, RESET);
  fprintf(memstream, "\n┌──────────────────────────────────────────────────────"
                     "──────────────┐ \n");
  fprintf(
      memstream,
      "│ [ (A)dd Deadline ] [ (R)emove Deadline ] [ (E)xit ]                │"
      "\n");
  fprintf(memstream, "└────────────────────────────────────────────────────────"
                     "────────────┘ \n\n>> ");
  fclose(memstream);
  return result;
}
