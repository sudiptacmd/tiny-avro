#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
extern char *ta_render(const unsigned char *, size_t, size_t, bool);
extern void ta_free(char *);

typedef struct {
  unsigned char keys[128];
  size_t len;
} Word;
static const char *layouts[] = {"Avro Phonetic",     "Probhat",
                                "National (Jatiya)", "Avro Easy",
                                "Munir Optima",      "Borno"};
enum { COUNT = sizeof layouts / sizeof *layouts, CTRL = 1, ALT = 2, SHIFT = 4 };
static int layout, mods = CTRL | ALT, hot = 'B';
static bool enabled = true, bijoy;
static char *render(Word *w, bool legacy) {
  return ta_render(w->keys, w->len, layout, legacy);
}
static bool shortcut(char *line) {
  int m = 0, k = 0;
  for (char *s = strtok(line, "+ \r\n"); s; s = strtok(NULL, "+ \r\n")) {
    for (char *p = s; *p; p++)
      *p = toupper((unsigned char)*p);
    if (!strcmp(s, "CTRL"))
      m |= CTRL;
    else if (!strcmp(s, "ALT"))
      m |= ALT;
    else if (!strcmp(s, "SHIFT"))
      m |= SHIFT;
    else if (!k && strlen(s) == 1 && isalnum((unsigned char)*s))
      k = *s;
    else
      return false;
  }
  if (!k || !(m & (CTRL | ALT)))
    return false;
  mods = m;
  hot = k;
  return true;
}
static void config(FILE *file) {
  if (!file)
    return;
  char line[128];
  while (fgets(line, sizeof line, file)) {
    if (!strncmp(line, "hotkey=", 7))
      shortcut(line + 7);
    if (!strncmp(line, "layout=", 7))
      for (int i = 0; i < COUNT; i++)
        if (!strncmp(line + 7, layouts[i], strlen(layouts[i])))
          layout = i;
    if (!strncmp(line, "output=", 7))
      bijoy = !strncmp(line + 7, "Bijoy", 5);
  }
  fclose(file);
}
