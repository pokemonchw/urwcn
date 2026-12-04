#!/usr/bin/env python3
"""Extract original resource fields whose Chinese display order differs."""
import collections
import json
import re
from pathlib import Path

root = Path(__file__).resolve().parent.parent
entries = json.loads((root / 'translations/messages/selected-templates.zh-CN.json').read_text())['entries']
tag = re.compile(r'<[^<>]+>')
unit = re.compile(r'\[[^\[\]]*\]|\{[^{}]*\}|<[^<>]+>')
rows = {}
for entry in entries:
    source, target = entry['source'], entry['target']
    if tag.findall(source) == tag.findall(target):
        continue
    original = list(unit.finditer(source))
    displayed = unit.findall(target)
    slots = collections.defaultdict(list)
    for i, value in enumerate(displayed, 1):
        slots[value].append(i)
    uses = collections.defaultdict(int)
    parts = []
    cursor = 0
    for match in original:
        value = match.group()
        index = slots[value][uses[value]]
        uses[value] += 1
        parts.append((index, source[cursor:match.start()]))
        cursor = match.end()
    rows[(entry['key'], source)] = (displayed, parts)

quote = lambda value: json.dumps(value, ensure_ascii=False)
lines = ['// Generated from the native resource and selected Chinese template.\n']
for (key, source), (displayed, parts) in sorted(rows.items()):
    order = ','.join(quote(value) for value in displayed)
    native = ','.join('{%d,%s}' % (index, quote(before)) for index, before in parts)
    lines.append('{%s,%s,{%s},{%s}},\n' % (quote(key), quote(source), order, native))
(root / 'modules/adapter/windows_message_reordered_templates.inc').write_text(''.join(lines))
print(f'Extracted {len(rows)} reordered native resource templates.')
