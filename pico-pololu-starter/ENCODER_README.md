# Encodeurs pour Pololu 3pi+ 2040

## 📋 Fichiers créés

- **`encoder.h`** - Header avec les déclarations de fonctions
- **`encoder.c`** - Implémentation des encodeurs
- **`encoder_example.c`** - Exemples d'utilisation

## 🔧 Spécifications (basées sur MotorsWithFeedback.lf)

- **Diamètre de roue**: 32 mm (0.032 m)
- **Impulsions par tour**: 360 CPR (Counts Per Revolution)
- **Circonférence de roue**: ~10.05 cm
- **Counts par cm**: ~35.8 counts/cm
- **Entraxe des roues**: ~8.5 cm

## 📝 Fonctions disponibles

### Initialisation
```c
void encoders_init(void);           // Initialiser les encodeurs
void encoders_reset_all(void);      // Réinitialiser à zéro
void encoders_reset(encoder_side_t side);  // Réinitialiser un côté
```

### Lecture
```c
int32_t encoders_get_counts(encoder_side_t side);        // Obtenir les counts
float encoders_get_distance_cm(encoder_side_t side);     // Distance en cm
float encoders_get_distance_m(encoder_side_t side);      // Distance en m
float encoders_get_speed_cm_per_sec(encoder_side_t side); // Vitesse en cm/s
float encoders_get_average_distance_cm(void);            // Distance moyenne
```

### Vérification
```c
bool encoders_check_distance_reached(float target_cm);  // Distance atteinte?
```

### Mise à jour
```c
void encoders_update(void);  // Mettre à jour l'état interne
void encoders_update_with_motor_power(int32_t left, int32_t right); // Avec puissance moteur
```

## 🚀 Utilisation dans main.c

### 1. Inclure le header
```c
#include "encoder.h"
```

### 2. Initialiser dans main()
```c
int main() {
    stdio_init_all();
    display_init();
    motors_init();
    encoders_init();  // ← Ajouter ceci
    
    // ... votre code ...
}
```

### 3. Exemple: Avancer 20 cm
```c
void advance_20cm(void) {
    encoders_reset_all();
    
    while (!encoders_check_distance_reached(20.0f)) {
        // Mettre à jour avec la puissance moteur actuelle
        encoders_update_with_motor_power(1500, 1500);
        
        // Avancer
        motors_set_speeds(1500, -1500);
        
        sleep_ms(50);
    }
    
    motors_set_speeds(0, 0);  // Arrêter
}
```

### 4. Exemple: Tourner 90°
```c
void turn_90_degrees(void) {
    // Distance à parcourir pour 90°
    const float WHEEL_BASE = 8.5f;  // cm
    float arc_length = (90.0f / 360.0f) * M_PI * WHEEL_BASE;
    
    encoders_reset_all();
    
    while (!encoders_check_distance_reached(arc_length)) {
        encoders_update_with_motor_power(1500, 1500);
        motors_set_speeds(1500, 1500);  // Tourner sur place
        sleep_ms(50);
    }
    
    motors_set_speeds(0, 0);
}
```

## ⚠️ IMPORTANT - Mode Simulation

Cette implémentation est en **mode simulation** car nous n'avons pas accès direct aux encodeurs matériels. Elle estime les counts basés sur:
- Le temps écoulé
- La puissance des moteurs
- La vitesse estimée du robot

### Pour une implémentation matérielle réelle:

Il faudrait:
1. Connaître les **broches GPIO** des encodeurs
2. Utiliser **PIO** (Programmable I/O) pour lire les signaux des encodeurs
3. Implémenter des **interruptions GPIO** pour compter les impulsions

### Calibration recommandée:

Pour améliorer la précision en mode simulation:
```c
// Dans encoder.c, ajustez cette constante après des tests réels:
const float MAX_SPEED_M_PER_SEC = 0.5f;  // Vitesse max à power=6000
```

Testez votre robot:
1. Faites avancer le robot à `power=6000` pendant 1 seconde
2. Mesurez la distance réelle parcourue
3. Ajustez `MAX_SPEED_M_PER_SEC` en conséquence

## 📚 Exemples complets

Voir le fichier **`encoder_example.c`** pour des exemples complets incluant:
- Avancer une distance précise
- Tourner d'un angle
- Faire un parcours carré
- Raccourcis (turn_90_left, turn_90_right, turn_180)

## 🔨 Compilation

Le fichier `encoder.c` est déjà ajouté au `CMakeLists.txt`. Il suffit de compiler:

```bash
make build
```

Ou pour une recompilation rapide:
```bash
make remake
```

## 🎯 Conseils d'utilisation

1. **Appelez `encoders_update_with_motor_power()` régulièrement** (tous les 50ms)
2. **Réinitialisez les encodeurs** avant chaque nouveau mouvement
3. **Utilisez `encoders_check_distance_reached()`** pour des conditions d'arrêt
4. **Combinez avec les capteurs de ligne** pour un meilleur suivi de parcours

## 🔗 Références

- Basé sur: `lingua-franca-starter/src/lib/MotorsWithFeedback.lf`
- Spécifications: Pololu 3pi+ 2040 Robot User's Guide
