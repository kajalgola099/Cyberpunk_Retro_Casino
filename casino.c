#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 1. DOUBLY LINKED LIST FOR LIVE LEADERBOARD
struct Player {
    char name[30];
    int score;
    struct Player *prev, *next;
};
struct Player *head = NULL;

// 2. STACK FOR RECENT GAME HISTORY (Last 5 games)
char historyStack[5][60];
int top = -1;

void pushHistory(char *record) {
    if (top < 4) {
        top++;
        strcpy(historyStack[top], record);
    } else {
        for (int i = 0; i < 4; i++) strcpy(historyStack[i], historyStack[i+1]);
        strcpy(historyStack[4], record);
    }
}

void showHistory() {
    printf("\n\033[1;35m--- RECENT GAME HISTORY (STACK LIFO) ---\033[0m\n");
    if (top == -1) { printf("No games played yet!\n"); return; }
    for (int i = top; i >= 0; i--) printf("[%d] %s\n", top - i + 1, historyStack[i]);
}

// 3. QUEUE FOR CYBER SNAKE BODY GROWTH
struct Point { int x, y; };
struct Point snakeQueue[20];
int front = 0, rear = 0;

void updateLeaderboard(char *name, int points) {
    struct Player *curr = head;
    while (curr != NULL) {
        if (strcmp(curr->name, name) == 0) {
            curr->score += points;
            return;
        }
        curr = curr->next;
    }
    struct Player *newNode = (struct Player*)malloc(sizeof(struct Player));
    strcpy(newNode->name, name);
    newNode->score = points;
    newNode->prev = NULL;
    newNode->next = head;
    if (head != NULL) head->prev = newNode;
    head = newNode;
}

// BUBBLE SORT ON LINKED LIST
void sortLeaderboard() {
    if (head == NULL) return;
    int swapped;
    struct Player *ptr1;
    do {
        swapped = 0;
        ptr1 = head;
        while (ptr1->next != NULL) {
            if (ptr1->score < ptr1->next->score) {
                int tempScore = ptr1->score;
                char tempName[30];
                strcpy(tempName, ptr1->name);
                ptr1->score = ptr1->next->score;
                strcpy(ptr1->name, ptr1->next->name);
                ptr1->next->score = tempScore;
                strcpy(ptr1->next->name, tempName);
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
    } while (swapped);
}

// FILE HANDLING: SAVE & LOAD
void saveToFile() {
    FILE *fp = fopen("scores.txt", "w");
    if (fp == NULL) return;
    struct Player *curr = head;
    while (curr != NULL) {
        fprintf(fp, "%s %d\n", curr->name, curr->score);
        curr = curr->next;
    }
    fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen("scores.txt", "r");
    if (fp == NULL) return;
    char name[30];
    int score;
    while (fscanf(fp, "%s %d", name, &score) != EOF) updateLeaderboard(name, score);
    fclose(fp);
}

void showLeaderboard() {
    sortLeaderboard();
    printf("\n\033[1;36m=== LIVE CYBERPUNK LEADERBOARD (LINKED LIST) ===\033[0m\n");
    struct Player *curr = head;
    int rank = 1;
    if (!curr) printf("No players yet.\n");
    while (curr != NULL) {
        printf("Rank #%d | %-15s | Score: %d\n", rank++, curr->name, curr->score);
        curr = curr->next;
    }
}

// GAME 1: CYBER SNAKE (QUEUE SIMULATION)
int playSnake() {
    front = 0; rear = 0;
    snakeQueue[rear++] = (struct Point){0, 0};
    int score = 0, moves;
    printf("\n\033[1;32m[CYBER SNAKE - QUEUE ENGINE]\033[0m\n");
    printf("Snake length = %d. Enter no. of food packets to eat (1-5)? ", rear - front);
    scanf("%d", &moves);
    if (moves < 1 || moves > 5) moves = 3;
    for (int i = 1; i <= moves; i++) {
        snakeQueue[rear++] = (struct Point){i, i*2}; // Enqueue body segment
        score += 20;
        printf("Ate Neon Node #%d! Snake Size (Queue Length): %d | +20 pts\n", i, rear - front);
    }
    return score;
}

// GAME 2: STONE PAPER SCISSORS
int playRPS() {
    int user, comp = (rand() % 3) + 1;
    printf("\n\033[1;33m[CYBER DUEL: 1.Stone  2.Paper  3.Scissors]\033[0m\n Enter your choice: ");
    scanf("%d", &user);
    printf("AI chose: %d\n", comp);
    if (user == comp) { printf("Draw! +10 pts\n"); return 10; }
    if ((user==1 && comp==3) || (user==2 && comp==1) || (user==3 && comp==2)) {
        printf("You Win! +50 pts\n"); return 50;
    }
          printf("AI Wins! +0 pts\n"); return 0;
}

// GAME 3: TIC-TAC-TOE (2D ARRAY)
int playTTT() {
    char board[3][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'}};
    int pos, moves = 0;
    printf("\n\033[1;36m[NEON TIC-TAC-TOE - 2D ARRAY]\033[0m\n");
    while (moves < 5) {
        printf(" %c | %c | %c \n---+---+---\n %c | %c | %c \n---+---+---\n %c | %c | %c \n",
               board[0][0],board[0][1],board[0][2],board[1][0],board[1][1],board[1][2],board[2][0],board[2][1],board[2][2]);
        printf("Choose your box number (1-9): ");
        scanf("%d", &pos);
        int r = (pos-1)/3, c = (pos-1)%3;
        if (pos>=1 && pos<=9 && board[r][c]!='X' && board[r][c]!='O') {
            board[r][c] = 'X'; moves++;
            if ((board[0][0]=='X'&&board[0][1]=='X'&&board[0][2]=='X') ||
                (board[1][0]=='X'&&board[1][1]=='X'&&board[1][2]=='X') ||
                (board[2][0]=='X'&&board[2][1]=='X'&&board[2][2]=='X') ||
                (board[0][0]=='X'&&board[1][1]=='X'&&board[2][2]=='X')) {
                printf("BINGO! Row/Diagonal Matched! +60 pts\n");
                return 60;
            }
            // Simple AI move
            for(int i=0;i<3;i++) for(int j=0;j<3;j++)
                if(board[i][j]!='X' && board[i][j]!='O'){ board[i][j]='O'; i=3; break; }
        } else { printf("Invalid box!\n"); }
    }
    printf("Match Over! +15 participation pts\n");
    return 15;
}

int main() {
    srand(time(0));
    loadFromFile();
    char playerName[30], log[60];
    int choice, pts;

    printf("\033[1;35m=== CYBERPUNK RETRO CASINO: 3-IN-1 HUB ===\033[0m\n");
    printf("Enter your Player Name: ");
    scanf("%s", playerName);

    while (1) {
        printf("\n1. Play Cyber Snake (Queue)\n2. Play Cyber Duel (RPS)\n3. Play Neon Tic-Tac-Toe (2D Array)\n4. Live Leaderboard (Linked List)\n5. Game History (Stack)\n6. Save & Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) { pts = playSnake(); updateLeaderboard(playerName, pts); sprintf(log, "%s played Snake (+%d)", playerName, pts); pushHistory(log); }
        else if (choice == 2) { pts = playRPS(); updateLeaderboard(playerName, pts); sprintf(log, "%s played Duel (+%d)", playerName, pts); pushHistory(log); }
        else if (choice == 3) { pts = playTTT(); updateLeaderboard(playerName, pts); sprintf(log, "%s played TicTacToe (+%d)", playerName, pts); pushHistory(log); }
        else if (choice == 4) showLeaderboard();
        else if (choice == 5) showHistory();
        else if (choice == 6) { saveToFile(); printf("Saved to scores.txt! Goodbye.\n"); break; }
    }
    return 0;
}
