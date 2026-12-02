# Lexical-Analyser-C

## 📌 Project Overview

The Lexical Analyzer is a C programming project designed to examine a source file and identify different types of tokens. It reads C source code from `input.txt`, classifies keywords, identifiers, constants, operators, delimiters, and preprocessor symbols, and detects common lexical and bracket-related errors.The application also validates binary, octal, hexadecimal, and decimal number formats, checks variable naming rules, and verifies the matching of curly braces, parentheses, and square brackets.

## ✨ Features

- **Keyword Identification:** Recognizes supported C keywords and distinguishes them from identifiers.
- **Identifier Recognition:** Identifies variable names and detects identifiers starting with numbers.
- **Number Validation:** Validates binary, octal, hexadecimal, and decimal number formats.
- **Bracket Validation:** Checks matching curly braces, parentheses, and square brackets.
- **String Recognition:** Identifies string literals and detects unterminated strings.
- **Operator Identification:** Recognizes supported arithmetic, relational, and assignment operators.
- **Delimiter Identification:** Identifies semicolons, commas, colons, and dots.
- **Preprocessor Recognition:** Identifies the preprocessor symbol `#`.
- **Error Detection:** Reports invalid number formats, unmatched closing brackets, unclosed brackets, and invalid characters.
- **Line Number Tracking:** Displays the line number associated with each identified token.

## 🛠️ Technologies Used

- C Programming Language
- GCC Compiler
- Standard C Libraries (`stdio.h`, `string.h`, `ctype.h`)
- File Handling
- Command-Line Development Environment

## 🧠 Concepts Implemented

- File Handling using `fopen()`, `fgetc()`, `ungetc()`, and `fclose()`
- String Manipulation and Comparison
- Character Handling using `isalpha()`, `isdigit()`, and `isxdigit()`
- Keyword Identification using `strcmp()`
- Tokenization and Lexeme Recognition
- Binary, Octal, Hexadecimal, and Decimal Number Validation
- Structures of Lexical Tokens through character arrays
- Conditional Statements and Loops
- Bracket Matching and Error Detection
- End-of-File Handling
- Input Validation

## 🎓 Learning Outcomes

- Gained an understanding of the basic principles of lexical analysis.
- Learned to read and process source code character by character.
- Improved knowledge of keyword and identifier recognition.
- Practiced validating different number formats using C.
- Developed logic for matching brackets and detecting syntax-related errors.
- Strengthened understanding of file handling and string manipulation.
- Practiced character classification using standard C library functions.
- Improved logical thinking and error-handling skills through practical C programming.
