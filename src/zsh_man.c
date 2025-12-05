
/*
 * #################################################
 *
 *      Description:
 * This small utility parses a shell command line at a given cursor position
 * and identifies the command and the option (short or long) or the current
 * word under the cursor. It is designed to be used with the zsh-get-man plugin
 * to dynamically jump to the relevant section of a man page.
 *
 *      License:
 * This program is distributed under the terms of the GNU General Public License
 * (GPL), ensuring the freedom to redistribute and modify the software in
 * accordance with open-source standards.
 *
 *  	Version:  1.0
 *		Created:  1/12/2025 21:05:31
 *
 *  	Author:
 * Catoni Mirko (IMprojtech)
 *
 * #################################################
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOK 128
#define MAX_PREFIX 128

const char *PREFIXES[] = {"sudo", "time", "nice", "env", NULL};

int is_prefix(const char *w) {
  for (int i = 0; PREFIXES[i]; i++)
    if (strcmp(w, PREFIXES[i]) == 0)
      return 1;
  return 0;
}

const char SEPS[] = "|&;()<>";

char *extract_segment(const char *line, int cursor) {
  int len = strlen(line);
  int start = 0, end = len;

  for (int i = 0; i < cursor; i++)
    if (strchr(SEPS, line[i]))
      start = i + 1;

  for (int i = cursor; i < len; i++)
    if (strchr(SEPS, line[i])) {
      end = i;
      break;
    }

  int size = end - start;
  char *seg = malloc(size + 1);
  strncpy(seg, line + start, size);
  seg[size] = '\0';
  return seg;
}

char *extract_command(char *segment) {
  static char *tokens[MAX_TOK];
  int n = 0;

  char *tok = strtok(segment, " \t");
  while (tok && n < MAX_TOK)
    tokens[n++] = tok, tok = strtok(NULL, " \t");

  int i = 0;
  while (i < n && is_prefix(tokens[i]))
    i++;

  return (i < n) ? tokens[i] : NULL;
}

char *extract_word(const char *line, int cursor, int *start_out) {
  int len = strlen(line);

  int start = cursor;
  while (start > 0 && !isspace(line[start - 1]))
    start--;

  int end = cursor;
  while (end < len && !isspace(line[end]))
    end++;

  int size = end - start;
  char *w = malloc(size + 1);
  strncpy(w, line + start, size);
  w[size] = '\0';

  *start_out = start;
  return w;
}

char *process_long_option(char *word) {
  char *res = strdup(word + 2);

  char *eq = strchr(res, '=');
  if (eq)
    *eq = '\0';

  return res;
}

char process_short_option(char *word, int cursor, int start) {
  int pos = cursor - start;
  if (pos > 0 && pos < (int)strlen(word))
    return word[pos];

  return word[1];
}

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <cursor> <line>\n", argv[0]);
    return 1;
  }

  int cursor = atoi(argv[1]);
  char *line = argv[2];

  char *segment = extract_segment(line, cursor);

  char *segment_copy = strdup(segment);
  char *command = extract_command(segment_copy);

  if (!command)
    return 1;

  int word_start = 0;
  char *word = extract_word(line, cursor, &word_start);

  if (word[0] == '-' && word[1] == '-') {
    char *opt = process_long_option(word);
    printf("%s -- %s\n", command, opt);
    free(opt);

  } else if (word[0] == '-') {
    char c = process_short_option(word, cursor, word_start);
    printf("%s - %c\n", command, c);

  } else {
    printf("%s _ %s\n", command, word);
  }

  free(segment);
  free(segment_copy);
  free(word);

  return 0;
}
