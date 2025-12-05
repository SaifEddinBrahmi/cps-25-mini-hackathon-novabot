/**
 * @file encoder.h
 * @brief Encodeur pour robot Pololu 3pi+ 2040
 * 
 * Basé sur les spécifications de MotorsWithFeedback.lf
 * - Diamètre de roue: 32mm (0.032m)
 * - Impulsions par tour: 360 CPR (Counts Per Revolution)
 */

#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>
#include <stdbool.h>
#include <math.h>

// Constantes des encodeurs (d'après MotorsWithFeedback.lf)
#define WHEEL_DIAMETER_M 0.032f        // Diamètre de roue en mètres (32mm)
#define WHEEL_DIAMETER_CM 3.2f         // Diamètre de roue en cm
#define COUNTS_PER_REV 360             // 360 impulsions par tour de roue (CPR)
#define WHEEL_CIRCUMFERENCE_M (WHEEL_DIAMETER_M * M_PI)
#define WHEEL_CIRCUMFERENCE_CM (WHEEL_DIAMETER_CM * M_PI)
#define TICKS_PER_METER ((WHEEL_DIAMETER_M * M_PI) / COUNTS_PER_REV)
#define COUNTS_PER_CM (COUNTS_PER_REV / WHEEL_CIRCUMFERENCE_CM)
#define COUNTS_PER_MM (COUNTS_PER_REV / (WHEEL_CIRCUMFERENCE_CM * 10.0f))

// Énumération pour identifier les moteurs
typedef enum {
    ENCODER_LEFT = 0,
    ENCODER_RIGHT = 1
} encoder_side_t;

/**
 * @brief Initialise les encodeurs
 * Cette fonction doit être appelée avant toute autre fonction d'encodeur
 */
void encoders_init(void);

/**
 * @brief Réinitialise le compteur d'un encodeur spécifique à zéro
 * @param side ENCODER_LEFT ou ENCODER_RIGHT
 */
void encoders_reset(encoder_side_t side);

/**
 * @brief Réinitialise les deux encodeurs à zéro
 */
void encoders_reset_all(void);

/**
 * @brief Obtient le nombre d'impulsions depuis la dernière réinitialisation
 * @param side ENCODER_LEFT ou ENCODER_RIGHT
 * @return Nombre d'impulsions (peut être négatif si le moteur tourne en arrière)
 */
int32_t encoders_get_counts(encoder_side_t side);

/**
 * @brief Calcule la distance parcourue en centimètres
 * @param side ENCODER_LEFT ou ENCODER_RIGHT
 * @return Distance en cm
 */
float encoders_get_distance_cm(encoder_side_t side);

/**
 * @brief Calcule la distance parcourue en mètres
 * @param side ENCODER_LEFT ou ENCODER_RIGHT
 * @return Distance en mètres
 */
float encoders_get_distance_m(encoder_side_t side);

/**
 * @brief Estime la vitesse actuelle en cm/s
 * @param side ENCODER_LEFT ou ENCODER_RIGHT
 * @return Vitesse en cm/s
 */
float encoders_get_speed_cm_per_sec(encoder_side_t side);

/**
 * @brief Estime la vitesse actuelle en m/s
 * @param side ENCODER_LEFT ou ENCODER_RIGHT
 * @return Vitesse en m/s
 */
float encoders_get_speed_m_per_sec(encoder_side_t side);

/**
 * @brief Met à jour l'état interne des encodeurs
 * Doit être appelé périodiquement (par exemple tous les 50ms)
 */
void encoders_update(void);

/**
 * @brief Vérifie si le robot a parcouru une certaine distance
 * @param target_cm Distance cible en cm
 * @return true si la distance moyenne des deux roues >= target_cm
 */
bool encoders_check_distance_reached(float target_cm);

/**
 * @brief Obtient la distance moyenne parcourue par les deux roues
 * @return Distance moyenne en cm
 */
float encoders_get_average_distance_cm(void);

#endif // ENCODER_H
