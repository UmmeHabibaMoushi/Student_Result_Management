# Student Result Management System (C)

A console-based student result management program written in C. It stores student records in dynamically allocated memory and lets you add, search, update, delete, sort, and analyze results, with support for saving and loading data from a text file.

## Features

- **Add Student:** enter ID, name, department, and marks for 5 subjects (marks validated between 0 and 100)
- **Display All:** show every record in a table with total, average, and grade
- **Search by ID:** find a single student quickly
- **Update Marks:** re-enter marks for an existing student
- **Delete Student:** remove a record after a yes/no confirmation
- **Sort by Average:** sort students from highest to lowest average (bubble sort)
- **Subject-wise Marks:** marks table for all students, plus the average and highest mark for each subject
- **Class Statistics:** total students, class average, pass/fail count, and the topper
- **Report Card:** formatted report card for one student with PASS/FAIL result
- **Save to File / Load from File:** keep records between runs in a plain text file

## Grading Scale

Grades are based on the average of the 5 subjects.

| Average | Grade |
|---|---|
| 80 and above | A+ |
| 75 - 79.99 | A |
| 70 - 74.99 | A- |
| 65 - 69.99 | B+ |
| 60 - 64.99 | B |
| 55 - 59.99 | B- |
| 50 - 54.99 | C+ |
| 45 - 49.99 | C |
| 40 - 44.99 | D |
| Below 40 | F |

A student **passes** if the average is 40 or above.

## Concepts Used

- Structures (`struct Student`)
- Dynamic memory allocation (`malloc`, `free`)
- Arrays inside structures and a 2D array (marks matrix)
- Functions and modular program design
- File handling (`fopen`, `fprintf`, `fscanf`, `fclose`)
- Searching and sorting algorithms
- Input validation

## Getting Started

### Requirements

- A C compiler such as GCC (C99 or later)

### Compile

```bash
gcc student.c -o student
```

### Run

```bash
./student        # Linux / macOS
student.exe      # Windows
```

The program first asks for the **maximum number of students** it should store. This sets the capacity for the session.

## Menu

```
===== Student Result Management System =====
1. Add Student
2. Display All
3. Search by ID
4. Update Marks
5. Delete Student
6. Sort by Average
7. Subject-wise Marks
8. Class Statistics
9. Report Card
10. Save to File
11. Load from File
12. Exit
```

## Saved File Format

Records are saved as plain text. The first line is the number of records, followed by one line per student:

```
<count>
<id> <name> <dept> <mark1> <mark2> <mark3> <mark4> <mark5> <total> <average>
```

## Limitations

- Name, department, and file name must be a **single word** (no spaces), because input is read with `scanf("%s")`.
- The number of students is fixed at the start of the program (the capacity you enter).
- Loading from a file **replaces** the records currently in memory.
- Input for numbers is not fully protected against non-numeric characters.

## Possible Improvements

- Allow names with spaces (use `fgets`)
- Allow the capacity to grow automatically using `realloc`
- Add stronger input validation
- Support a variable number of subjects
- Export results to CSV

## Author

**Umme Habiba Moushi**
GitHub: [@UmmeHabibaMoushi](https://github.com/UmmeHabibaMoushi)
