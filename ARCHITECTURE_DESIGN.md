# CP Workspace — Design Architecture

A C++ console application designed to organize competitive programming templates and track daily problem-solving activity.

> **Note:** `Requirements.md` is the source of truth for all user-visible behavior. This document defines the technical architecture and how the application's components work together.

---

## 1. Architecture Overview

CP Workspace is divided into three main functional modules:

| Module | Responsibility |
|---|---|
| **Template Manager** | Manage Categories and their code templates |
| **Daily Tracker** | Manage Days, Problems, and the Need to Upsolve list |
| **Main Search** | Provide one entry point for searching Templates or Problems |

The application also contains five independent Search Engines organized into two hierarchical search systems.

### Main Architectural Principles

- Each Category has its own Template Search Engine and independent index.
- Each Day has its own Day Search Engine and independent index.
- Global Search Engines collect the results of their corresponding smaller engines.
- Main Search dispatches the query to only the selected global search engine.
- Original data and search indexes are stored separately.
- Indexes are rebuildable and do not replace the original data.
- Changes should affect only the relevant data and index files, not the entire project.

---

## 2. Storage Architecture

The project uses two separate storage directories:

1. `Data/` — stores all original application data.
2. `Indexes/` — stores all search indexes.

Both directories are located directly inside the project workspace.

### 2.1. Storage Layout

```text
CP Workspace/
│
├── Data/
│   ├── Templates/
│   │   └── DP/
│   │       └── LIS.cpp
│   │
│   └── DailyTracker/
│       ├── NeedToUpsolve.txt
│       │
│       ├── 27-11-2026/
│       │   └── Day.txt
│       │
│       └── 28-11-2026/
│           └── Day.txt
│
└── Indexes/
    ├── Templates/
    │   ├── Categories.txt
    │   └── 1.txt
    │
    └── DailyTracker/
        ├── Days.txt
        ├── 27-11-2026.txt
        └── 28-11-2026.txt
```

### 2.2. Data Directory

The `Data/` directory contains the actual application data.

**Templates**

- Each Category has its own directory.
- Each Template is stored as an individual file.
- Original file extensions are preserved, such as `.cpp` and `.txt`.

**DailyTracker**

- Each Day has its own directory named after its date.
- Each Day contains a `Day.data` file.
- `Day.data` stores the actual problem records and their information.

### 2.3. Indexes Directory

The `Indexes/` directory contains all search-related files.

All index files use the regular `.txt` extension and contain plain-text data.

**Templates Indexes**

| File | Responsibility |
|---|---|
| `Categories.txt` | Category registry and searchable Category names |
| `<CategoryID>.txt` | Search index for the templates of one Category |

**Daily Tracker Indexes**

| File | Responsibility |
|---|---|
| `Days.txt` | Day registry and references to existing Days |
| `<date>.txt` | Search index for the Problems of one Day |

### Storage Rules

- Original data is stored only inside `Data/`.
- Search indexes are stored only inside `Indexes/`.
- Category index files are named using their Category IDs.
- Day index files are named using their dates.
- Renaming a Category does not change its Category ID or its index filename.
- Index files can always be rebuilt from their corresponding original data.

---

## 3. Search Architecture

The Search System consists of five independent engines.

The engines are arranged hierarchically, starting from small, local search engines and moving toward global search engines.

### 3.1. Search Engine Hierarchy

```mermaid
flowchart TD
    M["MainSearchEngine"]

    C["CategoriesSearchEngine"]
    D["DaysSearchEngine"]

    T1["TemplateSearchEngine (DP)"]
    T2["TemplateSearchEngine (Graphs)"]

    P1["DaySearchEngine (27-11-2026)"]
    P2["DaySearchEngine (28-11-2026)"]

    M -->|"Templates"| C
    M -->|"Problems"| D

    C --> T1
    C --> T2

    D --> P1
    D --> P2
```

Each engine has a specific responsibility, and the larger engines reuse the results of the smaller ones.

### 3.2. TemplateSearchEngine

**Scope:** One Category.

This is the smallest Template Search Engine.

Each Category has its own independent search engine and index file.

Example:

```text
Indexes/
└── Templates/
    ├── 1.txt       # DP Search Index
    └── 2.txt       # Graphs Search Index
```

**Responsibilities:**

- Search only the names of templates inside its Category.
- Use its own index file.
- Return the matching templates.
- Return references to the matching template records.

It does not search:

- Template contents.
- Other Categories.
- Category names.

Every Category has its own independent search index.

### 3.3. CategoriesSearchEngine

**Scope:** The entire Template Manager.

This engine is the larger version of TemplateSearchEngine.

It combines two search operations:

**A. Category Names Search**

- Uses `Categories.txt`.
- Searches the names of all existing Categories.
- Maintains its own searchable index for Category names.

**B. Template Search Results**

- Executes the TemplateSearchEngine of each Category.
- Collects the matching template results from all Categories.

**Result Combination**

The engine combines both types of results and groups them by Category.

A Category appears when:

- Its name matches the search query, or
- At least one of its templates matches the search query.

Result behavior:

- If the Category name matches, the Category appears.
- If some templates match, only those matching templates appear underneath it.
- If the Category name matches but none of its templates match, only the Category name appears.
- If the Category name does not match but one or more templates match, the Category still appears with its matching templates.

The engine does not need to create another complete index containing all Category and Template names. It uses its own Category names index and the results returned by the smaller TemplateSearchEngines.

### 3.4. DaySearchEngine

**Scope:** One Day.

This is the smallest Daily Tracker Search Engine.

Each recorded Day has its own independent search engine and index file.

**Responsibilities:**

- Search only the `Topic` and `Notes` fields of Problems belonging to one Day.
- Use the corresponding `DayProblemsIndex`.
- Return matching Problems using their original Problem IDs.
- Return each matching Problem only once, even when both Topic and Notes match the query.

It does not search:

- Problem Links.
- Time.
- Problem State.
- Data belonging to other Days.

The `clsDaySearchEngine` receives a reference to one `clsDayProblemsIndex` and delegates the actual substring search to that index.

The `SearchableIndex` maps matching Corpus positions to their original Problem IDs and removes duplicate IDs from the results.

**Result Data**

The engine returns a collection of `clsProblemMatch` records. Each record contains the matching Problem ID.

The Day context identifies the original Day to which these Problem IDs belong.

### 3.5. DaysSearchEngine

**Scope:** The entire Daily Tracker.

This is the global Daily Tracker Search Engine.

It searches across all recorded Days by reusing their local DaySearchEngines.

**Execution Flow**

1. Read the recorded dates from `DaysIndex`.
2. Retrieve the corresponding `DayProblemsIndex` for each date through `IndexManager`.
3. Execute `DaySearchEngine` for that Day.
4. Collect the matching Problems.
5. Create a result group containing the Day date and its matching Problems.
6. Exclude Days that have no matching Problems.

**Result Behavior**

- Results are grouped by Day.
- Only Days containing matching Problems are returned.
- Only matching Problems are included under each Day.
- The order of Days follows the order provided by `DaysIndex`, from newest to oldest.
- Each Problem is identified by its original Problem ID within its Day.
- The combination of the Day date and Problem ID identifies the original Problem.

Selecting a Day result allows the application to load its normal Day data and display all its Problems, not only the matching ones.

The Search Engine returns result data only. It does not handle console output or navigation.

### 3.6. MainSearchEngine

**Scope:** The entire application.

MainSearchEngine is the highest-level search component.

It does not implement a separate search algorithm or maintain its own index.

It reuses the two existing global search engines:

1. CategoriesSearchEngine.
2. DaysSearchEngine.

**Execution Flow**

1. The user enters the search query.
2. The application displays the search type options.
3. The user selects Templates or Problems.
4. MainSearchEngine executes only the selected global search engine.
5. The selected engine returns its results.

Important:

- Both global engines are not executed simultaneously.
- Selecting Templates runs CategoriesSearchEngine only.
- Selecting Problems runs DaysSearchEngine only.
- Search Again keeps the user inside the currently selected search type.

---

## 4. Index Design

Every searchable index follows a common internal structure.

### 4.1. Searchable Index Components

1. **Records:** IDs, display names, and references to the original records.
2. **Corpus:** All searchable text combined into one string.
3. **Range Mapping:** Defines which section of the Corpus belongs to each record.
4. **Suffix Array:** Stores sorted suffix positions for efficient substring searching.

### 4.2. Index Files and Their Contents

| Index File | Contents |
|---|---|
| `Categories.txt` | Category IDs and names |
| `<CategoryID>.txt` | Template names and extensions for one Category |
| `<date>.txt` | Problem IDs, Topics, and Notes for one Day |
| `Days.txt` | Registry of existing Days |

`Days.txt` is a registry file, not a searchable Suffix Array index. Its purpose is to identify the existing Days and their individual search indexes.

### 4.3. Corpus

The Corpus contains normalized searchable text.

Rules:

- All searchable text is converted to lowercase.
- Spaces are replaced with underscores (`_`).
- `#` separates different text segments.
- `#` is reserved and cannot be used as part of a search query.
- A separate internal sentinel is used during Suffix Array construction.

Each Category index contains one searchable segment per template filename.

Each Day index contains up to two searchable segments per Problem:

- Topic.
- Notes.

### 4.4. Range Mapping

Each Range Mapping entry contains:

- `Start`
- `Length`
- `Record ID`
- `Field` (`TOPIC` or `NOTES`) for Day indexes.

Ranges are half-open:

`[Start, Start + Length)`

A binary search identifies the range containing a matching suffix.

The complete search query must fit inside the same range, preventing matches from crossing different records or fields.

Results are deduplicated by Record ID.

### 4.5. Suffix Array

The Suffix Array is built using:

**Prefix Doubling + Counting Sort**

Complexity:

- Construction Time: `O(N log N)`
- Auxiliary Space: `O(N)`

Searching uses two binary searches to identify the beginning and end of the matching suffix range.

No LCP Array is required.

### 4.6. Plain-Text Index Serialization Format

All search index files use plain-text serialization.

String fields are written and read using C++ `std::quoted`. This preserves spaces and supports empty strings, quotation marks, and backslashes.

Each record occupies one line.

The index files store the information required to reconstruct their corresponding in-memory index. The Corpus, Range Mapping, and Suffix Array are rebuilt from these records when the index is loaded; they are not serialized separately.

#### A. Categories Index

**File:**

```text
Indexes/Templates/Categories.txt
```

Each line contains:

```text
<CategoryID> "<CategoryName>"
```

Example:

```text
1 "Dynamic Programming"
2 "Graphs"
3 "Data Structures"
```

The Category ID is stored as an integer, followed by the quoted Category name.

When loaded, each record is added to `clsCategoriesIndex`, and its searchable Category name is added to the SearchableIndex.

#### B. Category Template Index

**File:**

```text
Indexes/Templates/<CategoryID>.txt
```

Each line contains:

```text
"<TemplateName>" "<Extension>"
```

Example:

```text
"LIS" ".cpp"
"Binary Search" ".cpp"
"Graph Template" ".txt"
```

The Template name and extension are stored separately.

The extension retains its leading dot.

The Category ID is determined by the index filename and does not need to be repeated inside the file.

When loaded, each record is reconstructed as a `clsTemplate`. Its full filename, consisting of its name and extension, is added to the SearchableIndex.

The local Template Record ID is its position in the loaded Template collection, starting from zero.

#### C. Day Problems Index

**File:**

```text
Indexes/DailyTracker/<date>.txt
```

Each line contains:

```text
<ProblemID> "<Topic>" "<Notes>"
```

Example:

```text
1 "binary_search" "binary search on answer"
2 "trees" "binary lifting"
3 "#" "#"
```

The Problem ID is stored as an integer, followed by the quoted Topic and Notes.

Only Accepted and Hint Problems are included in this index. Upsolve Problems are excluded because they do not have searchable Topic or Notes fields.

When loaded, each record is added to `clsDayProblemsIndex`:

- Topic is added as a searchable segment with the field `TOPIC`.
- Notes is added as a searchable segment with the field `NOTES`.

The two fields retain the same Problem ID, so a Problem matching both fields appears only once in the search results.

Values such as `#` may be stored in the index record, but they are not added as searchable Corpus segments.

#### D. Days Registry

**File:**

```text
Indexes/DailyTracker/Days.txt
```

Each line contains:

```text
"<date>"
```

Example:

```text
"28-11-2026"
"27-11-2026"
"26-11-2026"
```

Each record contains one quoted date.

The records are stored from newest to oldest.

When loaded, each date is added to `clsDaysIndex`.

This file is a registry only. It does not contain a Corpus, Range Mapping, or Suffix Array.

#### Serialization and Loading Rules

- The serialization order of records is preserved during reading and reconstruction.
- Each string field uses `std::quoted` for both writing and reading.
- Each record is separated by a newline.
- Empty strings are valid serialized string values.
- The original data remains the source of truth.
- The serialized index records are sufficient to rebuild the corresponding in-memory searchable structures.
- The Corpus, Range Mapping, and Suffix Array are reconstructed during loading using the same index-building logic used for newly built indexes.

---

## 5. Runtime Behavior

### 5.1. First-Run Initialization

When the application runs for the first time:

1. Determine the Desktop directory using Windows API.
2. Set the Workspace path to `Desktop/CP Workspace`.
3. Create the required Data directories.
4. Create the required Indexes directories.
5. Create the initial registry files:
   - `Categories.txt`
   - `Days.txt`

The application starts with an empty workspace.

No Categories, Templates, Days, or Problems are added automatically.

### 5.2. Existing Workspace

When the application starts and the Workspace already exists:

- Existing user data must be preserved.
- Existing index files must not be overwritten or cleared.
- Missing required directories or files should be handled safely.
- Missing or corrupted indexes can be rebuilt from the original data.

Initialization must not assume that the entire workspace is missing just because one required file or directory is absent.

### 5.3. Loading Indexes

At application startup:

- Load all existing index files into RAM.
- Keep the loaded indexes available during the application's execution.
- Do not load all original Template files or all `Day.data` files into RAM.

Original files are loaded only when needed, such as:

- Opening a Template.
- Opening a Day.
- Displaying full Problem details when required.

The IndexManager coordinates the loading and availability of all indexes.

---

## 6. Index Update Strategy

The search engines are independent, so changes should remain limited to the affected data and index files.

The architecture follows **Full Rebuild per Affected Searchable Index**.

When searchable data changes, rebuild the corresponding small index and replace its in-memory version.

Global engines use the latest available results from their child engines, so their aggregated results do not need separate cached copies.

### 6.1. Template Manager Updates

| Operation | Required Changes |
|---|---|
| Add Template | Save the file and rebuild its Category index |
| Rename Template | Rename the file and rebuild its Category index |
| Delete Template | Delete the file and rebuild its Category index |
| Edit Template Content | Update the original file only |
| Add Category | Create its directory, update `Categories.txt`, and create an empty Category index |
| Rename Category | Rename its directory and update its record in `Categories.txt` |
| Delete Category | Delete its directory and Category index, then update `Categories.txt` |

Additional rules:

- Category IDs remain stable after renaming.
- A Category index filename does not change when the Category is renamed.
- Modifying a Template in one Category does not require rebuilding indexes belonging to other Categories.
- Updating a Category's local Template index does not require rebuilding `Categories.txt`, because the Category name itself has not changed.

### 6.2. Daily Tracker Updates

| Operation | Required Changes |
|---|---|
| Add Day | Create its directory and `Day.data`, update `Days.txt`, and create its Day index |
| Add Problem | Update `Day.data` and rebuild that Day's index |
| Delete Problem | Update `Day.data` and rebuild that Day's index |
| Edit Problem Topic | Update `Day.data` and rebuild that Day's index |
| Edit Problem Notes | Update `Day.data` and rebuild that Day's index |
| Edit Problem Time | Update `Day.data` only |
| Remove from Need to Upsolve | Update Upsolve-list membership in the original data only |

Additional rules:

- Updating Problems inside one Day does not require rebuilding indexes belonging to other Days.
- Updating a Day's local index does not require rebuilding `Days.txt`, because the list of Days has not changed.
- Problem IDs remain stable during editing.
- Deleted Problem IDs are never reused.

### 6.3. Independent Updates

The main purpose of this update strategy is to avoid unnecessary work.

For example:

If a Template is renamed inside the DP Category:

1. Rename the original file.
2. Rebuild the DP Category index.
3. Replace the old DP index in RAM.
4. Save the updated index.

The Graphs index and all Daily Tracker indexes remain untouched.

The same principle applies to individual Days and their Problems.

---

## 7. Data Models and Problem Identity

The application uses the following main data entities:

| Model | Responsibility |
|---|---|
| `Category` | Represents a Template Category and its ID |
| `Template` | Represents a Template file and its display name |
| `Day` | Represents a recorded date and its Problems |
| `Problem` | Represents an individual solved or pending Problem |

### Problem IDs

- Every Day has its own increasing Problem ID counter.
- Every new Problem receives the next available ID.
- Problem IDs are unique inside their Day.
- Different Days may contain Problems with the same ID.
- Deleted IDs are never reused.
- Problem Link is not used as the unique identifier.

### Upsolve Membership

Problem State and Need to Upsolve membership are separate concepts.

A Problem can have:

- `State = Upsolve`
- Membership in the Need to Upsolve list.

Removing a Problem from the Need to Upsolve list does not delete it from its original Day and does not change its State.

This membership information must remain persistent independently of the Problem State.

---

## 8. Classes and Responsibilities

The architecture follows **Composition over Inheritance**.

### 8.1. Core

| Class | Responsibility |
|---|---|
| `SuffixArray` | Build and search the Suffix Array |
| `SearchableIndex` | Own the Corpus, Range Mapping, and Suffix Array |
| `RangeEntry` | Represent a searchable text range and its associated record |

### 8.2. Index Models

| Class | Responsibility |
|---|---|
| `CategoriesIndex` | Store Category metadata and searchable Category names |
| `CategoryTemplateIndex` | Store searchable Template data for one Category |
| `DaysIndex` | Store the registry of existing Days |
| `DayProblemsIndex` | Store searchable Problem data for one Day |

### 8.3. Index Lifecycle

| Class | Responsibility |
|---|---|
| `IndexBuilder` | Build or rebuild indexes from original data |
| `IndexStorage` | Read and write index files |
| `IndexManager` | Own indexes in RAM and coordinate their loading, updating, and rebuilding |

### 8.4. Search Engines

| Class | Responsibility |
|---|---|
| `clsTemplateSearchEngine` | Search Template filenames inside one Category |
| `clsCategoriesSearchEngine` | Search Category names and collect Template search results |
| `clsDaySearchEngine` | Search Topic and Notes inside one Day |
| `clsDaysSearchEngine` | Collect Day search results and group them by Day |
| `MainSearchEngine` | Dispatch the query to the selected global search engine |

Each Search Engine uses the corresponding index managed by `clsIndexManager`.

Local Search Engines operate on one index, while global Search Engines reuse the local engines to collect and organize results.

### 8.5. Search Results

| Structure | Responsibility |
|---|---|
| `clsTemplateMatch` | Store the local Template index position of a matching Template |
| `clsCategorySearchGroup` | Group matching Templates under a Category and indicate whether the Category name matched |
| `clsProblemMatch` | Store the original Problem ID of a matching Problem |
| `clsDaySearchGroup` | Group matching Problems under their original Day date |

**Template Search Results**

`clsCategorySearchGroup` contains:

- `CategoryID`
- `CategoryNameMatched`
- Matching Template references

A Category appears when its name matches the query or at least one of its Templates matches.

Only matching Templates are included in the group.

**Daily Tracker Search Results**

`clsProblemMatch` contains the original `ProblemID`.

`clsDaySearchGroup` contains:

- `Date`
- Matching Problem references

The Day date and Problem ID together identify the original Problem.

Search Engines return result data. The corresponding application pages are responsible for displaying the results, retrieving full original records when required, and handling navigation.
### 8.6. Template Manager Pages

The Template Manager interface is implemented through page functions.
Each function is responsible for displaying a specific page and handling
the user's interactions.

| Function | Responsibility |
|---|---|
| `templateManagerPage` | Display Categories and provide access to Category management and Global Search |
| `addCategoryPage` | Create a new Category |
| `editCategoriesPage` | Rename or delete an existing Category |
| `categoryPage` | Display Templates inside a Category and provide access to its operations |
| `addTemplatePage` | Create a new Template or import an existing file |
| `editTemplatePage` | Rename, remove, or edit a Template |
| `displayTemplatePage` | Display the saved Template filename and content |
| `categorySearchPage` | Search Template filenames inside one Category |
| `templateSearchPage` | Search Category names and Template filenames globally |

**Search Integration**

- `categorySearchPage` uses `clsTemplateSearchEngine`.
- `templateSearchPage` uses `clsCategoriesSearchEngine`.
- Both pages use the indexes managed by `clsIndexManager`.
- Search result pages retrieve original Template records when required.
- Search Engines return result data; page functions handle display and navigation.

**Navigation Behavior**

- Opening a Category from Global Search displays the normal Category Page.
- Opening a Template from Search displays the normal Display Template Page.
- Returning from Display Template opens the normal Category Page.
- Returning from an opened Category or Template does not restore the previous Search Results page.

The page functions use their return values to propagate a request
to return to the application's Main Menu.
### 8.7. Daily Tracker Pages

The Daily Tracker interface is implemented through page functions.
Each function is responsible for displaying a specific page and handling
the user's interactions.

| Function | Responsibility |
|---|---|
| `dailyTrackerPage` | Display recorded Days and provide access to Daily Tracker operations |
| `dayPage` | Display a Day's Problems and Total Minutes |
| `addProblemPage` | Add Accepted, Hint, or Upsolve Problems |
| `editProblemPage` | Remove Problems or edit their Time, Topic, and Notes |
| `needToUpsolvePage` | Display and manage pending Upsolve Problems |
| `daySearchPage` | Search Topic and Notes inside one Day |
| `daysSearchPage` | Search across all recorded Days and group matching Problems by Day |

**Search Integration**

- `daySearchPage` uses `clsDaySearchEngine`.
- `daysSearchPage` uses `clsDaysSearchEngine`.
- Both pages use the indexes managed by `clsIndexManager`.
- Search result pages load the original Day records when full Problem details are required.
- Search Engines return result data; page functions handle display and navigation.

**Problem Management**

- Accepted and Hint Problems store Link, State, Time, Topic, and Notes.
- Upsolve Problems store Link and State only.
- Adding an Upsolve Problem also adds its reference to the Need to Upsolve list.
- Removing a Problem from Need to Upsolve does not delete it from its original Day.
- Removing a Problem from its Day also removes its Need to Upsolve membership if present.
- Editing Topic or Notes rebuilds the corresponding Day index.
- Editing Time updates the original Day data only.

**Navigation Behavior**

- Opening a Day from Global Search displays the normal Day Page.
- Returning from the opened Day goes to the Daily Tracker Main Page, not the Search Results page.
- Local Day Search returns to the current Day Page.
- The Need to Upsolve page returns to the Daily Tracker Main Page.
---

## 9. Source Code Organization

The current implementation will be organized inside a single `src/main.cpp` file.

The source code will follow this order:

```text
src/
└── main.cpp
    │
    ├── 1. Libraries & Constants
    │
    ├── 2. File System Utilities
    │
    ├── 3. Desktop Path & Initialization
    │
    ├── 4. Data Models
    │
    ├── 5. Data Persistence
    │
    ├── 6. Normalization
    │
    ├── 7. RangeEntry & Corpus
    │
    ├── 8. SuffixArray
    │
    ├── 9. SearchableIndex
    │
    ├── 10. Index Models
    │
    ├── 11. IndexBuilder
    │
    ├── 12. IndexStorage
    │
    ├── 13. IndexManager
    │
    ├── 14. Search Results
    │
    ├── 15. Search Engines
    │
    ├── 16. Template Manager
    │
    ├── 17. Daily Tracker
    │
    ├── 18. Main Search & Navigation
    │
    └── 19. main()
```

Each section is responsible for a specific part of the application.

The implementation starts with the foundational components and moves toward the higher-level modules.

---

## 10. Development Phases

The project implementation is divided into nine main phases.

### Phase 1 — Project Foundation

Prepare the application foundation:

- Libraries and constants.
- File System Utilities.
- Workspace paths.
- Desktop Path.
- First-Run Initialization.

### Phase 2 — Data Models & Data Storage

Implement the application's data models and the operations required to:

- Create data records.
- Save records.
- Read records.
- Update records.
- Delete records.

All original data is managed through File Handling.

### Phase 3 — Search Algorithm

Implement the agreed Suffix Array algorithm independently.

- Corpus preparation.
- Prefix Doubling.
- Counting Sort.
- Suffix Array construction.
- Binary Search for matching suffix ranges.
- Testing and validation.

### Phase 4 — Index Management

Implement the complete index lifecycle:

- Index Models.
- Index Building.
- Index Serialization.
- Index Storage.
- Index Loading.
- Index Rebuilding.
- Index Updates.
- IndexManager.

### Phase 5 — Search Engines

Implement the five Search Engines:

1. TemplateSearchEngine.
2. CategoriesSearchEngine.
3. DaySearchEngine.
4. DaysSearchEngine.
5. MainSearchEngine.

Each engine must be tested according to its own responsibility before integration.

### Phase 6 — Template Manager

Implement all Template Manager functionality:

- Category Management.
- Template Management.
- Template Display.
- Category Search.
- Global Template Search.

Connect the module to its corresponding Search Engines and Indexes.

### Phase 7 — Daily Tracker

Implement all Daily Tracker functionality:

- Day Management.
- Problem Management.
- Time Tracking.
- Need to Upsolve.
- Day Search.
- Global Problem Search.

Connect the module to its corresponding Search Engines and Indexes.

### Phase 8 — Main Menu & Integration

Integrate all application modules:

- Main Menu.
- Template Manager.
- Daily Tracker.
- Main Search.
- Navigation between pages.
- Error handling and validation.

Test the complete application flow.

### Phase 9 — Final Build & Release

Prepare a usable application release:

- Final testing.
- Build configuration.
- Required dependencies.
- Executable generation.
- Workspace initialization on a clean environment.
- Distribution preparation.

---

## 11. Design Rules — Quick Summary

1. `Requirements.md` controls all user-visible behavior.
2. Original data and search indexes are stored separately.
3. All index files use the `.txt` extension.
4. Every Category has its own Template Search Engine and index.
5. Every Day has its own Day Search Engine and index.
6. CategoriesSearchEngine combines Category name search with results from Category Template Search Engines.
7. DaysSearchEngine combines Day enumeration with results from Day Search Engines.
8. MainSearchEngine executes only the global search engine selected by the user.
9. Indexes are loaded into RAM at startup.
10. Original Template files and Day records are loaded only when needed.
11. Modifications affect only the relevant original data and index files.
12. Indexes can be rebuilt from original data.
13. Problem IDs, not Problem Links, identify Problems.
14. Problem State is independent of Need to Upsolve membership.
15. Search Engines return result data, while application pages handle display and navigation.
16. The application follows Composition over Inheritance.
17. Index files store the records needed to reconstruct their in-memory searchable structures.
18. Corpus, Range Mapping, and Suffix Array are rebuilt when an index is loaded.
