"""Run through session.sh in an isolated D-Bus session."""
import sys
import gi

gi.require_version("IBus", "1.0")
from gi.repository import IBus, GLib

IBus.init()
bus = IBus.Bus.new()
ctx = bus.create_input_context("tiny-avro-test")
received = []


def flush():
    loop = GLib.MainLoop()
    GLib.timeout_add(200, lambda: loop.quit())
    loop.run()


def key(k, modifiers=0):
    return ctx.process_key_event(ord(k) if isinstance(k, str) else k, 0, modifiers)


def check(keys, want):
    before = len(received)
    for c in keys:
        assert key(c)
    assert not key(" ")
    flush()
    assert len(received) == before + 1
    assert received[-1].get_text() == want


ctx.connect("commit-text", lambda c, text: received.append(text))
ctx.set_capabilities(IBus.Capabilite.PREEDIT_TEXT | IBus.Capabilite.FOCUS |
                     IBus.Capabilite.PROPERTY)
ctx.focus_in()
assert bus.set_global_engine("tiny-avro")
ctx.set_engine("tiny-avro")
flush()
assert ctx.get_engine().get_name() == "tiny-avro"
shortcut = "b"
if "--custom" in sys.argv:
    shortcut = "j"
    assert not key("b", 12)
    for word, code in zip("ami banglay gan gai".split(), "Avwg evsjvq Mvb MvB".split()):
        check(word, code)
    ctx.property_activate("Bijoy 2000 (ANSI)", 0)
    flush()
check("ami", "আমি")
# No sleep or event-loop flush between a toggle and the first character.
for _ in range(10):
    assert key(shortcut, 12)
    assert not key("a")
    assert key(shortcut, 12)
    check("ami", "আমি")
assert key(shortcut, 12)  # Control + Mod1
assert not key("a")
ctx.property_activate("Bangla", 1)
flush()
check("bangla", "বাংলা")
check(["a", "x", IBus.KEY_BackSpace, "m", "i"], "আমি")
assert key("x") and key(IBus.KEY_Escape)
ctx.property_activate("Bijoy 2000 (ANSI)", 1)
flush()
check("ami", "Avwg")
ctx.property_activate("Bijoy 2000 (ANSI)", 0)
ctx.property_activate("Probhat", 1)
flush()
check("ka", "কা")
ctx.property_activate("National (Jatiya)", 1)
flush()
check("jgj", "ক্ক")
print("IBus smoke test passed")
