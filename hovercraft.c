#pragma string name HOVERC
#include <stdio.h>
#include <math.h>

double calcAccel(double dist1, double dist2, double horizDist, double accelHover) {
    return 980 * sin(atan((dist2 - dist1)/horizDist)) + accelHover;
}

// double calcTime(double dist1, double dist2, double horizDist, double initVelocity, double accelHover) {
//     double accel = calcAccel(dist1, dist2, horizDist, accelHover);
//     double disc = sqrt(initVelocity * initVelocity + 4 * 0.5 * accel * horizDist);
//     return (-1 * initVelocity + disc)/accel;
// }

// double calcVelocity(double dist1, double dist2, double horizDist, double initVelocity, double accelHover) {
//     return sqrt(initVelocity * initVelocity + 2 * calcAccel(dist1, dist2, horizDist, accelHover) * horizDist);
// }

double calcTime(double dist1, double dist2, double horizDist, double initVelocity, double accelHover) {
    double accel = calcAccel(dist1, dist2, horizDist, accelHover);
    
    // 1. Handle near-zero acceleration (prevents division by zero)
    if (fabs(accel) < 1e-7) {
        return horizDist / (initVelocity + 1e-9); 
    }

    double disc = initVelocity * initVelocity + 2 * accel * horizDist;

    // 2. Handle "Impossible" Physics (prevents NaN)
    // If the object can't reach the distance, we return a 'penalty' value.
    // This tells the solver "Too slow! Increase acceleration!"
    if (disc < 0) {
        return 100.0 + fabs(disc); 
    }

    return (-initVelocity + sqrt(disc)) / accel;
}

double calcVelocity(double dist1, double dist2, double horizDist, double initVelocity, double accelHover) {
    double accel = calcAccel(dist1, dist2, horizDist, accelHover);
    double disc = initVelocity * initVelocity + 2 * accel * horizDist;

    if (disc < 0) return 0.0; // Object stopped
    return sqrt(disc);
}


double calcFunny(double distList[], double accelHover, double targetTime) {
    double t0 = calcTime(distList[0], distList[1], 40, 0, accelHover);
    double v0 = calcVelocity(distList[0], distList[1], 40, 0, accelHover);

    double t1 = calcTime(distList[1], distList[2], 40, v0, accelHover);
    double v1 = calcVelocity(distList[1], distList[2], 40, v0, accelHover);

    double t2 = calcTime(distList[2], distList[3], 40, v1, accelHover);
    double v2 = calcVelocity(distList[2], distList[3], 40, v1, accelHover);

    double t3 = calcTime(distList[3], distList[4], 40, v2, accelHover);
    double v3 = calcVelocity(distList[3], distList[4], 40, v2, accelHover);

    double t4 = calcTime(distList[4], distList[5], 20, v3, accelHover);
    double v4 = calcVelocity(distList[4], distList[5], 20, v3, accelHover);

    return t0 + t1 + t2 + t3 + t4 -targetTime;

}

int main() {
    double distList[6];
    double targetTime;
    printf("\nENTER TARGET TIME: "); // The prompt
    scanf("%lf", &targetTime);       // The input
    printf("\nYOU ENTERED: %lf", targetTime);
    for (int i = 0; i < 6; i++) {
        printf("\nENTER MEASUREMENT: "); // The prompt
        scanf("%lf", &distList[i]);       // The input
        printf("\nYOU ENTERED: %f", distList[i]);
    }
    // double x0 = 0.0;
    // double x1 = 10.0;
    // double x2 = 0.01;
    // double tol = 0.01;
    // int maxIter = 1000;
    double low = -2000.0, high = 2000.0, mid;

    for (int i = 0; i < 30; i++) { // 30 is plenty for high precision
        mid = (low + high) / 2.0;
        if (calcFunny(distList, mid, targetTime) > 0) {
            low = mid;  // or high = mid, depending on the slope
        } else {
            high = mid;
        }
        
        if (fabs(high - low) < 0.001) break; 
    }
    printf("\nResult: %f", mid);
    return 0.0;
}