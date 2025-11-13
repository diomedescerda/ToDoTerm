#include "../../include/modules.h"
#include <ctype.h>
#include <pwd.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

int deadlineCount;

Deadline *deserializeDeadlines(const char *filename, size_t *size);
char *generateDeadlinesString(struct passwd *pw);

void addDeadline();
void removeDeadline();
void insertionSort();

void calculateRemaining(FILE *memstream, int month, int day,
                        struct tm *current_date);
int deadlineMain() {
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
    display = generateDeadlinesString(pw);
    updateDisplay(display);
    op = getchar();
    while (getchar() != '\n')
      ;
    switch (toupper(op)) {
    case 'A':
      addDeadline();
      insertionSort();
      break;
    case 'R':
      removeDeadline();
      insertionSort();
      break;
    case 'E':
      printf(CLEAR_LINE);
      printf("Exiting...\n");
      serialize("~/.config/ToDoTerm/deadline.dat");
      return 0;
    default:
      strcpy(msg, "Invalid option. Please try again.");
      updateDisplay(display);
    }
  } while (op != 'E');
  return 0;
}

char *generateDeadlinesString(struct passwd *pw) {
  char *result = NULL;
  size_t size = 0;
  FILE *memstream = open_memstream(&result, &size);
  int month, day;
  time_t now;
  struct tm *current_date;
  time(&now);
  current_date = localtime(&now);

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
  for (int i = 0; i < deadlineCount; i++) {
    fprintf(memstream, "\t  %s <", deadline[i].name);
    if (sscanf(deadline[i].date, "%d/%d", &month, &day) != 2) {
      printf("Invalid date format\n");
    }
    if (month == current_date->tm_mon + 1 && day == current_date->tm_mday) {
      fprintf(memstream, "%sIt is today%s>\n", YELLOW, RESET);
    } else if (month > current_date->tm_mon + 1 ||
               (month == current_date->tm_mon + 1 &&
                day > current_date->tm_mday)) {
      calculateRemaining(memstream, month, day, current_date);
    } else {
      fprintf(memstream, "%sIt has passed%s>\n", RED, RESET);
    }
  }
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
  regex_t regex;
  int dateValidation;

  printf(CLEAR_LINE);

  printf("Insert the name of the deadline\n> ");
  fgets(name, 256, stdin);
  name[strlen(name) - 1] = 0;

  dateValidation = regcomp(&regex, "^(0[1-9]|1[0-2])/(0[1-9]|[12][0-9]|3[01])$",
                           REG_EXTENDED);
  do {
    printf(
        "Insert the date of the deadline in this format (mm/dd) eg: 08/23\n> ");
    fgets(date, sizeof(date), stdin);
    date[strcspn(date, "\n")] = 0;

    dateValidation = regexec(&regex, date, 0, NULL, 0);
    if (dateValidation == REG_NOMATCH) {
      printf("Invalid date format. Please try again.\n");
    }
  } while (dateValidation == REG_NOMATCH);
  regfree(&regex);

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

void calculateRemaining(FILE *memstream, int target_month, int target_day,
                        struct tm *current_date) {
  const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  int curr_month = current_date->tm_mon + 1;
  int curr_day = current_date->tm_mday;
  int monthDiff = target_month - curr_month;
  int dayDiff = target_day - curr_day;

  if (dayDiff < 0) {
    monthDiff--;
    if (monthDiff < 0)
      monthDiff += 12;
    dayDiff += daysInMonth[curr_month - 1];
  }

  if (monthDiff > 0) {
    fprintf(memstream, "%s%d month%s and ", PURPLE, monthDiff,
            monthDiff > 1 ? "s" : "");
  }
  fprintf(memstream, "%s%d day%s left%s>\n", PURPLE, dayDiff,
          dayDiff != 1 ? "s" : "", RESET);
}

// insertionSort
int dateToValue(char *date) {
  const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  int month, day;

  if (sscanf(date, "%d/%d", &month, &day) != 2)
    return -1;
  int value = day;
  for (int i = 0; i < month - 1; i++)
    value += daysInMonth[i];
  return value;
}

void insertionSort() {
  int i, j;
  Deadline key;

  for (i = 1; i < deadlineCount; i++) {
    key = deadline[i];
    j = i - 1;

    while (j >= 0 && dateToValue(deadline[j].date) > dateToValue(key.date)) {
      deadline[j + 1] = deadline[j];
      j = j - 1;
    }
    deadline[j + 1] = key;
  }
}
