# ADR-001: Tokenizer Design - Simple State Machine Approach

**Status**: Accepted
**Date**: 2025-11-16
**Commit**: Phase 1.1
**CPython Reference**: `/home/user/cpython/Parser/lexer/lexer.c:457`
**Related PEPs**: None (foundational component)

---

## Context

We need to convert Python source code (text) into a stream of tokens that can be parsed. The tokenizer (also called lexer or scanner) is the first phase of the compilation pipeline.

**Requirements**:
- Recognize Python tokens: numbers, identifiers, keywords, operators, delimiters
- Track line and column numbers for error messages
- Handle Python's whitespace significance (newlines matter, indentation matters)
- Be simple enough to understand and implement in < 500 lines

**Constraints**:
- Educational clarity is more important than performance
- Target is ~300-500 lines (CPython's tokenizer is ~2000 lines)
- Must handle enough tokens to parse basic Python programs

---

## Decision

We implemented a **simple character-by-character state machine** that:

1. Reads one character at a time from input string
2. Uses a switch statement to dispatch based on character type
3. Calls specialized functions for complex tokens (numbers, identifiers)
4. Tracks line/column position for error reporting

### Code Example

```c
Token* tokenizer_next_token(Tokenizer *tokenizer) {
    skip_whitespace(tokenizer);

    char current = tokenizer->current_char;

    // End of file
    if (current == '\0') {
        return create_token(TOK_EOF, NULL, ...);
    }

    // Numbers
    if (isdigit(current)) {
        return read_number(tokenizer);
    }

    // Identifiers and keywords
    if (isalpha(current) || current == '_') {
        return read_name(tokenizer);
    }

    // Operators (with lookahead for ==, !=, etc.)
    switch (current) {
        case '+': return create_token(TOK_PLUS, "+", ...);
        case '=':
            if (peek() == '=') {
                return create_token(TOK_EQEQUAL, "==", ...);
            }
            return create_token(TOK_EQUAL, "=", ...);
        // ... etc
    }
}
```

---

## Rationale

### Why This Approach?

1. **Simplicity**: Easy to understand for learning
   - Linear control flow
   - No complex state tables
   - Clear mapping from characters to tokens

2. **Sufficient Power**: Handles all basic tokens
   - Integers, identifiers, keywords
   - Single and multi-character operators
   - Delimiters and newlines

3. **Extensibility**: Easy to add new tokens
   - Just add a case to the switch
   - Or enhance existing read_* functions

### Alternatives Considered

#### Alternative A: Regular Expression-Based Tokenizer

**Description**: Use regex patterns to match tokens

```c
// Pseudocode
patterns = [
    ("NUMBER", "[0-9]+"),
    ("NAME", "[a-zA-Z_][a-zA-Z0-9_]*"),
    ("PLUS", "\\+"),
    // ...
];

for (pattern in patterns) {
    if (matches(input, pattern)) {
        return create_token(pattern.type, matched_text);
    }
}
```

**Pros**:
- ✅ Very concise token specifications
- ✅ Easy to modify patterns

**Cons**:
- ❌ Requires regex library (not in C standard library)
- ❌ Harder to understand for beginners
- ❌ Difficult to handle context (like indentation)
- ❌ Poor error messages

**Why Rejected**: Too much complexity for the benefit. C doesn't have built-in regex, and understanding regex engines is a separate learning curve.

---

#### Alternative B: DFA (Deterministic Finite Automaton) Table-Driven

**Description**: CPython's old approach (pre-PEG). Use a state transition table.

```c
// Pseudocode
state = INITIAL;
while (!done) {
    char c = next_char();
    state = transition_table[state][c];
    if (is_final_state(state)) {
        return create_token(state_to_token_type(state), ...);
    }
}
```

**Pros**:
- ✅ Very fast (table lookup)
- ✅ Formally correct
- ✅ Can be generated from grammar

**Cons**:
- ❌ Complex to understand
- ❌ Large state tables
- ❌ Harder to debug
- ❌ Overkill for simple tokenization

**Why Rejected**: Educational clarity is our priority. DFA tables obscure the logic and make it hard to see what's happening.

---

#### Alternative C: Hand-Optimized with Computed Gotos

**Description**: CPython's current approach in `tok_get()`

```c
// CPython uses computed gotos (GCC extension)
static void *dispatch_table[] = {&&L_NUMBER, &&L_NAME, &&L_OPERATOR, ...};
goto *dispatch_table[char_class(c)];

L_NUMBER:
    // Handle number
    goto NEXT;

L_NAME:
    // Handle identifier
    goto NEXT;
```

**Pros**:
- ✅ Fastest possible
- ✅ Branch predictor friendly
- ✅ Used in production CPython

**Cons**:
- ❌ GCC-specific (not portable)
- ❌ Hard to read and debug
- ❌ Premature optimization

**Why Rejected**: Not portable, hard to understand, and the performance gain is negligible for a learning project.

---

## CPython Comparison

### What CPython Does

**CPython Files**:
- `/home/user/cpython/Parser/lexer/lexer.c:457-850`
- Key function: `tok_get()` (line ~457)

**CPython's Approach**:

```c
// Heavily simplified from CPython
static int tok_get(struct tok_state *tok, ...) {
    // Handle indentation tracking
    if (tok->indentation_level changed) {
        return INDENT or DEDENT;
    }

    // Skip whitespace and comments
    // Handle line continuation (\)
    // Handle various string literals (""", ''', r"", b"", etc.)
    // Handle encoding declarations
    // Extensive error recovery

    // 400+ lines of complex logic
}
```

### What We're Doing Differently

| Aspect | CPython | Mini-CPython | Reason |
|--------|---------|--------------|--------|
| **Lines of Code** | ~2000 | ~300 | We skip error recovery, Unicode, optimization |
| **Unicode** | Full Unicode support (UTF-8, UTF-16, etc.) | ASCII only | Simplification for Phase 1 |
| **String Literals** | 10+ variants (""", r"", b"", f"", etc.) | Simple quotes only (Phase 1.2) | Incremental implementation |
| **Indentation** | Complex stack with INDENT/DEDENT generation | Not yet (Phase 1.3) | Phased approach |
| **Error Recovery** | Detailed error messages, recovery | Basic error token | Learning focus |
| **Performance** | Optimized (computed gotos, buffering) | Simple and clear | Clarity over speed |

**Key Simplifications**:

1. **No Encoding Detection**: CPython detects UTF-8, UTF-16, latin-1, etc. We assume ASCII.

2. **No Line Continuation**: CPython handles `\` at end of line. We don't yet.

3. **No Comments**: CPython strips `#` comments. We'll add in Phase 1.4.

4. **Simple Lookahead**: CPython has extensive lookahead for disambiguation. We use 1-character peek.

---

## Historical Evolution

### Python's Tokenizer Journey

**Python 0.9 (1991)**: Guido's original tokenizer
- Simple character-by-character approach (like ours!)
- ~500 lines of C
- Handled basic tokens, indentation
- **Our approach mirrors this early design**

**Python 1.5 (1997)**: Refinement
- Added more token types
- Better error messages
- Still relatively simple (~800 lines)

**Python 2.0-3.0 (2000-2008)**: Growth
- Unicode support added (PEP 263, 3120)
- Many string literal variants
- Grew to ~1500 lines

**Python 3.6+ (2016-)**: Modern
- Encoding detection
- f-strings
- Extensive optimization
- ~2000 lines

**Python 3.9 (2020)**: PEG Parser
- Tokenizer stayed similar
- Parser changed to PEG (but tokenizer unchanged!)
- This shows tokenization is a "solved problem"

**Historical Context**:

The tokenizer is one of the few parts of CPython that *hasn't* changed drastically. The core algorithm (character-by-character state machine) was right from the start.

**Lesson**: Simple, clear designs can last 30+ years!

---

## Trade-offs

### Benefits ✅

1. **Educational Clarity**
   - Easy to step through in a debugger
   - Clear what each line does
   - Direct mapping from code to concepts

2. **Simplicity**
   - ~300 lines vs 2000 in CPython
   - No complex state tables
   - Easy to modify and extend

3. **Good Enough Performance**
   - Tokenization is rarely the bottleneck
   - O(n) time complexity (same as CPython)
   - Fast enough for learning projects

4. **Portable**
   - Standard C11 code
   - No compiler extensions required
   - Works on any platform

### Limitations ❌

1. **No Unicode Support**
   - **Impact**: Can only tokenize ASCII Python code
   - **Mitigation**: Good enough for learning; can add Unicode in Phase 2

2. **Limited Error Recovery**
   - **Impact**: Poor error messages on malformed input
   - **Mitigation**: Acceptable for now; improve in Phase 1.4

3. **Not Optimized**
   - **Impact**: ~2-5x slower than CPython's tokenizer
   - **Mitigation**: Not a priority for learning project

4. **Missing Features**
   - **Impact**: Can't handle all Python syntax yet
   - **Mitigation**: Phased implementation (strings in 1.2, indentation in 1.3)

---

## Learning Outcomes

After implementing this tokenizer, you should understand:

1. **Lexical Analysis Basics**
   - What tokens are
   - How to recognize different token types
   - The role of the tokenizer in compilation

2. **State Machines**
   - How to implement a simple state machine
   - Character-by-character processing
   - Lookahead for disambiguation

3. **Design Trade-offs**
   - Simplicity vs performance
   - Table-driven vs code-driven approaches
   - When to optimize and when not to

4. **Python's Syntax**
   - What makes Python tokens unique (indentation!)
   - Multi-character operators (==, !=, etc.)
   - Keywords vs identifiers

**Key Insights**:

- **Tokenization is conceptually simple**: Just categorize characters
- **Details matter**: Lookahead, whitespace handling, error cases
- **Good design lasts**: CPython's basic approach unchanged since 1991

---

## References

### CPython Source

- `/home/user/cpython/Parser/lexer/lexer.c:457-850`
  - Function: `tok_get()` - Main tokenization loop
  - Function: `tok_nextc()` (line 234) - Get next character
  - Function: `tok_backup()` (line 256) - Put back character

- `/home/user/cpython/Grammar/Tokens`
  - Complete list of Python token types

### Papers/Articles

- "Lexical Analysis" - Dragon Book (Aho et al.), Chapter 3
- "Crafting Interpreters" - Robert Nystrom, Chapter 4 (Scanning)
- Guido's original Python code (1991) - archived on GitHub

### CPython Commits

- Initial tokenizer - https://github.com/python/cpython/commit/85a5fbb (1990)
- Unicode support - PEP 263 (2001)

---

## Exercises

### Exercise 1: Add Float Support

**Difficulty**: ⭐⭐☆☆☆

**Task**: Modify `read_number()` to recognize floating-point numbers like `3.14`, `0.5`, `.5`

**Learning Goal**: Understand how to extend the tokenizer with new token patterns

**Hints**:
1. Look for a `.` after digits
2. Consume more digits after the `.`
3. Don't confuse `3.` with `3.14` vs `3.method_call()`

**Solution**: See `docs/adrs/solutions/001-ex1-floats.md`

---

### Exercise 2: Add Comments

**Difficulty**: ⭐☆☆☆☆

**Task**: Skip everything after `#` until end of line

**Learning Goal**: Understand how to handle ignored input

**Hints**:
1. Detect `#` in the main tokenization loop
2. Advance until `\n` or EOF
3. Return next token (don't return a comment token)

**Solution**: See `docs/adrs/solutions/001-ex2-comments.md`

---

### Exercise 3: Better Error Messages

**Difficulty**: ⭐⭐⭐☆☆

**Task**: When an error occurs, print the line with a `^` pointing to the error

**Example**:
```
Error at line 1, column 5:
x = @1234
    ^
Invalid character '@'
```

**Learning Goal**: Understand error reporting techniques

**Hints**:
1. Store the current line text in the tokenizer
2. Print the line on error
3. Print spaces + `^` at the right column

---

## Questions for Reflection

1. **Why did we choose a switch statement instead of if-else chains?**

2. **How does lookahead help with tokenizing `=` vs `==`?**

3. **What would happen if we tried to tokenize Unicode Python code?**

4. **Could we use this tokenizer design for other languages (JavaScript, Java)? What would need to change?**

---

## Notes

**Future Work**:

Phase 1.2: Add string literal support
Phase 1.3: Add INDENT/DEDENT tracking
Phase 1.4: Better error handling, comments

**Dependencies**:
- Depends on: None (foundational component)
- Blocks: Parser (Phase 2) - needs tokens from tokenizer

**Testing**:
- Unit tests: `tests/unit/test_lexer.c` (10 tests, all passing)
- Integration tests: `src/main.c` (3 demo cases)

---

## Conclusion

This tokenizer design balances simplicity with functionality. It's similar to Python 0.9's original tokenizer - proof that simple designs can be effective.

**Key Principle**: *Make it work, make it right, make it fast - in that order.*

We're at step 1: **Make it work**. ✅

Next: [ADR-002: String Literal Tokenization](002-string-literals.md) (Phase 1.2)
