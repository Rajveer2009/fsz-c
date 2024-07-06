#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/*
  ERROR CODES

  1: problem in arguments
  2: problem in file handling
*/

#define ANSI_RESET_ALL "\x1b[0m"

#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_YELLOW "\x1b[33m"
#define ANSI_COLOR_GREEN "\x1b[32m"

#define ANSI_STYLE_BOLD "\x1b[1m"
#define ANSI_STYLE_UNDERLINE "\x1b[4m"

int file_exists(char *file_path);
int64_t get_file_size(char *file_path);
char *get_size_in_words(int64_t size);

int main(int argc, char *argv[]) {
  if (argc != 2) {
    return 1;
  }

  char *file_path = argv[1];

  if (file_exists(file_path) != 1) {
    return 2;
  }

  int64_t file_size = get_file_size(file_path);
  if (file_size == -1) {
    return 2;
  }

  char *file_name = strrchr(file_path, '/');
  if (file_name) {
    file_name = file_name + 1;
  } else {
    file_name = file_path;
  }

  printf("%s%s%s%s %s%s%s%s %s%s%s\n", ANSI_COLOR_YELLOW, ANSI_STYLE_UNDERLINE,
         file_name, ANSI_RESET_ALL, ANSI_COLOR_GREEN, ANSI_STYLE_BOLD, "->",
         ANSI_RESET_ALL, ANSI_COLOR_RED, get_size_in_words(file_size),
         ANSI_RESET_ALL);

  return 0;
}

int file_exists(char *file_path) {
  struct stat buffer;
  return (stat(file_path, &buffer) == 0);
}

int64_t get_file_size(char *file_path) {
  struct stat file_info;
  stat(file_path, &file_info);

  return file_info.st_size;
}

char *get_size_in_words(int64_t size) {
  static char result[32];
  double converted_size;
  const char *unit;

  if (size < 1e+3) {
    converted_size = (double)size;
    unit = "bytes";
  } else if (size < 1e+6) {
    converted_size = size / 1e+3;
    unit = "kilobytes";
  } else if (size < 1e+9) {
    converted_size = size / 1e+6;
    unit = "megabytes";
  } else if (size < 1e+12) {
    converted_size = size / 1e+9;
    unit = "gigabytes";
  } else {
    converted_size = size / 1e+12;
    unit = "terabytes";
  }

  snprintf(result, sizeof(result), "%.2f %s", converted_size, unit);
  return result;
}
