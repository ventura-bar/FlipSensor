#include <iostream>
#include <thread>
#include <chrono>
#include <bitset>

struct Acceleration {
    float x, y, z;
};

struct Projection {
    float x, y;
};

// Offsets from the center of mass to the car boundaries
static float frontOffset;
static float rearOffset;
static float leftOffset;
static float rightOffset;

// Simulated function to get accelerometer data
Acceleration getAcceleration() {
    return {0.0, 20.0, 9.8}; // assuming stationary on a flat surface
}

// Function to calculate projections based on acceleration
Projection getProjectionsByAcceleration(Acceleration a) {
    float projectionX = a.x; // Simplified projection calculation
    float projectionY = a.y;

    std::cout << "Projection X: " << projectionX << ", Projection Y: " << projectionY << "\n";
    return {projectionX, projectionY};
}

// Arduino-like setup function
void setup() {
    std::cout << "Setup running: Serial started\n";

    // Center of mass at (0,0)
    static const float frontOffset = 10;
    static const float rearOffset = 10;
    static const float leftOffset = 10;
    static const float rightOffset = 10;
}

// Arduino-like loop function
void loop() {
    Acceleration acc = getAcceleration(); // read accelerometer data
    Projection proj = getProjectionsByAcceleration(acc); // calculate projections on X and Y axes

    // check if projections exceed car boundaries
    if (proj.y > frontOffset || proj.y < -rearOffset ||
        proj.x > rightOffset || proj.x < -leftOffset) {
        std::cout << "Warning: Jeep will flip!\n";
    } else {
        std::cout << "We are good.\n";
    }
}

int main() {
    setup(); // call setup once

    while (true) { // infinite loop like Arduino
        loop();
        // break; // Uncomment to run only once
        std::this_thread::sleep_for(std::chrono::milliseconds(1000)); // optional delay
    }

    return 0;
}
