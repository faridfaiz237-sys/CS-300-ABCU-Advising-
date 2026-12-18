CS 300: Data Structures and Algorithms – ABCU Course Planner

This repository holds my portfolio work from CS 300 at SNHU. It includes two pieces from the course project for ABC University (ABCU), whose Computer Science advisors wanted a tool to help them when they meet with students.

File	What it is
CS-300_Project_One_-_Pseudocode_and_Runtime_Analysis.docx	Project One: pseudocode for a vector, a hash table, and a binary search tree, plus my run-time and memory analysis of each one and my recommendation
ProjectTwo.cpp	Project Two: the working C++ program that loads the courses and prints them in alphanumeric order, or prints one course and its prerequisites
CS 300 ABCU_Advising_Program_Input.csv	The course data file the program reads
How to run Project Two
g++ ProjectTwo.cpp -o ProjectTwo
./ProjectTwo

Choose 1 and enter the file name (CS 300 ABCU_Advising_Program_Input.csv), then 2 to print the sorted course list or 3 to look up a course such as CSCI300.

Here is a sample schedule:

CSCI100, Introduction to Computer Science
CSCI101, Introduction to Programming in C++
CSCI200, Data Structures
CSCI300, Introduction to Algorithms
CSCI301, Advanced Programming in C++
CSCI350, Operating Systems
CSCI400, Large Software Development
MATH201, Discrete Mathematics
Reflection

What was the problem you were solving in the projects for this course?

The advisors at ABCU needed a program that could do two things: print every Computer Science course in alphanumeric order, and show the title and prerequisites for any one course. The course data comes from a file where each line has a course number, a title, and any prerequisites. So the real problem was getting that data out of the file, storing it in a good data structure, and then sorting and searching it quickly.

How did you approach the problem? Consider why data structures are important to understand.

Before writing any code, I wrote pseudocode for the same program three times, once each with a vector, a hash table, and a binary search tree. Then I worked out the Big O running time of each one. Doing it this way showed me that the data structure you pick decides how fast everything else is. A hash table finds one course almost instantly but has no order, so it has to be sorted every time you print the list. A tree keeps everything sorted, but it can turn into a long straight line if the data comes in already in order. The vector was simple, used the least memory, and always stored the courses in O(n) time, so I recommended it and used it in Project Two, along with the quicksort I wrote earlier in the course.

How did you overcome any roadblocks you encountered while going through the activities or project?

I ran into a few. In the hash table and binary search tree assignments, some of the starter comments had mistakes, like telling me to recurse down the left side when it should have been the right. Following them exactly would have broken the code, so I had to understand what each step was actually supposed to do. When I timed my searches, the timer showed 0 clock ticks. I learned that a clock tick on Windows is a whole millisecond, so the search was just faster than the timer could measure. In Project Two, the course file had a space in its name, and my program couldn't open it because cin >> stops reading at a space. Switching to getline fixed it. I also got a "multiple definition" error because an old copy of my code was in the same folder and VS Code was compiling both files. Most of these I solved by testing small pieces, reading the error messages carefully, and asking questions until I understood why something happened.

How has your work on this project expanded your approach to designing software and developing programs?

I used to start coding right away. Now I plan first, with pseudocode, and think about how the program will be used before choosing how to store the data. Comparing the three data structures on paper before writing Project Two meant I already knew which one I wanted and why, so the actual coding went much more smoothly. I also think more about edge cases now, like empty lines in a file, a prerequisite that doesn't exist, or a user typing letters into a menu that expects a number.

How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

I now split my programs into small functions that each do one job, like reading the file, loading the courses, sorting them, and printing them. That makes the code easier to read and easier to fix, because a problem usually lives in just one function. I use clear names like courseNumber and prerequisites and add comments that explain why something is done, not just what it does. Because the menu and file-reading code don't depend on the data structure, I could switch the program to a hash table or a tree later by changing only the functions that store and search the courses.
