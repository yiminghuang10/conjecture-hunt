"""Parsing and printing of the prefix conjecture language of Duhamel & Cazenave.

A conjecture is "<= A B" (A <= B) where A, B are prefix expressions over:
  graph atoms : rank Adj, rank laplac Adj, large eigen Adj, large-2 eigen Adj,
                large eigen laplac Adj, large-2 eigen laplac Adj, sum eigen Adj,
                sum eigen laplac Adj, IndRand Adj, rad Adj, dia Adj
  binders     : max-v Adj <f(v)>       (max over vertices)
                max-v-u Adj <f(u,v)>   (max over edges uv)
  local atoms : degree v, temp v, degree u, temp u, weight u v
  operators   : + - * / ^ (binary), log sqrt (unary), constants 1 2
"""

BINARY = {'+', '-', '*', '/', '^'}
UNARY = {'log', 'sqrt'}

# canonical atom names
ATOM_OF = {
    ('rank', 'Adj'): 'rA',
    ('rank', 'laplac'): 'rL',
    ('large', 'eigen', 'Adj'): 'l1',
    ('large-2', 'eigen', 'Adj'): 'l2',
    ('large', 'eigen', 'laplac'): 'mu1',
    ('large-2', 'eigen', 'laplac'): 'mu2',
    ('sum', 'eigen', 'Adj'): 'sA',
    ('sum', 'eigen', 'laplac'): 'sL',
}
PRETTY = {'rA': 'rank(A)', 'rL': 'rank(L)', 'l1': 'λ1', 'l2': 'λ2', 'mu1': 'μ1',
          'mu2': 'μ2', 'sA': 'tr(A)', 'sL': 'tr(L)', 'R': 'Randić', 'rad': 'rad',
          'dia': 'diam', 'deg_v': 'deg(v)', 'deg_u': 'deg(u)', 'temp_v': 'temp(v)',
          'temp_u': 'temp(u)', 'w_uv': 'w(u,v)'}
GLOBAL_ATOMS = ['rA', 'rL', 'l1', 'l2', 'mu1', 'mu2', 'sA', 'sL', 'R', 'rad', 'dia']


class ParseError(Exception):
    pass


def parse(s):
    """Parse a conjecture line body '<= A B' -> ('<=', A, B). Expressions are tuples:
    ('const', value) | ('atom', name) | (op, child...) | ('maxv', body) | ('maxe', body)."""
    toks = s.split()
    pos = 0

    def expect(t):
        nonlocal pos
        if pos >= len(toks) or toks[pos] != t:
            raise ParseError(f'expected {t} at {pos} in {s!r}')
        pos += 1

    def matrix():
        # returns 'Adj' or 'laplac'
        nonlocal pos
        if toks[pos] == 'Adj':
            pos += 1
            return 'Adj'
        if toks[pos] == 'laplac':
            pos += 1
            expect('Adj')
            return 'laplac'
        raise ParseError(f'bad matrix at {pos} in {s!r}')

    def vertex():
        nonlocal pos
        t = toks[pos]
        if t not in ('u', 'v'):
            raise ParseError(f'expected vertex at {pos} in {s!r}')
        pos += 1
        return t

    def expr():
        nonlocal pos
        t = toks[pos]
        pos += 1
        if t in BINARY:
            a = expr()
            b = expr()
            return (t, a, b)
        if t in UNARY:
            return (t, expr())
        if t in ('1', '2'):
            return ('const', int(t))
        if t == 'rank':
            return ('atom', ATOM_OF[('rank', matrix())])
        if t in ('large', 'large-2', 'sum'):
            expect('eigen')
            return ('atom', ATOM_OF[(t, 'eigen', matrix())])
        if t == 'IndRand':
            expect('Adj')
            return ('atom', 'R')
        if t == 'rad':
            expect('Adj')
            return ('atom', 'rad')
        if t == 'dia':
            expect('Adj')
            return ('atom', 'dia')
        if t == 'max-v':
            expect('Adj')
            return ('maxv', expr())
        if t == 'max-v-u':
            expect('Adj')
            return ('maxe', expr())
        if t in ('degree', 'temp'):
            return ('atom', f'{"deg" if t == "degree" else "temp"}_{vertex()}')
        if t == 'weight':
            a = vertex()
            b = vertex()
            if {a, b} != {'u', 'v'}:
                return ('atom', f'w_{a}{b}')
            return ('atom', 'w_uv')
        raise ParseError(f'unknown token {t!r} in {s!r}')

    expect('<=')
    a = expr()
    b = expr()
    if pos != len(toks):
        raise ParseError(f'trailing tokens in {s!r}')
    return ('<=', a, b)


def load(path):
    """Yield (id, formula_string, extra) from a data file."""
    with open(path) as f:
        for line in f:
            parts = line.rstrip('\n').split(' : ')
            yield int(parts[0]), parts[1], (parts[2] if len(parts) > 2 else None)


def atoms(e, acc=None):
    if acc is None:
        acc = set()
    if e[0] == 'atom':
        acc.add(e[1])
    elif e[0] != 'const':
        for c in e[1:]:
            atoms(c, acc)
    return acc


def has_binder(e):
    if e[0] in ('maxv', 'maxe'):
        return True
    if e[0] in ('atom', 'const'):
        return False
    return any(has_binder(c) for c in e[1:])


def size(e):
    if e[0] in ('atom', 'const'):
        return 1
    return 1 + sum(size(c) for c in e[1:])


def infix(e):
    t = e[0]
    if t == 'const':
        return str(e[1])
    if t == 'atom':
        return PRETTY.get(e[1], e[1])
    if t == '<=':
        return f'{infix(e[1])} ≤ {infix(e[2])}'
    if t in BINARY:
        return f'({infix(e[1])} {t} {infix(e[2])})'
    if t in UNARY:
        return f'{t}({infix(e[1])})'
    if t == 'maxv':
        return f'max_v[{infix(e[1])}]'
    if t == 'maxe':
        return f'max_uv∈E[{infix(e[1])}]'
    raise ValueError(t)
