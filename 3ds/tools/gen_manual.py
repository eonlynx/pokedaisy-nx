#!/usr/bin/env python3
"""linux/manual_docs.h: the Android HELP reader's manual, generated from docs/manual.

    python3 3ds/tools/gen_manual.py

The Android app fetches the same manual from the docs API, built from these
Markdown pages. The Switch has no network backend, so the generated tables are
the offline copy; no page text is written by hand in C.
"""
import json
import os
import re

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SRC = os.path.join(ROOT, "docs", "manual")
OUT = os.path.join(ROOT, "linux", "manual_docs.h")


def front_matter(text):
    if not text.startswith("---"):
        return {}, text
    end = text.find("\n---", 3)
    if end < 0:
        return {}, text
    head = text[3:end]
    body = text[end + 4:]
    data = {}
    for line in head.splitlines():
        m = re.match(r"^(\w+):\s*(.*)$", line)
        if m:
            data[m.group(1)] = m.group(2).strip()
    return data, body.lstrip("\n")


def inline(s):
    s = re.sub(r"!\[([^\]]*)\]\([^)]*\)", r"\1", s)
    s = re.sub(r"\[([^\]]+)\]\([^)]*\)", r"\1", s)
    s = s.replace("**", "").replace("__", "").replace("*", "").replace("`", "")
    s = re.sub(r"<[^>]+>", "", s)
    s = (s.replace("&amp;", "&").replace("&lt;", "<").replace("&gt;", ">")
         .replace("&quot;", '"').replace("&#39;", "'").replace("&nbsp;", " "))
    return s.strip()


def blocks_of(body):
    blocks = []
    para = []
    fence = False
    i = 0
    lines = body.splitlines()

    def flush():
        nonlocal para
        if para:
            text = inline(" ".join(para))
            if text:
                blocks.append((2, text))
            para = []

    while i < len(lines):
        line = lines[i].rstrip()
        if line.startswith("```"):
            flush()
            fence = not fence
            i += 1
            continue
        if fence:
            if line.strip():
                para.append(line.strip())
            else:
                flush()
            i += 1
            continue
        if not line.strip():
            flush()
            i += 1
            continue
        if re.match(r"^#{2,3}\s", line):
            flush()
            level = 0 if line.startswith("## ") else 1
            blocks.append((level, inline(re.sub(r"^#{2,3}\s+", "", line))))
            i += 1
            continue
        if re.match(r"^[-*]\s+", line):
            flush()
            blocks.append((3, inline(re.sub(r"^[-*]\s+", "", line))))
            i += 1
            continue
        if re.match(r"^\d+\.\s+", line):
            flush()
            blocks.append((3, inline(line)))
            i += 1
            continue
        if line.startswith(">"):
            flush()
            blocks.append((4, inline(line.lstrip("> "))))
            i += 1
            continue
        if re.match(r"^---+$", line):
            flush()
            blocks.append((5, None))
            i += 1
            continue
        if line.startswith("|"):
            flush()
            rows = []
            while i < len(lines) and lines[i].lstrip().startswith("|"):
                cells = [c.strip() for c in lines[i].strip().strip("|").split("|")]
                if not all(re.match(r"^:?-{2,}:?$", c) for c in cells):
                    rows.append(cells)
                i += 1
            if rows:
                head = rows[0]
                for cells in rows[1:]:
                    if len(cells) >= 2:
                        blocks.append((2, inline(head[0] + ": " + cells[0]) + " - " + inline(" | ".join(cells[1:]))))
                    else:
                        blocks.append((2, inline(" | ".join(cells))))
            continue
        if line.lstrip().startswith("!["):
            i += 1
            continue
        para.append(line.strip())
        i += 1
    flush()
    return blocks


def load_pages():
    pages = []
    for name in sorted(os.listdir(SRC)):
        if not name.endswith(".md") or name == "README.md":
            continue
        path = os.path.join(SRC, name)
        text = open(path, encoding="utf-8", errors="replace").read()
        meta, body = front_matter(text)
        slug = name[:-3]
        section = meta.get("section", "help")
        try:
            order = int(meta.get("order", "999"))
        except ValueError:
            order = 999
        pages.append({
            "slug": slug,
            "title": meta.get("title", slug),
            "summary": meta.get("summary", ""),
            "section": section,
            "order": order,
            "blocks": blocks_of(body),
        })
    return pages


def sections():
    path = os.path.join(SRC, "sections.yml")
    out = []
    cur = None
    for line in open(path, encoding="utf-8"):
        m = re.match(r"^- id:\s*(\S+)", line)
        if m:
            cur = {"id": m.group(1), "title": m.group(1)}
            out.append(cur)
            continue
        m = re.match(r"^\s+title:\s*(.+)$", line)
        if m and cur is not None:
            cur["title"] = m.group(1).strip()
    return out


def cstr(s):
    return json.dumps(s, ensure_ascii=False)


def main():
    pages = load_pages()
    secs = sections()
    order = {s["id"]: i for i, s in enumerate(secs)}
    pages.sort(key=lambda p: (order.get(p["section"], 99), p["order"], p["slug"]))

    out = ["/* Generated by 3ds/tools/gen_manual.py from docs/manual/. Do not edit. */",
           "#ifndef POKEDAISY_MANUAL_DOCS_H",
           "#define POKEDAISY_MANUAL_DOCS_H",
           "",
           "struct pd_doc_block { int kind; const char *text; };",
           "struct pd_doc_page { const char *slug, *title, *summary, *section;",
           "                     const struct pd_doc_block *blocks; int block_count; };",
           "struct pd_doc_section { const char *id, *title; int first, count; };",
           ""]
    for p in pages:
        out.append("static const struct pd_doc_block PD_DOC_BLOCKS_%s[] = {" % p["slug"].replace("-", "_").upper())
        if not p["blocks"]:
            out.append('  {2, " "},')
        for kind, text in p["blocks"]:
            out.append("  {%d, %s}," % (kind, cstr(text) if text is not None else "0"))
        out.append("};")
        out.append("")

    out.append("static const struct pd_doc_page PD_DOC_PAGES[] = {")
    for p in pages:
        up = p["slug"].replace("-", "_").upper()
        out.append("  {%s, %s, %s, %s, PD_DOC_BLOCKS_%s, %d}," % (
            cstr(p["slug"]), cstr(p["title"]), cstr(p["summary"]), cstr(p["section"]), up, len(p["blocks"])))
    out.append("};")
    out.append("#define PD_DOC_PAGE_COUNT %d" % len(pages))
    out.append("")

    out.append("static const struct pd_doc_section PD_DOC_SECTIONS[] = {")
    idx = 0
    for s in secs:
        n = sum(1 for p in pages if p["section"] == s["id"])
        out.append("  {%s, %s, %d, %d}," % (cstr(s["id"]), cstr(s["title"]), idx, n))
        idx += n
    out.append("};")
    out.append("#define PD_DOC_SECTION_COUNT %d" % len(secs))
    out.append("")
    out.append("#endif")
    out.append("")

    open(OUT, "w", encoding="utf-8", newline="\n").write("\n".join(out))
    print("wrote %s: %d pages, %d sections, %d blocks" % (
        OUT, len(pages), len(secs), sum(len(p["blocks"]) for p in pages)))


if __name__ == "__main__":
    main()
