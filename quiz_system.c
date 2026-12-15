#include <stdio.h>
#include <string.h>


char subjectName[3][30] = {
    "Computer Programming",
    "Introduction to Computing",
    "Mathematics"
};

char subjectFile[3][20] = {
    "programming.txt",
    "computing.txt",
    "math.txt"
};

char scoresFile[20] = "quiz_scores.txt";
char teacherPassword[20] = "teacher123";

char topic[50][30];
char question[50][200];
char choiceA[50][200];
char choiceB[50][200];
char choiceC[50][200];
char choiceD[50][200];
char correct[50];
int totalQuestions = 0;

void removeNewline(char text[]);
int readLine(char text[], int size);
char toUpperLetter(char letter);
char readChoice(char whenEnded);
int loadQuestions(char filename[]);

void showMenu();
void showInstructions();
int chooseSubject();
int askText(char prompt[], char text[], int size, int maxLength);
int prepareFile(char filename[]);
void addQuestion();
void resetScores();
void teacherMode();

int chooseRound();
void getName(char name[], int size);
char getResponse(int lifelineAvailable);
void showQuestion(int number, int roundSize, int q, char hide1, char hide2);
void playQuiz(int subject);

void showResult(char name[], int subject, int correctCount, int wrong, int skipped, int notAnswered, int roundSize, int bestStreak);
void saveRecord(char name[], int subject, int score, int total);
void showTopicReport(int roundIdx[], char status[], int roundSize);
void showReview(int roundIdx[], char playerAns[], char status[], int roundSize);
void showHistory();
void showLeaderboard();


int main() {
    char choice;
    int subject;

    do {
        showMenu();
        choice = readChoice('6');

        switch (choice) {
            case '1':
                subject = chooseSubject();
                if (subject != -1) {
                    playQuiz(subject);
                }
                break;
            case '2':
                showHistory();
                break;
            case '3':
                showLeaderboard();
                break;
            case '4':
                teacherMode();
                break;
            case '5':
                showInstructions();
                break;
            case '6':
                printf("\nThank you for playing. Goodbye!\n");
                break;
            default:
                printf("\nInvalid choice. Please enter 1 to 6.\n");
        }
    } while (choice != '6');

    return 0;
}


void removeNewline(char text[]) {
    int length = strlen(text);

    while (length > 0 && (text[length - 1] == '\n' || text[length - 1] == '\r')) {
        text[length - 1] = '\0';
        length--;
    }
}

int readLine(char text[], int size) {
    char extra[100];
    int length;

    if (fgets(text, size, stdin) == NULL) {
        return 0;
    }

    length = strlen(text);
    if (length == 0 || text[length - 1] != '\n') {
        while (fgets(extra, 100, stdin) != NULL && extra[strlen(extra) - 1] != '\n') {
        }
    }
    removeNewline(text);

    return 1;
}

char toUpperLetter(char letter) {
    if (letter >= 'a' && letter <= 'z') {
        letter = letter - 'a' + 'A';
    }
    return letter;
}

char readChoice(char whenEnded) {
    char line[100];
    int i = 0;

    if (readLine(line, 100) == 0) {
        return whenEnded;
    }

    while (line[i] == ' ') {
        i++;
    }
    if (line[i] == '\0') {
        return ' ';
    }

    return toUpperLetter(line[i]);
}

int loadQuestions(char filename[]) {
    FILE *fp = fopen(filename, "r");
    char record[7][200];
    char letter;
    int complete;
    int count = 0;
    int ignored = 0;

    if (fp == NULL) {
        printf("Error: could not open %s.\n", filename);
        printf("Keep it in the same folder you run the program from.\n");
        return 0;
    }

    while (count < 50) {
        complete = 1;

        for (int i = 0; i < 7; i++) {
            if (fgets(record[i], 200, fp) == NULL) {
                complete = 0;
                break;
            }
            removeNewline(record[i]);
        }

        if (complete == 0) {
            break;
        }

        letter = toUpperLetter(record[6][0]);
        if (letter < 'A' || letter > 'D') {
            ignored++;
            continue;
        }

        record[0][29] = '\0';
        strcpy(topic[count], record[0]);
        strcpy(question[count], record[1]);
        strcpy(choiceA[count], record[2]);
        strcpy(choiceB[count], record[3]);
        strcpy(choiceC[count], record[4]);
        strcpy(choiceD[count], record[5]);
        correct[count] = letter;
        count++;
    }

    fclose(fp);

    if (ignored > 0) {
        printf("Warning: %d question(s) in %s were ignored (the answer letter was not A, B, C, or D).\n", ignored, filename);
    }

    return count;
}


void showMenu() {
    printf("\n==============================\n");
    printf("        QUIZ SYSTEM\n");
    printf("==============================\n");
    printf("1. Start Quiz\n");
    printf("2. Score History\n");
    printf("3. Leaderboard\n");
    printf("4. Teacher Mode\n");
    printf("5. Instructions\n");
    printf("6. Exit\n");
    printf("------------------------------\n");
    printf("Enter your choice: ");
}

void showInstructions() {
    printf("\n--- INSTRUCTIONS ---\n");
    printf("1. Choose Start Quiz, then pick a subject.\n");
    printf("2. Pick a round: Quick (5), Standard (10), or Full (all questions).\n");
    printf("3. Type A, B, C, or D to answer.\n");
    printf("4. Type S to skip a question. You can answer skipped ones at the end.\n");
    printf("5. Type F to finish early and see your result.\n");
    printf("6. Type H for the 50:50 lifeline. It removes two wrong choices (once per game).\n");
    printf("7. Every correct answer is worth 1 point. Wrong and skipped answers are worth 0.\n");
    printf("8. Your score is shown as: Score: 15 / 20 points.\n");
    printf("9. Answer correctly several times in a row to build a streak. The streak is\n");
    printf("   just for fun: it does not change your points. Skipping keeps your streak.\n");
    printf("10. Every finished game is saved in %s.\n", scoresFile);
    printf("11. Score History and Leaderboard show the saved games.\n");
}

int chooseSubject() {
    char option;
    int index = -2;

    printf("\nChoose a subject:\n");
    for (int i = 0; i < 3; i++) {
        printf("%d. %s\n", i + 1, subjectName[i]);
    }
    printf("0. Back\n");
    printf("Your choice: ");

    while (index == -2) {
        option = readChoice('0');

        if (option >= '1' && option <= '3') {
            index = option - '1';
        } else if (option == '0') {
            index = -1;
        } else {
            printf("Invalid. Please enter 0 to 3: ");
        }
    }

    return index;
}

int askText(char prompt[], char text[], int size, int maxLength) {
    int ok = 0;
    int length;

    while (ok == 0) {
        printf("%s", prompt);

        if (readLine(text, size) == 0) {
            return 0;
        }

        length = strlen(text);
        if (length == 0) {
            printf("This cannot be empty. Try again.\n");
        } else if (length > maxLength) {
            printf("Too long (maximum %d characters). Try again.\n", maxLength);
        } else {
            ok = 1;
        }
    }

    return 1;
}

int prepareFile(char filename[]) {
    FILE *fp = fopen(filename, "r");
    char line[200];
    int lines = 0;
    int endsWithNewline = 1;
    int length;

    if (fp == NULL) {
        return 0;
    }

    while (fgets(line, 200, fp) != NULL) {
        length = strlen(line);
        lines++;
        endsWithNewline = (length > 0 && line[length - 1] == '\n');
    }
    fclose(fp);

    if (lines > 0 && endsWithNewline == 0) {
        fp = fopen(filename, "a");
        if (fp != NULL) {
            fprintf(fp, "\n");
            fclose(fp);
        }
    }

    return lines / 7;
}

void addQuestion() {
    char topicText[60];
    char questionText[200];
    char textA[200];
    char textB[200];
    char textC[200];
    char textD[200];
    char letterText[10];
    char letter = ' ';
    char save;
    int subject;
    int count;
    FILE *fp;

    subject = chooseSubject();
    if (subject == -1) {
        return;
    }

    count = prepareFile(subjectFile[subject]);
    if (count >= 50) {
        printf("\n%s already has the maximum of 50 questions.\n", subjectName[subject]);
        return;
    }

    printf("\nAdding question %d to %s\n", count + 1, subjectName[subject]);

    if (askText("Topic (max 28 characters): ", topicText, 60, 28) == 0) return;
    if (askText("Question (max 150 characters): ", questionText, 200, 150) == 0) return;
    if (askText("Choice A: ", textA, 200, 120) == 0) return;
    if (askText("Choice B: ", textB, 200, 120) == 0) return;
    if (askText("Choice C: ", textC, 200, 120) == 0) return;
    if (askText("Choice D: ", textD, 200, 120) == 0) return;

    while (letter == ' ') {
        printf("Correct letter (A, B, C, or D): ");

        if (readLine(letterText, 10) == 0) {
            return;
        }

        letter = toUpperLetter(letterText[0]);
        if (strlen(letterText) != 1 || letter < 'A' || letter > 'D') {
            printf("Please type A, B, C, or D.\n");
            letter = ' ';
        }
    }

    printf("\nTopic   : %s\n", topicText);
    printf("Question: %s\n", questionText);
    printf("A. %s\nB. %s\nC. %s\nD. %s\n", textA, textB, textC, textD);
    printf("Answer  : %c\n", letter);
    printf("Save this question? (Y/N): ");
    save = readChoice('N');

    if (save == 'Y') {
        fp = fopen(subjectFile[subject], "a");
        if (fp == NULL) {
            printf("Error: could not open %s.\n", subjectFile[subject]);
            return;
        }

        fprintf(fp, "%s\n%s\n", topicText, questionText);
        fprintf(fp, "A. %s\nB. %s\nC. %s\nD. %s\n%c\n", textA, textB, textC, textD, letter);
        fclose(fp);

        printf("Question saved to %s.\n", subjectFile[subject]);
    } else {
        printf("Question not saved.\n");
    }
}

void resetScores() {
    char confirm;
    FILE *fp;

    printf("\nThis will delete ALL saved score records.\n");
    printf("Type Y to continue (any other key cancels): ");
    confirm = readChoice('N');

    if (confirm != 'Y') {
        printf("Cancelled. No records were deleted.\n");
        return;
    }

    fp = fopen(scoresFile, "w");
    if (fp == NULL) {
        printf("Error: could not open %s.\n", scoresFile);
        return;
    }
    fclose(fp);

    printf("All score records were deleted.\n");
}

void teacherMode() {
    char password[50];
    char option;
    int tries = 0;
    int granted = 0;

    printf("\n=== TEACHER MODE ===\n");

    while (tries < 3 && granted == 0) {
        printf("Enter the password: ");

        if (readLine(password, 50) == 0) {
            return;
        }

        if (strcmp(password, teacherPassword) == 0) {
            granted = 1;
        } else {
            tries++;
            if (tries < 3) {
                printf("Wrong password. Tries left: %d\n", 3 - tries);
            }
        }
    }

    if (granted == 0) {
        printf("Too many wrong tries. Returning to the menu.\n");
        return;
    }

    do {
        printf("\n--- Teacher Menu ---\n");
        printf("1. Add a question\n");
        printf("2. Reset all score records\n");
        printf("0. Back\n");
        printf("Your choice: ");
        option = readChoice('0');

        switch (option) {
            case '1':
                addQuestion();
                break;
            case '2':
                resetScores();
                break;
            case '0':
                break;
            default:
                printf("Invalid choice. Please enter 0, 1, or 2.\n");
        }
    } while (option != '0');
}


int chooseRound() {
    char option;
    int size = 0;

    printf("\nChoose a round:\n");
    printf("1. Quick (5 questions)\n");
    printf("2. Standard (10 questions)\n");
    printf("3. Full (all %d questions)\n", totalQuestions);
    printf("Your choice: ");

    while (size == 0) {
        option = readChoice('3');

        switch (option) {
            case '1':
                size = 5;
                break;
            case '2':
                size = 10;
                break;
            case '3':
                size = totalQuestions;
                break;
            default:
                printf("Invalid. Please enter 1, 2, or 3: ");
        }
    }

    if (size > totalQuestions) {
        size = totalQuestions;
    }

    return size;
}

void getName(char name[], int size) {
    int ok = 0;

    while (ok == 0) {
        printf("\nEnter your name: ");

        if (readLine(name, size) == 0) {
            strcpy(name, "Player");
            ok = 1;
        } else if (strlen(name) == 0) {
            printf("Name cannot be empty. Please try again.\n");
        } else {
            ok = 1;
        }
    }
}

char getResponse(int lifelineAvailable) {
    char response;
    int valid = 0;

    if (lifelineAvailable == 1) {
        printf("Your response (A-D, S, F, H): ");
    } else {
        printf("Your response (A-D, S, F): ");
    }

    while (valid == 0) {
        response = readChoice('F');

        if ((response >= 'A' && response <= 'D') || response == 'S' || response == 'F') {
            valid = 1;
        } else if (response == 'H' && lifelineAvailable == 1) {
            valid = 1;
        } else if (response == 'H') {
            printf("The 50:50 lifeline was already used. Try again: ");
        } else {
            printf("Invalid. Type A, B, C, D, S (skip), or F (finish): ");
        }
    }

    return response;
}

void showQuestion(int number, int roundSize, int q, char hide1, char hide2) {
    printf("\nQuestion %d of %d   [Topic: %s]\n", number, roundSize, topic[q]);
    printf("%s\n", question[q]);

    if (hide1 != 'A' && hide2 != 'A') {
        printf("%s\n", choiceA[q]);
    }
    if (hide1 != 'B' && hide2 != 'B') {
        printf("%s\n", choiceB[q]);
    }
    if (hide1 != 'C' && hide2 != 'C') {
        printf("%s\n", choiceC[q]);
    }
    if (hide1 != 'D' && hide2 != 'D') {
        printf("%s\n", choiceD[q]);
    }

    printf("(A-D = answer, S = skip, F = finish now)\n");
}

void playQuiz(int subject) {
    char name[50];
    int roundIdx[50];
    char playerAns[50];
    char status[50];
    int roundSize;
    int lifelineAvailable = 1;
    int stop = 0;
    int correctCount = 0;
    int wrong = 0;
    int skipped = 0;
    int notAnswered = 0;
    int streak = 0;
    int bestStreak = 0;
    char response;
    char hide1;
    char hide2;
    char answerChoice;

    totalQuestions = loadQuestions(subjectFile[subject]);
    if (totalQuestions == 0) {
        printf("\nNo questions could be loaded for %s.\n", subjectName[subject]);
        return;
    }

    printf("\n--- %s ---\n", subjectName[subject]);
    roundSize = chooseRound();
    getName(name, 50);

    printf("\nControls: A-D = answer, S = skip, F = finish early, H = 50:50 (once per game).\n");

    for (int i = 0; i < roundSize; i++) {
        roundIdx[i] = i * totalQuestions / roundSize;
        playerAns[i] = ' ';
        status[i] = 'N';
    }

    for (int pass = 1; pass <= 2 && stop == 0; pass++) {
        if (pass == 2) {
            int skippedNow = 0;

            for (int i = 0; i < roundSize; i++) {
                if (status[i] == 'S') {
                    skippedNow++;
                }
            }
            if (skippedNow == 0) {
                break;
            }

            printf("\nYou skipped %d question(s). Answer them now? (Y/N): ", skippedNow);
            answerChoice = readChoice('N');
            if (answerChoice != 'Y') {
                break;
            }
        }

        for (int i = 0; i < roundSize && stop == 0; i++) {
            int q = roundIdx[i];

            if (pass == 1 && status[i] != 'N') {
                continue;
            }
            if (pass == 2 && status[i] != 'S') {
                continue;
            }

            hide1 = ' ';
            hide2 = ' ';
            showQuestion(i + 1, roundSize, q, hide1, hide2);
            response = getResponse(lifelineAvailable);

            if (response == 'H') {
                lifelineAvailable = 0;

                for (int k = 0; k < 4; k++) {
                    char letter = 'A' + k;

                    if (letter != correct[q]) {
                        if (hide1 == ' ') {
                            hide1 = letter;
                        } else if (hide2 == ' ') {
                            hide2 = letter;
                        }
                    }
                }

                printf("\n50:50 used! Two wrong choices were removed.\n");
                showQuestion(i + 1, roundSize, q, hide1, hide2);
                response = getResponse(lifelineAvailable);
            }

            if (response == 'F') {
                stop = 1;
            } else if (response == 'S') {
                status[i] = 'S';
                printf("Skipped.\n");
            } else if (response == correct[q]) {
                status[i] = 'C';
                playerAns[i] = response;
                streak++;
                if (streak > bestStreak) {
                    bestStreak = streak;
                }
                printf("Correct! +1 point\n");
                if (streak >= 2) {
                    printf("Streak: %d correct in a row!\n", streak);
                }
            } else {
                status[i] = 'W';
                playerAns[i] = response;
                printf("Wrong. The correct answer is %c.\n", correct[q]);
                if (streak >= 2) {
                    printf("Your streak of %d ended.\n", streak);
                }
                streak = 0;
            }
        }
    }

    for (int i = 0; i < roundSize; i++) {
        if (status[i] == 'C') {
            correctCount++;
        } else if (status[i] == 'W') {
            wrong++;
        } else if (status[i] == 'S') {
            skipped++;
        } else {
            notAnswered++;
        }
    }

    if (correctCount + wrong + skipped == 0) {
        printf("\nNo questions were answered, so nothing was saved.\n");
        return;
    }

    showResult(name, subject, correctCount, wrong, skipped, notAnswered, roundSize, bestStreak);
    saveRecord(name, subject, correctCount, roundSize);
    showTopicReport(roundIdx, status, roundSize);

    printf("\nShow the answer review? (Y/N): ");
    answerChoice = readChoice('N');

    if (answerChoice == 'Y') {
        showReview(roundIdx, playerAns, status, roundSize);
    }
}


void showResult(char name[], int subject, int correctCount, int wrong, int skipped, int notAnswered, int roundSize, int bestStreak) {
    printf("\n=== RESULT ===\n");
    printf("Player       : %s\n", name);
    printf("Subject      : %s\n", subjectName[subject]);
    printf("Score: %d / %d points\n", correctCount, roundSize);
    printf("Correct      : %d\n", correctCount);
    printf("Wrong        : %d\n", wrong);
    printf("Skipped      : %d\n", skipped);
    printf("Not answered : %d\n", notAnswered);
    printf("Best streak  : %d correct in a row\n", bestStreak);
}

void saveRecord(char name[], int subject, int score, int total) {
    FILE *fp = fopen(scoresFile, "a");

    if (fp == NULL) {
        printf("Could not save your score to %s.\n", scoresFile);
        return;
    }

    fprintf(fp, "%s\n%d %d %d\n", name, subject, score, total);
    fclose(fp);

    printf("Your score was saved to %s.\n", scoresFile);
}

void showTopicReport(int roundIdx[], char status[], int roundSize) {
    char names[10][30];
    int right[10];
    int seen[10];
    int count = 0;
    int weakest = -1;
    int mostMissed = 0;
    int missed;

    for (int t = 0; t < 10; t++) {
        right[t] = 0;
        seen[t] = 0;
    }

    for (int i = 0; i < roundSize; i++) {
        int t = -1;
        int q = roundIdx[i];

        if (status[i] == 'N') {
            continue;
        }

        for (int j = 0; j < count; j++) {
            if (strcmp(names[j], topic[q]) == 0) {
                t = j;
            }
        }

        if (t == -1 && count < 10) {
            strcpy(names[count], topic[q]);
            t = count;
            count++;
        }

        if (t == -1) {
            continue;
        }

        seen[t]++;
        if (status[i] == 'C') {
            right[t]++;
        }
    }

    printf("\n=== SCORE BY TOPIC ===\n");

    for (int t = 0; t < count; t++) {
        missed = seen[t] - right[t];
        printf("%s: %d / %d correct\n", names[t], right[t], seen[t]);

        if (missed > mostMissed) {
            mostMissed = missed;
            weakest = t;
        }
    }

    if (weakest != -1) {
        printf("Review this topic first: %s (missed %d)\n", names[weakest], mostMissed);
    } else {
        printf("Great job! No weak topic.\n");
    }
}

void showReview(int roundIdx[], char playerAns[], char status[], int roundSize) {
    int shown = 0;

    printf("\n=== ANSWER REVIEW ===\n");

    for (int i = 0; i < roundSize; i++) {
        int q = roundIdx[i];

        if (status[i] == 'W' || status[i] == 'S') {
            shown++;
            printf("\nQ%d [%s]\n", i + 1, topic[q]);
            printf("%s\n", question[q]);
            printf("%s\n", choiceA[q]);
            printf("%s\n", choiceB[q]);
            printf("%s\n", choiceC[q]);
            printf("%s\n", choiceD[q]);

            if (status[i] == 'S') {
                printf("Your answer : Skipped\n");
            } else {
                printf("Your answer : %c\n", playerAns[i]);
            }
            printf("Correct     : %c\n", correct[q]);
        }
    }

    if (shown == 0) {
        printf("Nothing to review. All answers were correct!\n");
    }
}

void showHistory() {
    FILE *fp = fopen(scoresFile, "r");
    char name[50];
    char rest[100];
    int subject;
    int score;
    int total;
    int number = 0;
    int ignored = 0;

    if (fp == NULL) {
        printf("\nNo records yet. Play a quiz first.\n");
        return;
    }

    printf("\n=== SCORE HISTORY (oldest first) ===\n");

    while (fgets(name, 50, fp) != NULL) {
        removeNewline(name);

        if (fscanf(fp, "%d %d %d", &subject, &score, &total) != 3) {
            break;
        }
        fgets(rest, 100, fp);

        if (subject < 0 || subject > 2 || total <= 0 || score < 0 || score > total) {
            ignored++;
            continue;
        }

        number++;
        printf("%d. %s | %s | Score: %d / %d points\n", number, name, subjectName[subject], score, total);
    }

    fclose(fp);

    if (number == 0) {
        printf("No records yet. Play a quiz first.\n");
    }
    if (ignored > 0) {
        printf("(%d invalid record(s) were ignored.)\n", ignored);
    }
}

void showLeaderboard() {
    FILE *fp;
    char names[100][50];
    int pts[100];
    int tot[100];
    char name[50];
    char tempName[50];
    char rest[100];
    int wanted;
    int subject;
    int score;
    int total;
    int count = 0;
    int temp;
    int top;

    wanted = chooseSubject();
    if (wanted == -1) {
        return;
    }

    fp = fopen(scoresFile, "r");
    if (fp == NULL) {
        printf("\nNo records yet. Play a quiz first.\n");
        return;
    }

    while (count < 100 && fgets(name, 50, fp) != NULL) {
        removeNewline(name);

        if (fscanf(fp, "%d %d %d", &subject, &score, &total) != 3) {
            break;
        }
        fgets(rest, 100, fp);

        if (subject == wanted && total > 0 && score >= 0 && score <= total) {
            strcpy(names[count], name);
            pts[count] = score;
            tot[count] = total;
            count++;
        }
    }

    fclose(fp);

    if (count == 0) {
        printf("\nNo records yet for %s.\n", subjectName[wanted]);
        return;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (pts[j] < pts[j + 1]) {
                strcpy(tempName, names[j]);
                strcpy(names[j], names[j + 1]);
                strcpy(names[j + 1], tempName);

                temp = pts[j];
                pts[j] = pts[j + 1];
                pts[j + 1] = temp;

                temp = tot[j];
                tot[j] = tot[j + 1];
                tot[j + 1] = temp;
            }
        }
    }

    top = count;
    if (top > 5) {
        top = 5;
    }

    printf("\n=== LEADERBOARD: %s (top %d) ===\n", subjectName[wanted], top);

    for (int i = 0; i < top; i++) {
        printf("%d. %s - Score: %d / %d points\n", i + 1, names[i], pts[i], tot[i]);
    }
}