#include "../src/core.h"
#include <assert.h>
int main(void) {
  FILE *f = tmpfile();
  assert(f);
  fputs("hotkey=Ctrl+Shift+K\nlayout=Probhat\noutput=Bijoy\n", f);
  rewind(f);
  config(f);
  assert(mods == (CTRL | SHIFT) && hot == 'K');
  assert(layout == 1 && bijoy);
  char bad[] = "B+C";
  assert(!shortcut(bad) && hot == 'K');
  char valid[] = "alt+7";
  assert(shortcut(valid) && hot == '7' && mods == ALT);
}
