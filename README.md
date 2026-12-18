# CS 300 Portfolio

This repository has my work from CS 300 Data Structures and Algorithms at SNHU.

Files:
- CS-300_Project_One_-_Pseudocode_and_Runtime_Analysis.docx: my Project One analysis of the run time and memory for a vector, a hash table, and a binary search tree
- ProjectTwo.cpp: my Project Two code that loads the courses and prints them in alphanumeric order
- CS 300 ABCU_Advising_Program_Input.csv: the course file the program reads

## Reflection

**What was the problem you were solving in the projects for this course?**

The advisors at ABC University needed a program that could print all the Computer Science courses in alphanumeric order and show the prerequisites for any course. The course information came from a file, so the program had to read it, store it, and then sort and search it.

**How did you approach the problem? Consider why data structures are important to understand.**

First I wrote pseudocode for the program using a vector, a hash table, and a binary search tree. Then I compared how fast each one would be using Big O. This showed me that the data structure you choose changes how fast the program runs. I picked the vector because it was simple and fast enough for this program, and I used quicksort to sort the courses.

**How did you overcome any roadblocks you encountered while going through the activities or project?**

I had some trouble with errors along the way. One time my program couldn't open the course file because the file name had a space in it, and I fixed it by using getline instead of cin. Another time I got errors because an old copy of my code was in the same folder. I fixed most problems by reading the error messages and testing my code in small steps.

**How has your work on this project expanded your approach to designing software and developing programs?**

Before this course I usually started coding right away. Now I plan with pseudocode first and think about which data structure fits the problem. This made writing the actual code a lot easier.

**How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?**

I learned to break my code into small functions that each do one job, like reading the file, sorting, and printing. I also use clear variable names and add comments so the code is easier to understand and change later.
