<div align="center">

# competitive-programming-workspace

A C++ console application designed to help competitive programmers organize their code templates and track their problem-solving progress in one place.

</div>

---

## Core Modules

<table>
<tr>
<td width="33%" valign="top">

### 1. Template Manager

Organize code templates into custom categories, with tools to create, import, view, edit, rename, and delete templates.

</td>
<td width="33%" valign="top">

### 2. Daily Tracker

Track daily problem-solving activity, including problem status, time spent, topics, notes, and pending upsolves.

</td>
<td width="33%" valign="top">

### 3. Search Engine

A substring-based search engine for finding code templates, categories, problem topics, and notes using partial keywords.

</td>
</tr>
</table>

<details>
<summary><strong>Click to view: Application Main Menu</strong></summary>

```text
+--------------------------------------------------+
|       Competitive Programming Workspace         |
+--------------------------------------------------+

                   +-------------+
                   |  Main menu  |
                   +-------------+

  [1]  Template Manager
  [2]  Daily Tracker
  [3]  Search
  [4]  Exit

--------------------------------------------------

  Choose an option: >
````

</details>

---

## 1. Template Manager Overview

Templates are organized into Categories, and each Category contains its own related Templates.

For example, **Data Structures** is a Category that contains Templates such as:
- Segment Tree
- Sparse Table
- And so on.

<details>
<summary><strong>Click to view: Template Manager Menu</strong></summary>

```text
+--------------------------------------------------+
|                 Template manager                 |
+--------------------------------------------------+

  [1]  Search
  [2]  Add Category
  [3]  Edit Category
  [4]  Return to Main Menu

                  +-------------+
                  |  Categories |
                  +-------------+

  [5]  DP
  [6]  Strings
  [7]  Graphs
  [8]  Trees

--------------------------------------------------

  Choose an option: >
```
</details>

---

You have all the necessary functions to manage Categories, including editing, deleting, and searching for Categories.

Inside each Category, you can manage its Templates, add new Templates, edit existing ones, and search for Templates. All the necessary functions are available.
Example:

<details>
<summary><strong>Click to view: Category Menu</strong></summary>

```text
+--------------------------------------------------+
|                        DP                        |
+--------------------------------------------------+

  [1]  Search
  [2]  Add Template
  [3]  Edit Template
  [4]  Return to Main Menu

                  +-------------+
                  |  Templates  |
                  +-------------+

  [5]  LIS.cpp
  [6]  LCS.cpp
  [7]  Knapsack.cpp

--------------------------------------------------

  Choose an option: >
```

</details>

---

## 2. Daily Tracker Overview

The Daily Tracker is organized into Days, and each Day contains the Problems you worked on during that day.

Each Problem contains the following information:

- **Problem Link:** Contains the problem URL.
- **Status:**
  - `1 - Accepted (ACC):` You solved the problem on your first attempt.
  - `2 - Hint:` You solved the problem with the help of a hint.
  - `3 - Upsolve:` You left the problem unsolved and need to upsolve it.
- **Time (minutes):** The time spent solving the problem, measured in minutes.
- **topic/s:** The topic used to solve the problem.
- **Notes:** Your notes about the problem.

Each Day also displays the **Total Minutes** spent solving problems during that day. This value is automatically updated whenever a Problem is added, removed, or its solving time is modified.

<details>
<summary><strong>Click to view: Day Page</strong></summary>

```text
+--------------------------------------------------+
|                 Daily tracker                    |
+--------------------------------------------------+

  [1]  Search
  [2]  Start Day
  [3]  Need to Upsolve
  [4]  Return to Main Menu

                     +--------+
                     |  Days  |
                     +--------+

  [5]  11/27/2026
  [6]  11/26/2026
  [7]  11/25/2026

--------------------------------------------------

  Choose an option: >
```

</details>

---

You have all the necessary functions to add, delete, edit, and search for Problems.

You can also manage Days by adding, editing, and searching for Days.

<details>
<summary><strong>Click to view: Daily Tracker Menu</strong></summary>

```text
+--------------------------------------------------+
|                 Daily tracker                    |
+--------------------------------------------------+

                  +--------------+
                  |  11/27/2026  |
                  +--------------+

  Total Minutes: 125

  [1]  Search
  [2]  Add Problem
  [3]  Edit Problem
  [4]  Return to Previous Page
  [5]  Return to Main Menu

                  +-------------+
                  |  Problems   |
                  +-------------+


  Problem Link: [Problem URL]
  State: Accepted
  Time (minutes): 45
  Topic: Binary Search
  Notes: Binary Search on Answer

--------------------------------------------------

  Choose an option: >
```

</details>

---

There is also a dedicated section called **Need to Upsolve**. It collects all Problems whose status is `Upsolve` and displays them together in one place.

Example:

<details>
<summary><strong>Click to view: Need to Upsolve Page</strong></summary>

```text
+--------------------------------------------------+
|                Need to upsolve                   |
+--------------------------------------------------+

  [1]  Return to Main Menu

                +-------------------+
                |  Pending Problems |
                +-------------------+

  Total Problems: 5

  [2]  Problem Link
       Date: 11/27/2026

  [3]  Problem Link
       Date: 11/26/2026

  [4]  Problem Link
       Date: 11/25/2026

  [5]  Problem Link
       Date: 11/24/2026

--------------------------------------------------

  Choose an option: >
```

</details>

---

## 3. Search Engine Overview

The project uses a **Substring Search Engine**.

For example, when searching for `ree`, the search results can include `Segment Tree`.

The search engine is very fast, with a time complexity of:

\[
O(m log n)
\]

Where:
- `m` is the length of your search query.
- `n` is the length of the data you are searching through.

This makes the search operation extremely fast, with practically unnoticeable search time.

## How to Set Up the Application

To download the project to your computer, clone the repository:

```bash
git clone https://github.com/ZeyadMahmoud2/CP-Workspace.git
```
After cloning the repository:

1. Navigate to `src/main.cpp` and open it.
2. Run the code.