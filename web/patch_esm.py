#!/usr/bin/env python3
"""Work around an Emscripten 7.0.x legacy-GL bug.

The generated JS assigns GLImmediate.matrixLib before `var GLImmediate = {...}`
is evaluated, which throws "Cannot set properties of undefined".
This moves the object into an Object.assign after creating a placeholder.
"""
import sys

def find_close(s, open_idx):
    depth = 0
    k = open_idx
    n = len(s)
    while k < n:
        c = s[k]
        if c in ('"', "'", '`'):
            q = c
            k += 1
            while k < n:
                if s[k] == '\\':
                    k += 2
                    continue
                if s[k] == q:
                    break
                k += 1
        elif c == '/' and k + 1 < n and s[k + 1] == '/':
            k = s.find('\n', k)
            if k < 0:
                break
            continue
        elif c == '/' and k + 1 < n and s[k + 1] == '*':
            k = s.find('*/', k + 2) + 2
            continue
        elif c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                return k
        k += 1
    raise SystemExit('closing brace not found')

path = sys.argv[1]
src = open(path).read()
if 'GLImmediate.matrixLib' not in src:
    print('nothing to patch')
    sys.exit(0)

marker = 'var GLImmediate = {' if 'var GLImmediate = {' in src else 'var GLImmediate={'
i = src.find(marker)
if i < 0:
    print('GLImmediate definition not found; no patch needed')
    sys.exit(0)
k0 = src.find('GLImmediate.matrixLib')
if k0 < 0:
    print('no matrixLib assignment; no patch needed')
    sys.exit(0)
if k0 > i:
    print('ordering is already correct; no patch needed')
    sys.exit(0)
j = i + marker.index('{')
end = find_close(src, j)
new = src[:i] + 'Object.assign(GLImmediate,' + src[j:end + 1] + ')' + src[end + 1:]
k = new.find('GLImmediate.matrixLib')
if k < 0:
    raise SystemExit('matrixLib assignment not found')
new = new[:k] + 'var GLImmediate={};' + new[k:]
open(path, 'w').write(new)
print('patched', path)
