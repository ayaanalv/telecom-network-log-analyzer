#include "telecom.h"

/*
    Helper: computeBillForLog
    Purpose: Computes the billed amount for a single log entry using the given rates.
*/
static double computeBillForLog(LogEntry log) {
    /*
        Assumption (typical billing logic): Only successful calls are billed.
        If your course expects dropped calls to be billed too, remove the success check.
    */
    double subtotal;
    if (log.successCode != 1) {
        return 0.0;
    }

    subtotal = ((double)log.duration * (double)CALL_RATE) + ((double)log.dataUsage * (double)DATA_RATE);
    return subtotal * (double)TAX_RATE;
}

/*
 * Function: getHighestBilledUser
 * Purpose: Identifies the User ID responsible for the largest total bill in the dataset. 
 */
double getHighestBilledUser(LogEntry logs[], int count, char *resultUID) {
    int i;
    int uniqueUsers = 0;

    char userIDs[MAX_LOGS][MAX_ID_LEN];
    double totals[MAX_LOGS];

    double bestTotal = 0.0;
    int bestIdx = -1;

    if (resultUID != NULL) {
        resultUID[0] = '\0';
    }
    if (logs == NULL || count <= 0 || resultUID == NULL) {
        return 0.0;
    }

    for (i = 0; i < count; i++) {
        int j;
        int idx = -1;

        /* Find existing user */
        for (j = 0; j < uniqueUsers; j++) {
            if (strncmp(userIDs[j], logs[i].userID, MAX_ID_LEN) == 0) {
                idx = j;
                break;
            }
        }

        /* New user */
        if (idx == -1) {
            idx = uniqueUsers;
            strncpy(userIDs[uniqueUsers], logs[i].userID, MAX_ID_LEN - 1);
            userIDs[uniqueUsers][MAX_ID_LEN - 1] = '\0';
            totals[uniqueUsers] = 0.0;
            uniqueUsers++;
        }

        totals[idx] += computeBillForLog(logs[i]);
    }

    for (i = 0; i < uniqueUsers; i++) {
        if (i == 0 || totals[i] > bestTotal) {
            bestTotal = totals[i];
            bestIdx = i;
        }
    }

    if (bestIdx >= 0) {
        strncpy(resultUID, userIDs[bestIdx], MAX_ID_LEN - 1);
        resultUID[MAX_ID_LEN - 1] = '\0';
    }

    return bestTotal;
}
