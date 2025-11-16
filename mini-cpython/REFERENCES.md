# CPython Source References & Learning Resources

> **Complete mapping of CPython source files, PEPs, and learning materials**

All CPython references point to: `/home/user/cpython/`

## 📂 CPython Source Code Organization

### Overview
```
cpython/
├── Include/           # Header files (.h)
│   ├── cpython/       # Internal CPython headers
│   └── internal/      # Private internal headers
├── Objects/           # Object implementations
├── Parser/            # Tokenizer and parser
├── Python/            # Core runtime
├── Lib/               # Standard library (Python)
├── Modules/           # Built-in modules (C)
├── Programs/          # Main programs (python executable)
└── Tools/             # Development tools
```

---

## 🔍 Phase-by-Phase Source References

### Phase 1: Tokenizer

#### Core Files

**Main Implementation**:
- `/home/user/cpython/Parser/lexer/lexer.c` (~2,000 lines)
  - **Key functions**:
    - `tok_get()` (line ~457): Main tokenization loop
    - `tok_nextc()` (line ~234): Get next character
    - `tok_backup()` (line ~256): Putback character
    - `indenterror()` (line ~789): Handle indentation errors

**Headers**:
- `/home/user/cpython/Include/cpython/pyerrors.h`
  - Token error definitions
- `/home/user/cpython/Parser/lexer/state.h`
  - Tokenizer state structure

**Token Definitions**:
- `/home/user/cpython/Grammar/Tokens` (~100 lines)
  - All token types defined here
  - Used to generate token.h

```bash
# View token definitions
cat /home/user/cpython/Grammar/Tokens

# Example output:
# NAME
# NUMBER
# STRING
# NEWLINE
# INDENT
# DEDENT
# ...
```

#### Key Concepts to Study

1. **State Machine Design**:
   - Lines 400-600 in lexer.c
   - How indentation stack works
   - Handling quotes and escape sequences

2. **Error Recovery**:
   - Lines 789-850 in lexer.c
   - How CPython reports helpful error messages

3. **Unicode Handling** (we skip this):
   - Lines 234-300 in lexer.c
   - How CPython handles UTF-8, UTF-16, etc.

#### Related Tests
- `/home/user/cpython/Lib/test/test_tokenize.py`
  - Comprehensive tokenizer tests
  - Good examples of edge cases

---

### Phase 2: Parser

#### Core Files

**PEG Parser** (modern, Python 3.9+):
- `/home/user/cpython/Parser/pegen.c` (~3,000 lines)
  - PEG parser implementation
  - **We don't use PEG** - too complex for learning

**AST Construction**:
- `/home/user/cpython/Python/ast.c` (~6,000 lines)
  - **Key functions**:
    - `ast_for_stmt()` (line ~3200): Parse statements
    - `ast_for_expr()` (line ~2800): Parse expressions
    - `ast_for_testlist()` (line ~2300): Parse test lists

**AST Definitions**:
- `/home/user/cpython/Parser/Python.asdl` (~200 lines)
  - **CRUCIAL FILE**: Defines all AST node types
  - Written in ASDL (Abstract Syntax Description Language)

```bash
# View AST node definitions
cat /home/user/cpython/Parser/Python.asdl

# Example:
# stmt = FunctionDef(identifier name, arguments args,
#                    stmt* body, expr* decorator_list, ...)
#      | Return(expr? value)
#      | Assign(expr* targets, expr value)
#      | ...
```

**Generated Headers**:
- `/home/user/cpython/Include/internal/pycore_ast.h` (generated from .asdl)
  - C structures for AST nodes

#### Key Concepts to Study

1. **AST vs Parse Tree**:
   - Lines 1-100 in ast.c (comments explain design)
   - Why Python chose AST

2. **Operator Precedence**:
   - Lines 2800-3000 in ast.c
   - How expressions are structured

3. **Grammar Definition**:
   - `/home/user/cpython/Grammar/python.gram` (~600 lines)
   - PEG grammar specification
   - **Study for understanding**, even though we use recursive descent

#### Related Tests
- `/home/user/cpython/Lib/test/test_ast.py`
  - AST manipulation tests
- `/home/user/cpython/Lib/test/test_parser.py`
  - Parser tests

---

### Phase 3: Compiler

#### Core Files

**Code Generation**:
- `/home/user/cpython/Python/codegen.c` (~1,500 lines)
  - **Key functions**:
    - `codegen_visit_stmt()` (line ~500): Compile statements
    - `codegen_visit_expr()` (line ~800): Compile expressions
    - `codegen_addop()` (line ~200): Emit instruction

**Symbol Table**:
- `/home/user/cpython/Python/symtable.c` (~1,200 lines)
  - **Key functions**:
    - `symtable_visit_stmt()` (line ~400): Analyze statement
    - `symtable_new_scope()` (line ~250): Create new scope
    - `symtable_lookup()` (line ~180): Look up symbol

**Bytecode Assembly**:
- `/home/user/cpython/Python/assemble.c` (~800 lines)
  - **Key functions**:
    - `assemble()` (line ~300): Main assembly function
    - `stackdepth()` (line ~150): Calculate stack depth
    - `resolve_jumps()` (line ~200): Fix jump targets

**Opcode Definitions**:
- `/home/user/cpython/Include/opcode.h` (~200 lines)
  - All bytecode opcodes defined
  - **ESSENTIAL REFERENCE**

```bash
# View all opcodes
cat /home/user/cpython/Include/opcode.h | grep "^#define"

# Example:
# #define POP_TOP                   1
# #define ROT_TWO                   2
# #define ROT_THREE                 3
# #define DUP_TOP                   4
# #define BINARY_ADD               23
# ...
```

**Opcode Metadata**:
- `/home/user/cpython/Lib/opcode.py`
  - Python version of opcode definitions
  - Has helpful comments

#### Key Concepts to Study

1. **Scope Analysis**:
   - Lines 1-500 in symtable.c
   - How Python determines variable scopes

2. **Code Generation Patterns**:
   - Lines 500-1000 in codegen.c
   - How different AST nodes → bytecode

3. **Jump Patching**:
   - Lines 200-400 in assemble.c
   - How forward jumps are resolved

#### Related Tests
- `/home/user/cpython/Lib/test/test_compile.py`
  - Compilation tests
- `/home/user/cpython/Lib/test/test_symtable.py`
  - Symbol table tests

---

### Phase 4: Virtual Machine

#### Core Files

**Main Evaluation Loop**:
- `/home/user/cpython/Python/ceval.c` (~5,000 lines)
  - **MOST IMPORTANT FILE FOR VM**
  - **Key functions**:
    - `_PyEval_EvalFrameDefault()` (line ~1500): Main eval loop
    - `call_function()` (line ~4500): Function calls
    - `import_name()` (line ~5200): Import handling

```c
// The heart of Python - around line 1500 in ceval.c
for (;;) {
    switch (opcode) {
        case LOAD_FAST: {
            // Load local variable
            break;
        }
        case BINARY_ADD: {
            // Add two objects
            break;
        }
        // ... ~100 more opcodes
    }
}
```

**Frame Objects**:
- `/home/user/cpython/Include/cpython/pyframe.h`
  - Frame structure definition
- `/home/user/cpython/Objects/frameobject.c` (~1,200 lines)
  - Frame object implementation

**Code Objects**:
- `/home/user/cpython/Include/cpython/code.h`
  - Code object structure
- `/home/user/cpython/Objects/codeobject.c` (~1,500 lines)
  - Code object implementation

#### Key Concepts to Study

1. **The Evaluation Loop**:
   - Lines 1500-4000 in ceval.c
   - Main switch statement
   - Stack manipulation macros

2. **Stack Management**:
   - Lines 100-200 in ceval.c
   - PUSH(), POP(), TOP() macros
   - Stack overflow checks

3. **Function Call Protocol**:
   - Lines 4500-5000 in ceval.c
   - How arguments are passed
   - Frame creation and cleanup

4. **Computed Goto** (optimization):
   - Lines 1400-1500 in ceval.c
   - GCC extension for faster dispatch
   - **We use switch instead**

#### Stack Manipulation Macros
```c
// From ceval.c, around line 100
#define PUSH(v)                stack_pointer++; stack_pointer[-1] = (v)
#define POP()                  (*--stack_pointer)
#define TOP()                  (stack_pointer[-1])
#define SECOND()               (stack_pointer[-2])
#define SET_TOP(v)             (stack_pointer[-1] = (v))
```

#### Related Tests
- `/home/user/cpython/Lib/test/test_ceval.py`
  - Eval tests

---

### Phase 5: Object System

#### Core Files

**Base Object**:
- `/home/user/cpython/Objects/object.c` (~2,500 lines)
  - **Key functions**:
    - `PyObject_Init()` (line ~200): Initialize object
    - `PyObject_Call()` (line ~400): Call object
    - `PyObject_Str()` (line ~600): String representation
    - `PyObject_GetAttr()` (line ~800): Get attribute

**Type Object**:
- `/home/user/cpython/Objects/typeobject.c` (~9,000 lines!)
  - **Huge and complex**
  - Type system implementation
  - Descriptor protocol
  - **Skim, don't deep dive initially**

**Object Header**:
- `/home/user/cpython/Include/object.h` (~500 lines)
  - PyObject structure definition
  - **ESSENTIAL**

```c
// From object.h
typedef struct _object {
    Py_ssize_t ob_refcnt;    // Reference count
    PyTypeObject *ob_type;    // Type pointer
} PyObject;

// Variable-size objects
typedef struct {
    PyObject ob_base;
    Py_ssize_t ob_size;      // Number of items
} PyVarObject;
```

**Type Structure**:
- `/home/user/cpython/Include/cpython/object.h`
  - PyTypeObject definition
  - ~70 function pointers (slots)

```c
// Simplified PyTypeObject (actual is much larger)
typedef struct _typeobject {
    const char *tp_name;              // Type name
    Py_ssize_t tp_basicsize;          // Size of instances

    // Slot functions
    destructor tp_dealloc;
    printfunc tp_print;
    getattrfunc tp_getattr;
    // ... ~70 more slots

    binaryfunc tp_add;                // __add__
    binaryfunc tp_subtract;           // __sub__
    // ...
} PyTypeObject;
```

#### Specific Object Types

**Integer**:
- `/home/user/cpython/Objects/longobject.c` (~5,000 lines)
  - Arbitrary precision integers
  - **Complex** - implements big integer arithmetic
  - **For learning**: Focus on structure, skip algorithms

**String**:
- `/home/user/cpython/Objects/unicodeobject.c` (~15,000 lines!)
  - **Huge** - Unicode is complex
  - **For learning**: Understand PyUnicodeObject structure

**List**:
- `/home/user/cpython/Objects/listobject.c` (~3,000 lines)
  - **GREAT FILE TO STUDY**
  - Dynamic array implementation
  - Resizing strategy

**Dictionary**:
- `/home/user/cpython/Objects/dictobject.c` (~5,000 lines)
  - **EXCELLENT FILE TO STUDY**
  - Hash table implementation
  - Open addressing
  - Key lookup, insertion, deletion

#### Key Concepts to Study

1. **Object Layout**:
   - Lines 1-200 in object.h
   - How all objects share common header

2. **Type Slots**:
   - Lines 1-500 in cpython/object.h
   - How operations dispatch through types

3. **List Resizing**:
   - Lines 50-150 in listobject.c
   - Growth strategy: `new_allocated = (newsize >> 3) + (newsize < 9 ? 3 : 6) + newsize`

4. **Dict Hash Table**:
   - Lines 300-800 in dictobject.c
   - Probe sequence
   - Collision resolution

#### Related Tests
- `/home/user/cpython/Lib/test/test_int.py`
- `/home/user/cpython/Lib/test/test_str.py`
- `/home/user/cpython/Lib/test/test_list.py`
- `/home/user/cpython/Lib/test/test_dict.py`

---

### Phase 6: Runtime & Memory Management

#### Core Files

**Memory Management**:
- `/home/user/cpython/Objects/obmalloc.c` (~2,500 lines)
  - CPython's memory allocator
  - **Complex** - custom allocator
  - **For learning**: Use standard malloc/free

**Garbage Collection**:
- `/home/user/cpython/Modules/gcmodule.c` (~2,000 lines)
  - Generational garbage collector
  - Cycle detection
  - **For Phase 2+**

**Reference Counting**:
- Macros in `/home/user/cpython/Include/object.h`

```c
// From object.h
#define Py_INCREF(op) ((void)(((PyObject*)(op))->ob_refcnt++))

#define Py_DECREF(op)                                   \
    do {                                                \
        PyObject *_py_decref_tmp = (PyObject *)(op);    \
        if (--(_py_decref_tmp)->ob_refcnt == 0)         \
            _Py_Dealloc(_py_decref_tmp);                \
    } while (0)
```

**REPL**:
- `/home/user/cpython/Python/pythonrun.c` (~1,500 lines)
  - Main REPL implementation
  - `PyRun_InteractiveLoop()` (line ~300)

**Error Handling**:
- `/home/user/cpython/Python/errors.c` (~1,500 lines)
  - Exception setting and getting
  - Traceback generation

**Traceback**:
- `/home/user/cpython/Objects/traceback.c` (~800 lines)
  - Stack trace formatting

#### Key Concepts to Study

1. **Reference Counting Discipline**:
   - Every function that returns PyObject* must document ownership
   - "Borrowed" vs "new" references

2. **REPL Loop**:
   - Lines 200-500 in pythonrun.c
   - Read → Parse → Compile → Execute

3. **Exception Mechanism**:
   - Lines 100-400 in errors.c
   - Thread-local exception state
   - Propagation through call stack

---

## 📋 Python Enhancement Proposals (PEPs)

### Essential PEPs for This Project

#### Language Design
- **[PEP 8](https://peps.python.org/pep-0008/)** - Style Guide for Python Code
  - Not directly relevant, but good to know

- **[PEP 20](https://peps.python.org/pep-0020/)** - The Zen of Python
  - Philosophy behind Python's design

#### Compilation & Execution
- **[PEP 339](https://peps.python.org/pep-0339/)** - Design of the Compiler AST (2005)
  - **MUST READ** for Phase 2
  - Why Python uses AST
  - Design decisions

- **[PEP 509](https://peps.python.org/pep-0509/)** - Add a private version to dict (2016)
  - Wordcode format motivation
  - Relevant for Phase 3

#### Scoping & Closures
- **[PEP 227](https://peps.python.org/pep-0227/)** - Statically Nested Scopes (2000)
  - **MUST READ** for understanding scopes
  - Why nested scopes were added
  - Impact on compilation

#### Object Model
- **[PEP 252](https://peps.python.org/pep-0252/)** - Making Types Look More Like Classes (2001)
  - New-style classes design

- **[PEP 253](https://peps.python.org/pep-0253/)** - Subtyping Built-in Types (2001)
  - Complements PEP 252
  - **MUST READ** for Phase 5

#### Memory Management
- **[PEP 442](https://peps.python.org/pep-0442/)** - Safe object finalization (2013)
  - How finalizers work with GC
  - Relevant for Phase 6

#### Parser Evolution
- **[PEP 617](https://peps.python.org/pep-0617/)** - New PEG parser (2020)
  - Why Python moved to PEG
  - **For reference** - we don't use PEG

### Other Relevant PEPs

- **[PEP 255](https://peps.python.org/pep-0255/)** - Simple Generators (2001)
- **[PEP 3100](https://peps.python.org/pep-3100/)** - Miscellaneous Python 3.0 Plans
- **[PEP 3131](https://peps.python.org/pep-3131/)** - Supporting Non-ASCII Identifiers

---

## 📚 Learning Resources

### Official Documentation

**Python Language Reference**:
- https://docs.python.org/3/reference/
- Grammar specification
- Data model
- Execution model

**Python Developer's Guide**:
- https://devguide.python.org/
- How to contribute to CPython
- Internals explained

**C API Documentation**:
- https://docs.python.org/3/c-api/
- How to write C extensions
- Object protocols

### Books

**"CPython Internals: Your Guide to the Python 3 Interpreter"** by Anthony Shaw (2021)
- **BEST BOOK** for learning CPython
- Covers tokenizer, parser, compiler, VM, objects
- Includes exercises

**"Python Essential Reference"** by David Beazley (4th ed, 2009)
- Deep reference for Python
- Some internals discussion

**"Compilers: Principles, Techniques, and Tools"** by Aho, Sethi, Ullman (Dragon Book)
- Classic compiler textbook
- Relevant for Phases 2-3

**"Crafting Interpreters"** by Robert Nystrom (2021)
- **EXCELLENT** for learning interpreters
- Different language (Lox), but same concepts
- Available free online: https://craftinginterpreters.com/

### Articles & Blog Posts

**Guido's Blog**:
- https://neopythonic.blogspot.com/
- Historical context from Python's creator

**Real Python - CPython Internals**:
- https://realpython.com/cpython-source-code-guide/
- Gentle introduction

**Python Behind the Scenes**:
- https://tenthousandmeters.com/tag/python-behind-the-scenes/
- Excellent series on Python internals

### Videos

**"Modern Python Internals"** by Anthony Shaw (PyCon 2020)
- Overview of CPython architecture
- https://www.youtube.com/watch?v=QU158nGABxI

**"CPython Internals"** by Philip Guo (PyCon 2014)
- Visualizing code execution
- http://pgbovine.net/cpython-internals.htm

**"Inside the Python GIL"** by David Beazley (PyCon 2010)
- Deep dive into GIL
- Advanced topic

### Tools

**dis - Disassembler**:
```python
import dis

def add(a, b):
    return a + b

dis.dis(add)
# Shows bytecode for function
```

**ast - Abstract Syntax Trees**:
```python
import ast

code = "x = 1 + 2"
tree = ast.parse(code)
print(ast.dump(tree, indent=2))
# Shows AST structure
```

**pdb - Python Debugger**:
- Built-in debugger
- Can inspect frames, bytecode

---

## 🛠️ How to Use These References

### When Working on a Phase

1. **Read the ADR first**
   - Get high-level understanding

2. **Skim the relevant CPython file**
   - Don't try to understand everything
   - Look for key functions

3. **Read the PEP** (if applicable)
   - Understand the "why"

4. **Implement your version**
   - Start simple
   - Test frequently

5. **Compare with CPython**
   - What's different?
   - Why is it different?

6. **Complete the checkpoint**
   - Verify understanding

### Navigating CPython Source

```bash
cd /home/user/cpython

# Find a function
grep -rn "tok_get" Parser/

# See file structure
find Parser/ -name "*.c" -o -name "*.h"

# Count lines
wc -l Parser/lexer/lexer.c

# View specific lines
sed -n '457,500p' Parser/lexer/lexer.c

# Search for a concept
grep -rn "INDENT" Parser/ | head -20
```

### Using git to Understand History

```bash
cd /home/user/cpython

# See when a file was last changed
git log --oneline Parser/lexer/lexer.c | head -5

# See a specific commit
git show <commit-hash>

# Find when a feature was added
git log --grep="AST" --oneline

# See evolution of a function
git log -p -S "tok_get" Parser/lexer/lexer.c
```

---

## 📊 Code Size Comparison

| Component | CPython | Mini-CPython (Target) | Ratio |
|-----------|---------|----------------------|-------|
| Tokenizer | 2,000 | 500 | 4:1 |
| Parser | 6,000 | 1,200 | 5:1 |
| Compiler | 3,500 | 1,500 | 2.3:1 |
| VM | 5,000 | 1,800 | 2.8:1 |
| Objects | 50,000+ | 1,000 | 50:1 |
| **Total** | ~400,000 | ~6,800 | 60:1 |

**Our mini version is ~1.7% the size of CPython!**

---

## 🎯 Quick Reference

### Most Important Files to Study

1. `/home/user/cpython/Parser/lexer/lexer.c` - Tokenizer
2. `/home/user/cpython/Parser/Python.asdl` - AST definitions
3. `/home/user/cpython/Include/opcode.h` - Bytecode opcodes
4. `/home/user/cpython/Python/ceval.c` - Virtual machine
5. `/home/user/cpython/Include/object.h` - Object model
6. `/home/user/cpython/Objects/listobject.c` - Example object type
7. `/home/user/cpython/Objects/dictobject.c` - Hash table implementation

### Most Important PEPs to Read

1. [PEP 339](https://peps.python.org/pep-0339/) - AST design
2. [PEP 227](https://peps.python.org/pep-0227/) - Nested scopes
3. [PEP 252](https://peps.python.org/pep-0252/)/[253](https://peps.python.org/pep-0253/) - Type system

### Most Useful Commands

```bash
# View an opcode's implementation
grep -A 20 "case LOAD_FAST:" /home/user/cpython/Python/ceval.c

# See all opcodes
cat /home/user/cpython/Include/opcode.h | grep "^#define"

# Disassemble Python code
python3 -m dis examples/simple.py

# View AST
python3 -m ast examples/simple.py
```

---

**Next**: Start implementing! Go to [src/lexer/README.md](src/lexer/README.md) 🚀
