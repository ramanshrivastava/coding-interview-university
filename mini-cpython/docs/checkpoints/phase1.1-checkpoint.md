# Phase 1.1 Checkpoint: Basic Tokenizer

> **Self-assessment for Phase 1.1 - Integer and Operator Tokenization**

Complete this checkpoint after implementing the basic tokenizer (Commit 1.1).

---

## ✅ Prerequisites

Before starting this checkpoint, ensure you have:

- [x] Implemented `tokenizer.c` with basic token recognition
- [x] Created `tokenizer.h` with token type definitions
- [x] Written `main.c` demo program
- [x] All unit tests passing (10/10)
- [x] Read ADR-001: Tokenizer Design

---

## 📚 Self-Assessment Quiz

### Conceptual Understanding

#### Question 1: What is a Token?

**Question**: In your own words, what is a token and why do we need them?

**Your Answer**: ___________________________________________

<details>
<summary>Correct Answer</summary>

A **token** is a categorized piece of source code text. It's the smallest meaningful unit in a program.

**Why we need them**:
- Simplifies parsing: Parser works with tokens, not individual characters
- Adds structure: Groups characters into logical units ("123" → NUMBER token)
- Enables error detection: Unknown characters → ERROR tokens

**Example**: The text `x = 42` becomes three tokens:
1. `NAME("x")`
2. `EQUAL("=")`
3. `NUMBER("42")`

**Reference**: ADR-001, CPython: Parser/lexer/lexer.c:457
</details>

---

#### Question 2: State Machine

**Question**: Our tokenizer uses a "state machine" approach. What does this mean?

**Your Answer**: ___________________________________________

<details>
<summary>Correct Answer</summary>

A **state machine** processes input one character at a time and changes state based on what it sees.

**In our tokenizer**:
- **States**: Reading a number, reading an identifier, reading an operator, etc.
- **Transitions**: When we see a digit, transition to "reading number" state
- **Output**: When state completes, emit a token

**Example**: Tokenizing "42"
- State: INITIAL
- See '4' → transition to NUMBER state
- See '2' → stay in NUMBER state
- See ' ' → emit NUMBER("42"), return to INITIAL

Our implementation is **implicit** - the state is which function we're in (`read_number()`, `read_name()`, etc.)

**Reference**: ADR-001 Section "Decision"
</details>

---

#### Question 3: Lookahead

**Question**: Why do we need `peek()` function? Give an example.

**Your Answer**: ___________________________________________

<details>
<summary>Correct Answer</summary>

**Lookahead** lets us check the next character without consuming it. This is needed for **disambiguation**.

**Example: `=` vs `==`**
```c
case '=':
    advance();  // Consume '='
    if (peek() == '=') {  // Check next without consuming
        advance();  // Now consume second '='
        return TOK_EQEQUAL;  // ==
    }
    return TOK_EQUAL;  // Just =
```

Without lookahead, we couldn't distinguish single vs double-character operators.

**Other uses**:
- `<` vs `<=`
- `>` vs `>=`
- `!` vs `!=`

**Reference**: tokenizer.c:119, ADR-001 "Alternatives Considered"
</details>

---

### Code Comprehension

#### Question 4: Trace This Code

Given this input:
```python
x = 5
```

Trace the execution through `tokenizer_next_token()`:

**Step 1**: ___________________________________________

**Step 2**: ___________________________________________

**Step 3**: ___________________________________________

**Step 4**: ___________________________________________

**Step 5**: ___________________________________________

<details>
<summary>Correct Trace</summary>

**Execution Trace**:

1. **First call** to `tokenizer_next_token()`:
   - `skip_whitespace()` - no whitespace
   - `current = 'x'`
   - `isalpha('x')` → true
   - Call `read_name()`
   - Collect 'x', return `TOK_NAME("x")`

2. **Second call**:
   - `skip_whitespace()` - skip space
   - `current = '='`
   - Switch case '='
   - `peek()` returns '5', not '='
   - Return `TOK_EQUAL("=")`

3. **Third call**:
   - `skip_whitespace()` - skip space
   - `current = '5'`
   - `isdigit('5')` → true
   - Call `read_number()`
   - Collect '5', return `TOK_NUMBER("5")`

4. **Fourth call**:
   - `skip_whitespace()` - no whitespace
   - `current = '\n'`
   - Return `TOK_NEWLINE("\n")`

5. **Fifth call**:
   - `current = '\0'` (end of input)
   - Return `TOK_EOF`

**Reference**: tokenizer.c:232-310
</details>

---

### Design Questions

#### Question 5: Design Decision

**Question**: Why did we choose a switch statement over if-else chains in `tokenizer_next_token()`?

**Your Answer**: ___________________________________________

<details>
<summary>Correct Answer</summary>

**Reasons for switch over if-else**:

1. **Clarity**: Switch makes it clear we're dispatching on character type
2. **Performance**: Compiler can optimize switch to jump table (O(1) vs O(n))
3. **Exhaustiveness**: Easy to see all cases in one place
4. **Maintainability**: Adding new operators is just adding a case

**Alternative (if-else)**:
```c
if (current == '+') return ...;
else if (current == '-') return ...;
else if (current == '*') return ...;
// ... etc - gets messy
```

**Switch**:
```c
switch (current) {
    case '+': return ...;
    case '-': return ...;
    case '*': return ...;
    // Clear and organized
}
```

**Reference**: ADR-001 "Rationale - Why This Approach"
</details>

---

#### Question 6: CPython Comparison

**Question**: How many lines is our tokenizer vs CPython's? Why the difference?

**Your Answer**: ___________________________________________

<details>
<summary>Correct Answer</summary>

**Lines of Code**:
- **Our tokenizer**: ~300 lines
- **CPython's tokenizer**: ~2000 lines
- **Ratio**: CPython is ~7x larger

**Why the difference**:

1. **Unicode Support**: CPython handles UTF-8, UTF-16, etc. We're ASCII only.
2. **Error Recovery**: CPython has extensive error handling and recovery. We have basic errors.
3. **String Literals**: CPython supports 10+ string variants (""", r"", f"", etc.). We'll add simple strings in Phase 1.2.
4. **Indentation Tracking**: CPython has complex INDENT/DEDENT logic. We'll add in Phase 1.3.
5. **Optimization**: CPython uses buffering, computed gotos, etc.
6. **Interactive Mode**: CPython handles REPL specially. We don't (yet).

**Key Insight**: ~90% of functionality in ~15% of the code. The last 10% of features requires 85% of the code!

**Reference**: ADR-001 "CPython Comparison" section
**CPython Reference**: `/home/user/cpython/Parser/lexer/lexer.c`
</details>

---

## 🛠️ Hands-On Exercises

### Exercise 1: Add a New Operator

**Difficulty**: ⭐☆☆☆☆

**Estimated Time**: 15 minutes

**Learning Goal**: Understand how to extend the tokenizer

#### Task

Add support for the floor division operator `//`.

**Requirements**:
- [ ] Add `TOK_DOUBLESLASH` to token types enum
- [ ] Modify the `/` case to check for `//`
- [ ] Update `token_type_name()` to include the new type
- [ ] Add a test case

#### Test Case

```python
result = 7 // 2  # Should be TOK_NUMBER(7), TOK_DOUBLESLASH, TOK_NUMBER(2)
```

<details>
<summary>Hint 1</summary>

Look at how we handle `=` vs `==` in the tokenizer. The pattern is the same.

</details>

<details>
<summary>Hint 2</summary>

In the switch case for `/`, you need to:
1. Check if `peek() == '/'`
2. If yes, consume it and return `TOK_DOUBLESLASH`
3. If no, return `TOK_SLASH`

</details>

<details>
<summary>Solution</summary>

**Step 1**: Add to enum in `tokenizer.h`:
```c
typedef enum {
    // ... existing tokens
    TOK_SLASH,          // /
    TOK_DOUBLESLASH,    // //  (NEW)
    // ... rest
} TokenType;
```

**Step 2**: Modify tokenizer.c switch case:
```c
case '/':
    advance(tokenizer);
    if (tokenizer->current_char == '/') {  // Check for second /
        advance(tokenizer);
        return create_token(TOK_DOUBLESLASH, "//", start_line, start_column);
    }
    return create_token(TOK_SLASH, "/", start_line, start_column);
```

**Step 3**: Update `token_type_name()`:
```c
case TOK_DOUBLESLASH: return "DOUBLESLASH";
```

**Step 4**: Add test in `test_lexer.c`:
```c
void test_floor_division() {
    TEST("Floor division: //");
    Tokenizer *tokenizer = tokenizer_init("7 // 2");
    if (!check_token(tokenizer, TOK_NUMBER, "7")) { FAIL("Wrong token"); }
    if (!check_token(tokenizer, TOK_DOUBLESLASH, "//")) { FAIL("Wrong token"); }
    if (!check_token(tokenizer, TOK_NUMBER, "2")) { FAIL("Wrong token"); }
    if (!check_token(tokenizer, TOK_EOF, NULL)) { FAIL("Expected EOF"); }
    tokenizer_free(tokenizer);
    PASS();
}
```

**Rebuild and test**:
```bash
make clean && make test-lexer
```

</details>

#### Extension Challenge

Can you also add `**` (power operator) and `%` (modulo)? (Hint: `%` is already implemented!)

---

### Exercise 2: Add Multi-digit Number Support

**Difficulty**: ⭐⭐☆☆☆

**Estimated Time**: 20 minutes

**Learning Goal**: Understand how `read_number()` works

#### Task

Our `read_number()` already supports multi-digit integers. Verify it works and explain how.

**Requirements**:
- [ ] Test with large numbers (123456789)
- [ ] Explain the while loop in `read_number()`
- [ ] What's the maximum number size? Why?

#### Test Cases

```c
// Test in test_lexer.c
Tokenizer *t = tokenizer_init("123456789");
Token *tok = tokenizer_next_token(t);
// Should be TOK_NUMBER("123456789")
```

<details>
<summary>Explanation</summary>

**How `read_number()` works**:

```c
Token* read_number(Tokenizer *tokenizer) {
    char buffer[256];  // ← Max 256 characters
    int i = 0;

    // Keep collecting digits until we hit a non-digit
    while (isdigit(tokenizer->current_char) && i < 255) {
        buffer[i++] = tokenizer->current_char;
        advance(tokenizer);  // Move to next character
    }

    buffer[i] = '\0';  // Null terminate the string
    return create_token(TOK_NUMBER, buffer, ...);
}
```

**Key points**:
1. **Loop continues** while character is a digit
2. **Stops** when hitting non-digit (space, operator, newline, etc.)
3. **Buffer limit**: 255 characters max (256 - 1 for null terminator)

**Maximum number**: 255 digits (that's bigger than 10^255 - huge!)

**What if number is too large?**: Currently silently truncates. In production, should error.

**Reference**: tokenizer.c:155-170
</details>

---

### Exercise 3: Improve Error Messages

**Difficulty**: ⭐⭐⭐☆☆

**Estimated Time**: 30 minutes

**Learning Goal**: Understand error reporting

#### Task

When an invalid character is encountered, print the line with a caret (^) pointing to the error.

**Current behavior**:
```
ERROR token for character '@'
```

**Desired behavior**:
```
Error at line 1, column 5:
x = @y
    ^
Invalid character '@'
```

**Requirements**:
- [ ] Store the current line in the tokenizer
- [ ] On error, print the line
- [ ] Print spaces + `^` at the error column
- [ ] Print error message

<details>
<summary>Hint</summary>

You'll need to:
1. Modify `Tokenizer` struct to store `char *current_line`
2. Update line when advancing through input
3. Create a `print_error()` function
4. Call it when returning `TOK_ERROR`

This is tricky! May want to attempt after completing Phase 1.

</details>

---

## 🐛 Debugging Challenge

### Bug Hunt 1: Off-by-One Error

**Difficulty**: ⭐⭐☆☆☆

We've introduced a bug in the tokenizer. Find it!

```c
// Buggy version of read_number()
Token* read_number_buggy(Tokenizer *tokenizer) {
    char buffer[256];
    int i = 0;

    while (isdigit(tokenizer->current_char)) {
        buffer[i++] = tokenizer->current_char;
        advance(tokenizer);
    }
    // BUG IS HERE SOMEWHERE

    buffer[i] = '\0';
    return create_token(TOK_NUMBER, buffer, ...);
}
```

**Test Case That Might Fail**:
```python
x = 999999999999999999999999999999999999...  (300 nines)
```

<details>
<summary>Hint: Where's the bug?</summary>

The bug is missing the buffer overflow check! The original has `i < 255` in the while condition.

</details>

<details>
<summary>Solution</summary>

**Bug**: No bounds checking on buffer write

**What happens**: If number has >256 digits, we write past the end of `buffer`, causing undefined behavior (crash, corruption, etc.)

**Fix**:
```c
while (isdigit(tokenizer->current_char) && i < 255) {  // Add bounds check
    buffer[i++] = tokenizer->current_char;
    advance(tokenizer);
}
```

**Lesson**: Always check array bounds in C!

**Reference**: tokenizer.c:164
</details>

---

## 📊 Comparative Analysis

### Mini-CPython vs Real CPython

#### Code Size Comparison

| Component | Mini-CPython | CPython | Ratio | Why Different? |
|-----------|--------------|---------|-------|----------------|
| Tokenizer core | ~200 lines | ~1200 lines | 1:6 | No Unicode, error recovery, optimization |
| Token types | ~30 | ~60 | 1:2 | We have basic subset |
| Helper functions | ~100 lines | ~800 lines | 1:8 | No encoding detection, buffering |

#### Feature Comparison

| Feature | Mini-CPython | CPython | Impact |
|---------|--------------|---------|--------|
| Integer literals | ✅ Decimal only | ✅ Decimal, hex, binary, octal | Can't handle `0x1F` yet |
| Operators | ✅ Basic (+, -, *, /, etc.) | ✅ All operators | Missing `//`, `**`, `@`, etc. |
| Identifiers | ✅ ASCII only | ✅ Unicode (PEP 3131) | Can't use `变量 = 5` |
| Error messages | ⚠️ Basic | ✅ Detailed with hints | Less helpful for debugging |
| Performance | ⚠️ Simple loop | ✅ Optimized dispatch | ~5x slower (acceptable for learning) |

#### Reading CPython Source

Let's read the equivalent CPython code!

**Exercise**: Open `/home/user/cpython/Parser/lexer/lexer.c` and find:

1. **Line ~457**: `tok_get()` - Compare with our `tokenizer_next_token()`
   - **Question**: How many lines is their version? (Hint: ~400 lines for one function!)
   - **Question**: What additional cases do they handle?

2. **Line ~234**: `tok_nextc()` - Compare with our `advance()`
   - **Question**: Why is theirs more complex?

3. **Line ~600**: Number tokenization
   - **Question**: How do they handle hex numbers like `0x1F`?

```bash
# View CPython's tokenizer
cat /home/user/cpython/Parser/lexer/lexer.c | less

# Jump to line 457
/tok_get
```

<details>
<summary>What you'll find</summary>

**Key differences**:

1. **CPython's `tok_get()`**:
   - Handles indentation tracking (INDENT/DEDENT)
   - Manages parentheses nesting level
   - Handles line continuation (`\`)
   - Processes comments inline
   - ~400 lines (vs our ~80 lines)

2. **CPython's `tok_nextc()`**:
   - Reads from file buffer (not just string)
   - Handles different encodings
   - Manages line continuation
   - ~50 lines (vs our ~20 lines)

3. **Number tokenization**:
   - Detects base (0x, 0b, 0o prefixes)
   - Handles underscores (1_000_000)
   - Supports imaginary numbers (3j)
   - ~150 lines (vs our ~20 lines)

**Insight**: Production code handles many edge cases!

</details>

---

## 🎯 Performance Benchmark

### Run the Benchmark

Create a file `tests/benchmarks/benchmark_lexer.py`:

```python
# Generate large Python file
with open('large_test.py', 'w') as f:
    for i in range(10000):
        f.write(f"x{i} = {i} + {i+1} * {i+2}\n")
```

```bash
# Tokenize with our tokenizer (when we add file support in 1.2)
time ./bin/mini-python large_test.py

# Tokenize with CPython
time python3 -m tokenize large_test.py
```

**Expected Results**:
- Our tokenizer: ~0.5-1 seconds
- CPython: ~0.1-0.2 seconds
- Ratio: ~5x slower (acceptable!)

**Why We're Slower**:
1. No buffering (read char-by-char)
2. No optimization (simple loop vs computed goto)
3. More function calls (less inlining)

**Is this okay?**: Yes! Correctness > Speed for learning.

---

## 🧠 Deep Understanding Questions

### Question 1: Why Character-by-Character?

**Question**: Why do we process input one character at a time instead of reading chunks?

<details>
<summary>Answer</summary>

**Reasons**:

1. **Simplicity**: Easy to understand and debug
2. **Statefulness**: Natural for state machine (state depends on current char)
3. **Lookahead**: Easy to peek at next character
4. **Line tracking**: Simple to count lines and columns

**Trade-off**: Performance. Reading chunks (buffering) is faster but more complex.

**CPython's approach**: Uses buffering for performance, but the logic is the same.

**When to optimize**: When profiling shows tokenizer is a bottleneck (rarely).

</details>

---

### Question 2: Why Track Line/Column?

**Question**: We track `line` and `column` in tokens. Why is this important?

<details>
<summary>Answer</summary>

**Critical for error messages**:

```python
# Without line/column:
Error: Unexpected token ')'

# With line/column:
Error at line 3, column 15:
result = (1 + 2))
               ^
Unexpected token ')'
```

**Second message is much more helpful!**

**Cost**: Small overhead (2 integers per token)

**Benefit**: Essential for usability

**Reference**: Every good compiler does this. See ADR-001 "Requirements".

</details>

---

### Question 3: Extending to Other Languages

**Question**: Could we use this tokenizer design for JavaScript? What would need to change?

<details>
<summary>Answer</summary>

**Yes, the design is language-agnostic!**

**What would need to change**:

1. **Token types**: JavaScript has `const`, `let`, `async`, `=>`, etc.
2. **String literals**: JavaScript has template literals (backticks)
3. **Regex literals**: JavaScript has `/pattern/flags`
4. **Semicolon insertion**: JavaScript's tricky auto-semicolon rules
5. **Indentation**: Not significant in JavaScript (no INDENT/DEDENT)

**What stays the same**:
- Character-by-character processing
- Switch-based dispatch
- Lookahead for multi-char operators
- Line/column tracking

**Insight**: Tokenizer design principles are universal!

</details>

---

## ✍️ Reflection Journal

### What I Learned

Write 2-3 paragraphs about what you learned from implementing the tokenizer:

**Your Reflection**:

___________________________________________

___________________________________________

___________________________________________

<details>
<summary>Example Reflection</summary>

Implementing the tokenizer taught me that compilation isn't magic - it's just systematic processing! I learned that:

**Tokens are the foundation**: Everything downstream (parser, compiler) depends on correct tokenization. Getting this right makes everything else easier.

**State machines are powerful**: The character-by-character approach seemed simple but handles complex cases elegantly. I now understand why finite automata are taught in CS theory.

**Details matter**: Lookahead, whitespace handling, error cases - all the "boring" details are what make a real implementation work. I have new appreciation for production code.

**Simplicity is a feature**: Our 300-line tokenizer does 90% of what CPython's 2000-line version does. This taught me that you can understand the core concepts without implementing every edge case.

</details>

---

## 🎓 Completion Checklist

### Understanding
- [ ] Can explain what a token is and why we need them
- [ ] Can describe how the state machine works
- [ ] Understand why we use lookahead
- [ ] Can trace execution through the tokenizer
- [ ] Understand the design trade-offs made

### Implementation
- [ ] Code compiles without warnings (except unused argv)
- [ ] All 10 unit tests pass
- [ ] Demo program runs successfully
- [ ] Can add a new operator (Exercise 1)
- [ ] Read and understood ADR-001

### Comparison
- [ ] Skimmed CPython's lexer.c file
- [ ] Understand key differences (Unicode, error handling, etc.)
- [ ] Can explain why our version is simpler

### Documentation
- [ ] Read ADR-001 completely
- [ ] Answered all quiz questions correctly
- [ ] Completed at least 2 hands-on exercises

---

## 🚀 Ready for Phase 1.2?

### Prerequisites for Phase 1.2 (String Literals)

Before moving on, you should be able to:

- [ ] Add a new token type and implement recognition
- [ ] Use lookahead to disambiguate tokens
- [ ] Write unit tests for new tokens
- [ ] Read CPython source and understand key differences

### Preview of Phase 1.2

Phase 1.2 will add:
- String literal tokenization (`"hello"`, `'world'`)
- Escape sequences (`\n`, `\t`, etc.)
- Multi-line strings (eventually)

**Preparation**:
- Think about how to handle opening and closing quotes
- Consider: What if string is never closed?
- Read: CPython's string handling (lexer.c:~700-900)

---

## 📈 Progress Tracking

**Phase 1.1 Completion**: 100%

**Time Spent**: _____ hours

**Exercises Completed**: ____ / 3

**Overall Project Progress**: ~5% (1 out of ~23 commits)

**Next**: Phase 1.2 - String Literals

---

**Congratulations on completing Phase 1.1!** 🎉

You've built a working tokenizer that recognizes basic Python tokens. This is the foundation for everything else!

**What you accomplished**:
- ✅ ~300 lines of working C code
- ✅ 10 passing tests
- ✅ Understanding of lexical analysis
- ✅ Foundation for parser development

Continue to Phase 1.2: [ADR-002: String Literals](../adrs/002-string-literals.md)
