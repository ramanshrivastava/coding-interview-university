# Phase X Checkpoint: [Phase Name]

> **Self-assessment and hands-on exercises to verify your understanding**

Complete this checkpoint after finishing all commits in Phase X.

---

## ✅ Prerequisites

Before starting this checkpoint, ensure you have:

- [ ] Completed all Phase X commits (X.1 - X.N)
- [ ] Read all ADRs for this phase (ADR-XXX through ADR-YYY)
- [ ] Implemented and tested all code
- [ ] Run all unit tests successfully

---

## 📚 Self-Assessment Quiz

### Conceptual Understanding

Answer these questions without looking at the code. Then verify your answers.

#### Question 1: [Topic]
**Question**: [Question text]

**Your Answer**: ___________________________________________

**Correct Answer**: [Answer with explanation]

**Reference**: ADR-XXX, [file.c:line]

---

#### Question 2: [Topic]
[Repeat structure]

---

### Code Comprehension

#### Question 1: What does this code do?

```c
[Code snippet from your implementation]
```

**Your Answer**: ___________________________________________

**Correct Answer**: [Explanation of what the code does, line by line]

---

#### Question 2: Trace the Execution

Given this input:
```python
[Python code]
```

Trace the execution through your implementation:

**Step 1**: ___________________________________________

**Step 2**: ___________________________________________

**Step 3**: ___________________________________________

**Correct Trace**:
1. [Function/step 1]
2. [Function/step 2]
3. [Function/step 3]

---

### Design Questions

#### Question 1: Design Decision
**Question**: Why did we choose approach X over approach Y in ADR-ZZZ?

**Your Answer**: ___________________________________________

**Correct Answer**: [Explanation with trade-offs]

---

#### Question 2: CPython Comparison
**Question**: How does CPython handle [feature] differently from our implementation?

**Your Answer**: ___________________________________________

**Correct Answer**: [Explanation of differences and reasons]

**CPython Reference**: `/home/user/cpython/[file]:[line]`

---

## 🛠️ Hands-On Exercises

### Exercise 1: [Exercise Name]

**Difficulty**: ⭐☆☆☆☆ (Beginner) | ⭐⭐⭐☆☆ (Intermediate) | ⭐⭐⭐⭐⭐ (Advanced)

**Estimated Time**: [XX minutes]

**Learning Goal**: [What this exercise teaches]

#### Task

[Detailed description of what to implement/modify]

#### Requirements

- [ ] Requirement 1
- [ ] Requirement 2
- [ ] Requirement 3

#### Test Cases

```python
# Test case 1
input_1 = [input]
expected_output_1 = [output]

# Test case 2
input_2 = [input]
expected_output_2 = [output]
```

#### Hints

<details>
<summary>Hint 1</summary>

[First hint]
</details>

<details>
<summary>Hint 2</summary>

[Second hint]
</details>

<details>
<summary>Hint 3 (spoiler)</summary>

[Direct pointer to solution]
</details>

#### Solution

<details>
<summary>Click to reveal solution</summary>

```c
[Solution code with comments]
```

**Explanation**:
[Detailed explanation of the solution]

</details>

#### Extension Challenge

**Optional**: Can you extend this to support [additional feature]?

---

### Exercise 2: [Exercise Name]
[Repeat structure]

---

### Exercise 3: [Exercise Name]
[Repeat structure]

---

## 🐛 Debugging Challenges

We've intentionally introduced bugs in the code below. Find and fix them!

### Bug Hunt 1: [Name]

**Difficulty**: ⭐⭐☆☆☆

```c
// This code has a bug. Find it!
[Buggy code]
```

**Test Case That Fails**:
```python
[Python code that triggers the bug]
```

**Expected Output**: [what should happen]

**Actual Output**: [what actually happens]

<details>
<summary>Hint: Where's the bug?</summary>

[Hint about where to look]
</details>

<details>
<summary>Solution</summary>

**Bug**: [Explanation of the bug]

**Fix**:
```c
[Corrected code with // FIXED comment]
```

**Explanation**: [Why this was a bug and how the fix works]

</details>

---

### Bug Hunt 2: [Name]
[Repeat structure]

---

## 📊 Comparative Analysis

### Mini-CPython vs Real CPython

#### Code Size Comparison

| Component | Mini-CPython | CPython | Ratio | Why Different? |
|-----------|--------------|---------|-------|----------------|
| [Component 1] | XXX lines | YYYY lines | 1:Z | [Explanation] |
| [Component 2] | XXX lines | YYYY lines | 1:Z | [Explanation] |

#### Feature Comparison

| Feature | Mini-CPython | CPython | Impact |
|---------|--------------|---------|--------|
| [Feature 1] | ✅ Implemented | ✅ Full implementation | [How it affects us] |
| [Feature 2] | ⚠️ Simplified | ✅ Full implementation | [What we're missing] |
| [Feature 3] | ❌ Not implemented | ✅ Full implementation | [Why we skipped it] |

#### Reading CPython Source

1. **Read** `/home/user/cpython/[file]:[line-range]`
2. **Find** the equivalent of our `[function_name]()` function
3. **Compare** approaches:
   - What's similar?
   - What's different?
   - Why the differences?

**Guiding Questions**:
- How does CPython handle error cases we didn't consider?
- What optimizations does CPython use?
- How much more complex is the CPython version?

---

## 🎯 Performance Benchmark

### Run the Benchmark

```bash
cd tests/benchmarks
./benchmark_phase_X.sh
```

### Expected Results

| Test Case | Operations | Mini-CPython | Expected | Pass? |
|-----------|-----------|--------------|----------|-------|
| [Test 1] | [# ops] | [time] | < [threshold] | ✅/❌ |
| [Test 2] | [# ops] | [time] | < [threshold] | ✅/❌ |

### Performance Analysis

**Question**: Where is the bottleneck in your implementation?

**How to Find Out**:
```bash
# Profile your code
valgrind --tool=callgrind ./mini-python examples/test.py
kcachegrind callgrind.out.XXX
```

**Bottleneck Identified**: ___________________________________________

**CPython's Solution**: [How CPython optimizes this]

**Reference**: `/home/user/cpython/[file]:[line]`

---

## 🧠 Deep Understanding Questions

These questions require synthesis and critical thinking.

### Question 1: Architecture

**Question**: How does the component you built in this phase fit into the overall Python execution pipeline?

Draw a diagram showing:
- Input to this component
- Processing steps
- Output to next component
- Data structures used

**Your Diagram**: [Draw or describe]

**Verify**: Compare with diagram in `docs/diagrams/execution-pipeline.svg`

---

### Question 2: Design Trade-offs

**Question**: This phase involved trade-off X. Explain:
1. What we gained by choosing this approach
2. What we lost
3. Under what circumstances the alternative would be better

**Your Analysis**:

Gained: ___________________________________________

Lost: ___________________________________________

Alternative better when: ___________________________________________

---

### Question 3: Future Extensions

**Question**: How would you extend this phase to support [advanced feature]?

Outline your approach:

**Step 1**: ___________________________________________

**Step 2**: ___________________________________________

**Step 3**: ___________________________________________

**CPython's Approach**: [How CPython actually does it]

**Reference**: `/home/user/cpython/[file]`

---

## 📖 Extended Learning

### Recommended Reading

1. **CPython Source**: [Specific files to study]
2. **PEPs**: [Relevant PEPs]
3. **Articles**: [External articles/blog posts]
4. **Videos**: [Relevant talks/tutorials]

### Practice Projects

**Beginner**:
- [ ] [Project idea 1]
- [ ] [Project idea 2]

**Intermediate**:
- [ ] [Project idea 3]
- [ ] [Project idea 4]

**Advanced**:
- [ ] [Project idea 5]
- [ ] [Project idea 6]

---

## ✍️ Reflection Journal

### What I Learned

Write 2-3 paragraphs about:
- The most interesting thing you learned
- Something that surprised you
- A concept that finally "clicked"

**Your Reflection**:

___________________________________________

___________________________________________

___________________________________________

### Challenges Faced

What was the hardest part of this phase?

**Challenge**: ___________________________________________

**How I overcame it**: ___________________________________________

**What I'd do differently next time**: ___________________________________________

### Questions for Further Study

What questions do you still have?

1. ___________________________________________
2. ___________________________________________
3. ___________________________________________

---

## 🎓 Completion Checklist

Mark each item when you've completed it:

### Understanding
- [ ] Can explain all key concepts in this phase to someone else
- [ ] Can trace execution through the code without looking
- [ ] Understand why design decisions were made
- [ ] Can compare with CPython's approach

### Implementation
- [ ] All code compiles without warnings
- [ ] All unit tests pass
- [ ] Completed all hands-on exercises
- [ ] Found and fixed all debugging challenges

### Comparison
- [ ] Read relevant CPython source files
- [ ] Understand differences between mini and full CPython
- [ ] Completed performance benchmark
- [ ] Identified bottlenecks and optimizations

### Documentation
- [ ] Read all ADRs for this phase
- [ ] Completed self-assessment quiz
- [ ] Wrote reflection journal entry
- [ ] Reviewed next phase preview

---

## 🚀 Ready for Next Phase?

### Prerequisites for Phase [X+1]

Before moving on, you should be able to:

- [ ] [Prerequisite 1]
- [ ] [Prerequisite 2]
- [ ] [Prerequisite 3]

### Preview of Phase [X+1]

Phase [X+1] will cover:
- [Topic 1]
- [Topic 2]
- [Topic 3]

**Preparation**:
- Read: [Suggested pre-reading]
- Review: [Concepts to refresh]

---

## 📈 Progress Tracking

**Phase X Completion**: _____ %

**Time Spent**: _____ hours

**Commits Completed**: ____ / ____

**Exercises Completed**: ____ / ____

**Overall Project Progress**: _____ %

---

## 🆘 Need Help?

### Stuck on a concept?
1. Re-read the relevant ADR
2. Check the CPython reference
3. Try drawing a diagram
4. Create an issue with your question

### Code not working?
1. Review test cases
2. Add debug prints
3. Use gdb to step through
4. Compare with CPython behavior

### Want to go deeper?
1. Read the recommended CPython source
2. Study the PEPs
3. Try the extension challenges
4. Write a blog post about what you learned

---

**Congratulations on completing Phase X!** 🎉

Continue to Phase [X+1]: `[next-phase-directory]/README.md`
