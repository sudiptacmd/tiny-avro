mod maps;
use okkhor::parser::Parser;
use poriborton::bijoy2000::unicode_to_bijoy;
use std::ffi::{c_char, CString};

// Bytes 33..126 represent US keys. Bit 7 selects AltGr on fixed layouts.
fn render(keys: &[u8], layout: usize, bijoy: bool) -> String {
    let mut text = String::new();
    if layout == 0 {
        thread_local! { static PARSER: Parser = Parser::new_phonetic(); }
        text = PARSER.with(|p| p.convert(std::str::from_utf8(keys).unwrap_or_default()));
    } else if let Some(map) = maps::MAPS.get(layout - 1) {
        for &key in keys {
            let c = key & 127;
            if !(33..=126).contains(&c) {
                continue;
            }
            let s = map[(c - 33) as usize + if key >= 128 { 94 } else { 0 }];
            if s.is_empty() {
                text.push(c as char);
                continue;
            }
            // A hasanta before a vowel sign requests its independent form.
            let vowel = match s {
                "া" => "আ",
                "ি" => "ই",
                "ী" => "ঈ",
                "ু" => "উ",
                "ূ" => "ঊ",
                "ৃ" => "ঋ",
                "ে" => "এ",
                "ৈ" => "ঐ",
                "ো" => "ও",
                "ৌ" => "ঔ",
                _ => "",
            };
            if !vowel.is_empty() && text.ends_with('্') {
                text.pop();
                text.push_str(vowel)
            } else if text.ends_with('ে') && matches!(s, "া" | "ৗ") {
                text.pop();
                text.push(if s == "া" { 'ো' } else { 'ৌ' })
            } else {
                text.push_str(s)
            }
        }
    }
    if bijoy {
        // Bijoy has no mapping for the long vocalic R sign. Preserve it.
        text.split('ৄ')
            .map(unicode_to_bijoy)
            .collect::<Vec<_>>()
            .join("ৄ")
    } else {
        text
    }
}

/// # Safety
/// keys must point to len readable bytes. Release the result once with ta_free.
#[no_mangle]
pub unsafe extern "C" fn ta_render(
    keys: *const u8,
    len: usize,
    layout: usize,
    bijoy: bool,
) -> *mut c_char {
    CString::new(render(std::slice::from_raw_parts(keys, len), layout, bijoy))
        .unwrap()
        .into_raw()
}
/// # Safety
/// p must be an owned result of ta_render.
#[no_mangle]
pub unsafe extern "C" fn ta_free(p: *mut c_char) {
    drop(CString::from_raw(p))
}

#[test]
fn phonetic() {
    for (input, expected) in [
        ("ami", "আমি"),
        ("bangla", "বাংলা"),
        ("kSh", "ক্ষ"),
        ("123.", "১২৩।"),
        ("bhaSha", "ভাষা"),
    ] {
        assert_eq!(render(input.as_bytes(), 0, false), expected);
    }
    assert_eq!(render(b"ami", 0, true), "Avwg");
}
#[test]
fn fixed() {
    assert_eq!(render(b"ka", 1, false), "কা");
    assert_eq!(render(b"jgj", 2, false), "ক্ক");
    assert_eq!(render(&[b'4' | 128], 2, false), "৳");
    for layout in 0..=5 {
        for key in 33..=126 {
            for b in [false, true] {
                render(&[key], layout, b);
                if layout > 0 {
                    render(&[key | 128], layout, b);
                }
            }
        }
    }
}
