"""Embed only the authored scene seed in desktop hosts. No external game data."""
import pathlib
import zlib


def embed_story_base(repo: pathlib.Path, directory: pathlib.Path) -> None:
    src = repo / "port" / "office"
    data = zlib.decompress((src / "story.pszb").read_bytes())
    if not data.startswith(b"PSZB\x01\x00\x00\x00"):
        raise ValueError("invalid story base")
    # Rebuild stale caches if either the authoring output or converter changes.
    revision = zlib.crc32(data)
    for header in sorted((src / "rom").glob("*.h")):
        revision = zlib.crc32(header.read_bytes(), revision)
    directory.mkdir(parents=True, exist_ok=True)
    with (directory / "psz_story_base.h").open("w", encoding="ascii") as out:
        out.write(f"#define STORY_BASE_REV 0x{revision:08x}u\n")
        out.write(f"static const unsigned char story_base_data[{len(data)}] =\n")
        for i in range(0, len(data), 256):
            chunk = data[i:i + 256].hex(" ").replace(" ", r"\x")
            out.write('"\\x' + chunk + '"\n')
        out.write(";\n")
