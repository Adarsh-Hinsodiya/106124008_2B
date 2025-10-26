# Task 2b - Astroworld Tragedy

## Problem Overview
This program solves the Astroworld phone distribution problem, which involves:
1. **Subtask 1**: Finding the minimum number of phones needed to ensure all family members can communicate
2. **Subtask 2**: Counting pairs of phones whose communication range (measured in cacti) falls outside a given range

## Problem Description

### Subtask 1 (25 points)
Given a family tree represented as a binary tree in level-order traversal:
- Each member who receives a phone can share it with their parent or children
- Members without phones can only receive (cannot share further)
- Find the minimum number of phones needed so everyone has access to communication

### Subtask 2 (25 points)
Once we know `m` phones are needed:
- Each phone has a prime value (1st phone = 2, 2nd phone = 3, 3rd phone = 5, etc.)
- Communication range between two phones is measured as XOR of their prime values
- Count how many pairs have XOR values outside the range `[l, r]`

## Algorithm Explanation

### Subtask 1: Minimum Phones (Greedy DFS)
The algorithm uses a three-state approach:
- **State 0**: Node needs coverage (not covered)
- **State 1**: Node has a phone (can cover parent and children)
- **State 2**: Node is covered (either has phone or covered by child/parent)

**Strategy**:
1. Post-order traversal (children before parent)
2. If any child is uncovered (State 0), current node MUST have a phone
3. If any child has a phone, current node is automatically covered
4. Otherwise, current node needs coverage from its parent

This greedy approach ensures minimal phones while guaranteeing full coverage.

### Subtask 2: XOR Pair Counting
1. Generate first `m` prime numbers using trial division
2. Calculate XOR for all pairs: `primes[i] ^ primes[j]`
3. Count pairs where `XOR < l` or `XOR > r`

**Time Complexity**: O(m²) for checking all pairs

## Compilation

```bash
gcc main.c -o astroworld -Wall -std=c99
```

Or simply:
```bash
gcc main.c
./a.out
```

## Input Format

### For Subtask 1 Only:
```
n
level_order[0] level_order[1] ... level_order[n-1]
```

### For Both Subtasks:
```
n
level_order[0] level_order[1] ... level_order[n-1]
l r
```

**Important Notes**:
- `level_order[i]` is either 1 (valid node) or 0 (null node)
- All numbers on the second line should be space-separated
- `l` and `r` should be on the same line, space-separated
- Ensure the array has exactly `n` elements

## Output Format

### Subtask 1:
```
m
```
Where `m` is the minimum number of phones required.

### Both Subtasks:
```
m
x
```
Where:
- `m` = minimum phones required
- `x` = number of pairs with XOR outside range `[l, r]`

## Usage Examples

### Example 1: Subtask 1 Only
**Input** (`input1.txt`):
```
9
1 1 0 1 0 1 0 0 1
```

**Run**:
```bash
./astroworld < input1.txt
```

**Output**:
```
2
```

### Example 2: Both Subtasks
**Input** (`input2.txt`):
```
19
1 1 1 1 1 0 1 0 1 1 0 1 0 0 0 0 0 0 1
3 5
```

**Run**:
```bash
./astroworld < input2.txt
```

**Output**:
```
4
4
```

**Explanation**:
- 4 phones needed
- Prime values: [2, 3, 5, 7]
- XOR pairs: (2⊕3)=1, (2⊕5)=7, (2⊕7)=5, (3⊕5)=6, (3⊕7)=4, (5⊕7)=2
- Pairs outside [3,5]: 1, 7, 6, 2 → 4 pairs

### Example 3: Interactive Input
```bash
./astroworld
```
Then type:
```
23
1 1 1 1 1 0 1 1 0 0 1 0 0 0 1 1 1 1 1 0 1 1 0
7 13
```

**Output**:
```
5
6
```

## Testing

Create multiple test files for validation:

```bash
# Test 1
echo "9
1 1 0 1 0 1 0 0 1" > test1.txt

# Test 2
echo "19
1 1 1 1 1 0 1 0 1 1 0 1 0 0 0 0 0 0 1
3 5" > test2.txt

# Test 3
echo "23
1 1 1 1 1 0 1 1 0 0 1 0 0 0 1 1 1 1 1 0 1 1 0
7 13" > test3.txt

# Run all tests
for f in test*.txt; do
    echo "Testing $f:"
    ./astroworld < $f
    echo "---"
done
```

## Assumptions

1. Input is well-formed and follows the specified format
2. Level-order array correctly represents a valid binary tree
3. `n` matches the actual number of elements in the array
4. For Subtask 2: `0 ≤ l ≤ r ≤ 2e6`
5. Maximum tree size: `n ≤ 3e5`

## Memory Management

The program properly manages memory:
- Allocates memory for level-order array
- Builds tree dynamically
- Frees all allocated memory before exit
- No memory leaks (all malloc calls have corresponding free)

## Constraints

1. 1 ≤ n ≤ 3e5
2. level_order[i] ∈ {0, 1}
3. 0 ≤ l ≤ r ≤ 2e6

## Time Complexity

- **Tree Construction**: O(n) - level-order traversal
- **Subtask 1 (Min Phones)**: O(n) - single DFS traversal
- **Prime Generation**: O(m × √p) where p is the m-th prime
- **Subtask 2 (Pair Counting)**: O(m²) - checking all pairs

**Overall**: O(n + m²)

## Space Complexity

- Tree storage: O(n)
- Queue for construction: O(n)
- Prime array: O(m)
- Recursion stack: O(h) where h is tree height

**Overall**: O(n)

## Author Notes

- This implementation includes both subtasks
- The code is modular and well-commented
- Edge cases are handled (empty trees, single nodes, etc.)
- Input validation ensures robust execution

## Submission Checklist

- [x] Compiles without warnings
- [x] Handles both subtasks correctly
- [x] Proper memory management (no leaks)
- [x] Works with file input redirection
- [x] Matches expected output format
- [x] Includes proper documentation

## License

This code is submitted as part of CSPC32 - Data Structures Assignment 2, Task 2b.