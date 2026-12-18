![Sepvio|700](./Images/logo-for-dark-background.png)
# sepvio

A lightweight C++17 library for reading, writing, and manipulating CSV-style tables.
Developed by the OnyxPlane team.

Every function works directly on a `.csv` file on disk: each call reads the file, applies the change, and (where relevant) writes the result back.

---

## Project Structure

```
sepvio/
├── bin/
│   └── app            # Compiled executable (build output)
├── data/              # CSV files used by the program (e.g. logs.csv)
├── inc/
│   ├── sepvio.hpp     # Public API: types and function declarations
│   └── utils.hpp      # Internal helper declarations (sepvio::utils)
├── src/
│   ├── main.cpp       # Example program / entry point
│   └── sepvio.cpp     # Implementation of the library and helpers
└── Makefile           # Build script
```

| Path | Purpose |
|------|---------|
| `inc/sepvio.hpp` | Declares the type aliases and all public functions in the `sepvio` namespace. This is the only header you need to include to use the library. |
| `inc/utils.hpp` | Declares small helper functions in `sepvio::utils` used internally for validation. |
| `src/sepvio.cpp` | Implements everything declared in both headers. |
| `src/main.cpp` | A small driver program that shows how to call the library. Currently it just deletes `data/logs.csv`. |
| `data/` | Folder where the CSV files live. It must exist before you create files inside it (see [Notes](#notes)). |
| `bin/app` | The executable produced by the build. |
| `Makefile` | Builds the project into `bin/app`. |

---

## Building and Running

Requires a C++17 compiler (the code uses `<filesystem>` and nested namespace syntax `sepvio::utils`).

```bash
make          # build (assuming the Makefile's default target builds bin/app)
./bin/app     # run from the project root so "data/logs.csv" resolves correctly
```

Run the program from the project root, because `main.cpp` uses the relative path `data/logs.csv`.

---

## Core Types

Defined in `sepvio.hpp`:

| Alias | Definition | Meaning |
|-------|------------|---------|
| `Row` | `vector<string>` | One row of string values. |
| `Table` | `vector<Row>` | A whole table: a list of rows. The first row is normally the header. |
| `Position` | `std::pair<size_t, size_t>` | A cell location as `(row, column)`, zero-indexed. |

---

## Public API (`namespace sepvio`)

### File management

| Function | Description |
|----------|-------------|
| `void create(const string& file, const Row& header = {})` | Creates (or overwrites) a CSV file and writes the header row. Fails with an error message if the extension isn't `.csv` or the parent folder doesn't exist. |
| `void deleteFile(const string& file)` | Deletes the CSV file. Prints an error if it doesn't exist or the path is invalid. |
| `void clear(const string& file)` | Empties the file's contents (header included). |

### Reading and displaying

| Function | Description |
|----------|-------------|
| `Table read(const string& file, char delim = ',')` | Reads the whole file into a `Table`, splitting each line on `delim`. Handles Windows (`\r\n`) line endings. Returns an empty table on error. |
| `void view(const string& file, bool printHeader = true)` | Prints the table to the console, values separated by `", "`. Pass `false` to skip the header row. |
| `Row find(const string& file, const string& value)` | Returns the first row that contains `value` in any cell, or an empty row if none match. |
| `Row getRow(const string& file, size_t index)` | Returns the row at `index`, or an empty row if out of range. |
| `Row getCol(const string& file, size_t index)` | Returns the column at `index` (including the header cell), or an empty row if out of range. |

### Writing

| Function | Description |
|----------|-------------|
| `void write(const string& file, const Row& row = {}, bool append = true)` | Writes one row to the file. With `append = true` it adds to the end; with `false` it truncates the file first. Returns early with an error if the path isn't a valid `.csv` path. |
| `void addRow(const string& file, const Row& row, size_t index)` | Inserts a row at `index`. The row must have the same number of columns as the first row. |
| `void addCol(const string& file, const Row& col, size_t index)` | Inserts a column at `index`. `col` must contain one value per existing row. |

### Deleting

| Function | Description |
|----------|-------------|
| `void deleteRow(const string& file, size_t index)` | Removes the row at `index` and rewrites the file. |
| `void deleteCol(const string& file, size_t index)` | Removes the column at `index` from every row and rewrites the file. |

### Table-level operations

| Function | Description |
|----------|-------------|
| `void swapTable(const string& file1, const string& file2)` | Exchanges the complete contents of two CSV files. |
| `void mergeTable(const string& from, const string& to)` | Appends every row of `from` (except its header) to the end of `to`. If any row's column count doesn't match `to`, an error is printed and nothing is written. |
| `void changeCell(const string& file, Position position, const string& value)` | Updates a single cell at `(row, column)` and saves the file. Does nothing if the position is out of bounds. |

---

## Internal Helpers (`namespace sepvio::utils`)

Declared in `utils.hpp`, implemented in `sepvio.cpp`.

| Function | Description |
|----------|-------------|
| `bool isValidPath(const string& file)` | True if the path ends in `.csv` and its parent directory exists (if any). Does not require the file itself to exist. |
| `bool isFileExists(const string& file)` | True if the path is valid (see above) and the file exists. |
| `bool isInBounds(Position maxDimension, Position target)` | True if `target` lies inside `maxDimension` (row < max rows and column < max columns). |
| `Position getDimensions(const Table& table)` | Returns `(number of rows, number of columns)`. The column count is taken from the first row. |
| `bool writeTable(const string& file, const Table& table)` | Overwrites the file with the whole table. Shared by `deleteRow`, `deleteCol`, `addRow`, `addCol` and `changeCell`. Returns `true` on success. |

---

## Example

```cpp
#include "../inc/sepvio.hpp"
using namespace sepvio;

#define FILE_PATH "data/logs.csv"
#define HEADER {"ID","Name","Gender","Address","Phone Number"}

int main(){
    create(FILE_PATH, HEADER);                                  // new file with header
    write(FILE_PATH, {"1", "Ali", "M", "Cairo", "0100000000"}); // append a row
    addRow(FILE_PATH, {"2", "Sara", "F", "Qena", "0111111111"}, 2);

    view(FILE_PATH);                                            // print everything
    Row r = find(FILE_PATH, "Sara");                            // look up a row
    deleteRow(FILE_PATH, 1);                                    // remove row 1

    return 0;
}
```

---

## Notes

- **Folders are not created automatically.** `create` requires the parent folder (e.g. `data/`) to already exist.
- **Only `.csv` files are accepted** by the path checks.
- **Error handling is console-based.** Problems are printed to `std::cerr` with an `[Error]:` prefix; functions don't throw or return error codes.
- **Parsing is simple.** Fields are split on the delimiter only, so quoted fields containing commas or newlines are not supported, and values containing commas are written without quoting.
- **Every operation re-reads the file**, which keeps the library simple but is not efficient for large files.

---

## License

Copyright (c) Sepvio team. All rights reserved.
