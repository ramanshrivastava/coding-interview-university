# Historical Timeline: Mini-CPython Development ↔ Python History

> **Mapping our learning journey to Python's evolution**

This timeline shows how each commit in our mini-CPython project corresponds to features and decisions made throughout Python's 30+ year history.

## 📅 Timeline Overview

```
1991 ────────── 1997 ──────── 2000 ──────── 2005 ──────── 2016 ──────── 2025
  │               │              │             │             │             │
Python 0.9      Python 1.5    Python 2.0   Python 2.5   Python 3.6    Python 3.13
  │               │              │             │             │             │
Tokenizer    Stack-based VM   GC added    AST added    Wordcode    Modern CPython
```

## 🌟 Python's Major Milestones

### Python 0.9.0 (February 1991)
**Creator**: Guido van Rossum at CWI, Netherlands
**Lines of Code**: ~5,000

**Key Features**:
- Basic tokenizer and parser
- Simple bytecode VM
- Core types: int, str, list, dict
- Functions and modules
- Exception handling

**Our Equivalent**: Phases 1-4 (MVP)

---

### Python 1.0 (January 1994)
**Lines of Code**: ~20,000

**Key Changes**:
- Stable bytecode format
- Lambda, map, filter, reduce
- Module system solidified

**Our Equivalent**: Phase 6 (Runtime integration)

---

### Python 1.5 (December 1997)
**Key Changes**:
- **Stack-based VM solidified** (the architecture we use!)
- Better package support
- Private variables (`__name`)

**Our Equivalent**: Phase 4 (Virtual Machine)

**Relevant Code**: `/home/user/cpython/Python/ceval.c` (from this era)

---

### Python 2.0 (October 2000)
**Lines of Code**: ~100,000

**Key Changes**:
- **Garbage collection** (cycle detection)
- List comprehensions
- Augmented assignment (+=, etc.)

**Relevant**:
- PEP 227 (nested scopes)
- PEP 255 (generators - 2001)

**Our Future**: Phase 2+ (Advanced features)

---

### Python 2.5 (September 2006)
**Key Changes**:
- **AST compilation** (replaced old parser)
- PEP 339: Design of the Compiler AST
- Conditional expressions (x if y else z)

**Our Equivalent**: Phase 2 (Parser with AST)

**Relevant Code**: `/home/user/cpython/Python/ast.c`

---

### Python 3.0 (December 2008)
**Key Changes**:
- Print became a function
- Integer division behavior changed
- Unicode by default

**Our Approach**: We follow Python 3 semantics

---

### Python 3.6 (December 2016)
**Key Changes**:
- **Wordcode format** (more efficient bytecode)
- PEP 509: Bytecode optimization
- Formatted string literals (f-strings)

**Our Equivalent**: Phase 3 (Compiler - we use simple bytecode though)

**Relevant**: `/home/user/cpython/Include/opcode.h`

---

### Python 3.9 (October 2020)
**Key Changes**:
- **PEG parser** (replaced LL(1))
- Faster CPython initiative begins

**Our Approach**: We use simpler recursive descent instead of PEG

---

### Python 3.11 (October 2022)
**Key Changes**:
- **Adaptive interpreter** (specializing bytecode)
- Faster tracebacks
- Exception groups

**For Reference**: Modern optimization techniques we skip in MVP

---

## 🗺️ Commit-to-History Mapping

### Phase 1: Tokenizer (Commits 1.1 - 1.4)

| Commit | Our Feature | Python Version | Year | Historical Context | CPython Commit |
|--------|-------------|----------------|------|--------------------|----------------|
| 1.1 | Basic integer tokenizer | Python 0.9.0 | 1991 | Guido's first tokenizer | Initial commit |
| 1.2 | Operators & string literals | Python 0.9.0 | 1991 | Core token types | Early development |
| 1.3 | Indentation-based syntax | Python 0.9.0 | 1991 | ABC language influence | [5a58aae](https://github.com/python/cpython/commit/5a58aae) |
| 1.4 | Comments & error handling | Python 1.0 | 1994 | Improved error messages | Various |

**Historical Note**: Python's indentation syntax was inspired by ABC language (1980s), where Guido worked. This was revolutionary - most languages used braces `{}`.

**Key Decision**: Indentation as syntax, not style
- **Rationale**: Enforces readable code
- **Trade-off**: Editor support needed
- **Impact**: Became Python's signature feature

---

### Phase 2: Parser (Commits 2.1 - 2.5)

| Commit | Our Feature | Python Version | Year | Historical Context | PEP |
|--------|-------------|----------------|------|-------------------|-----|
| 2.1 | AST node definitions | Python 2.5 | 2006 | Move to AST-based compilation | [PEP 339](https://peps.python.org/pep-0339/) |
| 2.2 | Expression parser (precedence climbing) | Python 0.9 | 1991 | Pratt parsing influence | N/A |
| 2.3 | Statement parser | Python 0.9 | 1991 | Core statement types | N/A |
| 2.4 | Control flow (if/while/for) | Python 0.9 | 1991 | From ABC language | N/A |
| 2.5 | Function definitions & calls | Python 0.9 | 1991 | First-class functions | N/A |

**Historical Note**: Python used parse trees until 2006! Then moved to AST for:
- Better optimization opportunities
- Cleaner compiler design
- Easier to maintain

**We start with AST** because it's the modern approach.

**Key Decision**: AST vs Parse Tree
- **Modern CPython**: AST (since Python 2.5)
- **Our approach**: Start with AST
- **Rationale**: Cleaner, easier to work with

---

### Phase 3: Compiler (Commits 3.1 - 3.4)

| Commit | Our Feature | Python Version | Year | Historical Context | PEP |
|--------|-------------|----------------|------|-------------------|-----|
| 3.1 | Symbol table & scope analysis | Python 2.1 | 2001 | Nested scopes added | [PEP 227](https://peps.python.org/pep-0227/) |
| 3.2 | Bytecode instruction set | Python 1.5 | 1997 | Stable bytecode format | N/A |
| 3.3 | Expression compilation | Python 0.9 | 1991 | Original code generator | N/A |
| 3.4 | Control flow & jumps | Python 0.9 | 1991 | Basic block construction | N/A |

**Historical Note**: Nested scopes were controversial! PEP 227 (2000) took months of debate.

**Evolution of Scopes**:
1. **Python 0.9**: Only local and global
2. **Python 2.1**: Added nested scopes (closures)
3. **Python 3.0**: nonlocal keyword added

**Our Approach**: Start simple (local/global), add closures in Phase 2+

**Key Decision**: Bytecode format
- **Python 1.5-3.5**: 1-3 bytes per instruction
- **Python 3.6+**: Wordcode (2 bytes always)
- **Our approach**: Simple 2-byte format
- **Rationale**: Easier to implement

---

### Phase 4: Virtual Machine (Commits 4.1 - 4.4)

| Commit | Our Feature | Python Version | Year | Historical Context | Optimization |
|--------|-------------|----------------|------|-------------------|--------------|
| 4.1 | Stack machine & arithmetic | Python 0.9 | 1991 | Original VM design | N/A |
| 4.2 | Variables & namespaces | Python 0.9 | 1991 | Dict-based namespaces | N/A |
| 4.3 | Control flow execution | Python 1.5 | 1997 | Jump instruction optimization | Computed goto |
| 4.4 | Function calls & frames | Python 0.9 | 1991 | Call stack design | N/A |

**Historical Note**: Python's VM is a **stack machine** (not register-based like Lua).

**Why Stack-Based?**
- **Simpler to implement** (1991 constraint)
- **Easier to optimize** bytecode
- **Better for dynamic typing**

**VM Evolution**:
1. **Python 0.9**: Basic stack machine
2. **Python 1.5**: Computed gotos (GCC extension)
3. **Python 3.11**: Adaptive specialization
4. **Python 3.13**: JIT experimentation

**Our Approach**: Classic stack machine (pre-3.11 style)

**Key Decision**: Computed goto vs switch
- **CPython**: Computed goto (faster)
- **Our approach**: switch statement (portable)
- **Trade-off**: ~10% slower, but works everywhere

---

### Phase 5: Object System (Commits 5.1 - 5.3)

| Commit | Our Feature | Python Version | Year | Historical Context | PEP |
|--------|-------------|----------------|------|-------------------|-----|
| 5.1 | Base object & type system | Python 2.2 | 2001 | New-style classes | [PEP 252](https://peps.python.org/pep-0252/)/[253](https://peps.python.org/pep-0253/) |
| 5.2 | Integer & string objects | Python 0.9 | 1991 | Core object types | N/A |
| 5.3 | List & dict objects | Python 0.9 | 1991 | Collections added | N/A |

**Historical Note**: Python underwent a **massive object system redesign** in Python 2.2!

**Object System Evolution**:
1. **Python 0.9-2.1**: "Classic classes"
   - Types and classes were different
   - `type(x)` vs `x.__class__`

2. **Python 2.2+**: "New-style classes"
   - Everything inherits from `object`
   - Unified type/class
   - Descriptors, properties, `__slots__`

3. **Python 3.0**: All classes are new-style

**Our Approach**: Start with simple objects, model after new-style

**Key Decision**: Slots (vtable) approach
- **CPython**: ~70 slots per type (tp_add, tp_str, etc.)
- **Our approach**: ~20 essential slots
- **Rationale**: Cover 90% of use cases with 20% of complexity

---

### Phase 6: Runtime (Commits 6.1 - 6.3)

| Commit | Our Feature | Python Version | Year | Historical Context | PEP |
|--------|-------------|----------------|------|-------------------|-----|
| 6.1 | Memory management (refcounting) | Python 0.9 | 1991 | Original memory model | N/A |
| 6.2 | REPL implementation | Python 1.0 | 1994 | Interactive mode | N/A |
| 6.3 | Error handling & traceback | Python 0.9 | 1991 | Exception mechanism | N/A |

**Historical Note**: Python combined **reference counting + garbage collection**

**Memory Management Evolution**:
1. **Python 0.9-1.5**: Reference counting only
   - **Problem**: Circular references leak memory

2. **Python 2.0**: Added GC for cycles
   - PEP 203 (2000)
   - Generational GC

3. **Python 3.4+**: PEP 442 (safe finalization)

**Our Approach**: Start with refcounting, add GC in Phase 2+

**Key Decision**: Simple refcounting
- **CPython**: Refcounting + generational GC
- **Our approach**: Refcounting only (MVP)
- **Trade-off**: May leak with cycles, but simpler

---

## 🎯 Learning from History

### Design Patterns That Lasted

**1. Stack-Based VM** (1991 - present)
- Simple and effective
- Easy to debug
- Works well with dynamic typing

**2. Dict-Based Namespaces** (1991 - present)
- Flexible
- Dynamic attribute access
- Performance improved over time

**3. Reference Counting** (1991 - present)
- Deterministic cleanup
- Predictable memory usage
- Good for C interop

### Design Changes

**1. Parse Tree → AST** (2006, Python 2.5)
- **Why**: Cleaner compiler, better optimization
- **Impact**: Easier to add features
- **Lesson**: Abstractions improve over time

**2. Classic → New-Style Classes** (2001, Python 2.2)
- **Why**: Unify types and classes
- **Impact**: More powerful object model
- **Lesson**: Consistency is important

**3. LL(1) → PEG Parser** (2020, Python 3.9)
- **Why**: Remove grammar restrictions
- **Impact**: Can add new syntax more easily
- **Lesson**: Tools evolve with needs

### Lessons for Our Implementation

1. **Start simple**: Python 0.9 was 5,000 lines. Ours is similar.
2. **Core design is stable**: Stack VM from 1991 still used
3. **Optimizations come later**: Correctness first
4. **Don't fear changes**: Python 2.2 object redesign was worth it
5. **Learn from history**: Understand why decisions were made

## 📚 Key PEPs Referenced in Our Journey

| PEP | Title | Year | Relevant Phase |
|-----|-------|------|----------------|
| [227](https://peps.python.org/pep-0227/) | Statically Nested Scopes | 2000 | Phase 3 |
| [255](https://peps.python.org/pep-0255/) | Simple Generators | 2001 | Phase 2+ |
| [339](https://peps.python.org/pep-0339/) | Design of the Compiler AST | 2005 | Phase 2 |
| [509](https://peps.python.org/pep-0509/) | Add a private version to dict | 2016 | Phase 5 |
| [252](https://peps.python.org/pep-0252/)/[253](https://peps.python.org/pep-0253/) | Making Types Look More Like Classes | 2001 | Phase 5 |
| [442](https://peps.python.org/pep-0442/) | Safe object finalization | 2013 | Phase 6 |

## 🔗 Historical Commits in CPython

### Foundational Commits

```bash
# First commit (1990!)
git log --reverse --oneline | head -1
# 7f777ed Add first version

# Introduction of AST
git log --grep="PEP 339" --oneline
# Find commits related to AST addition

# Wordcode format
git log --grep="PEP 509" --oneline
```

### To Explore

```bash
cd /home/user/cpython

# See Python 0.9.0 era
git log --until="1991-12-31" --oneline

# See when AST was added
git log --grep="AST" --since="2005-01-01" --until="2007-01-01"

# See bytecode evolution
git log Include/opcode.h
```

## 📖 Further Reading

### Books
- **"CPython Internals"** by Anthony Shaw (2021) - Modern deep dive
- **"Python Essential Reference"** by David Beazley - Historical context

### Papers
- **"The Python Language Reference"** - Official spec
- **"A Brief History of Python"** by Guido van Rossum
- **"The Making of Python"** - Guido's blog posts

### Videos
- **"Keynote: CPython Internals"** by Guido van Rossum (PyCon 2013)
- **"Python Epiphanies"** by Stuart Williams (PyCon 2018)

---

**Next**: Read [REFERENCES.md](REFERENCES.md) for complete CPython source mapping 🚀
