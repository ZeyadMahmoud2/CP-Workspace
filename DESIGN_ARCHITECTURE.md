# CP Workspace — Design Architecture

A C++ console app for organizing competitive programming templates and tracking daily practice.

> **Note:** [`Requirements.md`](Requirements.md) is the source of truth for all user-visible behavior. This document only explains *how the code is organized* to support it.

---

## 1. Modules

The Main Menu leads to three modules (plus Exit):

| Module | What it does |
|---|---|
| **Template Manager** | Manage Categories and the template files inside them |
| **Daily Tracker** | Manage Days, their Problems, and the *Need to Upsolve* list |
| **Main Search** | One entry point for global Template search and Problem search |

**Key rules**

- A template filename is unique inside its Category, but can repeat across Categories.
- A Problem's Link is **not** unique. Each Problem has its own **Problem ID** inside its Day.
- Accepted/Hint Problems store Time, Topic, Notes. Upsolve Problems don't.
- Removing an item from *Need to Upsolve* does **not** delete it from its Day or change its state.
- Main Search is just a dispatcher: it calls one existing global search engine. It has no index of its own.

---

## 2. Storage Layout

Original data and search indexes live in **separate** folders.

```text
ProjectRoot/
├── Data/
│   ├── Templates/
│   │   ├── DP/
│   │   │   └── LIS.cpp
│   │   └── Graphs/
│   │       └── Dijkstra.cpp
│   └── DailyTracker/
│       └── 28-11-2026/
│           └── Day.data          # the real Problem data
└── Indexes/
    ├── Templates/
    │   ├── Categories.index
    │   ├── 1.index               # Category ID 1 (DP)
    │   └── 2.index               # Category ID 2 (Graphs)
    └── DailyTracker/
        ├── Days.index
        └── 28-11-2026.index
```

- Category index files are named by **Category ID**, so renaming a Category doesn't rename its index file.
- Day index files are named by **date**.
- Indexes are plain text (`.index`) and can always be rebuilt from `Data/`.

---

## 3. Runtime Behavior

**Startup:** read *all* `.index` files once and keep them in RAM.
Original template files and `Day.data` files are **not** loaded at startup, only when needed (opening a template, opening a Day, or showing full details of a search result).

**Updates — Full Rebuild per Affected Index:** when searchable data changes, rebuild only the affected index, replace it in memory, and save it.

| Operation | Index action |
|---|---|
| Add / rename / delete Template | Rebuild that Category's index |
| Edit template content | Nothing (contents aren't searchable) |
| Add Category | Update `Categories.index`, create empty Category index |
| Rename Category | Rebuild `Categories.index` (ID and index filename stay the same) |
| Delete Category | Rebuild `Categories.index`, delete its folder and index |
| Add Day | Update `Days.index`, create the Day index |
| Add / delete Problem | Rebuild that Day's index |
| Edit Problem Topic or Notes | Rebuild that Day's index |
| Edit Problem Time | Nothing |
| Remove from Need to Upsolve | Nothing |

---

## 4. Search Design

Search is hierarchical: **local engines** search one Category or one Day, **global engines** run the local ones and group the results.

```mermaid
flowchart TD
    M[MainSearchEngine] -->|Templates| C[CategoriesSearchEngine]
    M -->|Problems| D[DaysSearchEngine]
    C --> T[TemplateSearchEngine<br/>one Category]
    D --> P[DaySearchEngine<br/>one Day]
```

| Engine | Scope | Searches |
|---|---|---|
| `TemplateSearchEngine` | One Category | Template filenames |
| `CategoriesSearchEngine` | Whole Template Manager | Category names + every Category's templates |
| `DaySearchEngine` | One Day | Problem **Topic** and **Notes** only |
| `DaysSearchEngine` | Whole Daily Tracker | Every Day's local search, grouped by Day |
| `MainSearchEngine` | Dispatcher | Runs only the selected global engine |

**Shared behavior**

- Lowercase the text and the query, replace spaces with `_`, use substring matching.
- Search runs only after Enter (no live search).
- *Search Again* stays in the same search type.
- Results are shortcuts to the **normal pages**. Leaving a page follows normal navigation, not "back to results".
- Results don't need to be sorted.

**Result details**

- *Categories search:* a Category shows up if its name matches or any of its templates match. If only the name matches, non-matching templates are hidden.
- *Days search:* only Days with matches are shown, with only the matching Problems listed. Only the Day is selectable, and it opens the full Day page.

---

## 5. Index Design

Every searchable index has the same structure:

1. **Records**: IDs, display names, paths
2. **Corpus**: all searchable text joined into one string
3. **Range Mapping**: which part of the Corpus belongs to which record
4. **Suffix Array**: sorted suffix positions for fast search

| Index | Contains |
|---|---|
| `Categories.index` | Category registry (next ID, ID, name, paths) + Corpus of Category names |
| `<CategoryID>.index` | Template records + Corpus of template **filenames only** |
| `<date>.index` | Problem references + Corpus of **Topic and Notes only** |
| `Days.index` | Registry of Days and their paths only (no Corpus/Suffix Array) |

**Corpus**

- Normalized text: lowercase, spaces → `_`.
- `#` separates segments (reserved, never valid in a query).
- A different, internal sentinel is used only while building the Suffix Array.
- A Category index has one segment per filename; a Day index has up to two per Problem (Topic, Notes).

**Range Mapping**

- Each entry: `Start`, `Length`, `Record ID`, and `Field` (`TOPIC` / `NOTES`) for Days.
- Ranges are half-open: `[Start, Start + Length)`.
- A binary search finds the range containing a match, and the whole query must fit inside it, so matches can't cross records.
- Results are deduplicated by record ID (a Problem matching in both Topic and Notes appears once).

**Suffix Array**

- Built with **Prefix Doubling + Counting Sort**: `O(N log N)` time, `O(N)` extra space.
- Searched with two plain binary searches (start and end of the matching range). No LCP array.

**Problem IDs**

- Each Day has its own increasing counter, stored in `Day.data`.
- New Problem gets the next ID. Deleted IDs are never reused. Editing doesn't change the ID.

---

## 6. Classes

Composition over inheritance.

| Group | Classes | Role |
|---|---|---|
| **Core** | `SuffixArray`, `SearchableIndex`, `RangeEntry` | Build/search the Suffix Array; own Corpus + ranges; return matching record IDs |
| **Index models** | `CategoriesIndex`, `CategoryTemplateIndex`, `DaysIndex`, `DayProblemsIndex` | Metadata + searchable index for each index type |
| **Lifecycle** | `IndexBuilder`, `IndexStorage`, `IndexManager` | Build/rebuild from source, read/write `.index` files, own everything in RAM and coordinate rebuilds |
| **Engines** | `TemplateSearchEngine`, `CategoriesSearchEngine`, `DaySearchEngine`, `DaysSearchEngine`, `MainSearchEngine` | Return result data (pages handle display) |
| **Results** | `TemplateMatch`, `CategorySearchGroup`, `ProblemMatch`, `DaySearchGroup` | Lightweight structs carrying IDs/references |

---

## 7. Design Rules (Quick Summary)

1. `Requirements.md` controls all user-visible behavior.
2. Data and indexes are separate; indexes are rebuildable.
3. All indexes load once at startup and stay in RAM.
4. Template contents and Day records load only when needed.
5. A change rebuilds only the affected index, completely.
6. Search covers only the fields defined in `Requirements.md`.
7. Problem IDs, not Links, identify Problems.
8. Search results open normal pages with normal navigation.
9. Main Search reuses the global engines.
10. Upsolve state is independent from Need to Upsolve membership.

---

## 8. Left for Implementation

Exact file placement, line-by-line `.index` syntax, and error recovery (missing/corrupt indexes, safe writes) are decided during coding, as long as they follow this architecture.
