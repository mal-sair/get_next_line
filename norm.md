# WeThinkCode_ C Programming Norm

**Version 2.0.1**

## Overview

This document describes the applicable coding standard (Norm) at WeThinkCode_. All C projects must respect this Norm unless otherwise specified. Violations result in a score of 0 for the exercise or entire project.

## I. Foreword

### Purpose
1. Format and standardize code for easy reading and understanding by students, staff, and yourself
2. Guide you in writing short and simple code

### Enforcement
- All C files must respect the Norm
- Checked by graders using "Norminette"
- Only Norminette's verdict is considered during evaluations
- One Norm error = same penalty as 10 Norm errors

## II. The Norm Rules

### II.1 Denomination (Naming)

**Mandatory:**
- Structure names: start with `s_`
- Typedef names: start with `t_`
- Union names: start with `u_`
- Enum names: start with `e_`
- Global variable names: start with `g_`
- Variables and functions: lowercase, digits, and `_` only (Unix Case)
- Files and directories: lowercase, digits, and `_` only
- File must compile
- Only standard ASCII characters allowed

**Advice:**
- Use explicit or mnemonic names (except counters)
- Abbreviations allowed if they shorten original name intelligibly
- Multi-word names: separate with `_`
- All identifiers in English
- Global variables must be justifiable

### II.2 Formatting

**Mandatory:**
- All files begin with standard school header (first line)
- Indent with 4-space tabulations (real tabs, not spaces)
- Functions: maximum 25 lines (excluding curly brackets)
- Lines: maximum 80 columns (tabs count as spaces they represent)
- One instruction per line
- Empty lines must be truly empty (no spaces/tabs)
- Lines cannot end with spaces or tabs
- New line after each curly bracket or control structure end
- Comma/semicolon followed by space (except end of line)
- Binary/ternary operators separated by exactly one space
- C keywords followed by space (except type keywords like int, char, float, sizeof)
- Variable declarations indented on same column
- Asterisks (*) for pointers stuck to variable names
- One variable declaration per line
- No declaration + initialization on same line (except globals/statics)
- Declarations at function beginning, separated by empty line
- No empty lines between declarations or implementations
- Multiple assignments forbidden
- New lines after instructions allowed with proper indentation

### II.3 Function Parameters

**Mandatory:**
- Maximum 4 named parameters per function
- Functions with no arguments: explicitly prototype with `void`

### II.4 Functions

**Mandatory:**
- Function prototypes must have named parameters
- Functions separated by empty line
- Maximum 5 variables per block

**Advice:**
- Function identifiers aligned within same file
- Same rule applies to header files

### II.5 Typedef, Struct, Enum, Union

**Mandatory:**
- Add tabulation when declaring struct, enum, or union
- Single space in type when declaring struct/enum/union variables
- Tabulation between typedef parameters
- Typedef name aligned with struct/union/enum name
- Cannot declare structures in .c files

### II.6 Headers

**Mandatory:**
- Header files contain: inclusions, declarations, defines, prototypes, macros
- All includes at beginning of file
- Protect from double inclusion (ft_foo.h → FT_FOO_H macro)
- Function prototypes exclusively in .h files
- No unused header inclusions

**Advice:**
- All header inclusions must be justified

### II.7 Macros and Pre-processors

**Mandatory:**
- No "defines" that explain/describe code
- No multiline macros
- Only macro names are uppercase
- Indent characters following #if, #ifdef, #ifndef

### II.8 Forbidden Constructs

**Mandatory - NOT ALLOWED:**
- `for` loops
- `do...while` loops
- `switch` statements
- `case` statements
- `goto` statements
- Interlinked ternary operators (`?`)
- VLAs (Variable Length Arrays)

### II.9 Comments

**Mandatory:**
- Comments allowed in source files
- No comments inside function bodies
- Comments start/end with single line
- Intermediate lines align and start with `**`
- No `//` comments

**Advice:**
- Comments in English and useful
- Comments cannot justify poor functions

### II.10 Files

**Mandatory:**
- Cannot include .c files
- Maximum 5 function definitions per .c file

### II.11 Makefile

**Mandatory Rules:**
- `$(NAME)`, `clean`, `fclean`, `re`, `all` rules required
- No relinking (project considered non-functional)
- Multibinary projects: rule for both binaries + specific rules for each
- Library projects: Makefile must compile library automatically
- All source files explicitly added to Makefile

## Quick Reference Checklist

### File Structure
- [ ] Standard header at top
- [ ] All includes at beginning
- [ ] Header guards in .h files
- [ ] Maximum 5 functions per .c file

### Naming
- [ ] Structures: `s_name`
- [ ] Typedefs: `t_name`
- [ ] Unions: `u_name`
- [ ] Enums: `e_name`
- [ ] Globals: `g_name`
- [ ] Variables/functions: lowercase + underscore only

### Formatting
- [ ] 4-space tabs for indentation
- [ ] Maximum 25 lines per function
- [ ] Maximum 80 columns per line
- [ ] One instruction per line
- [ ] Proper spacing around operators
- [ ] Pointer asterisks attached to variable names

### Functions
- [ ] Maximum 4 parameters
- [ ] Named parameters in prototypes
- [ ] `void` for no parameters
- [ ] Maximum 5 variables per block
- [ ] Empty line between functions

### Forbidden
- [ ] No for/do-while/switch/case/goto
- [ ] No ternary operator chains
- [ ] No VLAs
- [ ] No comments in function bodies
- [ ] No global variables (unless justified)

## AI Processing Notes

This norm is designed for:
- **Code readability and consistency**
- **Learning good programming practices**
- **Avoiding complex constructs during learning phase**
- **Standardizing code across all students**

Key restrictions focus on simplicity and clarity, making code easier to debug and understand during the learning process.
