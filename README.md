# Expression Evaluation and Conversion System Using Stack in C

## About the Project

I created this project using C language as part of my Data Structures and Algorithms (DSA) learning.

The main purpose of this project is to understand how Stack works and how it can be used to convert and evaluate mathematical expressions.

In this project, I have used an array to implement Stack and performed different operations using Push and Pop functions.

## Features

This project includes the following operations:

1. Convert Infix expression into Postfix.
2. Convert Infix expression into Prefix.
3. Evaluate Postfix expression.
4. Evaluate Prefix expression.
5. Display operator precedence.
6. Exit the program.

## What is Stack?

Stack is a linear data structure that follows the LIFO (Last In First Out) principle.

It means the element inserted last will be removed first.

In this project, I have used Stack to store operators and operands while converting and evaluating expressions.

## Expressions Used

There are three types of expressions used in this project.

**1. Infix Expression**

In this expression, the operator is written between operands.

Example: `A+B*C`

**2. Postfix Expression**

In this expression, the operator is written after operands.

Example: `ABC*+`

**3. Prefix Expression**

In this expression, the operator is written before operands.

Example: `+A*BC`

## Concepts I Used

While making this project, I used the following C programming and DSA concepts:

- Stack implementation using arrays
- Push and Pop operations
- Functions in C
- Arrays and strings
- Switch-case statements
- Loops and conditional statements
- Operator precedence
- Expression conversion and evaluation

## How the Program Works

When we run the program, a menu appears on the screen.

The user can select any operation by entering its number.

After selecting an option, the program asks for an expression and performs the selected operation using Stack.

The result is displayed on the screen.

## Sample Output

**Infix to Postfix**

Input:
```text
A+B*C
```

Output:
```text
ABC*+
```

**Infix to Prefix**

Input:
```text
A+B*C
```

Output:
```text
+A*BC
```

**Postfix Evaluation**

Input:
```text
23*5+
```

Output:
```text
Result: 11
```

**Prefix Evaluation**

Input:
```text
+*235
```

Output:
```text
Result: 11
```

## How to Run

First, compile the C file using GCC:

```bash
gcc expression_system.c -o expression_system
```

Then run the program:

For Windows:
```bash
expression_system.exe
```

For Linux:
```bash
./expression_system
```

## Limitations

Currently, this project has some limitations:

- It supports single-character operands during conversion.
- It supports single-digit numbers during evaluation.
- Spaces are not supported in expressions.
- Decimal numbers and unary operators are not supported.

## What I Learned

While making this project, I understood how Stack works and how its operations are used in real programming problems.

I also got practical experience with arrays, functions, strings and conditional statements in C.

This project helped me understand the concept of Infix, Prefix and Postfix expressions more clearly.

---

**Language:** C  
**Project Topic:** Data Structures and Algorithms  
**Main Concept:** Stack  
**Project Type:** Mini Project
