/**
 * @file encoder.c
 * @brief Implémentation des encodeurs pour Pololu 3pi+ 2040
 * 
 * Cette implémentation est une SIMULATION simple basée sur les spécifications
 * du fichier MotorsWithFeedback.lf. Pour une implémentation matérielle réelle,
 * il faudrait connaître les broches GPIO utilisées par les encodeurs.
 * 
 * IMPORTANT: Cette version approxime le nombre de counts basé sur le temps
 * et la vitesse des moteurs. Pour une précision réelle, il faudrait lire
 * les vrais encodeurs via GPIO/PIO.
 */

#include "encoder.h"
#include <pico/stdlib.h>
#include <stdio.h>
#include <motors.h>

// Structure pour stocker l'état de chaque encodeur
typedef struct {
    int32_t counts;              // Nombre d'impulsions accumulées
    int32_t prev_counts;         // Counts à la dernière mise à jour
    uint64_t last_update_time;   // Temps de la dernière mise à jour (us)
    float estimated_speed;       // Vitesse estimée en m/s
} encoder_state_t;

// États des encodeurs
static encoder_state_t left_encoder = {0};
static encoder_state_t right_encoder = {0};
static bool encoders_initialized = false;

// Variables pour l'estimation (si pas d'accès matériel)
static int32_t last_left_power = 0;
static int32_t last_right_power = 0;
static uint64_t last_estimation_time = 0;

void encoders_init(void) {
    left_encoder.counts = 0;
    left_encoder.prev_counts = 0;
    left_encoder.last_update_time = time_us_64();
    left_encoder.estimated_speed = 0.0f;
    
    right_encoder.counts = 0;
    right_encoder.prev_counts = 0;
    right_encoder.last_update_time = time_us_64();
    right_encoder.estimated_speed = 0.0f;
    
    last_estimation_time = time_us_64();
    encoders_initialized = true;
    
    printf("Encoders initialized (simulation mode)\n");
    printf("WHEEL_DIAMETER: %.3f m\n", WHEEL_DIAMETER_M);
    printf("COUNTS_PER_REV: %d\n", COUNTS_PER_REV);
    printf("TICKS_PER_METER: %.6f\n", TICKS_PER_METER);
    printf("COUNTS_PER_CM: %.2f\n", COUNTS_PER_CM);
}

void encoders_reset(encoder_side_t side) {
    if (side == ENCODER_LEFT) {
        left_encoder.counts = 0;
        left_encoder.prev_counts = 0;
        left_encoder.estimated_speed = 0.0f;
        left_encoder.last_update_time = time_us_64();
        printf("Left encoder reset\n");
    } else {
        right_encoder.counts = 0;
        right_encoder.prev_counts = 0;
        right_encoder.estimated_speed = 0.0f;
        right_encoder.last_update_time = time_us_64();
        printf("Right encoder reset\n");
    }
}

void encoders_reset_all(void) {
    encoders_reset(ENCODER_LEFT);
    encoders_reset(ENCODER_RIGHT);
    last_estimation_time = time_us_64();
    printf("All encoders reset\n");
}

int32_t encoders_get_counts(encoder_side_t side) {
    if (!encoders_initialized) {
        return 0;
    }
    
    return (side == ENCODER_LEFT) ? left_encoder.counts : right_encoder.counts;
}

float encoders_get_distance_cm(encoder_side_t side) {
    int32_t counts = encoders_get_counts(side);
    // Distance (cm) = counts / COUNTS_PER_CM
    return (float)counts / COUNTS_PER_CM;
}

float encoders_get_distance_m(encoder_side_t side) {
    int32_t counts = encoders_get_counts(side);
    // Distance (m) = counts * TICKS_PER_METER
    return (float)counts * TICKS_PER_METER;
}

float encoders_get_speed_cm_per_sec(encoder_side_t side) {
    return encoders_get_speed_m_per_sec(side) * 100.0f;
}

float encoders_get_speed_m_per_sec(encoder_side_t side) {
    if (!encoders_initialized) {
        return 0.0f;
    }
    
    return (side == ENCODER_LEFT) ? left_encoder.estimated_speed : right_encoder.estimated_speed;
}

/**
 * @brief Estime le nombre de counts basé sur la vitesse du moteur
 * Cette fonction est une APPROXIMATION car nous n'avons pas accès aux vrais encodeurs
 * 
 * Approximation: À vitesse maximale (6000), le robot se déplace à ~0.5 m/s
 */
static void estimate_counts_from_motor_speed(int32_t left_power, int32_t right_power) {
    uint64_t current_time = time_us_64();
    float delta_time_sec = (current_time - last_estimation_time) / 1000000.0f;
    
    if (delta_time_sec <= 0) {
        return;
    }
    
    // Estimation grossière: vitesse max ~0.5 m/s à power 6000
    const float MAX_SPEED_M_PER_SEC = 0.5f;
    const int32_t MAX_POWER = 6000;
    
    // Calculer la vitesse estimée (m/s)
    left_encoder.estimated_speed = (left_power / (float)MAX_POWER) * MAX_SPEED_M_PER_SEC;
    right_encoder.estimated_speed = (right_power / (float)MAX_POWER) * MAX_SPEED_M_PER_SEC;
    
    // Calculer la distance parcourue pendant delta_time
    float left_distance_m = left_encoder.estimated_speed * delta_time_sec;
    float right_distance_m = right_encoder.estimated_speed * delta_time_sec;
    
    // Convertir en counts
    int32_t left_counts_delta = (int32_t)(left_distance_m / TICKS_PER_METER);
    int32_t right_counts_delta = (int32_t)(right_distance_m / TICKS_PER_METER);
    
    // Accumuler les counts
    left_encoder.counts += left_counts_delta;
    right_encoder.counts += right_counts_delta;
    
    last_estimation_time = current_time;
}

void encoders_update(void) {
    if (!encoders_initialized) {
        return;
    }
    
    uint64_t current_time = time_us_64();
    
    // IMPORTANT: Cette estimation est approximative
    // Pour une implémentation réelle, il faudrait lire les GPIO des encodeurs
    // Pour l'instant, on estime basé sur la commande moteur
    
    // NOTE: Vous devriez appeler cette fonction avec les vraies puissances moteur
    // ou mieux encore, implémenter la lecture GPIO des encodeurs
    
    left_encoder.last_update_time = current_time;
    right_encoder.last_update_time = current_time;
    
    // Mise à jour de prev_counts pour calcul de vitesse
    left_encoder.prev_counts = left_encoder.counts;
    right_encoder.prev_counts = right_encoder.counts;
}

/**
 * @brief Met à jour les encodeurs avec les puissances moteur actuelles
 * Cette fonction permet d'estimer les counts basés sur les commandes moteur
 * @param left_power Puissance moteur gauche (-6000 à 6000)
 * @param right_power Puissance moteur droit (-6000 à 6000)
 */
void encoders_update_with_motor_power(int32_t left_power, int32_t right_power) {
    if (!encoders_initialized) {
        return;
    }
    
    estimate_counts_from_motor_speed(left_power, right_power);
    last_left_power = left_power;
    last_right_power = right_power;
}

bool encoders_check_distance_reached(float target_cm) {
    float avg_distance = encoders_get_average_distance_cm();
    return fabs(avg_distance) >= fabs(target_cm);
}

float encoders_get_average_distance_cm(void) {
    float left_dist = encoders_get_distance_cm(ENCODER_LEFT);
    float right_dist = encoders_get_distance_cm(ENCODER_RIGHT);
    return (left_dist + right_dist) / 2.0f;
}

/**
 * @brief Affiche l'état actuel des encodeurs (debug)
 */
void encoders_print_state(void) {
    if (!encoders_initialized) {
        printf("Encoders not initialized\n");
        return;
    }
    
    printf("=== Encoder State ===\n");
    printf("Left:  counts=%ld, dist=%.2f cm, speed=%.2f cm/s\n",
           left_encoder.counts,
           encoders_get_distance_cm(ENCODER_LEFT),
           encoders_get_speed_cm_per_sec(ENCODER_LEFT));
    printf("Right: counts=%ld, dist=%.2f cm, speed=%.2f cm/s\n",
           right_encoder.counts,
           encoders_get_distance_cm(ENCODER_RIGHT),
           encoders_get_speed_cm_per_sec(ENCODER_RIGHT));
    printf("Average distance: %.2f cm\n", encoders_get_average_distance_cm());
    printf("====================\n");
}
