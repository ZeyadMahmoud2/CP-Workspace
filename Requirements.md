# CP Workspace — Requirements Document

| Field | Value |
|---|---|
| Project Name | CP Workspace |
| Document Type | Functional Requirements Document |
| Version | 1.0 |
| Last Updated | November 27, 2026 |
| Application Type | Console Application |
| Data Storage | File Handling |

---

## 1. Project Overview

CP Workspace is a Console Application designed to organize and manage the user's Competitive Programming work.

The application is divided into three main modules:

1. **Template Manager** — manages the user's code templates and their categories.
2. **Daily Tracker** — records and tracks the problems the user solves each day.
3. **Main Search** — provides a unified entry point to the global search functionality available in Template Manager and Daily Tracker.

The application uses **File Handling** to store its data.

This document defines the functional requirements agreed upon for the current project scope. Technical design decisions are intentionally excluded and will be discussed in a separate Technical Design phase.

---

## 2. Main Menu

When the application starts, the following main menu is displayed:

```text
================================
          CP WORKSPACE
================================

1. Template Manager
2. Daily Tracker
3. Search
4. Exit

================================
Choose an option:
```

### 2.1. Template Manager

Opens the module responsible for managing templates and categories.

### 2.2. Daily Tracker

Opens the module responsible for recording and tracking daily problems.

### 2.3. Search

Opens the unified search interface available in the application.

### 2.4. Exit

Closes the application and terminates its execution.

---

## 3. Template Manager

Template Manager is responsible for organizing and managing the user's code templates.

### 3.1. Template Manager Main Page

When the user enters Template Manager, the following options are displayed:

1. Search
2. Add Category
3. Edit Category
4. Return to Main Menu

The application then displays all existing categories. Each category has its own selectable number.

Example:

```text
================================
        TEMPLATE MANAGER
================================

1. Search
2. Add Category
3. Edit Category
4. Return to Main Menu

--------------------------------
          CATEGORIES
--------------------------------

5. DP
6. Strings
7. Graphs
8. Trees

--------------------------------
Choose an option:
```

The user can open any category by selecting its corresponding number.

### 3.2. Add Category

The user can add a new category by entering its name.

Requirements:

- The category name must be unique.
- The application must reject an attempt to add a category whose name already exists.
- A successfully added category must appear in the categories list.

### 3.3. Edit Category

The Edit Category page contains the following options:

1. Rename Category
2. Delete Category
3. Return to Previous

#### Rename Category

- The user selects an existing category and then enters its new name.
- Both the category name and the actual directory name must be changed.

#### Delete Category

- The user selects an existing category to delete.
- Deleting a category also deletes all files contained inside its directory.

#### Return to Previous

Returns to the Template Manager main page.

### 3.4. Category Page

When the user selects a category, the application displays the following options:

1. Search
2. Add Template
3. Edit Template
4. Return to Main Menu

The application then displays all templates inside the current category. Each file has its own selectable number.

Example:

```text
================================
               DP
================================

1. Search
2. Add Template
3. Edit Template
4. Return to Main Menu

--------------------------------
            TEMPLATES
--------------------------------

5. Binary Search.cpp
6. LIS.cpp
7. LCS.cpp
8. Knapsack.cpp

--------------------------------
Choose an option:
```

### 3.5. Add Template

The Add Template page contains three options:

1. New
2. Add File
3. Return to Previous

#### New

The user enters a new file name and then enters the template or code to be saved in that file.

Requirements:

- The user can enter multi-line content.
- The user ends content entry by typing `00` on a separate line.
- The application saves the content entered by the user as it was provided.
- The application must not add any default code or content.

#### Add File

The user provides the following information:

- The original path of the file on the user's device.
- The file name.
- The file extension, such as `.cpp` or `.txt`.

The application copies the specified file into the directory of the current category while preserving its content.

#### Return to Previous

Returns to the current Category Page.

### 3.6. Edit Template

The Edit Template page contains four options:

1. Rename Template
2. Remove Template
3. Edit
4. Return to Previous

#### Rename Template

The user selects an existing file and changes its name.

#### Remove Template

The user selects an existing file and deletes it.

#### Edit

- The user selects a file.
- The application displays the file's current content.
- The application then asks the user to enter the new content.
- The new content completely replaces the old content.
- The user can enter multi-line content and ends the input by typing `00` on a separate line.

#### Return to Previous

Returns to the current Category Page.

### 3.7. Display Template

When the user selects any template file, the application displays the file name and its actual saved content.

Requirements:

- The displayed content must match the saved file content exactly.
- The application must not add, remove, or modify any content while displaying the file.
- The same display page and navigation options are used whether the file is opened through normal navigation or through Search results.

Example:

```text
================================
        BINARY SEARCH.CPP
================================

    [Actual saved file content]

--------------------------------
1. Return to Previous Page
2. Return to Main Menu
--------------------------------
```

Navigation:

- **1. Return to Previous Page:** Returns to the list of files inside the current category.
- **2. Return to Main Menu:** Returns to the application's main menu, CP Workspace.

The same display behavior and navigation options apply when a template is opened from Search results.

### 3.8. Template Manager Search

Template Manager supports two types of search.

#### A. Global Search

Global Search is available on the Template Manager main page.

It searches:

- The names of all files inside all categories.
- The names of all categories.

The search is performed in two stages:

1. The application searches every category for matching file names.
2. The application searches category names and adds matching categories to the results.

The results are displayed grouped by category.

Example: searching for `sear` may produce the following results:

```text
================================
          SEARCH RESULTS
================================

1. Search
   1.1 Linear Search.cpp
   1.2 Binary Search.cpp

2. DP
   2.1 Search in DP.cpp

3. Searching Algorithms

4. Search Again
5. Return to Previous

Choose an option:
```

Result behavior:

- **Search** appears because its category name matches the query. Its matching files are also displayed underneath it.
- **DP** appears because it contains a matching file, even though the category name itself does not match.
- **Searching Algorithms** appears because its category name matches the query, even though it contains no matching files.
- If a category name matches the query but none of its files match, the application displays the category name only.
- Non-matching files must not be displayed just because their category name matches the query.

Selecting a result:

- Selecting a category number opens the normal Category Page, with all its usual functionality.
- Selecting a nested file number, such as `1.1`, opens that template directly in the Display Template page.

#### B. Category Search

Category Search is available inside each category.

It searches only the names of files inside the current category.

Requirements:

- It does not search file contents.
- It does not search other categories.
- It displays matching files in a numbered list.
- Selecting a file number opens that file directly in the Display Template page.
- The results page provides **Search Again** and **Return to Previous** options.

### 3.9. Template Manager Search Rules

The following rules apply to Template Manager search:

- All names are stored internally using lowercase characters.
- All spaces are converted to underscores (`_`).
- The original name is preserved for display to the user.
- The search query is converted to the same internal format before searching.
- Search uses Substring Matching.
- Search result ordering is not important; results may appear in any suitable order.
- All searches are executed only after the user presses Enter (**Search on Enter**).

Example:

| Display Name | Internal Name |
|---|---|
| `Seg Tree` | `seg_tree` |

Searching for `seg`, `tree`, or `eg_tr` can return the same item.

---

## 4. Daily Tracker

Daily Tracker is responsible for recording and tracking the problems the user solves each day.

### 4.1. Daily Tracker Main Page

When the user enters Daily Tracker, the following options are displayed:

1. Search
2. Start Day
3. Need to Upsolve
4. Return to Main Menu

The application then displays all recorded days, ordered from newest to oldest. Each day has its own selectable number.

Example:

```text
================================
          DAILY TRACKER
================================

1. Search
2. Start Day
3. Need to Upsolve
4. Return to Main Menu

--------------------------------
             DAYS
--------------------------------

5. 11/27/2026
6. 11/26/2026
7. 11/25/2026

--------------------------------
Choose an option:
```

### 4.2. Start Day

When the user selects Start Day:

1. The application obtains the current date from the device.
2. It checks whether a record for that date already exists.
3. If the date already exists, the application informs the user that the day has already been added and does not add it again.
4. If the date does not exist, the application adds a new day using the current date.

### 4.3. Day Page

When the user selects a day, the application displays the day page as follows:

```text
================================
          DAILY TRACKER
================================

          11/27/2026

Total Minutes: 125
--------------------------------
1. Search
2. Add Problem
3. Edit Problem
4. Return to Previous Page
5. Return to Main Menu

--------------------------------
          PROBLEMS
--------------------------------

[All problems and their details]

--------------------------------
```

#### Total Minutes

- Displays the total time spent solving problems during that day, in minutes.
- It is updated whenever a problem is added, removed, or its time is edited.
- No other statistics are displayed in the day summary.

#### Display Problems

All problems recorded for the day are displayed automatically with their details. The user does not need to select a problem to view its information.

### 4.4. Add Problem

When the user selects Add Problem, the application collects information in the following order.

#### 1. Problem Link

The user enters the problem URL.

#### 2. Problem State

The user selects one of the following three states:

1. Accepted
2. Hint
3. Upsolve

**When the selected state is Upsolve:**

- The problem is added to the current day's problems.
- The problem is also added to the Need to Upsolve list.
- The add operation ends here.
- The application does not ask the user to enter Time, Topic, or Notes.

**When the selected state is Accepted or Hint:**

The application asks the user to enter the following information:

**Time**

The time spent solving the problem, in minutes.

**Topic**

The topic associated with the problem. If the user does not want to specify a topic, they enter `#`.

**Notes**

Notes related to the problem. If the user does not want to add notes, they enter `#`.

After collecting the required information, the application saves the problem with all its details.

### 4.5. Edit Problem

When the user selects Edit Problem, the application displays the problems recorded for the current day as a numbered list. The user selects the number of the problem they want to edit.

After a problem is selected, the application displays the following options:

1. Remove
2. Edit Problem Time
3. Edit Problem Topic
4. Edit Problem Notes
5. Return to Previous Page

#### Remove

- Deletes the problem from the current day.
- If the problem has the Upsolve state and is still present in the Need to Upsolve list, it is also deleted from that list.
- If the problem has already been removed from the Need to Upsolve list, it is deleted only from the original day.

#### Edit Problem Time

The user enters a new time. The new value completely replaces the old value.

#### Edit Problem Topic

The user enters a new topic. The new value completely replaces the old value.

#### Edit Problem Notes

The user enters new notes. The new value completely replaces the old value.

#### Return to Previous Page

Returns to the current Day Page.

Additional rules:

- Problem Link cannot be edited after the problem is added.
- Problem State cannot be edited after the problem is added.
- Every edit completely replaces the previous value with the new value.
- Upsolve problems do not have Time, Topic, or Notes.

### 4.6. Problem Display

For Accepted and Hint problems, the application displays the following information:

```text
Problem Link: [Problem URL]

State: Accepted

Time (minutes): 25

Topic: binary_search

Notes: binary search on answer
```

For Upsolve problems, the application displays only:

```text
Problem Link: [Problem URL]

State: Upsolve
```

### 4.7. Need to Upsolve

This page collects all problems that the user still needs to upsolve.

Example:

```text
================================
          NEED TO UPSOLVE
================================

1. Return to Main Menu

--------------------------------

Total Problems: 5

--------------------------------

2. Problem Link
   Date: 11/27/2026

3. Problem Link
   Date: 11/26/2026

4. Problem Link
   Date: 11/25/2026

5. Problem Link
   Date: 11/24/2026

--------------------------------
```

#### Return to Main Menu

Returns to the Daily Tracker main page.

#### Total Problems

Displays the total number of problems currently present in the Need to Upsolve list.

#### Display Problems

- Each problem is displayed with its link and the date on which it was added.
- Problems are ordered from newest to oldest.
- Each problem has its own selectable number.

#### Selecting a Problem

When the user selects a problem number, that problem is removed directly from the Need to Upsolve list.

Important behavior:

- Removing a problem from this list does not delete it from its original day.
- The problem remains recorded in the day on which it was added.
- Its state in the original day remains Upsolve.
- The problem does not appear again in the Need to Upsolve list after being removed from it.

### 4.8. Daily Tracker Search

Daily Tracker supports two types of search.

#### A. Day Search

Day Search is available inside each Day Page.

It searches only the following two fields:

1. Topic
2. Notes

It does not search:

- Problem Link
- Time
- State

Problems containing the search query in either searchable field are displayed in the results.

The results page provides the following options:

- **Search Again**
- **Return to Previous**

Selecting Return to Previous returns the user to the current Day Page.

#### B. Global Search

Global Search is available on the Daily Tracker main page.

It searches across all recorded days.

The search process is as follows:

1. Search Topic and Notes inside every day.
2. Collect all matching problems.
3. Associate each matching problem with its corresponding date.
4. Display the results grouped by day.

Example: searching for `binary` may produce the following results:

```text
================================
          SEARCH RESULTS
================================

1. 11/27/2026

   Problem 1

   Problem Link: https://codeforces.com/...

   State: Accepted

   Time (minutes): 25

   Topic: binary_search

   Notes: binary search on answer

   Problem 2

   Problem Link: https://codeforces.com/...

   State: Hint

   Time (minutes): 40

   Topic: trees

   Notes: binary lifting

2. 11/25/2026

   Problem 3

   Problem Link: https://codeforces.com/...

   State: Accepted

   Time (minutes): 30

   Topic: binary_search

4. Search Again
5. Return to Previous
```

**Result display rules:**

- Only days containing matching problems are displayed.
- Under each day, only the problems matching the query are displayed.
- Not all problems recorded for a day are required to match the query.

**Selecting a result:**

- The only selectable result is the day number.
- Problems displayed under a day are for viewing only and do not have independently selectable numbers.
- When the user selects a day number, the application opens the normal Day Page and displays **all** problems recorded for that day, not only the problems that matched the search.
- Selecting Return to Previous returns the user to the Daily Tracker main page.

---

## 5. Main Search

Main Search is a unified place from which the user can access the two global search capabilities already available in the project.

It does not introduce a new search operation. Instead, it reuses the existing Global Search functionality of Template Manager and Daily Tracker.

### 5.1. Search Page

When the user selects Search from the Main Menu, the application asks for the search query first.

After the user enters the query and presses Enter, the following options are displayed:

```text
================================
             SEARCH
================================

Enter Search Query: binary

--------------------------------

1. Templates
2. Problems
3. Return to Main Menu

Choose an option:
```

### 5.2. Templates

When the user selects Templates:

- The application executes the same Global Search available in Template Manager.
- It searches the names of all categories.
- It searches the names of all templates.
- It displays the results using the same format as Template Manager Global Search.
- It uses the same search rules and navigation behavior.
- The results page provides Search Again and Return to Previous.

No separate or different search system is introduced.

### 5.3. Problems

When the user selects Problems:

- The application executes the same Global Search available in Daily Tracker.
- It searches Topic and Notes across all recorded days.
- It displays only the days that contain matching results.
- It displays the details of matching problems under each day.
- The only selectable result is the day number.
- Selecting a day opens its normal Day Page with all problems recorded for that day.
- The results page provides Search Again and Return to Previous.

### 5.4. Return to Main Menu

Returns to the application's main menu.

### 5.5. Main Search Rules

- The user enters the search query once before selecting the search type.
- If the user selects Templates, the entered query is used by Template Manager Global Search.
- If the user selects Problems, the entered query is used by Daily Tracker Global Search.
- Search Again asks the user for a new query and executes the same selected search type.
- Each search type keeps the same result display and navigation behavior as the corresponding module.

---

## 6. General Search Rules

The following rules are shared by all search functionality in the project.

### 6.1. Normalization

All names used for searching are stored internally according to the following rules:

- All characters are converted to lowercase.
- Spaces are converted to underscores (`_`).
- The original name is preserved for display to the user.

Example:

| Display Name | Internal Name |
|---|---|
| `Seg Tree` | `seg_tree` |

### 6.2. Substring Matching

The user does not need to enter the complete name to find a result.

Any contiguous part of the searchable name is sufficient.

For example, if the internal name is `seg_tree`, each of the following queries can return the same item:

- `seg`
- `tree`
- `eg_tr`
- `seg_tree`

The same Substring Matching behavior applies to all searchable fields in the project.

### 6.3. Search on Enter

All search operations follow this sequence:

1. The user enters a search query.
2. The user presses Enter.
3. The application executes the search.
4. The application displays the results.

There is no live search while the user is typing.

### 6.4. Search Again

After displaying the results of any search operation, the application provides a **Search Again** option.

When the user selects it:

- The application asks the user to enter a new search query.
- The application executes the search again.
- The application displays the new results.
- The user remains within the same type of search.

Search Again is available in:

- Template Manager Global Search.
- Template Manager Category Search.
- Daily Tracker Global Search.
- Daily Tracker Day Search.
- Main Search after selecting Templates or Problems.

### 6.5. Return to Previous

Every search results page provides a **Return to Previous** option.

It returns the user to the page from which the search was started.

Search is only a way to access data; it does not change the application's normal navigation behavior.

If the user opens a Category, Template, or Day from Search results, that page behaves exactly as it does during normal navigation. Returning from the opened page does not take the user back to the search results.

### 6.6. Search Results Ordering

Search result ordering is not important.

Results may be displayed in any suitable order. Alphabetical ordering or ranking by relevance is not required.

---

## 7. General Rules and Validation

### 7.1. Template Manager

- A category cannot be added if a category with the same name already exists.
- A file cannot be added to a category if a file with the same name already exists in that category, even if the file extensions are different.
- The same file name may exist in different categories.
- File name comparison inside the same category ignores the file extension.
- If the user enters an invalid path or invalid file data, the application displays an error and asks the user to enter the information again.
- The application must not continue an operation using invalid data.
- Deleting a category also deletes all files inside it.
- Renaming a category also renames its actual directory.

### 7.2. Daily Tracker

- The same day cannot be added more than once.
- The date is obtained from the device's current date.
- The same problem link may be added more than once on the same day.
- The same problem link may be added on different days.
- Problem Link cannot be edited after a problem is added.
- Problem State cannot be edited after a problem is added.
- The only available problem states are Accepted, Hint, and Upsolve.
- Upsolve problems appear both in their original day and in the Need to Upsolve list while they remain in that list.
- Removing a problem from its day also removes it from Need to Upsolve if it is still present there.
- Removing a problem only from Need to Upsolve does not remove it from its original day.
- Total Minutes is updated according to the current problems recorded in the day.

---

## 8. Project Scope and Exclusions

The current project phase defines the functional requirements of a Console Application that uses File Handling for data storage.

The requirements in this document describe the agreed user-visible behavior and functionality of the application.

The following topics are **outside the scope of this document** and will be discussed during the separate Technical Design phase:

- Data Structures selection.
- Search Algorithms selection.
- Search Index design.
- Class design and relationships.
- Source code and header file organization.
- File Handling implementation details.

No technical implementation decisions are established by this Requirements Document.
