#include <pico/stdlib.h>
#include <pololu_3pi_2040_robot.h>
#include <ir_sensors.h>
#include <motors.h>
#include <display.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "encoder.h"
#include <rgb_leds.h>
#include <imu.h> 
#include <math.h>

// Macro millis() comme Arduino IDE
#define millis() (time_us_32() / 1000)


// IMU variables
float ax, ay, az;
float tilt_angle;
#define BALANCE_TIME_MS 5000  // Temps d'équilibrage en millisecondes   
#define TILT_UP_THRESHOLD 10.0f   // angle en degrés pour détecter la pente


// ========== FUNCTION PROTOTYPES ==========
void display_robot_state(const char* state);
int get_line_position(void);
int get_line_sensors_sum(void);
void display_sensor_values(void);
void calibrate_sensors(void);
void advance_until_middle_white(void);
void turn_left_until_sensors_black(void);
void turn_right_until_sensors_black(void);
void stop_motors_delay(int delay_time);
void PID(void);
void forwardPID(void);
void stop_motors(void);
void celebration(void);
void autonomous_behaviors(void);

// ========== JRIDI.C AUTOPILOT DEFINITIONS ==========
#define COUNTS_PER_REV 360.0
#define WHEEL_DIAMETER_CM 3.2
#define WHEEL_BASE_CM 9.6

// Motor limits for autopilot (adjusted to match robot's actual speed range)
const int MAX_MOTOR = 3000;  // Maximum speed value for your motors
const int MIN_MOTOR = -3000; // Minimum speed value for your motors

// Control parameters for autopilot
const int SAMPLE_MS = 20;
const uint32_t MOVE_TIMEOUT_MS = 30000;

// PID controller structure for autopilot
typedef struct {
    double Kp, Ki, Kd;
    double integ;
    double prev_err;
    double prev_deriv;
    double deriv_alpha;
    double out_min, out_max;
} PID_t;

// ========== MAIN.C LINE FOLLOWING DEFINITIONS ==========
float get_tilt_angle(void);
void balance_on_ramp(void);


// Helper macros for min/max
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))

int position;
int sensor_sum;

//PID variables for line following
int32_t right_speed, left_speed; 
float kp = 1.6, kd = 0.05, ki = 0.0, P, D, I = 0;
float PIDvalue, lasterror = 0, error = 0;
int32_t left_base = 2010, right_base = 2010;

// Mode flag: false = line following, true = autopilot
bool autopilot_mode = false;

// ========== AUTOPILOT FUNCTIONS FROM JRIDI.C ==========

/**
 * Initialize PID controller parameters
 */
void pid_init(PID_t *pid, double Kp, double Ki, double Kd, double out_min, double out_max, double alpha) {
    pid->Kp = Kp; pid->Ki = Ki; pid->Kd = Kd;
    pid->integ = 0.0; pid->prev_err = 0.0; pid->prev_deriv = 0.0;
    pid->deriv_alpha = alpha;
    pid->out_min = out_min; pid->out_max = out_max;
}

/**
 * Update PID controller and compute correction output
 */
double pid_update(PID_t *pid, double err, double dt) {
    if (dt <= 0) return 0.0;
    
    // Proportional term
    double P_auto = pid->Kp * err;
    
    // Integral term
    pid->integ += err * dt;
    double I_auto = pid->Ki * pid->integ;
    
    // Derivative term (with filtering)
    double deriv = (err - pid->prev_err) / dt;
    double deriv_f = pid->deriv_alpha * pid->prev_deriv + (1.0 - pid->deriv_alpha) * deriv;
    double D_auto = pid->Kd * deriv_f;
    pid->prev_deriv = deriv_f;
    pid->prev_err = err;

    double out = P_auto + I_auto + D_auto;

    // Anti-windup protection
    if (out > pid->out_max) {
        pid->integ -= err * dt;
        out = pid->out_max;
    } else if (out < pid->out_min) {
        pid->integ -= err * dt;
        out = pid->out_min;
    }
    return out;
}

/**
 * Clamp integer value between limits
 */
int clamp_int(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

/**
 * Converts distance in centimeters to encoder counts
 */
double distance_to_counts(double cm) {
    double circumference = 3.1416 * WHEEL_DIAMETER_CM;
    double dist_per_count = (circumference / COUNTS_PER_REV);
    return cm / dist_per_count;
}

/**
 * Resets both encoder counters to zero
 */
void reset_encoders() {
    encoders_reset_all();
}

/**
 * Move straight with PID-based differential correction
 */
void move_straight(double cm, int base_speed) {
    // Initialize PID for straight-line correction
    PID_t pid;
    pid_init(&pid, 0.18, 0.0005, 0.002, -(double)MAX_MOTOR, (double)MAX_MOTOR, 0.7);

    reset_encoders();
    double target_counts = distance_to_counts(cm);
    uint32_t start_time = to_ms_since_boot(get_absolute_time());

    printf("Moving straight: %.1f cm at speed %d\n", cm, base_speed);

    while (1) {
        // Read current encoder positions
        int left_count = encoders_get_counts(ENCODER_LEFT);
        int right_count = encoders_get_counts(ENCODER_RIGHT);
        double average_count = (abs(left_count) + abs(right_count)) / 2.0;
        
        // Calculate error between wheels
        int error_counts = left_count - right_count;

        // Compute PID correction
        double dt = (double)SAMPLE_MS / 1000.0;
        double correction = pid_update(&pid, (double)error_counts, dt);

        // Apply correction to motor speeds
        int left_speed_auto = clamp_int((int)round((double)base_speed - correction), MIN_MOTOR, MAX_MOTOR);
        int right_speed_auto = clamp_int((int)round((double)base_speed + correction), MIN_MOTOR, MAX_MOTOR);

        // IMPORTANT: Right motor is inverted - negate right_speed
        motors_set_speeds(left_speed_auto, -right_speed_auto);

        // Display real-time progress
        printf("L:%d R:%d Avg:%.0f Err:%d Corr:%.2f\r", 
               left_count, right_count, average_count, error_counts, correction);

        // Check for completion
        if (average_count >= (target_counts * 0.95)) {
            if (average_count >= target_counts) {
                break;
            } else {
                // Slow down for precision in final approach
                motors_set_speeds(left_speed_auto/2, -(right_speed_auto/2));
            }
        }

        // Safety timeout
        if (to_ms_since_boot(get_absolute_time()) - start_time > MOVE_TIMEOUT_MS) {
            printf("\nTimeout reached - stopping\n");
            break;
        }

        sleep_ms(SAMPLE_MS);
    }

    motors_set_speeds(0, 0);
    printf("\nStraight movement completed\n");
}

/**
 * Execute 90-degree left turn with wheel synchronization
 */
void turn_left_90(int base_speed) {
    // Initialize PID for turn synchronization
    PID_t pid;
    pid_init(&pid, 0.20, 0.0003, 0.002, -(double)MAX_MOTOR, (double)MAX_MOTOR, 0.7);

    reset_encoders();

    // Calculate arc length for 90° in-place turn
    double turn_arc_cm = (3.1416 * WHEEL_BASE_CM) / 4.0;
    double target_counts = distance_to_counts(turn_arc_cm);

    uint32_t start_time = to_ms_since_boot(get_absolute_time());
    printf("Turning left 90 degrees\n");

    while (1) {
        // Read encoder positions
        int left_count = encoders_get_counts(ENCODER_LEFT);
        int right_count = encoders_get_counts(ENCODER_RIGHT);

        // Calculate progress for each wheel (absolute values)
        double left_progress = fabs((double)left_count);
        double right_progress = fabs((double)right_count);

        // Calculate progress error between wheels
        double error = left_progress - right_progress;

        // Compute PID correction
        double dt = (double)SAMPLE_MS / 1000.0;
        double correction = pid_update(&pid, error, dt);

        // Apply correction to turn speeds (left backward, right forward)
        int left_speed_turn = clamp_int((int)round(-(double)base_speed - correction), MIN_MOTOR, MAX_MOTOR);
        int right_speed_turn = clamp_int((int)round((double)base_speed + correction), MIN_MOTOR, MAX_MOTOR);

        // IMPORTANT: Right motor is inverted - negate right_speed
        motors_set_speeds(left_speed_turn, -right_speed_turn);

        printf("Turn L:%d R:%d Progress:%.0f/%.0f Err:%.0f\r",
               left_count, right_count, left_progress, right_progress, error);

        // Check for completion when both wheels reach 90% of target
        if (left_progress >= (target_counts * 0.90) && right_progress >= (target_counts * 0.90)) {
            break;
        }

        // Safety timeout
        if (to_ms_since_boot(get_absolute_time()) - start_time > MOVE_TIMEOUT_MS) {
            printf("\nTimeout reached - stopping turn\n");
            break;
        }

        sleep_ms(SAMPLE_MS);
    }

    // Stop motors after main turn
    motors_set_speeds(0, 0);
    sleep_ms(80);

    // Final micro-adjustment for precision
    int final_left = encoders_get_counts(ENCODER_LEFT);
    int final_right = encoders_get_counts(ENCODER_RIGHT);
    double left_final = fabs((double)final_left);
    double right_final = fabs((double)final_right);
    double imbalance = left_final - right_final;

    if (fabs(imbalance) > 8.0) {
        printf("\nMaking precision adjustment (error: %.1f counts)\n", imbalance);
        if (imbalance > 0) {
            // Left traveled more - gently correct right
            // IMPORTANT: Right motor is inverted
            motors_set_speeds(-(MAX_MOTOR/3), -(MAX_MOTOR/2));
        } else {
            // Right traveled more - gently correct left
            // IMPORTANT: Right motor is inverted
            motors_set_speeds(-(MAX_MOTOR/2), -(MAX_MOTOR/3));
        }
        sleep_ms(80);
        motors_set_speeds(0, 0);
    }

    printf("\nTurn completed\n");
}

/**
 * Complete autonomous behaviors sequence
 * This function contains the entire navigation routine:
 * 1. Move forward 60cm
 * 2. Turn left 90°
 * 3. Move forward 90cm
 */
void autonomous_behaviors() {
    printf("=== Starting Autonomous Behaviors ===\n");
    display_robot_state("AUTOPILOT");
    sleep_ms(1000);

    // Step 1: Move forward 60cm at 60% max speed
    printf("\n--- Step 1: Forward 60cm ---\n");
    move_straight(60.0, (int)(MAX_MOTOR * 0.6));
    sleep_ms(500);

    // Step 2: Turn 90 degrees left at 55% max speed
    printf("\n--- Step 2: 90° Left Turn ---\n");
    turn_left_90((int)(MAX_MOTOR * 0.55));
    sleep_ms(200);

    // Step 3: Move forward 90cm at 60% max speed
    printf("\n--- Step 3: Forward 90cm ---\n");
    move_straight(90.0, (int)(MAX_MOTOR * 0.6));

    // Final stop
    motors_set_speeds(0, 0);
    printf("\n=== Autonomous Behaviors Complete ===\n");
    display_robot_state("COMPLETE");
}

/**
 * Celebration routine after completing autopilot
 * - Spins the robot
 * - Flashes RGB LEDs in different colors
 * - Shows celebration message on display
 */
void celebration() {
    printf("\n=== CELEBRATION! ===\n");
    display_robot_state("BRAVO!");
    
    // Initialize RGB LEDs
    rgb_leds_init();
    
    // Create color array for 6 LEDs
    rgb_color colors[6];
    
    // Celebration spin and LED show (3 cycles)
    for (int cycle = 0; cycle < 3; cycle++) {
        // Cycle 1: Red LEDs + Spin right
        for (int i = 0; i < 6; i++) {
            colors[i].red = 255;
            colors[i].green = 0;
            colors[i].blue = 0;
        }
        rgb_leds_write(colors, 6, 15);
        motors_set_speeds(1500, 1500);  // Spin right
        sleep_ms(300);
        
        // Cycle 2: Green LEDs + Spin left
        for (int i = 0; i < 6; i++) {
            colors[i].red = 0;
            colors[i].green = 255;
            colors[i].blue = 0;
        }
        rgb_leds_write(colors, 6, 15);
        motors_set_speeds(-1500, -1500);  // Spin left
        sleep_ms(300);
        
        // Cycle 3: Blue LEDs + Spin right
        for (int i = 0; i < 6; i++) {
            colors[i].red = 0;
            colors[i].green = 0;
            colors[i].blue = 255;
        }
        rgb_leds_write(colors, 6, 15);
        motors_set_speeds(1500, 1500);  // Spin right
        sleep_ms(300);
        
        // Cycle 4: Yellow LEDs + Spin left
        for (int i = 0; i < 6; i++) {
            colors[i].red = 255;
            colors[i].green = 255;
            colors[i].blue = 0;
        }
        rgb_leds_write(colors, 6, 15);
        motors_set_speeds(-1500, -1500);  // Spin left
        sleep_ms(300);
    }
    
    // Stop motors
    motors_set_speeds(0, 0);
    
    // Rainbow effect on LEDs (stationary)
    for (int repeat = 0; repeat < 5; repeat++) {
        // Red
        for (int i = 0; i < 6; i++) {
            colors[i].red = 255; colors[i].green = 0; colors[i].blue = 0;
        }
        rgb_leds_write(colors, 6, 20);
        sleep_ms(100);
        
        // Green
        for (int i = 0; i < 6; i++) {
            colors[i].red = 0; colors[i].green = 255; colors[i].blue = 0;
        }
        rgb_leds_write(colors, 6, 20);
        sleep_ms(100);
        
        // Blue
        for (int i = 0; i < 6; i++) {
            colors[i].red = 0; colors[i].green = 0; colors[i].blue = 255;
        }
        rgb_leds_write(colors, 6, 20);
        sleep_ms(100);
    }
    
    // Turn off LEDs
    rgb_leds_off();
    
    // Final display message
    display_robot_state("FIN!");
    
    printf("=== Celebration Complete! ===\n");
    
    // Stop everything
    motors_set_speeds(0, 0);
}

// ========== LINE FOLLOWING FUNCTIONS FROM MAIN.C ==========

void PID(void) {
    position = get_line_position();
 
    error = position - 2000; //based on the sensors count
    // Calculate P, D, I terms
    P = error;
    D = error - lasterror;
    I += error;  // Accumulate integral

    PIDvalue = (kp * P) + (kd * D) + (ki * I);
    lasterror = error;
    right_speed = right_base - (int)PIDvalue;  // Changed from + to -
    left_speed = left_base + (int)PIDvalue;    // Changed from - to +
    
    // Clamp motor speeds to valid range (-6000 to 6000)
    if (left_speed > 6000) left_speed = 6000;
    if (left_speed < -6000) left_speed = -6000;
    if (right_speed > 6000) right_speed = 6000;
    if (right_speed < -6000) right_speed = -6000;
}
  
void forwardPID(void) {
    // Set motors based on PID calculation
    motors_set_speeds(left_speed, -right_speed);
}

void stop_motors(void) {
    motors_set_speeds(0, 0);
}

void calibrate_sensors(void) {
    motors_set_speeds(1500, 1500);
    for (int i = 0; i < 100; i++) {
        line_sensors_calibrate();
        sleep_ms(10);
    }
    
    stop_motors();
    printf("Calibration complete!\n");
}

// Function to get line position from calibrated sensors
int get_line_position(void) {
    line_sensors_read_calibrated();
    
    int32_t sum = 0;
    int32_t weight_sum = 0;
    uint16_t sensor_values[5];
    // Copy sensor values for processing
    for (uint8_t i = 0; i < 5; i++) {
        sensor_values[i] = line_sensors_calibrated[i];
        sum += (int32_t)sensor_values[i] * i * 1000;
        weight_sum += sensor_values[i];
    }
    // Check if line is lost
    if (weight_sum == 0) {
        return 2000;  // Special value indicating line lost
    }
    return sum / weight_sum;
}

// Function to calculate sum of line sensors
int get_line_sensors_sum(void) {
    line_sensors_read();  // Read the sensors first
    int sum = 0;
    for (int i = 0; i < 5; i++) {
        sum += line_sensors[i];
    }
    return sum;
}

// Function to display sensor values on OLED
void display_sensor_values(void) {
    char buffer[32];
    
    // Clear display
    display_fill(0);
    
    // Display title
    display_text("Capteurs:", 0, 0, COLOR_WHITE);
    
    // Read and display calibrated sensor values
    line_sensors_read_calibrated();
    
    // Display each sensor value
    for (int i = 0; i < 5; i++) {
        snprintf(buffer, sizeof(buffer), "S%d:%4d", i, line_sensors_calibrated[i]);
        display_text(buffer, 0, 16 + i * 8, COLOR_WHITE);
    }
    
    // Display position
    snprintf(buffer, sizeof(buffer), "Pos:%4d", position);
    display_text(buffer, 64, 16, COLOR_WHITE);
    
    // Display error
    snprintf(buffer, sizeof(buffer), "Err:%4d", (int)error);
    display_text(buffer, 64, 24, COLOR_WHITE);
    
    // Display PID value
    snprintf(buffer, sizeof(buffer), "PID:%4d", (int)PIDvalue);
    display_text(buffer, 64, 32, COLOR_WHITE);
    
    // Update display
    display_show();
}

// Function to display robot state
void display_robot_state(const char* state) {
    display_fill(0);  // Clear screen
    
    // Display state in large font
    display_set_font(font_8x16);
    display_text(state, 16, 24, COLOR_WHITE);
    display_show();
    
    // Reset to default font
    display_set_font(font_8x8);
}

// Function to advance the robot until the middle sensor (sensor 2) detects white
// White = low calibrated value (close to 0)
void advance_until_middle_white(void) {
    display_robot_state("AVANCE");
    printf("Advancing until middle sensor is white...\n");
    
    // Threshold: values below this are considered white
    const uint16_t WHITE_THRESHOLD = 500;
    
    while (1) {
        line_sensors_read_calibrated();
        
        // Check if middle sensor (index 2) is white
        if (line_sensors_calibrated[2] < WHITE_THRESHOLD) {
            stop_motors();
            printf("Middle sensor is white! Stopping.\n");
            display_robot_state("BLANC!");
            break;
        }
        
        // Move forward slowly
        motors_set_speeds(1500, -1500);
        sleep_ms(10);
    }
}

// Function to turn left until sensors 0 and 1 detect black (noir)
// Black = high calibrated value (close to 1000)
void turn_left_until_sensors_black(void) {
    display_robot_state("TOURNE G");
    printf("Turning left until sensors 0 and 1 are black...\n");
    
    // Threshold: values above this are considered black
    const uint16_t BLACK_THRESHOLD = 700;
    
    while (1) {
        line_sensors_read_calibrated();
        
        // Check if both sensors 0 and 1 are black
        if (line_sensors_calibrated[2] > BLACK_THRESHOLD) {
            stop_motors();
            printf("Sensors 0 and 1 are black! Stopping.\n");
            display_robot_state("NOIR G!");
            break;
        }
        
        // Turn left (left wheel backward, right wheel forward)
        motors_set_speeds(-1500, -1500);
        sleep_ms(10);
    }
}

// Function to turn right until sensors 3 and 4 detect black (noir)
// Black = high calibrated value (close to 1000)
void turn_right_until_sensors_black(void) {
    display_robot_state("TOURNE D");
    printf("Turning right until sensors 3 and 4 are black...\n");
    
    // Threshold: values above this are considered black
    const uint16_t BLACK_THRESHOLD = 700;
    
    while (1) {
        line_sensors_read_calibrated();
        
        // Check if both sensors 3 and 4 are black
        if (line_sensors_calibrated[3] > BLACK_THRESHOLD && 
            line_sensors_calibrated[4] > BLACK_THRESHOLD) {
            stop_motors();
            printf("Sensors 3 and 4 are black! Stopping.\n");
            display_robot_state("NOIR D!");
            break;
        }
        
        // Turn right (right wheel backward, left wheel forward)
        motors_set_speeds(1500, 1500);
        sleep_ms(10);
    }
}

void stop_motors_delay(int delay_time) {
    motors_set_speeds(0, 0);
    sleep_ms(delay_time);
}

// ========== MAIN FUNCTION - INTEGRATES BOTH BEHAVIORS ==========
int main() {
    // Initialize stdio and robot
    stdio_init_all();
    
    // Initialize display
    display_init();
    display_fill(0);  // Clear screen (black background)
    
    // Initialize robot components
    motors_init();
    encoders_init();  // Initialize encoders for autopilot
    
    // Reset and calibrate sensors
    line_sensors_reset_calibration();
    
    // Show calibration state
    display_robot_state("CALIBRAGE");
    calibrate_sensors();
    
    // Show sensor values after calibration
    display_sensor_values();
    sleep_ms(3000);
    
    // Show line following state
    display_robot_state("SUIVEUR");
    
    // Variables pour les timers non-bloquants
    uint32_t last_display_update = 0;
    int32_t n = 0;
    
    // Main control loop
    while (1) {
        // If autopilot mode is triggered, switch to autonomous behaviors
        if (autopilot_mode) {
            autonomous_behaviors();
            celebration();  // Celebrate after completing autopilot!
            autopilot_mode = false; // Reset after completing autopilot
            
            // Stop completely after celebration
            motors_set_speeds(0, 0);
            printf("\n=== Robot stopped after celebration ===\n");
            while(1) {
                sleep_ms(1000);  // Infinite loop - robot is done
            }
        }
        
        // Timer pour mise à jour de l'affichage (toutes les 100ms)
        uint32_t current_time = millis();
        
        // Contrôle PID et moteurs
        PID();
        forwardPID();
        line_sensors_read_calibrated();
        
        int sensor_sum = get_line_sensors_sum();
        int s1 = line_sensors_calibrated[0];
        int s2 = line_sensors_calibrated[1];
        int s3 = line_sensors_calibrated[2];
        int s4 = line_sensors_calibrated[3];
        int s5 = line_sensors_calibrated[4];
        
        // Calculate sum of all calibrated sensors for white detection at n=6
        int calibrated_sum = s1 + s2 + s3 + s4 + s5;
        
        // ========== INTERSECTION 1 : n=0 → n=1 (Tourner GAUCHE) ==========
        if (n == 0 && s1 > 800 && current_time - last_display_update >= 500) {
            advance_until_middle_white();
            turn_left_until_sensors_black();
            last_display_update = current_time;
            n = 1;
            printf("n=1: Tourné à gauche\n");
        }
        
        // ========== INTERSECTION 2 : n=1 → n=2 (Avancer sans tourner) ==========
        else if (n == 1 && s5 > 800 && current_time - last_display_update >= 700) {
            advance_until_middle_white();
            turn_right_until_sensors_black();
            stop_motors_delay(100);
            last_display_update = current_time;
            n = 2;
            printf("n=2: Avancé sans tourner\n");
        }
        
        // ========== INTERSECTION 3 : n=2 → n=3 (Tourner DROITE) ==========
        else if (n == 2 && s1 + s2 > 1600 && current_time - last_display_update >= 3000) {
            advance_until_middle_white();
            turn_left_until_sensors_black();
            stop_motors_delay(100);
            last_display_update = current_time;
            n = 3;
            printf("n=3: Tourné à droite\n");
        }
        
        // ========== INTERSECTION 4 : n=3 → n=4 (Tourner GAUCHE) ==========
        else if (n == 3 && s1 + s2 > 1500 && current_time - last_display_update >= 500) {
            advance_until_middle_white();
            turn_left_until_sensors_black();
            stop_motors_delay(200);
            last_display_update = current_time;
            n = 4;
            printf("n=4: Tourné à gauche\n");
        }
        
        // ========== INTERSECTION 5 : n=4 → n=5 (Tourner GAUCHE) ==========
        else if (n == 4 && s1 + s2 > 1500 && current_time - last_display_update >= 2000) {
            advance_until_middle_white();
            turn_left_until_sensors_black();
            stop_motors_delay(200);
            last_display_update = current_time;
            n = 5;
            printf("n=5: Tourné à gauche\n");
        }
        
        // ========== INTERSECTION 6 : n=5 → n=6 (Tourner GAUCHE) ==========
        else if (n == 5 && s1 + s2 > 1500 && current_time - last_display_update >= 700) {
            advance_until_middle_white();
            turn_left_until_sensors_black();
            last_display_update = current_time;
            n = 6;
            printf("n=6: Tourné à gauche\n");
        }
        
        // ========== WHITE DETECTION AT n=6 - TRIGGER AUTOPILOT ==========
        // When at intersection 6 and sum of all sensors < 1000 (white detected)
        else if (n == 6 && calibrated_sum < 1000 && !autopilot_mode && current_time - last_display_update >= 500) {
            printf("\n*** n=6 + WHITE DETECTED (sum=%d) - SWITCHING TO AUTOPILOT MODE ***\n", calibrated_sum);
            autopilot_mode = true;
            last_display_update = current_time;
            continue; // Jump to autopilot mode in next iteration
        }
        
        // Small delay to prevent overwhelming the processor
        sleep_ms(10);
    }
    
    return 0;
}





// --------------------- Avance / Tourne --------------------- //
void advance_until_middle_white(void) {
    const uint16_t WHITE_THRESHOLD = 200;
    while (1) {
        line_sensors_read_calibrated();
        if (line_sensors_calibrated[2] < WHITE_THRESHOLD) {
            stop_motors();
            break;
        }
        motors_set_speeds(1500, -1500);
        sleep_ms(10);
    }
}

void turn_left_until_sensors_black(void) {
    const uint16_t BLACK_THRESHOLD = 700;
    while (1) {
        line_sensors_read_calibrated();
        if (line_sensors_calibrated[2] > BLACK_THRESHOLD) {
            stop_motors();
            break;
        }
        motors_set_speeds(-1500, -1500);
        sleep_ms(10);
    }
}

void turn_right_until_sensors_black(void) {
    const uint16_t BLACK_THRESHOLD = 700;
    while (1) {
        line_sensors_read_calibrated();
        if (line_sensors_calibrated[3] > BLACK_THRESHOLD && line_sensors_calibrated[4] > BLACK_THRESHOLD) {
            stop_motors();
            break;
        }
        motors_set_speeds(1500, 1500);
        sleep_ms(10);
    }
}

void stop_motors_delay(int delay_time) {
    motors_set_speeds(0, 0);
    sleep_ms(delay_time);
}

// --------------------- Balance --------------------- //
// Intégration gyroscope + PD pour équilibrage
float get_tilt_angle_gyro(float dt) {
    imu_read_gyroscope(&gx, &gy, &gz);
    tilt_angle += gx * dt;
    return tilt_angle;
}

void balance_on_ramp(void) {
    absolute_time_t start = get_absolute_time();
    printf("Équilibrage sous poids lourd...\n");

    while (absolute_time_diff_us(start, get_absolute_time()) < BALANCE_TIME_MS * 1000) {
        float dt = LOOP_DELAY_MS / 1000.0f;
        float angle = get_tilt_angle_gyro(dt);
        float derivative = (angle - prev_angle) / dt;

        // Contrôleur PD avec vitesse nominale
        float correction = KP * angle + KD * derivative;
        motors_set_speeds(BASE_SPEED - correction, -(BASE_SPEED + correction));

        prev_angle = angle;
        sleep_ms(LOOP_DELAY_MS);
    }

    stop_motors();
    printf("Équilibrage terminé.\n");
}