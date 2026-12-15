QUIZ SYSTEM (Final PIT, Computer Programming 1)

SUBJECTS (exactly three)
  1. Computer Programming        programming.txt   (25 questions, from the ComProg slides)
  2. Introduction to Computing   computing.txt     (25 questions)
  3. Mathematics                 math.txt          (25 questions)

FILES
  quiz_system.c                  the complete program (one file)
  programming.txt, computing.txt, math.txt   the question banks (7 lines per question:
                                 topic, question, A, B, C, D, correct letter)
  quiz_scores.txt                created automatically when a game finishes
  README.txt                     this file (also lists the slide source of every ComProg answer
                                 and the concepts used that are not in the slides)

HOW TO RUN (keep ALL files in the same folder and run from that folder)
  gcc -std=c11 -Wall -Wextra -pedantic quiz_system.c -o quiz_system
  Windows:    .\quiz_system
  Mac/Linux:  ./quiz_system

SCORING
  1 point for every correct answer. Wrong and skipped answers give 0.
  The score is shown as:  Score: 15 / 20 points   (points out of the questions in the round)

STREAK
  Correct answers in a row are counted: "Streak: 3 correct in a row!" appears from the 2nd correct
  answer, "Your streak of 3 ended." appears after a wrong answer, and the result screen shows
  "Best streak". Skipping a question keeps the streak. The streak is only displayed: it never
  adds points, so the score is always exactly the number of correct answers.

KEYS DURING A QUESTION
  A-D answer, S skip, F finish early, H 50:50 (once per game)

TEACHER MODE (password: teacher123)
  Add a question to a subject, or reset (delete) all saved score records.
  The reset feature is new: the earlier version did not have one.

OLD RECORDS
  Scores are saved in quiz_scores.txt (the earlier versions used scores.txt, which is no longer read).
  Records with impossible numbers are ignored, so old or damaged records cannot give wrong results.

======================================================================
PART 2: WHERE EACH COMPROG QUESTION COMES FROM
======================================================================
Every ComProg question was written ONLY from your ComProg PowerPoint slides.
For each question below: the slide deck it comes from and the statement on the slides that supports the correct answer.
24 of the 25 supporting statements were checked automatically against the text of the slides.
Question 18 is in a code box (an image) on the 'Accessing Array Elements' slide of Week 7, and was checked by looking at the slide.

Q1. Which flowchart symbol represents a decision?
    Correct answer : D. Diamond
    Source         : Week 2 - Introduction to Flowcharting and Algorithm
    Slide says     : "Represents a decision point where the flow can branch"

Q2. Which flowchart symbol is used for input and output?
    Correct answer : C. Parallelogram
    Source         : Week 2 - Introduction to Flowcharting and Algorithm
    Slide says     : "Parallelogram (Input/Output)"

Q3. What is an algorithm?
    Correct answer : A. A well-defined, step-by-step procedure for solving a specific problem
    Source         : Week 2 - Introduction to Flowcharting and Algorithm
    Slide says     : "well-defined, step-by-step procedure"

Q4. Which data type stores whole numbers without decimals?
    Correct answer : B. int
    Source         : Week 3 - Basic Concepts and Syntax
    Slide says     : "int: stores integers (whole numbers), without decimals"

Q5. Which format specifier is used to print a char?
    Correct answer : C. %c
    Source         : Week 3 - Basic Concepts and Syntax
    Slide says     : "use %c for char"

Q6. Which function should be used to read a line of text that contains spaces?
    Correct answer : D. fgets()
    Source         : Week 3 - Basic Concepts and Syntax
    Slide says     : "use fgets() for multiple words"

Q7. What is the return value of a comparison in C?
    Correct answer : A. Either 1 (true) or 0 (false)
    Source         : Week 3 - Basic Concepts and Syntax
    Slide says     : "The return value of a comparison is either 1 or 0"

Q8. Which statement provides an alternative set of instructions when the if condition is false?
    Correct answer : B. else
    Source         : Week 4 - Control Structures: Selection
    Slide says     : "The else statement provides an alternative set of instructions when the condition is false"

Q9. In a switch statement, which keyword specifies the code to run if there is no case match?
    Correct answer : C. default
    Source         : Week 4 - Control Structures: Selection
    Slide says     : "The default statement is optional, and specifies some code to run if there is no case match"

Q10. What does the break statement do in a switch block?
    Correct answer : D. It breaks out of the switch block and stops the execution
    Source         : Week 4 - Control Structures: Selection
    Slide says     : "The break statement breaks out of the switch block and stops the execution"

Q11. Which loop executes its body at least once, regardless of the test condition?
    Correct answer : A. do-while
    Source         : Week 5 - Control Structures: Repetition
    Slide says     : "the loop body will execute at least once irrespective of the test condition"

Q12. Which loop control statement skips the remaining body and jumps to the next iteration of the loop?
    Correct answer : B. continue
    Source         : Week 5 - Control Structures: Repetition
    Slide says     : "the continue statement skips the remaining body and jumps to the next iteration of the loop"

Q13. When does an infinite loop occur?
    Correct answer : C. When the test expression never becomes false
    Source         : Week 5 - Control Structures: Repetition
    Slide says     : "executed when the test expression never becomes false"

Q14. What return type is used when a function does not return a value?
    Correct answer : D. void
    Source         : Week 6 - Functions and Modular Programming
    Slide says     : "If a function does not return a value, its return type should be void"

Q15. What does a function prototype declare?
    Correct answer : A. The function's name, return type, and parameters before it is defined
    Source         : Week 6 - Functions and Modular Programming
    Slide says     : "declares the function's name, return type, and parameters before the function is defined"

Q16. In pass by value, what does the function receive?
    Correct answer : B. A copy of the argument's value
    Source         : Week 6 - Functions and Modular Programming
    Slide says     : "The function receives a copy of the argument's value"

Q17. How are the values of an array stored in memory?
    Correct answer : C. In contiguous memory
    Source         : Week 7 - Arrays and Lists
    Slide says     : "Store multiple values of the same type in contiguous memory"

Q18. What is the index of the first element of an array?
    Correct answer : D. 0
    Source         : Week 7 - Arrays and Lists
    Slide says     : "arrays indices start at 0"  (code box on the slide: checked by eye)

Q19. What character marks the end of a string in C?
    Correct answer : A. '\0' (the null character)
    Source         : Week 8 - Strings and Text Processing
    Slide says     : "A string is terminated by a '\0', this is called a null character"

Q20. Which function gives the length of a string, excluding the null terminator?
    Correct answer : B. strlen()
    Source         : Week 8 - Strings and Text Processing
    Slide says     : "strlen() Gives us the length of our string excluding the null terminator"

Q21. What does strcmp() return when the two strings are identical?
    Correct answer : C. 0
    Source         : Week 8 - Strings and Text Processing
    Slide says     : "returns 0 since they are identical"

Q22. Why do we use files in C?
    Correct answer : D. To make data permanent, so it is kept after the program ends
    Source         : Week 10 - Introduction to Files in C Programming
    Slide says     : "To make data permanent, we use files"

Q23. Which file mode opens a file for reading, and the file must exist?
    Correct answer : A. "r"
    Source         : Week 10 - Introduction to Files in C Programming
    Slide says     : "Opens file for reading. The file must exist"

Q24. Which file mode adds new data at the end of a file without overwriting it?
    Correct answer : B. "a"
    Source         : Week 12 - Advanced File Operations
    Slide says     : "Any new data is added (appended), not overwritten"

Q25. What happens to an existing file when it is opened in "w" mode?
    Correct answer : C. It is erased (overwritten)
    Source         : Week 12 - Advanced File Operations
    Slide says     : "If the file exists, it will be erased (overwritten)"


OTHER SUBJECTS
------------------------------------------------------------
Introduction to Computing (computing.txt) and Mathematics (math.txt): the only source material for these two subjects is the question
document you gave me (Untitled_document.pdf). No separate lesson text was provided, so the questions were kept exactly as written there.
What was checked: 25 questions each, four choices, one correct answer, no duplicates. Every math answer was recalculated and is correct.
What was changed in math.txt: only special symbols that many Windows terminals show as garbage were written in plain text
(x for the multiplication sign, / for division, ^2 for squared, 'sq cm', 'degrees', and P for the peso sign). No question or answer changed.

======================================================================
PART 3: CONCEPTS USED THAT ARE NOT (OR NOT FULLY) IN THE COMPROG SLIDES
======================================================================
Everything else in quiz_system.c uses what the slides teach: variables and data types, printf, fgets, if / else if / else,
switch with break and default, for / while / do-while, break and continue, functions with parameters and return values,
function prototypes, void, char name[] parameters, arrays, strings (strlen, strcpy, strcmp), and files (FILE *fp, fopen, fclose,
fprintf, fscanf, fgets, the modes "r", "w", and "a", and the NULL check).

Removed from the earlier version because the slides do not cover them: #define, ctype.h and toupper(), getchar(), EOF, scanf with
leftover-input cleanup, sizeof inside our own functions, and the percentage / streak / rank calculations.

What is still used, and why it is needed:

1. Global arrays and variables (declared above main, outside every function)
   Where: subjectName, subjectFile, the question bank (topic, question, choiceA..choiceD, correct), totalQuestions.
   Why: the loaded questions are used by many functions. Without globals, every function would need seven array parameters.

2. Arrays of strings (two-dimensional char arrays), for example char question[50][200];
   Where: the question bank, subjectName, and the temporary record[7][200] in loadQuestions.
   Why: a quiz has many questions and each question is text. The slides show one string (char name[]); this is a list of strings.

3. Character arithmetic: letter - 'a' + 'A', 'A' + k, and option - '1'
   Where: toUpperLetter(), the 50:50 loop, and chooseSubject().
   Why: letters are stored as numbers, so we can add and subtract them. This lets the program accept small letters (a, b, c, d) and
   turn the menu key '1', '2', '3' into the subject number 0, 1, 2. We did not use strupr(), which is in the Week 8 slides, because it
   is not standard C and does not compile with -std=c11.

4. int and char arrays as function parameters (roundIdx[], playerAns[], status[], roundIdx[] in the topic report)
   Where: showTopicReport, showReview.
   Why: the slides show a char array as a parameter (char name[]); these work the same way for other array types.

5. return; (without a value) to leave a void function early
   Where: loadQuestions error handling, teacher mode, and several menu functions.
   Why: the slides show return with a value; return; just leaves the function. It avoids long nested if statements.

6. Reading a record: fscanf for three numbers, then fgets to throw away the rest of that line
   Where: showHistory and showLeaderboard.
   Why: it keeps the file reading in step even if a line has extra numbers (an old-style record) or extra spaces.

7. Reading ALL keyboard input with fgets (the slides teach both scanf and fgets)
   Where: readLine() and readChoice().
   Why: it avoids the leftover Enter key problem that scanf leaves behind, and it needs no extra cleanup function.
