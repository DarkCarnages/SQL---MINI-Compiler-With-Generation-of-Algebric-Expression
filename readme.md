# SQL MINI Compiler With Generation of Algebraic Expression

## Overview

This project is a mini SQL compiler developed using:

* C
* Flex (Lexical Analysis)
* Bison (Parsing)

The compiler supports:

* Lexical Analysis
* Parsing
* AST Generation
* Semantic Analysis
* Query Execution
* Relational Algebra Generation
* Optimized Relational Algebra
* Execution Plan Generation
* Optimized SQL Query Generation
* Cost Analysis
* Join Queries
* Aggregation Functions
* GROUP BY
* HAVING
* ORDER BY (ASC/DESC)

---
# Example input to test all the fuctions

'''sql
SELECT COUNT(*) FROM student WHERE age > 20 GROUP BY age HAVING COUNT(*) > 0 ORDER BY age DESC;
'''

# Supported SQL Features

## SELECT Queries

```sql
SELECT name FROM student;
```

---

## WHERE Clause

```sql
SELECT name FROM student WHERE age > 20;
```

---

## Logical Operators

```sql
SELECT name FROM student WHERE age > 20 AND age < 30;
```

```sql
SELECT name FROM student WHERE age > 20 OR age < 18;
```

---

## Aggregation Functions

### COUNT

```sql
SELECT COUNT(*) FROM student;
```

### SUM

```sql
SELECT SUM(age) FROM student;
```

### AVG

```sql
SELECT AVG(age) FROM student;
```

### MIN

```sql
SELECT MIN(age) FROM student;
```

### MAX

```sql
SELECT MAX(age) FROM student;
```

### UPPER

```sql
SELECT UPPER(name) FROM student;
```

---

# GROUP BY

```sql
SELECT COUNT(*) FROM student GROUP BY age;
```

---

# HAVING Clause

```sql
SELECT COUNT(*) FROM student GROUP BY age HAVING COUNT(*) > 0;
```

---

# ORDER BY

## ASC

```sql
SELECT name, age FROM student ORDER BY age ASC;
```

## DESC

```sql
SELECT name, age FROM student ORDER BY age DESC;
```

---

# JOIN Queries

```sql
SELECT student.name, marks.score FROM student, marks WHERE student.id = marks.id;
```

---

# Complete SQL Pipeline

```text
SQL Query
   ↓
Lexer (Flex)
   ↓
Parser (Bison)
   ↓
AST Generation
   ↓
Semantic Analysis
   ↓
Query Execution
   ↓
Relational Algebra Generation
   ↓
Optimized Relational Algebra
   ↓
Execution Plan Generation
   ↓
Optimized SQL Query
   ↓
Cost Analysis
```

---

# Project Structure

```text
.
├── lexer.l
├── parser.y
├── ast.h
├── ast.c
├── semantic.h
├── semantic.c
├── symbol_table.h
├── symbol_table.c
├── executor.c
├── printer.c
├── ra.c
├── optimizer.c
├── plan.c
├── sql_generator.c
├── cost.c
├── join_optimizer.c
├── trace.c
├── trace.h
├── main.c
└── README.md
```

---

# Commands To Run

## Step 1 — Generate Lexer

```powershell
flex lexer.l
```

---

## Step 2 — Generate Parser

```powershell
bison -d parser.y
```

---

## Step 3 — Compile Project

```powershell
gcc lex.yy.c parser.tab.c ast.c printer.c semantic.c symbol_table.c executor.c ra.c optimizer.c plan.c sql_generator.c cost.c join_optimizer.c trace.c main.c -o sql.exe
```

---

## Step 4 — Run Compiler

```powershell
./sql.exe
```

---

# Example Queries

## Basic Query

```sql
SELECT name FROM student;
```

---

## WHERE Query

```sql
SELECT name FROM student WHERE age > 20;
```

---

## AND Query

```sql
SELECT name FROM student WHERE age > 20 AND age < 30;
```

---

## Aggregation Query

```sql
SELECT AVG(age) FROM student;
```

---

## GROUP BY Query

```sql
SELECT COUNT(*) FROM student GROUP BY age;
```

---

## HAVING Query

```sql
SELECT COUNT(*) FROM student GROUP BY age HAVING COUNT(*) > 0;
```

---

## ORDER BY Query

```sql
SELECT name, age FROM student ORDER BY age DESC;
```

---

## JOIN Query

```sql
SELECT student.name, marks.score FROM student, marks WHERE student.id = marks.id;
```

---

# Example Full Output

## Input Query

```sql
SELECT name, age FROM student ORDER BY age DESC;
```

---

## Output

```text
--- PARSING TRACE ---
ACTION     | TOKEN
-------------------------------
SHIFT      | SELECT
SHIFT      | COMMA
SHIFT      | FROM
SHIFT      | ORDER
SHIFT      | BY
SHIFT      | DESC

Parsing Successful!

--- AST TREE ---
QUERY
 |-- SELECT
 |     |-- name
 |     |-- age
 |-- FROM
 |     |-- student
 |-- ORDER BY
 |     |-- age DESC
-----------------

--- QUERY RESULT ---
Bob 25
John 22
Alice 19
---------------------

--- RELATIONAL ALGEBRA ---
TAU(age DESC)
  |
PI(name, age)
  |
student
---------------------------

--- OPTIMIZED RELATIONAL ALGEBRA ---
TAU(age DESC)
  |
PI(name, age)
  |
student
-----------------------------------

--- EXECUTION PLAN ---
Projection(name, age)
  |
Table Scan(student)
-----------------------

--- OPTIMIZED SQL QUERY ---
SELECT name, age FROM student ORDER BY age DESC;
----------------------------

--- COST ANALYSIS ---
Original Plan Cost   : 4
Optimized Plan Cost  : 4
Improvement          : 0.00%
----------------------
```

---

# Relational Algebra Operators Used

| Operator | Meaning            |
| -------- | ------------------ |
| PI       | Projection         |
| SIGMA    | Selection          |
| TAU      | Sorting / ORDER BY |
| JOIN     | Join Operation     |
| GAMMA    | GROUP BY           |

---

# Current Compiler Capabilities

```text
✔ SELECT
✔ WHERE
✔ AND / OR
✔ Aggregation Functions
✔ GROUP BY
✔ HAVING
✔ ORDER BY
✔ ASC / DESC
✔ JOIN
✔ AST Generation
✔ Semantic Analysis
✔ Query Execution
✔ Relational Algebra Generation
✔ Query Optimization
✔ Execution Plan Generation
✔ SQL Regeneration
✔ Cost Analysis
✔ Parsing Trace
```

