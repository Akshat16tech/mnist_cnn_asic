import re
def parse(path):
    t = open(path, errors='replace').read()
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S).replace('\\\n', ' ')
    T = re.findall(r'"[^"]*"|[{}();:,]|[^\s{}();:,"]+', t)
    def body(i):
        items = []
        while i < len(T) and T[i] != '}':
            name = T[i]; i += 1
            if i < len(T) and T[i] == ':':
                i += 1; v = []
                while i < len(T) and T[i] not in (';', '}'): v.append(T[i]); i += 1
                if i < len(T) and T[i] == ';': i += 1
                items.append(('attr', name, ' '.join(v).strip('"')))
            elif i < len(T) and T[i] == '(':
                i += 1; a = []
                while T[i] != ')': a.append(T[i]); i += 1
                i += 1; a = [x.strip().strip('"') for x in ''.join(a).split(',')]
                if i < len(T) and T[i] == '{':
                    sub, i = body(i + 1); i += 1; items.append(('group', name, a, sub))
                else:
                    if i < len(T) and T[i] == ';': i += 1
                    items.append(('cattr', name, a))
            else: i += 1
        return items, i
    return body(0)[0]
def attrs(items): return {x[1]: x[2] for x in items if x[0] == 'attr'}
def cattrs(items): return {x[1]: x[2] for x in items if x[0] == 'cattr'}
def groups(items, name=None): return [x for x in items if x[0] == 'group' and (name is None or x[1] == name)]
def nums(s): return [float(v) for v in re.findall(r'-?\d+(?:\.\d*)?(?:[eE][-+]?\d+)?', ' '.join(s) if isinstance(s, list) else s)]
