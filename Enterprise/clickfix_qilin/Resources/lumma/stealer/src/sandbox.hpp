/*
 * This file defines anti-sandbox functionality via mouse position verification.
 */

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <cmath>
#include <Windows.h>
#include "functions.hpp"

#define NUM_POSITIONS_TO_CHECK 5
#define PI_VAL 3.141592653589793

struct VECTOR {
    long x;
    long y;
};

inline bool _position_eq(POINT* a, POINT* b) {
    return a->x == b->x && a->y == b->y;
}

inline double _get_magnitude(VECTOR* v) {
    // vector magnitude is square root of sum of squares
    return sqrt((v->x)*(v->x) + (v->y)*(v->y));
}

inline long _dot_product(VECTOR* a, VECTOR* b) {
    return (a->x)*(b->x) + (a->y)*(b->y);
}

// Calculates the angle, in degrees, between 2 vectors,
// where the angle = arccos(dotproduct / product_of_magnitudes)
inline double _get_angle(VECTOR* a, VECTOR* b) {
    return (acos(_dot_product(a, b) / (_get_magnitude(a)*_get_magnitude(b))) * 180.0) / PI_VAL;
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
DWORD PerformMouseCheck(func_pointers* fp);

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
bool VerifyMousePositions(POINT positions[NUM_POSITIONS_TO_CHECK]);
