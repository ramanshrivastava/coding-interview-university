# Mini-CPython Learning Guide

> **How to use this project to deeply understand Python internals**

## 🎯 Learning Philosophy

This project is designed for **active learning**, not passive reading. You will:

1. **Read** - Understand the design decision
2. **Implement** - Write or modify the code
3. **Test** - Verify your understanding
4. **Compare** - See how CPython does it
5. **Extend** - Add your own features
6. **Reflect** - Complete checkpoint exercises

## 📚 Prerequisites

### Required Knowledge
- **C Programming**: Pointers, structs, memory management
- **Python Basics**: Variables, functions, basic syntax
- **Data Structures**: Arrays, linked lists, hash tables

### Recommended Background
- Compilers course (helpful but not required)
- Operating systems concepts (memory, processes)
- Assembly language (helpful for VM understanding)

### If You're Missing Prerequisites

**New to C?** Start here:
- K&R "The C Programming Language" (Chapters 1-6)
- Practice: `/tests/exercises/c-warmup/`

**New to Python?** Start here:
- Official Python tutorial
- Write some Python programs first

**New to Compilers?** That's okay!
- This project teaches compiler concepts incrementally
- Each ADR explains the theory you need

## 🗺️ How to Navigate This Project

### 1. Start with the Current Phase

```bash
# Check current status
cat mini-cpython/README.md | grep "Status"

# Go to the current phase
cd mini-cpython/src/lexer  # Phase 1
```

### 2. Read the Phase README

Each phase has a `README.md` explaining:
- What this component does
- Key concepts to understand
- Implementation approach
- How to test it

### 3. Study the ADR

Before reading code, read the Architecture Decision Record:

```bash
# For Phase 1, Commit 1.1
cat docs/adrs/001-tokenizer-design.md
```

ADRs answer:
- **Why** this design?
- What **alternatives** were considered?
- What **trade-offs** were made?
- How does **CPython** do it?
- What's the **historical context**?

### 4. Read the Code

Code is documented with:
- **Inline comments**: What this line does
- **Function comments**: What this function does
- **Header comments**: Overall purpose

```c
// Example from tokenizer.c

/**
 * next_token() - Get the next token from input
 *
 * This function implements a simple state machine to recognize
 * Python tokens. Unlike CPython (which uses a complex DFA),
 * we use a straightforward switch-based approach.
 *
 * CPython Reference: Parser/lexer/lexer.c:457 (tok_get)
 *
 * Returns: Next token, or NULL on EOF
 */
Token* next_token(Lexer* lexer) {
    // Implementation...
}
```

### 5. Run the Tests

```bash
cd tests/unit
make test-lexer

# Run specific test
./test_lexer test_integer_tokens
```

### 6. Complete the Checkpoint

After each phase:

```bash
# Open the checkpoint
cat docs/checkpoints/phase1-checkpoint.md

# Complete the quiz (answers at bottom)
# Do the hands-on exercises
# Try the debugging challenges
```

### 7. Compare with CPython

Read the comparison document:

```bash
cat docs/comparisons/tokenizer-comparison.md
```

Then examine the real CPython code:

```bash
# Open CPython's tokenizer
cat /home/user/cpython/Parser/lexer/lexer.c | less

# Search for specific function
grep -n "tok_get" /home/user/cpython/Parser/lexer/lexer.c
```

### 8. Use the Tools

Visualize what's happening:

```bash
# See bytecode for a Python file
./tools/visualizer/show_bytecode.py examples/simple.py

# Step through execution
./tools/debugger/step.py examples/simple.py

# Profile performance
./tools/profiler/compare.py examples/loops.py
```

## 📖 Learning Each Phase

### Phase 1: Tokenizer (Week 1)

**Goal**: Understand lexical analysis

**Key Concepts**:
- What is a token?
- Finite state machines
- Handling whitespace and indentation
- Error recovery

**Learning Path**:

1. **Day 1-2**: Commit 1.1 (Basic tokens)
   - Read ADR-001
   - Implement integer and operator tokens
   - Test: `1 + 2 * 3`
   - Exercise: Add float support

2. **Day 3-4**: Commit 1.2 (Strings)
   - Read ADR-002
   - Add string literal support
   - Test: `"hello" + "world"`
   - Exercise: Add escape sequences

3. **Day 5-6**: Commit 1.3 (Indentation)
   - Read ADR-003
   - Implement INDENT/DEDENT tokens
   - Test: Simple if statement
   - Exercise: Handle mixed tabs/spaces

4. **Day 7**: Checkpoint
   - Complete quiz
   - Do all exercises
   - Compare with CPython
   - Reflect on learning

**Checkpoint Questions**:
1. Why does Python use indentation instead of braces?
2. How does the INDENT stack work?
3. What happens with malformed indentation?
4. How does CPython handle Unicode identifiers?

### Phase 2: Parser (Week 2)

**Goal**: Understand syntax analysis and AST construction

**Key Concepts**:
- Abstract Syntax Tree (AST) vs Parse Tree
- Recursive descent parsing
- Operator precedence
- Left vs right recursion

**Learning Path**:

1. **Day 1-2**: Commit 2.1 (AST definitions)
   - Read ADR-005
   - Define AST node structures
   - Understand visitor pattern
   - Exercise: Add new node type

2. **Day 3-4**: Commit 2.2 (Expression parser)
   - Read ADR-006
   - Implement precedence climbing
   - Test: `1 + 2 * 3`
   - Exercise: Add power operator (**)

3. **Day 5-6**: Commit 2.3-2.4 (Statements and control flow)
   - Parse if/while/for
   - Test: Simple programs
   - Exercise: Add elif support

4. **Day 7**: Checkpoint

### Phase 3: Compiler (Week 3)

**Goal**: Understand code generation and bytecode

**Key Concepts**:
- Symbol tables and scoping
- Bytecode instruction design
- Control flow graphs
- Jump patching

**Learning Path**:

1. **Day 1-2**: Commit 3.1 (Symbol table)
   - Understand local vs global scope
   - Implement scope analysis
   - Test: Variable resolution

2. **Day 3-4**: Commit 3.2-3.3 (Bytecode generation)
   - Define instruction set
   - Generate code for expressions
   - Test: Disassemble output

3. **Day 5-6**: Commit 3.4 (Control flow)
   - Implement jump instructions
   - Handle if/while/for
   - Test: Loop bytecode

4. **Day 7**: Checkpoint

### Phase 4: Virtual Machine (Week 4)

**Goal**: Understand code execution

**Key Concepts**:
- Stack-based virtual machines
- Instruction dispatch
- Call frames and recursion
- Stack management

**Learning Path**:

1. **Day 1-2**: Commit 4.1 (Stack machine)
   - Implement eval loop
   - Add arithmetic ops
   - Test: Simple calculations

2. **Day 3-4**: Commit 4.2-4.3 (Variables and control flow)
   - Implement LOAD/STORE
   - Add jump instructions
   - Test: If statements and loops

3. **Day 5-6**: Commit 4.4 (Function calls)
   - Implement call frames
   - Handle recursion
   - Test: Factorial, fibonacci

4. **Day 7**: Checkpoint

### Phase 5: Object System (Week 5)

**Goal**: Understand dynamic typing and object model

**Key Concepts**:
- Everything is an object
- Type system and vtables
- Immutable vs mutable objects
- Reference counting

**Learning Path**:

1. **Day 1-2**: Commit 5.1 (Base objects)
   - Define PyObject structure
   - Implement type system
   - Test: Create objects

2. **Day 3-4**: Commit 5.2 (Int and string)
   - Implement integer operations
   - Add string methods
   - Test: Arithmetic and concatenation

3. **Day 5-6**: Commit 5.3 (Collections)
   - Implement list and dict
   - Add iteration support
   - Test: List operations

4. **Day 7**: Checkpoint

### Phase 6: Runtime (Week 6)

**Goal**: Understand memory management and REPL

**Key Concepts**:
- Reference counting
- Memory leaks
- Interactive evaluation
- Error handling

**Learning Path**:

1. **Day 1-2**: Commit 6.1 (Memory management)
   - Implement INCREF/DECREF
   - Add deallocation
   - Test: No memory leaks

2. **Day 3-4**: Commit 6.2 (REPL)
   - Build interactive loop
   - Handle multi-line input
   - Test: Interactive session

3. **Day 5-6**: Commit 6.3 (Error handling)
   - Add exception mechanism
   - Generate tracebacks
   - Test: Error messages

4. **Day 7**: Final checkpoint

## 🎓 Study Techniques

### 1. Active Reading

**Don't just read code - interact with it:**

```bash
# Add debug prints
printf("Token: %s, Value: %s\n", token->type, token->value);

# Use gdb to step through
gdb ./mini-python
(gdb) break next_token
(gdb) run
(gdb) step
(gdb) print *token
```

### 2. Draw Diagrams

Visualize:
- Token stream: `1 + 2` → `[INT(1), OP(+), INT(2)]`
- AST structure: Tree diagrams
- Stack states: Before/after each instruction
- Object references: Memory layout

### 3. Modify and Break

**Learn by experimenting:**

```c
// What happens if we remove this check?
if (c == '\n') {
    emit_token(NEWLINE);
}
```

**Try to break it:**
- What if the input is empty?
- What if there's no closing quote?
- What if we have 1000 nested indents?

### 4. Explain to Others

After each phase:
- Write a blog post explaining it
- Give a presentation to a study group
- Create a tutorial
- Answer questions on forums

If you can explain it simply, you understand it.

### 5. Build Extensions

**Add your own features:**
- Support for `//` (floor division)
- List comprehensions
- Context managers (`with` statement)
- Decorators
- Your own opcode

## 🔍 How to Read CPython Source

### Finding Relevant Code

1. **Start with includes**:
```bash
grep -r "tok_get" /home/user/cpython/Parser/
```

2. **Use git blame**:
```bash
cd /home/user/cpython
git blame Parser/lexer/lexer.c | grep tok_get
```

3. **Read commit history**:
```bash
git log --follow Parser/lexer/lexer.c
```

### Understanding CPython Code

CPython is optimized and feature-complete. You'll see:

- **Performance optimizations**: Fast paths, caching
- **Edge cases**: Unicode, platform differences
- **Backward compatibility**: Legacy code
- **Error handling**: Extensive checks

**Don't be intimidated!** Our mini version skips these complexities.

### Comparison Strategy

For each component:

| Aspect | Mini-CPython | CPython | Why Different? |
|--------|--------------|---------|----------------|
| Lines | 200 | 2000 | We skip optimization |
| Features | ASCII only | Full Unicode | Learning focus |
| Errors | Basic messages | Detailed + recovery | Simplicity |

## 📊 Progress Tracking

### Keep a Learning Journal

```markdown
# Week 1: Tokenizer

## Day 1
- Implemented integer token recognition
- Learned about state machines
- Question: Why use a switch instead of regex?
- Answer: Performance and control

## Day 2
- Added operator tokens
- Struggled with lookahead for >=
- Found solution in ADR-002

## Day 3
...
```

### Checkpoint Completion

Track your progress:

- [ ] Phase 1 Quiz: 8/10
- [ ] Phase 1 Exercises: 3/5 completed
- [ ] Phase 1 Extensions: Added float support
- [ ] Phase 1 Comparison: Read CPython lexer.c

### Build a Portfolio

Document your journey:
- Blog posts about what you learned
- GitHub repository with your implementation
- Presentation slides
- Tutorial videos

## 🚀 Next Steps After Completion

### 1. Optimize
- Profile your implementation
- Add caching
- Optimize hot paths
- Compare performance with CPython

### 2. Extend
- Add missing features (classes, generators, etc.)
- Implement more opcodes
- Add garbage collection
- Build a standard library

### 3. Explore Other Languages
Use the same approach for:
- JavaScript (V8 engine)
- Ruby (MRI)
- Lua (simple interpreter)
- Lisp (minimal eval/apply)

### 4. Deep Dive into CPython
Now you're ready to:
- Read CPython source fluently
- Contribute to CPython
- Write CPython extensions
- Understand PEPs deeply

### 5. Build Your Own Language
Design a language with:
- Your own syntax
- Your own semantics
- Your own optimizations
- Your own runtime

## 💡 Tips for Success

### Do:
✅ Take your time - understanding > speed
✅ Complete all checkpoint exercises
✅ Read the ADRs before coding
✅ Compare with CPython frequently
✅ Ask questions (create issues)
✅ Experiment and break things
✅ Keep a learning journal

### Don't:
❌ Skip checkpoints
❌ Just copy code without understanding
❌ Get discouraged by CPython complexity
❌ Try to implement everything at once
❌ Optimize before it works
❌ Forget to test edge cases

## 🆘 Getting Help

### When Stuck

1. **Re-read the ADR** - Usually explains the concept
2. **Check the checkpoint** - May have hints
3. **Compare with CPython** - See how they solved it
4. **Draw a diagram** - Visualize the problem
5. **Ask for help** - Create an issue

### Common Questions

**Q: This is too hard!**
A: Start with just one commit. Master it. Move on. It's a marathon, not a sprint.

**Q: I don't understand CPython's code**
A: That's normal! CPython is complex. Focus on our mini version first.

**Q: Should I implement feature X?**
A: Check the scope. Stick to the plan initially. Add extras after completion.

**Q: My code doesn't work!**
A: Use gdb, add debug prints, check the tests. Debugging is learning!

## 🎯 Learning Outcomes Checklist

After completing this project, you should be able to:

### Conceptual Understanding
- [ ] Explain how Python code becomes executable
- [ ] Describe the compilation pipeline
- [ ] Understand stack-based virtual machines
- [ ] Explain Python's object model
- [ ] Describe memory management strategies

### Practical Skills
- [ ] Read CPython source code
- [ ] Debug interpreter issues
- [ ] Write compiler passes
- [ ] Implement opcodes
- [ ] Profile and optimize code

### Design Thinking
- [ ] Make architecture trade-offs
- [ ] Choose appropriate data structures
- [ ] Balance simplicity vs features
- [ ] Document design decisions
- [ ] Compare implementation strategies

---

**Ready to start?** Begin with Phase 1: [src/lexer/README.md](src/lexer/README.md) 🚀
