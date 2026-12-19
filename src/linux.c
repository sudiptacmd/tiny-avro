#include "core.h"
#include <ibus.h>

typedef struct {
  IBusEngine parent;
  Word word;
  bool private, right_alt;
} TinyEngine;
typedef IBusEngineClass TinyEngineClass;
G_DEFINE_TYPE(TinyEngine, tiny_engine, IBUS_TYPE_ENGINE)
#define txt ibus_text_new_from_string

static void menu(IBusEngine *e) {
  IBusPropList *list = ibus_prop_list_new();
  for (int i = -2; i < COUNT; i++) {
    const char *label = i == -2   ? "Bangla"
                        : i == -1 ? "Bijoy 2000 (ANSI)"
                                  : layouts[i];
    bool checked = i == -2 ? enabled : i == -1 ? bijoy : i == layout;
    IBusProperty *p = ibus_property_new(
        label, i < 0 ? PROP_TYPE_TOGGLE : PROP_TYPE_RADIO, txt(label), NULL,
        NULL, TRUE, TRUE, checked ? PROP_STATE_CHECKED : PROP_STATE_UNCHECKED,
        NULL);
    if (i == -2)
      ibus_property_set_symbol(p, txt(enabled ? "বা" : "EN"));
    ibus_prop_list_append(list, p);
  }
  ibus_engine_register_properties(e, list);
}
static void preview(IBusEngine *e) {
  Word *w = &((TinyEngine *)e)->word;
  char *s = render(w, false);
  ibus_engine_update_preedit_text_with_mode(
      e, txt(s), g_utf8_strlen(s, -1), w->len != 0,
      bijoy ? IBUS_ENGINE_PREEDIT_CLEAR : IBUS_ENGINE_PREEDIT_COMMIT);
  ta_free(s);
}
static void reset(IBusEngine *e) {
  ((TinyEngine *)e)->word.len = 0;
  preview(e);
}
static void commit(IBusEngine *e) {
  Word *w = &((TinyEngine *)e)->word;
  if (!w->len)
    return;
  char *s = render(w, bijoy);
  reset(e);
  if (*s)
    ibus_engine_commit_text(e, txt(s));
  ta_free(s);
}
static void activate(IBusEngine *e, const gchar *name, guint state) {
  commit(e);
  if (!strcmp(name, "Bangla"))
    enabled = !enabled;
  else if (!strcmp(name, "Bijoy 2000 (ANSI)"))
    bijoy = !bijoy;
  else
    for (int i = 0; i < COUNT; i++)
      if (!strcmp(name, layouts[i]))
        layout = i;
  menu(e);
}
static gboolean key(IBusEngine *e, guint k, guint code, guint state) {
  TinyEngine *t = (TinyEngine *)e;
  Word *w = &t->word;
  if (k == IBUS_KEY_Alt_R) {
    t->right_alt = !(state & IBUS_RELEASE_MASK);
    return FALSE;
  }
  if (t->private || state & IBUS_RELEASE_MASK)
    return FALSE;
  if ((k >= IBUS_KEY_Shift_L && k <= IBUS_KEY_Hyper_R) ||
      k == IBUS_KEY_ISO_Level3_Shift)
    return FALSE;
  int m = (state & IBUS_CONTROL_MASK ? CTRL : 0) |
          (state & IBUS_MOD1_MASK ? ALT : 0) |
          (state & IBUS_SHIFT_MASK ? SHIFT : 0);
  if (state & (IBUS_SUPER_MASK | IBUS_MOD4_MASK | IBUS_META_MASK)) {
    commit(e);
    return FALSE;
  }
  if (m == mods && k < 128 && toupper(k) == hot) {
    activate(e, "Bangla", 0);
    return TRUE;
  }
  if (!enabled)
    return FALSE;
  if (layout && t->right_alt)
    m &= ~ALT;
  if (m & (CTRL | ALT)) {
    commit(e);
    return FALSE;
  }
  if (k == IBUS_KEY_BackSpace && w->len) {
    w->len--;
    preview(e);
    return TRUE;
  }
  if (k == IBUS_KEY_Escape && w->len) {
    reset(e);
    return TRUE;
  }
  if (k >= IBUS_KEY_KP_0 && k <= IBUS_KEY_KP_9)
    k = k - IBUS_KEY_KP_0 + '0';
  if (k < 33 || k > 126) {
    commit(e);
    return FALSE;
  }
  if (w->len == sizeof w->keys)
    commit(e);
  w->keys[w->len++] =
      k | ((layout && (t->right_alt || (state & IBUS_MOD5_MASK))) ? 128 : 0);
  preview(e);
  return TRUE;
}
static void content(IBusEngine *e, guint purpose, guint hints) {
  TinyEngine *t = (TinyEngine *)e;
  t->private = purpose == IBUS_INPUT_PURPOSE_PASSWORD ||
               purpose == IBUS_INPUT_PURPOSE_PIN ||
               (hints & IBUS_INPUT_HINT_PRIVATE);
  if (t->private)
    reset(e);
}
static void leave(IBusEngine *e) {
  ((TinyEngine *)e)->right_alt = false;
  ((TinyEngine *)e)->word.len = 0;
}
static void tiny_engine_class_init(TinyEngineClass *c) {
  c->process_key_event = key;
  c->focus_in = menu;
  c->reset = reset;
  c->focus_out = leave;
  c->disable = reset;
  c->property_activate = activate;
  c->set_content_type = content;
}
static void tiny_engine_init(TinyEngine *t) {}
int main(void) {
  char *path = g_build_filename(g_get_user_config_dir(), "tiny-avro",
                                "settings.ini", NULL);
  config(fopen(path, "r"));
  g_free(path);
  ibus_init();
  IBusBus *bus = ibus_bus_new();
  if (!ibus_bus_is_connected(bus))
    return 1;
  g_signal_connect(bus, "disconnected", G_CALLBACK(ibus_quit), NULL);
  IBusFactory *f = ibus_factory_new(ibus_bus_get_connection(bus));
  ibus_factory_add_engine(f, "tiny-avro", tiny_engine_get_type());
  if (!ibus_bus_request_name(bus, "org.freedesktop.IBus.TinyAvro", 0))
    return 1;
  ibus_main();
  return 0;
}
