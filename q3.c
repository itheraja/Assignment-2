#include <stdio.h>

#define ROWS 5
#define COLS 5

void updateSectorStatus(int grid[ROWS][COLS]);
void querySectorStatus(int grid[ROWS][COLS]);
void runSystemDiagnostic(int grid[ROWS][COLS]);

int main() {
    int grid[ROWS][COLS] = {0};
    int choice;

    do {
        printf("\n1. Update Sector Status\n2. Query Sector Status\n3. Run System Diagnostic\n4. Exit\nChoose: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1: updateSectorStatus(grid); break;
            case 2: querySectorStatus(grid); break;
            case 3: runSystemDiagnostic(grid); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while(choice != 4);
    return 0;
}

void updateSectorStatus(int grid[ROWS][COLS]) {
    int row, col, flag, set;
    printf("Enter row and column (0-based): ");
    scanf("%d%d", &row, &col);
    printf("Enter flag to set/clear (0=Power, 1=Overload, 2=Maintenance): ");
    scanf("%d", &flag);
    printf("Set (1) or clear (0): ");
    scanf("%d", &set);

    if(set)
        grid[row][col] |= (1 << flag); 
    else
        grid[row][col] &= ~(1 << flag);

    printf("Status updated.\n");
}

void querySectorStatus(int grid[ROWS][COLS]) {
    int row, col, status;
    printf("Enter row and column (0-based): ");
    scanf("%d%d", &row, &col);
    status = grid[row][col];

    printf("Power: %s\n", (status & 1) ? "ON" : "OFF");
    printf("Overload Warning: %s\n", (status & 2) ? "Yes" : "No");
    printf("Maintenance Required: %s\n", (status & 4) ? "Yes" : "No");
}

void runSystemDiagnostic(int grid[ROWS][COLS]) {
    int overloaded = 0, maintenance = 0;
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            if(grid[i][j] & 2) overloaded++;
            if(grid[i][j] & 4) maintenance++;
        }
    }
    printf("Total overloaded sectors: %d\n", overloaded);
    printf("Total sectors requiring maintenance: %d\n", maintenance);
}
