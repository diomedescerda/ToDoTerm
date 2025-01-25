#include "../../include/modules.h"
#include <ctype.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

Day *deserializeSchedule(const char *filename, size_t *size);

void initSchedule();
char *generateScheduleString(struct passwd *pw);
void addSubject();
void removeSubject();

int scheduleMain() {
  size_t size;
  int op;
  char *display;
  uid_t uid = getuid();
  pw = getpwuid(uid);
  if (!(schedule =
            deserializeSchedule("~/.config/ToDoTerm/schedule.dat", &size))) {
    initSchedule();
  }

  serialize("~/.config/ToDoTerm/schedule.dat");
  do {
    display = generateScheduleString(pw);
    updateDisplay(display);
    op = getchar();
    while (getchar() != '\n')
      ;
    switch (toupper(op)) {
    case 'A':
      addSubject();
      break;
    case 'R':
      removeSubject();
      break;
    case 'E':
      printf(CLEAR_LINE);
      printf("Exiting...\n");
      serialize("~/.config/ToDoTerm/schedule.dat");
      return 0;
    default:
      strcpy(msg, "Invalid option. Please try again.");
      updateDisplay(display);
    }
  } while (op != 'E');
  return 0;
}

void initSchedule() {
  const char *dayNames[] = {"Sunday",   "Monday", "Tuesday", "Wednesday",
                            "Thursday", "Friday", "Saturday"};
  schedule = malloc(NUM_DAYS * sizeof(Day));

  for (int i = 0; i < NUM_DAYS; i++) {
    strcpy(schedule[i].dayName, dayNames[i]);
    schedule[i].nSubjects = 0;
  }
}

char *generateScheduleString(struct passwd *pw) {
  char *result = NULL;
  size_t size = 0;
  FILE *memstream = open_memstream(&result, &size);

  time_t t = time(NULL);
  struct tm tm = *localtime(&t);
  int d = tm.tm_wday;
  int end = NUM_DAYS;

  fprintf(
      memstream,
      "┌───────────────────────────────────────────────────────────────┐ \n");
  fprintf(
      memstream,
      "│                 Schedule in your Terminal!                    │ \n");
  fprintf(
      memstream,
      "└───────────────────────────────────────────────────────────────┘ \n");
  fprintf(memstream, "\n\tHey, ");
  fprintf(memstream, "%s%s!%s\n\n", PURPLE, pw->pw_name, RESET);
  for (int i = d; i < end; i++) {
    if (schedule[i].nSubjects == 0) {
      fprintf(memstream, "\t  %s <%sDay off%s>\n", schedule[i].dayName, PURPLE,
              RESET);
    } else {
      fprintf(memstream, "\t  %s\n", schedule[i].dayName);
      for (int j = 0; j < schedule[i].nSubjects; j++) {
        fprintf(memstream, "\t    - %s\n", schedule[i].subjects[j]);
      }
    }

    if (i == NUM_DAYS - 1 && d != 0) {
      i = -1;
      end = d;
    }
  }
  fprintf(memstream, "\n┌──────────────────────────────────────────────────────"
                     "──────────────┐ \n");
  fprintf(
      memstream,
      "│ [ (A)dd Subject ] [ (R)emove Subject ] [ (E)xit ]                  │"
      "\n");
  fprintf(memstream, "└────────────────────────────────────────────────────────"
                     "────────────┘ \n\n>> ");
  fclose(memstream);
  return result;
}

void addSubject() {
  char name[256];
  printf(CLEAR_LINE);
  printf("Insert the name of the subject\n> ");
  fgets(name, 256, stdin);
  name[strlen(name) - 1] = 0;

  char input[256];
  printf("Which days does it take place? (e.g., 1 3 4)\n");
  printf("[0] Sunday [1] Monday [2] Tuesday [3] Wednesday [4] Thursday [5] "
         "Friday [6] Saturday\n> ");
  fgets(input, 256, stdin);
  input[strlen(input) - 1] = 0;

  int day;
  int n;
  for (int i = 0; i < strlen(input); i++) {
    if (isdigit(input[i])) {
      day = input[i] - '0';
      if (day >= 0 && day <= 6) {
        n = schedule[day].nSubjects;
        schedule[day].subjects[n] =
            (char *)malloc((strlen(name) + 1) * sizeof(char));
        strcpy(schedule[day].subjects[n], name);
        schedule[day].nSubjects++;
      } else {
        strcpy(msg, "Number out of range");
        return;
      }
    }
  }
  strcpy(msg, "It has been added");
}

void removeSubject() {
  char name[256];
  printf(CLEAR_LINE);
  printf("Insert the name of the subject\n> ");
  fgets(name, 256, stdin);
  name[strlen(name) - 1] = 0;

  for (int i = 0; i < NUM_DAYS; i++) {
    for (int j = 0; j < schedule[i].nSubjects; j++) {
      if (strcmp(name, schedule[i].subjects[j]) == 0) {
        for (int k = j; k < schedule[i].nSubjects; k++) {
          schedule[i].subjects[k] = schedule[i].subjects[k + 1];
        }
        schedule[i].nSubjects--;
      }
    }
  }
  strcpy(msg, "It has been removed");
}
