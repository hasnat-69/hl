#include <stdio.h>
#include <stdbool.h>

typedef struct {
    char laneName[20];
    int vehicleCount;
    bool isEmergency;
    int priorityScore;
} Lane;

void calculatePriority(Lane lanes[], int n) {
    for (int i = 0; i < n; i++) {
        if (lanes[i].isEmergency) {
            lanes[i].priorityScore = 1000 + lanes[i].vehicleCount;
        } else {
            lanes[i].priorityScore = lanes[i].vehicleCount;
        }
    }
}

void sortLanesByPriority(Lane lanes[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (lanes[j].priorityScore < lanes[j + 1].priorityScore) {
                Lane temp = lanes[j];
                lanes[j] = lanes[j + 1];
                lanes[j + 1] = temp;
            }
        }
    }
}

void saveToFile(Lane lanes[], int n) {
   
    FILE *file = fopen("traffic_history.txt", "a");

    if (file == NULL) {
        printf("\n[Error] File opening failed! Traffic data couldn't be saved.\n");
        return;
    }

    fprintf(file, "=========================================\n");
    fprintf(file, "       TRAFFIC RECORD SESSION            \n");
    fprintf(file, "=========================================\n");

    for (int i = 0; i < n; i++) {
        fprintf(file, "%s | Vehicles: %d | Emergency: %s | Priority Score: %d\n",
                lanes[i].laneName,
                lanes[i].vehicleCount,
                lanes[i].isEmergency ? "YES" : "NO",
                lanes[i].priorityScore);
    }
    fprintf(file, "\n");

    fclose(file);
    printf("\n[SUCCESS] Traffic data has been saved to 'traffic_history.txt' successfully!\n");
}

int main() {
    Lane lanes[4] = {
        {"Lane A (North)", 0, false, 0},
        {"Lane B (South)", 0, false, 0},
        {"Lane C (East)",  0, false, 0},
        {"Lane D (West)",  0, false, 0}
    };
    int n = 4;
    int emergencyInput;

    printf("=========================================\n");
    printf("    SMART TRAFFIC SIGNAL OPTIMIZER        \n");
    printf("=========================================\n\n");
    printf("--- ENTER TRAFFIC DATA ---\n");
    for (int i = 0; i < n; i++) {
        printf("\n[%s]\n", lanes[i].laneName);

        printf("  Enter number of vehicles: ");
        scanf("%d", &lanes[i].vehicleCount);

        printf("  Is there an Emergency/Ambulance? (1 = YES, 0 = NO): ");
        scanf("%d", &emergencyInput);
        lanes[i].isEmergency = (emergencyInput == 1);
    }

    calculatePriority(lanes, n);

    printf("\n\n--- CURRENT TRAFFIC STATUS ---\n");
    for (int i = 0; i < n; i++) {
        printf("%s -> Vehicles: %d | Emergency: %s | Priority Score: %d\n",
               lanes[i].laneName,
               lanes[i].vehicleCount,
               lanes[i].isEmergency ? "YES (Ambulance)" : "NO",
               lanes[i].priorityScore);
    }


    saveToFile(lanes, n);

    sortLanesByPriority(lanes, n);

    printf("\n=========================================\n");
    printf("  TRAFFIC SIGNAL CLEARANCE SEQUENCE   \n");
    printf("=========================================\n");

    for (int i = 0; i < n; i++) {
        printf("\nStep %d: GREEN LIGHT -> %s\n", i + 1, lanes[i].laneName);
        printf("        (Priority Score: %d | Vehicles: %d)\n", lanes[i].priorityScore, lanes[i].vehicleCount);

        if (lanes[i].isEmergency) {
            printf("        Reason: Emergency vehicle cleared first!\n");
        } else if (lanes[i].vehicleCount > 0) {
            printf("        Reason: Cleared based on vehicle density.\n");
        } else {
            printf("        Reason: No traffic in this lane.\n");
        }
    }

    return 0;
}