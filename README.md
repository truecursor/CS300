## CS 300 Reflect

### What problem was I solving?

I built a course planner to help academic advisors work with ABCU computer science catalog. The program loads course records from a CSV, prints them in alphanumeric order, and lets an advisor look up an individual course. A lookup shows the course title along with the names and numbers of its prerequisites.

### How did I approach the problem?

In Project One, I compared a vector, a hash table, and a binary search tree by looking at their runtime and memory costs. I chose the vector for Project Two because the supplied catalog had eight courses, so a linear search was a reasonable tradeoff for simpler storage and code. I used merge sort to put the course list in order for display.

### How did I handle roadblocks?

The supplied CSV had trailing commas that left some prerequisite fields blank. I made the loader accept those blank slots while still requiring a course number and title. I tested with the supplied CSV in Visual Studio 2022 and checked that the program could find courses with and without prerequisites.

### How did this change my approach to software design?

Writing pseudocode first helped me decide what should happen before I started implementing the menu. I planned to validate prerequisites after reading the entire file because a prerequisite might appear farther down in the CSV. I also loaded new data into a temporary vector so a bad file would leave the existing catalog available.

### How did I make the code easier to maintain?

I used separate functions for parsing, loading, searching, sorting, and printing. That makes it easier to change one part of the program, such as the way course details are displayed, without changing how the file is read. I also kept the comments short and used them to explain decisions that might be easy to miss, like why the program waits to check prerequisites.
