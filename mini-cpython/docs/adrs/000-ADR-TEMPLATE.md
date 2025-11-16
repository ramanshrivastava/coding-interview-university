# ADR-XXX: [Decision Title]

**Status**: Accepted | Proposed | Deprecated
**Date**: 2025-MM-DD
**Commit**: [git commit hash]
**CPython Reference**: [file:line]
**Related PEPs**: [PEP numbers]

---

## Context

> What problem are we solving? What constraints exist?

[Describe the technical context and the problem that necessitates a decision]

**Relevant Background**:
- Constraint 1
- Constraint 2
- Requirement 1

---

## Decision

> What approach did we choose?

[Clearly state the decision made]

### Code Example

```c
// Our mini-cpython implementation
[Include a representative code snippet showing the decision in practice]
```

---

## Rationale

### Why This Approach?

1. **Reason 1**: [Explanation]
2. **Reason 2**: [Explanation]
3. **Reason 3**: [Explanation]

### Alternatives Considered

#### Alternative A: [Name]
**Description**: [How it would work]

**Pros**:
- ✅ Pro 1
- ✅ Pro 2

**Cons**:
- ❌ Con 1
- ❌ Con 2

**Why Rejected**: [Specific reason]

#### Alternative B: [Name]
**Description**: [How it would work]

**Pros**:
- ✅ Pro 1
- ✅ Pro 2

**Cons**:
- ❌ Con 1
- ❌ Con 2

**Why Rejected**: [Specific reason]

---

## CPython Comparison

### What CPython Does

[Explanation of how CPython handles this]

**CPython Files**:
- `/home/user/cpython/[path/to/file.c]:[line-range]`
- Key function: `function_name()` (line X)

**CPython's Approach**:
```c
// Simplified snippet from CPython
[Representative code from CPython]
```

### What We're Doing Differently

| Aspect | CPython | Mini-CPython | Reason |
|--------|---------|--------------|--------|
| [Aspect 1] | [CPython approach] | [Our approach] | [Why different] |
| [Aspect 2] | [CPython approach] | [Our approach] | [Why different] |

**Key Simplifications**:
1. **Simplification 1**: [What we skipped and why]
2. **Simplification 2**: [What we skipped and why]

---

## Historical Evolution

### Python's Journey with This Feature

**Python 0.9 (1991)**: [Original approach]

**Python 2.X (YYYY)**: [Major change]

**Python 3.X (YYYY)**: [Modern approach]

**Historical Context**:
[Why did this evolve? What problems were solved?]

**Relevant PEPs**:
- [PEP XXX](https://peps.python.org/pep-XXXX/) - [Title] (Year)

---

## Trade-offs

### Benefits ✅

1. **Benefit 1**: [Explanation]
2. **Benefit 2**: [Explanation]
3. **Benefit 3**: [Explanation]

### Limitations ❌

1. **Limitation 1**: [What we can't do]
   - **Impact**: [How this affects functionality]
   - **Mitigation**: [How we work around it]

2. **Limitation 2**: [What we can't do]
   - **Impact**: [How this affects functionality]
   - **Mitigation**: [How we work around it]

---

## Learning Outcomes

After implementing this decision, you should understand:

1. **Concept 1**: [What you learn]
2. **Concept 2**: [What you learn]
3. **Concept 3**: [What you learn]

**Key Insights**:
- Insight 1
- Insight 2
- Insight 3

---

## References

### CPython Source
- `/home/user/cpython/[file]:[lines]`
- Function: `function_name()` - [description]

### PEPs
- [PEP XXX](https://peps.python.org/pep-XXXX/) - [Title]

### Papers/Articles
- [Author]. "[Title]". [Publication], [Year].

### CPython Commits
- [Short description] - https://github.com/python/cpython/commit/[hash]

---

## Exercises

### Exercise 1: [Name]
**Difficulty**: ⭐☆☆☆☆ (Beginner) | ⭐⭐⭐☆☆ (Intermediate) | ⭐⭐⭐⭐⭐ (Advanced)

**Task**: [What to implement/modify]

**Learning Goal**: [What this exercise teaches]

**Hints**:
1. Hint 1
2. Hint 2

**Solution**: See `docs/adrs/solutions/ADR-XXX-ex1.md`

### Exercise 2: [Name]
[Repeat structure]

---

## Questions for Reflection

1. Why did CPython make choice X while we made choice Y?
2. What would happen if we tried to implement CPython's full approach?
3. How does this decision affect future phases of development?
4. What performance implications does this decision have?

---

## Notes

[Any additional context, future considerations, or open questions]

**Future Work**:
- Potential enhancement 1
- Potential enhancement 2

**Dependencies**:
- Depends on: ADR-XXX
- Blocks: ADR-YYY
