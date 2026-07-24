#include "telecom.h"

/**
 * Function: loadLogs
 * Purpose: Reads network log data from a text file into an array of LogEntry structs.
 */
int loadLogs(char *filename, LogEntry logs[]) {
    FILE *fp = NULL;
    char line[256];
    int count = 0;

    if (filename == NULL || logs == NULL) {
        return 0;
    }

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL && count < MAX_LOGS) {
        LogEntry temp;
        char uid_buf[MAX_ID_LEN];
        int duration = 0;
        float dataUsage = 0.0f;
        int towerID = 0;
        int successCode = 0;

        /* Trim trailing newline(s) */
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }

        /* Parse CSV line: UserID,Duration,DataUsage,TowerID,SuccessCode */
        if (sscanf(line, "%19[^,],%d,%f,%d,%d", uid_buf, &duration, &dataUsage, &towerID, &successCode) != 5) {
            continue;
        }

        /* Basic validation */
        if (strncmp(uid_buf, "UID-", 4) != 0) {
            continue;
        }
        if (!(successCode == 0 || successCode == 1)) {
            continue;
        }
        if (duration < 0 || dataUsage < 0.0f) {
            continue;
        }

        memset(&temp, 0, sizeof(LogEntry));
        strncpy(temp.userID, uid_buf, MAX_ID_LEN - 1);
        temp.duration = duration;
        temp.dataUsage = dataUsage;
        temp.towerID = towerID;
        temp.successCode = successCode;

        logs[count] = temp;
        count++;
    }

    fclose(fp);
    return count;
}

/**
 * Function: saveReport
 * Purpose: Generates a CSV file containing logs filtered by their success status.
 */
int saveReport(char *filename, LogEntry logs[], int count, int filterCode) {
    FILE *fp = NULL;
    int written = 0;
    int i;

    if (filename == NULL || logs == NULL) {
        return 0;
    }
    if (!(filterCode == 0 || filterCode == 1)) {
        return 0;
    }
    if (count < 0) {
        return 0;
    }

    fp = fopen(filename, "w");
    if (fp == NULL) {
        return 0;
    }

    /* Header row for readability */
    fprintf(fp, "UserID,Duration,DataUsage,TowerID,SuccessCode\n");

    for (i = 0; i < count; i++) {
        if (logs[i].successCode == filterCode) {
            fprintf(fp, "%s,%d,%.2f,%d,%d\n",
                    logs[i].userID,
                    logs[i].duration,
                    logs[i].dataUsage,
                    logs[i].towerID,
                    logs[i].successCode);
            written++;
        }
    }

    fclose(fp);
    return written;
}
