# Mini-CPython: A Learning-Focused Python Interpreter

> **Learn by building**: A historically-grounded, reasoning-based implementation of a Python interpreter from scratch

## 🎯 Project Overview

This project implements a minimal Python interpreter in C, designed specifically for deep learning about:
- How programming languages work internally
- CPython's architecture and design decisions
- Compilation pipeline: Source → Tokens → AST → Bytecode → Execution
- Virtual machine design and execution
- Object systems and memory management

**Target**: 5,000-10,000 lines of C (vs CPython's ~400,000 lines)

## 🏗️ Architecture

```
Python Source Code
       ↓
  TOKENIZER      (300-500 lines)   - Phase 1
       ↓
  PARSER         (1,000-2,000)     - Phase 2
       ↓
  AST
       ↓
  COMPILER       (2,000-3,000)     - Phase 3
  ├─ Symbol Table
  ├─ Code Generator
  └─ Bytecode Assembler
       ↓
  Bytecode
       ↓
  VIRTUAL MACHINE (1,500-2,500)    - Phase 4
       ↓
  Results
```

## 📚 Learning Approach

### What Makes This Different?

1. **Architecture Decision Records (ADRs)**: Every design decision is documented with rationale, alternatives, and trade-offs
2. **Historical Context**: Each commit maps to Python's evolution (Python 0.9.0 → 3.x)
3. **CPython Comparisons**: Side-by-side analysis of mini vs real implementation
4. **Learning Checkpoints**: Quizzes, exercises, and challenges after each phase
5. **Interactive Tools**: Bytecode visualizer, debugger, profiler

### Philosophy

- **Reasoning-based**: Understand *why*, not just *what*
- **Incremental**: Each commit is a working state
- **Referenced**: Every decision links to CPython source and PEPs
- **Practical**: Build real tools to explore the implementation

## 🗺️ Phased Implementation

| Phase | Component | Commits | Lines | Status |
|-------|-----------|---------|-------|--------|
| 1 | Tokenizer | 4 | ~500 | 🚧 In Progress |
| 2 | Parser | 5 | ~1,200 | ⏳ Planned |
| 3 | Compiler | 4 | ~1,500 | ⏳ Planned |
| 4 | Virtual Machine | 4 | ~1,800 | ⏳ Planned |
| 5 | Object System | 3 | ~1,000 | ⏳ Planned |
| 6 | Runtime | 3 | ~800 | ⏳ Planned |

**Total**: ~23 commits, ~6,800 lines

## 🚀 Quick Start

### Build
```bash
cd mini-cpython
make
```

### Run REPL
```bash
./mini-python
>>> 1 + 2
3
>>> print("Hello, World!")
Hello, World!
```

### Run a file
```bash
./mini-python examples/fibonacci.py
```

### Visualize bytecode
```bash
./tools/visualizer/show_bytecode.py examples/fibonacci.py
```

## 📖 Documentation

- **[LEARNING_GUIDE.md](LEARNING_GUIDE.md)** - How to use this project for learning
- **[HISTORICAL_TIMELINE.md](HISTORICAL_TIMELINE.md)** - Maps commits to Python history
- **[REFERENCES.md](REFERENCES.md)** - CPython source references and PEPs
- **[docs/adrs/](docs/adrs/)** - Architecture Decision Records
- **[docs/comparisons/](docs/comparisons/)** - Mini vs CPython comparisons
- **[docs/checkpoints/](docs/checkpoints/)** - Learning checkpoints per phase

## 🎓 Learning Path

### For Beginners
1. Read [LEARNING_GUIDE.md](LEARNING_GUIDE.md)
2. Start with Phase 1 (Tokenizer)
3. Complete checkpoint exercises
4. Compare with CPython implementation

### For Advanced Learners
1. Review ADRs to understand design decisions
2. Complete extension challenges
3. Profile and optimize implementations
4. Contribute improvements

## 🔧 Features Implemented

### Phase 1: Tokenizer ✅
- [x] Integer tokens
- [x] Operator tokens (+, -, *, /)
- [x] String literals
- [x] Indentation tracking (INDENT/DEDENT)
- [x] Comments and error handling

### Phase 2: Parser (Planned)
- [ ] Expression parsing
- [ ] Statement parsing
- [ ] Control flow (if/while/for)
- [ ] Function definitions

### Phase 3: Compiler (Planned)
- [ ] Symbol table
- [ ] Bytecode generation
- [ ] Control flow compilation

### Phase 4: VM (Planned)
- [ ] Stack machine
- [ ] Arithmetic operations
- [ ] Function calls
- [ ] Variable storage

### Phase 5: Objects (Planned)
- [ ] Integer objects
- [ ] String objects
- [ ] List objects
- [ ] Dictionary objects

### Phase 6: Runtime (Planned)
- [ ] Memory management
- [ ] REPL
- [ ] Error handling

## 🎯 Learning Outcomes

After completing this project, you will understand:

✅ How tokenizers work (lexical analysis)
✅ How parsers build Abstract Syntax Trees
✅ How compilers generate bytecode
✅ How virtual machines execute code
✅ How object systems work
✅ How memory management works
✅ Why CPython makes specific design decisions
✅ Trade-offs in language implementation

## 🔗 References

### CPython Source
All references point to: `/home/user/cpython/`

Key files:
- `Parser/lexer/lexer.c` - Tokenizer
- `Parser/pegen.c` - Parser
- `Python/codegen.c` - Bytecode compiler
- `Python/ceval.c` - Virtual machine
- `Objects/object.c` - Object system

### Python Enhancement Proposals (PEPs)
- [PEP 339](https://peps.python.org/pep-0339/) - Design of the Compiler AST
- [PEP 509](https://peps.python.org/pep-0509/) - Wordcode format
- [PEP 227](https://peps.python.org/pep-0227/) - Nested scopes
- See [REFERENCES.md](REFERENCES.md) for complete list

## 🤝 Contributing

This is a learning project! Contributions welcome:

1. **Improvements**: Better explanations, clearer code
2. **Exercises**: More learning challenges
3. **Documentation**: Enhanced ADRs, comparisons
4. **Tools**: Better visualizers, debuggers

## 📜 License

MIT License - See LICENSE file

## 🙏 Acknowledgments

- **Guido van Rossum** - For creating Python
- **CPython Core Developers** - For the excellent implementation to learn from
- **Anthony Shaw** - "CPython Internals" book
- **Python community** - For comprehensive documentation

---

**Start learning**: Read [LEARNING_GUIDE.md](LEARNING_GUIDE.md) to begin your journey! 🚀
