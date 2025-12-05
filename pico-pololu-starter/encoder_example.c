/**
 * @file encoder_example.c
 * @brief Exemple d'utilisation des encodeurs avec le robot Pololu 3pi+ 2040
 * 
 * Ce fichier montre comment utiliser les fonctions d'encodeur pour:
 * - Avancer une distance précise
 * - Tourner d'un angle approximatif
 * - Suivre une ligne avec feedback des encodeurs
 */

#include <pico/stdlib.h>
#include <pololu_3pi_2040_robot.h>
#include <ir_sensors.h>
#include <motors.h>
#include <display.h>
#include <stdio.h>
#include "encoder.h"

// Variables globales pour le contrôle moteur
static int32_t current_left_power = 0;
static int32_t current_right_power = 0;

/**
 * @brief Avance le robot d'une distance précise en utilisant les encodeurs
 * @param distance_cm Distance à parcourir en cm
 * @param speed Vitesse des moteurs (typiquement 1000-3000)
 */
void advance_distance_with_encoders(float distance_cm, int32_t speed) {
    char buffer[32];
    
    // Réinitialiser les encodeurs
    encoders_reset_all();
    
    display_robot_state("AVANCE");
    printf("Advancing %.2f cm with encoders...\n", distance_cm);
    
    while (1) {
        // Mettre à jour les encodeurs avec les puissances moteur actuelles
        encoders_update_with_motor_power(current_left_power, current_right_power);
        
        // Obtenir la distance moyenne parcourue
        float current_distance = encoders_get_average_distance_cm();
        
        // Afficher la progression
        snprintf(buffer, sizeof(buffer), "%.1f/%.1fcm", current_distance, distance_cm);
        display_fill(0);
        display_text(buffer, 10, 28, COLOR_WHITE);
        display_show();
        
        // Vérifier si la distance est atteinte
        if (encoders_check_distance_reached(distance_cm)) {
            motors_set_speeds(0, 0);
            current_left_power = 0;
            current_right_power = 0;
            printf("Distance reached: %.2f cm\n", current_distance);
            display_robot_state("ARRIVE!");
            break;
        }
        
        // Avancer
        motors_set_speeds(speed, -speed);
        current_left_power = speed;
        current_right_power = speed;
        
        sleep_ms(50);  // Mise à jour tous les 50ms
    }
    
    sleep_ms(500);
}

/**
 * @brief Tourne le robot d'un angle approximatif en utilisant les encodeurs
 * @param angle_degrees Angle en degrés (positif = droite, négatif = gauche)
 * @param speed Vitesse de rotation
 */
void turn_angle_with_encoders(float angle_degrees, int32_t speed) {
    // Distance entre les roues (entraxe) en cm
    const float WHEEL_BASE_CM = 8.5f;
    
    // Distance que chaque roue doit parcourir pour tourner de angle_degrees
    // Arc = (angle / 360) * 2 * PI * rayon
    // rayon = WHEEL_BASE_CM / 2
    float arc_length_cm = (fabs(angle_degrees) / 360.0f) * M_PI * WHEEL_BASE_CM;
    
    // Réinitialiser les encodeurs
    encoders_reset_all();
    
    if (angle_degrees > 0) {
        display_robot_state("TOURNE D");
        printf("Turning right %.1f degrees (arc: %.2f cm)\n", angle_degrees, arc_length_cm);
    } else {
        display_robot_state("TOURNE G");
        printf("Turning left %.1f degrees (arc: %.2f cm)\n", -angle_degrees, arc_length_cm);
    }
    
    while (1) {
        // Mettre à jour les encodeurs
        encoders_update_with_motor_power(current_left_power, current_right_power);
        
        // Obtenir la distance moyenne des deux roues
        float current_distance = encoders_get_average_distance_cm();
        
        // Afficher la progression
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "%.1f/%.1f", current_distance, arc_length_cm);
        display_fill(0);
        display_text(buffer, 20, 28, COLOR_WHITE);
        display_show();
        
        // Vérifier si l'angle est atteint
        if (fabs(current_distance) >= arc_length_cm) {
            motors_set_speeds(0, 0);
            current_left_power = 0;
            current_right_power = 0;
            printf("Turn complete! Distance: %.2f cm\n", current_distance);
            break;
        }
        
        // Tourner (une roue en avant, une en arrière)
        if (angle_degrees > 0) {
            // Tourner à droite
            motors_set_speeds(speed, speed);
            current_left_power = speed;
            current_right_power = speed;
        } else {
            // Tourner à gauche
            motors_set_speeds(-speed, -speed);
            current_left_power = -speed;
            current_right_power = -speed;
        }
        
        sleep_ms(50);
    }
    
    sleep_ms(500);
}

/**
 * @brief Tourne de 90 degrés à gauche
 */
void turn_90_left_with_encoders(void) {
    turn_angle_with_encoders(-90.0f, 1500);
}

/**
 * @brief Tourne de 90 degrés à droite
 */
void turn_90_right_with_encoders(void) {
    turn_angle_with_encoders(90.0f, 1500);
}

/**
 * @brief Tourne de 180 degrés (demi-tour)
 */
void turn_180_with_encoders(void) {
    turn_angle_with_encoders(180.0f, 1500);
}

/**
 * @brief Exemple d'utilisation: parcours carré
 */
void drive_square(float side_length_cm) {
    display_robot_state("CARRE");
    sleep_ms(1000);
    
    for (int i = 0; i < 4; i++) {
        // Avancer
        advance_distance_with_encoders(side_length_cm, 1500);
        sleep_ms(500);
        
        // Tourner de 90° à droite
        turn_90_right_with_encoders();
        sleep_ms(500);
    }
    
    display_robot_state("TERMINE!");
}

/**
 * @brief Main avec exemples d'utilisation des encodeurs
 */
int main_encoder_example(void) {
    // Initialisation
    stdio_init_all();
    display_init();
    display_fill(0);
    motors_init();
    encoders_init();  // ← Important!
    
    display_robot_state("PRET");
    sleep_ms(2000);
    
    // Exemple 1: Avancer de 20 cm
    advance_distance_with_encoders(20.0f, 1500);
    sleep_ms(1000);
    
    // Exemple 2: Tourner de 90° à droite
    turn_90_right_with_encoders();
    sleep_ms(1000);
    
    // Exemple 3: Avancer de 15 cm
    advance_distance_with_encoders(15.0f, 1500);
    sleep_ms(1000);
    
    // Exemple 4: Tourner de 90° à gauche
    turn_90_left_with_encoders();
    sleep_ms(1000);
    
    // Exemple 5: Faire un carré de 20 cm de côté
    // drive_square(20.0f);
    
    display_robot_state("FIN");
    
    while (1) {
        tight_loop_contents();
    }
    
    return 0;
}
