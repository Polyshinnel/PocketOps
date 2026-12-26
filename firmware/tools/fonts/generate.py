from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
from fontTools.ttLib import TTFont
import struct
import math

ROOT = Path(__file__).resolve().parents[2]

FONT_PATH = ROOT / "assets/fonts/JetBrainsMono-Regular.ttf"

ASSETS_DIR = ROOT / "assets/fonts"
INCLUDE_DIR = ROOT / "include/fonts"
SOURCE_DIR = ROOT / "src/fonts"

FONT_SIZE = 14
LINE_HEIGHT = 16

FONT_NAME = "PocketOpsMono14"

# Supported Unicode characters
CODEPOINTS = sorted(
    set(range(0x0020, 0x007F))
    | set(range(0x0410, 0x0450))
    | set(range(0x2190, 0x2194))
    | {
        0x0401,  # Ё
        0x0451,  # ё
        0x00B0,  # Degree
        0x00B5,  # Micro
        0x00B1,  # Plus/minus
        0x00D7,  # Multiplication
        0x00F7,  # Division
        0x03A9,  # Ohm
        0x2212,  # Minus
        0x2260,  # Not equal
        0x2264,  # Less or equal
        0x2265,  # Greater or equal
        0x20BD,  # Ruble
    }
)


def generate_vlw():
    font = ImageFont.truetype(
        str(FONT_PATH),
        FONT_SIZE,
    )

    with TTFont(FONT_PATH) as ttf:
        cmap = ttf.getBestCmap()

    advance = math.ceil(font.getlength("A"))

    glyphs = []
    max_ascent = 0
    max_descent = 0

    for codepoint in CODEPOINTS:
        if codepoint not in cmap:
            print(f"Skipped: U+{codepoint:04X}")
            continue

        char = chr(codepoint)

        left, top, right, bottom = font.getbbox(
            char,
            anchor="ls",
        )

        width = max(1, right - left)
        height = max(1, bottom - top)

        image = Image.new("L", (width, height), 0)
        draw = ImageDraw.Draw(image)

        draw.text(
            (-left, -top),
            char,
            font=font,
            fill=255,
            anchor="ls",
        )

        dy = -top
        dx = left

        max_ascent = max(max_ascent, dy)
        max_descent = max(max_descent, height - dy)

        glyphs.append({
            "codepoint": codepoint,
            "width": width,
            "height": height,
            "advance": advance,
            "dx": dx,
            "dy": dy,
            "bitmap": image.tobytes(),
        })

    ascent = max_ascent
    descent = max(
        max_descent,
        LINE_HEIGHT - ascent,
    )

    # VLW header: 6 big-endian integers
    data = bytearray(
        struct.pack(
            ">6i",
            len(glyphs),
            11,
            FONT_SIZE,
            0,
            ascent,
            descent,
        )
    )

    # Glyph metadata: 7 integers per glyph
    for glyph in glyphs:
        data.extend(
            struct.pack(
                ">7i",
                glyph["codepoint"],
                glyph["height"],
                glyph["width"],
                glyph["advance"],
                glyph["dy"],
                glyph["dx"],
                0,
            )
        )

    # 8-bit grayscale glyph bitmaps
    for glyph in glyphs:
        data.extend(glyph["bitmap"])

    print(f"Font: {font.getname()}")
    print(f"Glyphs: {len(glyphs)}")
    print(f"Font size: {FONT_SIZE}px")
    print(f"Character advance: {advance}px")
    print(f"Ascent: {ascent}px")
    print(f"Descent: {descent}px")
    print(f"Line height: {ascent + descent}px")
    print(f"VLW size: {len(data)} bytes")

    return data


def generate_header():
    path = INCLUDE_DIR / "PocketOpsMono.h"

    path.write_text(
        f"""// Generated file. Do not edit manually.
#pragma once

#include <cstdint>
#include <cstddef>

namespace pocketops::fonts {{

    extern const uint8_t {FONT_NAME}[];
    extern const size_t {FONT_NAME}Size;

}}
""",
        encoding="utf-8",
    )

    print(f"Generated: {path.relative_to(ROOT)}")


def generate_source(data):
    path = SOURCE_DIR / "PocketOpsMono.cpp"

    rows = []

    for offset in range(0, len(data), 16):
        chunk = data[offset:offset + 16]

        row = ", ".join(
            f"0x{value:02X}" for value in chunk
        )

        rows.append(f"        {row},")

    content = "\n".join(rows)

    path.write_text(
        f"""// Generated file. Do not edit manually.
#include "fonts/PocketOpsMono.h"
#include <pgmspace.h>

namespace pocketops::fonts {{

    const uint8_t {FONT_NAME}[] PROGMEM = {{
{content}
    }};

    const size_t {FONT_NAME}Size =
        sizeof({FONT_NAME});

}}
""",
        encoding="utf-8",
    )

    print(f"Generated: {path.relative_to(ROOT)}")


def main():
    ASSETS_DIR.mkdir(parents=True, exist_ok=True)
    INCLUDE_DIR.mkdir(parents=True, exist_ok=True)
    SOURCE_DIR.mkdir(parents=True, exist_ok=True)

    data = generate_vlw()

    vlw_path = ASSETS_DIR / f"{FONT_NAME}.vlw"
    vlw_path.write_bytes(data)

    print(f"Generated: {vlw_path.relative_to(ROOT)}")

    generate_header()
    generate_source(data)

    print("Done.")


if __name__ == "__main__":
    main()