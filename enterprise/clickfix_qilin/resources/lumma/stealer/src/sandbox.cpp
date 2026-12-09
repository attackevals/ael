/*
 * This file implements anti-sandbox functionality via mouse position verification.
 */

#include "sandbox.hpp"

#ifdef COMPILE_FOR_PROTECTIONS
#define ITER_POS_SLEEP_INT 200 * 10000
#else
#define ITER_POS_SLEEP_INT 50 * 10000
#endif // COMPILE_FOR_PROTECTIONS

/*
 * VerifyMousePositions:
 *      About:
 *          Helper function for PerformMouseCheck that checks the following for the given
 *          mouse positions:
 *              - Each position is different from is previous one
 *              - The angle between each adjacent position vector is <= 45 degrees
 *      Result:
 *          true if the mouse positions pass the checks, false otherwise
 *      MITRE ATT&CK Techniques:
 *          T1497.002: Virtualization/Sandbox Evasion: User Activity Based Checks
 *      CTI:
 *          https://outpost24.com/blog/lummac2-anti-sandbox-technique-trigonometry-human-detection/
 */
bool VerifyMousePositions(POINT positions[NUM_POSITIONS_TO_CHECK]) {
    // Make sure each position is different from its previous one
    for (int i = 1; i < NUM_POSITIONS_TO_CHECK; i++) {
        if (_position_eq(&(positions[i]), &(positions[i-1]))) {
            return false;
        }
    }

    // Gather the N-1 vectors from the N positions
    VECTOR vectors[NUM_POSITIONS_TO_CHECK - 1];
    for (int i = 1; i < NUM_POSITIONS_TO_CHECK; i++) {
        vectors[i-1].x = positions[i].x - positions[i-1].x;
        vectors[i-1].y = positions[i].y - positions[i-1].y;
    }

    // Calculate angle between each pair of subsequent vectors
    // If any are over 45 degrees, the check fails
    for (int i = 1; i < NUM_POSITIONS_TO_CHECK - 1; i++) {
        if (_get_angle(&(vectors[i-1]), &(vectors[i])) > 45.0) {
            return false;
        }
    }

    return true;
}

/*
 * PerformMouseCheck:
 *      About:
 *          Checks for realistic human mouse movements using the following algorithm:
 *              - Waits in 300ms intervals until the mouse position changes
 *              - Once a mouse position change is detected, gather the next 5 mouse positions in
 *                50ms time intervals (200ms for the protections variant)
 *              - Validate the mouse positions by making sure that consecutive mouse positions
 *                are different and that mouse movement vectors are no more than 45 degrees off from each other.
 *              - If the mouse positions do not meet the necessary requirements, the 300ms wait loop repeats.
 *      Result:
 *          ERROR_SUCCESS on successful mouse check, otherwise error code if an API call fails.
 *          Note that failing a mouse check due to erratic or static mouse positions will not result
 *          in function failure. The function only returns on success or if an API call fails.
 *      MITRE ATT&CK Techniques:
 *          T1497.002: Virtualization/Sandbox Evasion: User Activity Based Checks
 *      CTI:
 *          https://outpost24.com/blog/lummac2-anti-sandbox-technique-trigonometry-human-detection/
 */
DWORD PerformMouseCheck(func_pointers* fp) {
    POINT pos_to_check[NUM_POSITIONS_TO_CHECK];

    while (true) {
        // get initial mouse position
        POINT pos_a;
        POINT pos_b;
        if (!fp->fp_GetCursorPos(&pos_a)) {
            return fp->fp_GetLastError();
        }

        // wait in 300ms intervals until position changes
        gatekeeper::LARGE_INTEGER64 sleep_interval = {0};
        do {
            // 1M nanoseconds in 1millisecond - increments of 100ns
            sleep_interval.QuadPart = -(300 * 10000);
            fp->fp_ZwDelayExecution(TRUE, &sleep_interval);
            if (!fp->fp_GetCursorPos(&pos_b)) {
                return fp->fp_GetLastError();
            }
        } while (_position_eq(&pos_a, &pos_b));
        
        // if there was a change, get next 5 mouse positions 
        // with 50ms pauses in between (200ms for protections to account for lag) and perform checks on them
        for (int i = 0; i < NUM_POSITIONS_TO_CHECK; i++) {
            sleep_interval.QuadPart = -(ITER_POS_SLEEP_INT);
            fp->fp_ZwDelayExecution(TRUE, &sleep_interval);
            if (!fp->fp_GetCursorPos(&(pos_to_check[i]))) {
                return fp->fp_GetLastError();
            }
        }

        if (VerifyMousePositions(pos_to_check)) {
            break;
        }
    }

    return ERROR_SUCCESS;
}
