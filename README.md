# C-TV-Series-Ranking-System
# TV Series Ranking System

## Project Description
A comprehensive TV series management and ranking system that processes viewing data from two streaming companies (Hot and Yes). The program merges series databases, tracks viewing statistics, and generates rankings based on user watch data using dynamic memory allocation and file I/O operations.

## Project Structure
- **Main File**: `Main-TV-Series-Ranking-System.c`
- **Programming Language**: C
- **Key Concepts**: File I/O, Dynamic Memory Allocation, Struct Management

## System Requirements
- GCC Compiler
- Operating System: Windows/Linux/MacOS
- Input files must be in the same directory as the executable

## Compilation and Execution

### Standard Compilation
```bash
gcc Main-TV-Series-Ranking-System.c -o series_system
./series_system
```

### CLion Users
Ensure input files (hot.txt, yes.txt) are placed in the `cmake-build-debug` directory.

## Input Files Format

### Series Files (hot.txt, yes.txt)
Each line contains series information separated by commas:
```
SeriesName,SeriesCode,NumberOfSeasons,ActiveStatus
```

**Example:**
```
Squid Game,4,3,Y
Breaking Bad,15,5,Y
The Office,28,9,N
```

**Format Details:**
- **Series Name**: Up to 20 characters
- **Series Code**: Up to 3 digits
- **Number of Seasons**: Up to 2 digits
- **Active Status**: 'Y' (active) or 'N' (inactive)
- Files are sorted by series code in ascending order

## Data Structures

### Serie Structure
```c
typedef struct serie {
    char SerieName[20];      // Series name
    int ID;                  // Series code
    int NumSeasons;          // Number of seasons
    char active;             // Active status ('Y' or 'N')
    int rank;                // Total viewing count (ranking)
    int* watchingDetails;    // Dynamic array of views per season
} serie;
```

## Menu Operations

### 1. Unify Database
**Must be executed first!**

Merges two series databases (Hot and Yes) into a single unified file `series.txt`.

**Merge Logic:**
- **Series in only one file:**
  - If inactive: Not written to output
  - If active: Written to output with its data

- **Series in both files:**
  1. Both inactive: Not written to output
  2. Both active: Written with maximum number of seasons
  3. Only one active: Written with active series data

**Input Required:**
- First file name (e.g., hot.txt)
- Second file name (e.g., yes.txt)

**Output:** `series.txt`

**Example:**
```
Enter First File Name:
hot.txt
Enter Second File Name:
yes.txt
Unify Succeeded
```

### 2. Get Unify Database Details
Loads the unified database from `series.txt` into dynamic memory.

**Operations:**
- Allocates dynamic memory for series array
- Initializes viewing details array for each series
- Resets `watching.txt` file (empties it)
- Prepares data structures for subsequent operations

**Requirements:** Option 1 must be completed first

**Output Message:**
```
Get Unify Database Details Succeeded
```

### 3. Print The Series List Sorted By Code
Displays all series sorted by series code in ascending order.

**Format:**
```
CODE-SeriesName(NumberOfSeasons)
```

**Example Output:**
```
Series List
004-Squid Game(3)
015-Breaking Bad(5)
028-The Office(9)
```

**Requirements:** Options 1 and 2 must be completed first

### 4. Add Watching Details
Records a new viewing entry for a specific series and season.

**Process:**
1. Prompts for series code (validated against database)
2. Prompts for season number (validated against series)
3. Updates viewing statistics in memory
4. Appends entry to `watching.txt`

**Input Validation:**
- Invalid series code: `Wrong serie code, try again:`
- Invalid season number: `Wrong season number, try again:`

**Success Message:**
```
series: 4, season: 2 new watch added!
```

**Effects:**
- Increments view count for specified season
- Increases series rank by 1
- Appends to watching.txt in format: `CODE,SEASON`

**Requirements:** Options 1 and 2 must be completed first

### 5. Show All Watching Details
Displays all viewing entries from `watching.txt`.

**Format:**
```
Series Code:XXX, Season Number:X
```

**Example Output:**
```
Watching Details
Series Code:004, Season Number:1
Series Code:004, Season Number:2
Series Code:015, Season Number:1
```

**Requirements:** Options 1 and 2 must be completed first

### 6. Print Series Sorted By Rank
Displays series sorted by rank (total views) in descending order.

**Ranking Calculation:**
- Rank = Total views across all seasons
- Example: Series with 3 views in S1, 3 in S2, 2 in S3 = Rank 8

**Format:**
```
RANK X
CODE-SeriesName
  Season 1: ViewCount
  Season 2: ViewCount
  ...
```

**Sorting Rules:**
- Primary: By rank (descending)
- Secondary: By series code (ascending) for same rank

**Example Output:**
```
RANK 8
004-Squid Game
  Season 1: 3
  Season 2: 3
  Season 3: 2
RANK 5
015-Breaking Bad
  Season 1: 2
  Season 2: 3
  Season 3: 0
```

**Requirements:** Options 1 and 2 must be completed first

### 7. Make Series File Sorted By Rank
Creates `seriesRank.txt` with series data sorted by rank.

**File Format:**
```
CODE(Rank:X)-SeriesName
```

**Example File Content:**
```
004(Rank:8)-Squid Game
015(Rank:5)-Breaking Bad
028(Rank:0)-The Office
```

**Sorting:** Same as Option 6 (rank descending, then code ascending)

**Requirements:** Options 1 and 2 must be completed first

### 8. Exit
Frees all allocated memory and terminates the program.

**Operations:**
1. Frees watching details arrays for each series
2. Frees individual series structures
3. Frees main series array
4. Displays exit message

**Output Message:**
```
End of The Program.
```

## Main Functions

### Menu and Input Functions
- `showMenu(int* p_num)` - Display menu and get user selection
- `get_valid_input()` - Get valid menu input (1-8)
- `get_valid_serieCode()` - Validate and get series code
- `get_valid_seasonNumber()` - Validate and get season number

### File Processing Functions
- `ValidFilesForUnify()` - Validate input files and initiate unification
- `unifyDatabase(FILE* fs, FILE* fw)` - Merge two series files
- `getUnifyDatabaseDetails(FILE* fs, int num_series)` - Load data into memory

### Data Display Functions
- `printSeriesList(serie** seriesData, int num_series)` - Display series list
- `printWatchingDetails()` - Display all viewing records
- `printSeriesByRank(serie** seriesData, int num_series)` - Display ranked series

### Data Management Functions
- `addWatchingDetails(serie** seriesData, int num_series)` - Add viewing entry
- `makeSeriesFileSortedByRank(serie** seriesData, int num_series)` - Create ranked file
- `freeMemory(serie** seriesData, int num_series)` - Free all allocated memory

## Generated Files

### series.txt
Unified database of active series (created by Option 1)

### watching.txt
Log of all viewing entries in format: `CODE,SEASON`
- Reset when Option 2 is executed
- Appended when Option 4 is executed

### seriesRank.txt
Ranked series list (created by Option 7)

## Error Handling

### Input Errors
- Invalid menu selection: `Wrong input, try again:`
- File opening error: `Error in opening file [filename]!`
- Invalid series code: `Wrong serie code, try again:`
- Invalid season number: `Wrong season number, try again:`

### Operation Errors
- Attempting operations before unification: `Get unify database details before using this option!`
- Re-running unification: `Unify database has been done already!`
- Memory allocation failure: `Memory allocation failed!`

## Usage Example

### Complete Workflow

1. **Start Program and Unify Databases**
```
********** Main Menu **************
1. Unify Database
...
Enter Your Selection:
1
Enter First File Name:
hot.txt
Enter Second File Name:
yes.txt
Unify Succeeded
```

2. **Load Data into Memory**
```
Enter Your Selection:
2
Get Unify Database Details Succeeded
```

3. **View Series List**
```
Enter Your Selection:
3
Series List
004-Squid Game(3)
015-Breaking Bad(5)
```

4. **Add Viewing Data**
```
Enter Your Selection:
4
Insert Serie Code:
4
Insert Season Number (1 - 3):
1
series: 4, season: 1 new watch added!
```

5. **View Rankings**
```
Enter Your Selection:
6
RANK 1
004-Squid Game
  Season 1: 1
  Season 2: 0
  Season 3: 0
```

6. **Exit**
```
Enter Your Selection:
8
End of The Program.
```

## Important Notes

1. **Execution Order:** Option 1 must be executed before any other operations
2. **Single Read:** Each input file is read only once during unification
3. **Memory Management:** Program uses dynamic memory allocation; all memory is freed on exit
4. **File Locations:** Input files must be in the same directory as executable
5. **Data Persistence:** 
   - `series.txt` persists between runs
   - `watching.txt` is reset when Option 2 is executed
6. **Sorting Stability:** Items with equal rank maintain sorted order by code

## Constants and Limitations

- Series name: Maximum 20 characters
- Series code: 3 digits (0-999)
- Number of seasons: 2 digits (0-99)
- Filename buffer: 50 characters
- Line buffer: 200 characters
- Input buffer: 10000 characters

## Memory Management

### Dynamic Allocations
1. **Series Array:** `serie**` - Array of pointers to series
2. **Individual Series:** `serie*` - Each series structure
3. **Watching Details:** `int*` - Array of views per season for each series

### Memory Cleanup
All dynamically allocated memory is properly freed in reverse order:
1. Watching details arrays
2. Individual series structures
3. Main series array

## License
This project was developed for the Introduction to Systems Programming course at Ben-Gurion University.

