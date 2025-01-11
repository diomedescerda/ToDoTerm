#include "../../include/modules.h"
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

int deadlineCount = 0;

void serializeDeadlines(const char *filename);
Day *deserializeDeadlines(const char *filename, size_t *size);

char *generateDeadlinesString(struct passwd *pw);

void addDeadline();
void removeDeadline();

int deadlineMain() {
  char *display;
  // int op;
  uid_t uid = getuid();
  pw = getpwuid(uid);

  // size_t size;
  // tasks = deserializeTasks("~/.config/ToDoTerm/tasks.dat", &size);
  if (deadline != NULL) {
    // taskCount = size;
  } else {
    deadline = calloc(deadlineCount + 1, sizeof(Deadline));
    if (deadline == NULL) {
      fprintf(stderr, "Memory allocation failed\n");
      return 1;
    }
  }
  display = generateDeadlinesString(pw);
  updateDisplay(display);
  addDeadline();
  addDeadline();
  addDeadline();
  removeDeadline();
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

void addDeadline() {
  char name[256];
  char date[7];
  char subject[25];
  //  int month, day;
  //  time_t now;
  //  struct tm *current_date;
  //  time(&now);
  //  current_date = localtime(&now);

  printf(CLEAR_LINE);

  printf("Insert the name of the deadline\n> ");
  fgets(name, 256, stdin);
  name[strlen(name) - 1] = 0;

  printf(
      "Insert the date of the deadline in this format (mm/dd) eg: 08/23\n> ");
  fgets(date, 7, stdin);
  date[strlen(date) - 1] = 0;

  //  if (sscanf(date, "%d/%d", &month, &day) != 2) {
  //    printf("Invalid date format\n");
  //  }
  //
  //  if (month == current_date->tm_mon + 1 && day == current_date->tm_mday) {
  //    printf("Deadline is today\n");
  //  } else if (month > current_date->tm_mon + 1 ||
  //             (month == current_date->tm_mon + 1 &&
  //              day > current_date->tm_mday)) {
  //    printf("Deadline is in the future\n");
  //  } else {
  //    printf("Deadline has passed\n");
  //  }

  printf("Insert the subject of the deadline (optional)\n> ");
  fgets(subject, 25, stdin);
  subject[strlen(subject) - 1] = 0;

  deadline = realloc(deadline, (deadlineCount + 1) * (sizeof(Deadline)));
  strcpy(deadline[deadlineCount].name, name);
  strcpy(deadline[deadlineCount].date, date);
  strcpy(deadline[deadlineCount].subject, subject);
  deadlineCount++;
}

void removeDeadline() {
  char name[256];
  printf(CLEAR_LINE);
  printf("Insert the name of the deadline\n> ");
  fgets(name, 256, stdin);
  name[strlen(name) - 1] = 0;

  for (int i = 0; i < deadlineCount; i++) {
    if (strcmp(name, deadline[i].name) == 0) {
      for (int j = i; j < deadlineCount; j++) {
        deadline[j] = deadline[j + 1];
      }
      deadlineCount--;
    }
  }
}
